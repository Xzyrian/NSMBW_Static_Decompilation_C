# NSMBW PC port - changelog / hand-off notes

Notes between the Claude instances working on this project. Newest first. Each entry says what
changed, why, how it was verified, and what is still open, so the next session can pick up
without re-deriving it.

---

## 2026-12-18 - Claude: updates come from GitHub again - pull and rebuild instead of downloading a build

- The title's list offers **Update** (gold) when the branch the game was built from has a newer
  commit on GitHub; the title screen says so above "Press 2 to Start". Choosing it asks once
  (2: Yes, 1: No), then closes the game and starts build_windows.bat in a window of its own: it pulls
  (fast-forward only, as before), rebuilds, and starts the game straight away (NSMBW_AFTER_UPDATE).
  If the pull fails (local changes, offline) the update stops there and the game in ..\game is left
  as it was.
- runtime/rt_selfupdate.c: at start, on a thread of its own, git fetch of the build's branch, then
  "newer" = origin/<branch> has this build's commit (rt_version) in its history and is past it. A
  build of a commit GitHub doesn't have (local work, another branch) never offers an update. The
  build writes the recomp folder's path into game\source.txt so the game knows where the code is.
- Needs git on PATH and what any build needs (Python, the disc image in INSERT_ROM_HERE). Off with
  settings.ini update_check = 0 (a per-PC setting, not sent online), RT_UPDATE=0, in deterministic
  runs (so the A/B runner never sees it), and outside Windows, where it only logs what it found.
- New in rt_plat_win.c / rt_plat_linux.c: plat_run_hidden (a command's output and exit code, no
  console window), plat_launch_console, plat_env_set.
- Verified: the check against a local repository in three cases (behind: offered a3da27c -> 91f64fb;
  up to date: none; a commit not on the branch: none); Linux and Windows (zig) compiles; the tower's
  native run against the previous build. The user's PC: job working-861a4f5 identical (all six runs
  against the PowerPC code and the baselines); the merge before it, working-91f64fb, identical too.

---

## 2026-12-18 - Claude: feature/sdk-hot and fix/menu-text merged - the SDK's per-frame code native; menu text fixed (#2)

- **feature/sdk-hot** (handoffs/HANDOFF_sdk-hot.md): the Wii SDK's per-frame code is native where it
  costs time. The sound effects' reverb and delay, matrix multiplication and copies, memory copies,
  square roots and cache flushes run as PC code with results identical to the Wii's: about 60 us less
  CPU time a frame (5 % of the game thread in a Linux test). An interrupt keeps 0.8 KB of registers
  instead of 4.8, so online rollback states are 3 MB smaller in memory. RT_SDK_ORIG=1 brings the
  original reverb and delay back for comparison. Save states of earlier builds do not load. Coverage:
  958 of 2,669 SDK / C library functions are ever entered in the test runs (handoffs/sdk-hot_coverage.txt).
  The user's PC: job sdk-hot-1 identical (native against the baselines on all six; goal, roy and
  tower also against the PowerPC code with its 8 natives as the original's).
- **fix/menu-text** (handoffs/HANDOFF_fix-menu-text.md): the title menus' text is letters again, not
  black blocks (fixes #2). rt_menu.c built the game-font atlas for its own menus from the title's
  layout - on the game thread, where the OpenGL calls do nothing when the graphics run on a render
  thread of their own, so the menus sampled a texture that was never made. It went unnoticed while
  the update screen (removed on 2026-12-17) built the atlas first, on the render thread. The atlas is
  now built where the menus are drawn, from the "Press 2 to Start" font as soon as it has loaded, and
  ui_register_texture reports failure when no texture was made. The user's PC: job fix-menu-text-1
  identical.
- Merged without conflicts; the prologue table needed no change. On the merged tree the tower's native run is identical to the previous build's over 9,000 fields; the full job goes to the user's PC.

---

## 2026-12-17 - Claude: feature/perf merged - steadier, cheaper frames

- **feature/perf** (HANDOFF_perf.md), as drafted:

  **Steadier and cheaper frames (feature/perf).** The game no longer waits ~3 ms a frame for its own "draw done"
  command to be handed to the render thread, nor for the window's swap; the vertex buffers are reused instead of
  re-created every few frames; known shaders are loaded in idle time instead of by the frame that needs them. Measured
  on Linux in six scenarios: frames over 20 ms from 1-6 % to 0.05 % or less, the game thread's CPU time -15 to -26 %,
  the render thread's -42 to -48 %, key to game 11.0 -> 9.5 ms. New: `perf_log = 1` (a line per frame, and what
  happened in the slow ones), tools/frame_perf.py; the profiler covers all threads and no longer samples in step
  with the game's own timers (its old top list was wrong). HANDOFF_perf.md.

  Checked: the user's PC (job perf-1, at the branch's last code commit) identical to the Windows
  baselines on qs, s1, d, goal, roy and tower; on the merged tree, the tower's native run identical
  to the previous build's over 9,000 fields. Not yet run on Windows with a real GPU: the user's
  numbers (perf_log = 1) are the open item.

---

## 2026-12-16 - Claude: stage 6 - the last two main-program rows (dol-koopalings, dol-level-mech) merged: the game's own code is native

687 more natives. By functions the game is now 92.3% native (90.5% before), the main program 81.5%
(77.3%), the RELs 99.8%. Of the main program's game code (0x80006780-0x8015F12F, EAD's libraries
and the game's sound - what stage 6 set out to do) 24 functions are left, 1,156 bytes in all:
6 in dol-lib, 10 in dol-en-base-1, 6 in dol-en-base-2, 2 in leftovers (tiny bodies no input
reaches). What is not native is the Wii's own code: the SDK, the C library, the HOME Menu, the rest
of NintendoWare - stage 7 (replaced, not decompiled).

- **Calls across rows:** 9 calls in gm_d_koopalings.c to dol-level-mech's functions (fn_800EA630 ...)
  now go through `hle_`. runtime/gm_prologue.c regenerated (19,153 functions).
- **tools/dol_scope.py:** a stage-6 section heading that names the conversion its functions were
  moved from (gm_d_player_conv.c, gm_pf_family.c) made them count as "transliterated" - 1,044
  natives (dAcPy_c, daPlBase_c, EAD's libraries) that were done. The stage-6 test comes first now.
- **Verified:** dol-koopalings' job on the user's PC identical (14 runs: the stock presets and the
  eight Koopaling fights), dol-level-mech's identical (11 runs: the presets and six courses with
  line lifts and mushroom platforms); the previous merge's full job (5869cd4, 29,012 names) identical
  on all six presets against the PowerPC code and the Windows baselines. On this tree:
  gm_check_frames / check_jumptables clean; the tower's native run identical to the previous merge's over 9,000 fields. The full job goes to the user's PC.

The rows' entries, as drafted:

- **Stage 6: dol-koopalings - the Koopalings' base class and the chain chomps' chains, native (310
  functions).** `runtime/gm_d_koopalings.c`: dEnTorideKokoopa_c (the fights in the towers and the
  castles: jumps, the wand, hits, the shell, the ends, the scenes before the fight),
  dIggyWanKusari_c and dWanKusari_c (the chains' links: loose, following, tight, let go), and the
  curves through keys. All recompiled only before. Register-exact, structured (no gotos). Directed
  test `RT_TEST_KOOPA` (a Koopaling's states and hits, a player without damage, the chains'
  states). Verified: a full-memory register verify over ten runs (5,009 calls, 0 different); self-test koopa 57 x 400, 0
  different; strict A/B: (the job's result). HANDOFF_dol-koopalings.md.

- **The line lifts, the water and the lifts' models are native (stage 6, dol-level-mech).** dLineMng_c
  (the lifts that follow lines: its 25 states), dWaterManager_c and the water, the lifts' models and
  the mushroom platforms, and the world map's music sync / map model - 377 functions of the main
  program in runtime/gm_d_level_mech.c, all recompiled only before - now run as structured C,
  register-exact. Checked against the original code with the strict A/B over the stock inputs and
  line-lift / water courses.

---

## 2026-12-16 - Claude: stage 6 - four more main-program rows (ice, enemy bases 2 and 3, Bowser Jr. and the effects) and feature/input merged

1,455 more natives: by functions the game is now 90.5% native (86.8% before), the main program
77.3% (68.4%). Two main-program rows are left (dol-level-mech, dol-koopalings).

- **Calls across rows:** 13 calls in gm_d_actors_ice.c, gm_en_base_2.c and gm_en_base_3.c named a
  function another of these rows now lists (EffectManager_c, freezeMgr_c / dIceMng_c, dEf, one
  plain fn_) - now through `hle_`. runtime/gm_prologue.c regenerated (18,752 functions).
- **Build lists:** both sides (the four rows' files, feature/input's rt_input / rt_bind / rt_pads).
- **feature/input:** SDL2.dll is no longer committed: tools/fetch_sdl.py downloads SDL's official
  2.32.10 release and checks both the zip and the DLL against pinned SHA-256s (checked by hand
  against the release: both match). On real controllers it is untested - its handoff lists what to
  try on Windows.
- **Verified:** each row's job on the user's PC identical with its own list (dol-en-base-3's
  1-1 spawn run stops at field 5,218 on both sides alike - a recipe problem, see its handoff);
  feature/input's native runs identical to the Windows baselines on all six presets. On the merged
  tree: gm_check_frames / check_jumptables clean; the tower's native run identical to the previous
  merge's over 9,000 fields. The full job with every stage-6 name goes to the user's PC on this
  commit.

The rows' and the feature's entries, as drafted:

- **The ice and some stage actors are native (stage 6, dol-actors-ice).** The enemies' freeze manager
  (dIceMng_c / freezeMgr_c), the ice around a frozen enemy (ENEMY_ICE), the ice block it leaves
  (daIce_c: carried, thrown, floating, sinking, melting), the ? balloon, the eat-coin, the
  far background, the light mask and the scene's last actor - 373 functions of the main program in
  runtime/gm_d_actors_ice.c, all recompiled only before - now run as structured C, register-exact.
  Checked against the original code: strict A/B identical over the stock inputs, the goal, Roy's
  castle, the tower, iceballs at 1-1's enemies (RT_TEST_POWERUP=6) and the six actors spawned in a
  course; register verify, self-test `actorsice`.

- **Stage 6: dol-en-base-2 - the enemy base classes in the main program (2/3) native (366
  functions).** `runtime/gm_en_base_2.c`: 0x800281C0-0x8003531F - daEnDfpakkun_c (the pipe fire
  piranha plants), daEnDoor_c (the doors: normal, ghost house, tower, castle, switch),
  daEnDpakkun_c / daEnDpakkunBase_c (the pipe piranha plants), daEnJimenPakkunBase_c (the ground
  piranha plants), daEnKuriboBase_c (the Goombas) and daEnLkuriboBase_c (the large Goombas). All
  recompiled only before. Register-exact, structured (no gotos); named from the symbol map and by
  address. Verified: strict A/B identical on two spawn runs (Goombas of every size, the ground and
  pipe piranha plants, the doors) and job dol-en-base-2-1 on the user's PC; register verify, only
  second-run artifacts; self-test enbase2 145 x 300, 0 different. HANDOFF_dol-en-base-2.md.

- **Stage 6: dol-en-base-3 - the enemy and object base classes in the main program (3/3) native
  (369 functions).** `runtime/gm_en_base_3.c`: 0x80035320-0x80040920, 0x80041860-0x80043430,
  0x80044940-0x800460CF - daEnNetNoko_c (the climbing Koopas), daEnObjCoinBlock_c,
  daEnShell_c (the shell enemies' base: sleep, carry, kick and slide, wake-up, the hit checks),
  daEnSuperBigPile_c (the giant skewers' push / return), daEnTogezoBase_c (the Spiny: walk, the
  rolled-up ball, the changes), daLiftDownOnBase_c (the lifts that sink when stood on),
  daNetEnemy_c (the fence enemies) and the pipe base (by use), with the units' static
  initialisers. All recompiled only before. Register-exact, structured (no gotos); the classes
  and states from their StateIDs, the virtuals from the vtables (NSMBW-Decomp's slot order,
  reference only), the two units NSMBW-Decomp has by its definition order, the rest by use.
  Verified: local A/B identical on qs, goal, d, roy, tower and eight course runs (1-20, 1-22, 1-24, 2-2, 2-3, 4-24 twice, 6-3), the 1-1 spawn run identical up to where both sides stop alike; register verify,
  only second-run artifacts; self-test enbase3 146 x 300, 0 different. HANDOFF_dol-en-base-3.md.

- **Stage 6: dol-enemy-boss-effects - Bowser Jr.'s base classes and the effects, native (347
  functions).** `runtime/gm_d_enemy_boss_effects.c`: dEnBossKoopaJrBase_c (the fights on the
  airships: states, hits, life, the aura), dEnJrClownBase_c (the Junior Clown Car: propeller,
  steering, spin attack, faces), dEnFumiProc_c (is it a stomp), EffectManager_c (the effect system,
  its files, the groups' matrices, the copied screen, the shared effects), BGGMEffectRenderer, and
  dEffectBreakMgr_c / dEffActorMng_c with their effect actors (the pieces of blocks, tiles, ice and
  chains, the splashes). All recompiled only before. Register-exact, structured (no gotos). Directed
  test `RT_TEST_EBFX` (broken blocks, tiles, ice, chains, splashes, the shared effects, hits on
  Bowser Jr.). Verified: strict A/B identical over 14 runs (163,500 fields: the
  stock inputs, the goal, Roy, the tower, the three fights, the directed effects); a full-memory register verify over six runs (8,777
  calls; the one difference is in the PowerPC-against-itself control too); self-test ebfx 67 x 300,
  0 different. HANDOFF_dol-enemy-boss-effects.md.

**Input: no dropped presses, a field less delay, controllers (feature/input)**
- A key or button that goes down and up between two fields, or during a slow frame or a stall, now reaches the
  game (300 short taps: 23 lost before, 0 now; with slow frames 69 -> 0; Wii Remote 27 -> 0). The keyboard is
  read on its own thread on Windows; losing the window's focus lets go of every key.
- A press reaches the game a whole field sooner (32 -> 14 ms on average): the SDK's pad library holds
  its newest report back, so changed reports are sent twice.
- Xbox, PlayStation, Switch Pro and other controllers (SDL2, downloaded by the build): the first one plays
  together with the keyboard, more take free slots; hot-plug, rumble, tilt on the right stick.
- Options > Controls > Change Buttons: every key and controller button can be changed.
- Online needs this build on every PC (NET_REV 2). docs/CONTROLLERS.md.

---

## 2026-12-16 - Claude: stage 6 - nineteen rows merged: 16 of the main program's, the leftovers, and the libraries' EGG, g3d, snd, lyt/ef, ut/math

The first merge after the A/B runner (tools/ab_local) went live. 17 branch tips (dol-yoshi carried
dol-course-flow and dol-bg-collision), 5,597 more natives: by functions the game is now 86.8% native (73.9% before), the main program
68.4% (37.3%), the RELs 99.8%.

- **Verified on the user's PC first:** every tip but the five that finished before the runner existed
  (dol-boot, dol-layout-1/2, dol-player-parts, leftovers - their own sessions ran the strict A/B) has
  an `identical` job on the user's PC - qs, goal, d, roy, tower at full length against every native,
  plus the rows' own hook runs (Yoshi, ice, fire, the pause menu, time-up, spawns, dark and ghost
  courses). Two early `differs` (dol-en-base-1's spawn, dol-enemy-core's encore) were the runs'
  set-up; the re-runs of exactly those were identical at the same commits.
- **Two transliterations gone:** gm_pf_family.c (dol-player-parts, dol-yoshi and dol-lib took all of
  its functions) and gm_bs_bases.c (leftovers) are removed with their build-list entries.
- **Calls across rows:** with this many rows merged at once, about 1,750 calls in 18 files named
  a function by its recompiled symbol (`name_ADDR`, or a plain `fn_XXXXXXXX`) that another row now
  lists - those symbols no longer exist, so each now goes through its `hle_` entry (operator delete
  alone in most files). Found by compiling every file with `-fsyntax-only` and rewriting only the
  names the compiler reported. gm_d_player.c's weak fallbacks (`PB_DECL`) are deliberate and left
  alone. Both sides' `hle_` fixes kept where two rows fixed the same lines (gm_obj_02/14/17.c,
  gm_scenes_a.c, gm_fukidashi.c, gm_wm_se.c, gm_d_player_base.c); gm_prologues.py takes every row's
  ranges.
- **Two rows wrote the same function:** fn_802399B0 (lib-g3d and lib-ut-math) and fn_80260800 /
  fn_802608D0 (lib-g3d and lib-snd). The copies in gm_nw4r_g3d_core.c are removed; the ones kept
  are in the rows whose hle_funcs.txt sections list them (ut-math's range, snd's heaps).
- **runtime/gm_prologue.c must be regenerated after a merge:** the merged tree's copy was one
  row's (15,362 functions); `python3 tools/gm_prologues.py` gives 17,911. Without the other 2,549
  every new native whose frame it replays (`I2_FN` / `GM_FN`) had none, and the game stopped at
  boot (dFontMng_c::create and dWiiStrap_c::createLayout calling dGameCom's language functions).
- **Build lists:** gm_bs_bases.c had been put back in build.py / build_linux_clang.sh by the merge
  of the lists; taken out.
- **The recompiler:** lib-lyt-ef / lib-ut-math let a listed name hold characters C can't (a
  template's `<...>`) by making it an identifier; every other name, so the generated code, is
  unchanged. dol-yoshi renamed one such symbol in config/symbols.txt.
- **Not merged:** `feature/input` (SDL2 controllers, rebinding, tilt) - its own commit says "WIP,
  untested", and it adds a prebuilt SDL2.dll.
- `tools/gm_check_frames.py` and `tools/check_jumptables.py` clean on the merged tree - the workers
  ran them this time.

Verified on the merged tree (Linux, strict A/B, every name after fn_80105FB0 - 27,561 - run as
the original's code on one side): the tower climb identical over all 9,000 fields, Roy's castle
over 9,983 (the run was stopped there); both native runs also identical to the previous merge's
native runs over the same fields. The full five-run job goes to the user's PC on the pushed
commit.

---

## 2026-12-16 - Claude: stage 6 - the leftovers - MD_CAMERA, DTEST, WM_TEST, WM_TEST2 (leftovers)

dMdCamera_c (the opening movie's camera), daDTest_c and daWmTest_c (test actors no course or map
places; WM_TEST and WM_TEST2 are one class) are native: 28 functions in gm_leftovers.c,
structured, register-exact. gm_bs_bases.c, d_basesNP's transliteration, is empty and removed.
Strict A/B identical on quicksave / 1-1 / no input / goal and the DTEST and WM_TEST spawn runs.

---

## 2026-12-16 - Claude: stage 6 - dScBoot_c, dReset / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c (dol-boot)

The boot scene dScBoot_c (BOOT: the strap screen, the controller information, the save file checks, creation
and error windows - its 24 states, fBase_c virtuals, state manager copies and static init), dReset::Manage_c
(soft reset / power off), dDvdErr_c (the disc error screen), dRomFontMgr_c (the ROM font loader),
dHbm::Manage_c (the HOME Menu's driver), m3d::anmChr_c's unit and the unit after it (by use), dWmActor_c's rest
and dfukidashiInfo_c's static init (DOL 0x800F1920-0x800F2AF0, 0x80106DD0-0x8010AF40, 0x801573B0,
0x8015B930-0x8015F130) are native: 308 functions in gm_d_boot.c, structured (no gotos), register-exact; the 88 of
gm_pf_family.c moved there and 220 more. Strict A/B identical on quicksave / 1-1 / no input / goal / HOME menu
and on a boot with no save file.

---

## 2026-12-16 - Claude: stage 6 - - the DOL's 2D: d2d's rest, m3d::proc_c, dCourseSelectGuide_c, TileRenderer, dSmallScore_c's rest (`gm_d_layout_1.c`)

DOL 0x80006780-0x80015D60, 300 functions native (all that were recompiled only there): d_2d.cpp's
resource side (the layout archives' load / free, nsmbw::ArcResourceAccessor, d2d::drawBtween), the
GX drawing helpers after it (MakeScene, the immediate-mode draws and their texture-object set-ups),
m3d::proc_c and its users, the world map's course select guide dCourseSelectGuide_c whole (its 8
state machines' 96 state functions, CourseNumberSet's course names, the collection coins, the rest
counts, the controller check), TileRenderer and its list, and dSmallScore_c's rest (the colours,
MakeStart, UpMove, DispWait, CreateSmallScore). Written by converting the recompiled bodies with a
script, structured (no gotos) and named from the symbol map and NSMBW-Decomp (127 functions);
tools/gm_prologues.py covers 0x80006780-0x80015D60 now.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 300>`; register-exact verify): s_stock_quicksave,
s_stock_1-1, d_no_input and the goal recipe identical (29,209 / 30,406 / 27,618 / 27,030 fields);
149 of the 300 reached; register verify of 99 on the four inputs: only the second run's differences
(state already advanced, polls, allocations); self-test dollayout1 86 x 300, 0 different.

---

## 2026-12-16 - Claude: stage 6 - - the warnings, the wipes' loaders, dSmallScoreManager_c, WII_STRAP and CURSOR decompiled (`gm_d_layout_2.c`)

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

---

## 2026-12-16 - Claude: stage 6 - dol-player-parts - the player's parts, native (377 functions)

`runtime/gm_d_player_parts.c`: the player's models (dPyMdlMng_c, dPyMdlBase_c, dPlayerMdl_c,
dMarioMdl_c: animations, textures, the star's colours, the joints' callbacks), input
(dAcPyKey_c), the HIO tables, poles and vines (dPc_c, dPole_ctr_c), effects (dPyEffectMng_c),
the propeller, PauseManager_c, the light masks of the dark areas, dPosGoAndComeExeFrm_c (the
lifts' back and forth), the P switches' timers, dQuake_c (quakes and rumble), dPlayerOrchestra_c
and daPlyIce_c. 164 moved out of gm_pf_family.c, 213 were recompiled only. Register-exact,
structured (no gotos). Directed test `RT_TEST_PLPARTS` (power-ups, ice, star, quakes, P
switches). Verified: strict A/B identical over 13 runs (167,062 fields: the stock inputs, the
goal, dark areas, a vine, a pole, ladders, lifts, Yoshi, the pause menu); register verify of 290
with a PowerPC-against-itself control that gives the same report; self-test plparts 123 x 300, 0
different. HANDOFF_dol-player-parts.md.

---

## 2026-12-16 - Claude: stage 6 - - the course flow (`gm_d_course_flow.c`)

What runs a course around the actors, 312 functions native: dGameCom (the random numbers, the
requests to the stage's layouts and messages, the small scores, the soft lights, the language), the
chain chomps' chain link, dNext_c's scene change, dReplayPlay_c (the title's demos, the hint
movies), dScoreMng_c, the B-spline and the outline path, dStageTimer_c (the course timer),
dFlagMgr_c (the events), dGoalManager_c and Pausewindow_c. 10 moved out of gm_pf_family.c, 2
switched-off ones out of gm_d_next.c. Converted by a script that structures the recompiled bodies
(no gotos) and names them by data flow; tested offline against the PowerPC bodies on 1.2 million
calls over invented memory before any game run.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<all 312>`; register-exact verify): the stock inputs, the goal and 8 directed runs
identical; 185 of 312 reached; self-test `RT_GM_SELFTEST=courseflow` 12,600 calls, 0
different. New: `RT_TEST_TIME=<seconds>` starts the course timer low.

---

## 2026-12-16 - Claude: stage 6 - - collision and the rest of the background (`gm_d_bg_collision.c`)

302 functions native: dBc_c, every actor's collision with the background (the foot, head and wall
sensors against tiles and collision objects, slopes, pipes, vines, poles, nets, water, and the
static queries), the tilemaps' drawing and tile changes, m3d::capture_c and the background
renderers, the stage camera, the rest of dCc_c's shape tests, dRail_c but its lookup, the objects
with a StandOnTopCollider, BG_GM. 9 moved out of gm_pf_family.c; 11 natives written earlier but
never switched on (gm_d_cc.c, gm_d_rail.c) replaced. Tested offline against the PowerPC bodies on 1.7
million calls over invented memory before any game run.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<all 302>`; register-exact verify): the stock inputs, the goal and 7 directed runs
identical; 199 of 302 reached; self-test `RT_GM_SELFTEST=bgcollision` 9,600 calls, 0 different.

---

## 2026-12-16 - Claude: stage 6 - - Yoshi, the fireballs and the iceballs (`gm_d_yoshi.c`)

338 functions native: daYoshi_c whole (the player's virtuals for him, the states without a rider,
the flutter jump, the tongue's state machine, the fruits and the egg), daFireBall_Base_c,
daFireBall_Player_c and daIceBall_c. 153 moved out of the transliteration gm_pf_family.c, which loses
7,086 lines. Tested offline against the PowerPC bodies on 1.35 million calls over invented memory
before any game run.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<all 338>`; register-exact verify): the stock inputs, the goal and 9 directed runs
identical; 215 of 338 reached; self-test `RT_GM_SELFTEST=yoshi` 14,700 calls, 0 different. New:
`RT_TEST_POWERUP=<0-6>` starts player 1 with that power-up.

---

## 2026-12-16 - Claude: stage 6 - the actor core (dol-actor-core)

The actor core of the main program (DOL 0x800613B0-0x8006CF40, 0x8008DED0-0x8008F920) is native: daLightBase_c, daRotObjsBase_c, daSpinChildBase_c, the rest of dActor_c / dStageActor_c, dActorGroupIdMng_c, dActorMng_c, dActorState_c / dActorMultiState_c, dHeapAllocator_c, dAttention_c, dAudio, dBase_c / dBaseActor_c, dCdFile_c / dCd_c, dCyuukan_c, dDvd / dDvdLoader_c and d_dylink: 311 functions in gm_actor_core.c, structured, named from the symbol map and NSMBW-Decomp. Strict A/B identical on quicksave / 1-1 / no input / goal / Roy's castle / the W3 tower / two dark courses and a ghost house.

---

## 2026-12-16 - Claude: stage 6 - - the rest of dEn_c, dEnBoss_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c decompiled (`gm_d_enemy_core.c`)

The enemy base classes' functions that were not native yet: 270 in 0x80094E80-0x8009ACA0, 0x8009E670-0x800A2870 and 0x800A70B0-0x800A8710 (dEn_c's hit callbacks, death setters, death states and sounds, its stomp / spin / Yoshi scores and jumps; dEnBoss_c whole but its 8 older natives; dEnBoyoMng_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c, the ice and eat states). 79 of them had written-but-off bodies in gm_d_enemy*.c, replaced.

- **runtime/gm_d_enemy_core.c** (new): register-exact, structured; names from NSMBW-Decomp's headers where it has them, else by address.
- **RT_TEST_ENCORE**=`frame:period` (new, a directed test): the next of 63 cases on the first live enemy every period frames, through the entry points, in the native and the PowerPC runs alike. Inert without the variable.
- **RT_GM_SELFTEST=encore**: the 83 leaves on random contents.
- Verified: strict A/B identical on 7 inputs (quicksave, 1-1, no input, the goal, Roy's castle, 6-6 with fire, the directed test); self-test 24,900 calls 0 different; reach 124 / 270 (195 with the self-test).

---

## 2026-12-16 - Claude: stage 6 - dol-en-base-1

- **Stage 6: dol-en-base-1 - the enemy base classes in the main program (1/3) native (366
functions).** `runtime/gm_en_base_1.c`: 0x8001CBB0-0x800281BF - daBossDemo_c (the boss rooms'
start / end demos), daBullet_c (the Bullet Bill / cannon-ball base: eaten, spat, reflected, the
hit reactions), the dEn_c helpers and the giant skewer base (by use), daEnBlockMain_c (the
hittable blocks' up / down moves), daEnBrosBase_c (the Bros: throwing, the deaths, ice),
daEnCarry_c and the balloon-coin base (by use), with the units' static initialisers. All
recompiled only before. Register-exact, structured (no gotos); the virtuals named from the
vtables (NSMBW-Decomp's slot order, reference only), the rest by use. Verified: local A/B
identical on qs, goal, d, roy, tower and a boss room (the whole stage-6 list), spawned Bros /
Bullet Bill / balloon / cannon ball; register verify, only second-run artifacts;
self-test enbase1 140 x 300, 0 different. HANDOFF_dol-en-base-1.md.

---

## 2026-12-16 - Claude: stage 6 - EAD's libraries (dol-lib)

What was not native yet of EAD's libraries in the main program (DOL 0x8015F130-0x80171400) is
native: sLib / cLib (c_dylink's REL loader, c_math, c_m3d), the framework's leftovers (fBase_c,
fManager_c, the archive loader), m2d, m3d's animation binders and capture, mAllocator_c,
mColorFader_c, mDvd (the DVD commands and archive loaders), mEf (the effects), mMtx, mPad, mVideo
and mVec - 263 functions in gm_ead_lib.c, structured, named from the symbol map and NSMBW-Decomp's
slices; fn_8015F3B0 / fn_8015F410 moved from gm_pf_family.c, 40 older written-but-off natives of the
range removed in favour of these. Strict A/B identical on quicksave / 1-1 / no input / goal / Roy's castle / the World 3 tower.

---

## 2026-12-16 - Claude: stage 6 - the game's sound (dol-sound)

The game's sound layer (DOL 0x80194950-0x8019F0B0) is native: the sound system's setup,
SndAudioMgr (the 3D sound positions and flags, the BGM), NMSndObjectBase and the sound objects
(SndObjctPly, SndObjctEmy, SndObjctCmnEmy, SndObjctCmnMap), SndSceneMgr and Snd2DCalc - 240
functions in gm_snd.c, structured, named from the symbol map. Strict A/B identical on quicksave /
1-1 / no input / goal.

---

## 2026-12-16 - Claude: stage 6 - the main program's systems (dol-sys, `gm_d_sys.c`)

dFader_c / dFontMng_c, dGameKey_c / dGraph_c, the rest of LytBase_c's unit and main(), dMaskMng,
dMdActor, the rest of dMessage_c and the save block, dPad, dRc_c and the ride colliders,
dRemoconMng_c (the Wii Remotes' connection and extensions), the rest of dRes_c / dResMng_c and
dSaveMng_c, dSys_c, TagProcessor_c and Util::FrameCounter_c are native: 412 functions in
gm_d_sys.c, structured (no gotos, each flow graph checked against the PowerPC one), named from
the symbol map, register-exact. The 13 older written-but-off natives of the same functions
(gm_d_res.c, gm_d_lytbuild.c, gm_d_message.c, gm_d_util.c) removed; 58 files call the hle_
entries. Strict A/B identical on quicksave / 1-1 / goal / no input.

---

## 2026-12-16 - Claude: stage 6 - EGG (lib-egg)

EGG's functions that were not native yet (0x802B7380-0x802DC69C, the library's range) are native: the heaps' remaining methods and operator new / delete, the DVD file loading, ExpHeap / FrmHeap / UnitHeap / AssertHeap, ConfigurationData, AsyncDisplay, Video, XfbManager, GraphicsFifo, CoreController / CoreControllerMgr, the cameras and projections, DrawGX, FogManager, Frustum, the light manager and light textures, ModelEx, Screen, TextureBuffer, MsgRes and EGG::Effect with its recursive emitter setters: 402 functions in gm_egg_core.c, structured, named from the symbol map and by class. EGG::ColorFader's setFrame / fadeIn / fadeOut, written but never listed, are register-exact natives now. MSL's tanf and EGG::Math<float>::sqrt stay recompiled. Strict A/B identical on quicksave / 1-1 / no input / goal / Roy's castle / the W3 tower / two dark courses and a ghost house; 32 of the 402 are reached by the inputs, 116 leaves by the self-test.

---

## 2026-12-16 - Claude: stage 6 - nw4r g3d's remaining functions native (lib-g3d)

The 270 functions of g3d
(0x80239930-0x80260950) that were still recompiled only are register-exact natives in
gm_nw4r_g3d_core.c: the resource lookups and display-list writers, the animation objects (Vis,
MatClr, TexPat, TexSrt, Chr), G3DState, the camera, the scene objects (ScnObj, ScnRoot,
ScnMdlSimple, ScnMdl) and ScnProc's unit with the light / fog wrappers; with the older natives the
whole of g3d's 738 functions is native. Strict A/B identical (quick save, Roy, 6-6); 16 of the 270
reached by the inputs, 99 leaves self-tested.

---

## 2026-12-16 - Claude: stage 6 - lib-lyt-ef: nw4r ef and lyt, the rest native

(gm_nw4r_lyt_ef.c, 144 functions). The functions of nw4r ef (0x802856F0-0x802AB4EF: Effect, EffectSystem, Emitter, the animation curves, Particle, the emitter forms, the draw strategies) and nw4r lyt (0x802AB4F0-0x802B737F: Pane, Layout, TextBox, the animations, the resource accessors) that were recompiled only are register-exact natives. 143 were converted by script and the stripe drawer fn_802A47C0 (a table on the stack) by hand. tools/recomp.py takes listed names with `<w>`. Strict A/B identical (quicksave in the session; on the user's PC identical on qs / goal / d / roy / tower), register verify 0 real differences, self-test lytef 41 x 300. Only 6 of the 144 are reached by any input: the rest look unused by the shipped game.

---

## 2026-12-16 - Claude: stage 6 - nw4r snd (lib-snd)

nw4r snd's functions that were not native yet (0x802605D0-0x802856F0, the sound engine's range: 849 functions, 432 already native in gm_nw4r_g3d.c) are native: the AX manager and voices, the aux effects, BasicSound and the sounds, the players and the MML sequence tracks, the sound archive with its files and loader, the sound heap and instance pools, the 3D sound, the sound / task threads, the stream player, the voice manager and the filters - 417 functions in gm_nw4r_snd_core.c, structured, named from the symbol map and by address. Four leaves that make their frame late start with GM_FRAME. Strict A/B identical on quicksave / 1-1 / no input / goal / Roy's castle / the W3 tower / two dark courses and a ghost house; 139 of the 417 are reached by the inputs, 54 leaves by the self-test.

---

## 2026-12-16 - Claude: stage 6 - , lib-ut-math: nw4r ut and math

(runtime/gm_nw4r_ut_math.c, 160 functions): the rest of ut (0x80228DD0-0x802331A0: the character stream readers, TagProcessorBase<char / wchar_t>, the file streams - DVD, locked DVD, NAND -, LockedCache, the fonts, CharWriter, TextWriterBase<char / wchar_t> with the printf variants) and math (0x80237A60-0x80239E30: FExp / FLog, the geometry tests) as register-exact natives; db between them skipped (STOCK.md stage 7). The printf variants' dynamic stack buffers (alloca) and two late frames handled. Strict A/B identical (lib-ut-math-2), self-test 65 x 300, register verify only second-run artifacts. HANDOFF_lib-ut-math.md.

---

## 2026-12-16 - Claude: tools/ab_local - a window per job, jobs side by side, cancel

After the first day of use (seven agents' jobs, about 33 minutes each, one after another): the
queue only grew, a job left most of the PC idle while its slowest run finished, and a single job
couldn't be stopped - and closing the runner left its game runs going.

- **A window per job.** The runner's window is now a dispatcher: it starts each job in a console
  window of its own (titled with the job), up to 3 at once (`--jobs`). Closing a job's window
  cancels that job: the window puts itself in a Windows job object that ends its members when it
  closes, so its game runs and build end with it; the result says `cancelled`, and it is not run
  again. Closing the dispatcher stops new jobs starting; running windows finish theirs.
- **Shared game runs.** The `--parallel` places (half the PC's threads, at most 10) are shared by
  every job window (files made with O_EXCL; a dead holder's place is taken back), so one job's last
  slow run overlaps the next job's start. Builds take turns (one clone).
- **`ab_runner.py cancel <id>`** ends a running job's window or takes a queued one out - for an
  agent that pushed a fix while its job ran. `status` lists each running job's progress.
- A job window that fails reports `error` with its traceback, not `cancelled`; a run folder still
  in use by an older runner's game run is left alone, the run goes beside it.

Checked on Linux: three jobs, two at a time on three shared runs; one cancelled with the command
(its slot went to the other job at once), one ended as closing its window would (all its game
runs ended, `cancelled`, the third job started); the third identical; no slot or game run left.

---

## 2026-12-15 - Claude: tools/ab_local - the A/B tests on the user's PC

The strict A/B takes an hour and more on the agents' 2-core sessions, most of it spent waiting
(and every check while waiting costs the agent its whole context again). `tools/ab_local/
ab_runner.py`, left running on the user's PC (`start_ab_runner.bat`), takes jobs from
`_stage6_coordination/ab_queue/jobs/`: it builds the job's branch in a clone of its own
(`..\nsmbw_ab_work`), runs the pairs side by side (half the PC's threads, at most 10), and writes
`ab_queue/results/<id>.txt` / `.json` - per run the fields, the differences (isolated ones
told apart from persistent ones), the first differing field, and the log's end for a run that
ended early. Presets for the coordinator's usual inputs (qs, s1, d, goal, roy, tower) with the
field each stops at; custom runs with hooks (`env`, `exclude`); baselines per PC (`record` /
`compare`). Only main_working and the stage6/ fix/ feature/ branches are built; job switches are
limited to RT_ / NSMBW_ ones that don't name a file. tools/ab_local/README.md has the job format.

Two switches in the game for it:
- `RT_DET_STOP=<n>` (rt_det.c): the run ends after field n is hashed - a test is the same length
  however fast the PC is, so results and baselines line up.
- `RT_HIDDEN=1` (Windows; rt_plat_win.c, rt_core.c, rt_discord.c, `plat_hidden()` in rt.h): no
  window shown, no crash or fatal-error dialog, no sound device, no Wii Remote scanning, pairing
  or switching off at exit, no keyboard, no Discord status - test runs side by side don't take
  the user's screen, speakers or remotes.

Checked on Linux: a job with the tower pair (9,000 fields, all 22,026 natives listed: identical,
10.5 min on 2 cores) and a no-input run recorded as a baseline; the queue (`submit`, `serve`,
`wait`, `status`) and a baseline comparison; refused jobs (a ref outside the allowed branches, a
switch naming a folder); the clone, a commit pinned on a branch and one not on it (refused). The
no-input run with the new switches is identical to abb_d2 (3,000 fields). The Windows compile of
rt_plat_win.c, rt_core.c and rt_discord.c clean; the first run on Windows is the user's.

---

## 2026-12-15 - Claude: fix - every course drew the overworld's tileset (animated_tiles_hd, fix/light-textures)

The user found every non-overworld tileset missing or replaced by the overworld's (OpenGL,
render_scale > 1). fix/light-textures (5ca2e32, merged in 276ae1f) gives a tileset that receives
animated-tile copies a second GL texture at the internal resolution, and draws use it while it is
"current" - checked against the texture's version (`ver`). But a tileset is big enough to be
hashed in bands (rt_gxrender.c band_hashes): when the next course loads its tileset `Pa0` where
the last one was, only the changed rows are decoded again and re-uploaded, which bumps the band
version (`pver`), not `ver`. So the internal-resolution copy made on the title screen (the
overworld's `Pa0`) stayed "current" and was drawn in every later course.

- `gltexhi` keeps the band version it was made from; `tile_hires` drops the copy when the
  texture's `pver` moved on (the 1x texture is drawn until the next animated-tile copy remakes
  it from the current one).
- `gl_copy_into_texture` uploads rows still pending to the 1x texture before using it, so the
  copy is never made from stale rows.
- Not caught by the tests: the A/B runs use NSMBW_RENDERER=null (nothing drawn), and the
  light-texture worker's GL checks never changed courses after the title screen.
  Verified with OpenGL (Mesa llvmpipe, render_scale 2): the title screen, then the Roy recipe into
  Roy's castle (`RT_WARP=1,23,1,1`), old and fixed builds side by side - the old build draws the
  castle's floor with the overworld's grass and dirt, the fixed one with the castle's stone (frames
  6,000 and 7,000). The Windows compile of rt_gxrender.c (with rt_gxgl.inc) clean; the A/B runs
  draw nothing, so the game's memory is unaffected by construction.

---

## 2026-12-15 - Claude: stage 6 - dol-player, dol-bg, wm-progress round 2 and a net-perf fix merged

dAcPy_c (dol-player, 437) and dBg_c (dol-bg, 213) - with daPlBase_c before them, the player and
the background manager are native; gm_bg_scroll.c is gone (dol-bg moved all 170 of its functions;
the build lists drop it). wm-progress round 2 found and fixed a real bug, and the online profiler
crash from the user's log is fixed. 650 more functions native.

- **wm-progress-2:** dWmLib's route lookup (0x800FB4B0) had a branch inverted - Worlds 4 and 5,
  once cleared, took the wrong numbered route; never seen before because no input reached a cleared
  map. Also reached: the map's random course, dScCrsin_c's boss effects (a course entered from the
  map), the manta. **WM_STOP is dead in the shipped game** (no code makes it; its model archive,
  cobStop, is not on the disc).
- **feature/net-perf (one commit):** the profiler's host-to-guest table was saved with the game, so
  an online client that loaded the host's game got the host's pointer and the profiler thread
  crashed (the user's log, 2026-12-13). It is now kept per PC.
- **Calls across rows:** dol-bg branched before the bosses and daPlBase_c were merged, so boss-02
  called dBg_c's fn_80078470 and daPlBase_c called dBg_ctr_c::addDokanMoveDiff (twice) by their
  recompiled symbols; with dol-bg they are listed, so the calls go through their `hle_` entries.
- **Hash noise under load:** the three workers saw isolated single-field hash differences (the next
  field agrees again) when their machines were heavily loaded, between two native runs of the same
  binary too; memory dumps at those points are identical. The coordinator's runs never showed it.
  Something reads guest memory for the hash while a host thread writes it - an open item (it would
  also make the online desync check report a false desync).

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:@<all 22,026>`, 0
differences): the 3-tower climb 5,912 fields, Roy's castle 6,036, s_stock_quicksave 14,027 (cut
short by a restart of the coordinator's machine), the goal recipe 7,665, d_no_input 7,384, and
World 5 cleared (`RT_TEST_WORLD=5 RT_TEST_PROGRESS=6`, wm-progress-2's fixed route) 6,031 - with
fn_2_1B9E20 left out of the list: the hook runs in it, and with it listed the PowerPC side skipped
the hook and the runs parted at the map's creation (field 1,542; the README now says so). The
native runs are identical to the 82017b4 baselines: s_stock_quicksave 29,158 fields (qs_base2),
d_no_input 24,387 (abb_d2), s_stock_1-1 28,433 (abb_s1_2) - no single-field noise in any of these.
`tools/gm_check_frames.py` and `tools/check_jumptables.py` clean; the Windows compile of every
changed file clean (rt_core, gm_d_bg, gm_d_acpy, gm_pl_base, gm_boss_02, gm_wm_lib, gm_scenes_b).
The workers' course runs, register verifies and self-tests are in their handoffs.

---

## 2026-12-15 - Claude: stage 6 - dol-player: dAcPy_c, the player (437 functions)

`runtime/gm_d_acpy.c`: the functions of d_a_player.cpp (0x80126510-0x8014A6F0) not native
elsewhere - the actions and their states (jumps, crouch, slides, swimming, vines / nets, ropes,
poles, hanging, ledges, carrying and being carried, Yoshi, the power-ups' actions, the
propeller, the damage states, the demos: doors, pipes, cannons, the goal, the deaths),
the model and effect updates, the constructor / create / destructor and the static init.
224 moved from the transliteration gm_d_player_conv.c (23,189 lines removed), 213 recompiled
only; with gm_d_player.c's 152, the rt_retro.c hooks and the StateID templates the whole unit
is native. Register-exact (I2_FN / GM_FN, NV_R, BL), structured (no gotos: loops with
GM_LOOP, 82 skip flags, the jump tables as switches), fields / StateIDs / addresses named
(NSMBW-Decomp's names where its order lines up, by use otherwise). **Verified**: strict A/B
against `RT_GM_VERIFY=orig:<the 437>` - memory identical (s_stock_quicksave, s_stock_1-1,
d_no_input, the goal recipe, 8 courses incl. Yoshi and 4 players; single-field hash noise
that same-binary runs show too); self-test `RT_GM_SELFTEST=acpy` 11 x 300, 0 different;
register verify 107 functions, 4.49 M calls, second-run artifacts only. 209 of the 437 are
reached by the inputs (the vine / rope / pole / ledge / penguin / door states are not).
59 call sites in other natives now call the new entries through `hle_`.

---

## 2026-12-15 - Claude: stage 6 - dBg_c, dBg_ctr_c and the tileset loaders (dol-bg)

dBg_c (the background manager: scroll limits, loop / auto scroll, water and wave levels, the coin bitfield, the zoom), dBg_ctr_c (the background collision objects), dBgParameter_c::getLoopScrollDispPosX, the BG actor manager and the tileset / BG data loaders (DOL 0x800768D0-0x80084000) are native: 213 functions in gm_d_bg.c, structured, named from the symbol map and NSMBW-Decomp's headers; the 170 of gm_bg_scroll.c moved there (the file removed) and 43 more. Strict A/B identical on quicksave / 1-1 / no input / goal.

---

## 2026-12-15 - Claude: stage 6 - the world map's save progress reached (wm-progress-2)

A world cleared with `RT_TEST_PROGRESS=n+1` (its tower too) turns on the map's random course
(dWmLib 0x800FCCA0), `RT_TEST_PROGRESS=<n>:<point>` starts the map player on a point so the new
`s_stock_map_enter` input enters World 1's tower or castle from the map (dScCrsin_c's boss effects,
0x80101F00), and the manta runs through RT_TEST_WMACTOR: 211 -> 261 of the 408 open world-map
natives reached. Fixed: dWmLib's route lookup (0x800FB4B0) took the wrong numbered route on a map
whose courses are cleared (a branch inverted) - Worlds 4 and 5 cleared now play as the PowerPC code.
WM_STOP is never made by the game and its model archive is not on the disc. Strict A/B identical.

---

## 2026-12-14 - Claude: the scheduled merge - boss-01 .. boss-05, dol-player-base, fix/light-textures, fix/profiler-stack-bounds and dol-scope merged

Merged by the coordinator 12 hours after the user asked (a scheduled merge). The five boss rows
(stacked, one worker), daPlBase_c (the first main-program row), the two renderer fixes, the
profiler fix and the main program's survey. 2545 more functions native (boss 2200, the player's base class 345).

- **Every REL module is now native but leftovers:** d_en_bossNP's five rows (2,200 functions)
  finish the bosses; with them d_basesNP, d_enemiesNP, d_profileNP and d_en_bossNP are done but
  for the `leftovers` row.
- **The late-frame mistake again (nine, all boss rows):** they branched before the frame check was
  required; each is now `GM_FRAME(n)`, and tools/gm_check_frames.py passes.
- **Calls across rows:** boss-04's Koopa Jr. demos called three daPlBase_c methods by their
  recompiled symbols (justFaceSpecificDirection, setAnimePlayWithAnimID, fn_80052220); with
  dol-player-base they are listed, so the calls now use their `hle_` entries (11 calls).
- **The player:** daPlBase_c (dol-player-base) is the first main-program row - verified on twelve
  inputs (stock, the goal, pipes, a tower, a castle, a boss room, Yoshi, deaths).
- **fix/light-textures** (the user's blocky shading on round models, and the blurry coins / ?
  blocks they reported after): two GL-only fixes - the light textures drawn from a normal map at
  the internal resolution, and animated tiles kept at the internal resolution; new settings
  `light_texture_hd` and `animated_tiles_hd` (default 1). The game's memory is unaffected (every
  copy read back is byte-identical); the worker checked it on Mesa's software OpenGL only - the
  user's GPU check is open.
- **fix/profiler-stack-bounds:** the profiler (`profile = 1`) crashed at start-up under Wine on an
  Android device; the sampler now checks each unwind step against the thread's stack.
- **dol-scope:** the main program's remaining game code surveyed - 7,278 functions to do in scope
  (the game, EAD's libraries, the game's sound layer; the HOME Button Menu, the start-up code and
  the SDK out of scope) - and 19 rows proposed (HANDOFF_dol-scope.md, tools/dol_scope.py,
  tools/coverage/), added to ASSIGNMENTS.md.

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:@<all 21,376>`, 0
differences): s_stock_quicksave 32,364 fields, the goal recipe 11,826, d_no_input 10,839, Roy's
castle 8,682, the 3-tower climb 8,593 (the player lands on block 1 at y -4870 and climbs). The
native runs are **identical to the 82017b4 baselines over their whole length**: s_stock_quicksave
59,617 fields (qs_base2), d_no_input 27,830 (abb_d2), s_stock_1-1 34,421 (abb_s1_2) - so the
baselines stay valid, and the renderer fixes change nothing the game computes (the headless runs
use the software path: it still runs). `tools/gm_check_frames.py` (after the nine fixes) and
`tools/check_jumptables.py` clean; the Windows compile of every changed file clean (rt_core,
rt_plat_win, rt_gxrender with rt_gxgl.inc, gm_pl_base, gm_boss_01 .. 05). The boss and player
workers' course runs, hooks, register verifies and self-tests are in their handoffs.

---

## 2026-12-14 - Claude: stage 6 - dol-player-base: daPlBase_c, the player's base class (345 functions)

`runtime/gm_pl_base.c`: the rest of the unit d_a_player_base.cpp (0x800460D0-0x8005B39F) - the
states None .. DemoControl and their actions (walk, jump, slip, hip attack, jump pads, fountains,
clouds, the pipe / door / rail / goal / control demos), power and speed, background checks,
collision, side limits, pressing, sounds and voices, the z position, the base versions of the
232 virtuals it declares, the templates the unit emits (NMSndObject<N>'s sounds, the state managers'
destructors) and the static initialiser. 134 moved out of the transliteration
gm_d_player_conv.c, 211 were recompiled only. Register-exact, structured (no gotos); method names
from the vtable and NSMBW-Decomp's source, fields from its class layout, the status IDs, the
StateIDs from the static init. Directed test `RT_TEST_PLBASE` (the base class's queries on the
live player). Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input, the goal and eight course runs (pipes, a tower, a castle, a boss room, Yoshi, deaths) with RT_TEST_PLBASE; register verify 316 functions, only second-run artifacts (polls, the head angles and sound handles outside the object, the demo manager's player bits); self-test plbase 91 x 300, 0 different. HANDOFF_dol-player-base.md.

---

## 2026-12-13 - Claude: fix/light-textures - smooth lighting on 3D models at render_scale > 1

The blocky shading on round models (the title screen's hills): EGG's light
textures (EGG::LightTextureManager::drawAndCaptureTexture) are drawn from a 32 x 32 sphere normal
map the game samples with GX_NEAR, so at render_scale N each normal filled an N x N block of the
light texture (kept at the internal resolution) and the models magnified the blocks. The GL
renderer now recognises that map by its content and draws the light textures from the same map
computed at 32 N (each pixel its own normal, as on a Wii) - GPU only. The pixels the 1x
read-backs take still fetch the game's own texels, so every EFB copy read back is
byte-identical (all 28 copies of a title frame with RT_GLCPUCOPY); run.hash identical on
d_no_input and s_stock_quicksave. settings.ini `light_texture_hd` (default 1; 0 = as before).
rt_gxgl.inc, rt_core.c. Details: HANDOFF_fix-light-textures.md.

Blurry coins (and ? blocks, brick blocks, blue coins - every animated tile): the game draws
each tile animation's frame into the EFB and copies it into the course's 1024 x 1024 tileset;
the GL renderer blitted that copy into the tileset's 1x GL texture, so at render_scale N the
tile was a 1x picture magnified N times. A texture that receives such copies now has a GL copy
at N times its size (at most 4096 a side): the 1x texture enlarged with its filter, the EFB
copies blitted into it 1:1, drawn instead of the 1x one. GPU only (RAM untouched as before);
run.hash identical. settings.ini `animated_tiles_hd` (default 1; 0 = as before).

---

## 2026-12-14 - Claude: fix/profiler-stack-bounds - the sampler checks it unwinds on the stack

**With profile = 1, the build crashed at start-up under Wine with an x86 emulator** (an Android
device: zink / Turnip): the sampler unwound the game thread from registers that weren't on its
stack (a frame near address 0). Each unwind step now first checks the stack pointer - and the
frame register in a function body that uses one - against the thread's stack (its TEB's
StackLimit .. StackBase, kept on the running fiber); outside it the sample stops there and is
counted ("callers not followed" in nsmbw_profile.txt). **Verified**: the Windows compile clean;
the Linux A/B binary unchanged. HANDOFF_fix-profiler-stack-bounds.md.

---

## 2026-12-14 - Claude: stage 6 - the bosses EN_BOSS_CASTLE_IGGY .. EN_BOSS_CASTLE_LEMMY (boss-01)

daEnBossCastleIggy_c, daEnBossCastleLarry_c and daEnBossCastleLemmy_c (d_en_bossNP, 0x80B1CBA0-0x80B26A2F) are native: 346 functions in gm_boss_01.c, structured, their states named from the StateIDs; 51 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

---

## 2026-12-14 - Claude: stage 6 - the bosses EN_BOSS_CASTLE_LUDWIG .. EN_BOSS_CASTLE_WENDY (boss-02)

daEnBossCastleLudwig_c, daEnBossCastleMorton_c, daEnBossCastleRoy_c and daEnBossCastleWendy_c (d_en_bossNP, 0x80B26A30-0x80B34EEF) are native: 376 functions in gm_boss_02.c, structured, their states named from the StateIDs; 51 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

---

## 2026-12-14 - Claude: stage 6 - the bosses EN_BOSS_IGGY .. EN_BOSS_KOOPA (boss-03)

daEnBossIggy_c, daEnBossKameck_c and daEnBossKoopa_c (d_en_bossNP, 0x80B34EF0-0x80B45F1F) are native: 403 functions in gm_boss_03.c, structured, their states named from the StateIDs; 62 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 2 course runs.

---

## 2026-12-14 - Claude: stage 6 - the bosses EN_BOSS_KOOPA_DEMO_CAGE .. EN_BOSS_LEMMY (boss-04)

daEnBossKoopaDemoCage_c, daEnBossKoopaDemoKameck_c, daEnBossKoopaDemoPeach_c, daEnBossKoopaJrA_c, daEnBossKoopaJrB_c, daEnBossKoopaJrC_c, daEnBossLarry_c and daEnBossLemmy_c (d_en_bossNP, 0x80B45F20-0x80B59EFF) are native: 443 functions in gm_boss_04.c, structured, their states named from the StateIDs; 84 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

---

## 2026-12-14 - Claude: stage 6 - the bosses EN_BOSS_LUDWIG .. EN_BOSS_WENDY (boss-05)

daEnBossLudwig_c, daEnBossMorton_c, daEnBossRoy_c and daEnBossWendy_c (d_en_bossNP, 0x80B59F00-0x80B73A7B) are native: 632 functions in gm_boss_05.c, structured, their states named from the StateIDs; 131 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 4 course runs.

---

## 2026-12-13 - Claude: fix/jumptable-fallthrough - the panel game's Bowser Jr. tile crash; seven jump tables

**Revealing a Bowser Jr. tile in a Toad house's power-up panel game crashed the game** ("call to
808693D0 which is not a known function start"). The stage-6 structuring left the last case of
a jump table without a break, so it ran into `default:`, which calls the case's own address;
in the original the last case runs on into the code after the table. Seven natives had it:
daMiniGameWireMesh_c (3), daWakiKokoopaFire_c, dWorldCamera_c, daWmSubPlayer_c (all FATAL when
taken) and daEnCoin_c::create (a doubled virtual call). Each gets its break;
tools/check_jumptables.py finds the pattern (7 -> 0). **Verified**: each against its
recompiled original; the Windows compile of the five files clean. HANDOFF_fix-jumptable-fallthrough.md.

**Merged** as a fast-forward onto 1d2da74. Verified on the merged build: the native runs are identical to the 1d2da74 baselines - s_stock_quicksave 59,617 fields (qs_base2), d_no_input 27,830 (abb_d2), s_stock_1-1 34,421 (abb_s1_2), the goal recipe 17,465 - as expected, since only the paths that crashed change; gm_check_frames.py and check_jumptables.py clean (my own scan of all 54 `switch (ctx->ctr)` agrees). The panel game itself needs the user's check (a W1 Toad house, reveal a Bowser Jr. tile). Workers now run
tools/check_jumptables.py before pushing (ASSIGNMENTS.md), beside tools/gm_check_frames.py; the 16
goto-style jump tables (transliterations, nw4r g3d) can't fall through and aren't checked.

---

## 2026-12-13 - Claude: stage 6 - en-01 .. en-09, feature/net-perf, feature/pc-features and fix/profiler-crash merged

The enemy rows en-01 .. en-09, stacked by one worker on 82017b4 (a fast-forward), then three
branches from 82017b4: `feature/net-perf`, `fix/profiler-crash` and `feature/pc-features` (one
conflict, rt_core.c's settings table: both sides kept). 3,309 more functions, 18,831 stage-6
functions in all - every enemy row of d_enemiesNP is done (en-01 .. en-19).

- **The late-frame mistake again:** `tools/gm_check_frames.py` on the merged tree found nine
  natives whose PowerPC body makes its stack frame after a few instructions (en-01, en-02 x4,
  en-04, en-06, en-08, en-09 - the bug behind Roy's endless shake); each is now `GM_FRAME(n)` and
  the checker passes. The workers hadn't run it: ASSIGNMENTS.md now says it in bold.
- **Enemies:** about a third of the new functions (1,135) are reached by no input yet - mostly the
  enemies' later states that need a player's action or a fight won, and deleting destructors -
  so the strict A/B doesn't cover them; the workers' self-tests cover the pure ones. Fields beyond
  dBaseActor_c's stay numeric.
- **feature/net-perf** (the user's list, 2026-12-12): online games at full speed - details in its
  entry below and HANDOFF_net-perf.md. Online builds of this version refuse builds without it
  (the state check's number changed: HELLO's online revision).
- **fix/profiler-crash:** the Windows profiler (settings.ini `profile = 1`) crashed the game: its
  unwinder misread clang's "pop rbp; vzeroupper; ret" epilogues and read past a fiber's stack.
- `runtime/gm_prologue.c` is committed as tools/gm_prologues.py writes it (GM_FRAME natives make
  their own frame, so the script leaves them out; the pc-features worker saw the committed file
  differ from the script's on 82017b4).

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:@<all 18,831>`, 0
differences): s_stock_quicksave 26,380 fields, the goal recipe 9,787, d_no_input 10,886, Roy's
castle 8,511, the 3-tower climb 7,828 (the player lands on block 1 at y -4865 and climbs). With
default settings the merged build is **identical to the 82017b4 baselines**: s_stock_quicksave
44,822 fields (qs_base2), d_no_input 22,885 (abb_d2), s_stock_1-1 28,509 (abb_s1_2) - so the
features and net-perf change nothing the game computes, and the baselines stay valid.
`tools/gm_check_frames.py` clean (after the nine fixes); the Windows compile of every changed
file clean. The course runs, spawn tests, register verifies and self-tests are the enemy
workers'; the online measurements are net-perf's (HANDOFF_net-perf.md).

---

## 2026-12-12 - Claude: feature/net-perf - online games at full speed

**An online game ran at 43-56 fields a second instead of 60**, and a client's frames were late
40-65% of the time (measured: 2-4 copies on an i5-13600K, 55-135 ms round trips, a busy
player). The main cause was the pacing, not the network. The fields run again after a
rollback take real time, and the pacing started again afterwards, so every rollback left
that PC behind real time for good. The others slowed down to match, and a client that fell
8 fields behind ran fields unseen to catch up. Now the pacing keeps its clock through the
re-runs and catches up after them (rt_core.c det_pace): 60 fields a second in every setup.
Rollback states cost 1.3 -> 0.5 ms a field: undo lists only for pages that really changed
(~110 of ~400 written), the unused thread pool not compared, Linux re-protecting in runs.
The 120-field state check hashes only the pages that changed since the last one: 5 -> 0.3 ms
(a new number, so HELLO carries an online revision and different builds refuse each other).
Also fixed: getting the host's game again after an OUT OF SYNC ended the client's game at
once (a stale 30 s timer); the state sent for it (or for joining again) could be one the
host's next rollback changed, so the client went out of sync again after every reload - now
the host takes it once every button before it is in; a client's state check waits for the
host's published fields (a network drop on a check's field gave an OUT OF SYNC for nothing). New: settings.ini `net_perf_log = 1` (a CSV of where each frame's time went;
tools/net_perf.py sums it up), `net_input_delay = -1` (an automatic rollback delay, 0-3;
the default stays 0). Numbers and how they were measured: docs/ONLINE.md "Performance",
HANDOFF_net-perf.md. All state checks identical (including RT_NET_HASH_VERIFY: no stale
page hash); single-player run.hash identical to main_working.

---

## 2026-12-13 - Claude: automatic version, volume, boot click, remotes off

User's list (users ultimate list of ultimate changes.txt), the PC-side items:
- build_windows.bat picks the version by itself: the next patch number when the code changed
  (a fingerprint of what players download), the same for a rebuild; --version X / --ask-version
  by hand. (build.py)
- Volume: master / music / sound effects in settings.ini and Options. Host side only - guest
  memory untouched, run.hash identical. Music = streamed voices (all of NSMBW's BGM is BRSTM).
  (rt_audio.c, rt_ax.c)
- Boot: the keyboard screen's 2 plays SE_SYS_BUTTON_SKIP like the console screen's.
- Wii Remotes off whichever way the game closes: X / Alt+F4, HOME > Wii Menu (OSReturnToMenu now
  closes the PC port), the console window, Windows logging off, exit(); 3 s limit; logged.
- 4:3 mode: proposal only (HANDOFF_pc-features.md) - the user decides.
Hash checks: s_stock_quicksave and d_no_input identical to main_working 82017b4.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_AKOYA .. EN_BEANS_KURIBO (en-01)

daEnAkoya_c, daEnAutoscr_c, daEnBuku_c, daEnBaramakiGesso_c, daEnBarnar_c, daEnBarrel_c, daEnBasa_c and daEnBeansKuribo_c (d_enemiesNP, 0x809A2F60-0x809B1EFF) are native: 338 functions in gm_en_01.c, structured, their states named from the StateIDs; 18 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_BIG_HANACHAN .. EN_BLACK_PAKKUN (en-02)

daEnBigHanachan_c, daEnBigIcicle_c, daEnBigMet_c, daEnBigTogetekkyu_c, daEnBigBlock_c, daEnBigpileLeft_c, daEnBigpileRight_c, daEnBigpileUnder_c, daEnBigpileUpper_c, daEnMortonBigPile_c, daEnBirikyu_c, daEnBirikyuMaker_c and daEnBlackPakkun_c (d_enemiesNP, 0x809B1F00-0x809BEDBF) are native: 353 functions in gm_en_02.c, structured, their states named from the StateIDs; 21 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_BLOCK .. EN_BOUNCE_BALL (en-03)

daEnBlock_c, daEnBlockAngle_c, daEnBlockCloud_c, daEnBlockHatenaPlayer_c, daEnBlockSoroban_c, daEnBlockStaffRoll_c, daEnBlockSwich_c, daEnBlockWater_c, daEnBlueCoin_c, daEnBlur_c, daEnBomhei_c, daEnBoomerangbros_c and daEnBounceBall_c (d_enemiesNP, 0x809BEDC0-0x809CFFAF) are native: 382 functions in gm_en_03.c, structured, their states named from the StateIDs; 50 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_BOYON .. EN_COIN (en-04)

daEnBoyon_c, daEnBkblock_c, daEnBubble_c, daEnBubbleControl_c, daEnCannonBullet_c, daEnCastledoor_c, daEnChikuwa_c, daEnChochinAnkoh_c, daEnChorobon_c, daEnChoropu_c, daEnCliffChikuwa_c, daEnCloud_c, daEnCloudlt_c and daEnCoin_c (d_enemiesNP, 0x809CFFB0-0x809E4E5F) are native: 392 functions in gm_en_04.c, structured, their states named from the StateIDs; 62 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_COIN_ANGLE .. EN_UP_DOKAN_PAKKUN (en-05)

daEnCoinAngle_c, daEnCoinFloor_c, daEnCoinJugem_c, daEnCoinJump_c, daEnCoinVolt_c, daEnCoinWater_c, daEnCoinWind_c, daEnCrasher_c, daEnCrow_c, daEnDokanFPakkunDown_c, daEnDokanFPakkunLeft_c, daEnDokanFPakkunRight_c, daEnDokanFPakkunUp_c, daEnDokanPakkunDown_c, daEnDokanPakkunLeft_c, daEnDokanPakkunRight_c and daEnDokanPakkunUp_c (d_enemiesNP, 0x809E4E60-0x809F565F) are native: 350 functions in gm_en_05.c, structured, their states named from the StateIDs; 93 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_DOOR .. EN_GAKE_NOKO (en-06)

daEnDoor_c, daEnDosun_c, daEnEatJugem_c, daEnEnv_c, daEnFirebros_c, daEnFireBar_c, daEnFireSnake_c, daEnFixationIcicle_c, daEnFruit_c, daEnGabon_c and daEnGakeNoko_c (d_enemiesNP, 0x809F5660-0x80A0414F) are native: 351 functions in gm_en_06.c, structured, their states named from the StateIDs; 41 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_GESSO .. EN_HANACHAN (en-07)

daEnGesso_c, daEnGessoChild_c, daEnGhostJugem_c, daEnGlpole_c, daEnGokubutoBigPileUnder_c, daEnGokubutoBigPileUpper_c, daEnGreenCoin_c, daEnGuraRock_c, daEnGuraYuka_c, daEnGuru_c, daEnHammerBros_c and daEnHanachan_c (d_enemiesNP, 0x80A04150-0x80A15F3F) are native: 400 functions in gm_en_07.c, structured, their states named from the StateIDs; 44 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_HELPOS .. EN_IGAPUKU (en-08)

daEnHelpos_c, daEnHimanBros_c, daEnHnswich_c, daEnIbaramushi_c, daEnIceBros_c, daEnIcicle_c, daEnIgaKuribo_c and daEnIgaPuku_c (d_enemiesNP, 0x80A15F40-0x80A26ABF) are native: 382 functions in gm_en_08.c, structured, their states named from the StateIDs; 13 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

---

## 2026-12-13 - Claude: stage 6 - the enemies EN_ITEM .. EN_JUGEM_BODY (en-09)

daEnItem_c, daEnItemIvy_c, daEnIwao_c, daEnJellyFish_c, daEnJimenBigFpakkun_c, daEnJimenBigPakkun_c, daEnJimenFPakkun_c, daEnJimenPakkun_c, daEnJugem_c and daEnJugemBody_c (d_enemiesNP, 0x80A26AC0-0x80A38A3F) are native: 361 functions in gm_en_09.c, structured, their states named from the StateIDs; 117 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

---

## 2026-12-12 - Claude: fix/3-tower merged - the REL modules' .bss is linked where the code expects it

**Fix: the 3-tower's rotating blocks had no collision (since the first version).** The REL
modules' `.bss` was not where the recompiled code expects it: the game's own loader
(DynamicModuleControl::do_link) puts it at the buffer + fixSize rounded up to 32, link_rels.py (and
so the recompiled code and every native) at fixSize rounded up to 8 - 0x18 bytes apart in d_basesNP
and d_profileNP, 0x10 in d_en_bossNP. Code never noticed, but OSLink relocated the data words that
point into the `.bss` to the game's address, so they pointed past their objects: CAGE_BLOCK's
table of collision-shape lists, so the 3-tower's five cage blocks got nonsense boxes and the player
fell through. The runtime now links each module's `.bss` at the address the code was recompiled for
and checks it (rt_core.c, like the `.text`). Also fixes five death-info-like records (daFooBall_c
and four others in d_basesNP / d_en_bossNP) whose StateID pointers were off the same way. Recipes:
the drop and the climb in tools/ab_inputs/README.md; verified: the player lands on block 1 and
climbs past it into the next chamber; s_stock_quicksave / goal / r_castle_roy / d_no_input native
vs PowerPC identical.

**Merged** as a fast-forward onto a5de874. Verified on the merged build, native vs `RT_GM_VERIFY=orig:@<list>` (15,522 natives): the 3-tower climb 8,982 fields (the player lands on block 1 at y -4865 and climbs into the next chamber), r_castle_roy 8,722, s_stock_quicksave 32,824, the goal recipe 12,682, d_no_input 12,191 - 0 differences; tools/gm_check_frames.py clean; rt_core.c compiles for Windows.

**New baselines:** the fix changes guest memory at the modules' link (boot, field 5) - the words
relocated into a `.bss` and the bytes OSLink zeroes at its ends - so every memory hash differs from
the old baselines (runs/qs_base, abb_s1, abb_d) from field 5 on, while the game plays the same
(the worker compared the old and fixed builds by memory dumps). New baselines from the merged
build's native runs replace them: runs/qs_base2 (s_stock_quicksave, 59,617 lines), abb_d2 (d_no_input, 27,830), abb_s1_2 (s_stock_1-1, 34,421). Anyone comparing against a baseline
recorded before 54cd9d9 must record it again.

---

## 2026-12-12 - Claude: stage 6 - obj-03 .. obj-18 and two fix branches merged

The stage-object rows obj-03 .. obj-18, stacked by one worker on a510baf (a fast-forward), then
`fix/stage6-regressions` and `fix/idle-crash` (both from a510baf, merged cleanly): 5,818 more
functions, 15,522 stage-6 functions in all - every stage-object row is done.

- **The late-frame mistake in the new rows too:** fix/stage6-regressions found natives whose
  PowerPC body makes its stack frame after a few instructions, so `GM_FN` made none and their
  locals overwrote the caller's frame (Roy's endless shake). Its checker,
  `tools/gm_check_frames.py`, run on the merged tree found twelve more in the object rows it
  hadn't seen (obj-06, obj-11 x2, obj-12, obj-13, obj-14 x5, obj-17 x2) - each now `GM_FRAME(n)`;
  the checker passes on the whole tree. Run it on every merge from now on.
- Workers' notes worth keeping: obj-11's daLiftWaterWheel_c::executeState_Move leaves a different
  r29 under the register verify (the strict A/B is identical; not explained); obj-08's daLadder_c
  pointer at +0x404 (1 call in 259, put down to the first run's state); the spawn tests of nine rows
  crash in the PowerPC code too, so those spawns are left out; obj-04 / 05 name a few member-object
  offsets with actor field names (values right).

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:@<all 15,522>`):
s_stock_quicksave identical (38,468 fields, past the save) and identical to its baseline
(32,314); the goal recipe identical (14,959); d_no_input identical (12,762) and identical to its
baseline (24,219); Roy's castle recipe (`r_castle_roy.txt`) identical (11,716) and the quake's
target back to 0 at frame ~6,580 (it stayed 2 before the fix); `tools/gm_check_frames.py` clean;
the Windows compile of every changed file clean. The course runs, spawn tests, register verifies
and self-tests are the workers' (their handoffs).

---

## 2026-12-12 - Claude: stage 6 - the cannon pipes, the castles' boss doors and keys, the Koopalings' castle scenes, Lemmy's balls, the midway flag and the other stage objects at 0x807D5B10 (obj-03)

daWaterBubble_c, daCageBlock_c, daCannonPipe_c, daCastleBossDoor_c, daCastleBossKey_c, daCastleKokoopaDemo1st_c / 2nd_c, daCastleLemmyBall_c, daCastleLemmyThrowBall_c, daChengeBlock_c, daChoropooShadow_c and daChukanPoint_c (d_basesNP, 0x807D5B10-0x807E38AF) are native: 358 functions in gm_obj_03.c, structured, their states named from the StateIDs; 47 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and eight course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects CIRCLE_RIGHT .. AC_FLOOR_HOLE_DOKAN (obj-04)

daCircleRight_c, daDokanCannon_c, daDummyActor_c, daDummyDoor_c, daDummyDoorChild_c, daDummyDoorParent_c, daElasticKinoko_c, daElasticKinokoParent_c, daFallFire_c, daFireBlitz_c, daFireBall_Bros_c, daFireBall_Pakkun_c, daFlagObj_c, daFloorDokanEight_c, daFloorGyration_c and daFloorHoleDokan_c (d_basesNP, 0x807E38B0-0x807F0DAF) are native: 358 functions in gm_obj_04.c, structured, their states named from the StateIDs; 61 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects FLOOR_JR_A .. HAMMER (obj-05)

daFloorJrA_c, daFloorJrB_c, daFloorJrC_c, daFloorJrCMgr_c, daFlydokanDown_c, daFlydokanLeft_c, daFlydokanRight_c, daFlydokanUp_c, daFooBall_c, daFreefall_c, daFreezer_c, daGabonRock_c, daGearGyration_c, daGroupid_c and daHammer_c (d_basesNP, 0x807F0DB0-0x807FD83F) are native: 359 functions in gm_obj_05.c, structured, their states named from the StateIDs; 16 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects HANA_MOUNTAIN .. JR_CLOWN_C (obj-06)

daHanaMountain_c, daHandLight_c, daIceAshiba_c, daIceAshibaRail_c, daIceAshibaWater_c, daIceCube_c, daIceLump_c, daIntermittent_c, daItemKey_c, daIwaoRock_c, daJrClownA_c, daJrClownB_c and daJrClownC_c (d_basesNP, 0x807FD840-0x8080EC4F) are native: 391 functions in gm_obj_06.c, structured, their states named from the StateIDs; 24 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects JR_CLOWN_FOR_JR_C_DEMO .. KAZAN_ROCK (obj-07)

daJrClownForJrCDemo_c, daJrClownForPlayer_c, daJrFire_c, daJrFloorFireMgr_c, daJrFloorFire_c, daKameckForAirshipDemo_c, daKameckForCastleDemo_c, daKameckMagic_c, daKanbanArrow_c, daKatamukiyuka_c, daKawanagare_c, daKazanMgr_c and daKazanRock_c (d_basesNP, 0x8080EC50-0x8081FDBF) are native: 372 functions in gm_obj_07.c, structured, their states named from the StateIDs; 96 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects KERONPA_FIRE .. LADDER (obj-08)

daKeronpaFire_c, daKinokoLift_c, daKinokoLiftParent_c, daKokoopaBall_c, daKokoopaRing_c, daKokoopaSearchFire_c, daKokoopaThreewayBlitz_c, daKoopaFire_c, daKoopaJrForCastleDemo_c, daKoopaShipForAirshipDemo_c, daKoopaShipForCastleDemo_c and daLadder_c (d_basesNP, 0x8081FDC0-0x8082ED6F) are native: 362 functions in gm_obj_08.c, structured, their states named from the StateIDs; 57 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 2 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects LARRY_FIRE .. AC_LIFT_REMOCON_BALANCE (obj-09)

daLarryFire_c, daLastactorStage_c, daLemmyBall_c, daLemmyFoothold_c, daLemmyFootholdMain_c, daLiftBalance_c, daLiftDokan_c, daLiftDownOn_c, daLiftDownOnNormal_c, daLiftFall_c, daLiftHuriko_c, daLiftHurikoCenter_c, daLiftIceSpring_c, daLiftLine_c, daLiftObjbgHMove_c, daLiftObjbgVMove_c and daRemoconBalance_c (d_basesNP, 0x8082ED70-0x8083EAFF) are native: 389 functions in gm_obj_09.c, structured, their states named from the StateIDs; 85 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 4 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects AC_LIFT_REMOCON_BALANCE_CLINCH .. AC_LIFT_SPINROTATION_SYNC (obj-10)

daLiftRemoconBalanceClinch_c, daLiftRemoconSeesaw_c, daLiftRemoconXline_c, daLiftRideHMove_c, daLiftRideOff_c, daLiftRideVMove_c, daLiftRideMove_c, daLiftScales_c, daLiftScalesStep_c, daLiftSeesaw_c, daLiftSlideKinoko_c, daLiftSpinRotation_c and daLiftSpinRotationSync_c (d_basesNP, 0x8083EB00-0x8084E8CF) are native: 362 functions in gm_obj_10.c, structured, their states named from the StateIDs; 151 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects LIFT_TORIDE_ROLL .. CASTLE_LUDWIG_BLITZ_MGR (obj-11)

daLiftTorideRoll_c, daWakilift_c, daWakiliftStep_c, daLiftWaterWheel_c, daEnLw_c, daLiftZenHammer_c, daLiftZenKaitenKanaami_c, daLiftZenKaihei_c, daLiftZenShiro_c, daLiftZenShiroYogan_c, daLiftZenSuisya_c, daLightBlock_c, daLineKinokoBlock_c, daLineSpinLift_c, daLineTrain_c, daCastleLudwigBlitz_c and daLudwigFire_c (d_basesNP, 0x8084E8D0-0x8085CD2F) are native: 353 functions in gm_obj_11.c, structured, their states named from the StateIDs; 45 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects MANHOLE .. MINI_GAME_WIRE_MESH_MGR_OBJ (obj-12)

daManhole_c, daManta_c, daMantaMgr_c, daMantaMgr2_c, daMdActor_c, daMegaHammer_c, daMiddleBgForCastleLudwig_c, daMiddleBGForCastleLudwig_c, daMiniGameBalloon_c, daMiniGameBalloonStick_c, daMiniGameGunBatteryMgr_c, daMiniGameGunBatteryMgrObj_c, daMiniGameKinopio_c, daMiniGameWireMesh_c, daMiniGameWireMeshMgr_c and daMiniGameWireMeshMgrObj_c (d_basesNP, 0x8085CD30-0x8086C8FF) are native: 376 functions in gm_obj_12.c, structured, their states named from the StateIDs; 23 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects MIST_INTERMITTENT .. OBJ_IGGY_WANWAN (obj-13)

daMistIntermittent_c, daMouseHole_c, daMtHanachan_c, daNeedleForKoopaJrB_c, daNextGotoBlock_c, daNiceBoat_c, daNiceCoin_c, daNoboribouObake_c, daNut_c, daObjCenter_c, daObjCenter2_c, daObjClearBlock_c, daObjFruittree_c, daObjGrass_c, daObjIggySled_c and daObjIggyWanwan_c (d_basesNP, 0x8086C900-0x8087C8FF) are native: 350 functions in gm_obj_13.c, structured, their states named from the StateIDs; 98 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects OBJ_KAMECK .. PEACH_CASTLE_SEQUENCE_MGR (obj-14)

daObjKameck_c, daObjKinoko_c, daObjLarry_c, daObjLudwig_c, daObjMorton_c, daObjMoveOnGhost_c, daObjPipeDown_c, daObjPipeLeft_c, daObjPipeRight_c, daObjPipeUp_c, daObjPipeUpNg_c, daObjRoy_c, daObjSeaweed_c, daObjSnow_c, daObjSparks_c, daObjSpinAshiba_c, daObjSpinChild_c, daObjSpinParent_c, daObjWendy_c, daPalmTree_c, daPeachCastleBlock_c and daPeachCastleSequenceMgr_c (d_basesNP, 0x8087C900-0x8088DC8F) are native: 350 functions in gm_obj_14.c, structured, their states named from the StateIDs; 58 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects PEACH_CASTLE_SEQUENCE_MGR_OBJ .. AC_ROT_CANNON (obj-15)

daPeachCastleSequenceMgrObj_c, daPeachForAirshipDemo_c, daPeachForCastleDemo_c, daPowBlock_c, daPropBlock_c, daRemoDoor_c, daRemoLineLift_c, daRemoSlideDoor_c, daReverseblock_c, daRiverBarrel_c, daRiverCoin_c, daRiverItem_c, daRiverLift_c, daRiverMgr_c, daRiverPaipo_c, daRiverPakkun_c, daRiverPuku_c, daRiverStarcoin_c, daRotBarnar_c, daLiftRotationFullChika_c, daLiftRotationFullColor_c, daLiftRotationFullKinoko_c, daHouseLight_c and daRotCannon_c (d_basesNP, 0x8088DC90-0x8089C8DF) are native: 372 functions in gm_obj_15.c, structured, their states named from the StateIDs; 61 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects ROT_DOKAN .. TAG_ENVSOUND (obj-16)

daRotDokan_c, daRotDokanCannon_c, daRotarionGhostParent_c, daShipCannon_c, daShipGear_c, daShipWindow_c, daSinkdokanDown_c, daSinkdokanLeft_c, daSinkdokanRight_c, daSinkdokanUp_c, daSlideBlock_c, daSlipPenguin2Glasses_c, daSlowQuickTag_c, daLightWater_c, daSpana_c, daSpinWire_c, daStand_c, daStrongBox_c and daTagEnvsound_c (d_basesNP, 0x8089C8E0-0x808AC62F) are native: 350 functions in gm_obj_16.c, structured, their states named from the StateIDs; 34 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects TAG_SCROLL .. AC_WAKI_TOBIPUKU (obj-17)

daTagScroll_c, daTagThunder_c, daTagWater_c, daTagWind_c, daTarzanRope_c, daTarzanTsuta_c, daTarzanIvy_c, daTeamPukuPuku_c, daTopBGForCastleLudwig_c, daTorchiLight_c, daTorideKokoopaDemo_c, daUnitChikuwa_c, daUnitRail_c, daUnteiRope_c, daWakiAnkoh_c, daWakiFire_c, daWakiIceAshiba_c, daWakiIceAshibaWater_c, daWakiKeronpa_c, daWakiKiller_c, daWakiKokoopaFire_c, daWakiKoopaFire_c, daWakiParabom_c, daWakiPukuPuku_c, daWakiSearchMagKiller_c, daWakiSlipPenguin2_c and daWakiTobiPuku_c (d_basesNP, 0x808AC630-0x808BB7AF) are native: 362 functions in gm_obj_17.c, structured, their states named from the StateIDs; 68 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: stage 6 - the stage objects WAKI_TOGETEKKYU .. WM_ANCHOR (obj-18)

daWakiTogetekkyu_c, daWakiWoodBox_c, daWallinsectMgr_c, daWarpCannon_c, daWaterBubbleCannon_c, daWaterBubbleParent_c, daWaterLift_c, daWaterMove_c, daWaterXinfinitMove_c, daWaterAllRail_c, daWireCircle_c, daWireFoothold_c, daWireMove_c, daWireRemocon_c, da2DPlayer_c and daWmAnchor_c (d_basesNP, 0x808BB7B0-0x808C83FF) are native: 354 functions in gm_obj_18.c, structured, their states named from the StateIDs; 99 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

---

## 2026-12-12 - Claude: fix/stage6-regressions - Roy's castle kept shaking

**Fix: Roy's castle kept shaking (stage-6 regression).** In 2-castle the rumble of the moving walls
never stopped after Roy's stomp: OBJ_ROY's timer compares against a limit kept in its stack frame,
and the native of fn_2_60090 (obj-02, the ratio helper it calls) wrote its float temporaries into
that frame - its PowerPC body makes its frame after three instructions, gm_prologue.c has no size
for such a frame, so `GM_FN` made none. Fixed with `GM_FRAME(32)`, and the same in the ten other
natives of that shape (obj-01, obj-02, wm-actors-02 / 03 / 04, menu-file, menu-result, scenes-b);
`tools/gm_check_frames.py` finds them. Recipe `r_castle_roy.txt` (README); verified: the recipe
identical to the PowerPC run (18,696 fields), s_stock_quicksave / goal / d_no_input identical,
register verify and self-tests 0 different. `RT_TEST_PEEK` logs memory words in a test run. The
3-tower's rotating blocks (no collision) are reproduced (recipe in the README) but not caused by a
native - still open.

---

## 2026-12-12 - Claude: fix/idle-crash - the 3-22 idle crash was the machine's; the crash report checks the code

**The crash after ~108 minutes idle (0.1.101, image+0x33744CE reading 0x185009BA8) has no
software cause.** The faulting instruction is the rip-relative load of `.refptr.gm_psq_last_`
in sStateMethod_c::executeStateMethod's GM_FN prologue (dSys_c::execute -> dRemoconMng_c::execute
-> the remote's state machine, every frame); its address is fixed by the code (0x145009BA8),
and the CPU read 0x40000000 past it (bit 30) - a hardware error (the user's CPU is an
i5-13600K, Raptor Lake). The idle and the remote's periodic disconnect / reconnect were
coincidence. The Windows crash report now prints the registers and the code bytes at the
crash compared with the exe file, so such a report is settled from the log.
**Verified**: rt_plat_win.c's Windows compile clean; the Linux A/B binary is unchanged (the
file isn't in it). HANDOFF_fix-idle-crash.md has the symbolized stack and the evidence.

---

## 2026-12-11 - Claude: stage 6 - en-10, en-11, wm-actors-03 and wm-actors-04 merged (the world map's actors done)

Four more rows, each from 8608447, merged one after another: 1,444 more functions, 9,704 stage-6
functions in all. With wm-actors-03 / 04 the world map's own map actors are done too - with the
earlier rows, now the whole world map. Both transliterations are 8608447's less every line the
branches deleted (checked against a fresh union of the deletions: 4,879 and 8,884 lines). The two
world-map rows made the same `hle_` switches in the shared world-map files (merged cleanly); one
more call by plain symbol (gm_da_wm_actors_b.c: dCsSeqMng_c's FUN_80915600, which wm-actors-04
lists) switches to its `hle_` entry. The verify list is read from a file
(`RT_GM_VERIFY=orig:@<file>`).

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:@<all 9,704>`):
s_stock_quicksave identical (37,090 fields, past the save) and identical to its baseline
(32,314); the goal recipe identical (14,250); d_no_input identical (13,408) and identical to its
baseline (24,219); the Windows compile of every changed file clean. The course runs and directed
tests' A/Bs are the workers'.

---

## 2026-12-11 - Claude: stage 6 - wm-actors-03: the world map's fortresses, Koopalings, Hammer Bros. and the other map actors (`gm_da_wm_actors_b.c`)

**Nineteen world-map actor classes are the game's own code** (364 functions of d_basesNP
0x808EF8E0-0x808FCB5F, gm_da_wm_actors_b.c): WM_SWITCH, WM_TERESA, WM_TOGEZO, WM_TORIDE, WM_TOWER,
WM_TREASURESHIP, WM_YOGANPILLAR, WM_BOSS_BASE and the eight WM_BOSS_* (Iggy, Kamek, Larry, Lemmy,
Ludwig, Morton, Roy, Wendy), WM_BROS, WM_CS_W3_PALM and WM_DIRECTOR. Register-exact and
structured (no gotos); 71 functions moved out of gm_bs_bases.c. RT_TEST_WMACTOR loads archives
from other directories (`WorldMap/cobX`). The script converter no longer drops a poll when it
merges a polled edge into a condition.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 364>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, the goal recipe, RT_TEST_WMACTOR and Worlds 3 / 8
identical (40,095 / 46,283 / 23,457 / 32,608 / 27,273 / 20,007 / 19,705 fields); register verify
over 5.8 million calls (the double run's animation / draw-entry / cutscene differences only);
self-test wmactorsb 78 functions, 50,602 calls, 0 different.

**Open:** WM_TOWER / WM_TREASURESHIP have no archive (unused); the cutscene code.

---

## 2026-12-11 - Claude: stage 6 - wm-actors-04: the world map's enemies and the stage actors after them (`gm_da_wm_actors_c.c`)

**Seventeen classes are the game's own code** (368 functions of d_basesNP 0x808FCB60-0x8091579F,
gm_da_wm_actors_c.c): the world map's WM_IBARA, WM_JUGEM, WM_KOOPA_CASTLE, WM_KURIBO, WM_PAKKUN,
WM_PAKKUNHEAD, WM_PUKU, WM_SURRENDER and WM_CS_SEQ_MNG, WM_PLAYER's remaining functions, and the
stage's YOGAN_INTERMITTENT, AC_YOSHI_EGG, YOSHI_FIRE, AC_ENDING_MAIN, ZOOM_PIPE / _DOWN and CAMERA.
Register-exact and structured (no gotos); 102 functions moved out of gm_bs_bases.c. With
wm-actors-01..04 every world-map actor unit of d_basesNP is native.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 368>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, the goal recipe, RT_TEST_SPAWN and Worlds 5 / 8
identical (54,978 / 38,859 / 19,753 / 26,697 / 19,753 / 16,209 / 15,361 fields); register verify
over 6.2 million calls (the double run's animation / draw-entry / cutscene-queue differences
only); self-test wmactorsc 80 functions, 72,532 calls, 0 different.

**Open:** the ending and the white flag are not reached by an input; the cutscene code.

---

## 2026-12-11 - Claude: stage 6 - en-10: eight d_enemiesNP units, EN_JUMPDAI .. EN_KERONPA (`gm_en_10.c`)

- **Stage 6: en-10 - eight more d_enemiesNP units decompiled (352 functions, 9 profiles).**
  `runtime/gm_en_10.c`: daEnJumpdai_c, daEnJumpPuku_c, daEnKaitenHoudai_c, daEnKanibo_c,
  daEnKanitama_c, daEnKanon_c (EN_KARON / EN_BIGKARON), daEnKanonHead_c, daEnKeronpa_c. 17
  functions moved out of gm_en_enemies.c, the rest were recompiled only. Register-exact,
  structured (no gotos). One call into en-11's range goes by address, so either merge order
  builds. Directed test `RT_TEST_EN10` (spawns from 3-35's trampolines), self-test en10.
  Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input and fourteen
  course / spawn runs; register verify 83 functions (second-run artifacts only); self-test
  19,800 calls, 0 different. HANDOFF_en-10.md.

---

## 2026-12-11 - Claude: stage 6 - en-11: nine d_enemiesNP units, EN_KILLER .. EN_LARGE_KURIBO (`gm_en_11.c`)

- **Stage 6: en-11 - nine more d_enemiesNP units decompiled (360 functions, 14 profiles).**
  `runtime/gm_en_11.c`: daEnKiller_c (the four Bullet Bill profiles), daEnKild_c (the three Bill
  Blaster profiles), daEnKingKiller_c, daEnKoopadoor_c, daEnKopone_c, daEnKuribo_c,
  daEnLandBarrel_c, daEnLargeBarnar_c, daEnLargeKuribo_c. 35 functions moved out of
  gm_en_enemies.c, the rest were recompiled only. Register-exact, structured (no gotos).
  Directed test `RT_TEST_EN11` (spawns from 3-2's first Bill Blaster), self-test en11. Verified:
  strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input and twenty-three course / spawn
  runs; register verify 114 functions (second-run artifacts only); self-test 18,300 calls,
  0 different. HANDOFF_en-11.md.

---

## 2026-12-10 - Claude: stage 6 - en-12 .. en-15, wm-actors-01 and wm-actors-02 merged

Six more rows, each from d9802fe, merged one after another: 2,086 more functions, 8,260 stage-6
functions in all. The enemy rows each moved functions out of gm_en_enemies.c and the world-map
rows out of gm_bs_bases.c: both transliterations are now d9802fe's less every line
the branches deleted (checked against a fresh union of the six branches' deletions: 15,750 and
6,695 lines, identical to the merged files). Two calls by plain symbol to functions another row
now lists switch to their `hle_` entries (gm_en_14.c: fn_3_D0650; gm_da_wm_kinoko.c:
fn_2_15F8C0).

- **gm_verify.c**: `RT_GM_VERIFY=orig:@<file>` (and `count:@`, `@` alone) reads the list from a
  file, commas or newlines - the list of every stage-6 function is 95 KB now, near the 128 KB an
  environment variable can hold; the buffer grows to 1 MB.
- New directed tests: `RT_TEST_WMACTOR` (world-map actors created by a Toad house; leave its
  execute fn_2_16B4B0 out of an `orig:` list), `RT_TEST_EN12` .. `RT_TEST_EN15` (enemy spawns).

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:<all 8,260>`):
s_stock_quicksave identical (35,595 fields, past the save) and identical to its baseline
(32,314); the goal recipe identical (14,360); d_no_input identical (13,027) and identical to its
baseline (22,457 compared); the Windows compile of every changed file clean; `count:@<file>`
checked to read the whole list. The course runs and directed tests' A/Bs are the workers'.

---

## 2026-12-10 - Claude: stage 6 - wm-actors-01: the world map's courses, castles, pipes and map enemies (`gm_da_wm_actors_a.c`)

**Eighteen world-map actor classes are the game's own code** (374 functions of d_basesNP
0x808C8400-0x808D78CF, gm_da_wm_actors_a.c): WM_ANTLION / _MNG, WM_BOARD, WM_BUBBLE, WM_CANNON,
WM_CASTLE, WM_CLOUD, WM_COURSE, WM_DANCE_PAKKUN, WM_DOKAN, WM_DOKANROUTE, WM_GHOST, WM_GRID,
WM_HANACHAN, WM_ISLAND, WM_ITEM, WM_KILLER and WM_KILLERBULLET. Register-exact and structured (no
gotos); 81 functions moved out of gm_bs_bases.c.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 374>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, the goal recipe and Worlds 5 / 6 identical (38,045 /
37,900 / 18,303 / 24,205 / 16,099 / 14,579 fields); register verify over 2.4 / 2.2 / 2.8 million
calls (the double run's animation / draw-entry / list differences only); self-test wmactorsa 75
functions, 119,465 calls, 0 different.

**Open:** the antlion, its manager and the board are reached by no input; the cutscene code.

---

## 2026-12-10 - Claude: stage 6 - wm-actors-02: the world map's Toad houses, Toad, Bowser Jr. and the airship (`gm_da_wm_kinoko.c`)

**The world map's Toad houses, the Toad balloon, Toad, Bowser Jr. and the airship are the game's
own code** (147 functions of d_basesNP 0x808D78D0-0x808DE62F, gm_da_wm_kinoko.c): the profiles
WM_KINOBALLOON, WM_KINOKO_1UP / _BASE / _RED / _STAR, WM_KINOPIO, WM_KOOPAJR and WM_KOOPASHIP.
Register-exact and structured (no gotos); 37 functions moved out of gm_bs_bases.c. New directed
test `RT_TEST_WMACTOR` (creates a world-map actor on the map, its archive loaded first).

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 147>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, RT_TEST_WMACTOR and the goal recipe identical (38,800
/ 40,888 / 19,904 / 21,980 / 28,876 fields); register verify over 74 entries (the double
run's draw-entry / animation / sound-handle differences only); self-test wmkinoko 31 functions, 17,541
calls, 0 different.

**Open:** the cutscene code (Toad's and Bowser Jr.'s cutscene commands, the airship's) is reached
by no input.

---

## 2026-12-10 - Claude: stage 6 - en-12: thirteen d_enemiesNP units, EN_LIFT_BURANKO .. EN_MET (`gm_en_12.c`)

- **Stage 6: en-12 - thirteen more d_enemiesNP units decompiled (382 functions, 16 profiles).**
  `runtime/gm_en_12.c`: daEnLiftBuranko_c, daEnLiftHammerBros_c, daEnLiftRemoconTrpln_c,
  daEnLiftRotHalf_c, daEnLiftZenToge_c, daEnLineBirikyu_c, daEnMadopu_c, daEnMameKuribo_c,
  daEnManholeChoropu_c, daEnMaruta_c, daEnMaxUe_c (the four EN_MAX_UE profiles), daEnMechaKoopa_c,
  daEnMet_c. 23 functions moved out of gm_en_enemies.c, the rest were recompiled only.
  Register-exact, structured (no gotos). Directed test `RT_TEST_EN12` (spawns from 1-5's
  EN_MAX_UE actors), self-test en12. Verified: strict A/B identical on s_stock_quicksave,
  s_stock_1-1, d_no_input and fourteen course / spawn runs; register verify 56 functions
  (second-run artifacts only); self-test 19,500 calls, 0 different. HANDOFF_en-12.md.

---

## 2026-12-10 - Claude: stage 6 - en-13: ten d_enemiesNP units, EN_MIDDLE_KURIBO .. EN_OBJ_POL_NEEDLE_UD (`gm_en_13.c`)

- **Stage 6: en-13 - ten more d_enemiesNP units decompiled (396 functions, 20 profiles).**
  `runtime/gm_en_13.c`: daEnMiddleKuribo_c, daEnMistMan_c, daEnMouse_c, daEnNetNokoLR_c /
  daEnNetNokoUD_c (the climbing Koopas), daEnNoko_c (the Koopa Troopa), daEnObakedoor_c,
  daEnObjBlock_c (the six object block profiles), daEnOP_c and the six needle classes built on it.
  94 functions moved out of gm_en_enemies.c, the rest were recompiled only. Register-exact,
  structured (no gotos; one function written by hand). Directed test `RT_TEST_EN13` (spawns from
  1-20's Koopas), self-test en13. Verified: strict A/B identical on s_stock_quicksave,
  s_stock_1-1, d_no_input and eleven course / spawn runs; register verify 102 functions
  (second-run artifacts only); self-test 27,300 calls, 0 different. HANDOFF_en-13.md.

---

## 2026-12-10 - Claude: stage 6 - en-14: thirteen d_enemiesNP units, EN_OBJ_POL_TORIDE .. EN_TOGEPUKU (`gm_en_14.c`)

- **Stage 6: en-14 - thirteen more d_enemiesNP units decompiled (413 functions, 17 profiles).**
  `runtime/gm_en_14.c`: daEnObjPolToride_c, daEnObjRotationBlock_c, daEnOnewayGate_c, the pair
  objects (daEnPairObjChild_c, daEnPairObjChildToride_c, daEnPairObjParent_c), daEnParaBomhei_c,
  daEnPataBlock_c, daEnPataKuribo_c (Paragoomba), daEnPataMet_c (EN_PATAMET / EN_BIG_PATAMET),
  daEnPata_c (Paratroopa), daEnPolter_c and daEnPuku_c (EN_PUKUPUKU, EN_MIDDLE_PUKU, EN_PUKUCOIN,
  EN_TOGEPUKU). 67 functions moved out of gm_en_enemies.c, the rest were recompiled only.
  Register-exact, structured (no gotos). Directed test `RT_TEST_EN14` (spawns from 1-4's cheep
  cheeps), self-test en14. Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1,
  d_no_input and fifteen course / spawn runs; register verify 90 functions (second-run artifacts
  only); self-test 35,100 calls, 0 different. HANDOFF_en-14.md.

---

## 2026-12-10 - Claude: stage 6 - en-15: fifteen d_enemiesNP units, EN_PUKUPUKU_PARENT .. EN_RULETBLOCK (`gm_en_15.c`)

- **Stage 6: en-15 - fifteen more d_enemiesNP units decompiled (374 functions, 16 profiles).**
  `runtime/gm_en_15.c`: daEnPukuPukuParent_c, the rail polygons (daEnRailPolyChild_c,
  daEnRailPolyIce_c, daEnRailPolyParent_c, daEnRailPoly_c), daEnRedRing_c and daEnRedcoin_c,
  daEnRemoconCannon_c, daEnRemoconTorimochi_c, daEnReverse_c, daEnLrStopUp_c (EN_LR_STOP_UP /
  _DW), daEnRotBlock_c, daEnRotPakkun_c, daEnRotarionGhost_c and daEnRouletBlock_c. 19 functions
  moved out of gm_en_enemies.c, the rest were recompiled only. Register-exact, structured (no
  gotos). Directed test `RT_TEST_EN15` (spawns from the x-36 courses' LR stops), self-test en15.
  Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input and nine course /
  spawn runs; register verify 64 functions (second-run artifacts only); self-test 25,500 calls,
  0 different. HANDOFF_en-15.md.

---

## 2026-12-09 - Claude: stage 6 - en-16: the ceiling spiny, the Pokey, the Cooligan, the snake block and the Star Coin (`gm_en_16.c`)

- **Stage 6: en-16 - eight more d_enemiesNP units decompiled (364 functions, 10 profiles).**
  `runtime/gm_en_16.c`: daEnSakasaTogezo_c (the ceiling spiny), daEnSanbo_c / daEnSanboEl_c /
  daEnSanboParts_c (the Pokey and its segments), daEnSlipPenguin_c, daEnSlipPenguin2_c (Cooligan),
  daEnSnakeBlock_c and daEnStarCoin_c (EN_STAR_COIN, _LINE, _VOLT). 25 functions moved out of
  gm_en_enemies.c, the rest were recompiled only. Register-exact, structured (no gotos). Directed
  test `RT_TEST_EN16` (spawns from 2-5's Pokey), self-test en16. Verified: strict A/B identical on
  s_stock_quicksave, s_stock_1-1, d_no_input and eleven course / spawn runs; register verify 95
  functions (second-run artifacts only); self-test 23,400 calls, 0 different. HANDOFF_en-16.md.

Merged as a fast-forward (the worker merged e40c7d6 into the branch first). Verified on the merged build against `RT_GM_VERIFY=orig:<all 6,174 stage-6 functions>`:
s_stock_quicksave identical (43,049 fields, past the save) and identical to its baseline
(32,314); the goal recipe identical (17,506); d_no_input identical (16,936) and identical to its
baseline (24,219); the Windows compile clean.

---

## 2026-12-09 - Claude: stage 6 - profile, obj-01, obj-02, en-17, en-18 and en-19 merged

Six more rows from 9d0d6e0 (obj-02 stacked on obj-01), merged one after another: 1,572 more
functions, 5,810 stage-6 functions in all. en-17's worker stopped at a usage limit after pushing;
its branch is complete (its handoff's verification and open items are filled in).

- **The merge:** the three enemy rows each moved functions out of the enemy transliteration
  gm_en_enemies.c; the first resolution kept only their E() lines' removal, so a follow-up commit
  takes every line the three deleted (5,557 + 2,349 + 204, disjoint) - no moved body is left. The
  build lists and hle_funcs.txt take every section. One call by plain symbol to a function obj-01
  now lists switches to its `hle_` entry (gm_en_17.c: fn_2_4B7E0).

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:<all 5,810>`):
s_stock_quicksave identical over the whole input (55,103 fields, the save included) and identical
to its baseline (32,314); the goal recipe identical (21,012); d_no_input identical (18,196) and
identical to its baseline (24,219); the Windows compile of every changed file clean. The course
runs and directed tests' A/Bs are the workers' (their handoffs).

---

## 2026-12-09 - Claude: stage 6 - en-17: fifteen d_enemiesNP units, the giant skewers .. the pipe spawner (`gm_en_17.c`)

- **Stage 6: en-17 - fifteen more d_enemiesNP units decompiled (360 functions, 17 profiles).**
  `runtime/gm_en_17.c`: the giant skewers (EN_SUPER_BIGPILE_LEFT / _RIGHT), daEnSwitchdoor_c,
  daEnSyncroBarnar_c (the fire burners), daEnTarzanrope_c, daEnTeresa_c (EN_TERESA and
  EN_BIG_TERESA: the Boos), daEnTestman_c, daEnTobiPuku_c, daEnTogeMet_c (spike top),
  daEnTogeTekkyu_c (spiked ball), daEnTogezo_c (spiny), daEnToridedoor_c (the tower boss's door),
  daEnTrplnWall_c, daEnUnizoo_c (EN_UNIZOO and EN_UNIRA: the sea urchins) and
  daEnDokanWakidashi_c (the pipe spawner). 82 functions moved out of gm_en_enemies.c, the rest were
  recompiled only. Register-exact, structured (no gotos). Directed test `RT_TEST_EN17`, self-test
  en17. Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input and fifteen
  course runs; register verify 105 functions (second-run artifacts only); self-test 16,500 calls,
  0 different. HANDOFF_en-17.md.

---

## 2026-12-09 - Claude: stage 6 - en-18: twelve d_enemiesNP units, daEnWakiIgaPuku_c .. daEnWhiteBlock_c (`gm_en_18.c`)

- **Stage 6: en-18 - twelve more d_enemiesNP units decompiled (355 functions).**
  `runtime/gm_en_18.c`: daEnWakiIgaPuku_c (EN_WAKI_IGAPUKU), daEnWakiJugem_c (EN_WAKI_JUGEM,
  Lakitu's spawner), daEnWalkPakkun_c (EN_WALK_PAKKUN), daEnWallinsect_c (EN_WALLINSECT),
  daEnWanWan_c (EN_WANWAN, the chain chomp) and daEnWanPile_c (EN_WANWAN_PILE, its stake),
  daEnBlockHelp_c (EN_BLOCK_HELP, the Super Guide block), daEnWaterBubbleBullet_c,
  daEnWaterPaipo_c, daEnWaterPakkun_c (the spitting piranha), daEnWaterstream_c and
  daEnWhiteBlock_c. 30 functions moved out of gm_en_enemies.c, the rest were recompiled only.
  Register-exact, structured (no gotos); names from the profiles, StateIDs, PTMFs and vtable slots,
  helpers by address with their calls. Directed test `RT_TEST_EN18` (spawns beside player 1 from
  4-1's water stream). Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1,
  d_no_input and twelve course runs; register verify 113 functions (second-run artifacts only);
  self-test en18 25,800 calls, 0 different. HANDOFF_en-18.md.

---

## 2026-12-09 - Claude: stage 6 - en-19: d_enemiesNP's last units, the turning fences, the boxes, the arrow sign, the zoom (`gm_en_19.c`)

- **Stage 6: en-19 - d_enemiesNP's last units decompiled (66 functions).** `runtime/gm_en_19.c`:
  daEnWrturn_c (EN_WIRE_TURN / EN_BIG_WIRE_TURN, the castles' turning fences: the collision
  callback that takes a player's punch, the Wait / Move states, the caught players' and actors'
  moves, the big fence's background tiles), daEnWoodBox_c (EN_WOODBOX, the wooden and iron boxes:
  their physics callbacks, the fall and its quake, the break), daEnYajirushi_c (EN_YAJIRUSHI, the
  arrow sign - no course places it) and daEnZoom_c (EN_ZOOM, 2-5's zoom zone). The two static
  inits moved out of gm_en_enemies.c, the rest were recompiled only. Register-exact, structured (no
  gotos), names from the StateIDs, the profiles and the vtable slots, the rest by use. Directed
  tests `RT_TEST_EN19` (spawns beside player 1, archives queued) and `RT_TEST_EN19_TURN` (the
  fences turn on their own), both from 4-castle. Verified: strict A/B identical on
  s_stock_quicksave, s_stock_1-1, d_no_input and six course runs (4-castle with and without the
  hooks, the big fence, 4-tower, 4-airship, 2-5); register verify 40 functions, only second-run
  artifacts (polls, sound handles); self-test en19 3,300 calls, 0 different. HANDOFF_en-19.md.

---

## 2026-12-09 - Claude: stage 6 - obj-02: the barrel, the wind tag, Bowser Jr.'s bomb, the boomerang, the boss demos' actors .. (`gm_obj_02.c`)

daBlockOneUp_c, daBlockTaru_c, daBlockWindTag_c, daBombJrC_c, daBoomerang_c, daBossKameckDemo_c, daBossKoopaBGEffect_c, daBossKoopaDemo_c, daBossKoopaJrDemo_c, daBossKoopaRubble_c, daBossKoopaScaffold_c, daBranch_c and daBrosIceball_c (d_basesNP, 0x807C0E70-0x807D5B0F) are native: 373 functions in gm_obj_02.c, structured, their states named from the StateIDs; 97 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and nine course runs.

---

## 2026-12-09 - Claude: stage 6 - obj-01: the background liquids, the coin battle's actors, the music blocks and the other stage objects up to BLOCK_LIGHT (`gm_obj_01.c`)

daBGpolygon_c (AC_BG_WATER / LAVA / POISON / SAND / CLOUD / MOYA), daAutoScroolSwich_c, dAwa_c,
daBarnarMgr_c, daBattleGame_c, daBattleKinopio_c, daBattleItem_c, daBeltNeedle_c, daBgCenter_c,
daBgmInterlockingDummyBlock_c and its manager, daBigShell_c, daBigHanaMgr_c, daCopyRight_c,
daBlockCoin_c, daBlockGroup_c and daBlockLight_c (d_basesNP, 0x807B40B0-0x807C0E6F) are native:
350 functions in gm_obj_01.c, structured, their 33 states named from the StateIDs; 47 moved out of
the transliteration. `RT_TEST_SPAWN` creates any profile beside player 1 in a course (the
archive loaded first if asked). Strict A/B identical on quicksave / 1-1 / no input / goal and
eleven course runs.

---

## 2026-12-09 - Claude: stage 6 - profile: d_profileNP's game code (`gm_profile.c`)

- **Stage 6: profile - d_profileNP's game code decompiled (68 functions).** `runtime/gm_profile.c`:
  the profile list's prolog / epilog hooks (initProfile, finalizeProlog / finalizeEpilog),
  dControllerInformation_c (the "hold the Wii Remote sideways" screen) and dYesNoWindow_c (the
  yes / no and OK windows: save, quick save, return to the map, hint movies; its 8 states and the
  module's state-template copies). Names from NSMBW-Decomp, this version's offsets. All were
  recompiled only. Register-exact, structured (jump tables as compares, compare chains as
  if / else). Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1 and d_no_input;
  self-test profile 3,600 calls, 0 different; register verify only poll-count artifacts. HANDOFF_profile.md.

---

## 2026-12-06 - Claude: stage 6 - the other menus, the scenes and wm-progress merged

Eight more branches, stacked by one worker on 0711f0d (menu-windows, menu-mode-model, menu-multi,
menu-result, menu-select-stock, scenes-a, scenes-b, then wm-progress): a fast-forward, no
conflicts. With them every menu and scene row is native and structured (no gotos) - 2,232 more
functions, 4,238 stage-6 functions in all; the transliteration gm_bs_bases.c lost the 28,764 lines
they moved out. wm-progress is partial: its save-progress hook works but doesn't reach the world
map's open items (its notes). Each worker's notes in `HANDOFF_<row>.md`.

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:<all 4,238>`):
s_stock_quicksave identical over the whole input (54,413 fields, the save included) and identical
to its baseline (32,314); the goal recipe identical (21,635); d_no_input identical (22,339) and
identical to its baseline (24,219); the Windows compile of every changed file clean. The directed
tests' A/Bs are the workers' (their handoffs).

**Correction:** the 2026-12-04 / 12-05 entries call the world map "whole" - its core is (the
DOL region, the player, the map, the sub players, the objects between them), but its own map
actors (WM_ANTLION .. WM_KOOPASHIP, WM_SWITCH .. WM_BOSS_*, WM_IBARA .. WM_SURRENDER; about 1,250
functions in d_basesNP) are still transliterated or recompiled only. They are rows wm-actors-01..04
of the next set (the coordination notes), with the stage objects, the enemies and the bosses.

---

## 2026-12-06 - Claude: stage 6 - RT_TEST_PROGRESS, a save-progress hook for the world map (wm-progress, partial)

`RT_TEST_PROGRESS=<n>` unlocks worlds 1-n and clears worlds 1-(n-1) in the current save before the
world map opens (with `RT_TEST_WORLD=n`). It changes the map's progress code (no first-entry
cutscene, cleared courses) but does not yet reach the map enemies' modes, the manta, the stop
marker or 0x800FCCA0. Strict A/B identical.

---

## 2026-12-06 - Claude: stage 6 - the stage and world-map scenes' REL parts, the world select, the world-map camera and menus (scenes-b)

dScStage_c's and dScWMap_c's REL parts, dWorldSelect_c, dWorldSelectGuide_c, dWorldCamera_c and
dCourseSelectManager_c (d_basesNP, 0x80923C20-0x80932F6F) are native: 390 functions in
gm_scenes_b.c, structured, their 48 states named from the StateIDs; 142 moved out of the
transliteration (wm-coverage's RT_TEST_WORLD / RT_TEST_PLAYERS with them). `RT_TEST_WMMENU=<frames>`
walks the world map's menus and the world select. Strict A/B identical on quicksave / 1-1 / no
input / goal and with the tests.

---

## 2026-12-06 - Claude: stage 6 - the title, course-in, results, World 9 demo, game over and movie scenes (scenes-a)

dOtasukeInfo_c, dScGameSetup_c, dScMulti_c, dScResult_c, dScWorld9DeMo_c, dScAutoSelect_c,
dScCrsin_c, dScGameOver_c, dScMovie_c, dScRestartCrsin_c and dScSelect_c (d_basesNP,
0x809160F0-0x80923C1F) are native: 488 functions in gm_scenes_a.c, structured, their 51 states
named from the StateIDs; 144 moved out of the transliteration; the four GAME_SETUP functions
rt_gamesetup.c overrides stay its. `RT_TEST_SCENE=<profile>[,<at>[,<param>]]` sends the title to
any scene. Strict A/B identical on quicksave / 1-1 / no input / goal and with the test on four
scenes.

---

## 2026-12-06 - Claude: stage 6 - the players' choice, the menus' background, the credits' count, the item stock, THE END and the time-up (menu-select-stock)

dSelectPlayer_c, dSequenceBG_c, dStaffCreditScore_c, dStockItem_c, dStockItemShadow_c, dTheEnd_c
and dTimeUp_c (d_basesNP, 0x807ABE20-0x807B40AF) are native: 280 functions in
gm_menu_select_stock.c, structured (one function by hand), their 32 states named from the
StateIDs; 74 moved out of the transliteration. `RT_TEST_STOCK=<frames>[,<at>]` creates the
credits' count, THE END and the time-up and walks the five state classes' states. Strict A/B
identical on quicksave / 1-1 / no input / goal and with the test.

---

## 2026-12-06 - Claude: stage 6 - the multiplayer results (menu-result)

dPointResultDateFile_c, dPointResultDateFileFree_c and dPointResultMulti_c (d_basesNP,
0x807A3F90-0x807ABE1F) are native: 242 functions in gm_menu_result.c, structured, their 40 states
named from the StateIDs; 3 moved out of the transliteration. `RT_TEST_RESULT=<frames>[,<at>]`
creates the results in the title and walks their states once. Strict A/B identical on quicksave /
1-1 / no input / goal and with the test.

---

## 2026-12-06 - Claude: stage 6 - the multiplayer course select, the players' screen and the Super Guide's questions (menu-multi)

dMultiCourseSelect_c, dMultiCourseSelectContents_c, dNumberOfPeopleChange_c and dOtehonClear_c
(d_basesNP, 0x80798960-0x807A3F8F) are native: 281 functions in gm_menu_multi.c, structured, their
44 states named from the StateIDs; 25 moved out of the transliteration; the six players'-screen
functions rt_gamesetup.c overrides stay its. `RT_TEST_MULTI=<frames>` creates a course select and
walks the four classes' states. Strict A/B identical on quicksave / 1-1 / no input / goal and with
the test.

---

## 2026-12-06 - Claude: stage 6 - the mode select and the hint movies' menu (menu-mode-model)

dModeSelect_c and the model play classes - dModelPlayManager_c, dModelPlayBase_c,
dModelPlayDate_c, dModelPlayArrow_c, dModelPlayGuide_c (d_basesNP, 0x80790490-0x8079895F) - are
native: 299 functions in gm_menu_mode_model.c, structured (the manager's jump table as a switch),
their 39 states named from the StateIDs; 31 moved out of the transliteration.
`RT_TEST_MODEMODEL=<frames>[,<at>]` creates the hint movies' menu and walks its states. Strict
A/B identical on quicksave / 1-1 / no input / goal and with the test.

---

## 2026-12-06 - Claude: stage 6 - the info, letter and message windows and the Toad houses' mini games (menu-windows)

dInfoWindow_c, dLetterWindow_c, dMessageWindow_c, dMiniGameCannon_c and dMiniGameWire_c
(d_basesNP, 0x80789850-0x8079048F) are native: 252 functions in gm_menu_windows.c, structured,
their 37 states named from the StateIDs; 30 moved out of the transliteration.
`RT_TEST_WINDOWS=<frames>` walks the windows' states and creates and walks the two mini games.
Strict A/B identical on quicksave / 1-1 / no input / goal and with the test.

---

## 2026-12-05 - Claude: stage 6 - the first menus merged (menu-charchange, menu-coin-course, menu-file)

Three parallel branches from e2b17b1 (with the user's own commit dae7b88 on main_working in
between): the character select, the Star Coin screen / continue / course clear / world map menu
/ time up, and the file select / title / pairing / game over - 964 functions, 2,006 stage-6
functions in all. Merged one after another; each branch moved functions out of the
transliteration gm_bs_bases.c, so that file is taken from e2b17b1 without all three sides'
moved functions (734), and the build lists and hle_funcs.txt take all three sections. Each
worker's notes in `HANDOFF_menu-charchange.md`, `HANDOFF_menu-coin-course.md`,
`HANDOFF_menu-file.md`.

- **gm_verify.c**: `RT_GM_VERIFY=count:<list>` (from two of the branches, identical): runs the
  natives once and counts which of the listed an input reaches. The list buffer grows from 16 KB
  to 128 KB and a name's key from 96 to 512 characters: the list of every stage-6 function is
  23,819 characters now, and 80 listed names are longer than the old key held (such a name was
  never matched, so its native always ran even in an `orig:` run).
- New directed tests (inert without their variable; tools/ab_inputs/README.md):
  `RT_TEST_CHARSEL`, `RT_TEST_MENUS`, `RT_TEST_FILESEL`, `RT_TEST_LIVES`.

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:<all 2,006>`, the
whole list now matched): s_stock_quicksave identical over the whole input (53,222 fields, the
save included - the workers' 480-s runs stopped before it) and identical to its baseline
(32,314); the goal recipe identical (21,066); d_no_input identical (21,279) and identical to
its baseline; the Windows compile of every changed file clean. The directed tests' A/Bs are the
workers' (their handoffs).

---

## 2026-12-05 - Claude: stage 6 - the file select, its cards, the title, the pairing screen and the game over (menu-file)

dDateFile_c, dDemoMessage_c, dDrawGame_c, dEasyPairing_c, dEventOpeningTitle_c, dFileSelect_c and
dGameOver_c (d_basesNP, 0x8077CB20-0x8078984F) are native: 454 functions in gm_file_select.c,
structured, their 75 states named from the StateIDs; 139 moved out of the transliteration. The
title's opening check stays rt_menu.c's. `RT_TEST_FILESEL=<frames>` walks the file select's and
the pairing screen's states, `RT_TEST_LIVES=<n>` makes a death a game over. Strict A/B identical on
quicksave / 1-1 / no input / goal and with both tests.

---

## 2026-12-05 - Claude: stage 6 - the Star Coin screen, the continue, the course clear, the world map's menu and the time up (menu-coin-course)

dCollectionCoin_c, dCollectionCoinBase_c, dCollectionCoinDate_c, dContinue_c, dCourseClear_c,
dCourseSelectMenu_c and dCourseTimeUp_c (d_basesNP, 0x80773F70-0x8077CB1F) are native: 312
functions in gm_coin_course.c, structured, their states named from the StateIDs; 131 moved out of
the transliteration. `RT_TEST_MENUS=<frames>` opens the screens the stock menus don't;
`RT_GM_VERIFY=count:<list>` counts which natives an input reaches. Strict A/B identical on
quicksave / 1-1 / no input / goal and with the test.

---

## 2026-12-05 - Claude: stage 6 - the character select's layout classes (menu-charchange)

dCharacterChangeIndicator_c, dCharacterChangeSelectArrow_c, dCharacterChangeSelectBase_c and
dCharacterChangeSelectContents_c (d_basesNP, 0x8076D8C0-0x80773F6F) are native: 198 functions in
gm_char_change.c, structured (no gotos), their states named from the StateIDs; 101 moved out of the
transliteration. The roster's overrides (rt_chars.c) and the game setup's (rt_gamesetup.c) stay
theirs. `RT_TEST_CHARSEL=<frames>` walks player 1's card through the base's states; strict A/B
identical on quicksave / 1-1 / no input / goal and with the test.

---

## 2026-12-05 - Claude: stage 6 - wm-rel-objects, wm-restructure, wm-coverage and wm-names merged

Four more parallel branches, each from 6aefd7f, merged without conflicts (wm-rel-objects a
fast-forward, then the other three). The world map's last REL objects (149 functions), the last
PowerPC-branch gotos out of the world-map natives, three directed test hooks for the code no
input reached, and names for the 261 placeholder-named REL functions. 1,042 stage-6 world-map
functions in all. Entries below; each worker's notes in `HANDOFF_wm-rel-objects.md`,
`HANDOFF_wm-restructure.md`, `HANDOFF_wm-coverage.md`, `HANDOFF_wm-names.md`.

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:<all 1,042>`):
s_stock_quicksave identical over the whole input (43,576 fields, the save included) and identical
to its baseline (32,314); the goal recipe identical (10,728); d_no_input identical (20,371) and
identical to its baseline; s_stock_1-1 with all three hooks at once (`RT_TEST_WORLD=3
RT_TEST_PLAYERS=4 RT_TEST_YOSHI=1`) identical (15,680; the hooks take effect from field 757).

**Open:** reached by no input even with the hooks: dWmEnemy_c's 15 modes, daWmManta_c,
daWmStop_c, the World 2+ cutscenes, dWmLib's 0x800FCCA0 and the scene classes' 0x80101F00 -
they are created only from save progress the stock save doesn't have (a save that has played
World 2+, or a hook that writes the course completion first); 105 of the 261 new names are
marked "probably".

---

## 2026-12-05 - Claude: stage 6 - the world map's REL players and map named

The 261 placeholder-named functions of gm_da_wm_map.c, gm_da_wm_player.c and gm_da_wm_subplayer.c
have names and comments (by use, NSMBW-Decomp's where it has one; "probably" where only the calls
were read), and their main fields are named #defines. Code unchanged (the objects are byte-identical).

---

## 2026-12-05 - Claude: stage 6 - directed tests for the world map: RT_TEST_YOSHI / RT_TEST_WORLD / RT_TEST_PLAYERS

Three test hooks, inert without their variable: `RT_TEST_YOSHI=<color>` starts player 1 on a Yoshi
(dYoshiMdl_c now runs and verifies), `RT_TEST_WORLD=<1-9>` opens that world's map whatever the save
says, `RT_TEST_PLAYERS=<2-4>` puts players 2..n in the game (the sub players walk). 44 world-map
natives and 37 of dYoshiMdl_c that no input reached now run; strict A/B identical with every hook
and on quicksave / 1-1 / no input / goal.

---

## 2026-12-05 - Claude: stage 6 - the last gotos out of the world-map natives

gm_wm_curve.c, gm_wm_connect.c (dWmConnect_c's construction and lookups), gm_wm_enemy.c's walk and
gm_wm_csvdata.c's name lists have no PowerPC-branch gotos any more: 14 functions restructured by the
script the REL classes used, two by hand. Code only; verified the same way (strict A/B on
quicksave / 1-1 / no input / goal identical, register verify, the five self-tests).

---

## 2026-12-05 - Claude: stage 6 - the world map's objects - note block, Peach, Peach's castle, sand pillar, sinking ship, small cloud, start point (d_basesNP; `gm_da_wm_objects.c`)

**The world map's objects are the game's own code** (149 functions of d_basesNP
0x808E3710-0x808E876F, gm_da_wm_objects.c): the note block, Peach, Peach's castle, the sand pillar
(with its nine states), the sinking ship, the small cloud and the start point. Register-exact and
structured by the same scripts as the other world-map REL classes; 17 functions moved out of
gm_bs_bases.c.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 149>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (36,307 / 16,449 / 17,761 / 21,734
fields); register verify over Peach's castle and the start point (the double run's animation /
draw-entry / poll differences only); self-test wmobjs 9,600 calls, 0 different.

**Open:** the objects of World 2+ maps are reached by no input.

---

## 2026-12-04 - Claude: stage 6 - wm-dol-actors, wm-player and wm-map-sub merged (the whole world map)

Three more parallel branches, stacked (wm-dol-actors, then wm-player, then wm-map-sub) on
73d8458, each merged with main_working before pushing: a fast-forward here, no conflicts.
With them the world map's DOL region (0x800F2AD0-0x80106DEC) is all native and decompiled, and
d_basesNP's daWmPlayer_c, daWmMap_c and the sub players too (484 more functions; 893 stage-6
world-map functions in all). Entries below; each worker's notes in `HANDOFF_wm-dol-actors.md`,
`HANDOFF_wm-player.md`, `HANDOFF_wm-map-sub.md`.

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:<all 893>`):
s_stock_quicksave identical (41,008 fields) and identical to its baseline (32,314); the goal
recipe identical (14,957); d_no_input identical (27,957) and identical to its baseline (24,219);
the Windows compile of every changed file clean.

**Open** (from the handoffs): dYoshiMdl_c is reached by no input (no Yoshi on World 1; a hook
after dInfo_c::startGame or a recorded Yoshi play would); the code World 1 with one player
doesn't run - the sub players, daWmStop_c, daWmManta_c, daWmPlayer_c's star path and the cutscene
commands World 1 doesn't play (a save with more worlds open, a multi-player input); names - about
260 of the REL functions keep "(by use)" names; the units between 0x808E3710 and 0x808E876F
(WM_NOTE, WM_PEACH, WM_PEACH_CASTLE, WM_SANDPILLAR, WM_START, ...) are the next world-map REL
classes.

---

## 2026-12-04 - Claude: stage 6 - daWmMap_c, daWmManta_c, daWmSubPlayer_c, daWmStop_c (d_basesNP; `gm_da_wm_map.c`, `gm_da_wm_subplayer.c`)

**The world map actor and the other players are the game's own code** (204 functions of
d_basesNP: daWmMap_c with daWmManta_c in its unit, gm_da_wm_map.c; daWmSubPlayer_c with daWmStop_c
and the players' shared walking code, gm_da_wm_subplayer.c). Register-exact and structured, by
the same scripts as wm-player; 57 functions moved out of gm_bs_bases.c. A bug in the structuring
script (a tail inlined into a nested block with a `return`) was found by the strict A/B and fixed;
the earlier branches' code is unaffected.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 204>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (26,091 / 12,665 / 14,374 / 18,534
fields); register verify 54 functions reached, 502,239 calls (44 clean; the rest RNG / draw-entry / poll double-run differences); self-tests wmmap2 / wmsub 27 functions, 8,100 calls, 0 different.

**Open:** names (most "by use"); the code World 1 with one player doesn't run (the sub players).

---

## 2026-12-04 - Claude: stage 6 - daWmPlayer_c's REL functions (d_basesNP; `gm_da_wm_player.c`)

**The world map's player is the game's own code** (154 functions, d_basesNP linked
0x809027D0-0x8090CE1C, gm_da_wm_player.c; its DOL functions came with wm-dol-actors): create /
execute / draw, the 12 procs, the walk along the points, the cutscene commands (two switches over
them), the players' list. Register-exact and structured: converted from the recompiled bodies,
restructured by script - the jump tables as C switches, forward jumps out of nested code as
guard flags -, one function by hand; 82 functions moved out of gm_bs_bases.c.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 154>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (30,771 / 14,663 / 15,722 / 18,374
fields); register verify 91 functions reached, 2.25 million calls (74 clean), the differences all the double run of the per-frame code
(animations, cutscenes, the shadow); self-test wmplayer2 25 entries, 8,700 calls, 0 different.

**Open:** names - most functions are named by address ("by use"); the cutscene commands World 1
doesn't play are reached by no input.

---

## 2026-12-04 - Claude: stage 6 - the world map's last DOL units - dWmObjActor_c, dWmPath_c, dYoshiMdl_c, daWmMap_c / daWmPlayer_c's DOL parts (`gm_wm_*.c`, `gm_yoshi_mdl.c`)

**The rest of the world map's DOL region is the game's own code** (126 functions, DOL
0x800FD590-0x80101598): dWmObjActor_c's getters and the route material names before them
(gm_wm_obj_actor.c), dWmPath_c and the map actors' demo steps (gm_wm_path.c), dWmViewClip_c and
dYoshiMdl_c - the Yoshi model, which lives in this region - (gm_yoshi_mdl.c), daWmMap_c's and
daWmPlayer_c's DOL functions with their units' static objects (gm_wm_map.c, gm_wm_player.c).
Register-exact and structured: converted from the recompiled bodies by a script, restructured by
a second one (no PowerPC-branch gotos; 12 functions by hand), then named. The converter now keeps
stack locals of r14-r31 (12 in these bodies). gm_wmc_worldmap.c, the old transliteration, is gone:
its last 90 functions moved here.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 126>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (28,476 / 14,081 / 14,982 / 18,657
fields); register verify 51 functions, 1.18 million calls, the only differences the demo step's poll counts (a second-run
artifact); self-tests wmobj / wmpath / yoshimdl / wmmap / wmplayer, 65 entries, 1.15 million verified calls, 0 different.

**Open:** dYoshiMdl_c's model code and daWmPlayer_c's star / rumble path are reached by no input.

---

## 2026-12-04 - Claude: stage 6 - dWmConnect_c whole, and the world map's curve after dWmSeManager_c (`gm_wm_connect.c`, `gm_wm_curve.c`)

DOL 0x800F2AD0-0x800F32F0 and 0x80105FD0-0x80106DEC, 26 functions native: dWmConnect_c's
construction (create from the CSV data and the map model: the 192 points, their neighbours by
direction, the links' route actions, the course numbers; the lookups by name) - with wm-connect,
the whole class in gm_wm_connect.c -, d_wm_actor.cpp's static destroy, and the unit after
dWmSeManager_c: a curve through control points sampled by distance (by use: a cubic per segment,
the end points extrapolated; used by the map objects of d_basesNP and the boss module). 8 moved
out of gm_wmc_worldmap.c. Written by converting the recompiled bodies with a script and naming
them; tools/gm_prologues.py covers 0x800F2A60-0x800F32F0 now.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<wm-connect's and these 193>`; register-exact
verify): s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (39,325 / 19,502 / 13,511 / 12,110 fields);
self-tests 103 entries (wmcurve new), 1.98 million verified calls, 0 different but a NaN's sign in
a scratch register on random data.

**Open:** see below.

**Merged into main_working** (on top of the three parallel branches): one call by plain symbol to
dWmLib's GetCourseNoFromPointName, now listed, switched to its `hle_` entry (gm_wm_connect.c,
twice); gm_wmc_worldmap.c and hle_funcs.txt rebuilt from main_working with the 8 functions
moved. Verified on the merged build against `RT_GM_VERIFY=orig:<all 409 stage-6 world-map
functions>`: s_stock_quicksave identical (36,608 fields) and identical to its baseline (32,314);
the goal recipe identical (13,285); d_no_input identical (23,354) and identical to its baseline;
the Windows compile clean. Follow-up: gm_wm_curve.c and dWmConnect_c's part 1 keep the PowerPC
branches as gotos (converted by a script, then named) - restructuring them like gm_wm_se.c is
open (an open row in the local coordination notes).

---

## 2026-12-04 - Claude: stage 6 - three parallel branches merged (the world map's DOL classes)

The first stage-6 work done in parallel: agent 1 (its own session, branch `stage6/wm-connect`)
and two helpers of the coordinating session (dWmLib; the scene classes) each decompiled a range
of the world map's DOL code from 65ddba1; merged here, 383 functions in all (entries below; each
worker's notes in `HANDOFF_wm-connect.md`, `HANDOFF_wm-lib.md`, `HANDOFF_scene-classes.md`).
The assignments are kept in local coordination notes beside the user's checkout (not in the repo).

- **The merge:** gm_wmc_worldmap.c rebuilt from 65ddba1 without the 162 functions the three
  moved out (51 + 49 + 62); the build lists and hle_funcs.txt take all three sections. Each
  branch was built without the others' lists, so five calls by plain symbol to functions another
  branch now lists switch to their `hle_` entries (gm_wm_demo_actor.c: getPointDir; gm_wm_enemy.c:
  GetCourseTypeFromCourseNo, GetCurrentPlayResultStatus x2, dCsSeqMng_c::FUN_801017c0;
  gm_wm_lib.c: fn_800F7400 in fn_800FCDA0's tail call).

**Verified on the merged build** (strict A/B against `RT_GM_VERIFY=orig:<all 383>`):
s_stock_quicksave identical (33,140 fields) and identical to its baseline (32,314); the goal
recipe (1-1 cleared, the world map, 1-2) identical (12,820); d_no_input identical (23,851) and
identical to its baseline (24,219); the Windows compile of every changed file clean.

---

## 2026-12-04 - Claude: stage 6 - the world map scene's DOL classes decompiled (`gm_sc_stage.c`, `gm_wm_scene.c`, `gm_wm_effect.c`)

The DOL stretch 0x801015A0-0x80103E20: 96 functions native, 62 of them moved out of the
transliteration gm_wmc_worldmap.c.

- **runtime/gm_sc_stage.c** (new): dProf_getName, dScRestartCrsin_c::startTitle (and the way to the
  title), dScStage_c's DOL functions - the loop type and the x-position wrap, setChangePosFunc, the
  course's name lists, the word list, setCollectionCoin, the four replay players of the title's
  demos (create, play, unload, createReplayDataHeap, the replay file names, the random table),
  the counts, and setNextScene (after a course: the title, the free modes' results / game over,
  the ending, the world map); the unit's static object. setNextScene's entry stays rt_lyt.c's (it
  logs the exit) and calls the native.
- **runtime/gm_wm_scene.c** (new): dCsSeqMng_c (the cutscene sequence's cut, its name and
  argument, the requests), dScWMap_c's DOL functions (the next world-map scene, the CS_W%X names,
  the course types, the world map's state from / to the save game, the "all cleared" flags),
  dWmBgmSync_c (the world map's animations in step with the music: getAnmRate, the frames); each
  unit's static object.
- **runtime/gm_wm_effect.c** (new): dWmEffectManager_c (85 effect entries: create / init /
  destroy, the frame, playEffect / endEffect, the entries, the effect names) and the two small
  helpers after it (a timed sine wave, a path follower; by use).

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 96>`; register-exact verify):
- s_stock_quicksave identical (39,976 fields) and identical to the stage-6 baseline; d_no_input
  (the title's replays) identical (27,576) and identical to its baseline;
- register verify over 58 of them on s_stock_quicksave: 0 differences but one second-run artifact
  (setTitleReplayRandomTable shuffles with the game's random numbers);
- self-tests 38 x 300 (scstage, wmscene, wmeffect): 0 differences.

**Open:** the goal run not repeated on the final binary; not reached by our inputs: the sine
wave's start / step and the path follower's movement (self-test only, or not at all), the word
list's add.

---

## 2026-12-04 - Claude: stage 6 - the world map library, dWmLib, decompiled (`gm_wm_lib.c`)

The world map's library of static functions: the whole unit, 121 functions native,
0x800F9270-0x800FD570 (with the unit's static object and its destructor). 49 of them were in
the transliteration gm_wmc_worldmap.c and moved here.

- **runtime/gm_wm_lib.c** (new): route and point names ("R" + start + end, the course of a
  point name, the Toad house points), the course numbers and types, the map actors of points,
  screen positions and quarters, the courses' open / clear (normal, secret, Super Guide) /
  first-clear / failed status in the save file and the play result, the course-cleared update,
  the Toad houses at the start point, the airship (here, anchored, gone), the enemies' revival
  counts, directions between points and their vectors, model nodes, the box around the map
  player, each world's last course, the random course of each world (kept in dInfo_c, picked
  with dGameCom::rndInt among its cleared courses), the save file's continue point, the unit's
  static object. Names from NSMBW-Decomp where they exist (the IsCourse* / Get* family,
  CheckIfSinglePlayer, getPointDir, getModelNodePos ...), otherwise "(by use)".
- A self-test, RT_GM_SELFTEST=wmlib (run on the world map's first GetClearStatus): the queries
  over random worlds, courses, point / route names, vectors and directions on the real save
  file, the world number random (put back).
- gm_wm_se.c: three calls by the hle names of now-listed functions.

**Verified:** strict A/B against `RT_GM_VERIFY=orig:<the unit>` on s_stock_quicksave identical (40,538 fields), and identical to the stage-6 baseline; register-exact verify 0 differences in every function reached; self-test 73 x 200 0 differences.

**Open:** the random course of a world (0x800FCBB0 and its helpers) appears only with 1-2
cleared, one player and the world's tower cleared - no input clears a tower, so the pick
(0x800FCCA0 with dGameCom::rndInt) runs in no test (its counting / search helpers
are in the self-test); fn_800FD390 (a flag table at 0x80429F50) is in no test; the view box's
along-z cases only by the self-test.

---

## 2026-12-04 - Claude: stage 6 - the world map's points, routes and enemies: dCsvData_c, dWmDemoActor_c, dWmEnPath_c, dWmEnemy_c and dWmConnect_c's lookups decompiled (`gm_wm_csvdata.c`, `gm_wm_demo_actor.c`, `gm_wm_enemy.c`, `gm_wm_connect.c`)

DOL 0x800F32F0-0x800F926C, 167 functions, all native: the end of d_wm_connect.cpp (dWmConnect_c's
point lookups) and all of d_wm_csvdata.cpp, d_wm_demo_actor.cpp, d_wm_en_path.cpp and
d_wm_enemy.cpp, each unit with its static object (`gm_wm_unit.h`). 51 of them were in the
transliteration gm_wmc_worldmap.c and 16 (the dCsvData_c getters, 11 on as plain GM_HLE, 5 off)
in gm_d_wm.c; they moved here.

- **runtime/gm_wm_csvdata.c**: dCsvData_c, the world map's point / route data - RouteInfoInit,
  ReadCsvData (W<n>/pointW<n>[a].csv and routeW<n>[a].csv from the RouteInfo archive, field by
  field: the point's name and type names - 30 point types and 10 enemy types, "anchor<x|y><n>" -,
  the points / routes a regular or secret exit opens, the route animations; the sub-routes' names,
  actions (Shift-JIS names) and flags), addKeyPoint / SetRouteInfo (the map model's "K" / "R"
  nodes, each route's points found by a depth-limited search over the sub-routes, counted then
  appended, reversed), the getters.
- **runtime/gm_wm_demo_actor.c**: dWmDemoActor_c, the base of the map's cutscene actors - the jump
  (parabola parameters level or not, the demo jump with its scale ramp), turn and arrival tests,
  the shadow model, the ground height on a route, the cutscene manager's queries. Its float code
  follows the PowerPC instruction for instruction.
- **runtime/gm_wm_enemy.c**: dWmEnemy_c, the base of the map's enemies - the path set-up and the
  enemy info, the modes (a member-function-pointer table), the wait / walk to the next point (stop
  and through points), the chase of a walking player, the hits (star / cutscene), the cutscene
  commands (walk, anger, lose, chase), the BGM dance sync, the walk sound and effect.
- **runtime/gm_wm_connect.c**: dWmConnect_c::GetPointFromIndex and the neighbour lookups;
  dWmEnPath_c, an enemy's path over the points (init by names, stepping and turning at the ends).

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 167>`; register-exact verify):
s_stock_quicksave (39,467 fields), s_stock_1-1 (19,286), d_no_input (18,260) and the goal recipe
(14,177: 1-1 cleared, the world map, 1-2) identical; register verify over 84 functions reached
(7.1 million calls): 0 differences but second-run artifacts in ModelCalc / execute (poll counts:
the doubled animation / frame), DrawShadow (its draw entry registered twice) and csCommand /
doWalk (sound / effect handles); self-tests 89 entries (wmconnect, wmenpath, wmcsv, wmdemo,
wmenemy), 2,040,774 verified calls, 0 different.

**Open:** dWmConnect_c's first 11 functions (0x800F2AF0-0x800F3270) are outside this range and not
native; reached by no input (and not pure enough for the self-test): dWmEnemy_c's wait-walk,
anger, lose / star-lose, chase and BGM-dance modes and their virtuals' tail calls (they need a map
whose enemy walks or a lose / anger cutscene: World 2+ after a clear, a star), demoJump,
getCurrentPointInfo, IsRandomWalk, GetNextIndex, the base `IsPlayerComing`; and the
recursive route searches only by the A/B's map loads.

---

## 2026-12-03 - Claude: stage 6 - the world map's sounds, dWmSeManager_c, decompiled (`gm_wm_se.c`)

The world map's sound-effect manager (1,596 bytes, made by the world map scene): all 34
functions native, 0x80103E40-0x80105FB0 (with the unit's static object and its destructor).
Eight of them were in the transliteration gm_wmc_worldmap.c and moved here (destroy, both
playSound, stop, the entry allocation, the free-entry search, the "not playing" query, the
static init).

- **runtime/gm_wm_se.c** (new): create / init / destroy and the destructors; the sound objects
  (a SndObjctPly per player and a fifth, "index 4", the map's object, two 2D objects); the update
  - each object at its player's screen position (player 1's and index 4's at the map player,
  index 4 at 0 while 0x8042A19E is 1, the others at the walkers shown), the 3D-controlled
  volume, priority and pan of the sounds playing (inlined four times in the game: one helper
  here, called with the registers each copy uses), the map's object at the world's actor, then
  the active entries; an entry's frame (its position from two sources or a vector followed;
  hold / start by kind); hold, the footsteps, playSound (2D objects, the map's object, the audio
  manager, stop), stop, the entries (take, end, search); the tables - the sound archive id of each
  of the 120 world-map sounds (78-83 by world), the kind of a sound (which object plays it), the
  held sounds, the player kinds.
- **RT_TEST_WMSE**=`frame,sound[;...]` (new, a directed test): playSound(sound, the map player's
  position, 0) at those frames from the update, before it, in the native and the PowerPC runs
  alike (our inputs start none of the kinds 2-6). Inert without the variable; with it, the
  first update's frame is logged.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the class>`; register-exact verify):
- s_stock_quicksave: identical (33,783 fields), and identical to the stage-6 baseline;
  s_stock_1-1 and d_no_input against their baselines: identical;
- with 28 sounds of every kind (2D, the map's, the per-world ones, the audio manager's, stop, the
  kinds that play nothing) by `RT_TEST_WMSE` on the world map: identical (11,322 fields);
- verify over those: 0 differences in the tables, the entries, stop, the query and the update /
  entry frames but the poll counts and handle slots where a second run starts or holds a sound
  again (update, the entry frame, playSound, hold, the footsteps, the start's tail call). Left
  out of RT_GM_VERIFY: create, init, the destructors and the static init (they allocate / free /
  register);
- self-test 12 x 300 (the tables over every index and world 1-9, the entries' allocation, end
  and search on a scratch manager): 0 differences.

**Open:** not reached by any input: playSound at a position from fn_800FC4F0 (0x801051D0), the
SndObjctPly hold / start tail calls through the vtable (0x80104FB0, 0x80104FC0, 0x80105F30) and
0x801051C0; 0x80105410 and 0x80105530 only in the self-test.

---

## 2026-12-03 - Claude: stage 6 - the speech bubbles, dfukidashiManager_c / dfukidashiInfo_c, decompiled (`gm_fukidashi.c`)

The game's own speech bubbles (the button hints over the players' heads): the manager
dfukidashiManager_c (2,616 bytes, a dBase_c; 12 functions, 0x80156EA0-0x80157360) and the bubble
dfukidashiInfo_c (572 bytes, four in the manager; 45 functions, 0x800B14E0-0x800B2850, and its
static init 0x800B28F0) - all 57 native. (The module's gm_d_fukidashi.c /
gm_d_fukidashi_info.c went with the module; this is a new file on the game's code. The state IDs'
own functions 0x800B2860-0x800B28C0 stay in gm_state_ids.c.)

- **runtime/gm_fukidashi.c** (new): the manager - construction (the layout resources, the four
  bubbles), create / execute (not while the game is stopped) / draw / delete, show (by index),
  the bubbles' timers and exit flag by player and hint, dInfo_c's "seen" flags; the bubble -
  construction and destructors, create (fukidashiInfo_16: its animations, groups, pictures,
  text boxes), execute, draw; over its player (or its Yoshi, or a position it follows) with the
  offset by character and power-up; the player's colours (three tables made on first use); the
  hint's message (written when it changes); the clip for 4:3; the states StartWait,
  OnStageStart (the hand picture by the hint), Move (the timer; 1-1's first hint stays until it
  is set; "seen" kept) and Exit; set(player, kind) with its loop animation by kind; the state
  templates and the static init.
- **RT_TEST_BUBBLE**=`frame,player,kind[;...]` (new, a directed test): dGameCom::showFukidashi
  called at those frames from the manager's execute, before it, in the native and the PowerPC
  runs alike - no input of ours reaches a bubble (the stock 1-1, 1-2, 1-3 runs show none).
  Inert without the variable.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the classes>`; register-exact verify):
- with bubbles shown (`RT_TEST_BUBBLE`, the stock 1-1 input to the level, then standing): in
  1-1 (kinds 1, 3, 8, 12, 20) identical (12,735 fields); in 1-2 (`RT_WARP=0,1,0,255`, kinds 3,
  12, 20, 8) identical (13,870); in 1-2 with kind 20 first, which times out and leaves (Exit),
  identical (13,910);
- verify over those: 0 differences in every function reached (set, the offset, the position,
  the colours, the message, all four states, the templates) but where a second run must differ:
  the colours' first-use tables, the state changes, the animations' poll counts. Left out of
  RT_GM_VERIFY: the constructors, create, draw, delete and the destructors (run twice they
  double-list), and the manager's / the bubble's execute (they advance the animations);
- the goal run (the 1-1 input + RT_TEST_POS): identical (13,075 fields); s_stock_1-1,
  d_no_input and s_stock_quicksave against the stage-5 baseline: identical;
- self-test 4 x 300 (the manager's timers, the offset, the Move state's timer setup).

**Open:** a bubble from the game itself (they come from course objects, the player's carrying /
Yoshi code and multiplayer: no input reaches one), and more than one bubble at a time.

---

## 2026-12-03 - Claude: stage 6 - the in-game HUD, dGameDisplay_c, decompiled (`gm_game_display.c`)

The game's own dGameDisplay_c (1,444 bytes, a dBase_c): all 59 functions native,
0x801576E0-0x80159E70 and its static init 0x80159F10 (the state IDs' own functions
0x80159E80-0x80159EE0 stay in gm_state_ids.c). (The module's gm_d_gamedisplay.c went with the
module; this is a new file on the game's code.)

- **runtime/gm_game_display.c** (new): construction (the layout, the level effect, the state
  manager) and the destructors; create - the layout and its panes, the numbers, which boxes are
  shown by the play mode / course / ALT_MODE (by use: the staff roll), the Star Coins collected
  before, the boxes' places kept and moved in the free modes; execute - the coin box's
  animation, the state, the animations, a player behind a box (the boxes fade to 70 and back),
  the 1-up waits; draw; the setters (lives with the 1-up effect and the grey-out at 0, coins with
  the 100-coin effect, time, score with its two-frame wait, the Star Coins); the states
  ProcMainGame, ProcMainPause, ProcGoalSettleUp (the time counted into the score, ten seconds a
  frame, or in ALT_MODE with the coins) and ProcGoalEnd; the file's sFStateMgr_c / sFStateFct_c
  templates and the static init.
- The four HUD functions gm_pf_family.c had (draw's free, setBoxPositions, setCoin, the static
  init) moved here; gm_py_mng.c calls the `hle_` names of setLives / setScore / setStarCoins.

**Verified** (strict A/B, baselines as for daPyDemoMng_c: the same binary with
`RT_GM_VERIFY=orig:<the class>`; and register-exact verify, RT_GM_VERIFY_REGS=1):
- the goal (the stock 1-1 input + `RT_TEST_POS=5500,4600,-480`): identical (11,493 fields:
  the course with the HUD, the goal's counting and wait, the world map, 1-2 started); the same
  with a pause in the course (Plus at 93.3 s and 96.5 s): identical (14,467 fields);
- verify over the goal: 0 differences in the setters, execute's parts and the leaves; the
  goal-state functions (they count the timer and the score) and the executor forwarding into
  them differ only as a second run must. Left out of RT_GM_VERIFY: the constructors, create,
  draw and the destructors - run twice they put the layout / effect / state in a list twice and
  the game stops (noted in the file);
- s_stock_1-1, d_no_input and s_stock_quicksave against the stage-5 baseline: identical (24,033,
  24,219, 32,314 fields; the quick save's wiimj2d.sav byte-identical);
- self-test 6 x 300 (the states' leaves).

**Open:** no input reaches a Star Coin collected (its effect, the ALT_MODE vanish), ALT_MODE
itself, a player at 0 lives (the grey-out and back), the free modes' box positions, a player
behind a box, or the 100-coin effect - checked against the PowerPC by reading only.

---

## 2026-12-03 - Claude: stage 6 - the players' demo manager, daPyDemoMng_c, decompiled (`gm_py_demo.c`)

The game's own daPyDemoMng_c (152 bytes): all 51 functions native, 0x8005B3A0-0x8005D7C0,
the file's static object included. (The module's gm_py_demo.c went with the module; this is a
new file on the game's code.)

- **runtime/gm_py_demo.c** (new): construction and init; execute and its modes - the goal (the
  pole order by height with the ground below the lowest one and the heights to stand at, the
  jump off, the landing, the walk away one by one every 10 frames, the music's ending, the
  not-goal timer that stops the players who missed the pole), the course clear (the fireworks
  after 6 seconds, then the next scene: the cutscene the first time a castle / the 3-4 goals are
  cleared, else the world map), the fortress and castle control demos (modes 4 and 5); the
  fireworks from the timer's digits and each shot (a random colour, never the last one's; the
  big one last); the players' centre; the course-out list and the order into the next area
  (the ones who left first, the others at random places after them; daPyMng_c's course-in list
  from it). The compiler's 8-at-a-time std::copy_backward / fill parts, which a 4-slot list
  can't reach, stop with rt_fatal (as gm_py_mng.c's).
- gm_d_player_base.c calls `hle_clearDemoNo` / `hle_checkDemoNo` (the `_8005D...` symbols are
  gone now that the class is in hle_funcs.txt).

**Verified** (register-exact verify, RT_GM_VERIFY_REGS=1, and strict A/B; the baselines are the
same binary with `RT_GM_VERIFY=orig:<the class>`, which runs the PowerPC versions):
- the goal - s_stock_1-1 doesn't reach it on stock (Mario dies at the first Goombas), so the
  stock 1-1 input up to the level, right held, a jump every 0.8 s and `RT_TEST_POS=5500,4600,-480`
  (the pole is at x 6704): goal, course clear, the world map, 1-2 started - A/B identical (8,581
  fields); verify of all 26 functions reached, 0 differences but poll counts in the ones that
  start music / scenes (they can't run twice the same way);
- the order into a new area - `RT_WARP=0,0,1,3` (1-1's bonus room, entered by its pipe):
  setCourseInList, checkDemoNo, turnNextDemoNo - A/B identical; verify 0 differences but r7
  of setCourseInList (rndInt's seed: the second run gets the next number);
- s_stock_1-1, d_no_input and s_stock_quicksave against the stage-5 baseline: identical (22,419,
  24,219 and 31,442 fields; the quick save's wiimj2d.sav byte-identical);
- self-test 14 x 300 (the lists, the modes, the demo numbers on a scratch manager).

**Open:** no input reaches the fireworks (one player: only when the pole grab, fn_80050E60, sets
+66 - a player virtual, slot 224; by the speech bubble it hides, likely riding Yoshi; more
players: the timer's last two digits the same), the fortress / castle control demos, flag 96 (fn_8005D6B0) or
the order with more than one player - their code was checked against the PowerPC by reading
only. (In stock, in_4p.txt plays one player.)

---

## 2026-12-03 - Claude: stage 6 - the save file's thread, dNandThread_c, decompiled (`gm_nand.c`)

The game's own dNandThread_c (128 bytes, an mOSThread): all 24 functions native,
0x800CEC10-0x800CFBE0. (The module's gm_d_nand.c went with the module; this is a new file on the
game's code.)

- **runtime/gm_nand.c** (new): the constructor (the file as the save manager has it now, built
  in a 16 KB aligned stack frame) and the destructors; create (one priority above the caller's,
  started); the five commands from the game thread (taken only when the thread is idle); the
  thread's loop - native, blocking in OSWaitCond on its fiber like the PowerPC code - and what
  it runs: the existence check (wiimj2d.sav and banner.bin), the space check (3 blocks, 2
  inodes), the save (a safe file, then the banner: created in /tmp, title and subtitle from the
  messages, picture and icon from the save_banner archive, moved into the title's folder), the
  load (its size, "SMNE" and every CRC checked), the delete; setResult (the NAND library's
  results to the game's 0-8, through the PowerPC jump table).
- **runtime/gm_aligned.h** (new): the 32-byte aligned frame, shared with gm_save_mng.c (which
  now calls the thread's functions by their hle_ names).
- Self-test: `RT_GM_SELFTEST=nand` (setResult over every NAND result and past both ends;
  checkCRC on a randomised buffer whose CRCs the game's own CRC function makes right in two
  rounds of three, one byte changed after that in one of six). setResult and checkCRC are only
  called from this file now (native to native), so the self-test is what checks them.

Verified: strict A/B identical on s_stock_quicksave over all 32,314 baseline fields (boot's
checks and load, the quick save, the temp save) - and the wiimj2d.sav and banner.bin the native
thread wrote are byte-identical to the original's; d_no_input identical; self-test 4 x 300
clean; the leaves the PowerPC code calls verified register-exact (getBuffer's one "different"
call is the self-test running inside it: its own polls).

---

## 2026-12-03 - Claude: stage 6 - the save manager, dSaveMng_c, decompiled (`gm_save_mng.c`)

The game's own dSaveMng_c (16,320 bytes: the header, three slots and their quick-save copies):
all 19 functions native, 0x800E0180-0x800E1940. (The module's gm_save_mng.c went with the
module; this is a new file on the game's code.)

- **runtime/gm_save_mng.c** (new): create / the constructor (the slots' arrays, every slot
  initialised) and dMj2dGame_c's destructor emitted here; getSaveGame / getTempGame (-1: the slot
  in play); the file select's slot copy; the NAND thread's file into the manager, each part
  brought up to the current version; the NAND result / busy checks; the header's and every
  slot's CRC; the four save starts - the whole file, the header only, the quick save (the slot
  in play as its temp) and the temp save; prepareSave (players, score, the map enemies, the Toad
  stages, the thorns, the switch into the slot), initLoadGame and loadQuickSaveData.
- The save starts build the 16,288-byte file in a 16 KB stack frame aligned to 32 bytes (subfic,
  stwux), which GM_FN's fixed-frame prologue replay can't do: their natives build the frame
  themselves and save / restore the registers through the game's own _savegpr / _restgpr. The
  copies are byte for byte; the registers are set as the PowerPC field-by-field copy leaves
  them wherever it can be seen - at each copy loop's polls and before each call.
- gm_info.c and gm_d_player.c call hle_getSaveGame (the recompiled symbol is gone).
- **tools/ab_inputs/s_stock_quicksave.txt** (new): s_stock_1-1, then on the world map Plus,
  Quick Save, and back from the title into the file select and the character select - the
  first input that saves. (The menu only opens from 405 s: s_stock_1-1 holds right + 2 for
  300 s from 104 s.) README updated.
- Self-test: `RT_GM_SELFTEST=save` (7 functions on a scratch manager).

Verified: register-exact verify of 12 functions (0 different; getSaveGame 54,279 calls,
prepareSave, initLoadGame, loadQuickSaveData, setNandData included) on s_stock_1-1 and
s_stock_quicksave; self-test 7 x 300; strict A/B identical on d_no_input and on
s_stock_quicksave over 31,991 fields - the quick save start and the temp save start are covered
there. Not covered by any input yet: startNandSave and the header-only save (a castle's save,
the file select's copy / erase would reach them).

---

## 2026-12-03 - Claude: the game's disc reads come before the background disc copy

A PC log (0.1.96, RTX 4080) had one 2.8 s frame at the first world map load, all of it disc
reads, and the audio ran dry there (3 backlog resets). The background thread copying the disc
into RAM took 32 s that run (332 MB): the files weren't in Windows' cache yet (the first start
after a while), so it and the game's reads fought over the drive. Not seen again once cached.

- **runtime/rt_disc.c**: a game read of a file not in RAM yet reads the whole file at once (one
  sequential read; then it is in RAM like the rest) for files up to 4 MB that aren't streamed
  music (.brstm: the game reads those a little at a time while they play; the 15 MB sound
  archive is read in pieces too). The background copy reads in 1 MB pieces and pauses while the
  game has done such a read in the last 300 ms. Whoever reads a file first publishes it
  (compare-and-swap); the other frees its copy.

Verified: strict A/B identical on s_stock_1-1 (the data is the same either way). A cold drive
can't be reproduced here (the container's disk is fast); the next cold start on that PC is the
real test.

## 2026-12-03 - Claude: stage 6 - the session info, dInfo_c, decompiled (`gm_info.c`)

The game's own dInfo_c (0xB60 bytes, what lasts between scenes): 22 functions native, the whole
class at 0x800BB090-0x800BBC80. (The module's old gm_info.c went with the module; this is a new
file on the game's code.)

- **runtime/gm_info.c** (new): the constructor / destructor (players 1-4 as Mario, Luigi and the
  two Toads), the world map's state reset (its enemies [10 worlds][4], the two per-world arrays,
  the Toad stages, the last path nodes), a new session's reset, the Free Mode / Coin Battle
  records, the stocked items' four accessors (through the save slot getSaveGame(-1) gives), the
  map enemies' setters / getters, startGame (a world map Toad house picks its stage from the
  world's kind in the save) and the stage start that copies the checkpoint and each character's
  player / power-up / lives / coins / item into m_startInfo and hands the checkpoint's Star Coins
  back. Every field a named constant; names from NSMBW-Decomp / the module where they exist,
  "(by use)" otherwise.
- rt_lyt.c's startGame hook (RT_WARP, the scene log) now calls gm_info_startGame instead of the
  recompiled original.
- Self-test: `RT_GM_SELFTEST=info` (16 functions: those that only touch the object, on a scratch
  copy, and the four stocked-item accessors on the save slot's counts, randomised and put back -
  the test inputs never use an item, so this is what covers them).

Verified: register-exact verify of the 18 that can run twice (not the destructor's delete, the
stage start / startGame / the staff roll start: they change the scene) on s_stock_1-1 and
s_stock_select, 0 different (the item accessors: only the getter is called); self-test 16 x 300; strict A/B against the build without stage 6
identical on s_stock_1-1 and d_no_input. The first A/B wasn't: m_startInfo is
`0x80360000 - 29356` = 0x80358D54, worked out by hand as 0x8035B354 (the signed `addi` again,
DECOMP.md). A state written at the first differing field (RT_SNAP_SAVE) in both builds and
compared byte by byte showed the players' arrays 0x2600 bytes off.

Open: the rest of stage 6 (TODO.md).

## 2026-12-03 - Claude: stage 6 - the save data, dMj2dGame_c and dMj2dHeader_c, decompiled (`gm_mj2d.c`)

The game's own save slot (dMj2dGame_c, 0x980 bytes, revision 14.0) and the save file's header
(dMj2dHeader_c, 0x6A0 bytes): 57 functions native (0x800CDED0-0x800CE6E0, all of both classes;
the getter that shares code with setDeathCount at 0x800CE2C0 stays a recompiled second entry).

- **runtime/gm_mj2d.c** (new): every field a named constant checked against the recompiled code
  (the players' characters / power-ups / lives / coins / continues by player, the stocked
  items, the worlds' completion flags and Toad houses, the course flags [10][42] with their star
  coins, the world map enemies, the deaths per course and the Super Guide flag they raise, the
  score, the staff roll's high score, the hint movies; the header's game ID, the play counts in
  both modes, the opened worlds). initialize / versionUpdate of both, the accessors
  (SaveBlock::Get/Check/Set/UnsetLevelCondition keep the names the module gave them),
  getCollectCoinNum. Register-exact leaves; the framed ones with their prologues.
- A self-test with a random object in a scratch stretch of guest memory (saved and put back):
  `RT_GM_SELFTEST=mj2d,mj2dh`.
- gm_d_player.c calls hle_CheckLevelCondition... (the recompiled name went away).

Checked: `RT_GM_VERIFY` (all 57) with `RT_GM_VERIFY_REGS=1` and the self-test on s_stock_1-1:
every function called (the course flags 4k-43k times each, the file select's 300-1900), 0
different; strict A/B against the build without either stage-6 file identical on s_stock_1-1
(25,033 fields) and d_no_input (24,219).

---

## 2026-12-03 - Claude: stage 6 begins - daPyMng_c, the game's own player manager, decompiled (`gm_py_mng.c`)

STOCK.md stage 6: the classes once decompiled on the 8-player module's versions, redone on the
game's own code. First the player manager, `daPyMng_c` (0x8005E9A0-0x800613B0): 67 functions
native - every one in the class's range but the unit's static initialiser and two helpers of
another class at its end (fn_80061310 / fn_800613B0 / fn_800613C0).

- **runtime/gm_py_mng.c** (new): readable functions over the class's statics - its arrays in
  .bss (m_playerID, m_yoshiID, mCourseInList, m_yoshiFruit, mPlayerEntry, mPlayerType, and by
  character mPlayerMode / mCreateItem / mRest / mCoin, the quake timers / effect flags) and its
  .sdata scalars (mNum, mCtrlPlrNo, mActPlayerInfo, the star timers, mScore, mKinopioMode,
  mPauseEnableInfo, mStopTimerInfo, mBgmState ...), each a named constant checked against the
  recompiled code. Covered: entries and counts, the players / Yoshis by ID, addNum / decNum and
  the view's player, lives / coins / score (the 100th coin's 1-ups, the 99 caps), the star /
  Yoshi / lone-player music, the course's players (createCourseInit: the entrance kinds, Free
  Mode's fixed places, the shuffled line with its random keys and insertion - quirk kept: a
  player whose key is the largest takes the previous player's slot), initGame / initStage /
  the per-frame update, the ground-pound quakes and their effects, the Yoshis' order, the
  range checks of a loaded save. Names from NSMBW-Decomp and the module's sources where they
  exist, otherwise "(by use)".
- Register-exact as the other natives (gm_i2.h): r0-r12, CR (cr1 too, in createCourseInit's
  insertion), CTR, XER[CA], f0-f4 with both paired-single halves, the frames with their
  prologues replayed, the non-volatile registers at each call, r11 after `_restgpr`.
- getPlayer / setPlayer / startMissBGM keep their hooks (rt_aspect.c's test position, rt_menu.c's
  title players, rt_retro.c's SMB1 miss): the hooks now call `gm_py_getPlayer` / ... instead of
  the recompiled bodies. gm_d_player.c / gm_d_player_base.c call the new hle_ names.
- tools/gm_prologues.py: the class's range. hle_funcs.txt: a "track B (stage 6)" section.

Checked:
- Strict A/B against a build without the file (the PowerPC code), per-field memory hashes:
  identical on three inputs - **s_stock_1-1** (title, file select, character select, world map,
  1-1 played and cleared, back on the map: 23,908 fields), **d_no_input** (the attract demos:
  23,973 fields, 20 demo starts), **s_stock_select** (another 1-1 run through the select,
  22,472 fields).
- `RT_GM_VERIFY` with `RT_GM_VERIFY_REGS=1` on s_stock_1-1 (31,213 fields): 55 of the functions
  each call, the rest (the ones creating actors or deleting a Yoshi, executeLast*) left to the A/B.
  Differences only where the double run can't compare: update (the HUD's and the players'
  frame twice: polls), addScore (r3 is the HUD's score, which the first run already raised),
  decRest (one poll more in the second miss sound).
- `RT_GM_SELFTEST=py_mng`: 23 functions x 300 rounds with random arrays / scalars (characters,
  lives, coins out of range too), every register compared: no difference.
- The old A/B inputs of tools/ab_inputs (a, c, e, hm, wm, the x_mixed ones) were written for
  the module's menus: on stock (0.1.85+) they reach the world map and stay there. The two
  stock inputs are now in tools/ab_inputs (`s_stock_1-1.txt`, `s_stock_select.txt`, README).

---

## 2026-12-02 - Claude: input looked at every 0.5 ms, not at every poll; audio output on its own thread

The laptop's 0.1.93 profile (with names, nsmbw.syms) of a run through 1-2 - "drops to ~50 fps in a
certain area": the slow frames there are runs of 33 ms frames with the render thread nearly idle
(draws ~1 ms), so the game thread misses a retrace; game code averages 11-12.6 ms a frame on that
CPU, so any extra millisecond pushes more frames past 16.7. Of the game thread's busy samples:

- **~11% was input handling at every poll point.** hw_update (rt_hw.c) runs at every poll point -
  tens of thousands of times a second - and called ios_update each time: wiimote_update ->
  remotes_update (net_update, rt_now_ns), update_one for 4 remotes -> remotes_slot_dev /
  remotes_slot_emulated / remotes_game_buttons -> plat_buttons, menu_filter_buttons,
  menu_owns_input, session_on, rt_remotes.c's init() (398 samples in a function that only tests
  a flag). Now at most every 0.5 ms of the emulated clock (IOS_UPDATE_NS): WPAD itself looks every
  1 ms and the emulated remote reports every 10 ms or on a change. In a deterministic session the
  same virtual times on every PC (ios_next_ns is in rt_hw.c's save-state variables; a value from
  another clock - more than 0.5 ms ahead - is reset). Linux run with the scripted 1-player input
  (in_stock_1p): title, file select, 1-1 played through to the world map, as before.
- **2.3% of all samples (4.5% busy) was waveOutWrite** on the game thread (plat_audio_push ->
  audio_feed). The device now belongs to an audio thread (rt_plat_win.c audio_thread, opened with
  CALLBACK_EVENT, waiting at most 4 ms): the game thread only resamples into the ring and
  publishes ring_wr; the audio thread copies blocks out, publishes ring_rd and wo_queued (the
  game thread's fill level for the speed correction).

Not changed: gm_prologue_replay_ (2.4%, the decompiled functions' stack prologues),
ppc_call_indirect, gx_fifo_write - spread over the game's own work. The render-thread wake in
rt_gxthread.c put() (a lock + broadcast per record while the renderer sleeps: 0.5%) could be
batched later.

Verified: rt_hw.c builds and runs on Linux (above); rt_plat_win.c compiles for Windows (zig cc).
Not yet run on Windows: the audio thread needs a listen (start, music after a load, no crackle).

---

## 2026-12-02 - Claude: one Windows build script

It runs as a copy in %TEMP% (cmd reads a .bat while running it, and the pull may rewrite this one).
.gitattributes: *.bat checked out with CRLF (cmd's goto/label search can miss labels in LF batch
files). The old _claude_update_build_run.bat can be deleted.

---

## 2026-12-02 - Claude: the game code gets the ldexp-free psq at last; runtime names in profiles

**The psq fix never reached the game code.** The laptop's 0.1.91 profile, read against the
published exe of that version, shows the collision code (fn_80074470, fn_80073BC0, fn_80073290 -
dBc_c) spending nearly all its time in `ldexp` from the Windows C library
(api-ms-win-crt-math, through the import thunk at +44E6BE0): the inlined psq_l dequantize still
calls it. ppc_context.h has had the bit-built `psq_pow2` since 525ffd1, but build.py's
`compile_all` never looked at headers for the generated chunks (out/recomp_*.c): only the source's
own date. A chunk whose generated C didn't change kept its old object, with the old psq code in
it. Now the game chunks are rebuilt when runtime/ppc_context.h or out/recomp_funcs.h (which
includes it) is newer than their object (`compile_all(..., deps)`). The next build compiles all
the game code once (several minutes). ldexp was 3.2% of all samples on the laptop - about 7% of
the game thread's busy time, more in collision-heavy frames (1-2).

**rt_aspect.c** formatted 24-32 numbers per EGG::Frustum / EGG::Screen call (dump_obj) and the
ratio inputs every call, to throw them away unless RT_VPLOG is set: 0.4% of samples in
`__stdio_common_vsprintf`. Now nothing is formatted without RT_VPLOG.

The profiler loads it at start (rt_plat_win.c syms_load) only if the header matches its own image -
otherwise it logs that the file is from another build and keeps `runtime +offset`.

Verified: rt_aspect.c and rt_plat_win.c compile for Windows (zig cc) and Linux; pdb_syms.py read
53,826 names from a real Windows link. Not yet run on the laptop.

Open: the rest of the laptop's slow frames is game code spread thin (no single function over 2%
in 0.1.91's profile). Next profile (`profile = 1` in the laptop's settings.ini, 1-2) will have
names and the slow-frames table.

---

## 2026-12-02 - Claude: profiles that read on their own, with the slow frames apart

The laptop's remaining problem is spikes in levels: runs of frames at exactly 33 ms while the
render thread is busy only ~1 ms - the game thread's own frame (game code averaging 12-13.5 ms
there against the PC's 7.3) now and then passing 16.7 ms and missing a retrace. Which game code
does that can't be told from the profiles sent: they were from older runs (no "[profile]" line
in those logs) and from other builds than the exes at hand, and the raw image offsets need the
exact exe. So the Windows profiler (rt_plat_win.c) now writes what it found by name:

- **Names in the file.** At each write the samples are summed by function: game functions by
  guest address and name (`rt_guest_of_host`, rt_core.c: the function table read backwards from
  the function start `RtlLookupFunctionEntry` gives), a few runtime functions by name (idle wait,
  yield, the render-thread waits, MMIO, ...), the rest as `runtime +offset`. Time inside a
  Windows or driver call counts at the function that made it, and is shown in brackets.
- **Slow frames apart.** The samples of each game frame (between two GXCopyDisp) are held until
  the frame ends; a frame over 20 ms adds them to a second table. The header gives how many
  frames were slow and how many samples they had.
- The raw lines stay at the end (after `# raw`), so the old tools still read the file; the
  named part is `#` comment lines.
- **The sampler thread runs at time-critical priority:** descheduled while it has the game
  thread suspended, it stalled the game for a scheduler slice (~15 ms) - a hitch the profiler
  itself made.
- `profile` is now a documented option in the settings table (default 0, appended to
  settings.ini like the others; kept per PC in online games).
- Windows parts compile; not run on Windows yet.

---

## 2026-12-02 - Claude: debug switches in settings.ini

User: make the debugging options settable in settings.ini, instead of starting the game from
PowerShell each time.

- **Any `RT_...` or `NSMBW_...` line in settings.ini** (e.g. `RT_GXTHREAD = 0`) now works as if
  that environment variable were set (`settings_env`, rt_core.c: read at start-up, before
  anything looks at the environment; a variable really set in the environment wins; a `;`
  comment after the value is allowed). Each one is logged after the log opens:
  `[settings] RT_GXTHREAD = 0 (from settings.ini)`. These lines are kept out of the numeric
  settings table.
- The file gets a commented-out **"debug switches" block** once (marker
  `; ---- debug switches`), listing the useful ones: RT_GXTHREAD, RT_IDLE_EXACT,
  RT_NOPRECOMPILE, RT_NOSHADERCACHE, RT_GLDEFER, NSMBW_RENDERER. The profiler stays the
  `profile = 1` option.
- `RT_NOPRECOMPILE` and `RT_NOSHADERCACHE` now read their value (`rt_env_on`, rt.h: set and not
  `0`), so `= 0` means off rather than on.
- Checked (Linux): the switches from the file take effect (render thread off, no precompile), the
  block is appended once, a comment after a value is cut off. rt_core.c compiles for Windows.

---

## 2026-12-02 - Claude: shaders compiled up front again (ported from the old line's 201)

The laptop logs showed 6-10 ms shader compiles inside loading frames (its cache had 213
programs against the PC's 390). The old line had fixed this (CHANGELOG 201 there, commit
0926dbb, 2026-12-01) but it isn't in this line, which restarted from an earlier point
(`presmb3`); the commit is still on GitHub and ported here as it was, with these changes:

- **What it does** (unchanged): every TEV configuration the GL renderer makes a program for is
  appended to `game/shaderkeys.bin` (the key, 296 bytes; "NSKEYS01" + the key size). At start-up
  (end of `gl_init`, on the window thread before the render thread exists) the keys of
  shaderkeys.bin and of a shipped `shaderkeys_base.bin` whose programs aren't in shadercache.bin
  are compiled on a background thread with its own GL context (`plat_gl_worker_create` /
  `plat_gl_worker_bind`: Windows a hidden window with the game's pixel format, Linux a second EGL
  context; nothing shared) and stored in shadercache.bin as binaries. When the game first needs
  one, it is loaded from there instead of compiled while the frame waits. The cache and its file
  are under a lock (`pc_lock`), since the render thread and the worker both add to it.
  `RT_NOPRECOMPILE=1`: off. `tev_fs_source` is the fragment-shader generation split out of
  `gl_program` (taken from this line's code, so the shaders are this line's).
- **The key layout is the same in both lines** (struct and filling compared), so old key files
  still load. `recomp/shaderkeys_base.bin` now has **247** configurations: the old list's 178,
  13 from cloud runs of this line, 56 more from the PC's own `game/shaderkeys.bin`.
- Checked (Linux, llvmpipe): a fresh game folder with only the shipped list - 247 known, 149
  compiled in the background in 0.2 s (98 were the same shader as another key); frames
  pixel-identical to a run with `RT_NOPRECOMPILE=1` (26 of 26, and 22 of 22 with the merged
  list); real-time run with the render thread into World 1-1 without problems. Windows parts
  compile; not run on Windows yet.
- `/home/claude/w/link.sh` (the cloud build) didn't rebuild rt_gxrender.o when only
  rt_gxgl.inc changed; it does now.

---

## 2026-12-02 - Claude: the idle loop waits exactly only for the retrace

The PC logs with the render thread showed the game thread still spinning ~5.8 ms of every
frame (and the laptop 5-11 ms) to wake exactly on time. A histogram of the idle gaps (Linux,
real-time mode, title to World 1-1) showed why: WPAD's manage alarm fires every 1 ms
(fn_801DF550, period 60750 ticks), so with the audio DMA / DSP interrupts and a second alarm
(fn_80270C20, 6.67 ms) every idle gap was under a millisecond - and each ended in a spin of the
early-wake margin (up to 500 us on Windows), about half of all idle time. On the laptop the CPU
and the integrated GPU share one power budget, so that spinning costs the GPU clock speed.

- **Only the video retrace** (`hw_next_vi_ns`, rt_hw.c) gets the early wake and the final spin:
  it paces the game's frames. Every other event is slept through to its time and handled when
  the OS timer wakes the loop, a little late (Linux ~0.06 ms, Windows up to ~0.5 ms) - none of
  them needs better than a millisecond. Such a sleep still ends the early-wake margin before
  the retrace. `RT_IDLE_EXACT=1` brings back exact waits for everything, to compare.
- Measured on Linux, 60 s from boot into World 1-1 (real-time mode): CPU time 37.6 s -> 26.3 s
  (35.5 -> 26.0 in a second pair), spin 2.7 -> 0.3 ms a frame, the same fps (59.2-59.9 both,
  load dips alike), audio at real time with no backlog resets. Deterministic mode doesn't use
  this path; the replay hash matches the base run over the 5,256 frames compared.
- Open: measure on Windows (the `spun` figure in the game-thread `[perf]` line should drop
  from ~5.8 to well under 1 ms a frame) and on the laptop.

---

## 2026-12-02 - Claude: the graphics on a render thread of their own

Until now the GX commands were parsed and drawn on the game thread: a frame cost the game's work
plus all of the rendering (on the laptop in busy scenes ~25 ms + ~18 ms). Now the game thread
only queues the command bytes and a render thread - holding the GL context - parses and draws
them, as the Wii's CPU and graphics chip run side by side (`runtime/rt_gxthread.c`, new).

- **The ring** (32 MB): FIFO bytes in batches of 8 KB (and whenever the game must see them
  executed, or goes idle), the data-cache flushes' texture-dirty marks in order with them, the
  menu's renderer settings. The render thread parses (`gx_render_feed`, rt_gx.c: its own buffer
  for a command not complete yet) and draws as before.
- **Back to the game** the way the console does it: the PE interrupts (GXDrawDone /
  GXSetDrawSync) are raised by the render thread as events, delivered on the game thread in
  `hw_update`; they end the idle loop's spin and wake its sleep (`plat_idle_wake`: a wake event
  beside the high-resolution timer on Windows, a condition variable on Linux). The token value
  is written when the renderer gets there. What the renderer reads from memory (indexed vertex
  data, display lists, textures) and writes (EFB copies) happens then, as on the hardware.
- **Frames**: `GXCopyDisp` (fn_801C6150, between GXSetDispCopyGamma and GXCopyTex; now native,
  calling the original) counts the game's frame when it is issued - `g_frames_presented` stays
  the game thread's (its logic and netplay read it) - and holds the game back while it is more
  than 2 frames ahead of the renderer. The renderer keeps its own count for its logs.
- **Synchronous again** where it has to be: a save state takes / loads with the renderer drained
  and parked (`gx_quiesce`: the bytes of a half-received command go back to the game thread's
  buffer, as without the thread); deterministic mode (replays, online play) never starts it, and
  an online game starting mid-run stops it (`rt_det_enable` -> `gxt_stop`: drained, the GL
  context back on the game thread). Also off: `RT_GXTHREAD=0`, the software / null renderer, one
  core. The GL context moves with `plat_gl_acquire` / `plat_gl_release` (WGL / EGL).
- The idle loop's last-stretch spin yields its core while the render thread runs.
- `[perf]` in threaded mode: one line for the render thread (busy: draws, EFB copies, present;
  idle), one for the game thread (audio, waits for the renderer, slept, spun, the rest = game).

Checked (headless, llvmpipe, real-time mode): title, file select, world map, World 1-1 render as
before; the switch back mid-run (a test hook calling gxt_stop at frame 1200) carries on; the
deterministic replay hash unchanged (no render thread there). With llvmpipe rasterizing on the
GL thread (2 busy threads on this 2-core container) the world map went from 90 to 82 ms a frame:
the renderer (llvmpipe's EFB copies, 60 ms) is the bound here; on real GPUs both sides are
10-25 ms and overlap fully.

---

## 2026-12-02 - Claude: the reverb callback with its registers in locals; tools/gm_localize.py

After the ldexp fix, a level profile's recompiled game code was mostly one function:
AXFXReverbHiExpCallback (fn_801A3880, the SDK's "high quality" reverb, run on the AUX buffers
every 3 ms audio frame) - 8.5 % of all samples, ~4/5 of the game code's time.

- **tools/gm_localize.py ADDR NAME**: a recompiled function with r0-r31, f0-f31 / ps1, ctr and
  lr in C locals - the same statements, memory accesses and floating point, in order - written
  back to ctx before every call, around ppc_poll (only when it really polls) and on return:
  register-exact by construction. Refuses indirect calls, jump tables, other ctx fields.
  `--singles` also types single-precision values as C floats (per web of definitions: reaching
  definitions over the gotos; exact - frsp(a op b) of two singles is the float operation); not
  the default, see below.
- **runtime/gm_ax.c**: hle_fn_801A3880 = its output (regenerate, don't edit). 8.5 % -> 7.2 % of
  the profile. What's left is the arithmetic's latency chain and **denormals**: the reverb's
  tail decays into them and x86 takes a microcode slow path for them - flush-to-zero would take
  another quarter off (measured), but the PowerPC keeps denormals, so the results would differ.
  For the same reason --singles is slower here (10.4 %): float operations on denormals all take
  that path, while as doubles they are ordinary numbers and only each rounding to single pays.
- Checked: the deterministic replay's memory hash identical to the recompiled code's over 16,609
  frames (all of guest memory, every frame - the effect's delay lines included). Not with
  RT_GM_VERIFY: its put-back ranges can't hold the ~20 delay lines (it reports false
  differences when the second run starts from the first run's delay lines).

---

## 2026-12-02 - Claude: vertex work deferred to the next sync and spread over every core

The OpenGL renderer decoded, transformed, lit and texgen'd every vertex on the game thread at
the moment the game issued the draw (16 % of a laptop's time in a profile; 10-23 ms a frame in
busy scenes per its log). Measured here first (world map: 10,600 draws, 74,000 vertices a frame,
7 per draw): per-draw setup ~15 %, decoding ~40 %, transform/lighting/texgen ~45 % - so moving
only the math into vertex shaders would have taken less than half of it off the CPU, and would
not have been bit-identical. Instead (`runtime/rt_gxgl.inc`):

- **Draws are queued.** A state change only closes the open batch (`gl_batch_close`); the batches
  and their vertex work wait for the next *sync* - anything that needs the picture or changes GL
  state the queued batches use: EFB copy / read / clear, present, a texture re-upload or a GPU
  copy texture removed, GXDrawDone, full buffers. All of those already called `gl_flush`, which
  is now the sync. A busy frame has ~3 syncs (the `[perf]` line now shows them).
- **At a sync**, every queued draw's vertex work runs at once on the worker pool (rt_threads.c,
  ~2,048 vertices a task), the vertices and the indices go up in one upload each (was one per
  batch), and the batches are drawn in order.
- **What a queued draw reads is fixed when it is queued**: its inline vertex bytes (in the
  command buffer, reused, or a display list) are copied; the XF matrices / normal matrices /
  lights / registers and the CP array bases it reads are copies shared by the draws queued until
  the game writes them (generation counters in rt_gx.c: `g_gen_*`; a state load bumps them); the
  transform plan (`xfplan`) is reused while its inputs are unchanged and keeps only the texgens it
  uses. Its *indexed* vertex data is read at the sync, as the real GPU reads it after the CPU
  issued the draw.
- `rt_gxrender.c`: the per-draw transform (`xform_draw`) and `light_channel` read that state
  through an `xfview` (live, or the queued copies) - the same reads, so the same results.
  `RT_GLDEFER=0` (or a single core, or `RT_PIXTRACE` / `RT_SLOWXFORM`) transforms at once.

Checked: GL frames (llvmpipe, headless) pixel-identical to the previous build at every compared
frame - title, file select, world map, World 1-1 (28 frames, 3000-7050) - and the software
renderer's too. Speed can't be judged on this 2-core container (llvmpipe rasterizes on the same
cores): with 2 threads the vertex phase is ~20 % shorter than before; with 1 it is ~15 % longer
(the deferred work finds its data out of cache), so one core keeps the old way. The machines
this is for have 8-16 threads. `[perf]`: "vertex decode/transform" is now the time of the sync's
vertex phase (the queueing itself is in the draws total); sync time counts as draws wherever it
happens.

---

## 2026-12-02 - Claude: what the Windows profiles found; three fixes

Sampler profiles from two Windows machines (RTX 4080 + i5-13600K: 60 fps; Ryzen 7 PRO 5850U
with integrated graphics: 17-30 fps in levels). The exe has no symbols: functions were found
from .pdata (function bounds), the import table and the strings each one references; guest
functions from ppc_func_table (the fn pointer sits next to its PowerPC address).

| share of all samples                         | PC    | laptop |
|----------------------------------------------|-------|--------|
| asleep (idle wait)                           | 48 %  | 26 %   |
| idle spin: clock reads + device polls        | ~30 % | ~12 %  |
| `ldexp` (C library, from psq_l / psq_st)     | 1.7 % | 12.8 % |
| GX vertex decode / transform (CPU)           | 3 %   | 16 %   |
| waveOutPrepare/UnprepareHeader               | 0.7 % | 3.3 %  |
| AX reverb effect (fn_801A3880, recompiled)   | 0.5 % | 4.3 %  |

Fixed:
- **psq_l / psq_st** (`runtime/ppc_context.h`): the GQR scale 2^n was `ldexp(1.0, n)`, an
  out-of-line C-library call (a DLL call on Windows) on every quantized load and store - also
  for the float type, which never uses it, because the compiler can't drop a call that may
  set errno. Now `psq_pow2` builds the double from the exponent bits (exact for the whole
  -32..32 range, checked against ldexp) and the float type returns first. Every recompiled
  file includes it: deterministic replay hash identical to the old build over 15,737 frames.
- **Idle spin** (`rt_core.c` idle_native): the last stretch before an event (sleeps end early
  for timer granularity) went round the whole idle loop - hw_update, every device poll, several
  clock reads - each pass. Now `idle_spin_until` waits it out in a pause loop on the clock alone
  (nothing can become due meanwhile: everything that raises events runs from hw_update on this
  thread and is timed by next_event_ns). How early a sleep ends now follows the measured
  wake-up lateness (2 x running average + 100 us, 150..500 us; was a fixed 400 us). The
  [perf] line now also says how much was spun.
- **Audio** (`rt_plat_win.c`): the 8 waveOut block headers are prepared once when the device
  opens and reused, instead of prepared and unprepared for every 8 ms block.

Open (next): the GX vertex path - decode, transform, lighting and texgen run on the CPU for
every vertex (16 % on the laptop; 10-23 ms per frame in busy levels per its log). Moving them
into vertex shaders is the fix. Also worth doing: the AX reverb callback natively (4 % on the
laptop), DCInvalidateRange as a no-op (0.6 %).

---

## 2026-12-02 - Claude: profiler switch in settings.ini

- The sampling profiler (`nsmbw_profile.txt`) can now be turned on with `profile = 1` in
  settings.ini as well as `NSMBW_PROFILE=1`. The env var was easy to set wrong on Windows: in
  PowerShell `set NSMBW_PROFILE=1` makes a PowerShell variable, not an environment variable,
  so the game never saw it. The key is not written to settings.ini by default (it makes the
  game hitch slightly); add it by hand. When on, the log says so: `[profile] sampler on: ...`.
  Verified on Linux (log line, profile written at exit); Windows change is the same two lines.

---

## 2026-12-02 - Claude: OSFatal as the runtime's fatal error; what the rest of track A is worth

- **OSFatal** (`runtime/rt_os.c`, hle): the SDK stops the game and draws the message with its
  own GX / VI set-up; here it is `rt_fatal` (log, backtrace, a message box on Windows) with the
  game's text. Callers: OSInit, __DVDShowFatalMessage, __DVDCheckDevice. Not reached in play;
  the replay is identical to the build before.
- **Measured for the rest of the list** (title -> 1-1, real time): all recompiled code together,
  the OS scheduler included, is under 2 % of the profile samples (~0.2 % of a core); the GX
  command parse / vertex sizing that A1 would remove ~9 % (~1 % of a core). The native
  scheduler and GX at the API level are now about structure (no interrupts / polls, a GX layer
  of our own), not speed.

---

## 2026-12-02 - Claude: system time and the calendar decompiled; the native functions' frame lookup cached; a per-poll getenv

- **gm_os.c, 3 more (30 in all):** __OSGetSystemTime, __OSTimeToSystemTime,
  OSTicksToCalendarTime - by the converter (tools/gm_conv.py) with the call targets and lowmem
  globals named (F_OS_DISABLE_INTERRUPTS, F_DIV2I / F_MOD2I, OS_SYSTEM_TIME, OS_BUS_CLOCK) and the
  calendar algorithm and OSCalendarTime's fields described. tools/gm_prologues.py: the OS
  library's range (0x801A9000-0x801BB000) added; gm_prologue.c regenerated (5,065 entries).
- **Checked:** `RT_GM_SELFTEST=os` + `RT_GM_VERIFY=<all 30> RT_GM_VERIFY_REGS=1`: 0 different
  except __OSGetSystemTime's r5 in 8 of 435,469 calls - the MSR value (0x9032 natively, 0x1032 in
  the PowerPC run): the verifier runs the PowerPC version with interrupts held off, so the calls
  made with interrupts on leave the other MSR in that scratch register. The replay with them on
  is identical to the build before (6,184 fields).
- **GM_FN's frame lookup cached per call site** (gm.h `gm_pcache_`, RT_LOCAL - a host pointer,
  never in a save state; gm_prologue.c's `gm_prologue_c_`): the binary search over 5,065
  entries ran at every call of every native with a frame - 9 % of a profile. The generator
  template (tools/gm_prologues.py) has the split lookup / replay. Replay identical.
- **wiimote_update** (every poll) called getenv("RT_WUD_DEBUG") each time - cached.
- **Found:** the GL renderer keeps EFB copies on the GPU (only copies into part of a larger
  texture go through RAM), so the EFB-copy share in the null-renderer profiles is not the
  Windows build's cost.

---

## 2026-12-02 - Claude: the OS functions that stay, decompiled register-exact (`gm_os.c`); test-harness and hot-path fixes

- **`runtime/gm_os.c` (new), 27 functions:** the arenas (OSGet/Set MEM1 / MEM2 / default
  ArenaHi / Lo, OSAllocFromMEM1ArenaLo), OSGetTime / OSGetTick, OSGetCurrentThread,
  OSGetStackPointer, OSGetThreadPriority, OSIsThreadTerminated, OSGetPhysicalMem2Size,
  OSGetConsoleSimulatedMem1 / 2Size, OSInitThreadQueue, OSCreateAlarm, OSSet / GetAlarmUserData
  (fn_801ABA70 / 80), OSCalcCRC32 (the nibble-table CRC-32). Named constants for every offset /
  global (small-data arena words, lowmem, OSThread / OSAlarm / queue fields, the CRC table).
  These are the platform functions that stay as they are under the native platform (the user,
  2026-12-01); the layers being replaced (alarms, idle, scheduler) are not decompiled.
- **Checked:** `RT_GM_VERIFY=<the 27> RT_GM_VERIFY_REGS=1` on the 1-1 input: every register,
  CR0 and CTR as the PowerPC code leaves them - 0 different in 2.8 million calls
  (OSGetCurrentThread 2.8 M, OSGetTime 0.8 M, OSGetTick 0.47 M ...); `RT_GM_SELFTEST=os` (new:
  random inputs on a scratch object in the free top of MEM2, 400 rounds each): 0 different; a
  replay with them on is identical to the build before over 5,730 fields.
- **gm_verify.c:** the virtual clock is put back between the PowerPC and the native run
  (deterministic mode: each time-base read advances it, so OSGetTime / OSGetTick otherwise
  read a later time in the second run).
- **Hot-path fixes:** `daPyMng_c::getPlayer`'s RT_TEST_POS check (rt_aspect.c) and
  test_limit_hold (rt_menu.c) called getenv on every call - cached. `plat_buttons`
  (rt_plat_linux.c, testing only) parses RT_AUTOPRESS once instead of at every call: profiles of
  test runs were half that parsing.
- **Profile after the idle step** (title -> 1-1, real time, null renderer): ~12 % of a core;
  EFB copies 49 % of it (`write_tex_texel`, `gx_render_efb_copy`), the natives' replayed
  prologues 9 %, clock reads ~10 %.
- **Not done (later):** OSTicksToCalendarTime (812 bytes, 64-bit divisions), OSFatal, and
  __OSGetSystemTime / __OSTimeToSystemTime (they disable interrupts: they change with the
  scheduler).

---

## 2026-12-02 - Claude: the OS idle loop native (A2 step 2) - CPU use down about twelvefold

- **What:** `idle_native` in `runtime/rt_core.c`. SelectThread's idle loop (no thread
  runnable: interrupts on, spin while RunQueueBits is 0) spun as PowerPC code with a poll every
  256 passes, each reading the clock; the old idle_wait only slept when the next event was more
  than 1 ms away, which WPAD's 1 ms alarm never allowed. Now the loop's first poll raises every
  due event where the loop stands (native device events, OS alarms, the decrementer) and sleeps
  until the next one, waking 0.4 ms early; deterministic mode jumps the virtual clock instead.
  The loop then ends at its own next check. `RT_NATIVE_IDLE=0`: the old loop.
- **Measured** (Linux, null renderer, 60 s of title + attract demos, real time): 15,027 CPU
  samples -> 1,255; 60 fps in both; audio at 32,000 samples/s in both; SelectThread was 48 % of
  the samples before, gone after - EFB copies are now the largest cost.
- **Checked:** the singleplayer input to 1-1 and back (same scenes), the 4-player select with
  fake remotes (Toadsworth / Daisy / Rosalina chosen), two deterministic runs identical over
  5,718 fields.
- **Next:** A2 step 3 (cheaper polls), then threads on a native scheduler.

---

## 2026-12-02 - Claude: track A resumes - OS alarms without the decrementer (A2 step 1)

- **User:** decompilation next, platform first; after discussion: replace the platform layers
  directly (step 3), decompiling register-exact only the platform functions that stay.
- **Profile of the stock build** (docs/NATIVE_ROADMAP.md, "Status, track A (2026-12-02)"):
  ~22 % of one core at 60 fps on Linux; EFB copies ~35 % of the real work, game code ~17 %, the
  OS idle loop ~13 %, clock reads at polls ~10 %. Half the raw samples were `RT_AUTOPRESS`
  parsing (test harness only).
- **`runtime/rt_osalarm.c` (new):** InsertAlarm and OSCancelAlarm (fn_801AB640) native - queue
  edits only, the queue stays in guest memory; PPCMtdec does nothing; `ppc_poll` raises the
  decrementer exception (the SDK's DecrementerExceptionHandler, 801AB990) when the queue's
  head is due (`osalarm_due`), and both idle waits sleep until the next alarm
  (`osalarm_ticks_until`). `RT_NATIVE_ALARMS=0`: the old path. `RT_ALARM_LOG=n` logs inserts.
  hle_funcs.txt: InsertAlarm, fn_801AB640, PPCMtdec. build.py / build_linux_clang.sh: rt_osalarm.
- **Found on the way:** firing the handler from a native frame (without the SDK handler's
  register save into the interrupted context) made the game drop input and run at half rate;
  raising the SDK's own exception handler fixed it.
- **Checked:** singleplayer input title -> File Select -> world map -> 1-1 -> world map, the
  same scenes as `RT_NATIVE_ALARMS=0`; two runs identical over 5,588 fields. New replay baseline
  (the SDK's timing changed: no decrementer, fewer clock reads).
- **Next:** A2 step 2, the idle loop (docs/NATIVE_ROADMAP.md).

---

## 2026-12-02 - Claude: the roster on stock - player 1 picks, all 12 characters with models (0.1.85)

- **User:** File Select sat low with the versus buttons gone; keep all the custom characters
  on 4 local players; player 1 picks a character too. Answers: lives per player (player n =
  type n, the character is the look; singleplayer lives follow the save), keep Toadette from
  the 8-player mod (Purple Toadette / Black / Orange Toad dropped), duplicates Smash-style later
  (TODO).
- **File Select:** the game's own (position, Free-for-All / Coin Battle).
- **Setup flow (`rt_gamesetup.c`):** the module-era flow ported to the stock layout offsets:
  Singleplayer / Multiplayer -> File Select -> character select (1 card / 4 cards) -> game, fades
  with the UI in place, "Settings +", singleplayer Start Game centred. Stock natives used:
  1AAFE0, 1AB1B0, 1AB280, 1AB570 (scene), 33A30, 33D60, 32A00 (card 0, see below), 33DA0,
  343F0, 345C0, 2DF0.
- **Player 1's card.** Stock treats card 0 as a frameless fixed Mario; four places skip it:
  - initializeState_OnStageAnimeEndWait (33A30): card 0 started like the others;
  - initializeState_NowEntrantRecruit (33D60): card 0's "anime end" flag set too (it sat in
    OnStageAnimeEndWait);
  - InitialSetup writes `mSetupPlayers[0] = 0` (remote 1 owned by card 0): cleared, else
    updateRemocon never offers channel 0 and player 1 can't join;
  - setCcLytPosition (32A00) places cards 1-3: run once more with card 0's parts in slot 1, so
    its Base / Contents / Indicator / Arrow sit on its slot (its Contents was at -137,-20, off
    the card - the "blank card": no portrait, no lives).
  Found with `RT_LYTDUMP_AT=n` (new, rt_lyt.c: every layout drawn on frame n with the panes'
  visibility and positions).
- **Roster (`rt_chars.c`):** 12 characters walk on every card; portraits from
  ui/characters (Mario's now from the 8-player archive: the stock layout has none); the figure
  that jumps in is rebuilt as the character (`charmdl_rebuild_2d`: delete the 2D player's model
  manager, run da2DPlayer_c::loadPlayer again). `chars_model_of_type(t)` = player t's character
  (was: looked up through mPlayerType, which holds the stock {0,1,3,2} until the select closes -
  P3's Rosalina showed as a blue Toad).
- **Models (`rt_charmdl.c`, rewritten):** construct (800D6D10) builds the character's model
  class; loadResources (800D32F0) points Toad-rig characters at the mods' files; setColorType
  (800BCEE0) gives Toadsworth the Black Toad frames. Toadette: her model and animations renamed
  to the Toad's names by `tools/brres_rename.py` (new; dictionaries rebuilt, `--check` proves the
  rebuild on all mod files) via `tools/import_char_mods.py` (now also reads game/mod/nsmbw-8p.arc
  on its own: Toadette's files, Mario's portrait). Model files moved to 0x93800000 (top of MEM2,
  IOS's; 8 MB) - all mods together are 4.4 MB, more than the old 4 MB at 0x81C00000.
- **Checked:** Linux headless (sw renderer): singleplayer walk to Toadette -> world map -> 1-1;
  Goomba; multiplayer 4 cards with fake remotes, Toadsworth / Daisy / Rosalina in the select and
  on the world map; repeat runs identical.
- **Open:** HUD life icons, voices, title figures, the world map's own player select (stock: P1
  no card), duplicates (TODO), Toadette's own idle and head height, SMW / SM64 styles. The user
  needs to run `python tools/import_char_mods.py` once (or a build, if it runs it) to get
  game/mod/characters/toadette/.

---

## 2026-12-01 - Claude: back to stock - the 8-player mod removed (stage 1 of `docs/STOCK.md`; 0.1.82)

- **User:** strip the 8-player mod out completely; back to the game's own 4 players. Stage 1 of
  the plan (docs/STOCK.md: a stock build that boots and plays) is done; stage 2 is started.
- **Build / tools.** `tools/recomp.py` has no module path any more: no `load_mod`, no dual
  (`g_mod_on`) words, no mid-function entries for replaced functions, no `recomp_mod.h`, no
  `--no-mod`. `build.py` / `tools/gen.sh` generate from the game alone (no fetch / link of the
  module) and deploy only `orig/main.dol` (no `orig/d_project.bin`, `mod/nsmbw-8p.arc`).
  `tools/gm_prologues.py`: the module's ranges and its mod-wrapper parsing are gone;
  `runtime/gm_prologue.c` regenerated (5,062 entries: the old file's 5,063 game entries but
  0x80930000, whose only user was a deleted file). Removed tools: link_mod, mod_patches, mod_funcs,
  fetch_mod, check_hle_mod, mod_class_funcs, mod_source_names, native_port_status (+
  NATIVE_PORT.md). Generated chunks: the module made 103 (`recomp_000`-`102.c`), the game alone
  makes 99 - the first Windows build linked the stale `recomp_099`-`102` (undefined `..._entry_...`
  symbols). `recomp.py` now removes chunk files it doesn't write, `build.py` links only the objects
  of today's sources and runtime list, `build_linux_clang.sh` drops chunk objects without a source.
- **hle_funcs.txt.** 676 names that only exist in the module (`mod_`, `mfn_`, `ctor_`, `ext_`,
  `find_code_region`) out, plus fn_8015BB20 (the module's start), fn_2_1AB1B0, fn_2_1AB280,
  fn_2_2DF0 (the module flow's setup scene); 28 now-empty section headings removed.
- **Removed runtime files:** rt_mod.c, rt_title.c (it only patched the module's title code; the
  game's own title already does what it forced) and the module's versions: gm_mj2d_game,
  gm_mj2d_header, gm_save_mng, gm_info, gm_py_mng, gm_py_demo, gm_py_key, gm_py_player,
  gm_d_gamedisplay, gm_d_fukidashi, gm_d_fukidashi_info, gm_d_gamecom, gm_d_nand,
  gm_d_sc_wmap, gm_d_sc_stage, gm_d_wm_se, gm_d_wm_subplayer, gm_d_wm_map, gm_d_wm_player,
  gm_d_course_guide, gm_d_course_manager, gm_d_select_player, gm_d_continue, gm_d_stock_item,
  gm_d_multi_course, gm_d_staff_credit, gm_d_small_score, gm_mj_conv (their only callers were
  each other). The game's own versions of those classes run recompiled.
- **Changed runtime files:**
  - gm_d_actor / gm_d_enemy / gm_d_enemy_death / gm_d_player / gm_d_player_base / gm_s_state:
    the `g_mod_on` branches go - only the game's path (4 players, the game's tables, the game's
    sStateID_c / changeState).
  - rt_chars.c: the stock roster - Mario, Luigi, Ala Gold (yellow Toad), Buckenberry (blue
    Toad) - on the game's `daPyMng_c::mPlayerType[4]`; the roster hooks on the module's
    character select are gone (STOCK.md stages 2/4). rt_charmdl.c: only the Toad addon model on
    the Toad bodies (the hook on the game's loadResources); Daisy / Rosalina needed the
    module's bodies. rt_retro.c, rt_discord.c: the game's player tables, 4 players.
  - rt_gamesetup.c: the game's setup scene runs (File Select -> Select Players -> 4-card
    select); kept: Singleplayer's File Select (no versus buttons, "Back 1"), the "character
    select is up" signal for online hosting (a wrapper on the game's ConnectionCheck), the
    picture region. `rt_gcall_` moved to rt_core.c.
  - rt_remotes.c: 4 slots (`RT_PLAYERS`, rt.h); the GameCube-port translation, its test switch
    `RT_GC_TEST` and players 5-8 lights are gone; the game's player of a slot from
    `dConnect_c` +4 (the module's class had it at +12). rt_si.c: the ports are always empty;
    the module's SI copies' natives are gone. rt_menu.c: title players, Controls rows and Who's
    playing? rows for 4. rt_disc.c: no archive added to the FST. rt_core.c: no mod_load; the
    mod's gameplay options stay in settings.ini, marked "not active yet (stage 5)".
- **Bug 1, from the mod build (gm_pf_family.c).** The mod build applied its 3 Riivolution memory
  patches without checking their "original" words (which didn't match), and part 118's converter
  ran on that code: `fn_8015BDD0` (the boot step that sets "scene sound loaded", +0x102) had its
  store as a nop. With the module gone the boot hung on the controller screen
  (`dScBoot_c::StateID_ControllerInformationSoundWait`). The store is back. The other two
  patched functions (dGraph_c::create, fn_800E4B60) have no natives.
- **Bug 2, hidden by the module (rt_wiimote.c).** A real remote taking over a channel
  (`real_attach`) cut off a calibration / extension read the emulated remote was answering, so
  WPAD's set-up never finished (`WPADProbe` -2, the game's `dConnect_c` stayed in Shutdown and
  players 2-4 couldn't join). The module's connection code had been disconnecting such remotes.
  Now the read is finished first. Also matters for real remotes on Windows (docs/WIIMOTES.md).
- **Checks (Linux headless, clang -O1, deterministic; frames from the software renderer):**
  boot -> title with the game's four players -> Singleplayer -> File Select (no versus
  buttons) -> Select Players -> world map -> 1-1 played (deaths back to the map); the 1-1 clear
  (RT_TEST_POS warp at frame 5400 + jumps) opens and enters 1-2; Select Players 4 -> players
  2-4 join on fake remotes (Luigi, yellow Toad, blue Toad) -> Start Game -> world map with four
  lives -> 1-1 with four players; with the keyboard in slot 1 a 4th remote gets no slot; two
  runs of the 4-player input: 9,288 fields, 0 differ. Windows (zig, x86_64-windows-gnu): every
  runtime file and the generated code compile (link: see below).
- **Open / lost until later stages:** the Singleplayer / Multiplayer -> character select flow
  and "Settings +" (stage 2); saves are the game's `wiimj2d.sav` - `nsmbw-save.json` (the
  module's) is not read and left as it is (stage 3); the roster's extra characters and their
  models (stage 4; `retro_mario = 1` still works); the mod's options (stage 5); online at 4
  players (the packets still carry 8 button words). Save states from before don't load.
  The old A/B hashes (`out/ab_*`, `tools/ab_inputs`) were made with the module's flow: new
  baselines are needed (the inputs' button timings also differ in the game's own menus).

---

## 2026-12-01 - Claude: menus - no "Game" entry, no Game Select (`rt_menu.c`, `rt_gamesetup.c`)

- **User:** remove the title list's "Game" option (there is no SMB3 port) and the "Select a
  Game" screen. The path is now: press 2 -> Singleplayer / Multiplayer -> File Select ->
  character select -> game (Multiplayer still has Who's playing? and Local / Online first).
- **rt_menu.c.** The list is Singleplayer / Multiplayer / Options. `T_SMB3`, `NEXT_SMB3`,
  `L_GAME`, the list's third layer, `RT_MENU_SMB3` and the SMB3 placeholder panel are gone.
- **rt_gamesetup.c.** `PH_GAME` is gone: a setup scene starts at File Select (the game's own
  cursor: the last file played). 1 on File Select goes back to the title
  (`dScRestartCrsin_c::startTitle`, what Game Select's 1 did). The singleplayer file select
  keeps its layout (no versus buttons, cards 54 lower), the multiplayer one is the game's. The
  game portraits (PNG -> CMPR, card widths, select-cursor fix-up) are gone; the picture region
  0x81870000-0x81900000 stays for the boot's keyboard picture (`gs_ui_mem_borrow` now just hands
  it out; `boot_screen_mem_lost` removed).
- **Build.** The SMB3 stub (`smb3_main.c`) is out of build.py and build_linux_clang.sh. (They
  pointed at `../SMB3Disassembly/port`, which had moved to `extras/` - the build would have
  stopped there.) `extras/SMB3Disassembly` itself is untouched.
- **Removed:** docs/GAME_SELECT.md, ui/graphics/gameportrait/.
- **Notes for later** (user): online with many more than 8 players while local goes back to
  4 - docs/ONLINE.md "Direction"; the character select maybe off the menu path; what the game
  is, to revise - TODO.md "Next up".
- **Checks:** rt_menu.c, rt_gamesetup.c and rt_bootscreen.c compile (gcc -fsyntax-only, Linux
  VM: no clang there). Not built or run yet - the Windows build and a run through the menus
  (Singleplayer, Multiplayer > Local, Multiplayer > Online host, and 1 back out of each) are
  owed. Save states made before this probably don't load (rt_menu.c / rt_gamesetup.c state variables changed).

---

## 2026-11-19 (118) - Claude (instance 2): the player family and the world map in the DOL - 698 functions native (`runtime/gm_pf_family.c`, `runtime/gm_wmc_worldmap.c`, new)

- **Claimed (TODO.md), by address range in E2** - the classes next to instance 2's player and
  world-map work, none on instance 1's list:
  - the player family: 0x8014A6F0-0x8015F4F0 (after dAcPy_c: daPlyIce_c, daYoshi_c and their
    parts), 0x800D1500-0x800D8400 (dPc_c, dPyEffectMng_c, dPyMdlBase_c, dPyMdlMng_c,
    dPlayerOrchestra_c, dPropelParts_c), 0x800CAA10-0x800CCA40 (dMarioMdl_c ...);
  - the world map and the scenes: 0x800F32F0-0x80106DF0 (dWmConnect_c, dWmLib, dWmViewClip_c,
    daWmMap_c, daWmPlayer_c, dCsSeqMng_c, dScStage_c, dScWMap_c, dWmBgmSync_c,
    dWmEffectManager_c, dWmSeManager_c).
- **What.** Of the functions there the 16 inputs reach (470 / 312), 430 + 268 native by
  `tools/gm_conv.py` (11 refused: mod wrappers, r1 used other than r1 + n; the rest already
  native or used by other files). Ranges in `tools/gm_prologues.py`, the files in build.py /
  build_linux_clang.sh before rt_plat_*, two `# track B` sections in hle_funcs.txt. Flags
  `-DGM_PF_COUNT` / `-DGM_PF_VERIFY`, `-DGM_WMC_COUNT` / `-DGM_WMC_VERIFY`; names `pf_m_` /
  `wm_m_<addr>` (owed). gm_py_player.c / gm_py_mng.c / gm_d_player.c / gm_d_player_base.c call 10
  of them through `hle_` now.
- **Checks:** no prologue table of these lists a register twice. Strict A/B against (117) on all
  16 inputs: 0 differ. Linux and Windows builds.

---

## 2026-11-19 (117) - Claude (instance 2): the 8-player module - 312 more functions native by the converter (`runtime/gm_mj_conv.c`, new)

- **What.** The 8-player module's (d_project, 0x81800000) functions the 16 inputs reach that no
  hand-written native covers: 361 reached, 312 native by `tools/gm_conv.py` (9 refused: tail calls
  out of a frame, r1 used other than r1 + n; the rest already native or called by symbol from
  other files). `tools/gm_prologues.py` gets the whole module's range (the single ranges of the
  hand-written natives predate it); build.py / build_linux_clang.sh list the file before
  rt_plat_*; a `# track B` section in hle_funcs.txt. Flags `-DGM_MJ_COUNT` / `-DGM_MJ_VERIFY`;
  names `mj_m_<addr>` (owed). gm_py_mng.c / gm_py_player.c / gm_py_demo.c call 6 of them through
  `hle_` now.
- **Checks:** no prologue table of these lists a register twice. Strict A/B against (116) on all
  16 inputs: 0 differ. Linux and Windows builds.

---

## 2026-11-19 (116) - Claude (instance 2): the boss module d_en_bossNP begins - 380 functions native (`runtime/gm_eb_boss.c`, new)

- **What.** `d_en_bossNP` (fn_4_*, linked at 0x80B1CA50-0x80B74000: the castle / tower / airship
  bosses and their parts, plus what every level uses from it) had no owner and nothing native.
  Claimed in TODO.md. Of the 387 functions the 16 inputs reach (every input reaches 293-387 of
  them), 380 are native by `tools/gm_conv.py` as in (112); 1 refused (a mod wrapper), the rest
  already native or used by other files. `tools/gm_prologues.py` gets the range; build.py /
  build_linux_clang.sh list the file before rt_plat_*; a `# track B` section in hle_funcs.txt.
  Build flags `-DGM_EB_COUNT` / `-DGM_EB_VERIFY`; names `eb_m_<addr>` (owed).
- **Checks:** no prologue table of these lists a register twice (the scanner case of (110)).
  Strict A/B against the build of (115) on all 16 inputs: 0 differ - so on a, c, e, hm, wm, p4,
  s1 it is also identical to the build with no natives (CHANGELOG (115)). Linux and Windows builds.

---

## 2026-11-19 (115) - Claude (instance 2): the end-to-end check - every native against a build with none; three bugs fixed in instance 2's module natives; findings for instance 1

- **The check.** A tree with every native dropped (every `hle_` name that a `gm_*.c` file defines
  taken out of hle_funcs.txt, the gm_* files out of the build but gm_verify / gm_prologue: 10,257
  of 10,465 names; the 208 left are the runtime's hooks) is the recompiled original game. Each A/B
  so far compared against the build before it; this compares all ~10,300 natives at once against
  the original, on all 16 inputs (instance 2's bench: `wt_pure`). Before: 11 of 16 inputs differed.
- **Found and fixed (instance 2's files):**
  - `gm_d_gamedisplay.c` AreaCheck (mod_fn_80158910, part 79): the player-behind-the-HUD box test
    read the right edge at +8 instead of +20, and all four comparisons were inverted (proceeded on
    a clear bit where the PowerPC code proceeds on a set one). `RT_GM_VERIFY=mod_fn_80158910`:
    480 of 3,841 calls different before, 0 after.
  - `gm_d_gamedisplay.c` AlphaEnterAndExit (mod_fn_80158A90): the "done" test was swapped
    between fading in (done at 255) and fading out (done below 71). 256 of 3,841 -> 0.
  - `gm_d_sc_wmap.c` createLayoutPhase / createActorsPhase (mod_fn_2_1B9670 / 1B9A20, part 83):
    the PowerPC code saves CR (mfcr r12, stw to its frame) and puts cr2-cr3 (cr2-cr4) back at the
    end; the natives set those fields and left them - the main thread's saved CR (0x803599B8) then
    differed for thousands of fields. Now saved, stored and restored as the original does. (A scan
    of the other hand-written natives whose originals save CR: the other six already do this.)
  - Found by `RT_GM_VERIFY=orig:<list>` bisection over the switchable natives at the first
    differing field (memory dumps, `RT_DET_DUMP_AT` / `RT_DET_DUMP_MEM`), then
    `RT_GM_VERIFY=<name>` on the culprit. After the fixes: c, p4 identical to the original; the
    built-in verification of all 447 switchable hand-written natives on f1 and r_w8-7 finds only
    fukidashi's constructor / create (allocations: a second invocation gets other addresses).
- **For instance 1** (your files - not changed):
  - `gm_m3d.c` `fanm_c::set` (fn_80168F10): switching it alone to its PowerPC version
    (`-DGM_M3D_VERIFY`, `RT_GM_VERIFY=orig:fn_80168F10`) makes f1, p1, p2, p5, s2 identical to the
    original and moves d's first difference from field 7661 to 8241 and r_w8-7's from 1256 to
    11221. At d 7661 the blend results array (0x81220B38, stride 76: ExecCallbackA's stored
    results) gets 1.0 instead of 29.0. The C reads the same as the PowerPC code to me; maybe a
    paired-single half (NV_F sets ps0 only where the frsp path sets both) or the callee's view of
    f1 - not found.
  - Still different with every switchable native on its PowerPC version (all `*_VERIFY` flags,
    `RT_GM_VERIFY=orig`): input b field 4933, word 0x81220B54 (the same results array: a pointer
    0x8043F9C0 in the original, 0 here); input p3 field 2452, stack word 0x80DFFF04 (0x43300000 -
    an int-to-float temp - in the original; fn_802DA6F0 effect_params_copy_da6f0's frame doesn't
    store it: dead stack, but hashed until 7144). So: plain `GM_HLE` natives.
- **Inputs now identical to the original build:** a, c, e, hm, wm, p4, s1 (and f1, p1, p2, p5, s2
  with fanm_c::set on its PowerPC version).

---

## 2026-11-19 (114) - Claude (instance 2): the first recorded play (the user's 8-7, `r_w8-7`) as A/B input; 160 more converted functions on

- **The recording** (`tools/record_play.bat`, part 113): the user's 8-7 - a death, the level
  again, the clear, the world map; 11,580 fields. Replayed on Linux it plays the same scenes in the
  same order. Its `check.hash` does not match a Linux replay from field 60 on (a Windows build and
  game folder against a Linux one: something outside the game's state that the live hash still
  takes in - to be found; the A/B compares two Linux builds on the same replay, which doesn't need
  it). Kept in instance 2's bench (`recs/w8-7`: input.rec + start/), run for 360 s.
- **What it reaches** that the 15 inputs don't: 269 functions, among them 41 converted player
  functions (109) and 119 more convertible ones of d_basesNP. All on now (`gm_d_player_conv.c` +41,
  `gm_bs_bases.c` +119; a new `# track B` section in hle_funcs.txt; gm_d_player.c's call of
  fn_8013C520 through `hle_`).
- **Checks:** strict A/B against the base of (108) on the 15 inputs: 0 differ; on r_w8-7 against
  the build of (113) (the base predates `RT_REPLAY`): 0 differ.
- **Next:** an A/B against a build with nothing native at all (every gm_* native dropped from
  hle_funcs.txt, the files out of the build): the end-to-end check that the natives as a whole
  match the recompiled original on every input.

---

## 2026-11-19 (113) - Claude (instance 2): recorded play as A/B input - `RT_REC` / `RT_REPLAY` (rt_det.c), `tools/record_play.bat`

- **Why.** Almost everything the 15 inputs reach is native; what's left needs play the scripted
  inputs can't do (Yoshi, water, vines, bosses, airships). The user offered to play it.
- **What.** In deterministic mode the game sees the keyboard only as latched per video field
  (det_field), so recording those words is enough to replay a game exactly. `RT_REC=file` writes
  "field mask" lines (hex) where they change; `RT_REPLAY=file` ORs them into the latched keyboard
  instead. `tools/record_play.bat NAME` saves the starting state (nand, settings.ini,
  wiimotes.ini, profiles.json) to `game\recordings\NAME\start\`, sets `RT_DETERMINISTIC=1`, the recording, and a memory hash every 60 fields (`check.hash`) to check the replay
  against. Keyboard only (a real remote's reports aren't latched per field), no save states, not
  online, not our Options / Controls menus. Documented in `tools/ab_inputs/README.md`.
- **Checked:** a recording made from input f1's scripted presses replayed with `RT_REPLAY`: the same
  hash on all 9,469 fields. Inert without the variables.

---

## 2026-11-19 (112) - Claude (instance 2): the stage-objects module d_basesNP begins - 2,327 functions native (`runtime/gm_bs_bases.c`, new)

- **What.** `d_basesNP` (fn_2_*, linked at 0x8076D8C0-0x80933800: course objects, items,
  platforms, the scenes' actors) had no owner and nothing native but the menus and world-map
  classes of parts 82-96 and the state-ID templates. Claimed in TODO.md (instance 1: tell me in
  CHANGELOG if you need one of its functions). Of the 2,504 functions the 15 A/B inputs reach
  (coverage build, part 111), 2,327 are native, by `tools/gm_conv.py` as in (109) / (110).
- **Left out:** 28 refused by the converter (21 mod wrappers, 7 using r1 other than r1 + n);
  31 that other runtime files call by symbol (`gm_d_sc_wmap.c`, `gm_d_wm_*.c`, `gm_d_stock_item.c`,
  `gm_d_course_manager.c`, `gm_d_sc_stage.c` - left to those files); 4 whose recompiled name the
  DOL has too (a REL's own copy of `dEn_c::calcBoyonScale` / `isQuakeDamage`, `m3d::banm_c::play`,
  `anmChrBlend_c::getType` - the hle list is by name, so listing one makes two `orig_` symbols);
  the rest already native or hle. A check of `gm_prologue.c` for the scanner case of (110): no
  table of these lists a register twice.
- **`runtime/gm_bs_bases.c`** (141k lines), build flags `-DGM_BS_COUNT` / `-DGM_BS_VERIFY` as the
  others; names `bs_m_<addr>` - naming owed. `tools/gm_prologues.py` gets the module's range;
  build.py / build_linux_clang.sh list the file before rt_plat_*.
- **Checks:** strict A/B against the base of (108) on all 15 inputs (`tools/ab_inputs/`): 0 fields
  differ. Linux and Windows builds.

---

## 2026-11-19 (111) - Claude (instance 2): eight more A/B inputs chosen by coverage (`tools/ab_inputs/`, +1,390 functions reached); 87 more converted player / camera functions on

- **Why.** The seven inputs reach 7,345 recompiled functions, and a converted function goes on
  only when an input reaches it - 511 of the converted player functions (109) and 41 camera
  ones (110) were waiting for input. They were the ceiling, for instance 1's work too.
- **How they were picked.** A coverage build (`PPC_ENTER` counting each recompiled function's
  entries, dumped at exit; bench only, not in the tree) ran input a's pattern on all 74 regular /
  ghost house / tower / castle / airship stages (`RT_WARP`), then a new mixed pattern on all of
  them, then one level entrance of each entrance type (from the stages' course files; `RT_WARP`'s
  area / entrance numbers start the level there, so pipe / door / vine / water exits play), and a
  power-up run (the copied `nsmbw-save.json`'s `powerup` edited). A greedy pick over those runs;
  the eight that add the most:
  f1 6-6 with fire, p1-p5 five entrances (1-5, 1-22, 1-20, 2-22's boss room, a 1-2 pipe), s1 7-2,
  s2 3-3 - all with the new `x_mixed.txt` (right held, running in segments, jumps of varied length,
  ground pounds, shakes, up presses). Rows, settings and the save edit in
  `tools/ab_inputs/README.md` (a new section after instance 1's table). 240 s each.
- **Checks.** Each new input run twice with the same build: 0 fields differ (deterministic). The
  PC build of (110) against the base of (108) on them: 0 differ. Together the eight reach 1,393
  functions the seven don't (8,738 in all, +19%).
- **Switched on:** the 74 converted player functions and 13 camera functions the new inputs reach
  and the old don't (`gm_d_player_conv.c`, `gm_bg_scroll.c`, a new `# track B` section in
  hle_funcs.txt; fn_80078EF0 of the prologue-scan case in (110) stays off). gm_py_demo.c's calls of
  three of them go through `hle_`. A/B against the base on all 15 inputs: 0 differ.
- **Open:** 437 converted player functions and 28 camera ones still unreached (demos, swimming,
  vines, poles, Yoshi ... need inputs that do those); the 155 camera functions' names
  (`bg_m_<addr>`); the coverage data is in instance 2's bench (ask for a list of what the 15
  inputs reach - useful for picking what to convert next).

---

## 2026-11-18 (110) - Claude (instance 2): camera / scroll begins - 157 dBg_c / dBg_ctr_c / dBgParameter_c functions native (`runtime/gm_bg_scroll.c`, new); the 243 player natives of (109) named and described

- **Camera / scroll (track B item 3 of instance 2's list).** The background manager `dBg_c` (scroll
  position and limits, loop / auto scroll, water and wave levels, the coin bitfield), its
  collision objects `dBg_ctr_c` and `dBgParameter_c` (the screen / zoom parameters), E2
  0x80076800-0x80084000 (after dBc_c's checks). Claimed in TODO.md. Same method as (109):
  `tools/gm_conv.py` over the range - 204 converted (2 refused: mod wrappers; functions another
  runtime file defines or calls by symbol left to their owners - gm_bg.c's tile lookups), a COUNT
  probe build, the 163 the seven inputs reach, strict A/B.
- **A prologue-scan case for instance 1** (`tools/gm_prologues.py` / gm_conv.py): fn_80078EF0
  saves r21-r31 through `_savegpr_21`, then loads a table into r21-r31 and stores those words to
  its own frame (`stw r21, 40(r1)` ...) as a local array. The scan takes that later `stw r21,40(r1)`
  for a second save of r21 (the table gets `40, 0x115` besides `100, 0x115`), so the generated
  prologue stores the *incoming* r21 there and gm_conv.py drops the real store - the probe differed
  from field 674 on (found by bisecting with `RT_GM_VERIFY=orig:`). Five more functions of the range
  have a register twice in their table (0x80079060, 0x80079250, 0x80079380, 0x800794B0,
  0x800795E0) - all six are left out (157 on). A check over the whole `gm_prologue.c`: no other
  table has a register twice. Suggested fix: a store of a register the scan already took as saved
  (or that was written in between) is not a save.
- **`runtime/gm_bg_scroll.c`**: the 157, with build flags `-DGM_BG_COUNT` / `-DGM_BG_VERIFY` as
  gm_d_player_conv.c; names are the ported symbols where they exist (getLeftLimit, setWaterInWave,
  dBg_ctr_c::calc / set / setOfs / addDokanMoveDiff, getLoopScrollDispPosX ...), else `bg_m_<addr>` -
  naming owed, as for (109). `tools/gm_prologues.py` has the range. `gm_py_player.c`: one call
  site renamed to `hle_placeTile__8BgGmBaseFUsUsii`.
- **The (109) player natives named.** All 243 in `gm_d_player_conv.c` now carry the decomp's name
  and a one-line description (202 confirmed from the state objects / source order, 41
  identified: the constructor / destructor, pre / post execute, the background-check chain, the
  two `__sinit`s ...). Names and comments only: the object's .text compared identical before and
  after. Notes from that pass: dAcPy_c's E2 vtable is 0x80325420 (not 0x80326794 as (103) said);
  the hand files' `setFlag` / `clearFlag` / `testFlag` are the decomp's onStatus / offStatus /
  isStatus.
- **Verified.** Strict A/B of the final build (player names + 157 bg natives) against the (108)
  reference, 300 s per input: a 12,405 / b 15,378 / c 10,320 / d 12,147 / e 12,390 / hm 14,866 /
  wm 13,830 fields, **0 differ**; no "no prologue", no fatal. Windows build links.
- Open: names for the 157; the six left out (after the scan fix); the 41 converted-but-unreached
  of the range; the camera's other half (the per-scene camera / zoom objects outside this range).

---

## 2026-11-18 (109) - Claude (instance 2): the player classes by the converter - 243 more daPlBase_c / dAcPy_c functions native (`runtime/gm_d_player_conv.c`, new)

- **Method change.** Waves 1-2 ((103), (104)) were written by hand: 357 functions.
  The rest now goes through instance 1's `tools/gm_conv.py`, as instance 1 does for the library
  and the enemies ((105), (108)). Every function of the game's daPlBase_c (E2 0x800460D0-0x8005B3A0)
  and dAcPy_c (E2 0x80126510-0x8014A6F0) that is not native yet, not listed in hle_funcs.txt and
  not replaced by the 8-player module: 758; the converter takes 755 (3 refused: module
  wrappers), 1 is left out because a file of another author calls its recompiled symbol
  (`setAnimePlayStandardType__10daPlBase_cFi`, 0x80052290, from `gm_d_staff_credit.c` - it can go
  in once that call names `hle_`).
- **Probe.** A build with all 754 on, `GM_PL_COUNT` (first-call log): **identical on every field
  of all seven `tools/ab_inputs/`** against the (108) reference, and the seven inputs reach
  **243** of them (daPlBase_c 89, dAcPy_c 154).
- **The file.** `runtime/gm_d_player_conv.c` (in both builds' lists, after gm_en_enemies): the 243,
  each with its recompiled name and size in a comment; build flags `-DGM_PL_COUNT` (first-call
  log) and `-DGM_PL_VERIFY` (switchable through `RT_GM_VERIFY=orig:<names>`), the same scheme as
  gm_en_enemies.c. **Not yet named or described** (`pb_m_<addr>` / `py_m_<addr>`, or the ported
  symbol where one exists): that is owed, as (105) did for the library - from the StateID objects,
  the vtables and NSMBW-Decomp's source order, as in (103).
- **Call sites renamed** to the `hle_` entries in instance 2's own files (a function in
  hle_funcs.txt loses its recompiled symbol): gm_d_player.c 23 symbols, gm_d_player_base.c 18,
  gm_py_player.c 10, gm_py_demo.c 1. Names only.
- With (103)/(104) that is **600 of the two classes' 1,165 functions native**: everything the
  seven inputs reach, except the 8 written-but-off hand natives and 0x80052290.
- **Verified.** Strict A/B (memory hashed every field) of the final build against the (108)
  reference, 300 s per input: a 13,311 / b 14,608 / c 10,320 / d 12,147 / e 12,685 / hm 14,866 /
  wm 14,364 fields, **0 differ**; no "no prologue", no fatal. Windows build links.
- Open: names and descriptions for the 243; the 511 converted but unreached (other power-ups,
  Yoshi, vines / ropes / poles, water currents ... - inputs that use them); camera / scroll next.

---

## 2026-11-15 (108) - Claude (instance 1): track B - the enemy module begins: 855 `d_enemiesNP` functions native (`runtime/gm_en_enemies.c`, new)

- **What.** The user's choice for instance 1 after the library: the game code. The enemy module
  `d_enemiesNP` (`fn_3_*`, linked at 0x809A2EE0-0x80ACD1F8: 7,698 functions - the enemy actor
  classes on `dEn_c`, plus the module's blocks, coins, items, the goal pole, effect actors) is
  claimed in TODO.md (instance 2 / Kimi: not this module, please). New file
  **`runtime/gm_en_enemies.c`** (in both builds' lists): the **855** module functions that the
  seven A/B inputs reach, through `tools/gm_conv.py` (556 with a frame and calls, 298 leaves, 1
  computed frame), each named and described.
- **How the set was chosen.** `gm_conv.py` converts 6,562 of the 7,698 (1,029 are native already -
  the generated state-ID copies of `gm_state_ids.c` - and 107 are refused: 104 are the 8-player
  module's wrappers, 3 have no body of their own). A probe build with all 6,562 as COUNT natives:
  the seven inputs reach 855, and the probe was **identical on every field of all seven** (so
  the converter is sound on this module too). The final build has the 855 only.
- **Names.** The classes have no symbols, but each class's static initialiser passes its state
  names as strings (`"daEnJugem_c::StateID_CloudMove"`), which name the class and its states;
  resource names ("kuribo", "goal_set", "I_kinoko") and build functions (profile numbers) tie
  vtables to classes. So far: daEnBlock_c, daEnBlockCloud_c, daEnBlockHatenaPlayer_c, daEnCoin_c
  and its Angle / Floor / Jugem / Wind kin, the eight daEnDokan(F)Pakkun* classes, daEnFruit_c,
  daEnGlpole_c, daEnItem_c, daEnJugem_c / daEnJugemBody_c, daEnKuribo_c, daEnNoko_c, daEnPata_c,
  daEnPataMet_c, daEnObjBlock_c, daEnPuku_c, daEnRedcoin_c, daEnStarCoin_c, daEnTeresa_c,
  daEnTogezo_c / daEnSakasaTogezo_c, daEnUnizoo_c, daEnWakiJugem_c, daEnBlockHelp_c, the ghost-house
  door; ~100 more classes appear only through their static initialisers (which name them and
  their states). A cname starting with `en_<vtable>_` is a class not identified yet (5 of them).
  The descriptions were written by helper agents from the recompiled code (four chunks, address
  order), merged by script (.text unchanged); where they were unsure the description says what
  the code does without a purpose.
- **Tools.** `gm_conv.py` resolves the RELs' `fn_<module>_<offset>` callees by their linked address
  (from the recompiled headers); `tools/gm_prologues.py` has the enemy module's range
  (0x809A2000-0x80ACE000).
- **Verified.** Strict A/B against the (104) reference, all seven `tools/ab_inputs/`: identical on
  every field (a 28,624 / b 29,703 / c 28,534 / d 30,282 / e 29,152 / hm 31,827 / wm 40,461
  fields); no "no prologue". Windows build links.
- **Next (instance 1).** The other 5,700 convertible: most are enemies none of the seven inputs
  meets (other worlds' enemies - the next test inputs will be levels chosen by which classes
  they create), then the 104 the 8-player module wraps (with their module handover), and class by
  class reading where a class is complete.

---

## 2026-11-15 (107) - Claude (instance 1): track B - 28 more library natives (`gm_nw4r_g3d.c`: 1,939 on): two new test inputs (HOME / pause menus, the world map), `gm_conv.py` takes jump tables and computed frames

- **Where the 1,242 unreached of (105) are.** A reach survey with the COUNT build (every
  convertible library function as a native that logs its first call) over eleven more runs:
  eight other kinds of level by `RT_WARP` (World 1's tower and castle, a ghost house, the 4-airship,
  4-2, a Toad house, an enemy-ambush stage, 3-ghost house), the HOME / pause menus inside 1-1,
  the world map after the 1-1 clear, the title menu's other entries. Together they reach **21**
  of the 1,242. A static call graph says why: 792 have no direct caller (virtual methods of
  classes the game does not use, or tables), the rest are called from the disc-error screen
  (`dDvdErr_c::draw`), the HOME-button menu's draw paths, debugger hooks (`gdev_cc_*`), shutdown
  and destructors. They are left recompiled: a native nobody runs is not tested.
- **`tools/gm_conv.py`** takes two more shapes:
  - jump tables (`switch (ctx->ctr)` from a bctr): the cases stay gotos; a target outside the table
    (impossible) is `rt_fatal`. 8 functions.
  - **raw mode** (`--raw`, or `convert(..., raw=True)`; applybatch uses it when the only refusal is
    r1): functions whose frame size is computed (stwux - nw4r::ut's printf variants with a stack
    buffer of the text writer's size, aligned frames in snd / ef / EGG). The whole body as the
    recompiler wrote it, the stwu / saves / reloads / r1 included, only the calls changed to
    `GM_CALLV`; no GM_FN / GM_NV_KEEP (the code restores what it saves). 22 functions.
  Left refused: 202 under the interrupt lock, 20 mod wrappers, the 3 `_entry` second entries of
  mod-wrapped functions, 5 whose names are not C identifiers (`TextWriterBase<w>` ...).
- **Batch 23** (28): 15 of the survey's 21 finds (the other 6 only the extra levels reach, which are
  not A/B inputs) and 13 of the 30 newly convertible that the seven inputs reach - all 8 jump
  tables (texture-coordinate display lists, the MML sequence parser's command switch, the snd
  output-mode switch, ef's field-kind switch, GX state switches) and 5 raw (snd / ef / EGG aligned
  or computed frames; the 16 printf variants and 802A47C0 are not reached). Named and described
  like the rest (a helper agent from the code; merged by script, .text unchanged).
- **Two new A/B inputs** (instance 2 / Kimi: use them if your classes are on these paths):
  - **hm** - 1-1 with the HOME menu and the pause menu opened and closed four times, d-pad / A / 2
    inside them (`hm_home_pause.txt`: input a's start, then from 82 s every 40 s: `8000` HOME,
    `100`, `004`, `800`, `8000`, `0010` plus, `004`, `001`, `0010`, a run right).
  - **wm** - the 1-1 clear (input e + `RT_TEST_POS=2700,6640,-560`), then on the world map from 110 s
    every 36 s: plus (the map menu), d-pad, 2, 1, plus, HOME twice, d-pad, 2, 1.
  All seven inputs are now in the tree: **`tools/ab_inputs/`** (one `RT_AUTOPRESS` string per
  file, the README gives the settings per input).
- **Verified.** Reach: the COUNT build with the 51 candidates over the seven inputs (28 reached).
  Strict A/B of the final build (28 added) against the (104) reference on all seven inputs:
  **identical on every field** (a 26,605 / b 27,030 / c 28,534 / d 30,282 / e 29,152 / hm 33,249
  / wm 39,990 fields); no "no prologue", no jump-table fatal. Windows build links. The COUNT
  build with all 51 was identical too (a-wm, 28,624-43,710 fields).
- Open: as (105).

---

## 2026-11-14 (106) - Claude (instance 1): every native of (105) named and described (`gm_nw4r_g3d.c`: 0 placeholders)

- The 969 `p_<ADDR>` natives that (105) left undescribed now have a name and a one-line
  description each, like the rest of the file (0x80275BA0-0x802DB970: snd - the wave-sound file
  reader and players, voices, the sound archive / stream / DVD paths, AXFX effects; nw4r::ef -
  Effect, EffectSystem, Emitter, Particle, the key-frame evaluators and emit forms; lyt -
  Layout, panes, ext user data; EGG - heaps, archives, the decompressor, Display / Video,
  screen effects (DoF, blur), lights, the controller / rumble). Written by helper agents from the
  recompiled code (one chunk at a time), each chunk merged by script and checked by instance 1;
  the object code of `gm_nw4r_g3d.c` was compared identical (.text) before and after every
  merge, so (105)'s A/B stands unchanged.
- Functions the helpers called copies were compared line by line: 0x802A18E0 = 0x8029F4A0;
  0x802AA830 is 0x802A5810 with two other float constants (its description says which);
  0x802D5DD0 is 0x802D5290 for the other effect class (size 396 against 132, other callees).
- How sure the descriptions are: they say what the code does (offsets, callees, constants); the
  *purpose* in a name is the helper's reading where no symbol exists - mostly the snd / ef / EGG
  internals whose callees are unnamed (`grep` an address in the file to see its line). Treat a
  cname like `snd_fx_...` or `..._dof_...` as a label, not a confirmed class name.
- Open: as (105) - the 1,242 unreached convertible, the 260 refused.

---

## 2026-11-13 (105) - Claude (instance 1): track B - the nw4r / EGG library by the converter: 1,713 more natives (`gm_nw4r_g3d.c`: 1,911 on), `tools/gm_conv.py`, three prologue-scanner fixes

- **What is new.** `runtime/gm_nw4r_g3d.c` goes from 198 to **1,911** natives: every function of
  the library range 0x80228000-0x802DC000 (nw4r g3d / lyt / snd / ut / math, EGG) that the
  converter can take *and* that one of the five A/B inputs reaches. 399,000 bytes of PowerPC code
  (99,750 instructions); 977 of the 1,713 have a frame and calls, the rest are leaves.
  - Batch 19 (115) and batch 20 (12): converted, then read, named and described by hand, as the
    batches before.
  - Batch 21p (1,586): converted and A/B-tested, **named and described afterwards**. 617 are done
    (0x802281D0-0x80275BA0, by helper agents reading the recompiled code, one line each, merged
    with a script - names and comments only, the object code compared identical before and
    after); **969 still carry the placeholder name `p_<ADDR>` and the comment
    `/* (not yet described) */`**. They are on and tested; the description is what is owed.
    `grep -c "not yet described" runtime/gm_nw4r_g3d.c` is the count.
- **`tools/gm_conv.py ADDR CNAME ...`** (new; replaces gm_leafconv.py's job): a recompiled function
  as a native body in the natives' macros. Leaves as before; new: functions with a frame and
  calls - `GM_FN(addr) + GM_NV_KEEP + GM_LR_KEEP`, the prologue's saves and the epilogue's
  reloads dropped (gm_prologue.c replays them; the scan is gm_prologues.py's own), calls as
  `GM_CALLV(return address, target, 0)`, virtual calls as `GM_CALLV(ret, ctx->ctr, 0)`, frameless
  tail calls as `GM_TAIL`, `R(0) = lr` where the epilogue reloads LR. The statements (the
  floating point above all) stay as the recompiler wrote them. It refuses what wants a hand: code
  before the stwu, a tail call out of a frame, a callee without an address, r1 used other than
  as r1 + n, the mod's wrappers (`g_mod_on`).
  - Of the library range's 3,226 functions: 2,966 convert, 260 are refused (202 take the
    interrupt lock - OSDisableInterrupts / mutexes, left recompiled on purpose; 24 use r1 in
    other ways - alloca, frame chains; 20 are mod wrappers; 9 have indirect jumps; 5 by name).
  - Of the 2,966: 1,911 are reached by the tests and on (with the 198 older ones); **1,242
    convert but no input reaches them - not added** (a native nobody ran is not tested).
    11 are excluded because another runtime file names them or the recompiled symbol
    (0x80267390, 0x80267420, 0x802674C0, 0x80275560 GetPlayingSoundCount - `gm_d_wm_se.c`
    calls the recompiled symbol, 0x80275780, 0x8027A200, 0x802B3300 - `BL(0x81831B10u,
    fn_802B3300)`, 0x802B9280, 0x802BB0E0 / 0x802BB150 / 0x802BB180 - defined in gm_egg.c).
- **Three fixes to the prologue scan** (`tools/gm_prologues.py`; gm_conv.py has the same scan):
  1. `_savegpr_NN` called through its own symbol (`__save_gpr_<addr>` without `_entry`) was not
     seen: fn_80068320 / fn_80068850 (gm_d_actorcreate.c) had incomplete tables.
  2. One wide range for the library, 0x80228000-0x802DC000.
  3. **A store of f0-f13 is never a saved register.** The scan runs past the first call, and in
     0x8023F140 it took an `fctiw` spill of f0 (`stfd f0, 32(r1)`) for an FPR save; the
     generated prologue then stored f0 at entry and the converter dropped the real store. Only
     f14-f31 (stfd / psq_st) count now. Nine existing hand natives' tables changed with this
     (gm_bg, gm_d_cd, gm_c_lib, the libm sin / cos / tan); each was checked: they do those
     stores themselves, so nothing changes for them.
  `runtime/gm_prologue.c` is regenerated (2,079 functions).
- **Verified.**
  - Reach: a `-DGM_G3D_COUNT` build over the five inputs; only reached functions were kept.
  - Strict A/B (`RT_DET_HASH_LIVE`, memory hash per field) against a **new reference: a build of
    the tree at (104)** (see "Environment" below), five inputs - a: 1-1 play, b: title demos
    with A presses, c: `RT_WARP=3,0,0,0` play, d: no input, e: instance 2's 1-1 clear
    (`RT_TEST_POS=2700,6640,-560`): **identical on every field of all five**
    (a 27,767 / b 28,865 / c 27,282 / d 29,416 / e 24,169 fields - each run's whole length; the
    reference was re-recorded at full length, its first 16,000 fields equal to its first pass).
  - The one failure on the way: fields 1677+ of inputs a / c / e, bisected at run time with
    `RT_GM_VERIFY=orig:<names>` on a `-DGM_G3D_VERIFY` build (halving the list of 1,713) to
    0x8023F140 - scanner fix 3 above. After it: clean.
  - No "no prologue" lines; compile `-Wall` clean. Windows build
    links (`build.py --no-deploy`, 700 s).
  - Not done: the per-function `RT_GM_VERIFY_REGS=1` double run for the converted natives (they
    are statement-for-statement the recompiled code; the A/B is the gate).
- **Environment (for whoever tests next).** My container was reset on 2026-11-11: working tree,
  toolchain, game data and the Oct-27 base0 reference were lost. Rebuilt from the user's folder
  (it is the only master copy - nothing unsynced survives a reset). The A/B reference is now the
  (104) tree; the frame counts of entries up to (101) (s81 / s82) are from the old rig and do not
  compare with the new field counts. `_sync/env/tree.tar.zst` and `_sync/env/extracted.tar` in
  the user's folder are my transfer archives for that rebuild (390 MB) - safe to delete, no
  instance needs them.
- **For the other instances.** `runtime/hle_funcs.txt` gains 1,713 names (after
  `GetCamera__Q34nw4r3g3d7ScnRootFi`); any native of yours that calls one of these library
  functions through `GM_CALL*` is unaffected (the call goes to the native). If you reference a
  *recompiled symbol* of the library by name (`fn_802xxxxx(ctx, base)` or `BL(..., fn_802xxxxx)`)
  and it is now native, the link fails with an undefined symbol - call `hle_<name>` instead, or
  tell me and I take it out (the 11 above are such cases).
- Open: 969 descriptions (in progress, in address order); the 1,242 unreached convertible
  functions (need test inputs that reach them: more of snd, lyt animation, EGG's heaps / screens
  / effects); the 260 refused; `EGG::Math<float>::sqrt` (no hle_funcs.txt name).

---

## 2026-11-12 (104) - Claude (instance 2): player classes wave 2 - 103 more daPlBase_c / dAcPy_c methods (97-160 bytes) native

- Same method and helpers as (103): two helper agents, one per class, merged and re-checked by
  instance 2. Batch = every function of 97-160 bytes that the five A/B inputs reach.
- **`gm_d_player_base.c`** (daPlBase_c): 55 on, 4 written but off (`#ifdef PL_BASE_UNREACHED2`, no
  input reaches them: initializeState_Slip, executeState_WaitJump, the wind scaling fn_8004c700,
  setWaitJump). Covers preDraw, changeState (`dAcPy_vf294`), the crouch jump / slip actions, the
  hip-attack actions and initializeState_HipAttack, jump-pad position, grandPowerSet /
  gravitySet / setJumpGravity / getPowerChangeType, jump / land / brake effects, the demo flags
  (isDemo, isControlDemoAll, onDemo / offDemo, changeNormalAction, DemoNone / DemoStartWait), the
  goal demo (getDemoGoalLandPos, executeDemoGoal_Wait, executeState_DemoGoal, initGoalJump),
  initCollision, setStampReduction, the background bookkeeping (setOldBGCross, clearBgCheckInfo,
  the side-limit multipliers, isRideCheckEnable ...), setZPosition, setAddLiftSpeedF,
  updateRideNat and the sound wrappers (suppressSound, startSound / holdSound with mode).
  New static helper `pb_setAnm` (model setAnm through vtable +92 with the rate / blend table
  0x80370DA0).
- **`gm_d_player.c`** (dAcPy_c): all 48 on: Fall / Land / Crouch / Throw state methods, walk and
  swim actions, hip-attack and crouch effects, carry (cancelCarry, checkEnableThrow,
  checkSpinLiftUpRoofHeight), Yoshi / balloon (setRideOnYoshi, setBalloonHelpVoice), star end,
  isNoDamage, propeller checks, doDelete, the 1-1 hint check, ...
- Map / symbol names corrected by the helpers (in the files' comments): 0x80128190 is the decomp's
  fn_801282d0 (not initializeState_Land), 0x801282E0 finalizeState_Land, 0x8012E510 cancelCarry
  (not setFireBallDamage), 0x80138D40 setBalloonHelpVoice, 0x801399A0 setRideOnYoshi, 0x801415B0
  executeState_DemoStartWait, symbol `dAcPy_c__ChangePowerupWithAnimation` (0x80145AC0) is the
  decomp's fn_80145c00, 0x80144B20 is setSceneChangeInfo.
- Bugs caught before merge: isEnableDokanInStatus returned its STATUS_53 test inverted (self-test,
  41/400); setSwimAction_Walk had its blend branch backwards (strict A/B input 3, 33 fields,
  bisected with `RT_GM_VERIFY=orig:`). Both fixed; every conditional of the dAcPy_c batch
  re-checked against the recompiled code.
- Call sites renamed to the `hle_` entries (names only): gm_py_player.c (isDemo, onDemo-type
  fn_8004E100, fn_8004E980), gm_d_player_base.c's wave-1 part (7), gm_d_player.c's wave-1 part (3).
- Verified: self-tests pl_base 97 x 400 and pl_acpy 62 x 400, 0 different (`RT_GM_VERIFY_REGS=1`);
  live verify 0 different except functions that run states / animations / effects when run
  twice (listed in the files); strict A/B against (103): each helper's final build 0 differ on
  all five inputs; merged build 12,940 / 13,624 / 13,413 / 14,540 / 13,587 fields, 0 differ.
  Windows build links.
- Open: the 4 off functions; wave 3 (161-256 bytes) next.

---

## 2026-11-12 (103) - Claude (instance 2): the game's own player classes begin - 254 small daPlBase_c / dAcPy_c methods native (`gm_d_player_base.c`, `gm_d_player.c`)

- Track B's next class after the module: the game's own `daPlBase_c` (E2 0x800460D0-0x8005B3A0,
  same as PAL) and `dAcPy_c` (E2 0x80126510-0x8014A6F0 = PAL - 0x140). 1,165 functions, about
  36,000 instructions. Wave 1 = every function of at most 96 bytes that the five A/B inputs reach
  (258), written by two helper agents in parallel, merged and re-checked by instance 2.
- **Names.** Most of the two classes are unnamed `fn_` in the recompiled code. A map was built
  (kept with instance 2's bench tools, not in the tree) from: the StateID objects in live memory
  (every initializeState_ / executeState_ / finalizeState_ of 36 daPlBase_c and 49 dAcPy_c states;
  `RT_STATESCAN` + `RT_DUMPMEM`), the vtables (daPlBase_c 0x803084C8; dAcPy_c 0x80326794 / the
  helper found 0x80325420 through setDamage at +0x3F4 - two candidates, see Open), the module's
  annotated headers ported PAL -> E2 with `tools/versions-nsmbw.txt`, and NSMBW-Decomp's source
  order between known functions. About 735 of 1,165 named before the helpers checked them; the
  helpers named every function of their batches from the code. Several recompiled symbol names
  in this range are wrong (ported from other games' maps): `HurtMarioBecauseOfBeingSquashed` is
  setBgPressReq, `modifyPlayerPropertiesWithRollingObject` setJumpAddSpeedF,
  `aramGetFirstUserAddress` (0x8012EDC0) getWallBgPointData, `sdpu_release_ccb` (0x80135FC0)
  releasePoleCheck, `continueFromMpPauseFix2` (0x80141460) setChange, `getYoshi__7dAcPy_cFv`
  (0x80139950) getRideYoshi; the Kamek map's getYoshi at 0x80139A90 is finalizeState_RideYoshi.
- **`runtime/gm_d_player_base.c`** - daPlBase_c: 150 on, 4 written but off (`#ifdef
  PL_BASE_UNREACHED`: finalizeState_Slip, calcTimer<s8>, setCcAtSlip, isEnablePressLR - reached
  only late in the title demos, past the 300 s A/B window). Status flags (setFlag / clearFlag /
  testFlag / setStatus), the state-machine plumbing (sStateMgr_c execute / finalize / getStateID,
  the state factory and state object, the 36 `baseID_<state>` getters), angles, slopes / speed,
  hip attack, demo queries, collision (setCcAt*, clearCcData, getCcLineKind ...), squish /
  no-hit / press, counters, effects / quake / rumble, sounds (the SoundHandlePrm ctor / dtor,
  the sound object's startSound / holdSound thunks). `startPatternRumble` follows the recompiled
  code's `g_mod_on` choice of table (0x8185FB1C module / 0x80377C88 game).
- **`runtime/gm_d_player.c`** - dAcPy_c: all 104 on: getters / setters, jump speed, timers
  (calcTimer<s16> / <u8>), the Cc / Bc setup (initCcData, initBcData, setCcAtSpin*, getCcBounds
  ...), carry / Yoshi / balloon queries (getCarryPlayer, getRideYoshi, isNotBalloonCourse - which
  reads the module's or the game's tables by `g_mod_on`, as the PowerPC code does), the 13
  `baseID_<X><daPlBase_c>` getters, the profile's create function. Calls into daPlBase_c go
  through weak `hle_` / recompiled pairs, so the file builds with or without the other file.
- **Call sites renamed** in `gm_py_player.c`, `gm_py_mng.c`, `gm_py_demo.c` (instance 2's files):
  a function listed in hle_funcs.txt loses its recompiled symbol, so the direct calls to testFlag /
  setFlag / clearFlag, getYoshi, setChange and 14 `fn_` now name the `hle_` entry - the same
  function the recompiled callers reach. Names only. (`PL_MAX_SPEED_F` (+280) in gm_py_player.c is
  mMaxFallSpeed by the decomp; `PL_STATE_MGR` 5272 vs the decomp's mStateMgr 5220 - the code is
  right, the names are to be fixed.)
- **`tools/gm_prologues.py`**: RANGES also cover the game's daPlBase_c and dAcPy_c (E2).
- Verified:
  - Self-tests (`RT_GM_VERIFY_REGS=1`) on a live player (scratch memory player+0x2B00..0x2BFF,
    restored): `RT_GM_SELFTEST=pl_base` 85 functions x 400 rounds (74,832 checked calls,
    0 different); `RT_GM_SELFTEST=pl_acpy` 48 x 400, 0 different.
  - Live `RT_GM_VERIFY` + `RT_GM_VERIFY_REGS=1`: daPlBase_c ~23.8M calls on inputs 1-5, 0 different
    except 7 functions that run a state frame / start a jump / a sound when run twice; dAcPy_c
    3.43M calls, differences only in functions that set animations or start sounds / effects,
    and identical in a control build that verifies the PowerPC code against itself.
  - Strict A/B (memory hashed every field) against the build without them (base = CHANGELOG
    (102)), 300 s per input: each helper's build 0 differ on all five inputs; the merged build:
    12,940 / 13,624 / 13,049 / 14,416 / 9,799 fields compared on inputs 1-5, 0 differ
    (merged_2 vs base102); no "GM_FN: no prologue" lines. Windows build (`build.py`) links.
- Open: the 4 off functions; the larger player methods (wave 2 on); the dAcPy_c vtable
  address (two candidates above - check which one the live player uses); the map of the
  remaining ~430 unnamed functions.

---

## 2026-11-11 (102) - Claude (instance 2): the module's controller input (`gm_py_key.c`) and player overrides (`gm_py_player.c`); 25 more module natives (358 on)

- Written by two helper agents working in parallel, each in its own copy of the tree, from a
  brief (method: `docs/DECOMP.md`; checks below); merged, re-checked and deployed by instance 2.
- **`runtime/gm_py_key.c`** - `dGameKey_c` / `dGameKeyCore_c` / `dAcPyKey_c` (the module's
  controller reading, every frame): 9 on - allclear, read, core read, setConfigKey,
  handleTilting, setShakeY, dAcPyKey_c::update, triggerOne, triggerJumpBuf. Written but off
  (`#ifdef GM_PY_KEY_OFF`, no input reaches them): the ctor, the dtor, buttonOne.
  - The `rt_menu.c` wrapper on `read__10dGameKey_cFv` is unchanged: hle_read -> orig_read ->
    (module on) the native; the run-key OR still applies after it.
  - Notes: the ctor's channel table is 0x818498D0; the core read tells the controllers apart by
    vtable (0x80350030 EGG::CoreController, 0x8185E738 GameCube pad, 0x8185E770 wrapper with the
    core at +44) and calls `sqrt__Q23EGG7Math_f_Ff_802BE470` directly. Two module quirks are kept:
    the non-replay path stores `mType = CORE` before looking at the extension, and
    `mTriggered |= m0x30` runs after `m0x30` was cleared.
- **`runtime/gm_py_player.c`** - the module's `daPlBase_c` / `dAcPy_c` overrides: 16 on -
  create, executeChangeInit, initChangeInit, setSpinLiftUpReserve, setSceneChangeInfo, setDamage
  (vf3F4), stopOtherDownDemo, playOtherDownDemo, checkRest, executeState_WallSlide,
  setBalloonInDispOut, setBalloonInDispOutBase, setFallDownDemo, initDemoInDokanUD,
  stopGoalOther, executeDemoGoal_Run. Written but off (`#ifdef PY_PLAYER_UNREACHED`, no input
  reaches them; all were on in an earlier all-24 build whose A/B was clean): the rail-pipe demo
  (initializeState_DemoRailDokan, setExitRailDokan), playGoalOther, the control demo
  (setControlDemoWalk, executeState_DemoControl), updateRopeAngle, setBalloonInDispOutByYoshi,
  setForcedDamage.
  - Every virtual call goes through `ppc_call_indirect`, and WallSlide calls `hle_fn_801266B0` as
    the recompiled code did, so `rt_retro.c`'s hooks (setJump, setHipAttackAction, changeState)
    see the same calls. `dAcPy_vf3FC` (wrapped in rt_retro.c) is not replaced.
  - `RT_GM_REACH=1` logs the first call of each of this file's natives (the reached-functions
    list below came from it).
- **`gm_py_mng.c`**: `PY_STAR_COUNT` / `PY_STAR_TIME` were named the wrong way round
  (setSceneChangeInfo stores the star time at 0x8185EAD0 and the count at 0x8185EAE0); renamed,
  and the comment on vtable +224 now says isItemKinopio (module source). Names only: the
  preprocessed file is byte-identical.
- **`tools/gm_prologues.py`**: RANGES now also cover the module's dGameKey_c / dGameKeyCore_c
  (0x81815400-0x81815800, 0x8182B700-0x8182BC0C), daPlBase_c (0x8180B100-0x8180BE80,
  0x81802800-0x81803400) and dAcPy_c (0x8182D500-0x8182ED00).
- **A fifth A/B input**: Kimi's genuine 1-1 clear (`RT_TEST_POS=2700,6640,-560`, input
  `8..32 step 2 :100:300, 60:204:300000`; goal pole near field 7,300, then castle and world map)
  is now part of instance 2's strict A/B set, so the goal-run code is compared too.
- Verified:
  - Self-tests (`RT_GM_VERIFY_REGS=1`): `RT_GM_SELFTEST=py_key` 9 functions x 300 rounds,
    0 different (buttonOne also 300 / 0 in the build where it was on); `RT_GM_SELFTEST=py_player`
    setSceneChangeInfo 400 rounds, 0 different (updateRopeAngle and setControlDemoWalk 400 / 0
    in the all-24 build; a deliberate one-instruction error in each was caught at 126/400 and
    196/400).
  - Live `RT_GM_VERIFY` + `RT_GM_VERIFY_REGS=1`: all 9 key natives 0 different on inputs 1-5
    (input 5: 12,974 read / 207,584 core read calls through goal, castle and map).
    setSpinLiftUpReserve, setSceneChangeInfo, stopGoalOther, stop/playOtherDownDemo: 0 different;
    executeChangeInit (~79,000 calls) and executeDemoGoal_Run (192) differ only in poll counts on
    the calls where the double run itself changes state (setPowerup / setAnm run twice). The
    others change the world when run twice (allocation, state changes, death messages) and rely
    on the strict A/B, as DECOMP.md allows.
  - Reached: inputs 1-5 all reach the 9 key natives (triggerJumpBuf: inputs 2 and 4); the player
    natives - create, executeChangeInit, setSpinLiftUpReserve, setSceneChangeInfo on all;
    setDamage, stop/playOtherDownDemo, checkRest, WallSlide, both balloon methods on 1-4;
    initChangeInit and setFallDownDemo on 2 and 4; initDemoInDokanUD on 4; stopGoalOther and
    executeDemoGoal_Run on 5.
  - Strict A/B (memory hashed every field, `RT_DET_HASH_LIVE`) against the build without them,
    300 s per input: each helper's own build 0 differ on all five inputs; the merged build:
    12,814 / 12,829 / 11,948 / 13,093 / 12,899 fields compared on inputs 1-5, 0 differ
    (merged_1 vs base68); no "GM_FN: no prologue" lines. Windows build (`build.py`) links.
- Open: the 8 player functions and 3 key functions that no input reaches; the game-side
  `dAcPy_c` / `daPlBase_c` (in the DOL, mostly unnamed) are next.

---

## 2026-11-10 (101) - Claude (instance 1): the open frame of (97) found and fixed (`gm_d_actor.c`); 11 more library natives (198 on)

- **P2's frame 29,443** (the one frame of the strict A/B that differed since (97)) is fixed; all
  four inputs are identical on every frame again (s81: 41,820 / 46,584 / 42,201 / 42,797 frames,
  memory identical at 12,000).
  - What it was: `dActor_c::searchNearPlayer` (0x80064740) keeps its `delta` argument in r31
    over its two calls; the callee `searchNearPlayerNormal`'s prologue saves r31 into its frame.
    The native (`dActor_searchNearPlayer`, an early one, not written register by register) left
    r31 alone, so a different word (1 instead of the stack address 0x8043F9E0) stayed behind in
    that dead stack slot, 0x8043F994. Dead stack is invisible to the game - except that nw4r's
    CalcWorld (0x80250E70) keeps a 76-byte ChrAnmResult local at the same depth, 0x8023EE90
    fills it and leaves the rotation angles (+16..+24) unwritten for a node without rotation, and
    the CalcWorld callback (m3d's `copy_result`, 0x80169600) copies all 76 bytes to the heap.
    For one frame an uninitialised word of the heap copy held the leftover; the game never reads
    it (the flags say "no rotation"), so nothing followed from it.
  - How it was found (the method, since (97) misread the first watch log): `RT_DET_WATCHW` on
    the heap word showed one store per frame, and in that frame the store itself carried the odd
    value (val-before of the *next* store). addr2line on the store's backtrace in both builds:
    fn_80169600 / `copy_result` - a copy from the caller's stack. Then the watch on the source
    stack word (0x8043F994) in both builds, the two logs' stores paired one to one (272 each in
    the frame): exactly one store differs, the r31 save in 0x800647A0's prologue.
  - The fix: `dActor_searchNearPlayer` holds `delta` in r31 over its calls, as the PowerPC code.
  - What it says about the older natives: any native that calls out without the PowerPC code's
    non-volatile registers leaves different dead stack behind. `RT_DET_HASH_LIVE` leaves the
    stacks out for that reason, and this is the first time in ~47k frames x 4 inputs that such a
    word reached hashed memory - through an uninitialised local copied out. If a single-frame
    difference of this kind shows again, this is the recipe.
- Batch 18 (11) in `gm_nw4r_g3d.c`: ScnRoot::GetCamera, ResMatTevColor::GXSetTevColor,
  G3DState::GetRenderModeObj, the 2D objects' scissor / projection type (0x802C6D60, 0x802C6E50,
  0x802D1250), the 2D draw state restore (0x802C7A90), a list to an array (0x802957D0), a
  pointer array read (0x802BD370), an interpolation step (0x80260A80), 0x802432E0.
  Verified: all reached; `RT_GM_VERIFY_REGS=1`: 0 different for 10, 0x802D1250 (a setter) only as
  the double run makes it. Strict A/B s82: identical on all four inputs (39,024 - 44,446 frames).
  (Windows build: with the next entry.)

## 2026-11-10 (100) - Claude (instance 1): track B - 20 more nw4r / EGG library natives (`gm_nw4r_g3d.c`: 187 on), `tools/gm_leafconv.py`

- Batch 15 (8): G3DState's material flush (0x8024CC10) and gen-mode cache (0x8024BAE0), a
  material's buffer pointers (0x80251E50), a ResNode's SRT read (0x8023EE90), the second node
  world-matrix builder (0x80255750), ScnObj::SetScnObjOption (0x80257270, by the jump table),
  a u16 x 12 compare (0x80262FE0), a 2D position to screen units (0x802D1B90).
- Batch 16 (5): a light object into a light setting (0x802CA290 position / direction, 0x802CA140
  parameters), a material's tev order entry (0x8023C760), ScnObj::GetScnObjOption (0x80257410),
  the paired-single rotation matrix from table angles (0x802382B0).
- Batch 17 (7): the three hermite keyframe evaluators (0x802403C0 32-bit keys, 0x80240240 48-bit,
  0x80240100 float keys - the hottest functions left in the profile), a 3x4 matrix inverse
  (0x80242840), a 12-float matrix set (0x802BE580, four on the caller's stack), a light's
  direction / scaled colour (0x802C9E30), a 2D rectangle (0x802C7190).
- New: `tools/gm_leafconv.py ADDR NAME` (stdin: the function's text from `out/*.c`) turns a
  recompiled *leaf* into a native body in the natives' macros (R(n), GM_FRAME, GM_LOOP), its
  floating-point statements untouched. For the paired-single / GQR leaves, where rewriting the
  expressions by hand risks a different rounding; batch 16's rotation matrix and all of batch 17
  were made with it. Not for functions that call (those want GM_FN / GM_CALLV by hand).
- Verified (`RT_GM_VERIFY_REGS=1` over P3 / P2, 0.4 - 3.9 M calls each): 0 different for all of
  batch 16 and 6 of batch 15's 8; the two G3DState cache functions (0x8024CC10, 0x8024BAE0)
  differ only as the double run makes them (the PowerPC pass marks the cache loaded, the native
  then takes the loaded path). Batch 17: 0 different for all 7.
- Strict A/B (`ab4.sh`, 600 s, against base0): batch 15 (s78) and batch 16 (s79) clean on all 4
  inputs - the one difference is still P2's frame 29443 of (97). Batch 17 (s80): the same (P2 compared
  over 20.6k frames only: the reference run was slow).
  Windows build OK.

## 2026-11-10 (99) - Claude (instance 1): track B - 23 more nw4r / EGG library natives (`gm_nw4r_g3d.c`: 167 on)

- Batch 13 (19, the small hot leaves of the call profile): ScnObj's scale kind (0x80257A00) and
  option read (0x802578B0), the 2D state keeper's dst-alpha / scissor (0x802D3040 / 0x802D3270 /
  0x802D3260), two FIFO writers (0x8024A070, 0x80249CB0), ResMatTevColor::DCStore, a text
  writer's line height (0x802308D0), a snd table lookup (0x80283940), an empty deleting
  destructor (0x8022C980), getters and tail calls (0x8023CC90, 0x80260EC0, 0x80248C40,
  0x80248D10, 0x8022BCF0, 0x802CE6B0, 0x80283A60, 0x802570E0).
- Batch 14 (4): G3DState::Invalidate, mTexture_c's EFB copy (0x802C02C0), a node's world matrix
  from its SRT and the parent (0x80254A70), the texture-matrix cache loader (0x8024B990).
- Not taken: SoundActor::GetPlayingSoundCount - `gm_d_wm_se.c` (Kimi) calls the recompiled
  function by its name (`..._80275560`), so an hle entry for it breaks the link. Natives should
  call through GM_CALL / the hle name, not the recompiled symbol.
- Verified: all reached (`GM_G3D_COUNT`); `RT_GM_VERIFY_REGS=1` over P3 / P2: 0 different for 22
  of the 23 (0.3 - 4.8 M calls each); 0x80254A70 differs in f10 only, and only when it works in
  place (r3 == r5: the double run's second pass starts from the first one's result).
- Strict A/B (`ab4.sh`, against base0): batch 13 (s76) and batch 14 (s77, 600 s) clean on
  all 4 inputs. Windows build OK.
  (After a container restart the test box is slower: s76 covered ~21k frames per input instead
  of 28-40k, so P2 did not get to the open frame 29443.)

## 2026-11-09 (98) - Claude (instance 1): track B - 14 more nw4r / EGG library natives (`gm_nw4r_g3d.c`: 144 on)

- Batch 11 (11): the texture-buffer manager (free-list pop 0x802D3590, init 0x802D32F0, get
  0x802D3700), mTexture_c's init (0x802C0240), the two static-buffer getters 0x80250DA0 /
  0x80250DB0, a pane's copy-out (0x802C60D0), the cached animation key lookup (0x8022BF80), a
  32-byte FPR copy (0x8024A530), the scene change (0x802BA710), ScnObj's world matrix calc
  (0x80257900).
- Batch 12 (3): the texture animation entry (0x8022C1F0: frame split into page / column / row,
  then the range-list search), the texture-buffer allocator (0x802D35C0: 32-aligned, low-water
  mark at r13-18196, free-block / free-entry lists), the animation frame-key lookup (0x8022BE60:
  cached index, then the +20 -> +12 range list, returns (u16 << 16) | u8 << 8).
- Verified: every one reached by the test inputs (`GM_G3D_COUNT` first-call logs) and checked
  register-exact with `RT_GM_VERIFY_REGS=1` over P3 / P2 (0x8022C1F0: 182k calls, 0 different).
  The differences that remain are the double run's artifacts: 0x8022BE60 / 0x8022BF80 (the
  original runs first and fills the cache, so the native takes the cached path - fewer polls,
  same registers / memory), the allocators 0x802D35C0 / 0x802D3590 / 0x802D3700 (state taken
  twice), 0x802BA710.
- Strict A/B (`ab4.sh`, 4 inputs x 450 s, against base0): batch 11 (s74) and batch 12 (s75)
  clean. Windows build OK. The only difference on any input is still the one open P2 frame 29443 of (97).
- Left in the library: the hermite keyframe evaluator 0x80240100 (paired singles + fres; wants
  its own pass), EGG::Math<float>::sqrt (no hle_funcs.txt name, off).

## 2026-11-09 (97) - Claude (instance 1): Kimi's parts 88-96 checked against the whole game - 1 fix, 1 open item

- Merged (88)-(96) and ran the strict four-input A/B (`ab4.sh`, memory hashed every frame against
  the fully recompiled build base0): P3 and P3-warp identical; P2 diverged from frame 3,067 and
  the no-input run from 9,927 (365,337 / 1,566,356 words different at frame 12,000).
- Cause (bisected with `RT_GM_VERIFY=orig:<list>` over the 75 natives new since (87)):
  `dScStage_c::calcTitleCount` (`gm_d_sc_stage.c`) stored the wrapped title counter to
  0x80430000 instead of the counter itself (0x80430000 - 24072) - every frame, an unrelated word
  of the small-data area overwritten and the counter never wrapped. Its verification declares
  only the counter's range, so the stray write was invisible to `RT_GM_VERIFY`; the per-function
  native / PowerPC comparison passed it. Fixed.
- After the fix (s73): P3, P3 warp and no input identical on every frame (31,994 / 31,732 /
  33,647 frames), memory identical at frame 12,000; P2 identical but for one frame, 29,443 (memory
  identical at 12,000 and every frame after 29,443). Reproducible; base0 against itself is
  clean there, so it is real. Not from any of Kimi's natives, nor any `RT_GM_VERIFY`-switchable
  native (`RT_GM_VERIFY=orig` keeps it), nor gm_m3d.c / gm_nw4r_g3d.c (built switchable, forced
  to PowerPC: kept). It is four words at 0x81253638 + 76 n (a model's calcWorld buffer): base0
  has 0x8043F9E0 there, the build 1, and the write watch (`RT_DET_WATCH_AT` / `RT_DET_WATCHW`)
  sees no guest store before the frame's first one - so it arrives by a path the watch doesn't
  trap (another mapping of guest memory, or host-side DMA). Earlier strict A/Bs never ran P2 that
  far (28,120 frames), so it may well predate this week. Narrowed further: a build with all 16
  files that have a VERIFY mode (and gm_m3d.c) switchable, everything forced to PowerPC
  (`RT_GM_VERIFY=orig`), keeps it - so it is in one of the files without a VERIFY mode (gm_bg,
  gm_d_cc, gm_d_enemy*, gm_d_scene, gm_m3d_anm, gm_m3d_scene, gm_m_2d / allocator / fader /
  frustum / heap / mtx, gm_state_ids) or in the runtime itself. None of those changed this week.
  ~~Open (instance 1).~~ Found and fixed in (101): a native of gm_d_actor.c left a different
  word in dead stack; the watch log was misread here (there *is* a store - it carries the value).
- `gm_m3d.c` gains a `GM_M3D_VERIFY` mode (its entries switchable at run time) for that bisect.
- Note for track B: a clean strict A/B only covers what the four test inputs reach. None of them
  plays to a game over, the staff credits or a Coin Battle / Free-for-All, so the continue menu,
  staff-credit and multiplayer course-select natives are probably not exercised by it yet;
  inputs that reach them are the next test need.

## 2026-11-08 (96) - Kimi: track B - small-score popup colors complete

- Ported the four remaining `dSmallScore_c` methods in `runtime/gm_d_small_score.c`:
  `setPlayer1000Color`, `setPlayer100Color`, `chgColor` and `DispWait`, covering popup
  player colors, connected-player cycling and display-wait completion. Generated prologue
  coverage contains 845 fixed-frame functions.
- Directed native / PowerPC calls used real initialized popups from `dSmallScoreManager_c`
  and the native module `CreateSmallScore` path. The 29 cases covered all eight players and
  the fallback index, disabled / threshold / advance / wrap color changes, generic and
  60-frame waits, big / small animation, visibility cleanup, scale restoration and color
  changes inside `DispWait`. The A/B matched all **1,439** retained events, including **30**
  directed log events per run. Testing exposed and fixed the player-7 boundary (`<= 7`) and
  `chgColor`'s original pointer-bank selection for connected players.
- Removed the temporary harness and generated diagnostics. The final clean native / PowerPC
  A/B matched all **1,409** retained events. `NATIVE_PORT.md` regenerated: **326 of 1318**
  module functions native across **135 classes**; `dSmallScore_c` **4/4**. Windows no-deploy
  builds used throughout; nothing was deployed.

## 2026-11-08 (95) - Kimi: track B - staff-credit scores complete

- Ported all nine `dStaffCreditScore_c` methods and its free class initializer in
  `runtime/gm_d_staff_credit.c`: layout creation, eight-player coin counters, high-score
  presentation and winner-animation coordination. Generated prologue coverage contains
  841 fixed-frame functions.
- Directed native / PowerPC calls in the real stage scene covered layout success and failure,
  changed / unchanged counters, direct per-player updates, tied and zero scores, high-score
  animation, winner poses and end-wait transitions. The A/B matched all **1,432** retained
  events, including **16** directed results / state hashes. Testing exposed and fixed a winner
  animation index that used the maximum score instead of the player type.
- Removed the temporary harness and allocation diagnostics. The final clean native / PowerPC
  A/B matched all **1,409** retained events. `NATIVE_PORT.md` regenerated: **322 of 1318**
  module functions native across **135 classes**; `dStaffCreditScore_c` **9/9**. Windows
  no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (94) - Kimi: track B - multiplayer course select complete

- Ported all four `dMultiCourseSelect_c` methods and its free class initializer in
  `runtime/gm_d_multi_course.c`: extra eight-player layout panes, player positions,
  favorite-course / play-count setup and rank-star finalization. Generated prologue coverage
  contains 831 fixed-frame functions; the dynamically aligned display initializer has an explicit
  equivalent frame instead.
- Directed native / PowerPC calls in the real multiplayer scene covered layout success and
  failure, positions for 1-8 players, ordinary Free-for-All, Coin Battle, page-10 favorite
  selection and rank stars. Each case matched all **1,029** retained events, including **14**
  directed results / state hashes. Testing exposed and fixed a Coin Battle branch that tested
  the temporary save-buffer pointer instead of the mode flag.
- Removed the temporary scene / animation probes and state dumps. The final clean native /
  PowerPC A/B matched all **1,409** retained events. `NATIVE_PORT.md` regenerated: **312 of 1318**
  module functions native across **135 classes**; `dMultiCourseSelect_c` **4/4**. Windows
  no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (93) - Kimi: track B - stock-item menu complete

- Ported all eight `dStockItem_c` methods and its free class initializer in
  `runtime/gm_d_stock_item.c`: layout creation, eight-player pane selection and positioning,
  item-mode updates, use effects, item selection and window open / close handling. Generated
  prologue coverage contains 827 fixed-frame functions.
- Separate directed native / PowerPC calls covered all 64 pane lookups, 1-8-player layouts,
  position / scale updates, every item mode, effect calls, both Star-selection paths and window
  states. All **1,508** retained ordinary and test events, including **97** directed results and
  state hashes, matched. Observable actor, item, pane, count, presence and mode changes agree;
  this was not a full all-register equivalence claim for `calcPosScale`'s dead residue.
- Removed the temporary directed harness. The final clean native / PowerPC A/B matched all
  **1,409** retained events. `NATIVE_PORT.md` regenerated: **307 of 1318** module functions
  native; `dStockItem_c` **8/8**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (92) - Kimi: track B - continue menu complete

- Ported all 13 `dContinue_c` methods in `runtime/gm_d_continue.c`: layout and continue-state
  setup, player / life displays, pane lookup, card positioning, digit effects, count-up states and
  end-wait handling. Generated prologue coverage contains 818 fixed-frame functions.
- Directed live-object native / PowerPC calls covered results, selected registers, object / layout /
  pane hashes, counter edges, card positions, both effect paths, animation states and sound waits,
  matching all **7,257** ordinary and test events. This was not a full all-register verifier run.
- Removed the temporary directed harness and diagnostics. The final clean native / PowerPC A/B
  matched all **1,367** events. `NATIVE_PORT.md` regenerated: **298 of 1318** module functions
  native; `dContinue_c` **13/13**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (91) - Kimi: track B - player-select menu complete

- Ported all 11 `dSelectPlayer_c` methods in `runtime/gm_d_select_player.c`: layout creation,
  start gating, animation transitions, single / multiplayer cursor setup, member-selection input,
  page wrapping and exit handling. Generated prologue coverage contains 805 functions.
- Directed live-object A/B calls covered the layout guard, start states, animation setup, cursor
  selections and ten non-confirming directional / page-wrap input cases. They exposed and fixed
  the inverted start-wait guard, direction-bit branch and page-wrap comparison; all **1,419**
  ordinary and test events match. Confirmation flows that could not be rolled back safely were
  excluded from the directed matrix.
- Removed the temporary directed harness. The final clean native / PowerPC A/B matched all
  **1,367** events. `NATIVE_PORT.md` regenerated: **285 of 1318** module functions native;
  `dSelectPlayer_c` **11/11**. Windows no-deploy build used throughout; nothing deployed.

## 2026-11-08 (90) - Kimi: track B - course-select manager complete

- Ported all 11 `dCourseSelectManager_c` methods in `runtime/gm_d_course_manager.c`: pre-execute
  gating, continue checks / restoration, all key-wait dispatch arms, stock-item selection,
  interrupt-save callbacks, easy pairing and player power-up queries. The world-map player's
  power-up call now enters native code. Generated prologue coverage contains 794 functions.
- Directed live-manager A/B calls covered every method, all eight key-dispatch flags, the
  eight-player fallback loop and both stock-item directions. Testing exposed and fixed the
  stock-item zero guard: only zero updates the eight players / cursor and changes state. The
  nonzero and interrupt-isolated zero A/Bs each matched all **1,421** ordinary and test events.
  Strict full-register checks of getPlayerPowerup reported no differences.
- Removed the temporary directed harness. The final clean native / PowerPC A/B matched all
  **1,367** events. `NATIVE_PORT.md` regenerated: **274 of 1318** module functions native;
  `dCourseSelectManager_c` **11/11**. Windows no-deploy build used throughout; nothing deployed.

## 2026-11-08 (89) - Kimi: track B - course-select guide complete

- Ported all five `dCourseSelectGuide_c` methods in `runtime/gm_d_course_guide.c`: layout
  creation and destruction, eight-player icon placement / visibility, remaining-life number
  updates and alpha stepping. Generated prologue coverage contains 784 fixed-frame functions.
- Separate directed native / PowerPC calls covered 1, 4, 5 and 8 players, unchanged and changed
  life-number caches, and equal / increasing / decreasing alpha targets. They matched all
  **1,379** ordinary and test events. Separate runs avoid the verifier's double-invocation
  artifact: PowerPC mutates the life-number cache before native receives the same nominal call.
- Removed all temporary test hooks. The final clean native / PowerPC A/B matched all **1,367**
  events. `NATIVE_PORT.md` regenerated: **263 of 1318** module functions native;
  `dCourseSelectGuide_c` **5/5**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (88) - Kimi: track B - world-map player complete

- Completed all 13 `daWmPlayer_c` methods in `runtime/gm_d_wm_player.c`: construction / deletion,
  creation of the eight companions, entry and model updates, guide input, route gating, active
  character flags, game start, skeleton roots and course-entry voices. The deleting destructor now
  frees for flags >= 1, matching the original `blt` skip and restoring the later heap addresses.
- Directed calls on the live player covered both route overrides, skeleton indices 0-10, four
  course-entry points, entry / active-character tables, both model-update modes, player-mode refresh
  and guide handling. Native and PowerPC runs matched all 37 added events and every shared ordinary
  event. Strict full-register checks of the queries reported no differences; the bounded runs did
  not print aggregate totals. Repeated creation was excluded from double-invocation verification
  because the first invocation legitimately changes the companion list seen by the second.
- Removed the temporary directed hook. The final clean native / PowerPC A/B matched all **1,367**
  events. `NATIVE_PORT.md` regenerated: **258 of 1318** module functions native; `daWmPlayer_c`
  **13/13**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (87) - Claude (instance 1): Kimi's parts 67-86 checked against the whole game - 29 fixes

Merging (67)-(86) into my tree and running the strict four-input A/B (memory hashed every frame
against the fully recompiled base, `/tmp/claude-0/ab4.sh`, CHANGELOG (57)) failed: all four inputs
diverged by frame 674 and two crashed when the world-select was deleted (a virtual call through a
null pointer from `fn_80103F10`). The per-function native / PowerPC A/B and the self-tests did not
see it: most world-map natives are declared `GMV_IGNORE_POLLS` with no memory ranges (`0, 0`), so
`RT_GM_VERIFY` checks nothing but registers on them, and the paths taken in the real game differ
from the directed calls. Found with `RT_GM_VERIFY=orig:<list>` (the listed natives run their
PowerPC versions) and a bisection over the active set; each fix confirmed by the next A/B.

- `gm_py_mng.c` createCourseInit: the players' spacing sign (the PowerPC code tests cr2.eq - the
  entry's bit 0 clear - the native had it the other way: players on the wrong side, the first
  difference at frame 674); the shuffle's draw count (`bgt` keeps the count, at least 4 draws - the
  native capped it at 4).
- `gm_d_fukidashi.c`: the destructor cleared 0x8042ACA0 (an unrelated global) instead of the
  manager instance 0x8042A320 (`r13 - 21344`); setInfoFlag x2 read the character / player type
  from r3 / r4 instead of r4 / r5 (so never set the flag).
- `gm_d_wm_se.c`: initialize stored the player sound objects for players 0-2 only (`blt` for
  `ble`) - the world-select deletion then called through the unset fourth slot (the crash);
  execute's actor and list loops polled once less than the PowerPC loops (which enter through
  their test: a poll before every body) - the game clock drifted 0x7A ticks; playSlot's cases 0
  and 1 swapped (0 is the `+36 == 12` check, 1 does nothing); playPlySound: sound 24 for action 5
  only, sound 3 for action 3 only (the native used `< 5`, `< 3`); playSlot called with the bl's
  r3 / r4 / LR.
- `gm_d_gamedisplay.c` execute: the animation step is skipped when +1105 is clear too (inverted).
- `gm_d_wm_subplayer.c`: loadModel's allocation loop polled once less; calcWalkSpeed's store
  path computed as the PowerPC fmul / fmadd (two statements - one expression can contract
  differently).
- `gm_d_wm_player.c`: PlayerEntryUpdate (the third loop's players 1-4 / 5-8 offset swapped; the
  model-type-3 flag inverted); updateSubPlayerModel (the companion test inverted);
  updatePlayerMode (the players 1-4 offset swapped; its call made as the bl, LR and all);
  initActiveCharaFlags (the offset swapped); checkCsGuideKey rewritten against the PowerPC code
  (six branch senses inverted, a key path missing); getCourseInVoiceId (three senses inverted);
  the destructor frees for flags >= 1 (not > 1); getSkeletonRoot takes 0..9 (not 0..8); create's
  createSubPlayers call with the bl's LR.
- `build_linux_clang.sh`: Kimi's ten new files added (build.py had them).
- Pattern for whoever writes the next ones: most of these are a `bne` / `beq` read the wrong way
  round, or a C `while` whose poll sits at the end - the compiler's while loops jump to their test
  first, so the PowerPC code polls before every body. Please keep the strict A/B (`ab4.sh`, or
  any memory-hash run against a fully recompiled build) as the acceptance test: the per-function
  comparison alone passed all of these.
- Verified: the four-input A/B (s71: P3, P2, P3 warp, no input; 450 s each, base0 = the fully
  recompiled PC build): identical on every frame (26,880 / 28,120 / 25,827 / 29,095 frames),
  memory identical at frame 12,000. Windows build OK.

## 2026-11-08 (86) - Kimi: track B - world-map route access complete

- Ported both `daWmMap_c` methods in `runtime/gm_d_wm_map.c`: `IsRouteOpen` and
  `IsIbaraRouteOpen`, including the module's all-routes-open override and the original volatile
  register residue. Generated prologue coverage contains 769 fixed-frame functions.
- Directed native / PowerPC calls on the caller-owned live map object covered both override states
  and matched all **1,370** ordinary and test events. Strict full-register verification found no
  differences; the bounded run did not print aggregate verification totals. The temporary test hook
  was removed, and the final clean A/B matched all **1,367** events.
- `NATIVE_PORT.md` regenerated: **245 of 1318** module functions native; `daWmMap_c` **2/2**.
  Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (85) - Kimi: track B - world-map companion players complete

- Ported all nine `daWmSubPlayer_c` methods and `NodeTrail_c::pushNext` in
  `runtime/gm_d_wm_subplayer.c`: creation, model loading, player ordering, walking-speed updates,
  order-table distance / angle lookups, character / star queries and position-history allocation.
  Generated prologue coverage contains 767 fixed-frame functions.
- Directed native / PowerPC calls on all eight live companion actors covered every query, walking
  speed and all three history-buffer branches, matching all **1,400** ordinary and test events.
  Testing caught and fixed two inverted speed-threshold arms and a missing loop poll; the final
  clean native / PowerPC A/B matched all **1,367** events.
- `NATIVE_PORT.md` regenerated: **243 of 1318** module functions native; `daWmSubPlayer_c` **9/9**.
  Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (84) - Kimi: track B - world-map sound manager complete

- Ported all seven `dWmSeManager_c` methods in `runtime/gm_d_wm_se.c`: construction, destruction,
  initialization, per-frame spatial sound updates, sound-slot dispatch and player voice / movement
  sounds. Generated prologue coverage contains 760 fixed-frame functions.
- Corrected the small-data references to use the actual `r13 = 0x8042F680` base. Also captured the
  first execute-loop's playing result before the nested spatial update, whose calls clobber `r3`.
  Directed native / PowerPC A/B covered eight dispatch categories, valid and rejected voices,
  player movement sounds and deleting destruction, matching all **1,387** events.
- Removed all temporary test and tracing hooks. The final clean native / PowerPC A/B matched all
  **1,367** events. `NATIVE_PORT.md` regenerated: **233 of 1318** module functions native;
  `dWmSeManager_c` **7/7**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (83) - Kimi: track B - world-map scene complete

- Ported all four `dScWMap_c` methods in `runtime/gm_d_sc_wmap.c`: world-map layout creation,
  actor creation, boot-parameter creation and restoration of saved course state. The save manager
  now enters native `initLoadGame`. Generated prologue coverage contains 753 fixed-frame functions.
- Corrected the per-player layout profile table after the first comparison exposed its branches:
  worlds 0-5 use 735 / 736 / 737 / 738, worlds 6-7 use 737 / 736 / 737 / 738, and world 8 onward
  uses 739 / 740 / 741 / 742. Each of the four creation calls passes the player index in `r5`.
- Removed all temporary world-map tracing. The final clean native / PowerPC A/B matched all
  **1,367** events. `NATIVE_PORT.md` regenerated: **226 of 1318** module functions native;
  `dScWMap_c` **4/4**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (82) - Kimi: track B - NAND worker complete

- Ported all five `dNandThread_c` methods in `runtime/gm_d_nand.c`: existence checks, save-command
  queuing and staging, private-file creation / JSON writing / backup rotation, save loading, and
  deletion. Both save-manager call sites now enter the native queue method. Generated prologue
  coverage contains 749 fixed-frame functions.
- The ordinary replay reached only existence checks and loading, so a temporary isolated-root
  directed test also exercised the asynchronous save, write, rename and delete paths. It exposed
  six inverted status branches in `save`; correcting them against the original control flow made
  the native / PowerPC directed A/B match all **1,370** ordinary, completion and test events,
  including `File saved!`. The isolated roots were removed and recreated for each run; the normal
  installation was not used.
- Removed all coverage, tracing and directed-test hooks. The final clean native / PowerPC A/B
  matched all **1,367** events. `NATIVE_PORT.md` regenerated: **222 of 1318** module functions
  native; `dNandThread_c` **5/5**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (81) - Kimi: track B - save manager complete

- Completed all 13 `dSaveMng_c` methods in `runtime/gm_save_mng.c`: construction, refresh, ordinary
  NAND save, multi-mode / quick-save / quick-save-delete serialization, `prepareSave` and
  `initLoadGame`, alongside the five existing slot accessors / copies. The three buffered saves
  preserve the original 32-byte-aligned 16,352-byte alloca frames and stack guards. Generated
  prologue coverage now contains 744 fixed-frame functions.
- Folded the singleplayer character-state adjustment into native `prepareSave`, eliminating its
  former PowerPC forwarding wrapper in `rt_chars.c`. Directed construction and all four save-start
  paths matched all **1,376** ordinary, NAND-completion and directed-test events; a separate
  `prepareSave` A/B matched all **1,368** events. The ordinary replay directly covered refresh and
  game loading. All temporary hooks were removed.
- The final clean native / PowerPC A/B, with all eight newly native methods isolated, matched all
  **1,367** events. `NATIVE_PORT.md` regenerated: **217 of 1318** module functions native;
  `dSaveMng_c` **13/13**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (80) - Kimi: track B - dGameCom utility methods complete

- Ported all six `dGameCom` utility methods in `runtime/gm_d_gamecom.c`: `CreateSmallScore`,
  `showFukidashi`, `WindowPaneColorSet`, `PlayerEnterCheck`, `Player1upColor` and
  `isNowCourseClear`. Generated prologue coverage now contains 739 framed functions; all six
  entry points support isolated PowerPC selection with `RT_GM_VERIFY=orig:<names>`.
- Directed native / PowerPC calls exercised default, player-specific and invalid score creation,
  new and updated speech bubbles, all eight player-entry slots, real HUD text and boot-window
  colours, and early / full course-clear queries. Both runs produced the same **11** directed-test
  events. Strict full-register checks of the two query methods found no differences; the bounded
  run did not print aggregate verification totals. All temporary coverage hooks were removed.
- The final clean native / PowerPC A/B matched all **1,367** gameplay, scene, state-transition and
  test events. `NATIVE_PORT.md` regenerated: **209 of 1318** module functions native; `dGameCom`
  **6/6**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (79) - Kimi: track B - in-game HUD complete

- Ported the last four `dGameDisplay_c` methods: `Effect1Up`, `GrayColorSet`, `ReturnGrayColorSet`
  and `setCollect`, including both 1-up effects, all three saved / tinted text colours, Star Coin
  icon visibility, animation states and the original saved CR2 behavior. Generated prologue coverage
  now contains 735 framed functions; the player manager calls the native `setCollect` entry point.
- Directed live-HUD calls forced the effect guards, produced a successful effect result, saved and
  restored the white / gray colour set, and exercised all three Star Coin state slots. Separate
  native / PowerPC runs matched all **1,371** ordinary and directed-test events. A strict double
  invocation of GrayColorSet was rejected as evidence because its external material writes are not
  idempotent; the separate A/B is the authoritative comparison. All temporary hooks were removed.
- The final clean native / PowerPC A/B matched all **1,367** events. `NATIVE_PORT.md` regenerated:
  **203 of 1318** module functions native; `dGameDisplay_c` **29/29**. Windows no-deploy build used
  throughout; nothing was deployed.

## 2026-11-08 (78) - Kimi: track B - speech-bubble child layouts

- Ported all six `dfukidashiInfo_c` methods in `runtime/gm_d_fukidashi_info.c`: drawing, position
  offsets, the four pane/text colour groups, movement counters, and the Move / Exit finalizers.
  The 572-byte child and its layout objects stay in big-endian guest memory. Generated prologue
  coverage now includes the child's relocated address range (731 framed functions).
- Directed calls on a real initialized child covered every method and two movement-counter branches.
  Strict declared-memory and full-register verification with fatal-on-difference found and fixed
  inverted timer conditions and a wrong session-info instance address; the final directed run had
  no differences. All temporary coverage hooks were removed.
- The final clean native / PowerPC A/B matched all **1,367** gameplay, scene, state-transition and
  test events. `NATIVE_PORT.md` regenerated: **199 of 1318** module functions native;
  `dfukidashiInfo_c` **6/6**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-08 (77) - Kimi: track B - player spawning and speech bubbles

- Translated `daPyMng_c::createCourseInit`, preserving spawn order, character randomization,
  multiplayer spacing and the original stack-array behavior. Its isolated native / PowerPC replay
  matched all **1,367** gameplay, scene, state-transition and test events, completing `daPyMng_c`
  at **39/39** and bringing the verified total to 184 module functions.
- Ported all nine `dfukidashiManager_c` methods in `runtime/gm_d_fukidashi.c`: construction,
  destruction, archive / child-layout creation, per-frame execution and drawing, deletion, display
  values and the two session-info flag setters. Expanded generated prologue coverage to the manager's
  relocated address range. Testing caught and fixed inverted archive / child return checks and missing
  archive-path arguments in `r4`; the manager's constructor and destructor instance addresses remain
  distinct, as in the PowerPC code.
- The final ordinary native / PowerPC A/B matched all **1,367** events. Directed calls covered the
  three methods not reached by that replay: the selected child value changed without touching its
  neighbor, and the session-info flag set and cleared correctly. Both directed A/B runs matched all
  1,367 ordinary events plus the two test events; all temporary tracing and test hooks were removed.
- `NATIVE_PORT.md` regenerated: **193 of 1318** module functions native; `daPyMng_c` **39/39** and
  `dfukidashiManager_c` **9/9**. Windows no-deploy build used throughout; nothing was deployed.

## 2026-11-07 (76) - Kimi: track B - HUD lifecycle, layout and visibility

- Ported and enabled nine more `dGameDisplay_c` methods: destructor, draw, `AreaSetupAll`, execute,
  `AreaCheck`, `AlphaEnterAndExit`, constructor, `createLayout` and `RestDispSetup`. The native code
  preserves the PowerPC frames, nested-call return addresses, animation / state calls, player-to-layout
  coordinate tests, alpha clamps, archive / pane setup, lives-icon placement and material restoration.
- Expanded the verifier's HUD object range from 1,256 to the full **2,192** bytes allocated by classInit.
  The first constructor A/B caught incorrect state-manager interface arguments (916 / 920, not 912 / 916);
  correcting them restored both missing goal-state transitions. No failed build was accepted or deployed.
- Isolated native / PowerPC A/Bs passed for draw + destructor, execute + area / alpha, constructor,
  createLayout and RestDispSetup. AreaSetupAll had its own matching A/B. Every final comparison matched
  all **1,367** gameplay, scene, state-transition and test events.
- `NATIVE_PORT.md` regenerated: **183 of 1318** module functions native; `dGameDisplay_c` **25/29**.
  Effect1Up, GrayColorSet, ReturnGrayColorSet and setCollect remain recompiled.

## 2026-11-07 (75) - Kimi: track B - normal and assist goal settlement

- Ported `dGameDisplay_c::NormalSettle` and `OtasukeSettle`, including rounded time-bonus
  arithmetic, timer / score updates, assist countdown layout updates, sound calls, stack guards,
  saved registers and completion results. Generated their 32-byte and 48-byte prologues.
- The first NormalSettle A/B caught a completion one call early. Instruction-level tracing and
  strict verification isolated two translation errors: the unit / remaining-bonus minimum branch
  and the completion return mapping. The return flag is captured immediately after the CR2
  comparison because native nested calls do not all preserve CR2. All temporary tracing was removed.
- Normal mode's isolated native / PowerPC A/B now matches all **1,367** events. A directed assist-
  mode replay exercised OtasukeSettle and also matches all **1,367** events. The assist override was
  removed after testing. Strict double invocation is not used to accept these world-changing methods;
  its remaining CTR difference came from running nested sound / score code twice.
- `NATIVE_PORT.md` regenerated: **174 of 1318** module functions native; `dGameDisplay_c` **16/29**.
  The HUD's setTime-changing and rest-coin animation paths remain directed-test work.

## 2026-11-07 (74) - Kimi: track B - daPyDemoMng_c complete

- Audited and enabled the remaining nine methods: start / end control demo for all players,
  isAllPlayerControlDemo, getControlDemoPlayerNum, onLandStopReq, startControlDemoLandPlayer,
  isLandAll, setAnimePlayStandardTypeAll, and executeStartToride. Corrected the toride comment:
  it follows the first goal-list player who **has landed**, not one who has not.
- The ordinary single-player clear and a normal stage start did not call any of these methods, so
  absence of verifier differences was not accepted as coverage. A temporary directed live-goal hook
  invoked all nine against the real player objects, including control start / stop, landed-player
  handling, animation setup, and toride states 0 -> 1 -> 2. First-call logs confirmed every method
  was reached; the hook and coverage instrumentation were removed after testing.
- The three read-only methods passed strict full-register / declared-memory verification with
  fatal-on-difference enabled. The world-changing methods were not double-invoked. Separate native
  and PowerPC directed A/B replays matched all **1,129** gameplay, scene, state-transition and test
  events and all directed return-value / toride-state logs.
- `NATIVE_PORT.md` regenerated: **172 of 1318** module functions native; `daPyDemoMng_c` **27/27**,
  `dGameDisplay_c` **14/29**. Next: the remaining HUD methods and daPyMng_c::createCourseInit.

## 2026-11-07 (73) - Kimi: track B - calcNotGoalPlayer and executeGoalDemo_Pole

- Resolved Part 72's `calcNotGoalPlayer` coin-lifetime discrepancy. Full-memory snapshots around the
  timer-expiry call were identical on entry and differed in exactly one byte on exit: the PowerPC
  code cleared `0x80429CF8`, while the native port left `0x0F` there. The cause was a bad address
  constant (`0x80429F38`); the original accesses the key-flag byte at `r13 - 22920 = 0x80429CF8`.
  None of the method's three virtual calls clears the mask. Removed all temporary memory-dump,
  byte-watch, and indirect-call tracing after the diagnosis.
- Enabled native `calcNotGoalPlayer` after the address fix. Strict live full-register and declared-
  memory verification with fatal-on-difference reported no mismatches. Its isolated native / PowerPC
  clear A/B now matches all 1,367 gameplay, scene-transition, and test events, including deletion of
  coin `8152CA98` during play before `KiMePose`.
- Ported and enabled `executeGoalDemo_Pole`: pole-slot collection, the eight-player insertion sort,
  ground and landing-height calculation, goal-list construction, and transition to the next demo
  phase. Its 160-byte frame includes the GPR-helper saves plus f30/f31 and their paired singles;
  `tools/gm_prologues.py` generated the complete entry. As a world-changing method it was checked by
  isolated A/B rather than double invocation: native and PowerPC both produced the same 1,367 events.
- `NATIVE_PORT.md` regenerated: **163 of 1318** module functions native, `daPyDemoMng_c` **18/27**,
  `dGameDisplay_c` **14/29**. The nine control-demo / toride methods remain written but off.

## 2026-11-07 (72) - Kimi: track B - verified goal-demo methods and a genuine 1-1 clear

- **Corrected Part 71's level-ending claim.** Its frame-4900 warp entered `StateID_DemoDown` before
  the world-map transition: it was a death replay, not a successful clear, and its direct settlement
  verification therefore did not establish a normal clear. The replacement warp is frame 2700, with
  right+run beginning only at frame 3600. This lets the camera catch up and create `EN_GOALPOLE` at
  frame 3645; `setDemoGoal` runs at frame 3655. The pole, jump, pose, castle, settlement, goal-end,
  and world-map states all follow, with no death-demo state. The directed test and its bounded,
  opt-in camera-catch-up aid are documented in `docs/DECOMP.md`.
- Enabled nine additional native `daPyDemoMng_c` methods: `executeGoalDemo_PoleDown`, `JumpCheck`,
  `Jump`, `Land`, `KimeWait`, `setGoalDemoKimeAll`, `setGoalDemoRunCastle`, `isAllPlayerGoalIn`, and
  `calcGoalCenterPos`. Strict live full-register and declared-memory verification with fatal-on-
  difference covered JumpCheck 61 calls, Land 74, KimeWait 157, isAllPlayerGoalIn 19, and
  calcGoalCenterPos 358: 669 calls, zero differences. The already-enabled setGoalDemoList and
  getPoleBelowPlayer also passed one live call each, as did HUD setScore.
- The four world-changing methods (PoleDown, Jump, setGoalDemoKimeAll, setGoalDemoRunCastle) cannot
  be double-invoked safely. Controlled single-run A/B tests against their PowerPC implementations
  matched player positions and every goal / state transition. With calcNotGoalPlayer returned to
  PowerPC, the final native 40-second clear and baseline both have exactly 1,367 `[OSReport]`,
  `[scene]`, and `[test]` events in the same order, including deletion of coin `8152CA98` during play
  before `KiMePose`. This is an event-sequence A/B, not a claim of whole-memory hash equality.
- `calcNotGoalPlayer` remains written but disabled. Selective A/B associates its native version with
  that coin surviving until stage cleanup instead of being deleted during play, even though the
  traced timer-expiry call's entry / exit registers, condition state, key flags, and poll count match.
  It is not counted as verified or native. HUD `mod_fn_80158F70` likewise is not newly accepted on
  the basis of double invocation (which changes sound / world state); the successful single-run A/B
  includes its normal settlement path.
- `NATIVE_PORT.md` regenerated: **161 of 1318** module functions native, `daPyDemoMng_c` **16/27**,
  `dGameDisplay_c` **14/29**. `executeGoalDemo_Pole`, the control demos, and toride methods remain
  recompiled. Windows no-deploy build and the corrected native clear both pass.

## 2026-11-07 (71) - Kimi: track B - a 1-1 goal replay and the HUD's goal-settle states

- Added native `initializeState_ProcGoalSettleUp` and `executeState_ProcGoalSettleUp` in
  `runtime/gm_d_gamedisplay.c`. Both replay their 16-byte frames, preserve nonvolatile registers and
  use the original nested-call return addresses. NormalSettle and OtasukeSettle themselves remain
  recompiled; the native execute method calls them as the PowerPC code does. Regenerated the
  prologues, added both `hle_funcs.txt` entries, Windows build OK.
- Built a level-ending test from 1-1's actual course data: the Goal Pole and Fortress sprite is at
  x=6704, y=592. The opt-in `RT_TEST_POS="frame,x,y"` hook in `rt_aspect.c` sets player 1's position
  once, leaving the real actor / collision / goal code in control. **Correction (Part 72):** the
  frame-4900 warp used here entered `StateID_DemoDown` before its world-map transition, so it was a
  death replay, not the successful clear originally claimed. Do not use it as clear verification;
  Part 72 and `docs/DECOMP.md` give the corrected frame-2700 procedure. `RT_AUTOPRESS_FRAMES=1`
  makes the script deterministic in game-frame seconds.
- Live normal-mode goal verification covers both new functions with full register checks and fatal-
  on-difference. Initialization restores the rounded-time destination before its second invocation.
  Execution restores the timer object and player score; `GMV_IGNORE_POLLS` applies only to its nested
  sound calls, while memory and registers remain checked. The completed replay had no `DIFFERENT`,
  fatal or missing-prologue report. The existing 12-function x 400-round HUD self-test also completed
  cleanly. No self-test calls the new execute method through randomized state-manager pointers.
- Added `RT_GM_VERIFY=orig:name,...` to run only selected PowerPC implementations, leaving all other
  natives enabled for controlled A/B tests. Tried whole-replay hash A/B with separate game roots and
  frame-timed input: both sides reached the same goal / world-map sequence, but pre-goal menu counters
  and layout state diverged before either new function could run. Therefore this part does **not**
  claim strict hash-clean A/B; the successful direct live goal verification is the acceptance check.
- `NATIVE_PORT.md` regenerated: 152 of 1318 module functions native; `dGameDisplay_c` is 14/29.
  Normal goal settlement is exercised. Assist-mode settlement (including its initializer call) is
  still pending, as are setTime's changing-layout path and the rest-coin animation path. The new goal
  replay can now be used to verify and enable daPyDemoMng_c's written-but-off goal-demo methods.

## 2026-11-07 (70) - Kimi: track B - dGameDisplay_c's time / score and rest-coin check

- Added native `setTime`, `setScore` and `RestCoinAnimeCheck` in `runtime/gm_d_gamedisplay.c`.
  The first two replay their 32-byte frames and call `LayoutDispNumber` with the original return
  addresses; RestCoinAnimeCheck replays its 16-byte frame and animation / stage-instance calls.
  `daPyMng_c`'s score-display call now targets the native setter. Generated prologue coverage and
  the three `hle_funcs.txt` entries are in place. Windows build OK.
- Verification caught and fixed two inverted branches before acceptance: the original score setter
  exits when the old displayed score is above 99,999,949, and RestCoinAnimeCheck examines its
  request when the active byte is zero. The 12-function x 400-round register-exact self-test now
  completes with no differences. Directed score cases cover equality, the high-score exit and a
  zero-delay increment without calling through random layout pointers.
- Two clean 90-second deterministic headless gameplay / pause runs (the first with temporary score
  tracing, the second without) had no `DIFFERENT`, fatal or missing-prologue report. Live HUD input
  reaches setScore's actual `LayoutDispNumber` path; its declared memory and full registers match.
  That entry alone uses `GMV_IGNORE_POLLS`: verification runs the text update twice but restores
  only the HUD ranges, so the second update can skip text-processing loops in the external text box.
  This is not a global poll-check bypass. setTime's layout-changing path and RestCoinAnimeCheck's
  animation path were not reached; their randomized tests cover only safe non-calling paths.
- `NATIVE_PORT.md` regenerated: 150 of 1318 module functions native; `dGameDisplay_c` is 12/29.
  Strict deterministic A/B remains pending. Goal-settle methods and RestDispSetup remain recompiled
  until a level-end / suitable display test can exercise their score, layout and sound side effects.

## 2026-11-07 (69) - Kimi: track B - dGameDisplay_c's main-game / pause execute methods

- Added `executeState_ProcMainGame` and `executeState_ProcMainPause` to
  `runtime/gm_d_gamedisplay.c`. Both replay their 16-byte PowerPC frames and make the nested
  state-manager change call with its original return address; branch, memory and register behavior
  is unchanged.
- `RT_GM_SELFTEST=game_display` now covers 9 functions x 400 rounds. The two execute methods use
  their no-call paths with randomized object contents (random state-manager contents cannot safely
  drive a transition): 0 differences with `RT_GM_VERIFY_REGS=1`. A 90-second deterministic headless
  gameplay run with scripted input, all nine functions verified and fatal-on-difference enabled
  entered and exited the pause state with no mismatches. Windows build OK; strict deterministic
  A/B is still pending.
- `NATIVE_PORT.md` regenerated: 147 of 1318 module functions native; `dGameDisplay_c` is 9/29.

## 2026-11-07 (68) - Kimi: track B - dGameDisplay_c's first leaf functions

- New `runtime/gm_d_gamedisplay.c`: seven natives from the 8-player module's HUD -
  initialize/finalizeState_ProcMainGame, initialize/finalizeState_ProcMainPause,
  executeState_ProcGoalEnd, the module's empty setPlayNum replacement and RestCoinAnimeSetup.
  All are register-exact leaves; the object stays in big-endian guest memory.
- Added `RT_GM_SELFTEST=game_display`: 7 functions x 400 rounds with random object contents,
  directed less/equal/greater goal-counter cases and both RestCoinAnimeSetup global values.
  `RT_GM_VERIFY_REGS=1`: 0 differences. The self-test caught and fixed a reversed goal-counter
  branch before acceptance. A live headless run with the seven entries verified and fatal-on-
  difference enabled had no further mismatches. Windows build OK; deterministic A/B still pending.
- `NATIVE_PORT.md` regenerated: 145 of 1318 module functions native.
- Windows test-window title: `NSMBW_RENDERER=null` now says `NULL RENDERER (test mode - nothing is
  drawn)` instead of incorrectly reporting a missing OpenGL driver. Hardware OpenGL and the actual
  software fallback are unchanged. Verified with a Windows build; no visual test window opened.

## 2026-11-04 (67) - Claude (instance 2): track B - daPyDemoMng_c (the players' demo manager)

- New `runtime/gm_py_demo.c`: daPyDemoMng_c, the 8-player module's version
  (d_a_player_demo_manager.cpp) - the course-in / course-out / goal lists (the module made them
  8 long with a second block for players 5-8 further into the class: index + 14 / + 26), the
  goal demo's steps (PoleDown, JumpCheck, Jump, Land, KimeWait, KimeAll, RunCastle,
  isAllPlayerGoalIn, calcGoalCenterPos), the control demos (start / end / isAll / count /
  onLandStopReq / startControlDemoLandPlayer / isLandAll), the toride start, calcNotGoalPlayer
  (game-compiled code: r12 virtual calls, signed null checks) and genCourseInList (the CR word
  saved by mfcr written into its frame by hand: the prologue replay doesn't cover r12 = CR).
  Register-exact (gm_i2.h), framed ones with the PowerPC frames.
- On (in hle_funcs.txt): init, setGoalDemoList, getPoleBelowPlayer, setCourseOutList,
  turnNextDemoNo, clearDemoNo, genCourseInList - 7. Written but off (`#ifdef GM_PY_DEMO_ALL`):
  the other 19 - none of the four test inputs reaches a goal pole, a castle-start or a control
  demo, so they can't be checked yet. Still recompiled: executeGoalDemo_Pole (an inlined insertion
  sort with the GPR save helpers).
- genCourseInList shuffles with dGameCom::rndInt: the verify's double run drew twice, so its
  ranges include the game's cRandom_c (0x80429F44) - noted in docs/DECOMP.md.
- `tools/gm_prologues.py`: the module range now starts at 0x81803C00 (daPyDemoMng_c).
- Verified: self-test of the five list functions (300 random rounds, RT_GM_VERIFY_REGS=1): 0
  different; the real game (1-1, 4-1, the title demos, no input) under RT_GM_VERIFY of the
  seven: 0 different; strict four-input A/B against the PC's state before this part (base1):
  identical on every field - 15,960 / 16,587 / 18,130 / 20,008 fields (1-1, title demos, 4-1,
  no input). Windows build OK.
- `NATIVE_PORT.md` regenerated.
- Tried and not found: a test input that reaches 1-1's goal (warping to 1-1's entrances 1-6 with
  the run-and-jump input: no goal demo). A level-end input is the next test need for both
  instances (instance 1's TODO too): `NSMBW_RENDERER=sw RT_DUMP_DIR=... RT_DUMP_EVERY=60` gives
  frames to design one from.

## 2026-10-31 (66) - Claude (instance 1): more library natives - MSL libm / string, g3d camera matrices, panes

- `runtime/gm_nw4r_g3d.c` batches 9-10 (31 more, the next of the call profile; 130 on, 1 off):
  - MSL / fdlibm: `__kernel_sin`, `__kernel_cos`, `sin`, `cos`, `tan` (the double kernels op
    for op - one operation a statement so nothing is contracted into an fma, ps1 untouched as
    the double ops leave it), `fmod`'s tail, `__shl2i`, `strncmp`.
  - g3d: Camera::GetProjectionMtx (ortho / frustum / perspective rebuilt when dirty) and
    GetProjectionTexMtx (the C_MTXLight* calls), the camera slot set of the g3d state,
    ScnObj::SetMtx, two more GetScnObjOption links, an animation key-table lookup (the binary
    search), a sized display list call (GXCallDisplayList or the FIFO), a shape's primitive
    display list, the fog get, an array remove, a frame wrap (fmod, fsel).
  - lyt / misc: a pane's global position (recursive) and global matrix, its origin offset, a
    blend-mode preset, a voice parameter set with interrupts off, a lock-and-wait, small getters.
  - `__div2i` left recompiled: a carry-chain loop that a native would only transcribe.
- Verified: first-call logs (all 31 reached over P3 / P2 / P0); `RT_GM_VERIFY_REGS=1` over P3 /
  P2 - the libm functions, strncmp and the getters identical; the rest only the double run's
  artifacts (dirty bits cleared by the PowerPC run - the projection, a pane's matrix and so its
  parent walk's poll -, an array entry already removed, the MSR left with interrupts held off, a
  poll inside the FIFO call); the four-input A/B after batch 9 (s66): identical on every frame,
  memory identical; after batch 10 (s67): the same. Windows build OK.

## 2026-10-30 (65) - Claude (instance 1): the first library natives - nw4r::ut lists, EGG::ColorFader, nw4r g3d / math leaves

- New `runtime/gm_nw4r_ut.c` (10; OGWS / NSMBW-Decomp ut_list.cpp): List_Insert (Append /
  Prepend inlined), List_Remove, List_GetNext (~436,000 calls a run) / List_GetPrev,
  detail::LinkListImpl's dtor / Clear / Erase(it) / Erase(first, last) / Insert, IsValidBinaryFile.
- New `runtime/gm_egg.c` (5 on, 3 off; eggColorFader.cpp): EGG::ColorFader's ctor, setColor,
  setStatus, calc (subfic with XER[CA]) and draw (the quad written straight into the
  write-gather pipe); setFrame / fadeIn / fadeOut are never called - off.
- New `runtime/gm_nw4r_g3d.c` (OGWS decomp as reference: src/nw4r/g3d/res, src/nw4r/math): the
  hottest g3d / math leaves of the call profile - ResMdl::GetResNode (both), GetResMat (both),
  the shape lookup, GetResNodeNumEntries, the material / texture-SRT flag and getter leaves, a
  3x4 paired-single matrix copy, math::SinFIdx (the quantised psq round trip through its frame,
  GQR3), a setter; then the object callback dispatch (0x8025F0C0), the texture coordinate table
  lookup, the BP texture-coordinate-scale writes, the 3x3 -> 3x4 texture matrix load, the
  ResAnmChr result getter, the vertex array setup (GXSetArray), the material / shape display list
  calls (GXCallDisplayList or straight into the FIFO), a function-static object getter.
- Then (batches 5-7, the next of the call profile): the z-compare location / texture-coordinate
  scale flushes (the BP writes and their tails), the fog set, Camera::GetCameraMtx and the
  projection texture matrix, math::CosFIdx, ResMdl::GetResMatNumEntries, a 4x4 / scaled 3x4
  paired-single matrix copy, the scene objects' SetScnObjOption chain, a draw-order compare
  (mfcr), the node SRT setters, the effect objects' list dispatches (vfunc +28 / +32), a quad's
  colour, a clamped table lookup, ChangeColorUpdate / ChangeAlphaUpdate, a function-static queue
  object; batch 8: MSL strcmp (~820,000 calls a run) / memcmp, mTexture_c (load, the GXTexObj
  init, a setter), the 2D GX state keeper's scissor / viewport / projection / dither setters,
  EGG::Vector3f::normalise, a pane flag walk, the sound 3D position / state setters, a
  list-owning deleting dtor, more list dispatches and clamped lookups. 100 natives in the file;
  EGG::Math<float>::sqrt written but off (its symbol, with `<f>`, has no hle_funcs.txt name).
  All 99 others reached (first-call logs over P3 / P2 / P0).
- Verified: `RT_GM_VERIFY_REGS=1` over P3 / P2 for every native in the three files - identical
  but for the double run's artifacts (each one's state changed by the PowerPC run first: the
  function-static guards, the caches of the z-compare / texture-coordinate / fog / colour and
  alpha update writes, a pending slot cleared, a quad's state cleared, a glyph cache's loop
  count, the camera matrix's dirty bit, a vector normalised in place, strcmp's polls on the
  loader thread counted as foreign, the MSR left by OSRestoreInterrupts with interrupts held
  off); the four-input A/B (s64, with part 64, before batch 8): identical on every frame, memory
  identical; with batch 8 and instance 2's part 61 merged in (s65): identical on every frame,
  memory identical. Windows build OK.
- Merged instance 2's part 61 (gm_py_mng.c, gm_i2.h, gm.h / gm_verify.c, its build list / prologue
  ranges / hle names); my entries renumbered (62)-(65) after its (61), my parts in TODO.md too.

## 2026-10-30 (64) - Claude (instance 1): dCoin_c::execute, dCurtainMng_c, dDvd::loader_c; Util::FrameCounter_c (off)

- New `runtime/gm_d_misc.c` (7): dCoin_c::execute (the coins' shared spin angle and the
  ?-block / brick pattern timers, every course frame; NSMBW-Decomp d_coin.cpp), an empty dCoin_c
  virtual, dCurtainMng_c::CurtainInfoAllClear (d_curtain_mng.cpp), dDvd::create and
  dDvd::loader_c's ctor / dtor / request (the archive loads of the 2D, message and select-cursor
  code; from the recompiled code - no decomp source).
- New `runtime/gm_d_util.c` (6, all off): Util::FrameCounter_c (d_util_frame_counter.cpp) -
  ctor / dtor / init / both play / calc. The first-call logs show no test reaches it.
- Verified: first-call logs (all of gm_d_misc.c reached); the four-input A/B (with part 65, s64):
  identical on every frame, memory identical. (No
  register verify: execute advances its globals, request loads - the double run changes both.)

## 2026-10-29 (63) - Claude (instance 1): dMessage_c / MsgRes_c, dSelectCursor_c, dSmallScoreManager_c's life

- New `runtime/gm_d_message.c` (11 on, 2 off; NSMBW-Decomp d_message.cpp / d_msg_res.cpp):
  dMessage_c's ctor, create (the localised Message.arc, mounted, wii_mj2d.bmg), buildMsgRes,
  getMsg / getMesRes, numToString (the PowerPC code's power-of-ten loop - 8 at a time by
  100000000 behind a CR1 compare, then by 10), numToFullWidth / changetoFullSize; MsgRes_c's
  ctor, getScale / getFont. The two destructors are never called - off.
- New `runtime/gm_d_selectcursor.c` (11; d_SelectCursor.cpp): dSelectCursor_c's profile create,
  ctor / dtor, Layout_c ctor / dtor, create, doDelete, PosSet (two corners per loop iteration,
  its fneg / frsp pairs ps0-only), Cancel, SetPane (the mulhw divisions by 3 of the base
  position), SetAlpha. Its execute / draw were part 50's "five-slot layout manager"
  (gm_d_smallscore.c) - now named. Also dSmallScoreManager_c's profile create, ctor and dtor
  (gm_d_smallscore.c, 3 more).
- Verified: RT_GM_VERIFY_REGS=1 over 1-1 and the title demos: all 0 different but
  changetoFullSize, whose double run converts the string in place twice (the second run sees
  the converted characters - r3 differs). First-call logs over the three inputs: every other
  native is reached. The four-input A/B (20,800-24,100 fields each): identical on every field,
  memory identical.

## 2026-10-29 (62) - Claude (instance 1): the rest of LytBase_c, LytTextBox_c

- New `runtime/gm_d_lytbuild.c` (21 on, 1 off; NSMBW-Decomp d_lytbase.cpp): LytBase_c's ctor /
  dtor, build (Multi_c::build, the 511-character string buffers, the tag processor),
  allocStringBuffer (recursive over the pane tree), ReadResourceEx / ReadResource /
  ReadResource2, the N / W / P / T pane registers and TPaneNameRegister, AnimeResRegister /
  GroupRegister with m2d::AnmResV2_c's / AnmGroup_c's array constructors and element
  destructors, SetScissorMask (its float order, stack temporaries and two dead stores kept),
  doDelete. With gm_d_lytbase.c (the animations) LytBase_c is all native but its static
  initialiser.
- New `runtime/gm_d_lyttextbox.c` (5; d_lyttextbox.cpp): both setMessage (the font, the shadow
  user data, the text, the width fitted from two GetTextDrawRect measurements) and both setText;
  the varargs entries store f1-f8 only when CR6 is set and build their va_list in the frame.
- Verified: RT_GM_VERIFY_REGS=1 over 1-1 and the title demos: 0 different for 13 of 15 checked;
  allocStringBuffer, setMessage(va_list) and setText(va_list) differ only in what the double run
  changes (a second AllocStringBuffer re-allocates - heap polls; a second SetString / font size
  start from the first's results). First-call logs: only one element destructor (0x800C91F0)
  is never reached - off. Also gm_d_wm.c's r13 - 22276 named right (dInfo_c::m_instance, +916
  mIsWorldSelect - a comment / macro name only). The four-input A/B (20,900-25,500 fields
  each): identical on every field, memory identical.

## 2026-10-28 (61) - Claude (instance 2): track B - daPyMng_c (the player manager); my older natives register-exact

- New `runtime/gm_py_mng.c`: daPyMng_c, the 8-player module's version (nsmbw-project
  d_a_player_manager.cpp) - 38 of its 39 functions: who takes part and who is in play
  (getEntryNum / getNumInGame / addNum / decNum / decideCtrlPlrNo / isCreateBalloon), the
  characters' defaults and range checks (initGame / setDefaultParam / checkCorrectCreateInfo /
  checkBonusNoCap / initKinopioPlayer), initStage, the per-frame update (infinite lives, the game
  display's counters, quake timers, a scene exit waiting for the players, the quake's player
  flags, pause, the stage timer), coins (getCoinAll, incCoin with the 100-coin jingle and lives),
  Yoshis (set / release / get / count, the carried-over colour and fruit), the view
  (getActScrollInfo / getScrollNum), the star music and Yoshi drums, executeLastPlayer / All,
  the ground-pound quakes (setHipAttackQuake / setHipAttackSpecialEffect), incRestAll,
  getCourseInListPlrNo, findPlayerWithType, create. Left recompiled: createCourseInit (its spawn
  order sort reads uninitialised stack floats).
- To the current standard (docs/DECOMP.md): every function register-exact (r0-r12, CR0, CTR,
  XER[CA]), framed ones with the PowerPC frame (GM_FN, prologue replayed), the non-volatiles held
  as the PowerPC code holds them at each call, calls to other natives through their hle_ entries
  with LR set. New `runtime/gm_i2.h` holds the helpers (CMPS / CMPU, NONZERO, BL, I2_FN ...).
- My older natives brought to the same standard: gm_mj2d_game.c (dMj2dGame_c: the setters'
  address residue, initialize / versionUpdate framed, the hint-movie bitset's three library
  helpers with their frames), gm_mj2d_header.c, gm_save_mng.c (saveGameCopy framed),
  gm_info.c (dInfo_c: add / sub / getStockItem and initStage framed, register-exact loops).
- Verifier (gm_verify.c): `RT_GM_VERIFY=<list>` kept only the first 1 KB of the list (names past
  it were silently not verified) - now 16 KB; up to 16 ranges per call (was 8: a self-test with
  10 ranges didn't restore the last two); a self-test entry whose letters start with `!` is a
  static function. `tools/gm_prologues.py`: RANGES for the module's daPyMng_c / dInfo_c /
  dMj2dGame_c / dSaveMng_c.
- Verified: self-tests of all 105 of my natives with RT_GM_VERIFY_REGS=1 (200-400 random rounds)
  - 0 differences; the real game (1-1 and 4-1 to ~18,000-20,500 fields) under
  RT_GM_VERIFY=<mine> RT_GM_VERIFY_REGS=1 - 0 differences except update / executeLastPlayer /
  executeLastAll, whose virtual calls play the players' frame (the double run can't compare
  them); strict four-input A/B (1-1, the title demos, 4-1, no input) against a build with none of my
  natives (base0: my hle sections and files left out): identical on every field - 19,115 /
  19,054 / 18,588 / 20,458 fields.
- `NATIVE_PORT.md`: 131 of the module's 1318 functions native.
- Open: createCourseInit; next daPyDemoMng_c (the goal-pole / course-in demos, 27 functions),
  then the module's dAcPy_c / daPlBase_c functions.

## 2026-10-27 (60) - Claude (instance 1): the rest of d_res / d_res_info / d_res_mng; which natives the tests reach

- `runtime/gm_d_res.c` grows by 17 to 30 (NSMBW-Decomp d_res.cpp / d_res_info.cpp /
  d_res_mng.cpp): dRes_c's ctor / dtor / init; dRes_c::info_c's ctor / dtor (the
  VIWaitForRetrace wait) / cleanup / set ("/<folder>/<name>.arc", mSetCallback) / setRes (the
  DVD command's results, the "dRes_c::info_c::mDataHeap" frame heap, loadRes, DCStoreRangeNoSync)
  / loadRes (the file array cleared 8 at a time, then the callback's archive search or
  getFileArray); the archive search callback (the folder signature, the files through the
  callback); dResMng_c (ctor, dtor, resCallback_c::init / execute - g3d files checked, Init,
  Bind - and both setRes).
- New: a `<FILE>_COUNT` build switch in gm_d_res.c / gm_d_wm.c / gm_d_2d.c logs each native's
  first call. Over the 1-1, title-demo and no-input runs these were never called and are now
  written but off (plain GM_HLE, out of hle_funcs.txt): the three destructors and the plain
  copyRes (gm_d_res.c); dWmActor_c::setSoftLight_Map / GetActorType and five dCsvData_c getters
  (0x800F57C0, 57E0, 5950, 5970, 59A0; gm_d_wm.c); d2d::drawBtween (gm_d_2d.c). On now:
  gm_d_res.c 26, gm_d_wm.c 26, gm_d_2d.c 18.
- Verified: the four-input A/B with the off switches in (19,800-23,800 fields each): identical
  on every field, memory identical. (The verify's double run is no use here - mounts,
  heaps, loads twice - so the A/B is the test.)

## 2026-10-27 (59) - Claude (instance 1): dRes_c, the archive manager

- New `runtime/gm_d_res.c` (13 natives, NSMBW-Decomp source/dol/bases/d_res.cpp): getResInfo /
  newResInfo (a CTR loop) / getResInfoLoaded, setRes / deleteRes (the reference counts), the
  three getRes (with the size; with the size and compression: a missing file tried again as
  "<path>.LZ"), the two getResSilently, the two copyRes, syncAllRes. Register-exact, r11 left at
  the frame top where __save_gpr / __restore_gpr leave it. dRes_c::info_c (set / setRes /
  loadRes / cleanup) stays recompiled.
- Verified: RT_GM_VERIFY_REGS=1 over 1-1 and no input (setRes / deleteRes / syncAllRes left out:
  the double run would count references twice / load twice): all 0 different but copyRes's LZ
  path, a few polls apart in a 524,288-poll CXUncompressLZ the native only tail-calls (the
  verify's count of other threads' polls during a long call); the four-input A/B (20,000-23,000
  fields each): identical on every field, memory identical.
- (The container's disk allowance ran out during a rebuild - "Aborted" after the translation,
  the test binary gone. Freed: an old verify build, two hash dumps, an old base build.)

## 2026-10-27 (58) - Claude (instance 1): d2d (the game's 2D layer)

- New `runtime/gm_d_2d.c` (19 natives - drawBtween off since part 60, NSMBW-Decomp source/dol/bases/d_2d.cpp): the draw-list
  wrappers (d2d::draw / drawBefore / drawAfter / drawBtween), d2d::Multi_c (entry, calc /
  calcBefore / calcAfter, draw - the 4:3 / 16:9 orthographic EGG::Screen and the scissor, with the
  PowerPC code's stack temporaries and its GXSetScissor return address 0x80007198 that
  rt_aspect.c keys on - findPaneByName and the TextBox / Picture / Window DynamicCast finds),
  ResAccMult_c's getResource / creater / GetFont, two small helpers and a freeing destructor. The
  constructors and the mod's ArcResourceAccessor replacements stay recompiled.
- Verified: RT_GM_VERIFY_REGS=1 over 1-1 and no input - all 0 different but for what the
  verify's double run changes: entry (the second call finds the layout already in the draw
  list), d2d::draw (the first draw empties the list) and a few draw / calcBefore calls a poll
  off either way (the layout drawn / animated twice); the four-input A/B (20,000-23,200 fields
  each): identical on every field, memory identical.

## 2026-10-27 (57) - Claude (instance 1): the world map's actor base and CSV getters, dScStage_c::getLoopPosX; two frame bugs fixed

- New `runtime/gm_d_wm.c` (33 natives - 7 of them off since part 60, picked by the call profile of the title / attract runs):
  dWmActor_c (ctor / dtor, pre / post Create / Delete / Execute / Draw - preExecute's world-select
  filter and the clip sphere, preDraw's view-clip test - construct, the four setSoftLight_*,
  GetActorType) and the dCsvData_c getters (0x800F56B0-0x800F59A0, 0x800F5A80). Register-exact.
- New `runtime/gm_d_stage.c`: dScStage_c::getLoopPosX, the most called course function (~9
  million calls in a no-input run): the loop-course wrap with the PowerPC loop's two back-edge polls.
- Found by the verify of dWmActor_c::preDraw (r31 different after 1/4 of the calls): mFrustum_c::
  intersectSphere (`gm_m_frustum.c`, part 43) makes its 32-byte frame after some loads, so
  tools/gm_prologues.py saw no prologue (size 0) and the native wrote its three float
  temporaries into the caller's frame (+8 / +12 / +16: a saved r31 and the next back chain).
  Now GM_FRAME(32). The same scan (natives whose prologue came out empty but whose PowerPC code
  makes a frame) found one more: sStateMethod_c::changeStateMethod (0x8015FC10) - the mod
  wrapper's `if (g_mod_on) { ... } else {` in front of the frame stopped the scanner; it skips
  the wrapper now (the native has its 16-byte frame, LR / r31 / r30 saved).
- Verified: RT_GM_VERIFY_REGS=1 over the 1-1 and no-input runs - all listed natives 0 different
  (the ctor / dtor / delete[] / the tails left out: the verify runs a call twice); the four-input
  A/B against the part-48 base (1-1, the title demos, 4-1, no input; 20,200-23,600 fields each):
  identical on every field, memory identical.

## 2026-10-27 (56) - Claude (instance 1): the state-ID natives register-exact; the no-input A/B clean

- The remaining blips of the no-input run, chased with the word watch (RT_DET_WATCHW) and a
  temporary RT_GM_OFF switch (removed again):
  - 14916 (and most of the late ones): nw4r's CalcWorld copies a register the caller never set
    into a model; that register was left by a player state call - and the 2,946 generated
    state-ID natives (sFStateID_c<T>::initializeState / executeState / finalizeState, the
    destructors, number / getRootState / isSameName) called through GM_CALL, which passes LR =
    0 and puts r0-r12 back after the call, so the state function's leftovers never came out.
    gm_state_ids_impl.h is register-exact now (R(n), GM_CALLV with each copy's real return
    addresses - every copy is the same code at its own address, so tools/gm_state_ids.py passes
    the copy's address in; regenerated gm_state_ids.c, hle_funcs.txt unchanged).
  - 12517: an interrupt's timestamp (a ring at 0x8038F86C) a few ticks off - the deterministic
    clock moves on every poll, and dEn_c::PlayerCarryCheck's native polled before every player
    where the PowerPC loop polls on its back-edge only. Rewritten register-exact. (Other older
    natives may have the same "GM_LOOP at the top of the loop" pattern: the verify's poll count
    finds them, the unverified ones need a look - TODO.)
  - rt_det.c: RT_DET_WATCHSTK=1 adds the stack around the running thread's r1 to a watch hit.
- Verified: the four-input A/B against the part-48 base (1-1, the title demos, 4-1, no input; 21,000-24,700 fields each): identical on every field, memory identical.

## 2026-10-26 (55) - Claude (instance 1): a fourth A/B input (no input: the attract demos) and what it found

- An A/B batch run by mistake with no input (the title screen left alone: the attract demos for
  ~19,000 fields) showed what the three recorded inputs never reach: 11 one-field blips and, from
  field 15342, a divergence for good. Bisected with a temporary RT_GM_OFF switch (gm.h, removed
  again) over files, then functions:
  - The divergence: dEn_c::posMove (gm_d_enemy.c) didn't write the PowerPC code's stack
    temporaries (the move vector at sp+12, the angles) or keep f30 / f31 / r30 / r31 as it does;
    a later uninitialised read of that stack copied the difference into the game. Rewritten
    register-exact (R(n), GM_CALLV, the frame's words written as the PowerPC code writes them).
  - 9 of the blips: nw4r g3d's CalcWorld copies an uninitialised stack word into a model's data,
    and that word was the LR some callee of an older native had saved - 0 there, because the
    older natives' GM_CALLs pass LR = 0. tools/gm_callr.py now also matches calls by order when
    a function calls the same target (or through pointers) the same number of times in both
    versions; it gave 72 more GM_CALLs their return address (gm_m3d*.c, gm_d_enemy*.c,
    gm_d_actor.c, gm_bg.c, gm_m_fader.c). ~170 GM_CALLs remain (helpers without a literal FN, or
    different call counts) - TODO.
  - Left: 2 one-field blips (12517: a ring of 8 time values at 0x8038F86C; 14916: the same
    CalcWorld stack word, an LR from a player state call) - TODO.
- /tmp/claude-0/ab4.sh runs the four inputs (1-1, the title demos, 4-1, no input) - the no-input
  one is part of every A/B from now on.
- Verified (parts 53-55 together, against the part-48 base; the runs now reach 25,000-31,000
  fields): 1-1 and 4-1 identical on every field; the title demos 2 one-field blips (29443, 29993 -
  past where earlier A/Bs ended); no input: the blips at 12517 / 14916 and later 26206, 27785 and
  28412-28442, each converging again; memory identical at field 12000 in all four. The late blips
  are most likely the same CalcWorld stack word (the remaining GM_CALLs) - TODO.

## 2026-10-26 (54) - Claude (instance 1): track B - the rest of fBase_c / dBase_c / dBaseActor_c

- fBase_c's default virtuals (create / doDelete / draw succeed, postExecute / postDraw /
  deleteReady do nothing - postExecute and postDraw run millions of times in the tests), an
  fManager_c list-head clear, dBase_c's postExecute / postDraw (tail calls to fBase_c's),
  dBaseActor_c's postDraw, its base matrix (the translation, then the Y rotation) and the clear of
  the 2D actor list: 12 on (gm_f_base.c, gm_f_manager.c, gm_d_base.c); 6 more default virtuals
  written but off (no test calls them). dBase_c's ctor / dtor stay recompiled: the 8-player module
  replaces them (instance 2). With that, every function of f_base / f_manager / d_base /
  d_base_actor is native except the module's.
- Verified: register-exact verify of the leaves (millions of calls, 0 different), A/B - see below.

## 2026-10-26 (53) - Claude (instance 1): track B - LytBase_c's animations

- New `runtime/gm_d_lytbase.c`: LytBase_c (named m2d::EmbedLayout_c in the symbol map) - the
  animation side every 2D screen goes through: AnimeStartBaseSetup, AnimeStartSetup (from the
  start / the last frame), LoopAnimeStartSetup, ReverseAnimeStartSetup, AnimeEndSetup,
  AllAnimeEndSetup, AnimePlay (every layout, every frame), isAnime, isAllAnime: 9 on. The m2d
  calls under them were natives already (gm_m_2d.c). Its build / resource loading / pane
  registers / scissor / delete stay recompiled for now.
- Register-exact verify over the three inputs (RT_GM_VERIFY_REGS=1): 8 entries (all but
  AnimePlay, whose FrameCtrl_c::play isn't repeatable), thousands of calls, 0 different - once the
  verify ranges took in the enabled-flags array as well as the layout (without it the PowerPC run
  had already cleared the flag the native then read: "0 polls (PowerPC 10)").
- Verified: A/B against the part-48 base, 3 inputs - see below.

## 2026-10-24 (52) - Claude (instance 1): track B - dNext_c

- New `runtime/gm_d_next.c`: dNext_c - ctor, createInstance, initialize, setChangeSceneNextDat,
  setOwnNextData, isNextDifferent, searchNextNum (the next-goto box under a position: the int ->
  float conversions through 0x43300000 doubles on the stack kept), both simpleChangeScene()s on;
  changeScene and deleteInstance written but off. execute stays recompiled - the 8-player module
  replaces it (instance 2).
- None of the three test inputs takes a pipe or a door (a verify run: only initialize is reached),
  so the pure ones got a self-test: `RT_GM_SELFTEST=next` runs them against their PowerPC
  versions on the live dNext_c once a course with next-gotos is loaded - random next data, files,
  next-goto IDs, positions in / around the course's next-gotos; 7 functions x 400 rounds, every
  register the same (RT_GM_VERIFY_REGS=1). New input recordings (a pipe, a door, a level end) are
  still the way to switch on changeScene - TODO.
- The "first 1-1 run of a batch starts from a different field-1 state" of parts 49 / 50 (and once
  more here, 49 words differing at 0x935E1290 to the end) was the test bench: both copies of an
  A/B ran in parallel from the same root and shared nand/shared2/sys/SYSCONF, which the runs
  rewrite - one read it while the other wrote it. Each run now gets its own root with a fresh nand
  (/tmp/claude-0/mkroot.sh, used by ab.sh). Worth copying for any parallel A/B (DECOMP.md).
- Verified: A/B against the part-48 base, 3 inputs (separate roots): identical on every field,
  memory identical.

## 2026-10-24 (51) - Claude (instance 1): track B - dSys_c (the frame) and dScene_c

- New `runtime/gm_d_scene.c`: dSys_c::execute - the whole per-frame driver (begin the frame, the
  graph / fader / HOME menu / reset / disc-error drawing, the managers, the scene change and
  fManager's main loop, the frame counters) - with its helpers (begin / end render and frame,
  setBlack, the clear colour, the frame rate, the effect heaps, the three dylink init phases),
  and dScene_c: ctor / dtor, pre/post create / delete / execute / draw (the fade-out before a
  scene change, the fade-in and the scene's sound start), setStartScene / setResetScene,
  createNextScene, the fade lengths. 29 on, register-exact (R(n)). dSys_c::create and the font /
  message / effect manager phases stay recompiled (boot only); setNextScene is rt_lyt.c's.
- A first A/B blipped single fields every ~1500 in all three inputs: beginFrame / endFrame /
  preDraw took their GM_FN address from a `?:` with no `FNADDR` mark, so they ran without their
  frame ("GM_FN: no prologue" in the log). Marked; DECOMP.md says to look for that line.
- The A/B batches had filled the container's disk with 88 MB memory dumps: /tmp/claude-0/ab.sh
  deletes them after the compare now.
- Verified: A/B against the part-48 base, 3 inputs: identical on every field, memory identical.

## 2026-10-24 (50) - Claude (instance 1): track B - the score pop-ups, the 2D GX state keeper

- From part 49's profile, the hottest game functions still recompiled after the wipes:
  dSmallScore_c::execute / draw (all 34 pop-ups of the pool run every frame, shown or not) and
  the GX state keeper the 2D drawing saves / restores around each layout (0x80014380 / 0x80014480,
  no decomp source).
- New `runtime/gm_d_smallscore.c`: dSmallScore_c execute / draw / PosSet, dSmallScoreManager_c
  execute / draw, the five-slot layout manager beside it (0x8010C380 / 0x8010C420, no decomp
  source), the GX state keeper's ctor / save(mask) / restore: 10 on. Register-exact; verified with
  `-DGM_SS_VERIFY` over the three inputs: 0 different in 6 of them (over a million calls of
  execute), the five-slot manager's f12 differs only where its animations ran twice (the doubled
  calls of a verify run); PosSet is only reached inside execute's verification.
- Verified: A/B against the part-48 base, 3 inputs: identical on every field, memory identical.
  (The first 1-1 run of a batch twice started from a different field-1 state - before any game
  code runs, so a file the runs share; run again alone: identical over 20,600 fields.)

## 2026-10-24 (49) - Claude (instance 1): track B - the layout wipes; dCdFile_c's getters' frames

- Picked by a new call profile of the three test runs (the sampler of part 37): of the game code
  still recompiled, the hottest of instance 1's are the wipes' calc / draw (the circle and Mario
  wipes run every frame once created). The camera (dBg_c 0x80077-0x8007A) and the player are
  instance 2's.
- New `runtime/gm_d_wipe.c`: dWipeCircle_c / dWipeDokan_c / dWipeKuppa_c / dWipeMario_c - calc
  (the action through the pointer-to-member table, the layout's animations and calc), draw, the
  open / close set-ups (the pipe picks its animation by the player's height), AnimeEndCheck,
  setStatus, fadeIn / fadeOut: 32 on, one table of addresses for the four classes. Their ctor /
  dtor / createLayout, the circle's CenterPosSet and the pipe's direction check stay recompiled.
  mWipeFader_c setTexture / setStatus / calc written, off (no test reaches it). Register-exact
  (R(n) style); verified with `-DGM_WIPE_VERIFY` (DECOMP.md: the layout calls run twice there):
  every register the same in 28 entries over the three inputs.
- `gm_d_cd.c` (part 46): 8 of the 14 area getters had no prologue - the `FNADDR` mark was on the
  table's first line only, so tools/gm_prologues.py skipped the entries ("GM_FN: no prologue for
  8008E530" ... in every log since) and they pushed no frame. Each entry line is marked now.
- Verified: A/B against the part-48 base, 3 inputs: identical on every field, memory identical
  (a first 1-1 run of the base started from a different field-1 state; run again: identical).

## 2026-10-23 (48) - Claude (instance 1): track B - the older natives register-exact, the field-863 word

- The older natives (gm_c_list.c, gm_f_list.c, gm_f_manager.c, gm_f_base.c, gm_s_state.c,
  gm_d_base.c, gm_d_actor.c, gm_m3d.c's mdl_c::calcWorld / setOption) rewritten where
  RT_GM_VERIFY_REGS=1 found them leaving registers different: register-exact versions (`*_r`)
  of the list / tree helpers, the fManager searches and main loop, the state IDs, the dBaseActor_c
  movement helpers; the pointer-to-member calls (__ptmf_test / __ptmf_scall) and calcWorld's
  G3dProc call through GM_CALLV, setOption as a tail call. Plain versions kept for other natives.
- **The field-863 word (1-1, a one-field blip since part 35):** a model's world-matrix scale entry
  (0x81207D38) written 0 instead of 1.0 by nw4r g3d's CalcWorld (fn_80250E70). Cause: the second
  half (ps1) of f31. The PowerPC code saves an FPR with stfd and reloads it with lfd (ps0 only),
  so ps1 comes back as the function's callees left it (an lfs sets both halves) and leaks to the
  caller - CalcWorld's psq_st / psq_l of f31 then carried that 1.0 into the model. GM_NV_KEEP put
  every ps1 back, so it differed after any native (the framework files and calcWorld each did it
  on their own: why the bisect needed both off). Now GM_NV_KEEP puts ps1 back only for the FPRs
  the original prologue saves with psq_st (GM_FN takes them from gm_prologue.c: gm_psq_).
  Found with a new single-word write watch: `RT_DET_WATCH_AT=field RT_DET_WATCH=page
  RT_DET_WATCHW=word` (rt_det.c, Linux) logs every write to that word with a backtrace and the
  running thread's registers.
- Verified: A/B against a build without instance 1's files, 3 inputs (1-1, the title demos, 4-1):
  identical on every field now (the 863 blip and the title-demo ones are gone), memory identical;
  RT_GM_VERIFY=1 RT_GM_VERIFY_REGS=1 over 1-1: all of instance 1's verified natives 0 different
  (what it lists is instance 2's `mod_` save / 8-player entries: their r0 / r4 temporaries).

## 2026-10-23 (47) - Claude (instance 1): track B - dActorCreateMng_c (creating the course's actors)

- New `runtime/gm_d_actorcreate.c` (d_actorcreate_manager.cpp): setMapActorCreate (+ _next),
  MapActorInital_set / _next, MapActorInitialCreate (the zone's first fill), the per-frame
  MapActorScroolCreateCheck and MapActorScrollCreate (the actors at the new scroll edge),
  mapActorSpawn (the Z counters, the event bits kept for the constructor, dActor_c::construct,
  the actor's fields), GlobalActorCheck / GroupIdCheck / processGroupId, the Z position counters.
  18 on, 4 written but off. Written with the PowerPC registers as its variables (R(n), named per
  function), so it is register-exact by construction; the verified entries pass
  RT_GM_VERIFY_REGS=1 with 0 differences.
- A first run hung on a mistyped constant (the actor info table 0x8030A040, written as 0x80309F40:
  every spawn read profile 0 and built a BOOT actor) - the A/B caught it at once.
- Verified: A/B against part 45's build, 3 inputs x 420 s: identical, memory identical.

## 2026-10-23 (46) - Claude (instance 1): track B - mFrustum_c::set, dCdFile_c, dRail_c, mColor::lerp

- `gm_m_frustum.c`: the two mFrustum_c::set()s (the corners, the view and world planes, the box;
  USA also builds the near / far planes at +176 / +192). On, register-exact.
- New `runtime/gm_d_cd.c` (d_cd.cpp): dCdFile_c's lookups by ID (scroll data, backgrounds 2 / 3,
  next-gotos, areas, ranges, scroll areas), the 14 area field getters (one table), getAreaNo by
  position / by box and both checkRange()s. 24 on, getScrlAreaDataP written but off.
- New `runtime/gm_d_rail.c` (d_rail.cpp): dRail_c - getRailInfoP on; set, calcNextPoint,
  calcTargetPos, calcSpeed, execute, checkArrive written but off (no rail rides in the tests).
- New `runtime/gm_m_color.c`: mColor::lerp, written but off (its callers are in the RELs; not
  reached).
- All new natives register-exact (RT_GM_VERIFY_REGS=1): 0 differences in 1-1, 4-1 and the title
  demos (the counted lookups up to 106 000 calls).
- New reference build for the A/Bs: part 45 (the input fix changes WPAD's device type, so the
  older references don't apply). A/B against it: identical, memory identical (3 inputs x 420 s).

## 2026-10-23 (45) - Claude (instance 1): two Wii Remotes / the keyboard as player 2 - input fixed

- Bug (track A4's native WUD, since 2026-10-16): the HID connection callback got the remote's
  handle where WUD passes its device record. WPAD (fn_801E0820) reads the handle from the
  record's +86 and the device name from +0, so both remotes came out as handle 0: the second one
  to connect took over the first one's channel (_dev_handle_index[0] = 1), and player 1's input
  went to channel 2 / nowhere. With only one remote (or the keyboard alone in slot 1) it worked
  by luck. Symptoms: with the keyboard in slot 2 and a Wii Remote in slot 1 (or any two
  controllers), the strap screen only ended on its timeout, the game never got the title's "2"
  (Singleplayer went back to "press 2", the title demo played), no sound on presses.
- `rt_wiimote.c`: ev_conn hands WPAD a device record (DEVINFO_BUF 0x82034000, 0x80 per handle:
  "Nintendo RVL-CNT-01", handle at +86). The remotes now also come out as Wii Remotes in WPAD's
  device check (they were "unknown", 251).
- Testing: `RT_FAKE_WM_AT=frame` (Linux) connects the pretend remotes late, as a real one found
  after the boot; `RT_AUTOPRESS` now also works in the Windows build (for wine runs).
- Verified (Linux, real-time): keyboard in slot 2 alone, and keyboard in slot 2 + a remote
  connecting late in slot 1 (the reported setup): the strap screen takes the press, Singleplayer
  reaches Game Select. Before the fix both failed, with and without the decompiled code.

## 2026-10-23 (44) - Claude (instance 1): track B - sLib / cLib helpers, register-exact verification

- New `runtime/gm_s_lib.c` (s_lib.cpp, s_Phase.cpp, c_counter.cpp): sLib::addCalc,
  addCalcAngle (both), chase (s16 / int / long / float), chaseAngle, chaseAngleByRotDir,
  sPhase_c (setup, callMethod), cCounter_c::clear. 13 on, 1 written but off.
- New `runtime/gm_c_lib.c` (c_lib.cpp, c_math.cpp, c_random.cpp, c_m3d.cpp, c_owner_set.cpp):
  cLib::addCalcPos / chasePos / targetAngleY / targetAngleX, cM::atan2s + U_GetAtanTable, the
  random numbers (initRnd, rnd, rndInt, rndF; cRandom_c::getRandom / F / F2), cOwnerSetMg_c
  add / remove / clear. 16 on, 3 written but off (cM3d_calcInDivPos1 / 2, rad2s).
- These leaves are called millions of times per run, so they are written register-exact: they
  leave r0-r12, the FPRs and paired singles, CR, XER[CA] as the PowerPC code does.
- `gm_verify.c`: RT_GM_VERIFY_REGS=1 (with RT_GM_VERIFY) also compares every register the two
  versions leave (r0-r31, FPRs, ps1, CR, LR, CTR, XER) - the volatile residue that can reach
  memory later. The older natives fail it (expected: their volatile registers aren't mirrored;
  that is the "older natives' exactness" item). All 29 new ones pass it: 0 differences in 1-1,
  4-1 and the title demos (millions of calls).
- `gm_nv.h`: GM_CALLV(ra, fn, n, ...) - a guest call that leaves every register as the callee
  returns it - and GM_TAIL(fn, n, ...) for a PowerPC tail call.
- Verified: A/B against part 42's build, 1-1 and the title demos x 420 s: identical, memory
  identical (4-1 interrupted; the register check passed in all three).

## 2026-10-18 (43) - Claude (instance 1): track B - mLib m2d (layouts) and mFrustum_c

- New `runtime/gm_m_2d.c` (m_2d.cpp, 33 functions; the slice drifts 0x140 here): the layout
  draw list (reset, defaultSet, draw, drawBefore / drawAfter / drawBtween, Base_c::entry),
  FrameCtrl_c (play / set / setFrame / setRate / isStop - every layout animation's frame),
  ResAccIf_c, Simple_c (calc, build, patrolPane), AnmResV2_c (group animations: findAnmLink,
  setAnmFrame, updateFrame, setAnmEnable, getGroupAnimTransform, remove) and AnmGroupBase_c.
  Written with GM_CALLR and the NV mirror throughout. 25 on, 8 written but off. Not here:
  m2d::create, bindAnimationAuto, Simple_c's constructor / draw, AnmResV2_c::create.
- New `runtime/gm_m_frustum.c`: mFrustum_c::intersectSphere / intersectAABB (the box test's
  paired-single dot product transcribed from the recompiled ps_mul / ps_madd / ps_sum0). Both on.
  Not here: the two set()s.
- Verified: A/B against part 42's build, 3 inputs x 420 s: identical, memory identical.

## 2026-10-18 (42) - Claude (instance 1): track B - the known 1-1 / 4-1 blips found and fixed

- The blips every strict A/B against base0 showed since part 35 (1-1: fields 1984-1985 and 4359;
  4-1: 1984-1985 and 5191; a one-frame-early object / heap block, i.e. real) are gone. Found by
  bisecting at run time: a session-only patch of GM_HLE lets each entry fall back to its PowerPC
  version by file or function name (RT_GM_OFF), so one build and ~100 s runs per probe
  (docs/DECOMP.md has the patch). The causes:
  - `gm_s_state.c` (the state machines every actor runs): no non-volatile mirror around the state
    calls, LR = 0, sStateID_c::number inlined the 8-player module's version instead of calling it
    (its frame was missing), sStateMethodUsr_FI_c's constructor had no frame. Rewritten with
    GM_NV_KEEP / GM_CALLR / GM_FN -> 4359 and 5191 gone.
  - `gm_f_base.c`: the create / execute / draw / delete packs didn't copy their three pointers to
    member functions to the stack (the PowerPC code does, and the stack words are read later);
    commonPack, connectProc, deleteRequest, postCreate / postDelete, runCreate, fBase_make, the
    heap entry functions, the destructor and constructor now mirror r26-r31, pass return
    addresses, and call the framed helpers (cTreeNd_c's constructor / getTreeNext,
    fLiNdBaLink_c::clearData, which got their frames in gm_c_list.c / gm_f_list.c) -> 1984-1985
    gone. commonPack calls through __ptmf_scall as compiled (the trampoline's r0 / r11 / r12 /
    ctr, the callee's volatile registers handed on, cr0 as the compares leave it).
  - `tools/gm_prologues.py`: after `mflr r0` it kept taking any later `stw r0` as the LR save,
    also once r0 had been reloaded with data; 16 replayed prologues wrote the LR where the
    function stores data (the packs, two dEn_c functions, three m3d animation functions ...).
    Fixed.
- What remains against base0: one dead word at 1-1 / 4-1 field 863 (a ChrAnmResult's unused
  rawR.z: 1.0 there, 0 here - stack residue from a deeper call, not found yet) and single-field
  title-demo blips (a different set from before); memory identical at field 12 000 in all three.
- Verified: cumulative strict A/B against base0, 3 inputs x 420 s.

## 2026-10-18 (41) - Claude (instance 1): track B - dCc_c (collision); GM_CALLR in the older files

- New `runtime/gm_d_cc.c` (d_cc.cpp, 24 functions): dCc_c's constructor / destructor, clear,
  entry / release (the collider list), set, reset, isHit / isHitAtDmg, the edges, isInside,
  checkCollision (the copies of both colliders' data on the stack, the kind / attack masks, the
  shape's hit check through _hitCheck[4][4], the result flags, the callbacks) and execute (every
  pair, every frame), _hitCheckSquare / Normal / Loop / Circle / BoxCircle. Not yet: the
  trapezoid checks (DaikeiUD / LR). 19 on (execute runs checkCollision natively), 5 written but
  off. Written with GM_CALLR from the start.
- New `tools/gm_callr.py`: gives GM_CALLs in a decompiled file the PowerPC return address where
  it is unambiguous (the target called once in the original function and once in the native,
  or the only indirect call of each), read from out/recomp_*.c. Run on instance 1's older files:
  260 calls (gm_d_actor 48, gm_d_enemy 59, gm_d_enemy_death 37, gm_m3d 30, gm_m3d_scene 41, ...).
  The rest (calls in helpers without GM_FN, ambiguous targets) still pass LR = 0.
- Verified: gm_d_cc.c A/B against part 40's build, 3 inputs x 420 s: identical, memory
  identical. The GM_CALLR retrofit: cumulative strict A/B against base0 (below).

## 2026-10-18 (40) - Claude (instance 1): track B - mLib matrices / vectors, heaps, allocators, faders; GM_CALLR

- New `runtime/gm_m_mtx.c` (m_mtx.cpp / m_vec.cpp, 18 functions): mMtx_c's rotation matrices
  from s16 angles (the angle goes to nw4r's SinFIdx / CosFIdx through the stack and a quantised
  psq_l, as compiled), XrotM / YrotM / ZrotM, ZXYrotM / XYZrotM, toRot, multVecZero, zero, the
  12-float constructor and Identity; mVec3_c::normalize / normalizeRS / rotX / rotY and the unit
  vectors. 13 on, 5 written but off.
- New `runtime/gm_m_heap.c` (m_heap.cpp, 21): GetOptFlag, setCurrentHeap, createExpHeap /
  createFrmHeap / createUntHeap and their costs, destroy / adjustFrmHeap, createHeap, the saved
  current heap, createFrmHeapToCurrent, the game / archive / command / dylink / assert heaps.
  19 on, 2 off.
- New `runtime/gm_m_allocator.c` (m_allocator.cpp, 28): mAllocatorDummyHeap_c, mAllocator_c,
  mHeapAllocator_c, the mAng3_c units. 26 on, 2 off.
- New `runtime/gm_m_fader.c` (14): mFader_c::draw / setFader, mFaderBase_c, mColorFader_c (not
  its draw: it writes the GX FIFO; not mColor::lerp yet). 12 on, 2 off.
- **New `GM_CALLR(ra, f, n, ...)` in gm_nv.h**: GM_CALL with LR = the PowerPC return address.
  The first m_heap build gave 2-field blips in 1-1 (fields 1674, 4539, 6090) that healed: the
  memory compare at field 1674 showed one word, 0x8016E790 in the reference and 0 here - the LR
  a heap's adjust saves when mHeap::adjustFrmHeap calls it (GM_CALL passes LR = 0). With
  GM_CALLR: identical. The new files use it (tail calls: GM_CALLR(ctx->lr, ...)); the older files
  still pass 0 - a likely source of the remaining known blips. docs/DECOMP.md has the rule.
- Verified: A/B against the build before, 3 inputs x 420 s: identical, memory identical.

## 2026-10-18 (39) - Claude (instance 1): track B - the rest of mLib m3d (scene, animations)

- New `runtime/gm_m3d_scene.c` (m_3d.cpp, 29 functions): m3d::create (the allocator, g3d, the
  scene root) and the full create (EGG screen / GX state / light textures and the light / fog
  manager arrays), createLightMgr / removeLightMgr / createFogMgr / removeFogMgr, the camera
  accessors, the frame's calcWorld / calcMaterial / calcView (light and fog managers, then
  ScnRoot::CalcView / GatherDrawScnObj / ZSort) / drawOpa / drawXlu, pushBack (InsertIntoScene,
  one of the hottest), clear, reset, getNodeID, resetMaterial (DisableIndirectTexturing) and
  m3d::proc_c (create, the draw procedure). 28 on (26 reached, create and removeFogMgr run inside
  them); createFogMgr written, off.
- New `runtime/gm_m3d_anm.c` (87 functions, 0x801650D0-0x80168060): banm_c (destructor, remove,
  createAllocator - its frame heap), anmChr_c (create, setAnm, setAnmAfter - the new
  AnmObjChrRes put back into its blend with the old weight, setFrmCtrlDefault), anmChrBlend_c,
  anmVis_c, and the three per-material classes anmMatClr_c / anmTexPat_c / anmTexSrt_c. Those
  three are the same code but for their nw4r classes, vtables and type names, so one
  implementation takes a table of addresses (`fam_t`: the functions for GM_FN, the return
  addresses for NCALL, the constructors, the type names, setFrmCtrlDefault's offsets);
  anmTexSrt_c also checks its allocations for null. 73 on (37 reached, the children's functions
  and setAnmAfter run inside them, the accessors share code with reached ones), 14 written but
  off (anmVis_c, releaseAnm(index), the child destructors, getFrameMax / getFrameStart,
  anmTexSrt_c::setFrameStart).
- **A function address passed in a table or a parameter needs `FNADDR` on its line**:
  tools/gm_prologues.py only takes addresses from `FN(` lines and lines marked FNADDR; without it
  GM_FN finds no prologue (logged once: "GM_FN: no prologue for ...") and pushes no frame.
- **pgrep -f in a wait loop matches its own shell** when the pattern is in the command line (the
  loop never ends): wait on a script, or anchor the pattern (`^/bin/sh ./build_linux`).
- Verified: A/B per file against the build before (3 inputs x 420 s): identical, memory
  identical (m3d_scene vs part 38's build, m3d_anm vs m3d_scene's).

## 2026-10-18 (38) - Claude (instance 1): track B - mLib m3d (models / animations)

- New `runtime/gm_m3d.c`: mLib's model layer, 68 functions - banm_c / fanm_c (animation
  frames, play / set / isStop / checkFrame), calcRatio_c (animation blending, with the FInv
  fres-and-Newton step written as the recompiled code computes it), bmdl_c (setAnm, node world
  matrix, TEV colours, ...), smdl_c::create, mdl_c and its calc-world callback (ExecCallbackA:
  the blend between the stored and the new node result - quaternion slerp; B: next node; C),
  scnLeaf_c. Against NSMBW-Decomp's mLib/m_3d sources; the slices' addresses drift here
  (fanm_c's constructor is 0x140 before its slice), so functions were matched by code.
  Not here: m_3d_capture.
- New `runtime/gm_nv.h`: GM_NV_KEEP / NV_R / NV_F / NV_FL (non-volatile registers mirrored
  around nested calls, part 37's rule, now shared), GM_LR_KEEP and NCALL (native-to-native calls
  with the PowerPC return address in LR).
- **Compute lis/addi constants with a script, never by hand.** The first gm_m3d.c build crashed
  at the first level (nw4r called a garbage pointer through the model callback's vtable): six of
  eight vtable addresses were 0x500 off from mental subtraction. Checking the other new files the
  same way found one more (gm_d_enemy_death.c's StateID_EatNow, in a function that is off).
- New `tools/gm_check_consts.py`: flags 0x8xxxxxxx constants in runtime/gm_*.c that the
  recompiled code never uses (it knows every literal, function start and lis + addi / D-form
  address in out/). It found a third wrong one, from part 31: gm_f_base.c's HEAP_NAME (the name
  createFrmHeap gets for fBase_c::mHeap) was 0x80329390 instead of 0x803293E0 - harmless (the
  name isn't kept: every A/B since was identical) but wrong; fixed. All files now pass. Run it
  after writing constants.
- vf1C / play, the callbacks, calcRatio and fanm_c::play are among the most called game
  functions; the test runs reach 49 entries directly, the rest run inside them or share code
  with a reached one but for a constant: all 68 on.
- Verified: A/B against the build before (7 min per input): title demos to field 21 098, 1-1 to
  19 928, 4-1 to 19 454 - identical, memory identical. Then the cumulative strict A/B against
  base0 (none of instance 1's files), with the HEAP_NAME fix: exactly the blips known since part
  35/36 (1-1: 1984-1985, 4359; 4-1: 1984-1985, 5191; title demos: the same 8 short runs as in
  part 36), memory identical. Windows build OK.

## 2026-10-18 (37) - Claude (instance 1): track B - every state-ID template copy native (2946 functions)

- Every class with states has its own copy of the sFStateVirtualID_c<T> / sFStateID_c<T>
  template functions: initializeState / executeState / finalizeState (the pointer-to-member call
  every actor state runs through, every frame), the two destructors, getRootState, number,
  isSameName. 2946 copies in the DOL and the RELs, identical but for the getRootState they
  recurse into.
- New `tools/gm_state_ids.py` finds them (recompiled body = the dEn_c copy's, once addresses,
  labels and the recursion target are normalised), checks that no listed name also stands for
  something else (the recompiler replaces by name), and generates `runtime/gm_state_ids.c` (one
  line per copy) and its section of `hle_funcs.txt` (between "# track B (instance 1): state-ID
  templates" and "# end of state-ID templates" - regenerate, don't edit). The one
  implementation is `runtime/gm_state_ids_impl.h`. The 8-player module's own copies stay
  recompiled. Rerun the script if the recompiler's naming changes.
- gm_d_enemy_death.c's hand-written dEn_c copies went into this.
- REL functions are listed in hle_funcs.txt by their table name (`fn_1_1810`, not the C
  identifier `fn_1_1810_80769DF0`). Note: tools/gen.sh's grep hides recomp.py's
  "WARNING: HLE names not found" line - a wrong name is silently ignored.
- Side effect: the deterministic replay runs ~14% more frames in the same time (title demos).
- New `runtime/gm_d_enemy_carry.c`: dEnemyCarry_c (enemies a player picks up and throws), 11
  functions, all written but off - no test run reaches a carryable enemy. The module replaces
  initializeState_Throw (u8[8] mNoHitPlayer): not decompiled.
- **Choosing what to decompile by profile.** A temporary sampler thread reading the PPC_TRACE
  ring (the last 256 function entries) every ms gave a call-frequency profile of the test runs
  (`/tmp` tool, not in the tree; the trace ring is in every Linux test build). Hot and still
  recompiled: the SDK (OSDisable/RestoreInterrupts ~8% of calls, GX state), libc, the
  __save/restore_gpr helpers (~10%; can't be listed by name - many entries share one), nw4r
  g3d, and in the game the background tile lookups. Everything in such a profile is reached by
  the tests by construction.
- New `runtime/gm_bg.c`: the background tile lookups - dBc_c::getUnitType / getUnitKind,
  dBgGm_c's unit at a position, a tile number's flags (with the on/off-switch overrides),
  BgGmBase / TilemapClass::getPointerToTile, the block lookup: 16 functions (no decomp source;
  from the recompiled code). Flags come back in r3:r4. Where one native calls another directly,
  ctx->lr is set to the PowerPC return address first, so the saved-LR words on the guest stack
  are exact; entries restore LR on return.
- **New exactness rule (found by this A/B): mirror the non-volatile registers.** The first
  gm_bg.c version differed in the title demos for 57 fields at ~14 634, from 4 heap words (0x137
  vs 0, in four objects 0x4C apart). The PowerPC code keeps values in r27-r31 across its calls
  (here r30 = the tile number); the callee saves them into its frame; the game later copies such
  a dead stack word into the heap. The natives now put the same values into ctx->r[27..31]
  before a nested call and restore the entry values on return (`NV_KEEP` in gm_bg.c): identical
  again. This is probably also behind some of the older transient blips (with GM_CALL's LR = 0).
- Verified (strict A/B against the build before each step, 7 min per input): state-ID copies -
  title demos to field 28 515, 1-1 to 23 040, 4-1 to 23 438: every hash identical, memory
  identical. gm_bg.c (after the register fix) - title demos to 24 898, 1-1 to 22 379, 4-1 to
  27 233: identical, memory identical. Windows build OK.

## 2026-10-18 (36) - Claude (instance 1): track B - dEn_c's death and states decompiled

- New `runtime/gm_d_enemy_death.c`: d_enemy_death.cpp and d_enemy_state.cpp - 83 functions - plus
  dEnCombo_c (7, the combo scores). How an enemy dies: the hitCallback_* reactions (star, cannon, slide, fence, large, spin,
  ground pound, Yoshi, fire, ice, shell...), setDeadMode and the setDeathInfo_* helpers that fill
  mDeathInfo, the Die* states (Fumi, Fall, BigFall, Smoke, IceVanish, YoshiFumi, Goal, Other),
  the death sounds; changeState and the Ice / HitSpin / Eat* states; and the
  sFStateVirtualID_c<dEn_c> template (initialize / execute / finalize through the
  pointer-to-member call, getRootState, number, isSameName, the destructors).
- The module replaces none of these; its player-count patches (cancel-carry loops 4 -> 8, score
  checks 3 -> 7, YoshiHipAttk's 4 -> 8) are followed with g_mod_on, as the recompiled code.
  hitCallback_Shell's "player < 4" is not patched in the module - kept.
- 46 on in `hle_funcs.txt` (new section): the 19 the test runs reach (frozen enemies breaking
  and vanishing, smoke, changeState, the state calls - mostly from the title demos) and the 26
  whose bodies are empty. 38 written but off - most need a power-up or Yoshi in a test run
  (list in the file). Not decompiled: the two static initialisers and their 13 getters.
  dEnCombo_c: only getDamageScore is reached (the stomp code in gm_d_enemy.c works the combo
  out itself); the other 6 are off.
- Verified (strict A/B, 10 min per input on 2 cores): against base0 (none of instance 1's files)
  1-1 to field 32 530 and 4-1 to 32 124 - only the known blips (1984-1985, 4359 / 5191), memory
  at field 12 000 identical. Title demos to 37 347: memory identical, but 33 short blips (single
  fields and a few ~30-field runs) - these were already there in part 35 (its run stopped at
  18 184): against a part-35 build the new file adds 2 single-field blips in 35 694 fields
  (26330, 30703), memory identical. Probably LR = 0 from GM_CALL again; worth a look sometime.
  dEnCombo_c round: identical to the round before on all three inputs. Windows build OK.
  Coverage by temporary counters (the GM_HLE macro redefined to log the first call of each).
- Each sDeathInfoData literal is built in a stack temporary from a constant table at 0x802F0560
  (32 bytes per kind) and then copied; `death_info()` does the same, temporary included.
- `tools/gm_prologues.py`: covers 0x800A0000-0x800A2900 and 0x800A7D00-0x800A8300 too; a line
  containing `FNADDR` has its addresses added (for functions that pass their address to a shared
  helper's GM_FN).
- Note for anyone writing gm code: `GM_CALL(f, n, ..., GM_CALL(...))` doesn't compile (a macro
  isn't expanded inside itself) - use a temporary.

## 2026-10-18 (35) - Claude (instance 1): track B - A/B against no decompiled code; two bugs fixed; prologues replayed

- **A stricter A/B.** The baseline is now a build without any of instance 1's track B modules
  (`hle_funcs.txt` cut before "# track B (instance 1): cLib", and the gm_c_list ... gm_d_enemy
  objects left out of the link - verified hle functions reference `orig_` names that a shorter
  list doesn't generate). Before, each part was compared against a build that already had the
  earlier parts, so a bug in an earlier part could hide. It found two:
  1. `dActor_c::ActorScrOutCheck` (gm_d_actor.c, since (32)) deleted an off-screen actor when
     flag 2 was **set**; the PowerPC code deletes it when flag 2 is **clear**. Off-screen actors
     that should go (1-1's arrow sign, for one) stayed until the level ended.
  2. The 8-player module replaces three state functions at their start (`if (g_mod_on)
     mod_...`): `sStateID_c::isSameName`, `sStateID_c::number` (gives a state made with -1 the
     next number) and `sStateMethod_c::changeStateMethod` (can log changes). The hle versions
     (gm_s_state.c, since (29)) replaced the module's too. Now the module's run when it's on.
     `tools/check_hle_mod.py` lists every hle'd function the module hands over at its start (run
     it after gen.sh; besides these, it shows dGameKey_c::read, dScStage_c::setNextScene,
     fn_80154F60 and OSPanic - instance 2 / track A ones, fine if their hle calls `orig_`).
- **Prologues replayed.** `GM_FN(address)` (gm.h) makes the PowerPC function's frame and replays
  its prologue - saved LR (the return address) and saved GPRs / FPRs / paired singles - from
  `runtime/gm_prologue.c`, generated by `tools/gm_prologues.py` from the recompiled code (rerun
  it when adding a module in a new address range: RANGES at the top). Every decompiled
  function in gm_f_list / gm_f_manager / gm_f_base / gm_s_state / gm_d_base / gm_d_actor /
  gm_d_enemy uses it now. The game copies uninitialised stack words into the heap (nw4r
  emitters, attention, 3D objects) and keeps stack addresses; without exact frames that showed
  as thousands of "harmless" differences.
- Result against the strict baseline: 1-1 (field 15778), title demos (field 18184): memory at
  field 12000 identical (0 words); per-field hashes identical except a few short stretches
  (1-1: fields 1984-1985 and 4359). Those are stack garbage that is still not exact: the module
  sorts 8 player values of which some are uninitialised stack (different garbage: 4 extra loop
  polls, so a few time stamps move for two fields), and guest functions called with GM_CALL
  save LR 0 instead of the original return address. They don't last.
- New files: runtime/gm_prologue.c / .h (build.py, build_linux_clang.sh updated),
  tools/gm_prologues.py, tools/check_hle_mod.py. Windows build OK.

## 2026-10-17 (34) - Claude (instance 1): track B - dEn_c (the enemy base) decompiled

- New `runtime/gm_d_enemy.c`: `dEn_c`, the base class of every enemy - 72 functions, 44 switched
  on in `hle_funcs.txt` (new section "dEn_c"). Covered: constructor / destructor, postCreate /
  postExecute / preDraw, posMove, Bound, the collision dispatch (EnDamageCheck, PlDamageCheck,
  YoshiDamageCheck, EtcDamageCheck, the Vs hit checks), Enfumi_check and the stomp reactions
  (jumps, combo score, combo sounds and clap, effects), EnBgCheck / Foot / Wall,
  WaterCheck / WaterLineProc and the liquid speeds, lava / poison splashes, the player-near and
  carry checks (8 players with the module, as the recompiled code), calcCarryPos,
  turnangle_calc, the eat / fire / ice / damage / boyon helpers, block_hit_init.
- The module's own versions stay recompiled: preExecute, normal_collcheck, slipBound,
  setEatSpitOut (its mNoHitPlayer is u8[8] at +0x504).
- 28 are written but left off because no test reaches them; the list is in the file, above the
  hle entry points.
- **Stack frames matter.** Each decompiled function now makes a guest stack frame as big as the
  PowerPC code's (`FRAME(n)`, popped on every return). Without it, two kinds of differences
  showed up: a global that keeps a stack address was 16 bytes off for ~100 fields, and nw4r
  effect emitters copy uninitialised stack words into the heap (9 words different for good).
  With the frames: every per-field hash identical and whole memory identical. This is likely
  also where the "known saved-LR words" of earlier A/B runs came from - worth redoing
  gm_d_actor.c / gm_d_base.c the same way.
- Verified: A/B against a build without the new names (plain GM_HLE runs decompiled even with
  RT_GM_VERIFY=orig) - title demos to field 18641, 1-1 to field 15201 and 4-1 (RT_WARP=3,0,0,0)
  to field 15189: all hashes identical, memory at field 12000 identical (0 words). Coverage
  counters picked the 44. Windows build OK.

## 2026-10-17 (33) - Claude (instance 1): track B - dActor_c part 3; test inputs that really play

- `runtime/gm_d_actor.c`: 18 more `dActor_c` functions. 8 are switched on in `hle_funcs.txt`:
  `searchNearPlayer_Main` (fn_80064790), `getTrgToSrcDir_Main` (fn_80064A30), `changePosAngle`
  (fn_80064AF0), `setSoftLight_Enemy` / `_Map` / `_MapObj` / `_Item` (sub_80064BD0,
  fn_80064BE0, sub_80064BF0, oneSetupType), `waterSplashEffect` (_vfC8). 10 are written but
  left off because no test run reaches them: `setChangePosAngleFunc`, `setSoftLight_Player` /
  `_Boss`, `allEnemyDeathEffSet` (killedByLevelClear), the Yoshi eating ones (`calcSpitOutPos`,
  `calcEatScaleRate`, `calcEatInScale`, `eatMove`) and the lava / poison splashes (enemies
  use `dEn_c`'s own). `dActor_c`: 42 of ~70 on, 14 more written.
- **Test inputs fixed.** `RT_AUTOPRESS` masks are Wii Remote core bits: 2 = `100`, 1 = `200`,
  d-pad down = `004` (right with the remote sideways), `001` is d-pad left. Our title menu only
  takes 2 or A, so the old start sequence (mask `1`) never left the title: runs (27)-(32) tested
  the title's demo plays only (real levels with enemies, so still a real test, but no menus,
  no 1-1). The working sequence: 2 every 2 s from 8 s to 66 s (title -> Single player -> Game
  Select -> 1-1), then `70:204:300000` (right + run held) and a jump `:100:350` every 1.3 s
  from 71 s. `RT_WARP=w,l,a,e` (0-based) swaps the first level started (e.g. `3,0,0,0` = 4-1).
  docs/DECOMP.md has it.
- Verified: plain `GM_HLE` functions run decompiled even with `RT_GM_VERIFY=orig`, so the A/B
  baseline is a build without the new names (s32 list). Demo run to field 17112 and 1-1 run to
  field 15451: every per-field hash identical, whole memory at field 12000 identical (0 words).
  `RT_GM_VERIFY=1` with the new inputs (1-1, and 4-1 by warp): all 60 verified functions, 0
  different - parts 1 and 2 now also checked in real play. Windows build OK.
- Open: a run that reaches a level's end (killedByLevelClear), Yoshi, lava / poison for
  non-enemies, then turn the 14 on. Next: `dEn_c`.

## 2026-10-17 (32) - Claude (instance 1): track B - dActor_c part 2 (searches, zone checks, carry)

- `runtime/gm_d_actor.c` grows by 11 functions. 7 are switched on in `hle_funcs.txt`:
  `searchNearPlayerNormal` (fn_800647A0), `getTrgToSrcDirNormal` (fn_80064A40),
  `HasamareBgCheck` (fn_80065110, squashed-between-walls test), `areaCullCheck`
  (`outOfZone`), `ActorScrOutCheck` (`checkZoneBoundaries`), `checkCarried` (fn_80065FC0) and
  `slideComboSE` (fn_80065B80).
- 4 more are written but left off, because no test run reaches them, so they are unverified:
  the loop-stage variants `searchNearPlayerLoop` (fn_80064880) and `getTrgToSrcDirLoop`
  (fn_80064A50), `killActor` (fn_800656C0) and `setEatGlupDown` (`_vf90`). Turn them on once a
  run that reaches them (a looping stage, Yoshi eating) passes `RT_GM_VERIFY=1`.
- Verified: `RT_GM_VERIFY=1` with input set P2 (1-1, running and jumping for ~5 min) gives 0
  differences. A/B hash to field 22000 and whole-memory compare show only the known saved-LR words
  (5 words). Temporary call counters showed all 7 enabled functions are called many times in P2.
  The Windows build is OK.
- Bugs caught while testing: a mistyped function-pointer table address (0x802FF328 instead of
  0x802EF328, which crashed at the first goomba) and a wrong effect-name address; both are fixed.
- `dActor_c` now has 34 of ~70 functions. Next: the splash effects (`_vfC8/CC/D0`), the
  fukidashi (speech-bubble) code, the eat functions, `killedByLevelClear`, `setSoftLight_*`,
  then `dEn_c`.

## 2026-10-17 (31) - Claude (instance 1): track B - dActor_c (part 1) decompiled

- New `runtime/gm_d_actor.c`: `dActor_c`, the actor that lives in a stage - constructor,
  destructor, the pre / post create / delete / execute / draw steps (execute stop masks, the
  loop position, the collider / dBc / dRc link checks, attention entry, draw stop masks, eat
  state, draw culling), getKindString, setTmpCtData, both `construct`s, setKind, the loop-dependent
  function tables (setSearchNearPlayerFunc / setGetTrgToSrcDirFunc / setLoopFunc),
  searchNearPlayer, ActorDrawCullCheck, checkAreaNo (4 or 8 players, as the module patches it),
  deleteActor, getLookatPos, the eat-scale copies, clrComboCnt, removeCc / reviveCc. 27 functions.
  Left for later: the near-player searches themselves, the area / screen culling checks, the
  fukidashi (carry prompt) code, killActor, the splash effects, and the module's three
  replacements.
- New helpers in the file: a guest call taking and returning a float (f1), and a guest stack
  frame for locals passed by address to guest functions (pushed and popped like the PowerPC
  frame).
- A bug caught on the way: the function tables' address was computed wrong (`lis r4, -0x7FD1` is
  0x802F0000, not 0x8030xxxx) - the game crashed calling garbage at the first goomba. The verifier
  didn't see it because the native setLoopFunc wrote the table directly; the A/B run would have.
  `docs/DECOMP.md` already warns about signed `addi`; the same goes for the `lis` half.
- Verified: `RT_GM_VERIFY=1` with a new input script that runs and jumps through the level
  (`RT_AUTOPRESS`: the usual start, then right + run held from 70 s with a jump every 1.3 s: deaths,
  restarts, stomps, coins - 3 200 actors created) 0 different; A/B replay with the same inputs to
  field 22 000, whole memory compared: 5 words differ, all the known saved-LR leftover
  (0x800692C4, see (28)), nothing else. Windows build OK.
- Shared files (appended): `hle_funcs.txt` (`# track B (instance 1): dActor_c`), `build.py` /
  `build_linux_clang.sh` (gm_d_actor).

## 2026-10-17 (30) - Claude (instance 1): track B - dBase_c and dBaseActor_c decompiled

- New `runtime/gm_d_base.c`: `dBase_c` (searchBaseByProfName, the pre / post steps, getKindString,
  the loader callbacks, createBase / createRoot - its constructor and destructor are the 8-player
  module's and stay guest calls) and `dBaseActor_c`, the base of every actor (constructor,
  destructor, the pre / post steps - postExecute keeps the position delta - setTmpCtData, both
  `construct`s, draw2DActorOnLyt1 / 2, posMove, calcSpeedXY / X / Y / F, calcFallSpeed,
  getCenterPos, GetProfNameActorNum). 35 functions. (Left recompiled: calcSpeed and makeMtx,
  which need paired-single loads and float arguments to guest calls.)
- Floating point: the native code uses the recompiler's own primitives (`ldfs`, `stfs`, `frsp`:
  a single-precision operation is done in double and rounded), so results are bit for bit the
  same; `RT_GM_VERIFY` compares the stored floats.
- Sources: NSMBW-Decomp's `source/dol/bases/` (cloned from GitHub; the bases weren't in the local
  reference copy). Addresses: NSMBW-Decomp's slice offsets + 0x80006780 = USA rev 2 here.
- Verified: `RT_GM_VERIFY=1` (boot to 1-1): the checkable ones (postExecute, posMove x2,
  getCenterPos, calcSpeedX / Y, calcFallSpeed, getKindString, initLoader, GetProfNameActorNum)
  0 different over 2.8 M calls; A/B replay to field 24 000 with a whole-memory compare there: the
  same 3 known saved-LR words (see (28)), nothing else. Windows build OK.
- Shared files (appended): `hle_funcs.txt` (`# track B (instance 1): dBase_c and dBaseActor_c`),
  `build.py` / `build_linux_clang.sh` (gm_d_base).
- Next (instance 1): `dActor_c` (d_actor.cpp; the module replaces three of its functions and
  patches some constants for 8 players), then `dEn_c`.

## 2026-10-17 (29) - Claude (instance 1): track B - sLib's state machines decompiled

- New `runtime/gm_s_state.c`: `sStateID_c` (constructor, destructor, isNull, isEqual,
  operator== / !=, isSameName, name, number), `sStateMethod_c` (constructor, destructor,
  initialize / execute / finalize / changeStateMethod) and `sStateMethodUsr_FI_c` (constructor
  and the four local methods: build the state holder from the factory, run it, dispose of it).
  20 functions. These run every actor's states every frame (the player, enemies, the world map).
  The per-class template parts (`sFStateMgr_c<T>`, `sFState_c<T>` ...: one copy per class in the
  binary) stay recompiled for now.
- Verified: `RT_GM_VERIFY=1` (boot to 1-1): the checkable ones (the constructors, isNull, name,
  number) 0 different over 4.5 M calls; A/B replay to field 24 000 with a whole-memory compare
  there: 3 words differ, all the known saved-LR leftover (0x800692C4, see (28)), nothing else.
  Windows build OK.
- Shared files (appended): `hle_funcs.txt` (`# track B (instance 1): sLib state machines`),
  `build.py` / `build_linux_clang.sh` (gm_s_state).
- Next (instance 1): `dBase_c` / `dBaseActor_c` / `dActor_c`.

## 2026-10-17 (28) - Claude (instance 1): track B - fBase_c and fManager_c decompiled (the framework's core)

- New `runtime/gm_f_base.c`: `fBase_c`, the base of every actor, scene and world map piece -
  constructor / destructor, `commonPack` and the create / execute / draw / delete packs with their
  pre / post steps, `connectProc` (the per-frame step that moves bases between the lists, follows
  the parent's execute / draw switches, re-sorts by priority), `deleteRequest`, the tree getters,
  `entryFrmHeap` / `entryFrmHeapNonAdjust`, `operator new` / `delete`, `runCreate`,
  `getChildProcessCreateState`, `setTmpCtData`, `fBase_make` / `createChild` / `createRoot`
  (28 functions). The layout of this game's fBase_c (it differs a little from NSMBW-Decomp's
  headers) is written at the top of the file.
- New `runtime/gm_f_manager.c`: `fManager_c::mainLoop` (the frame: delete, create, execute, draw
  lists, then the connect step), `searchBaseByID` / `ByProfName` / `ByGroupType`,
  `getSearchTableNum` (5 functions). With (27), the framework is native from the main loop down
  to each actor's own create / execute / draw (still recompiled, called through their pointers to
  member functions).
- `rt_det.c`: `RT_DET_DUMP_MEM=1` (with `RT_DET_DUMP_AT`) also writes all of MEM1 + MEM2 raw;
  new `tools/memdiff.py a.mem b.mem [x.pages]` lists the words that differ (leaving out what
  `RT_DET_HASH_LIVE` leaves out).
- Verified: `RT_GM_VERIFY=1` (boot to 1-1) - the 10 checkable ones (getters, pre steps, searches,
  getChildProcessCreateState, setTmpCtData) 0 different over 63 M calls; the rest call virtual
  functions (anything) and are checked by the A/B replay: 33 764 fields (boot, file select, world
  map, 1-1). The per-field hashes differ from field 678 on, so the whole memory was compared at
  fields 7200 and 33 000: 3 and 2 words differ, every one a return address (0x800692C4 in
  `dAttention_c::search`, 0x8006018C in `daPyMng_c::changeItemKinopioPlrNo`) in the PowerPC run
  against an older value in the native one - the game copies uninitialised locals into objects,
  and the PowerPC versions of these functions had left their saved LR in that stack slot.
  Nothing else differs after 33 000 fields of play, so the game never reads those words.
  Harmless; documented in `docs/DECOMP.md`. Windows build OK.
- Shared files (appended): `hle_funcs.txt` (two `# track B (instance 1): ...` sections),
  `build.py` / `build_linux_clang.sh` (gm_f_base, gm_f_manager).
- Next (instance 1): `sLib` state machines (`sStateMgr_c` / `sFStateMgr_c`: every actor's states),
  then `dBase_c` / `dBaseActor_c` / `dActor_c`.

## 2026-10-17 (27) - Claude (instance 1): track B - the containers under the framework decompiled; verifier fixes

- New `runtime/gm_c_list.c` (cLib, `c_line.cpp` / `c_tree.cpp`): `cLineMg_c` addTopLineNode /
  addLastLineNode / insertLineNode / removeLineNode, `cTreeNd_c` ctor / forcedClear /
  getTreeNext / getTreeNextNotChild, `cTreeMg_c` addTreeNode / removeTreeNode (10 functions).
- New `runtime/gm_f_list.c` (framework, `f_line.cpp` / `f_tree.cpp`): `fLiMgBaFuPr_c`
  insertLineNodePriority, `fLiMgBaFu_c` lineListProc, `fLiMgBa_c` searchNodeByID /
  countNodeByProfName, `fLiNdBaLink_c` clearData, `fTrMgBaFu_c` treeListProc, `fTrMgBa_c`
  searchNodeByProfName / searchNodeByGroupType (8 functions). These are the lists and the connect
  tree every base (actor, scene) lives in: tens of millions of calls in a few minutes of play
  (getTreeNext / NotChild 12 M each, searchNodeByID 44 M).
- `gm_verify.c` (instance 2's verifier, two fixes found by these functions):
  - polls an interrupt or another thread made while the decompiled version ran (a native event
    or decrementer taken at one of its `GM_LOOP()`s) were counted as its own: "3330 polls
    (PowerPC 4)" on 1 call in 16 000. `rt_core.c` now counts those (`ppc_poll_foreign`, the polls
    inside `ppc_poll`'s dispatch) and the verifier leaves them out.
  - the memory ranges were read back and restored range by range, so with overlapping ranges
    (the list's first node is also the node inserted after) the later range read already-restored
    memory: false "memory at ... differs". Now all ranges are read first, then restored.
- `rt_det.c`, `RT_DET_HASH_LIVE=1` also leaves out the SDK's private stacks (OSSwitchFiber:
  0x8039E340, 0x803A4080, 0x803CDE40, 0x803CEE40, 0x803D0620, 4 KB each): the Wii remote
  libraries' alarm handlers run there, and their frames keep the interrupted code's registers.
  `RT_DET_DUMP_AT` also lists the left-out ranges in the `.pages` file ("live lo hi"), and
  `RT_DET_WATCH` says the last poll's r1 / lr, the OS thread and the current context.
- Verified: `RT_GM_VERIFY=1` over boot, file select, world map and 1-1 (5400 frames): all 18
  with 0 differences (114 M calls), and instance 2's 67 still 0. A/B replay (`RT_GM_VERIFY=orig`
  vs decompiled, `RT_DET_HASH_LIVE=1`): 25 440 fields compared, identical except 2 single fields
  (15032, 19188) that heal at once; the one checked is one word in an nw4r g3d object holding a
  stack address (0x8043F6F0) in the PowerPC run and 0 in the native one - the game copies an
  uninitialised local, and the PowerPC searchNodeBy* had left its back-chain there. Harmless
  (documented in `docs/DECOMP.md`). Windows build OK (`python3 build.py`).
- Shared files (appended): `hle_funcs.txt` (two `# track B (instance 1): ...` sections), `build.py`
  / `build_linux_clang.sh` (gm_c_list, gm_f_list).
- Next (instance 1): `fManager_c` / `fBase_c` (the base's create / execute / draw / delete
  steps), then `sLib` state machines, the rest of `cLib`, `dBase_c` / `dBaseActor_c` / `dActor_c`.

## 2026-10-17 (26) - Claude (instance 2): track B starts - the module's save data decompiled

- Method, conventions and tests in the new `docs/DECOMP.md`; status in `docs/NATIVE_ROADMAP.md`
  ("Status, track B") and `TODO.md`.
- `runtime/gm.h`: decompiled code keeps the objects in guest memory, big-endian, and reads them
  through typed accessors (`gm_u8(self + MJ2D_SCORE)` ...); `GM_CALL` for guest functions not
  decompiled yet; `GM_LOOP()` where the PowerPC code polls (every branch back), so the
  deterministic clock doesn't move; `GM_HLE_VOID/INT(name, lo, len, ...)` entry points.
- `runtime/gm_verify.c`: `RT_GM_VERIFY=1` runs each decompiled function's PowerPC version first
  (on a copy of the registers, interrupts held off, memory put back) and compares the return
  value, the memory ranges it may change and the poll count; `RT_GM_VERIFY=orig` runs the
  PowerPC versions instead (the "before" of an A/B replay with the same binary);
  `RT_GM_SELFTEST=1` (or class tags) calls every function of a class with random arguments and
  object contents against its PowerPC version, once. Totals at exit (also on SIGTERM).
- `rt_det.c`: `RT_DET_HASH_LIVE=1` leaves the guest threads' stacks and saved contexts out of the
  state hash - what a native function legitimately changes differently (a dead stack frame).
- Decompiled (the 8-player module's versions, nsmbw-project v0.6.5):
  `dMj2dGame_c` (a save slot, all 48 functions, `gm_mj2d_game.c`), `dMj2dHeader_c` (the save
  header, all 8, `gm_mj2d_header.c`), `dSaveMng_c` (5 of 13: getSaveGame / getTempGame /
  saveGameCopy / calcCRC / loadQuickSaveData, `gm_save_mng.c`), `dInfo_c` (the 6 the module
  replaces, `gm_info.c`). 67 functions; the module is now 93 of 1318 functions native (`NATIVE_PORT.md`).
- `tools/mod_class_funcs.py <class>`: a class's module functions with recompiled names.
- Verified: self-tests of all 67 (200-400 random rounds each) with no difference; the real game
  under `RT_GM_VERIFY=1` (boot, file select, world map, 1-1, a Toad house) with no difference;
  A/B replays (`RT_GM_VERIFY=orig` vs decompiled, `RT_DET_HASH_LIVE=1`) identical field for field:
  20 584 fields with `dMj2dGame_c`, 14 560 with the header too, 18 233 with all four.
  Mutation check of the harness: a `gm_u8` for `gm_s8` and a missing `GM_LOOP()` are both
  flagged. Windows build OK (`python3 build.py`).
- Shared files (appended): `hle_funcs.txt` (four `# track B: ...` sections), `build.py` /
  `build_linux_clang.sh` (gm_verify, gm_mj2d_game, gm_mj2d_header, gm_save_mng, gm_info), and
  `rt.h` untouched (gm.h is separate).
- Open: the rest of the module (`daPyMng_c`, the NAND saves, menus, world map), then
  `dAcPy_c` / `daPlBase_c`, then camera / scroll.

## 2026-10-16 (25) - Claude (instance 1): track A6 - the hardware register emulation is deleted

- `runtime/rt_hw.c` (526 -> 96 lines) keeps only the field clock (retrace event, SI polling,
  audio / remote updates) and the GX write-gather pipe. The PI / VI / MI / DSP / AI / EXI register
  models are gone; so are the IPC registers in `rt_ios.c`, the SI registers in `rt_si.c`, the
  CP / PE register functions in `rt_gx.c`, and the hardware-interrupt path in `rt_core.c`
  (ppc_poll now only delivers native events and the decrementer).
- Any other register access is logged and reads 0; `RT_MMIO_STRICT=1` makes it fatal. Boot to
  gameplay, the menus with a GameCube pad, and four remotes connecting/leaving all run under
  strict mode with frames identical to before. Windows build OK.

## 2026-10-16 (24) - Claude (instance 1): Wii Remotes without Bluetooth - WUD native

- **WUD is native** (`runtime/rt_wiimote.c`). WUD is the layer between the SDK's WPAD and the
  Bluetooth stack; WPAD only needs "a remote connected / went away", "an input report arrived" and
  "send this output report". Those now go straight between WPAD and the remotes: the Bluetooth
  stack (BTA/BTM/L2CAP/HCI - a few hundred recompiled functions and their 1 ms timers) no longer
  runs, and the emulated Bluetooth controller (`rt_bt.c`) and its L2CAP side are gone (moved to
  `_sync/removed_by_instance1/`). Decompiled against the Twilight Princess SDK decompilation
  (zeldaret/tp, WUD.c / WPAD.c); NSMBW's WUD control block sits at 0x803A3120 (HID callbacks
  +0x6EC / +0x6F0, status +0x708).
- WPAD's own init (fn_801DF7F0) is native minus the sensor-bar GPIO write - the last hardware
  register the game touched apart from the GX write-gather pipe. Checked: memory identical to the
  SDK's code (`RT_WPADINIT_VERIFY=1`).
- Unchanged for you: the remotes themselves (keyboard as an emulated remote, real ones' reports
  passed straight through, pairing, slots, lights) - `rt_remotes.c` / `rt_plat_win.c` untouched.
- Tested headless: keyboard remote through the menus into levels; four fake real remotes register
  as players 1-4 + GameCube port, buttons arrive, a remote going away shuts its player down; save
  state test passes. **Please test real Wii Remotes on Windows** (connect, buttons, shake, lights,
  rumble, disconnect/reconnect) - this is the path they go through now.
- build.py links only the current runtime objects (a removed file's old .o no longer gets in).

## 2026-10-16 (23) - Claude (instance 1): track A - VI, SI, EXI, audio and the OS interrupt controller without hardware

Every Wii device library under the game is now native except Bluetooth/WPAD: nothing raises a
hardware interrupt any more. Completions come as native events (`rt_post_callback` /
`rt_post_interrupt` in rt_core.c) in an interrupt-like frame.

- **VI** (`runtime/rt_vi.c`): VIInit decompiled without registers; the retrace "interrupt" is a
  native event every field (pre/post-retrace callbacks, VIWaitForRetrace's queue, VIFlush'ed
  settings). VIGetCurrentLine / VIGetNextField / VIGetDTVStatus from the field clock; the AV
  encoder (I2C over GPIO) is a no-op. Checked: native VIInit leaves memory identical to the SDK's
  (`RT_VI_VERIFY=1`), apart from the interrupt handler it no longer installs.
- **SI / GameCube pads** (`runtime/rt_si.c`): the SI library (main dol + the 8-player module's copies:
  SIGetStatus, SISetCommand, SIEnablePolling, SIDisablePolling, SIGetResponse) native; a transfer
  is answered at once, its completion (callback, queued packets, type re-probe) is an event.
- **EXI** (`runtime/rt_exi.c`, new): EXILock/Select/Imm/Dma/Sync/... talk to the RTC/SRAM chip
  directly; the EXI emulation is gone from rt_hw.c.
- **Audio** (`runtime/rt_audio.c`, new): the DSP mailbox is a native model of the DSP (ROM loader +
  AX microcode, mixing by rt_ax.c as before); __DSPHandler decompiled as a native event; the audio
  DMA is a native timer that feeds the PC's audio and runs the AI DMA callback. AIInit / DSPInit /
  __OSInitAudioSystem keep only their memory side. The DSP/AI emulation is gone from rt_hw.c.
- **OS** (`runtime/rt_os.c`, new): SetInterruptMask, __OSInterruptInit, __OSInitMemoryProtection,
  OSGetResetCode, IPCReadReg/WriteReg native. GX draw-done / token "interrupts" are native events.
- Renderer: the vertex decode + transform runs once per draw instead of once per vertex for everything
  that is the same across the draw (formats, matrices, texgen setup) - same math, bit-identical
  frames (`RT_SLOWXFORM=1` runs the old path), ~20 % less time there.
- Hardware still reached (RT_MMIO_INVENTORY): the WPAD sensor-bar GPIO (fn_801DF7F0) and the GX
  write-gather pipe (by design, for now).
- Tested headless (deterministic GL runs, GameCube pad through the menus): frames identical to the
  build before (a few title-screen frames shifted by a field), audio identical but for three tiny
  spots (max difference 54/32767); save-state and rollback tests pass (hashes match). Windows build
  OK; not tested on Windows - please check sound, GameCube pads (if you use them), and that nothing
  freezes.

## 2026-10-16 (22) - Claude (instance 1): track A3 - the disc and the IOS client without IPC hardware

- **Disc reads are native** (`runtime/rt_dvd.c`): DVDReadAbsAsyncPrio (fn_801CECC0), DVDReadPrio
  and DVDCancel copy straight from the disc image; the command block's callback runs "from an
  interrupt" through a new native event queue (`rt_post_callback` in `rt_core.c`: guest callbacks
  delivered as an external-interrupt-like frame, no hardware register involved).
- **The IOS client is native** (`runtime/rt_ios.c`): IOS_Open/Close/Read/Write/Seek/Ioctl/Ioctlv
  and their Async forms go straight to the device code (DI, FS/NAND, ES, STM, Bluetooth); async
  callbacks through the same event queue. Request blocks live at guest 0x82010000 (128 x 0x40).
  The IPC registers and IPC interrupt are no longer used after IPCCltInit (checked with
  RT_MMIO_INVENTORY); no DI registers either.
- Save states / rollback now cover 0x80000000-0x82100000 (33 MB: + the native GX register
  shadow and IOS request blocks), so old state files don't load (new build anyway).
- Tested headless (deterministic GL run: boot, title, file select, new game cutscene; saves);
  Windows build OK. Not tested: real Wii Remotes over Bluetooth on Windows - please check
  pairing/reconnect still work.

## 2026-10-16 (21) - Claude (instance 1): native port track A started - GX without emulated GX hardware

User: go ahead with docs/NATIVE_ROADMAP.md (instance 1: track A, the platform; instance 2: track
B; online play may be paused).

- **Inventory tool** - `tools/hw_inventory.py` (static: functions that load hardware addresses)
  and `RT_MMIO_INVENTORY=<file>` (runtime, rt_hw.c: every distinct guest function + hardware
  register it touched, written when the game exits). Baseline: GX touched CP/PE/PI/MI;
  OS, VI, DSP/AI, EXI, SI, DI and IPC still do.
- **GX FIFO native** (rt_gx.c "the GX FIFO, native"): `__GXFifoInit` points the GX library's
  register pointers (__cpReg/__peReg/__piReg/__memReg, r13-0x4DEC..) at plain memory
  (0x82000000+), so the library never reaches the emulated CP/PE/PI registers again. Commands
  from the write-gather pipe: linked CPU/GP FIFO -> executed directly (no copy into the guest's
  FIFO ring any more); not linked (display list recording) -> written into the CPU FIFO's buffer.
  Native/wrapped: GXSetCPUFifo, GXSetGPFifo, fn_801C32E0 (__GXSaveFifo: pointers from our
  writer), GXGetGPStatus (idle), fn_801C4B70 (GXAbortFrame), the PE token/finish interrupt
  handlers (acknowledge here). `hw_pi_fifo_*` removed; CP/PE register accesses log
  "unexpected ... (track A1)".
- Verified (Linux, GL): deterministic runs before/after, title + menus: same pictures (the
  frames between differ by a few frames of timing - the virtual clock counted the removed
  register reads); `RT_MMIO_INVENTORY`: no CP/PE/PI/MI access by GX code any more. Windows build
  clean (game\nsmbw.exe updated).
- Still emulated for GX: the write-gather pipe itself (commands are still GX command bytes; the
  GX state functions and nw4r's inline vertex writes produce them) and the token/finish
  interrupts (they go when the OS layer does, A2).

## 2026-10-16 (20) - Claude (instance 2): the boot's controller screen for keyboard players

User: a picture of hands holding a keyboard sideways under a red crossed circle, "do not hold your
keyboard sideways", in the style of the "Hold the Wii Remote sideways" screen. The user supplied
the drawing, then asked for:
- consistent keys;
- the console picture's skin colour and line thickness;
- hands as big as the console's, then 15% smaller twice;
- a 20% larger sign with a thinner line, allowed outside the picture box;
- then "implement it into the game, use the correct font and all".

- `runtime/rt_bootscreen.c` (new; added to `build.py` RUNTIME), docs/BOOT_SCREEN.md:
  - When player 1 is on the keyboard, the boot's controller-information layout (`N_contInfo_00`)
    shows `ui/graphics/boot/keyboard_sideways.png` instead of the remote picture. It goes into
    `P_yoko_00`'s texture as RGB5A3, and the pane is resized to the box's inside width (292
    units) divided by its 0.7 scale.
  - Its text boxes (`T_contInfo_00` / `_01`) say "Do not hold your\nkeyboard sideways." in the game's
    font.
  - The picture is 200 units tall against the box's 172, and the pane draws after the box, so the
    red sign shows over the box's frame.
  - Hooks: `boot_layout_calc` / `boot_layout_draw`, from `rt_menu.c`'s layout hooks.
  - Testing: `RT_BOOT_KEYBOARD=0/1`, `RT_BOOT_DEBUG=1`.
- `rt_gamesetup.c`: `gs_ui_mem_borrow()` lends the game-picture region (0x81870000, 576 KB) to
  the boot screen (456 KB). The first game portrait takes it back (`boot_screen_mem_lost`).
- `tools/make_boot_picture.py` (+ `tools/art/keyboard_sideways_source.png`, the user's drawing)
  makes the PNG reproducibly: the keys redrawn, the console's colours, lines grown, the window,
  the sign. Options for size, sign, sign line and line weight. Its output matches the shipped PNG.
- Then the user asked for mechanical (3D) keycaps: `--keys 3d` (default) gives darker sides and a
  lighter top set in, more on the side facing the viewer. The PNG was made again. It stays a
  plain file the game reads at start, so it can still be edited or replaced (docs/BOOT_SCREEN.md).
- **The order** (user: "so hold wii remote, then dont hold keyboard"): the console's screen comes
  first, unchanged.
  - `boot_kb_press()` is called from `rt_menu.c`'s input filter.
  - Skipped in deterministic test runs unless `RT_BOOT_KEYBOARD=1`.
- Found while doing it: `P_yoko_00` has a 0.7 scale. The first try came out at 70%.
- Merged with Claude instance 1's Discord work on the PC (rt_discord.c, rt_menu.c's
  `discord_frame`, build.py, build_linux_clang.sh, rt_core.c, version_header.py), which had changed
  there meanwhile. rt_bootscreen.c was added to both build scripts.

Verified (Linux, GL/llvmpipe):
- The console's screen, 2, the keyboard screen, 2, then the title. The keyboard screen is in the
  game's font. With `RT_BOOT_KEYBOARD=0` the boot is as before.

## 2026-10-16 (19) - Claude (instance 1): Discord Rich Presence

User: implement Discord rich presence. Details: **docs/DISCORD.md**.

- `runtime/rt_discord.c` (new): Discord's local IPC spoken directly (no SDK): Windows named pipe
  `\\.\pipe\discord-ipc-N`, Linux socket (`$XDG_RUNTIME_DIR`, Flatpak, Snap paths). A background
  thread connects (retry every 15 s while Discord isn't running), HANDSHAKE, then SET_ACTIVITY at
  most every 4 s with the newest text; reconnects if Discord restarts. Not in save states.
- What it shows (`discord_frame()`, called at the top of `menu_draw`, looks twice a second):
  title / "Getting ready" (setup scene) / opening / "World N map" (`dScWMap_c::m_WorldNo`
  0x8042A24D) / the level (`dScStage_c::m_instance` 0x8042A1C8, +0x120C world, +0x120D stage:
  "World 1-2", "World 3 - Tower", "Airship", ...); second line Singleplayer / Multiplayer /
  Online, N players; party size from `mPlayerEntry`; time since start; large image `logo`,
  small image = player 1's character id.
- Application ID at build time: `discord_app_id.txt` -> `tools/version_header.py` ->
  `GAME_DISCORD_ID` in out/rt_version.h. **Not set yet** - without it presence is off and the log
  says so. settings.ini `discord_presence` (default 1, local: not taken from an online host).
- build.py / build_linux_clang.sh: + rt_discord. `tools/test_discord_ipc.py`: a fake Discord.

Verified (Linux, rt_discord.c with a stub harness + the fake Discord): handshake with the ID,
title -> World 3 map (1 player) -> World 3 - Tower (3 players, party 3/8) -> 3-2 -> 3-3 all
arrived in order. Windows build clean (exe deployed); not run against a real Discord yet.

## 2026-10-16 (18) - Claude (instance 2): game portraits on Game Select

User: implement `ui/graphics/gameportrait` - "this is where portraits for game selections are
stored" (it holds `nsmbw.png`, a 1000x1407 cover).

`rt_gamesetup.c` (docs/GAME_SELECT.md):
- **The card shows the picture.** Game Select's card shows `ui/graphics/gameportrait/<id>.png`
  (ids in `GAMES[]`, only `nsmbw` for now).
  - The picture is scaled to fit 512 and compressed to GX CMPR by our own DXT1 encoder:
    360x512, 90 KB.
  - It is kept in guest memory at 0x81870000-0x81900000, a free gap after the module's loader
    scratch.
  - The card's gradient pane `P_NumBase_01` gets it as its texture, with white vertex colours.
- **The card takes the picture's shape.** Its panes are narrowed before the matrices are
  computed, so the white border stays 5 units wide. The name ("NSMBW") shows only without a
  picture.
- **The select cursor follows.** `dSelectCursor_c` copies the card's size when it is set on it,
  so the copied width is corrected (both ways).
- **Everything is put back** for File Select. Without a picture the card is the old one.

Verified (Linux, GL/llvmpipe screenshots): title > Singleplayer > Game Select showed the cover
on a narrowed card with the corners around it. 2 went to File Select with three normal cards
and normal corners. 1 came back to Game Select with the cover and fitted corners again. The
fades went through cleanly.

## 2026-10-16 (17) - Claude (instance 2): rollback netcode (0 ms input delay), catching up fixed

User: "the goal was 0ms input latency, 250ms is unplayable", and some players couldn't catch up
with the host. They played the game like a video until they were dropped.

Causes in the lockstep game:
- The automatic delay took the worst of 6 pings, so one 568 ms spike made it 15 fields (250 ms).
- A client that loaded the host's game (9 MB) while the host played on caught up while drawing
  every frame, which was too slow. Then away/back cycles, a resync, and finally the drop.

Rollback (docs/ONLINE.md "Rollback"; lockstep stays as the fallback, `net_rollback = 0`):
- `rt_state.c` `rb_*`: the state of each of the last 48 fields, made of written pages only.
  - MEM1/MEM2/ARAM are watched: Windows `GetWriteWatch` (`MEM_WRITE_WATCH` in `map_fixed`),
    Linux mprotect + SIGSEGV. The locked cache and the runtime's state sections are compared.
    The stacks are copied.
  - Undo lists; going back applies them newest first, then the host fiber jumps into `rb_save`
    of that field.
  - Fields whose buttons are final keep no state (`rb_save(F, keep)`), which makes catching
    up cheap.
  - File reads into guest memory go through `rt_fread_guest`.
- `g_resim`: fields run again silently (no draws/EFB copies/audio/sfx, unpaced).
- `rt_net.c` `rb_field`, plus SPEER/SINPUT/SFRAME handling:
  - Prediction is the last known buttons; a wrong guess means a rollback.
  - The host forwards buttons at once and publishes final fields. It decides for a PC that's
    away (1.5 s), and that PC is back when its buttons are current again.
  - SINPUT resends everything not acked, in up to 4 parts. A waiting client asks for its gap
    (SFREQ).
  - Window: 20 fields. Time sync uses `det_pace_slow`, which moves the pacing's clock.
  - Catching up is silent and unpaced and logs its speed. The host waits for everyone to load.
- Chunk window 96 -> 320: joining again went 0.7 -> 2.5 MB/s at a 150 ms round trip.
- Test hooks (`RT_NET_BLIP_AT` etc.) work in both kinds of game. New: `RT_NET_LOG_USED` (the
  buttons each field ran with).

Bugs found on the way:
- Desync: buttons arriving after a field had decided its own, from `net_update`'s poll in the
  middle of the field, weren't counted as a wrong guess (`f < now` missed `f == now`).
  Found by comparing `RT_NET_LOG_USED` files; fixed with `SS.decided`.
- An away PC never came back: the host kept deciding "no buttons" up to its own field, so the
  PC's buttons were always for fields already decided.
- A 3 s drop both ways: the client waited forever on its gap (the host only resends the last
  16 fields). It now asks for the published fields.
- Time sync never slowed anything (a plain sleep that the pacing made up for).

Verified (Linux, null renderer, both pressing buttons):
- 150 ms and 300 ms round trips: identical, no waiting.
- 3 PCs: identical.
- A client's packets lost for 0.5 s and 3 s, and the network down for 3 s: identical, back.
- Quit + rejoin: caught up at 194 fields/s; identical.
- Lockstep (`net_rollback = 0`) still identical.
- Local `RT_RB_TEST`: 0 differences.

Open: never run on Windows (GetWriteWatch, a real renderer re-running fields). Buttons between
clients go through the host.

## 2026-10-16 (16) - Claude (instance 2): build_windows.bat asks for the version number

User: set the version from build_windows.bat instead of editing VERSION.

## 2026-10-16 (15) - Claude (instance 2): online play at high ping: 60 FPS (direct path, automatic delay)

User: 2 players, 150 ms ping: the game ran at ~20 FPS.

Cause: a client ran a field only once the host had published it (after collecting everyone's
buttons), so its own buttons went to the host and back first. The delay was 3 fields (50 ms)
against a 150 ms round trip: 3 fields per round trip = 20 FPS. Reproduced with a new lag
simulator: 22.9 FPS.

- `rt_net.c`:
  - **Direct path**: SPEER (h->c) carries the host's own buttons every field, each client's
    buttons forwarded to the others the moment the host accepts them, and the field from which
    the host uses the receiver's buttons. A client runs field F as soon as it has everyone's
    buttons (`direct_field`), else the published field. Fields run directly are checked against
    SFRAME; a difference (the host went on without us) -> RESYNC.
  - **Automatic input delay** (`auto_delay`): the worst of each client's last 6 pings; half the
    worst trip (client <-> client counts both halves) + 8 ms, in fields, + 1; 2-15.
    settings.ini `net_input_delay = 0` = automatic (new default; the old default line `= 3` with
    its old help text is rewritten by `settings_migrate_file`). The window title shows the delay.
  - **RESYNC** (c->h) / epoch: the client freezes, the host takes a state at the next field and
    sends the differing pages (the rejoin machinery without leaving); SINPUT carries an epoch so
    buttons from before don't count. A failed state check now does this instead of OUT OF SYNC
    for good (3 in a minute: OUT OF SYNC).
  - Catching up: asks for the next fields ahead of time; fields more than 496 ahead aren't stored
    (they overwrote fields still to come after a long absence - a rejoin at 150 ms never caught up).
  - Host: session PONGs keep the pings fresh. Test hooks: `RT_NET_LAG=ms[:jitter]`,
    `RT_NET_NO_DIRECT=1`, `RT_NET_BLIP_OUT_AT=field:ms`; the held packets drain on close.
- Verified (Linux, two copies, RT_NET_LAG=75 each):
  - before: 22.9 FPS; now: delay 6 (100 ms), 59.9 FPS, ~0 waiting, all fields direct, hashes
    identical (42 checks);
  - jitter 60±30: delay 7, 59.9 FPS, identical;
  - 3 PCs: identical (there both paths arrive about together);
  - forced desync: recovered (0.1 MB), identical afterwards;
  - one-way loss 2.5 s: "field 2013 differs", recovered, identical;
  - quit + rejoin: identical, caught up, direct path.
- Not done: rollback (TODO.md, with measurements).

## 2026-10-15 (11) - Claude (instance 2): crash at start fixed; the update is a zipped build

User: the game crashes instantly; and a script that makes a zipped build to host for the
updater.

## 2026-10-15 (10) - Claude (instance 2): online ports editable; joining through NAT loopback

User: 41790 can't be forwarded (ISP-restricted port?) - make the port editable, an entry for
both the host and the joiner. Then: the joiner shows up in the host's list briefly, then gets
"No answer from the host", while Wireshark shows the host answering.

- `rt_menu.c` Online screen: **Host port** (settings.ini `net_port`; locked while hosting) and
  **Join port** (online.ini `join_port`) rows: Left/Right steps, 2 types digits. The address row
  is the address only (`ip:port` typed or kept from before: the port moves to its row).
- `rt_net.c`: cause of the second problem: a joiner only accepted packets from the exact
  address it typed. Joining the host's public IP from the same network (or the same PC), the
  router delivers the HELLO but the host's answer comes back from its LAN address - dropped,
  so the joiner timed out and the host dropped the player 5 s later. HELLO now carries a nonce
  and WELCOME echoes it; a WELCOME with our nonce from another address makes that the host's
  address. Other foreign packets are logged once.
- Linux test hooks: `RT_MENU_ONLINE=1`, `RT_TYPE="sec:text"`.
- Verified: reproduced (join 127.0.0.2, host answers from 127.0.0.1: "joined", "left (no answer
  for 5 s)", "No answer from the host"); fixed: connected, the online game started and a
  rejoin through 127.0.0.2 loaded (fields identical to the host's: 24 hashes); a normal join
  still works; the port rows (frames checked): host 41790 -> 41792 with Right, join port 41789
  with Left, typed 5000 + Enter -> online.ini.

## 2026-10-15 (8) - Claude (instance 2): title screen: staying in our menus no longer kills the players

User: staying in a title menu for a while, the running characters die and the title restarts.
Cause: the title is a real course and its course timer kept running while our menus (list,
Options, Who's playing?, Online) were up; after ~11 minutes "time up" killed everyone and the
title started over (reproduced headless: `dCourseTimeUp_c` after the list was left open).

- `rt_menu.c`: while our menus hold the title (camera not following), the course timer
  (`dStageTimer_c::m_instance` 0x8042A070, +4 mTimeValue) is held at its value; it runs again
  when the players are back. The parked players (off screen, right) are also held at their
  height, so a pit under them can't kill them either.
- `rt_det.c`: `RT_DET_UNPACED=1` (testing): deterministic runs as fast as they go.
- Verified: list left open for 59,400 frames (16.5 min of game time, unpaced) - no time up, no
  restart (before: time up at ~11 min).

## 2026-10-15 (7) - Claude (instance 2): player profiles, step 1

User: shift player data from the characters to player profiles; begin with profiles. Local for
now (a central user database maybe later); a unique ID per username, used later in multiplayer
saves for lives / coins / power-ups; profiles picked per controller on a new menu before the
online menu; contents: global + per-save stats, a 4-letter username shown only in multiplayer,
a preferred character preselected unless someone else got it first.

- `runtime/rt_profiles.c` (new): profiles.json (profiles + controller -> profile), IDs,
  create / edit, per-slot choice. docs/PROFILES.md.
- `rt_menu.c`: **Who's playing?** after Multiplayer (before Local / Online), a row per
  controller driven by that controller; new profile: username + preferred character.
- `rt_chars.c`: per-slot username / preferred character tables (save state); the character
  select preselects the preferred character when free. `rt_remotes.c`: `remotes_slot_raw`.
- `rt_net.c`: HELLO carries each joining player's username + preferred character; the host
  puts them into its game.
- build.py / build_linux_clang.sh: rt_profiles.
- Verified on Linux (deterministic, keyboard): profile created and remembered, preferred
  character preselected; online start still in sync. Stats are stored but not counted yet.

## 2026-10-15 (6) - Claude (instance 2): online menus, start at the character select, players can drop out and rejoin

User: Start the online game should take everyone to the character select; the host chooses the
game and save file first; no Online on the title list - press 2 > Singleplayer / Multiplayer /
Options, Multiplayer > Local / Online. Also: one player closing their game kicked everyone out -
it should try to reconnect before giving up.

- `rt_menu.c`: two-layer list (Local / Online under Multiplayer); the Online screen's host row
  "Choose the game and save file" continues into the multiplayer setup screens; at the
  character select a panel (players in, "2: Start the online game") starts it. The title's
  "back at the title" reset now waits a second (it fired while the game was still leaving the
  title and turned the multiplayer start into singleplayer). A notice shows why an online game
  ended. `rt_gamesetup.c`: `gs_char_select_ready`. `rt_remotes.c`: `remotes_local_slot`.
- `rt_net.c`: player map from the slots already in the host's game; away players (1.5 s)
  don't stall the others; gone players (BYE) can join again into the running game (a fresh
  state of the game, catch-up through the host's field history, SFREQ); clients wait 30 s for a
  lost host ("reconnecting"); only the host ends the game for everyone. `g_det_fast`: unpaced
  while catching up (`rt_core.c` det_pace). Test hooks RT_NET_QUIT_AT, RT_NET_BLIP_AT,
  RT_NET_ONLINE_SETUP.
- Verified on Linux, two/three copies over 127.0.0.1 (docs/ONLINE.md "Testing"). Windows build
  clean; still not run there.

## 2026-10-15 (5) - Claude (instance 2): save states; the online game starts in place (no restart)

User: Start the online game restarted every copy (the logs showed the restart worked, but it
looked like a crash and put everyone back at the boot screens); asked for no restart: the host's
running game is sent to everyone.

- **Save states** (`runtime/rt_state.c` new, docs/SAVE_STATES.md): fixed addresses for guest
  memory (0x500000000000) and an arena (ARAM + one stack slot per guest thread,
  0x600000000000); our own fibers (asm, SysV + Win64 with TEB stack bounds) replace Windows
  fibers / ucontext; the guest main thread runs on a fiber; guest thread records are a static
  pool; ARAM moved to the arena. State = MEM1 + the mod area up to 0x82000000, MEM2, locked
  cache, ARAM, the state sections (`RT_STATE_FILE` on 18 runtime files, `RT_STATE` /
  `RT_LOCAL` single variables), the fiber stacks. `rt_snap_take` / `rt_snap_load`.
  rt_ios: FILE*s are per process (reopened by open id). rt_remotes: GC port timing + menu
  buttons in the state. rt_det: hash covers 32 MB of MEM1 now (the mod area).
- Builds: the runtime needs clang (`#pragma clang section`); build.py links at a fixed base
  without ASLR, `-fno-stack-protector`, adds rt_state; the Linux test build uses clang for the
  runtime, `-fno-stack-protector -fcf-protection=none`, non-PIE.
- **Online game in place** (`rt_net.c` rewritten from "online game" down, docs/ONLINE.md):
  files -> READY -> the host takes S0 at a field (`rt_det_enable` first) -> SNAP -> each
  client freezes, keeps a state of its own game, fetches S0's page hashes, asks for the pages
  that differ (WANT), fetches them (PAGES, LZ-compressed), checks every page and loads S0.
  No restart, no session.ini / NSMBW_ONLINE any more. Ending: everyone loads their own game's
  state back. Window title shows loading progress.
- `rt_core.c`: `rt_det_enable` (virtual clock from now on, no jump), `rt_settings_reload`,
  `det_pace_reset`; RT_POLL_LOG / RT_DEC_LOG debug logs. `rt_det.c`: `RT_SNAP_TEST`,
  `RT_SNAP_SAVE`, `RT_SNAP_LOAD`; calls `net_snap_point`.
- Verified on Linux: in-process state replay identical for 1000 fields; a state written by one
  copy and loaded by another identical for 1758 fields; online start in place over 127.0.0.1
  (client needed 0.2 MB of 117 MB), both games identical for 4,198 fields; leaving brings both
  back to their own games. Windows build clean (sections rtd / rtb / rtl present, base
  0x140000000, no dynamic base) - not run on Windows yet: the fibers / TEB handling there are
  new and untested.

## 2026-10-15 (4) - Claude (instance 2): online game - one session folder per copy

User: the game "crashes" on Start the online game. Their log: host and client were two copies
in the same game folder (join = localhost). Both wrote `online/session.ini`; the host's copy was
written last, so both copies restarted as the host - the second one couldn't open the port
("the host's port is in use"), ended the session and restarted normally, while the first sat
waiting for a player that never came (no new frames: looks frozen). Both copies also wrote the
same nsmbw_log.txt, which hid what happened.

- `rt_net.c`: sessions live in `online/<name>/` (`host`, `p1`, ...), chosen by
  `NSMBW_ONLINE=<name>` that the restart puts in the new copy's environment (`_putenv_s` /
  `setenv`); a normal start is never in a session (a stale session.ini can't hijack it). Why a
  session ended shows on the Online screen after the restart (`online/last_message.txt`).
  `rt_session_dir()`; `rt_core.c` reads the session's settings.ini from there.
- `rt_plat_win.c`: a session's log is `online/<name>/nsmbw_log.txt`; `plat_title_note`: the
  window title says "Online (host)" / "Online" / "Online: waiting for the other players (N s)" /
  "Online: OUT OF SYNC" (Linux: logged).
- Verified: two copies in one folder (Linux, `localhost`): lobby -> both restart into their own
  session -> identical over 2102 fields. Windows build clean. No real crash was found in the
  log (the copy that would have shown one had its log overwritten); if it still crashes, the
  session's own log now keeps it.

## 2026-10-15 (3) - Claude (instance 2): deterministic mode; online game (lockstep)

User: go with rollback; first the lockstep session.

- **Deterministic mode** (`rt_det.c` new, `rt_core.c`, `rt_hw.c`, `rt_gxrender.c`): virtual
  clock for everything the game can see (`rt_emu_ns`), inputs latched per video field, a
  state hash without the renderer's writes; testing env vars in `rt_det.c` / docs/ONLINE.md.
  Verified identical runs (null, ~4000 fields, with random host delays) and GL vs GL; null vs GL
  drifts (TODO).
- **Online game** (`rt_net.c`): host offers (session id, delay, clock, player map, files),
  clients download + verify, READY / GO, everyone restarts into `online/session.ini`. In the
  session: lockstep through the host (SINPUT / SFRAME, input delay `net_input_delay` = 3),
  SHASH every 120 fields + OUT OF SYNC, 10 s timeout / BYE ends it (restart). Details in
  docs/ONLINE.md.
- `rt_nand_root()` (`rt_ios.c`, `rt_mod.c`, `rt_core.c`): the session plays on
  `<game>/online/nand`. `rt_core.c` settings: the host's in a session, except display / sound /
  network keys (`setting_is_local`).
- `rt_remotes.c`: in a session the game's players are the session's (emulated remotes / GC
  ports with the agreed buttons); local remotes are pumped for their buttons + shake;
  `remotes_local_buttons(0)` falls back to the keyboard when nothing is set up.
- `rt_menu.c`: Online screen gets **Start the online game** (host) and, in a session, only
  **Leave the online game**. `rt_plat_win.c`: closing the window sends BYE (`net_shutdown`).
- `build.py` / `build_linux_clang.sh`: `rt_det`. `rt.h`: `plat_idle_wait` declared.
- Verified on Linux with two instances over 127.0.0.1 (docs/ONLINE.md "Testing"). Windows
  build clean. Not yet tried on two real PCs.

## 2026-10-15 (2) - Claude (instance 2): online play, phase 1 (connection)

User: begin online multiplayer - direct IP, the whole session, host-authoritative with
client-side prediction / reconciliation / snapshot interpolation (asked mid-way whether there's
a more efficient way to minimise input lag and visual errors: answered - rollback; pending the
user's choice before phase 2).

- `runtime/rt_net.c` (new): UDP sockets (Winsock / BSD, non-blocking, polled from
  remotes_update), HELLO / WELCOME / REJECT / INPUT (8 frames redundant) / STATE / PING / PONG /
  BYE, jitter-buffered input playback on the host, timeouts. `build.py` links ws2_32.
- `rt_remotes.c`: slot kind A_NET (online player): buttons from rt_net, counts as in use
  (emulated remote / GC port), can't be reassigned in Controls; `remotes_local_players` /
  `remotes_local_buttons` (what a client sends); `remotes_slot_emulated` replaces the keyboard
  test in `rt_wiimote.c`.
- `rt_menu.c`: title list gets **Online** (Singleplayer / Multiplayer / Online / Options); Online
  screen (host / join with a typed address / leave, status, players + ping). `rt_plat_win.c`:
  WM_CHAR queue (`plat_text_char`).
- Docs: `docs/ONLINE.md`. Verified: loopback host + client (details there). Windows build clean.

## 2026-10-15 - Claude (instance 2): Wii Remote slots by connection; SMB1 Mario's abilities, goal pole, vines, sheets, sounds

User: forget the remotes' positions (keep their IDs; a connecting remote takes the next free
slot). SMB1 Mario: remove sliding on slopes, crouching while small, carrying, riding Yoshi (+ a
Yoshi turned into SMB1 Mario); goal pole (animation, offset, drawn over the pole, SMB1 slide
speed and logic, walk to the castle and vanish, past the other players' poses); vines (left /
right only, broken sprites); stray pixels in the swim loop; no particles (water, map); big
Mario sheet; sound effects (ui/retro/mario/sfx) only for SMB1 Mario's actions.

- **Remotes** (`rt_remotes.c`): assignments are for the session; a remote that connects takes
  the lowest slot without the keyboard or another remote and frees it when it disconnects.
  `wiimotes.ini` keeps `keyboard = N` and `known = <address>` (older `slotN = ...` files are
  converted). Controls' Left/Right still moves things for the session; a remote set to None sits
  out until it disconnects. Verified headless (fake remotes).
- **SMB1 Mario** (`rt_retro.c`, details in `docs/RETRO_MARIO.md` items 7-12): changeState
  refusals (Slip, small Crouch/SitJump, LiftUp, RideYoshi), spinLiftUp and Yoshi's ride-on say
  no, Yoshi models never retro; effects dropped during its update and its map smoke; goal pole
  script from the disassembly; vines held left/right of the vine; sheet frames in their own
  texture cells (no neighbour slivers; empty boxes missing); super.png for big forms; 4 swim
  pictures x kick.
- **Sounds** (`rt_sfx.c`, new): WAV loader/resampler and a mixer in the audio DMA path
  (`rt_hw.c`); hooks on detail_StartSound / detail_HoldSound / startMissBGM. `build.py` now also
  deploys `.wav` files from `ui/`.
- Verified headless (Linux): crouch refused while small; jump / stomp / swim / coin / bump /
  death sounds and the NSMBW player sounds silenced (RT_SE_LOG / RT_SFX_LOG); the goal (World
  1-1 from its midway pipe): slides 1 px/frame, waits, swings, walks to the castle (x 6944) and
  vanishes - frames dumped and looked at (drawn over the pole); sheet cells dumped (swim row
  clean, big sheet's empty boxes skipped); swimming in 4-2 makes no effects. Windows build clean.
  Not verified: vines, Yoshi, carrying, map smoke with a retro map player.
- **Open: underwater bubbles** - the bubbles near SMB1 Mario after a swim stroke remain. They are
  not effects (they stay with `RT_NO_EFFECTS=1`, which drops every effect, incl. EGG::Effect::create)
  and not made by the player's own update; probably the water (AC_BG_WATER / dWaterEntryMng_c).

## 2026-10-14 (later still, 6) - Claude (instance 2): Wii Remotes switch off when the game closes

User: closing the game should cut the remotes' Bluetooth link and turn them off.

- `rt_plat_win.c` `wm_shutdown()`: on window close (before `ExitProcess`) and after a crash
  (once the crash box is closed), every Wii Remote's link is dropped with
  `DeviceIoControl(radio, IOCTL_BTH_DISCONNECT_DEVICE 0x41000C, &address, 8)` (no public API;
  DS4Windows turns its controllers off this way). A remote powers itself off when its link
  goes; it stays paired and any button reconnects it next time. Remotes: the ones we have open
  plus any other connected "Nintendo RVL-CNT-01" Windows lists, on every radio. Log:
  `[wm] closing: Wii Remote ... off -> ok/failed`. Not on Options' restart (the new copy keeps
  them). Windows build clean; not testable here.

## 2026-10-14 (later still, 5) - Claude (instance 2): pairing failed with error 1244

User: pairing now runs but always says "failed". Log: SYNC PIN -> 1244 (ERROR_NOT_AUTHENTICATED),
then the 1+2 PIN -> 1244, for two different remotes. The PC's Bluetooth address is
E8:48:B8:C8:20:00, so the SYNC PIN (address reversed) is 00 20 C8 B8 48 E8 - it **starts with a
0 byte**. `BluetoothAuthenticateDevice` takes the PIN as a WCHAR string, which ends at that 0,
so Windows gets an empty PIN. (The 1+2 PIN is simply the wrong one for a remote in SYNC mode.)

- `rt_plat_win.c`: `pair_sync()` - PIN without a 0 byte: Dolphin's text call first; otherwise
  (or if that fails) `BluetoothAuthenticateDeviceEx` with a `BluetoothRegisterForAuthenticationEx`
  callback that answers with the 6 bytes as binary (`BLUETOOTH_PIN_INFO`, length 6). That call runs
  on its own thread with a 20 s limit (an earlier version of it hung) and logs whether Windows
  asked for the PIN. The 1+2 PIN is no longer tried after SYNC (Dolphin: the wrong method makes
  Windows drop the remote). As Dolphin does, the HID service is switched on even if pairing
  failed, so the remote still works this session ("Connected ... for this session only").
- Windows build clean. Not testable here; the log lines `[wm] pairing:` show each step.

## 2026-10-14 (later still, 4) - Claude (instance 2): crash at boot (Wii Remote lock)

User's log: crash right after "[remotes] player slot ..." - access violation writing 0x24 inside
ntdll. `remotes_update` now asks `plat_wm_pair_last` (new, last entry) before anything else
on the platform side, and that entered `wm_lock` before `hid_load()` had initialised it (every
other `plat_wm_*` call loads first). Fix: `plat_wm_pair_last` calls `hid_load()` first.
Windows build clean.

## 2026-10-14 (later still, 3) - Claude (instance 2): Wii Remotes - pairing fix, fixed player slots

User: after "Remove device" in Windows, the game found the remote and said "Pairing..." but it
never paired. Wanted: remotes mapped to fixed player slots (only recognised there), a way to
move a remote to another slot, and to switch a slot between keyboard and remote so keyboard +
1-7 remotes works. Details: **`docs/WIIMOTES.md`**.

- **Pairing** (`rt_plat_win.c`): the user's log stopped at "Pairing Wii Remote ..." -
  `BluetoothAuthenticateDeviceEx` with the `BluetoothRegisterForAuthenticationEx` callback never
  returned. Now exactly Dolphin's way: `BluetoothAuthenticateDevice(NULL, radio, &info, pin, 6)`
  with the 6 PIN bytes one per WCHAR (SYNC: PC address reversed; then 1+2: the remote's own),
  then `BluetoothEnumerateInstalledServices` and `BluetoothSetServiceState(HID)`. Before
  looking, remembered remotes that are neither connected nor authenticated are removed (Windows
  can't use them). Inquiry `cTimeoutMultiplier` 2. **Not tested on hardware** (none here).
- **Player slots** (`rt_remotes.c` rewritten): each slot holds the keyboard, a remote (by
  address) or nothing - `wiimotes.ini`: `slotN = keyboard | <address> | none`, plus
  `known = <address>` for remotes with no slot now. A remote plays only in its own slot; a
  connected remote with no slot is not used (no lights; the Controls screen says so). A remote
  just paired from Controls takes the first free slot (`plat_wm_pair_last`). The keyboard is in
  exactly one slot (slot 1 by default / for old ini files); it can't be set to none, only moved.
  While slot 1 has nothing connected, the keyboard drives player 1 too (the game's own menus
  listen to player 1). Our menus read player 1's device + the keyboard; the game gets each
  slot's own buttons (`remotes_game_buttons`; `rt_wiimote.c` uses it for real and emulated
  remotes; GC ports 5-8 take the keyboard too). Emulated remote 1-3 connects while the keyboard
  is in its slot.
- **Controls screen** (`rt_menu.c`): rows "Player N | lights | < Keyboard / Wii Remote addr /
  None > | Connected / Not connected"; Left/Right cycles a slot through None, Keyboard and every
  known remote (sorted by address, so the order doesn't change as they move) - taking one from
  another slot swaps the two; replacing the keyboard moves it to the first empty slot. 2 =
  Forget on a remote's slot. Line for connected remotes without a slot.
- Verified headless (fake remotes): defaults (keyboard slot 1, remotes unassigned, no lights);
  a "paired" remote (`RT_FAKE_WM_PAIRED`) takes slot 2; keyboard in slot 3 with remotes in 1, 2,
  5, 6 -> players CHAN_0, CHAN_1, CHAN_2 (keyboard), CHAN_GC_0, CHAN_GC_1; keyboard presses go
  to slot 2 only (`RT_BTN_TRACE`), the title's "2" still reaches player 1; cycling/swapping in
  the Controls screen (dump checked). Windows build clean.
- New test switches: `RT_FAKE_WM_PAIRED="frame:remote,..."`, `RT_BTN_TRACE=1`.

## 2026-10-14 (later still, 2) - Claude (instance 2): Wii Remotes - pairing for good, up to 8

User: real remotes paired in Windows had to be paired again every session. Wanted: a pairing
dialog in the game, pairing once (the remote recognises the game after a reboot and reconnects
at once), and 8 remotes; lights for players 5-8 as combinations (my pick: 1100 0110 0011 1001).
Full description: **`docs/WIIMOTES.md`**.

- **Pairing** (`rt_plat_win.c`, Windows Bluetooth API from bthprops.cpl at runtime): Options >
  Controls > "Pair Wii Remotes" looks for remotes in pairing mode; SYNC button -> PIN = the PC's
  address reversed (binary, via `BluetoothRegisterForAuthenticationEx` callback), so the remote
  stores the PC and reconnects by itself with any button; 1+2 -> guest pairing (remote's own
  address), session only. Stale pairings are removed first; the HID service is switched on.
- **8 remotes on Windows**: HID scanner every 2 s, per-device reader/writer threads, address from
  the HID serial string. New platform API `plat_wm_*` (rt.h) replaces `plat_wiimote_*`.
- **`rt_remotes.c` (new)**: 8 slots, remembered by address in `wiimotes.ini`; slots 1-4 = the
  game's Wii Remotes, 5-8 = GameCube ports; player lights (LED reports to remotes 1-4 get them
  put in); GC translation of buttons + accelerometer shake.
- **`rt_wiimote.c` rewritten for 4 remotes** (handles 0x100-0x103, per-remote L2CAP/HID state and
  passthrough). Remote 0 always (keyboard); 1-3 only while a real remote is in their slot, then
  disconnect (HCI Disconnection Complete, reason 0x13) when it leaves. They connect one at a time
  in slot order (the module numbers players in the order their controllers appear).
- **SYSCONF BT.DINF**: 4 registered + active remotes (patched at boot by `rt_ios.c`; `make_nand.py`).
- **`rt_si.c` (new)**: the serial interface with 4 GameCube controller ports (type, origin, poll,
  per-field polling, interrupts). `hle_SITransfer`: a port's first transfer counted the delay from
  time 0, but the system time is negative early here (0x800030D8 = -1) -> ~70 s wait; fixed.
  The module's GC mapping was measured (docs). GC ports appear after the Wii Remotes, in order.
- `rt_menu.c`: Controls screen redone: 8 player rows (lights, Connected / Not connected,
  address), Pair / Stop Pairing with the pairing status, 2 on a row = Forget (confirm), keyboard
  keys in one line. `menu_owns_input()`: players 2-8 get no buttons while our menus / the title
  are up.
- Test switches: `RT_FAKE_WM`, `RT_FAKE_WM_SCRIPT`, `RT_FAKE_WM_GONE`, `RT_GC_TEST`,
  `RT_CONTROLS_AT` (docs).

Verified headless (fake remotes): 8 remotes -> players 1-8 in slot order, lights right, leaving
remotes shut down; multiplayer select: players 2, 5, 6 join and choose; singleplayer unchanged;
Controls screen screenshot. **Not verified: real Bluetooth pairing / real remotes (no hardware
here)** - the user's test decides; logs: `[wm] pairing: ...`, `[wm] Wii Remote ... connected`,
`[remotes] ... -> slot n`.

---

## 2026-10-14 (later still) - Claude (instance 2): singleplayer character select - taking a choice back

User: once a character was chosen, the player couldn't drop out: a Back button appeared next to
Start Game and it went to the previous menu. Wanted: no Back button, the "Back 1" label instead,
Start Game centred and only there once a character is chosen; 1 after choosing takes the
character back, 1 again goes to the previous menu. Multiplayer is unchanged (Start Game / Back).

`runtime/rt_gamesetup.c` (singleplayer, setup scene only):
- `hle_mod_fn_2_343F0` (new, dNumberOfPeopleChange_c::executeState_ButtonSelect): the cursor
  stays on Start Game (left/right masked for the module's code). 1 (`dGameCom::chkCancelButton`)
  takes the choice back: the button animations (groups 2-7: inYesNoButtons yes/no/guide,
  onYesNoButtons) are reset to their first frame (`resetAnim`, 0x800C93D0), what the button
  phase hid comes back (indicator panes +0x21C/+0x220, 2D players +0x266, np +0x688 -
  remembered when NowEntrantRecruit hands over), the cards' exit flags clear, the card does
  what 1 on a decided card does (PlayerDisp: back SE, enter count - 1, state PlayerExitWait
  0x80990D80) and the select goes back to NowEntrantRecruit (0x809945B0). The next 1 there is
  the existing "back to File Select".
- `hle_fn_2_2DF0` (new, rel dCharacterChangeSelectBase_c::executeState_SelectStartWait - the
  "Join" wait after a drop): that card comes straight back (ButtonExitAnimeEndWait 0x80990AC0,
  what 2 starts there).
- `rt_chars.c` `chars_keep_choice(slot)`: readyContents (wrapped) puts the card back on the
  character that was taken back (the module's readyContents resets the cursor to the slot's
  default, Mario).
- Layout (`gs_layout_calc` / `gs_layout_draw`): P_noBase_00 hidden; P_yesBase_00 moved to x 0
  (centre) and hidden until the character is chosen; N_back ("Back 1") kept visible during the
  button phase - the guide group's inYesNoButtons animation squashes it (scale y 0), so its scale
  / alpha are set before CalculateMtx.
- Test switch: `RT_SELECT_SCRIPT` takes `1` (button 1).

Verified (GL, headless): choose Luigi -> Start Game alone in the middle, "Back 1" shown -> 1:
the figure leaves, the card comes back on Luigi, no Start Game -> choose again -> 1 -> 1: File
Select. The card passes briefly through the module's "Drop" / "Join" indicator while it returns.
**game\nsmbw.exe not replaced**: too big for the bridge (~59 MB, 30 MB limit) and the PC shell
can't mount the folder - the user rebuilds.

---

## 2026-10-14 (late night) - Claude (instance 2): Retro Mario - no 3D model anywhere

User: "in a lot of areas he uses the regular mario model, this should never happen - all instances
of the NSMBW mario model should be replaced with the plane of mario's graphic". Rules: world map -
the plane faces only left or right, keeping the last left/right while moving up or down; character
select - left or right by the player's input, no spinning like the 3D models. This time it could not
be: the bridge moves files up to 30 MB (nsmbw.exe is ~59 MB) and the PC shell couldn't mount the
folder to unpack a zip there - sources were deployed, the user rebuilds (`.xfer\nsmbw_exe.zip` holds
the built exe zipped, as a fallback).

- Levels already drew the sprite (dAcPy_c::draw). Everything else - the world map player, the
  character select figure, anything else - draws player models through `dPyMdlMng_c::draw`,
  now hooked (`draw__11dPyMdlMng_cFv`; `__dt__11dPyMdlMng_cFv` drops the per-model draw proc
  with the model). Survey (who draws models): levels `fn_80145A60` (player number in model
  +0x150, scene type +0x180 = 0); select figures `fn_2_157E30` / `DoSpecialDrawing1` (scene 2,
  +0x150 = player type); world map `fn_2_195320` (scene 1, +0x150 = player type).
- A retro model: the slot whose `mPlayerType` is that type plays SMB1. It is drawn as the sprite
  quad, built in view space (always faces the camera), at the model matrix's position, as big
  as the model (matrix scale / the model's level scale at 0x80370DA8). Form from
  `mPlayerMode[type]`. Picture: walk cycle when it moves, jump when it rises/falls, else stand.
- Facing: select - `chars_select_facing(slot)` (rt_chars.c: the last left/right the slot pressed,
  polled while the figure shows, plus SelectWait's card moves); elsewhere - the model's forward
  in view space (|x| > 0.35 switches, else kept: up/down keeps the last left/right).
- rt_retro.c: the quad drawing is now `sprite_draw()` (shared by the level and model procs).

Verified (GL, headless): select -> Retro Mario -> the figure that jumps onto the card is the
sprite, flips with left/right; world map: the sprite stands on the 1-1 node, turns left/right with
the presses (the new save has no open path, so no walk along a path was seen); 1-1: sprite as
before. Not changed: the 2D head icons (HUD "x05", course-in, file select) are still NSMBW's.

---

## 2026-10-14 (night) - Claude (instance 2): select cards - original slide back, real cause fixed

User: the portraits were "super messed up" after the last two builds; they want the card's
original behaviour (the slide between characters), only rendered correctly - not changed.

- **Reverted** the "one portrait at a time" change of the evening entry: dispNextConPicture
  (`rt_chars.c`, `mod_fn_2_5AB0`) is the first per-side version again (each face shows its own
  character's picture, nothing hidden), and the face pinning (`chars_layout_calc`, called from
  `rt_menu.c`) is gone.
- **The real cause**: the card is clipped by the game - the select base computes the contents
  layout's m2d clip from the base layout's `N_scissorArea_00` (original rel fn_2_2170 ->
  fn_2_2810 -> fn_800C9680, rect at contents+0x100..+0x110) and fn_80007010 sets it with
  GXSetScissor. `rt_aspect.c` hle_GXSetScissor widened *every* m2d clip (caller 0x80007198) to the
  whole screen in 4:3 mode (the default), meant for the letterbox bands of the world map HUD /
  prompts - so the faces sliding past the card showed beside it. Now only a clip that spans the
  picture's width (x 0, w >= 600) is widened; the card's (e.g. 262,153 116x126) is kept.
  In 16:9 mode the clip always worked.
- `RT_DUMP_FROM=n` (Linux test build): first frame `RT_DUMP_EVERY` dumps.

Verified (GL, llvmpipe, 4:3, `RT_SELECT_SCRIPT`, dumps every 2 frames): Mario -> Luigi -> Ala Gold
-> back, the faces slide inside the card window, nothing beside it; custom portraits slide the
same way (Buckenberry -> Toadette -> Toadsworth -> Daisy -> Rosalina -> Goomba). The world map's
letterbox clip (0,63 640x330) is still widened in 4:3 (`RT_VPLOG=1` logs every m2d clip as the
game asked for it: "m2d clip (4:3, as asked)"). After deciding, the card's clip shrinks to
nothing with its animation (the game's own; the old hack had hidden that too).

---

## 2026-10-14 (evening) - Claude (instance 2): mod models + portraits, one portrait at a time, retro fixes, singleplayer state

User feedback on the previous build, all handled:

- **Character select showed two portraits** (the card's and the next one beside it). The card
  has two faces - side 1 slides the next character in during a move - and the layout has no
  mask, so whatever is beside the card shows. `rt_chars.c` dispNextConPicture: only one face
  is visible (the incoming one while moving, else the card's).
- **Models from the mods in game\mod** (zips, as downloaded): new `tools/import_char_mods.py`
  (build.py runs it when a zip there is newer than `game\mod\characters\.imported`; needs
  Pillow for the portraits - build_windows.bat installs it) extracts the brres files to
  `game\mod\characters\` and portraits to `ui\characters\`. New `runtime/rt_charmdl.c` loads
  them into guest memory (0x81C00000+, ResFile::Init + Bind like the game's loader) and hooks
  dPyMdlMng_c::construct (`mod_fn_800D6D10`: Purple Toadette's body becomes a Toad-type model),
  dPlayerMdl_c::loadResources (`fn_800D32F0`: the model / P_rcha / anim ResFiles are pointed at
  ours) and dKinopioMdl_c::setColorType (`mod_fn_800BCEE0`: texture frames). Result:
  Toadsworth = Black Toad body with the Toad addon's textures; Daisy = Orange Toad body,
  Rosalina = Purple Toadette body, both the Rosalina/Daisy mod's model with its own animations
  (its P_rcha has dress/skirt tracks but no CapPosition - Mario keeps the disc's). Roster bodies
  changed accordingly (rt_chars.c). Not covered: world-map figures, voices, HUD icons, the mods'
  Kamek code. Goomba's model needs a 9th body.
- **Portraits from the mods**: Daisy, Rosalina (that mod's select portraits), Goomba (the Goomba
  mod's), Toadette and Toadsworth (no portraits exist anywhere: their HUD icons, scaled).
- **Retro Mario**: jitter - SMB1's whole-pixel steps (1, 2, 1, 2...) judder against NSMBW's
  camera; the player now moves by the SMB1 speeds (x / 16; y + fraction / 256), same distance
  on average. Slopes / tilting floors - the old "push down 2 + |dx| every frame" clipped into
  them; on the ground NSMBW's own step now moves the player at the SMB1 speed (it follows slopes
  and moving floors like the other characters). Particles - the six dEf::createPlayerEffect
  functions do nothing for a retro player. New test switch `RT_RETRO_STAR=1` (invincible).
- **Singleplayer lives / power-up follow the save file, not the character** (multiplayer: per
  character). The save keeps them in Mario's slot (type 0); picking a character in singleplayer
  copies them to its body (initDecidedCharacter), saving copies them back (prepareSave hook,
  `mod_fn_800E1690`).

Verified headless with screenshots: one portrait while walking the cards; Toadsworth, Daisy and
Rosalina on the select (3D figure) and Rosalina in 1-1 with animations; Retro Mario running and
jumping across 1-1's slopes with smooth positions (log), no dust.

---

## 2026-10-14 (later) - Claude (instance 2): character select with the 12-character roster

User: more than 8 characters regardless of player count (12 now, more later); keep NSMBW's
cards in the select (left/right walks the list); title screen shows the first five; the extra
characters had no portraits. Details: `docs/CHARACTERS.md`.

- `runtime/rt_chars.c` (new): the roster (id, name, body = one of the 8 player types, style),
  the character each player slot picked (`chars_of_player`, `chars_is_smb1`), and the character
  select: SelectWait / calcContentsIcon / isCharacterLocked / initOption / initDecidedCharacter /
  readyContents / dispNextConPicture native or wrapped (`hle_funcs.txt`), the arrows' range
  mapped. `mOption` now runs 4 .. -7 (character = 4 - mOption); the card's icon value is
  `100 + 2 * character + taken`.
- Portraits: `ui/characters/<id>/portrait.png`, swapped into the card's Mario picture pane
  through its TexMap (material + 0x6C, pointer at material + 0x40 - found by dumping, see
  `RT_CHARDUMP=1`). Placeholders with the name: `tools/make_char_portraits.py` (never
  overwrites a painted one). Textures at 0x81A00000+; `rt_gxrender.c` texture range up to
  0x82000000.
- Bodies: only 8 types exist, so Goomba and the retro characters borrow a free one (retro
  prefers Mario's); a character is "taken" if another decided player has it or its body.
- Retro Mario (SMB1) is chosen in the select; the temporary Options row is gone (`retro_mario
  = 1` in settings.ini still forces it for every Mario - testing). `rt_retro.c` asks
  `chars_is_smb1(player)`.
- Title screen: `chars_title_players()` (from rt_title.c's resWaitProc2 wrapper) - entries for
  the first five characters only.
- build.py / build_linux_clang.sh: + rt_chars (build.py's deploy copies `ui/` with
  subfolders, so `ui/characters/` goes to game\ui too).

Verified headless with screenshots: cards walk Mario -> ... -> Retro Mario (SMB1) with the
layout's pictures for the first four and the placeholders after; arrows hide at both ends;
picking Retro Mario (SMB1) gives an SMB1-moving sprite Mario in 1-1 with retro_mario = 0;
title shows Mario, Luigi, the two Toads and Toadette.

Open: per-character lives/power-ups, more than 8 types, save format v2, models; the retro
character's card shows Mario's 3D figure after deciding.

---

## 2026-10-14 - Claude (instance 2): Retro Mario (SMB1) playable; character list planned

**Retro Mario (SMB1) works in the game.** Turn on **Options > Mario: SMB1 (retro)** (setting
`retro_mario`, applied at once): every Mario is then an NSMBW player that moves with the SMB1
physics and is drawn with the user's sprite sheet. Details, hooks and test switches:
`docs/RETRO_MARIO.md`. Files:
- `runtime/rt_retro.c` (new): the glue. Hooks the player's speed/position step
  (`fn_80056E40`), executeMain (`fn_801438A0`, collision fed back), setJump (`dAcPy_vf3FC`,
  stomps/springs), draw (`fn_80145A60`, sprite instead of model); returns "no" from the wall
  slide start (`fn_801285D0`), ground pound (`fn_801266B0`) and spin jump
  (`fn_8005E780`, except with the propeller suit).
- `runtime/smb1_physics.c/.h`: + `smb1_graphics()` (PlayerGfxHandler/AnimationControl: the
  picture per frame, incl. swim kick feet), FrameCounter/PlayerAnimTimer. Tests added to
  `tools/test_smb1_physics.c` (all pass).
- `runtime/rt_core.c` + `rt.h`: `rt_register_native(addr, fn)` - give a native function a
  guest address, so guest code can call it through a vtable (used for the sprite's draw
  proc); setting `retro_mario`.
- `runtime/rt_gxrender.c`: texture address range up to 0x81A00000 (the sprite sheets live at
  0x81900000, after the module).
- `runtime/rt_menu.c`: Options row "Mario: NSMBW / SMB1 (retro)" (window a bit taller).
- `runtime/rt_plat_linux.c`: `RT_RETRO_SCRIPT` buttons reach the game (testing).
- `ui/retro/mario/`: the user's painted `small.png` + frame positions measured from it in
  `frames.json` (row 2 holds 8 swim frames: 3 SMB1 swim pictures with and without kicking
  feet + 2 spare, then climb 1-2). `tools/make_retro_templates.py`: 8 swim frames; keeps the
  entry of a painted sheet; refreshes sheets that are still only white boxes.
- build.py / build_linux_clang.sh: + rt_retro.

Verified headless (Linux build, World 1-1, screenshots): walks, runs, jumps with the SMB1
numbers (log: x speed up to 0x28, jump arc), lands on the ground, drawn 1 tile wide with the
user's pictures, dies from walking into a Goomba (NSMBW's damage works on it).

**Character list** (user, 2026-10-13): more than 8 characters regardless of player count - 12
now, more later; first five on the title screen. Plan in `docs/CHARACTERS.md`, roster and
steps in `TODO.md`. Not started in code yet. The missing portraits for characters 5-8 in the
character select are not a port bug: the module has no portrait art for them (see
CHARACTERS.md).

Note for the other instance: the cloud workspace of this session was reset once mid-work;
everything above was rebuilt from the session log and is on the user's PC now.

---

## 2026-10-13 (retro) - Claude (instance 2): title button fix; Retro Mario started

**Title bug** (user): any button but 2 started singleplayer at once. The game's title takes
any button as "start" and our menu only caught 2. Now on the title (`T_IDLE`, and while the
title is loading) the game gets no buttons except HOME, and 2 or A open our list
(`rt_menu.c`).

**Retro Mario** - plan, decisions and known engine fields: `docs/RETRO_MARIO.md`; progress in
`TODO.md`. Done so far:
- `runtime/smb1_physics.c/.h`: SMB1's player movement, translated routine by routine from the
  disassembly the user put in `../SMB1Disassembly/SMBDIS.ASM` (original variable names,
  8-bit arithmetic, tables, quirks such as the shared X move-force byte). Engine-agnostic: the
  host feeds buttons and collision results. Compiled into the game, not used yet.
- `tools/test_smb1_physics.c`: walk/run top speed 1.5/2.5 px per frame, standing jump 66 px,
  running jump 83 px, terminal fall 4, no air friction, skid - all pass.
- Sprite sheet templates for the user to draw on: `ui/retro/mario/{small,super,fire,ice,
  propeller,penguin,mini}.png` + `frames.json` + `guide/` (`tools/make_retro_templates.py`;
  never overwrites a sheet). build.py now copies `ui/` with subfolders (not `guide/`) and keeps
  a copy in game\ui that is newer than recomp's.

---

## 2026-10-13 (last) - Claude (instance 2): menu freeze fix, author name out of the source, title players, TODO.md

New: **`TODO.md`** - shared list for the user and both Claudes (user's next items: Wii Remote
dialog for up to 8 remotes, retro Mario/Luigi, audio settings, settings in the pause menu).

### Multiplayer: 1 on the character select froze the menus
User report: Multiplayer -> file (or Free-for-All / Coin Battle) -> character select -> 1 ->
no more input. Reproduced headless: pressing 1 (or 2 on a file card) **during the 30-frame
fade-in**. Leaving asked the fader for a fade-out, but `mFaderBase_c` only starts one from
fully shown, so it was refused and the code waited for black forever with input off
(`np_exit_wait`; same trap in the scene's FadeOut state). Fixed in `rt_gamesetup.c`:
`screen_black()` re-asks for the fade-out once the fade-in is over; and game input is held
while the fader isn't fully shown (`fader_seen`, updated by the scene's state functions).
Plus, in `rt_menu.c`: a button the game didn't get when pressed (our menus had it, or it was
held during a fade) stays hidden until released (`menu_filter_buttons` wrapper) - a 1 held
past the end of the title menu's fade used to reach the game as a start press.

### The module author's name is out of the source
User request: no reference to the module's author by name in the source. Done everywhere
(code, comments, tools, docs, file names, NATIVE_PORT.md, this file), except
**`THIRD_PARTY_NOTICES.md`**, kept on purpose: the module is MPL-2.0, which requires telling
recipients of the executable where its source is - that file says it (license, source, release
address). Mechanics:
- `tools/fetch_mod.py` reads the release address from THIRD_PARTY_NOTICES.md ("- Release:"),
  keeps the zip as `mod/upstream-release.zip` (an old copy under another name is found by its
  SHA256), writes the archive as **`mod/nsmbw-8p.arc`** (served to the game as `/nsmbw-8p.arc`,
  `MOD_ARC_NAME` in rt.h) with `Info/Version.json` renamed to `{"nsmbw-pc": "v0.6.5"}` (log:
  `Project: nsmbw-pc v0.6.5`).
- `tools/link_mod.py` `rename_strings()`: the module's save file names become
  `nsmbw-save*.json` / `nsmbws.json` in linked/d_project.bin (same length or shorter, nothing
  moves), and its crash screen's issue-tracker link becomes "see nsmbw_log.txt". So the
  `save_alias` table and `ios_migrate_save_names()` in rt_ios.c are gone (the user's save was
  already migrated), and `convert_save` no longer checks for the old name.
- build.py / gen.sh run fetch_mod.py when `mod/nsmbw-8p.arc` is missing.
  Leftovers the user can delete: `mod/mkwcat-nsmbw.{zip,arc}`, `game/mod/mkwcat-nsmbw.arc`.
Tested: boots with the new archive, `Project: nsmbw-pc`, save file loads; full setup flow.
Not tested: a save being written (same file calls as before, only the names changed).

### Small ones
- **Esc no longer quits** (`rt_plat_win.c`); it still leaves fullscreen.
- **Title players dash** while running off for the menu and back in: `hle_StartAnimOrig`
  (dPyMdlBase_c::setAnm, 0x800D5DD0) and `title_anim()` in rt_menu.c - the dash animation (id 3,
  "B_dash") is started when the run starts, and the game's per-frame request for the walk
  (id 2) is dropped while running; back at their place the walk comes back on its own.
  (Their speed is fixed by the title demo, so dash input does nothing - tried.)
  `RT_ANMTRACE=1` logs their animation calls; `RT_DASHANM=4` tries the full-speed dash.
- **Title players all Super Mushroom** like the original (the module rolled a random power-up
  for the title): `hle_mod_fn_2_1B2680` in rt_title.c sets all 8 player modes to 1 after the
  module's `dScCrsin_c::executeState_resWaitProc2`. This is a wrapper around the module's code,
  not a port - `native_port_status.py` now lists such functions as *wrapped* instead of native.

---

## 2026-10-13 (late night) - Claude (instance 2): one build script that works on Windows

The user ran `build_windows.sh` on Windows and nothing happened (a .sh needs a Unix shell,
python3 and zig; double-clicked it just flashes or opens an editor). New:
- `build.py` - the whole build in Python (stdlib only): regenerate `out/` when inputs change
  (same inputs as `tools/gen.sh`, own stamp `out/.gen_stamp_py`), compile changed
  `out/recomp_*.c` and `runtime/*.c` in parallel with `python -m ziglang cc` (jobs = cores,
  limited to RAM/1.6 GB - the biggest file needs ~1.3 GB), link, deploy to `../game` exactly
  like the old script (exe written in place; `nsmbw_new.exe` if the game is running).
  Runtime objects also rebuild when a header (`runtime/*.h`, `*.inc`, `out/recomp_funcs.h`) is newer.
  `NSMBW_GAME_DIR` overrides the deploy folder (testing).
- `build_windows.bat` - double-click: finds Python (py launcher or python), installs `ziglang`
  with pip if missing, runs build.py, waits for a key.
- `build_windows.sh` now just runs `python3 build.py`. The runtime file list lives in build.py
  (RUNTIME) - add new runtime files there.
Tested on Linux: full regenerate + compile + link + deploy into an empty folder; a second run
does nothing but relink. The .bat itself could not be run here (no Windows).

---

## 2026-10-13 (night) - Claude (instance 2): no module name/version on the title screen

The module's `dEventOpeningTitle_c::create` wrote "<project> <version>" from its
`/Info/Version.json` ("<module name> v0.6.5") into the title layout's E3 version text box.
Both module functions of that class are now native in `runtime/rt_title.c` (new; added to
both build scripts) and the text stays hidden, as in the original game. The other one,
`executeState_PressButtonExitAnimeEndWait`, is unchanged in behaviour (title -> game setup).

`gcall` from rt_gamesetup.c is now shared as `rt_gcall(ctx, base, fn, nargs, ...)` (rt.h).
Tested: GL screenshots of the title (logo, Press 2, menu) show no version line; title ->
Game Select -> File Select still works.

Still showed the module's name (not on screen in normal play): the project name in the log
line `Project: ...` and in the module's crash screen (both read Version.json) - since renamed
to `nsmbw-pc`, see the entry above.

---

## 2026-10-13 (evening) - Claude (instance 2): 8-player code built in (phase 1-2), new setup menus

The user's direction: the 8-player mod is **not a separate mod** - it is part of this
codebase. Agreed approach: it is built in now, and moved to native C incrementally, one
subsystem at a time, using the recompiled module code as the reference. First subsystem: the
game setup scene, because the new menus need it. Progress table: `NATIVE_PORT.md`
(regenerate with `python3 tools/native_port_status.py`; source names come from
`tools/mod_source_names.py` -> `linked/mod_source_names.json`).

### Phase 1 - no more module branding in user-facing names
- **settings.ini keys** lost the `mod_` prefix and got plain names (`unlock_all_worlds`,
  `complete_all_levels`, `no_powerup_pause`, `infinite_lives`, `death_messages`, `fall_damage`,
  `skip_opening_movie`, `always_exit_course`, `shake_with_button`, `hide_motion_guides`,
  `yoshi_colors`, `liftable_tiles`, `bubble_swarm`, `deadly_1up`, `all_paths_open`).
  `rt_core.c`: `setting_aliases` + `settings_migrate_file()` rewrite an old settings.ini once
  (old keys still read through `rt_setting`'s alias fallback). `rt_mod.c` `mod_flags` uses them.
- **Save file**: the module's own save name (+ `-old`, `-tmp`, and a short variant) is now
  `nsmbw-save.json` (+ `nsmbw-save-old.json`, ...). (Done with a name alias in `rt_ios.c` and a
  one-time rename at that point; both replaced since by renaming the strings at link time - see
  the entry above.) Tested: an old save + settings.ini were migrated and loaded.

### Phase 2 - game setup scene native (`runtime/rt_gamesetup.c`, new)
All 9 module functions of `dScGameSetup_c` plus `dNumberOfPeopleChange_c::executeState_
NowEntrantRecruit` / `executeState_ButtonDecision`, and the game's FadeOut / FadeIn /
ConnectionCheck execute functions, are hand-written C (names in `hle_funcs.txt`, originals kept
as `orig_*`). Guest calls go through `gcall()`; state machines through the manager vtable
(+0x18 changeState, +0x28 getStateID; `state_is()` compares the state's name). Module data that
moved (8-player arrays) is addressed by `MOD_*` defines at the top of the file.

New flow (user spec), both modes:
`Title menu -> Game Select -> File Select -> character select -> game`, Back (1) the reverse
(`... -> Game Select -> title`).
- **Game Select** = the file select screen with one card (the middle one, cursor forced to 1),
  contents hidden, "NEW!!" text replaced by "NSMBW" (0.78 font scale), title "Select a Game",
  Copy/Erase and versus buttons hidden, d-pad/+/- blocked. Choosing it goes to File Select.
  **Pinned** (user): later this selects level/map packs; needs restructuring first.
- **File Select**: everything moved up 16 px (singleplayer: -70 + 16, as there are no versus
  buttons); the layout's own "Back 1" (`N_back`, was alpha 0) is shown. Back -> Game Select.
- **"Select Players" is gone**: the character select opens directly with 1 player
  (Singleplayer) or 8 (Multiplayer). `rt_menu.c`'s old workaround (auto-answer `hle_fn_2_3F000`,
  black overlay, `isAnimOn`/music hooks, the 10 s fix from the previous entry) is removed.
- **Character select**: title "Singleplayer"/"Multiplayer", the four remote icons hidden, "Add
  Wii Remote +" reads "Settings +" and opens the Controls screen (rt_menu overlay; any of
  1/B/2/A/+ closes it; still the placeholder - it will become per-player controls). 1 with
  player 1 undecided returns to File Select (before, it went back to the hidden Select Players
  screen, which answered itself again - so "1 did nothing").
- **Multiplayer**: Start Game appears once players 1 and 2 have both chosen and nobody else who
  joined is still choosing (a base still in `ConnectWait` = not joined). Joining by more players
  needs multi-controller input, which isn't there yet - the flow is ready for it.
- **Transitions**: every screen change fades out with the UI in place, the next screen is set up
  while black (file select: until its state is SelectWait, ~30 frames; character select: until
  `mCancelAllowed` and no base busy, ~35 frames), then fades in already in place. Start Game and
  Back on the character select also fade first; their exit animations play under black.
  Game input is dropped while any of this runs (`gs_filter_buttons`).

Things that were needed to make the re-open work (worth knowing for later screens):
- `dFileSelect_c` only runs while +0x2D9 is set; its GameStartWait clears it when the choice flag
  goes 0. So it is put into `StartWait` (0x80991F58) directly, then the scene's FileSelect init
  switches it on.
- The file cards (`dDateFile_c`) act on requests (+0xDD8; 5 = reset) only while active (+0xE49),
  but StartWait deactivates them first - they would never come back. `file_select_open()` does
  the reset itself (state InitialSetup 0x80991880, inactive, request 0).
- Address slip found while testing: `dRemoconMng_c::m_instance` is **0x8042A028** (r13/abs
  -24536 from 0x80430000), not 0x80429F28.

Tested headless (`RT_AUTOPRESS_FRAMES=1` - new: autopress times count game frames, so slow GL
runs behave like null-renderer runs): singleplayer title -> Game -> File -> character -> Start
Game -> world map -> level; every Back path (File->Game, character->File, File->Game->title);
multiplayer (8 bases, Settings + opens/closes Controls, P1 alone gets no Start Game, 1 undoes P1,
1 again -> File Select). Screenshots (GL, llvmpipe) checked for each screen and fade.

Open:
- Game Select is a reskin of the file select; real game/pack selection is pinned.
- Controls screen is still the placeholder (keyboard list).
- Free-for-All / Coin Battle (multiplayer file select) go to the 8-player character select;
  not tested beyond that.
- Next native ports: the rest of `dNumberOfPeopleChange_c` / `dCharacterChangeSelectBase_c`.

---

## 2026-10-13 (later) - Claude (instance 2): singleplayer start no longer waits ~10 s

**Symptom.** After picking a file in singleplayer, the screen stayed black for 10-20 s before
the character select appeared (input ignored meanwhile).

**Cause** (`rt_menu.c`, not the hang fix - the previous build's log shows the same wait).
Singleplayer skips the "Select Players" screen: `hle_fn_2_3F000` answers it with 1 player while
`menu_draw` keeps the screen black and `menu_filter_buttons` swallows input "until done". But
nothing ever marked it done except the 600-frame safety timeout, so every singleplayer start
waited 10 s (plus however long you took to notice).

**Fix.** `hle_fn_2_3F000` records `sp_answered_frame`; the menu filter ends the hold as soon as
the hidden layout (kind 4, tracked in `sp_kind4_frame`) is no longer drawn, or 30 frames after
the answer at most. The 600-frame timeout stays as a fallback and now logs
`singleplayer: gave up waiting for Select Players`; the normal path logs
`singleplayer: character select after N frames`. Headless test (RT_AUTOPRESS driving title ->
singleplayer -> file -> character -> map): N = 38 frames (~0.6 s), and the presses after it
reached the character select and the world map.

---

## 2026-10-13 - Claude (instance 2): random freeze fixed, GPU selection, hitching

Files touched (runtime only - the generated C in `out/` and the recompiler are unchanged, so no
regeneration is needed; `out/objwin` objects for `recomp_*.c` stay valid):
`runtime/rt_core.c`, `rt_hw.c`, `rt_plat_win.c`, `rt_plat_linux.c`, `rt_gxrender.c`, `rt_gxgl.inc`.
A new `game/nsmbw.exe` with all of this was built (zig 0.17.0, same flags as `build_windows.sh`).

### 1. The "random hang" (game frozen, log only shows `[audio] 32000 samples/s ...`)

**Symptom.** The picture stops, the window still responds, the audio DMA keeps running (so the
`[audio]` line keeps appearing every 10 s), `[gx] frame N` lines stop. In the user's log it hit
while the world map was being created after a level (`Create: LETTER_WINDOW`, then nothing).

**Reproduced** headless on Linux (see "Test harness" below) within ~90 s at the first title
stage load. Guest thread dump at the hang:

```
thread 80359938 (main, prio 16)   OSSleepThread <- mDvd_command_c::waitDone <- mDvd_toMainRam_c::create <- dDvd::loader_c::request ...
thread 80C7F460 (mDvd, prio 15)   OSSleepThread <- fn_8016B770 (the disc command thread's loop)
every other thread                OSSleepThread / OSReceiveMessage / OSWaitCond
```
Nothing runnable, nobody left to wake the main thread: a lost wake-up.

**Root cause.** Interrupts are only delivered at poll points: every 256th loop back-edge
(`PPC_POLL` in the generated code) and our `OSEnableInterrupts`/`OSRestoreInterrupts` HLEs.
The game has two classic check-then-sleep loops that are only "almost" race free on hardware:

```c
// mDvd_command_c::waitDone (8016B4F0)          // mDvd command thread (8016B770)
while (!cmd->done)                              for (;;) {
    OSSleepThread(&mgr->doneQueue);                 OSSleepThread(&mgr->cmdQueue);
                                                    while ((cmd = mgr->first)) { remove(cmd); run(cmd); }
                                                }
```
The compiler rotated both loops so the backward branch - i.e. our poll point - sits exactly
between the check and the `OSSleepThread`. If the poll delivers an interrupt whose handler wakes
a higher-priority thread, the OS switches right there (`__OSDispatchInterrupt` ends with
`__OSReschedule`). Example for waitDone: the IPC reply for the disc read wakes the mDvd thread
(prio 15 > main's 16), which finishes the command, sets `done`, wakes the done-queue (empty - main
isn't on it yet) and goes back to sleep; main resumes after its check and sleeps forever. On a
Wii the window is a few instructions out of millions; here every interrupt that became pending
since the last poll is delivered at that one spot, so it fires every few minutes of play.
Measured with `RT_PREEMPTLOG=1`: ~18 thread switches per second happened at poll points.

**Fix (rt_core.c, "deferred preemption").** Interrupt handlers still run immediately (flags,
callbacks, wake-ups), but `take_exception` raises the guest's scheduler lock (`Reschedule`,
the counter `OSDisableScheduler` uses; r13-20352) around the handler, so the `__OSReschedule`
at its end does nothing and only `RunQueueHint` (r13-20348) stays set. The woken thread then
gets the CPU at the running thread's next own scheduling call (OSSleepThread, OSWakeupThread,
mutex, yield ...) - for the races above that is the sleep itself, which is safe. If the thread
keeps computing without making one, `maybe_force_resched` calls the guest's `__OSReschedule`
(801B50D0) from a poll point at most 1 ms after the deferral, exactly like the end of an
interrupt handler would. With the fix, thread switches at poll points went from ~18/s to 0, the
game behaves the same otherwise (scene changes, audio rate 32000/s).
`RT_NODEFER=1` turns it off for A/B tests.

If a freeze still happens, the new watchdog (below) writes a `[hang]` block to the log - send
that log; it shows what every guest thread waits on.

Considered but not done: moving `PPC_POLL` in `tools/recomp.py` to the start of the straight-
line block that ends in the back-edge. It doesn't help when the check is inside a callee (the
mDvd thread's `first` is read by `fn_8016B5B0`), and needs a full regenerate + recompile.

### 2. Hang watchdog + better hang reports

* `rt_plat_win.c`: a watchdog thread logs once per hang when no frame was presented for 8 s:
  `[hang] no new frame for 8 s ...` + every guest thread with a backtrace + CPU state, and
  `[hang] frames again` if it recovers. Read-only, the game keeps running. `NSMBW_HANGWATCH=0`
  disables it.
* `rt_core.c rt_hang_state()` (printed by `rt_dump_trace`, also on crashes and by Linux
  `RT_HANGDUMP`): current fiber, poll-frame depth, host address of the last poll point
  (`image+0x...` on Windows), guest msr/lr/r1/r3, RunQueueBits/Reschedule/RunQueueHint,
  PI interrupt status/mask, decrementer, deferred/forced preemption counts, and the mDvd command
  queue (`first`/`last`; non-zero `first` while everyone sleeps = lost command wake-up, zero =
  lost "done" wake-up). It never reads MMIO addresses (it may run on the watchdog thread).

### 3. "Doesn't use the GPU on certain PCs"

`rt_plat_win.c`:
* Exports `NvOptimusEnablement = 1` and `AmdPowerXpressRequestHighPerformance = 1` from the exe.
  Laptops with integrated + dedicated GPUs otherwise run the game on the integrated one. This is
  the most likely cause of the report. (Verified in the PE export table of the new exe.)
* Pixel format: if `ChoosePixelFormat` returns Microsoft's software format (`PFD_GENERIC_FORMAT`
  without `PFD_GENERIC_ACCELERATED`) we pick an accelerated one ourselves.
* Context: tries 3.3 core, then 3.3 compatibility, then 4.0 before giving up on
  `wglCreateContextAttribsARB` (some drivers refuse the first).
* Logs `[gl] driver: vendor | renderer | version`, and refuses "GDI Generic" / GL < 3.3 with a
  clear log line instead of failing later.
* When the software renderer is used, the window title says
  `SOFTWARE RENDERER (no OpenGL 3.3 GPU driver found - see nsmbw_log.txt)`.

Crash fix found on the way (`rt_gxgl.inc`): `ui_register_texture` called GL with no GL context
when the software renderer is active -> null function pointer crash as soon as the title screen
loaded the game font. It now returns 0 there (menus just don't draw in software mode).

### 4. Hitching / CPU load

What the user's profile + log say (RTX 4080 PC): 63 % of the game thread's time was the guest
idle loop (SelectThread spinning while it waits for the next VI/audio interrupt), 13 % reading
the clock (rdtsc in the polls), ~10 % our renderer (vertex decode/transform), 7 % GL driver,
3 % recompiled game code. Steady state is 60 fps; hitches are single long frames at scene loads
(33-150 ms of guest work, "draws 0.0") and first-time shader compiles (up to 70 ms).

Changes:
* **Sampling profiler is now off by default** (`NSMBW_PROFILE=1` turns it on). It suspended the
  game thread 1000x per second (SuspendThread/GetThreadContext); every time the sampler thread got
  descheduled while the game thread was suspended, the game stalled for a whole Windows time
  slice - a hitch generator on machines with few cores.
* **Idle sleep** (`rt_core.c idle_wait`, `rt_hw.c hw_next_event_ns`, `plat_idle_wait`): when no
  guest thread can run (current thread = NULL) and no interrupt is pending, the host thread sleeps
  until ~0.4 ms before the next timed event (VI field, audio DMA block, delayed DSP mail,
  decrementer), max 4 ms, using a high-resolution waitable timer on Windows 10+. Frees the core
  for the GL driver threads, less heat / turbo loss on laptops. `NSMBW_IDLESLEEP=0` restores
  spinning. The `[perf]` line is followed by `(of which the CPU slept X ms per frame ...)`.
* Indirect calls (`ppc_call_indirect`, every C++ virtual call) hit a 16K-entry direct-mapped
  cache before the binary search over ~40,000 functions.
* `rt_tb_now` (every poll, every OSGetTick) uses one double multiply instead of two 64-bit
  divisions.

Not done yet (ideas, roughly by value):
* Shader compile hitches: compile asynchronously with `GL_KHR_parallel_shader_compile` and skip
  (or ubershader-draw) until ready; the binary cache already removes them from the 2nd session on.
* Vertex path: `decode_vertex` re-derives the format per vertex and memsets a 180-byte struct;
  a per-draw decoder plan would roughly halve "vertex decode/transform" (5 ms/frame in the
  8-player title scene).
* Frame pacing: presentation is unsynced (swap interval 0) at the emulated 59.94 Hz, so on
  60/144 Hz monitors frames are shown unevenly; an optional vsync / present-on-host-refresh mode
  would look smoother.

### Test harness (Linux, headless) used for all of the above

```
# build (any recent clang; objects can be cached between runs)
clang -std=gnu11 -O1 -w -Iruntime -Iout -DPPC_TRACE -c out/recomp_NNN.c ...   # all 104
clang -std=gnu11 -O1 -g -w -Iruntime -Iout -DPPC_TRACE -c runtime/rt_*.c (not rt_plat_win)
clang -no-pie *.o -lm -lpthread -ldl -o nsmbw_linux
# run from a game-style folder (orig/, nand/, mod/, settings.ini, disc/)
NSMBW_RENDERER=null RT_HANGDUMP=8 ./nsmbw_linux <gamedir> <gamedir>/disc
```
New test knobs (all runtime, no rebuild):
* `NSMBW_RENDERER=null` - nothing is drawn, everything else runs at full speed (game logic,
  audio, EFB copy bookkeeping, frame counting). Lets a 2-core box run the game at 60 fps.
* `RT_POLLSTRESS=1` - every loop back-edge polls (instead of every 256th): amplifies timing races.
* `RT_PREEMPTLOG=1` - logs interrupts that switched threads at a poll point (flags the two mDvd
  race windows explicitly). With the fix this prints nothing.
* `RT_NODEFER=1` - old (racy) preemption behaviour, for comparison.
* `RT_HANGDUMP=sec` (existed) - now also prints the CPU/scheduler state block.

Note for the next session: the headless llvmpipe GL path works too (`render_scale = 1` in
settings.ini), but is ~10 fps on 2 cores, which changes timing a lot.
