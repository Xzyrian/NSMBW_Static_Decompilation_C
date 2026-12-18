# HANDOFF: stage 6, en-17 (d_enemiesNP, profiles built at 0x80AAB410-0x80ABB620: EN_SUPER_BIGPILE_LEFT .. DOKAN_WAKIDASHI)

Branch `stage6/en-17`, from `main_working` 9d0d6e0 (still the latest when pushed). One new file,
`runtime/gm_en_17.c` (360 functions, register-exact, structured).

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The last
(DOKAN_WAKIDASHI) ends at 0x80ABBD4F, where en-18's EN_WAKI_IGAPUKU begins; the first starts at
EN_SUPER_BIGPILE_LEFT's build 0x80AAB410, after en-16's last unit (EN_STAR_COIN_VOLT, built at
0x80AA9810). Two pairs of profiles share a unit (the second build follows the first with no
vtable or other code between): EN_TERESA + EN_BIG_TERESA (one class, daEnTeresa_c) and
EN_UNIZOO + EN_UNIRA (daEnUnizoo_c, and the class EN_UNIRA's build makes from it - vtable
0x80B0CBC8 over daEnUnizoo_c's 0x80B0CE48).

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80AAB410-0x80AAC28F | EN_SUPER_BIGPILE_LEFT (184) | daEnSuperBigPileLeft_c (0x80B09A94; a daEnBlockMain_c) | 1,704 | GoMove, RetMove (virtual) | 22 |
| 0x80AAC290-0x80AAD0EF | EN_SUPER_BIGPILE_RIGHT (183) | daEnSuperBigPileRight_c (0x80B09E8C; a daEnBlockMain_c) | 1,704 | GoMove, RetMove (virtual) | 21 |
| 0x80AAD0F0-0x80AAD37F | EN_SWITCHDOOR (229) | daEnSwitchdoor_c (0x80B0A28C) | 1,504 | - | 6 |
| 0x80AAD380-0x80AAE4EF | EN_SYNCRO_BARNAR (154) | daEnSyncroBarnar_c (0x80B0A590) | 3,080 | Syncro; Wait, Fire (its base's, virtual) | 26 |
| 0x80AAE4F0-0x80AAE5AF | EN_TARZANROPE (508) | daEnTarzanrope_c (0x80B0A990) | 1,320 | - | 3 |
| 0x80AAE5B0-0x80AB116F | EN_TERESA (176), EN_BIG_TERESA (177) | daEnTeresa_c (0x80B0AD28) | 2,536 | Move, Stop, Recover | 44 |
| 0x80AB1170-0x80AB1BCF | EN_TESTMAN (327) | daEnTestman_c (0x80B0B128) | 1,472 | ReadySt, Ready | 16 |
| 0x80AB1BD0-0x80AB2A4F | EN_TOBIPUKU (388) | daEnTobiPuku_c (0x80B0B4C8) | 1,816 | Jump | 18 |
| 0x80AB2A50-0x80AB5C5F | EN_TOGEMET (87) | daEnTogeMet_c (0x80B0B8D8) | 2,040 | Walk, Turn, WindTurn, DieBreak; Ice, DieFall (virtual) | 64 |
| 0x80AB5C60-0x80AB73BF | EN_TOGETEKKYU (89) | daEnTogeTekkyu_c (0x80B0BDC8) | 1,688 | Wait, Waki, InIceLump, Move | 38 |
| 0x80AB73C0-0x80AB800F | EN_TOGEZO (57) | daEnTogezo_c (0x80B0C19C) | 2,528 | Hold_Jugem | 13 |
| 0x80AB8010-0x80AB853F | EN_TORIDEDOOR (231) | daEnToridedoor_c (0x80B0C590; a daEnBlockMain_c) | 1,504 | - | 13 |
| 0x80AB8540-0x80AB8ABF | EN_TRPLN_WALL (467) | daEnTrplnWall_c (0x80B0C878) | 1,600 | - | 11 |
| 0x80AB8AC0-0x80ABB61F | EN_UNIZOO (284), EN_UNIRA (285) | daEnUnizoo_c (0x80B0CE48); EN_UNIRA's class (0x80B0CBC8) | 1,648 | Wait, Udmove, Lrmove, IceBreakFall; DieFall, Ice (virtual) | 52 |
| 0x80ABB620-0x80ABBD4F | DOKAN_WAKIDASHI (138) | daEnDokanWakidashi_c (0x80B0D31C) | 960 | - | 13 |

- 360 functions = every recompiled function in 0x80AAB410-0x80ABBD4F except the StateID template
  copies there, which stay in `gm_state_ids.c` (shared). The row's "~360".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
- Class names from the StateID strings the static inits register; the stateless ones made from
  their profiles. NSMBW-Decomp has no source for these units (used for the base classes' vtable
  slots and dBaseActor_c's fields only).
- States from the sFStateID_c PTMF tables (data order finalize, execute, initialize). The virtual
  states (sFStateVirtualID_c) have their superID getters here (`<p>_superID_<State>`) and their
  functions in vtable slots. EN_SYNCRO_BARNAR's Wait and Fire are its base class's virtual states
  (their bases 0x80B118B4 / 0x80B118F4 in the module's bss): only Syncro has PTMFs.
- Courses (sprite data): EN_TERESA in the ghost houses (3-20, 3-21, 4-21, 5-21, 7-21),
  EN_BIG_TERESA in 3-20 / 4-21 / 7-21; EN_TOGEMET in 2-3, 2-4; EN_TOGETEKKYU in 3-22, 6-24, 8-2;
  EN_TOGEZO in 2-2, 2-3, 6-2 (and from Lakitu); EN_UNIZOO in 1-4 (area 2), 4-1, 4-3 and
  EN_UNIRA in 4-1, 4-3; EN_SYNCRO_BARNAR in 4-38; DOKAN_WAKIDASHI in 1-6, 2-1, 3-3, 3-24, 4-38,
  5-4, 7-5, 8-2, 9-4; EN_TORIDEDOOR in the towers (1-20 .. 8-22); EN_SUPER_BIGPILE_RIGHT in 4-24
  (area 3). No course places EN_SUPER_BIGPILE_LEFT, EN_SWITCHDOOR, EN_TARZANROPE, EN_TESTMAN,
  EN_TOBIPUKU or EN_TRPLN_WALL.

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 82 functions - ten static inits,
  ten superID getters, four builds and 58 others (most of daEnTeresa_c, the spiny's, the sea
  urchins' and the pipe spawner's). Their bodies (with their comments) and E() lines deleted, and
  their 82 lines in hle_funcs.txt's d_enemiesNP section. Each body was referenced only by its own
  E() line (grep). The transliteration's comments are kept in the new functions' comments
  ("gm_en_enemies.c, <its name>: ..."), and its names where it had them (ter_calcMatrices,
  ter_chase, uz_lookAtPlayer, dw_spawn, ...).
- The other 278 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 82 lines removed from the d_enemiesNP section; a new section at the
  end (360 names, `# track B (stage 6): en-17 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_17` before `rt_plat_win` /
  `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the 82 functions removed (5,557 lines).
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-18 / en-19: the recompiled bodies converted by a script of my own (not committed), branches
restructured - nested ifs, if / else, `for (;;)` loops with GM_LOOP() on the taken back-edges,
loops entered at their test, 42 skip flags. No gotos. Two fixes to the script in this row:
- a loop entered at its test whose body jumps to the test (`continue`): it was structured as a
  skip flag set before the loop that never cleared - the loop never ran. Found by the strict A/B
  in 2-3 (tgm_f3120, the spike top's search for actors it overlaps), fixed, and checked that no
  function of en-18, en-19 or profile has that shape.
- a frame made after a few loads that leave r1 and LR alone (no LR saved: syb_vf29C and
  td_vf294) - the frame moved first (GM_FRAME at the top; the same registers and stack).

Names by a second script, as en-18's, with two changes: the slots past dEn_c's (0x27C) take
daEnBlockMain_c's names (from its vtable's symbols, 0x80301EA8) only in a class that inherits at
least three of them unchanged, otherwise vfXXX; and a unit's second vtable that is not an
fBase_c's is named by slot number. Units with two vtables: the main class unprefixed, the other
`c<n>_`.

## Directed tests (inert without their variables)

- `RT_TEST_EN17="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from the Unizoo's
  execute wrapper (fn_3_1161D0), so in 4-1: `RT_WARP=3,0,0,0 RT_TEST_POS=4100,1000,-480`. Used:
  `4300:327:0:96:0:larry;4300:388:0:-96:32:pukupuku;4350:467:0:64:0:test_lift;4500:176:0:48:48:teresa;4550:89:0:128:0:iron_ball`
  (all five created). EN_SWITCHDOOR, EN_TARZANROPE and EN_SUPER_BIGPILE_LEFT created this way crash
  the game on their first draw, identically in both builds: they need course data a plain create
  does not give them.
- `RT_GM_SELFTEST=en17` runs from the same hook. Leave fn_3_1161D0 out of an `orig:` list when
  either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags.

Strict A/B (a native run vs `RT_GM_VERIFY=orig:<all 360>`, the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 30,968 | 0 |
| s_stock_1-1 (430 s) | 27,936 | 0 |
| d_no_input (300 s) | 20,462 | 0 |
| 4-1, RT_TEST_EN17 (the five spawns above) | 13,918 | 0 |
| 4-1 at the Unira (RT_TEST_POS=4100,6900,-460) | 11,051 | 0 |
| 3-21 (Boos) | 11,371 | 0 |
| 3-20 area 2 (the big Boo) | 11,345 | 0 |
| 2-3 area 2 (spike tops), twice | 11,786 / 11,752 | 0 |
| 2-4 at the spike tops (RT_TEST_POS=4100,6050,-620) | 11,251 | 0 |
| 2-2 at the spinies (RT_TEST_POS=4100,3500,-430) | 10,963 | 0 |
| 3-22 (the tower: spiked balls, the boss door) | 10,700 | 0 |
| 6-24 at the spiked balls (RT_TEST_POS=4100,3900,-380) | 9,838 | 0 |
| 4-38 at the fire burners and the pipe spawner (RT_TEST_POS=4100,4100,-700) | 11,119 | 0 |
| 1-6 area 2 (pipe spawners) | 12,290 | 0 |
| 4-24 area 3 at the giant skewer (RT_TEST_POS=4100,4800,-400) | 10,801 | 0 |
| 1-4 area 2 (Unizoos) | 11,391 | 0 |

The first 2-3 run differed (5,543 fields from field 4787): bisected (`orig:` halves of the spike
top's 64 functions) to tgm_f3120, the converter's loop bug above; fixed, the two 2-3 runs in the
table are after the fix. The stock inputs and the other courses ran before that fix: the fix
changed that one function only, which none of them reaches. The last build after the table only
changed tgm_f3DD0's verify range and comments.

Reach (`RT_GM_VERIFY=count` over the course runs and the register runs): 188 functions; with the
self-test, 225 of 360. Not reached: most of the giant skewers' and the boss door's
daEnBlockMain_c moves, EN_SWITCHDOOR, EN_TARZANROPE, the hit / ice / fire / Yoshi callbacks and
CreateIceActors, the death states (spike top DieFall / DieBreak, the urchins' DieFall / Ice /
IceBreakFall), the spike top's Turn / WindTurn and Ice, the spiked ball's Wait / Waki / InIceLump,
the spiny's Hold_Jugem (thrown by Lakitu), the testman's Ready, the Unira's Lrmove.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 360 minus builds,
creates, destructors, static inits, doDeletes, the heap / model creation, the ActivePhysics list
functions, the level effects' players and every function that reaches one by a direct call
(ter_effect, ter_moveUpdate, ter_executeState_Move, ter_execute, tt_f65C0,
tt_executeState_Move, tp_executeState_Jump, syb_vf284) and the executes whose states do (tt, tp,
syb's preExecute) - 262; a second run of those breaks the level effects and stops the game. A
run that spawns a Boo with the register verify on also stops (hangs) - the spawns went in two
runs without it):

| run | functions verified | calls | differences |
|---|---|---|---|
| 4-1, spawns 327 + 467 | 20 | 30 | 9 |
| 4-1, spawns 388 + 89 | 34 | 3,145 | 832 |
| 3-21 | 28 | 3,354 | 563 |
| 3-20 area 2 | 32 | 6,608 | 771 |
| 2-3 area 2 | 30 | 3,996,117 | 331,444 |
| 4-38 | 29 | 24,412 | 7 |
| 6-24 | 22 | 1,684 | 220 |
| 2-2 | 12 | 436 | 0 |
| 4-24 area 3 | 14 | 50 | 0 |
| 1-4 area 2 | 19 | 10,532 | 4,734 |

105 functions verified, 4,046,368 calls. The differences are in 24 functions and are all
second-run artifacts (the PowerPC version runs first and changes state outside the declared
ranges): CR left by m3d's draw-list entry (every draw), poll counts (sounds, effects, the pipe
spawner's ticks), the random number generator (tp_initializeState_Jump's r7 from rndInt), model
animations (tgm_f2DF0's r3 is a tail call into the model's anim; ter_playAnims, uz_playAnims) and
the collision flags at + 0x5B4 / + 0x5B5 that the executes and the walk states derive from a
movement made twice (tgm_execute, tgm_executeState_Walk, uz_execute, uz_executeState_Wait). One was
a range: tgm_f3DD0 takes (out vector, this) - its ranges are now the object in r4 and the vector,
and it verifies clean (332,644 calls, 0 different). No difference that a single run could
produce; the strict A/B is identical on every course above.

Self-test (`RT_GM_SELFTEST=en17`, 4-1): 55 functions x 300 rounds, 16,500 calls, 0 different.

## CHANGELOG entry (draft)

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

## docs/DECOMP.md row (draft)

| en-17: the giant skewers .. daEnDokanWakidashi_c, 17 profiles (d_enemiesNP 0x80AAB410-0x80ABBD4F) | gm_en_17.c | 360 | track B, register-exact, structured; strict A/B (stock inputs + 4-1 / 3-21 / 3-20 / 2-3 / 2-4 / 2-2 / 3-22 / 6-24 / 4-38 / 1-6 / 4-24 / 1-4), regs, self-test en17; RT_TEST_EN17 |

## Open items

- 135 functions not reached (above). EN_SWITCHDOOR, EN_TARZANROPE and EN_SUPER_BIGPILE_LEFT need
  their course data (no stock course places them); the boss door needs a tower's boss room; the
  death / ice paths need a player's attack.
- The helpers without a transliteration name are by address (`<unit>_fXXXX`) with their calls in
  the comment; the class-own virtuals past dEn_c's are vfXXX.
- The spike top's functions are 64 and include the row's only search-and-overlap loops; the
  converter bug found there (a `continue` to a loop's test) is fixed in the script, and the
  earlier rows were checked for that shape (none).
- `RT_TEST_EN17` duplicates the spawn hooks of obj-01 / en-18 / en-19 (all unmerged when this was
  made): once one is in, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
