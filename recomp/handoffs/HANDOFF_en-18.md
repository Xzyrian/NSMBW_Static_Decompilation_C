# HANDOFF: stage 6, en-18 (d_enemiesNP, profiles built at 0x80ABBD50-0x80AC82B0: EN_WAKI_IGAPUKU .. EN_WHITE_BLOCK)

Branch `stage6/en-18`, from `main_working` 9d0d6e0 (still the latest when pushed). One new file,
`runtime/gm_en_18.c` (355 functions, register-exact, structured).

## Extents

Each unit starts at its profile's build and runs to the next build; the last (EN_WHITE_BLOCK) ends
at 0x80AC9F6F, where en-19's EN_WIRE_TURN begins. The row before (en-17) ends at 0x80ABBD4F.

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80ABBD50-0x80ABC87F | EN_WAKI_IGAPUKU (193) | daEnWakiIgaPuku_c (0x80B0D400) | 1,344 | Wait, Waki, Watch | 20 |
| 0x80ABC880-0x80ABD01F | EN_WAKI_JUGEM (167) | daEnWakiJugem_c (0x80B0D798) | 1,328 | WakiMove | 13 |
| 0x80ABD020-0x80ABF3CF | EN_WALK_PAKKUN (103) | daEnWalkPakkun_c (0x80B0DB08) | 1,528 | Walk, Turn, AttackSt, Attack, AttackEd; DieFall (virtual) | 48 |
| 0x80ABF3D0-0x80ABF4EF | EN_WALLINSECT (341) | daEnWallinsect_c (0x80B0DFF0) | 1,320 | - | 7 |
| 0x80ABF4F0-0x80AC2A0F | EN_WANWAN (189) | daEnWanWan_c (0x80B0E2C0); a state manager's wrapper (0x80B0E540) | 1,752 | Walk, AttackReady, Attack, AttackEnd, Release, DieCrush; EatOut, DieFall (virtual) | 81 |
| 0x80AC2A10-0x80AC36BF | EN_WANWAN_PILE (190) | daEnWanPile_c (0x80B0E938) | 1,632 | Wait, Damage | 20 |
| 0x80AC36C0-0x80AC433F | EN_BLOCK_HELP (594) | daEnBlockHelp_c (0x80B0ECA0) | 1,936 | Wait | 20 |
| 0x80AC4340-0x80AC4EAF | EN_WATER_BUBBLE_BULLET (379) | daEnWaterBubbleBullet_c (0x80B0F048) | 1,536 | Move | 19 |
| 0x80AC4EB0-0x80AC587F | EN_WATERPAIPO (331) | daEnWaterPaipo_c (0x80B0F388) | 1,368 | Waki, Move | 17 |
| 0x80AC5880-0x80AC783F | EN_WATERPAKKUN (332) | daEnWaterPakkun_c (0x80B0F748) | 2,136 | FooRise, FooRise_End, FooFall, FooFall_End, Hurry; DieFall (virtual) | 48 |
| 0x80AC7840-0x80AC82AF | EN_WATERSTREAM (201) | daEnWaterstream_c (0x80B0FC20) | 1,656 | - | 18 |
| 0x80AC82B0-0x80AC9F6F | EN_WHITE_BLOCK (524) | daEnWhiteBlock_c (0x80B0FEF8; a daEnBlockMain_c) | 1,880 | Wait (virtual PTMFs); UpMove, DownMove (daEnBlockMain_c's), DownWait | 44 |

- 355 functions = every recompiled function in 0x80ABBD50-0x80AC9F6F except the 62 StateID template
  copies there, which stay in `gm_state_ids.c` (shared). The row's "~355".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
- Class names from the StateID strings the static inits register; daEnWallinsect_c and
  daEnWaterstream_c (no states, no string) made from the profiles. NSMBW-Decomp has no source for
  these units (used for the base classes' vtable slots and dBaseActor_c's fields only).
- States from the sFStateID_c PTMF tables (data order finalize, execute, initialize). Two special
  cases: EN_WHITE_BLOCK's StateID_Wait is a virtual state whose PTMFs are vtable slots
  ({0, slot, 0x60}: 0x2F4 initialize, 0x2F8 execute, 0x2FC finalize); the dEn_c / daEnBlockMain_c
  states a unit overrides (DieFall, EatOut, UpMove, DownMove) have their superID getters
  (`<p>_superID_<State>`, sFStateVirtualID_c) here and their functions in vtable slots.
- daEnWanWan_c has a second vtable (0x80B0E540) that is not an fBase_c's: its slot 0x8 destroys a
  dStateMgrBase_c at + 0x18 - a state manager's wrapper. Its functions are named by slot
  (`ww_sm_dtor`, `ww_sm_vfXX`).
- Courses: EN_BLOCK_HELP (the Super Guide block) is placed in almost every course but only
  created when the game offers the guide; EN_WATERSTREAM in 1-4 (area 2), 4-1, 4-4, 8-4, 9-2;
  EN_WAKI_JUGEM in 2-5, 4-5; EN_WALK_PAKKUN in 5-1, 5-33..35, 6-3 (area 2); EN_WATERPAKKUN in 5-1;
  EN_WANWAN_PILE in 7-2 (it creates the EN_WANWAN); EN_WHITE_BLOCK in 5-24, 6-22, 7-5, 7-33..35,
  9-1; EN_WAKI_IGAPUKU in 4-33..35, 6-5, 9-2. No course places EN_WANWAN, EN_WALLINSECT,
  EN_WATER_BUBBLE_BULLET or EN_WATERPAIPO directly (the directed test creates them).

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 30 functions - the ten units'
  static inits, wju's build / create / execute / five helpers / dtor, bh's build / create /
  doDelete / dtor, and the seven superID getters. Their bodies (with their comments) and E()
  lines deleted, and their 30 lines in hle_funcs.txt's d_enemiesNP section. Each body was
  referenced only by its own E() line (grep); nothing else in runtime/ owned the range. The
  transliteration's comments are kept in the new functions' comments ("gm_en_enemies.c, <its
  name>: ..."), and its names where it had better ones (wju_playerInRect, wju_spawnJugem,
  wju_spawnTick, wju_handOver).
- The other 325 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 30 lines removed from the d_enemiesNP section; a new section at the
  end (355 names, `# track B (stage 6): en-18 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_18` before `rt_plat_win` /
  `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the 30 functions removed (2,349 lines).
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-19: the recompiled bodies converted by a script of my own (not committed) - I2_FN / GM_FN +
GM_NV_KEEP, BL calls, stack locals through `sp`, branches restructured (nested ifs, if / else,
`for (;;)` loops with GM_LOOP(), 23 skip flags where a branch leaves a nested block). No gotos.
Addresses named by register-constant tracking: the units' rodata / data / bss as
`<P>_RO_xxxx` / `<P>_DATA_xxxx` / `<P>_BSS_xxxx` (strings shown in the comment), the main
program's by its symbol where it has one (`D_xxxxxxxx /* symbol */`), the StateID strings, PTMF
tables and vtables by name; dBaseActor_c's and fBase_c's fields as AC_* / FB_*. The classes' own
fields stay numeric.

The names were assigned by a second script over the module's data (355 functions is too many to
name one by one in a row's time): builds from the profiles, virtuals by their vtable slot
(fBase_c .. dEn_c's names; past dEn_c's slots, the name the module's other vtables agree on there -
"the slot's base" in the comment, not checked against each class's hierarchy), states from the
PTMFs, the rest by address (`<unit>_fXXXX`, `<unit>_callback_XXXX` when data refers to it) with their
calls in the comment ("calls X, Y; N calls to the row's own; N virtual / pointer calls"). Hand
corrections: the white block's virtual-state PTMFs, its slots 0x2EC / 0x2F0 (vfXXX: the module's
other names there are other classes'), the wanwan's state-manager vtable, the superID getters,
wpk_headNodeCallback.

## Directed tests (inert without their variables)

- `RT_TEST_EN18="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 once the game has shown <frame> frames (dStageActor_c::create), queueing an Object
  archive first when given. It runs from EN_WATERSTREAM's execute wrapper, so in 4-1:
  `RT_WARP=3,0,0,0 RT_TEST_POS=4100,2600,-500`. Used:
  `4300:331:0:96:0:paipo;4300:379:0:-96:32:waterbubble;4350:341:0:64:0;4400:189:0:160:0:wanwan;4450:594:0:-48:48:block_help;4500:524:0:48:48:block_jump;4550:103:0:128:0:pakkun_walk;4600:332:0:-128:0:pakkun_water`
  (all eight created).
- `RT_GM_SELFTEST=en18` runs from the same hook. Leave fn_3_124C10 (wst_execute) out of an
  `orig:` list when either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags.

Strict A/B: a native run vs the same binary with `RT_GM_VERIFY=orig:<all 355>` (`<all but
fn_3_124C10>` for the hook run), the .hash files over the shorter length:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 24,376 | 0 |
| s_stock_1-1 (430 s) | 26,754 | 0 |
| d_no_input (300 s) | 21,836 | 0 |
| 4-1 at the water streams, RT_TEST_EN18 (the eight spawns above) | 13,565 | 0 |
| 4-1 at the water streams (x_mixed, RT_TEST_POS=4100,2600,-500) | 10,856 | 0 |
| 5-1 at the water piranhas (RT_TEST_POS=4100,2900,-480) | 10,464 | 0 |
| 5-1 from the start (the walking piranha) | 9,539 | 0 |
| 7-2 (the chain chomp's stake and chomp; twice, before and after the last rename) | 10,639 / 9,631 | 0 |
| 2-5 at Lakitu's spawner (RT_TEST_POS=4100,2000,-440) | 10,717 | 0 |
| 5-24 at the white blocks (RT_TEST_POS=4100,7850,-430) | 9,911 | 0 |
| 4-33 (the spiky-ball spawner) | 10,569 | 0 |
| 7-33 (white blocks) | 7,018 | 0 |
| 6-3 area 2 (walking piranhas) | 9,739 | 0 |
| 7-5 at the white blocks (RT_TEST_POS=4100,1700,-560) | 11,633 | 0 |

The last build only renamed one function and changed comments after these runs (the code is the
same text).

Reach (`RT_GM_VERIFY=count` over the course runs, plus the register runs): 199 functions; with the
self-test, 248 of 355. Not reached by any run: the ice / fire / Yoshi / penguin hit callbacks and
CreateIceActors, the death states (DieFall, DieCrush, EatOut), the walking piranha's Walk / Turn /
AttackEd, the chain chomp's Attack / AttackEnd / Release and most of its state manager, the help
block's execute and draw (it deletes itself unless the game offers the guide), the white block's
moves (UpMove / DownMove: hit from below) and its helpers, the water piranha's FooFall / Hurry, the
water stream's three callbacks.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 355 minus builds,
creates, destructors, static inits, doDeletes, the model / heap creation, the four functions that
add to or remove from the ActivePhysics list and the water stream's effect / sound functions
wst_f7DD0 / wst_f7E10 - 279; their second run corrupts the list / the level effects and stops the
game):

| run | functions verified | calls | differences |
|---|---|---|---|
| 4-1, the spawns | 70 | 5,490 | 918 |
| 7-33 | 31 | 19,462 | 4,863 |
| 7-2 | 41 | 7,759 | 3,338 |
| 5-1 at the water piranhas | 19 | 18,981 | 855 |
| 6-3 area 2 | 17 | 9,034 | 208 |
| 2-5 | 15 | 10,235 | 15 |
| 5-24 | 7 | 7 | 0 |

113 functions verified, 70,968 calls. The differences are in 31 functions and are all second-run
artifacts - the PowerPC version runs first and changes state outside the declared ranges, the
decompiled version then runs on that state: CR left by m3d's draw-list entry (every draw, each
call), poll counts (sounds, effects, Lakitu's spawner), the chain chomp's chain and the players
(fields and returned registers one step ahead: ww_vf5C's f1, wb_f8700's r3 from fn_800568F0,
ww_f1F90's callee), flags at + 0x5B4 / + 0x5B5 the state machines read from the models, and
wst_f7A70's function-local statics' guard (initialised by the first run). One was a range: the
walking piranha's head node callback changes the matrix it is given (r5) - its range is now that
matrix and it verifies clean. No difference that a single run could produce; the strict A/B above
is identical on all those courses.

Self-test (`RT_GM_SELFTEST=en18`, 4-1): 86 functions x 300 rounds, 25,800 calls, 0 different (the
functions with no calls, loops or program addresses; an argument the body reads is a pointer into
the scratch).

## CHANGELOG entry (draft)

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

## docs/DECOMP.md row (draft)

| en-18: daEnWakiIgaPuku_c .. daEnWhiteBlock_c, 12 profiles (d_enemiesNP 0x80ABBD50-0x80AC9F6F) | gm_en_18.c | 355 | track B, register-exact, structured; strict A/B (stock inputs + 4-1 / 5-1 / 7-2 / 2-5 / 5-24 / 4-33 / 7-33 / 6-3 / 7-5), regs, self-test en18; RT_TEST_EN18 |

## Open items

- 107 functions not reached (above): mostly the death / ice / Yoshi paths and the states that need
  a player's attack or a hit from below. They are A/B-neutral (identical code paths never ran) and
  the 86 simplest are in the self-test; the rest need a course run that attacks them or a hook
  that sets their states.
- The helpers' names are by address (`<unit>_fXXXX`) with their calls in the comment: a reading of
  each by hand is still to do. The slot names past dEn_c's ("the slot's base") are the module's
  majority, not checked per class.
- Callbacks (`<unit>_callback_XXXX`) verify the range from their first argument as if it were the
  object; most are collision / physics callbacks whose first argument is the collider - a register
  verify of those compares a part of memory they do not change (A/B covers them).
- `RT_TEST_EN18`'s spawn part duplicates obj-01's RT_TEST_SPAWN and en-19's RT_TEST_EN19 (both
  unmerged when this was made): once one is in, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
