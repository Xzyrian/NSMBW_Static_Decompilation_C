# HANDOFF: stage 6, dol-player-parts (the player's parts in the main program)

Branch `stage6/dol-player-parts`, from `main_working` c52123d, with 3ea28fb (a renderer fix,
rt_gxgl.inc only) merged in before the last strict A/B. One new file, `runtime/gm_d_player_parts.c`
(377 functions, register-exact, structured, no gotos): 164 moved from `gm_pf_family.c`, 213
recompiled only before.

## Extent

| class / unit | addresses | functions | moved | recompiled only |
|---|---|---|---|---|
| the HIO tables (dAcPy_HIO_Speed_c, dPyMdlBase_HIO_c, dPyAnm / dPyModel / dYoshiModel_HIO_c) | 0x8005D7E0-0x8005DFBF | 16 | 0 | 16 |
| dAcPyKey_c (the player's input) | 0x8005DFD0-0x8005E99F | 44 | 0 | 44 |
| daPyMng_c's static init | 0x80061310 | 1 | 0 | 1 |
| dMarioMdl_c | 0x800CA060-0x800CAB0F | 14 | 3 | 11 |
| the light masks: shapes, leaves, passes, StageActorLight (by use) | 0x800CAB10-0x800CD19F | 71 | 34 | 37 |
| four small static objects (by use) | 0x800D0910-0x800D098F | 3 | 0 | 3 |
| PauseManager_c | 0x800D09A0-0x800D14FF | 21 | 0 | 21 |
| dPc_c (a player on a pole / vine) | 0x800D1500-0x800D238F | 12 | 10 | 2 |
| dPole_ctr_c | 0x800D2390-0x800D29EF | 8 | 5 | 3 |
| dPyEffect_c, dPyEffectMng_c | 0x800D29F0-0x800D2DCF | 8 | 6 | 2 |
| dPlayerMdl_c (the name by use) | 0x800D2DD0-0x800D532F | 43 | 32 | 11 |
| dPyMdlBase_c | 0x800D5330-0x800D6CBF | 54 | 27 | 27 |
| dPyMdlMng_c | 0x800D6CC0-0x800D709F | 7 | 5 | 2 |
| dPlayerOrchestra_c | 0x800D70A0-0x800D734F | 4 | 2 | 2 |
| dPosGoAndComeExeFrm_c | 0x800D7350-0x800D80AF | 25 | 21 | 4 |
| a damped swing (by use) | 0x800D80B0-0x800D81DF | 3 | 3 | 0 |
| dPropelParts_c | 0x800D81E0-0x800D85CF | 7 | 3 | 4 |
| the P switches' timers (0x8042A000, by use) | 0x800D85D0-0x800D884F | 12 | 0 | 12 |
| dQuake_c | 0x800D8850-0x800D90BF | 9 | 0 | 9 |
| daPlyIce_c (PLAYER_ICE) | 0x8014A6F0-0x8014B2BF | 15 | 13 | 2 |

In the row's ranges but left where they are: fn_8005D7C0 (gm_py_demo.c), fn_8005E780 and
dPyMdlMng_c's draw / destructor (rt_retro.c), fn_800D32F0 and fn_800D6D10 (rt_charmdl.c),
StartAnimOrig = dPyMdlBase_c::setAnm (rt_menu.c), daPyMng_c's getPlayer / setPlayer /
startMissBGM hooks and its 64 natives (gm_py_mng.c), five StateID template copies
(gm_state_ids.c).

Against the row's description: dPosGoAndComeExeFrm_c (0x800D7350) is a class of its own, not
dPlayerOrchestra_c's (0x800D70A0); the symbols' "dPlayerInput_c" is NSMBW-Decomp's dAcPyKey_c.

## Names

NSMBW-Decomp's headers where the class is there (dAcPyKey_c, dPyMdlBase_c's and dPyMdlMng_c's
virtuals by slot, dMarioMdl_c, dPyEffectMng_c, dPropelParts_c, dQuake_c, PauseManager_c, the HIO
classes) - names only, no code. Everything else is described "(by use)". Offsets, addresses,
constants, vtable slots, flags and buttons are #defines; a member inside a class with a vtable
stays "member + offset".

Made by a conversion script of my own (not committed, as the earlier rows') on the recompiled
bodies: frames dropped, loops and if / else structured, GM_LOOP() on the PowerPC's polling
branches, then fields and addresses named by a dataflow over each function. 207 functions have a
frame (181 I2_FN, 22 SAVEGPR_FN, 4 GM_FN), 170 are leaves.

## Functions moved

From `runtime/gm_pf_family.c`: 164 bodies and their `E()` lines (pure deletions, 7,685 lines, no
added line) and their 164 lines in hle_funcs.txt.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 164 lines removed; a new section at the end (377 names).
- `build.py` RUNTIME, `build_linux_clang.sh`: `gm_d_player_parts` added after `gm_d_bg`.
- `tools/gm_prologues.py` RANGES: 0x8005D7E0-0x8005E9A0, 0x800CA060-0x800CAA10,
  0x800CCA40-0x800CD1A0, 0x800D0910-0x800D1500, 0x800D8400-0x800D90C0 (not covered before);
  `runtime/gm_prologue.c` regenerated (15,350 functions).
- Calls by plain symbol to a function now listed -> its `hle_` entry, nothing else on those lines:
  `gm_d_acpy.c` (204), `gm_pl_base.c` (89), `gm_boss_02 / 03 / 05.c`, `gm_d_bg.c`,
  `gm_d_player.c`, `gm_d_player_base.c`, `gm_da_wm_kinoko / player / subplayer.c`,
  `gm_en_01 / 02 / 03 / 06 - 10 / 13 - 16 / 18 / 19.c`, `gm_obj_02 / 03 / 06 - 10 / 13 - 18.c`,
  `gm_py_mng.c`, `gm_scenes_a / b.c`.

**For the merge:** a branch made before this one that calls any of the 377 by its plain symbol
will not link; the calls go through `hle_` (as with dol-player and dol-bg).

## Directed test (inert without its variable)

`RT_TEST_PLPARTS="<frame>:<what>[:<n>][;...]"`, on player 1 in a course, for what no input reaches
by itself. `<what>`: `mode <n>` (the power-up 0-6), `star <n>` (n frames), `freeze` (the ice hit:
daPlyIce_c), `quake <n>` / `stop`, `shock <n>`, `pattern` (dQuake_c), `pswitch <n>` (200 frames),
`orchestra` (a dPlayerOrchestra_c of its own, updated every frame from then on). It runs in
dQuake_c::execute's entry point: **leave fn_800D8EA0 out of an `orig:` list with it**, or the
PowerPC side skips the hook. Useful places: `RT_WARP=4,0,0,6 RT_TEST_POS=5400,1040,-1120` (5-1, a
vine), `RT_WARP=2,20,0,6 RT_TEST_POS=5400,624,-1480` (3-ghost, a pole), `RT_WARP=1,2,2,1` /
`7,3,1,0` (dark areas: the light masks), `RT_WARP=4,21,0,0 RT_TEST_POS=5700,928,-2870`
(5-22, the spiked lifts: dPosGoAndComeExeFrm_c).

## Verification

Common environment (tools/ab_inputs/README.md), a fresh nand/ copy per run, zig cc -O2 as
`build_linux_clang.sh`. Baselines are my own (the same binary), none from before c52123d.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:@<all 377>` (376 without fn_800D8EA0 where the hook
is used), `.hash` over the shorter length:

| input | extra | fields | different |
|---|---|---|---|
| s_stock_quicksave | - | 29,724 | 0 |
| s_stock_1-1 | - | 20,570 | 0 |
| d_no_input | - | 16,373 | 0 |
| the goal recipe (pole, course clear, map, 1-2) | `RT_TEST_POS=5500,4600,-480` | 14,815 | 0 |
| 1-1 (s_stock_to_course + x_mixed from 92 s) | the whole RT_TEST_PLPARTS script: every power-up, ice, star, quakes, shocks, P switches, orchestra | 10,798 | 0 |
| 2-3 area 3 (dark) | `RT_WARP=1,2,2,1` | 10,371 | 0 |
| 8-4 area 2 (dark) | `RT_WARP=7,3,1,0`, propeller, star, ice | 10,027 | 0 |
| 5-1, climbing a vine | above | 10,146 | 0 |
| 3-ghost, climbing a pole | above | 9,478 | 0 |
| 2-4, the ladders | `RT_WARP=1,3,0,0 RT_TEST_POS=5700,2160,-640` | 8,679 | 0 |
| 5-22, the spiked lifts | above | 8,636 | 0 |
| 3-3 on a Yoshi | `RT_WARP=2,2,0,0 RT_TEST_YOSHI=1`, power-ups, star | 9,262 | 0 |
| 1-1 cleared: the pause menu, its question, leaving | `RT_TEST_PROGRESS=2 RT_WARP=0,0,0,0` | 8,183 | 0 |

167,062 fields, 0 different; no single-field noise seen. No "no prologue" and no fatal error.

That is the binary before the merge of 3ea28fb. **After the merge**, rebuilt in full, the first
five runs and 8-4 again: s_stock_quicksave 28,926 fields, s_stock_1-1 20,385, d_no_input 16,308,
the goal recipe 14,995, the directed 1-1 run 10,858, 8-4 area 2 9,695 - 101,167 fields, 0
different; the self-test 0 different. The other seven course runs, the register verify and its
control were not repeated (the merge changed no game code and these runs use the null renderer).

**Register verify** (`RT_GM_VERIFY=@<list> RT_GM_VERIFY_REGS=1`; 290 = the 377 minus constructors,
destructors, create / static inits, the allocating and the effect-starting ones), with a
**control**: the same runs on a private build whose verify runs the PowerPC version twice instead
of the PowerPC version and then the native. What the control reports is by construction the second
run's effect, so a native that is exact must give the same report:

| run | functions | native | control (PowerPC twice) | fields, hashes identical | messages compared / unequal |
|---|---|---|---|---|---|
| the goal recipe | 107 | 11,271,737 calls, 146,498 different | 20,056,940 calls, 303,930 different | 7,718 | 153 / 0 |
| d_no_input | 94 | 5,976,142 calls, 68,531 different | 28,290,558 calls, 389,064 different | 6,487 | 122 / 0 |
| 1-1 + the directed script, to the first freeze | 103 | 7,178,588 calls, 97,011 different | 7,178,588 calls, 97,011 different | 5,236 | 134 / 0 |
| the same without the ice's execute / draw (287), to the star | 116 | 9,488,000 calls, 123,995 different | 9,488,000 calls, 123,995 different | 6,693 | 168 / 0 |
| 8-4 area 2 (dark) | 122 | 12,945,254 calls, 186,728 different | 12,353,404 calls, 180,076 different | 9,199 | 197 / 0 |
| 5-1, the vine | 109 | 43,117,217 calls, 101,265 different | 43,855,916 calls, 101,265 different | 5,421 | 126 / 0 |
| 5-22, the lifts | 128 | 13,356,809 calls, 171,754 different | 13,338,077 calls, 171,490 different | 9,701 | 144 / 0 |
| the pause menu | 101 | 8,010,498 calls, 107,824 different | 7,991,845 calls, 107,824 different | 8,792 | 121 / 0 |

(Where the totals differ, the two runs got to a different length; the first messages of each
function are logged.)

Every difference message (function, arguments, register / polls / byte and both values) is the
same in the control, in the same order, over the shorter of the two runs; the hashes of the pairs
agree too. So none of these differences comes from a native. What they look like (read from the
functions, not traced one by one): cr / polls / fp scratch left by a first
call that finds work done (an animation already set or stepped: fn_800D4670, fn_800CA5C0,
fn_800CA3F0, fn_800D36E0, fn_800D3B20, fn_800D3BF0, fn_800D56F0, play / calc / calc2 and
fn_800D3830); memory outside the verified range stepped twice (fn_800CA500, fn_800D38A0: the
animations' frames; fn_800D4E90, fn_800D4D80: the joint callbacks turn the matrix they are given;
fn_800CAE70, fn_800CACB0: the display list is written once; fn_800CB5B0, fn_800CCD00: the light's
position); the random generator (fn_800CB230, fn_800CB430, setJumpAnmRand); a rumble or a sound
started twice (shockMotor, fn_800D1260, fn_800D11F0, fn_800D8EA0); a list entered twice
(fn_800D23B0); the collision entered twice (fn_8014ADB0, fn_8014B060).

With fn_8014ADB0 / fn_8014B060 (daPlyIce_c's, which enter its collider) in the list the directed
run stops at the first freeze ("call to 00000000", lr 0x8016C798, as the boss rows saw). The
control stops at the same field with the same counts: the verify's double run, not the code.
Without those two it gets on to the star (frame 6,400) and stops there the same way, again in the
control too. So the P switches and the orchestra, later in the script, have no register verify in
a course; they, and the two ice functions, are covered by the strict A/B (the whole script ran to
its end), the harness and, for part of the P switches, the self-test.

**Self-test** (`RT_GM_SELFTEST=plparts`, from dQuake_c::execute's first call - d_no_input's title
demo; with RT_GM_VERIFY_REGS=1): 123 functions x 300 rounds over random objects and arguments,
46,708 calls (the nested ones counted), 0 different.

**Offline harness** (mine, not committed): all 377, the PowerPC body against the native with every
callee stubbed, random registers / objects / callee results; compared at every call and at the
end: all registers, CR, CTR, CA, the call order and targets, the memory written, the polls.
1,504,979 calls, 1,613 of 1,693 branch points covered, 1 differing: fn_8014A6F0, where the stubbed
allocation returned 0x4C6A9519 - the hardware register area, where the harness compares the order
of the stores; the values stored are the same. An allocation can't return that.

**Reach:** 289 of the 377 run in the game (inputs, courses and the hook), 342 with the self-test.
The other 35 ran only in the offline harness: 21 (deleting) destructors, the control guide's two
(0x800D1190, 0x800D14B0: the pause menu's guide, not opened by my inputs), the straight pole's
point search (0x800D16F0), dPc_c / dPole_ctr_c's 0x800D1F80 and 0x800D2460, the light beam
(0x800CCEB0, 0x800CD060), copyLinkAnm, 0x800D7980, and daPlyIce_c's break (0x8014AE30) and
its background callbacks (0x8014AFC0-0x8014B040: something hitting or riding the ice).

`tools/gm_check_frames.py` and `tools/check_jumptables.py` report nothing. Every changed gm_*.c
compiles for Windows (zig cc -target x86_64-windows-gnu); no Windows binary was linked or run.

## CHANGELOG entry (draft)

- **Stage 6: dol-player-parts - the player's parts, native (377 functions).**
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

## docs/DECOMP.md row (draft)

| dol-player-parts: the player's parts (main program 0x8005D7E0-0x8005E99F, 0x800CA060-0x800CD19F, 0x800D0910-0x800D90BF, 0x8014A6F0-0x8014B2BF: the models, input, HIO, poles, effects, pause, light masks, propeller, quake, player ice - 164 from gm_pf_family.c, 213 recompiled only) | gm_d_player_parts.c | 377 | track B, register-exact, structured; strict A/B (stock inputs, the goal, 9 course runs), regs with a control, self-test plparts; RT_TEST_PLPARTS | **on** | 2026-12-15 (dol-player-parts) |

## Open items

- 35 functions not reached in the game or the self-test (above).
- More than one player in a course was not run: with `RT_TEST_PLAYERS=4` and `RT_WARP` my input got
  no further than the course's start (the world map's sub players did run). So the
  ice's callbacks and several players' lights at once are the harness's only.
- 0x800D0B50 is listed under the symbols' name for it, GXGetTexObjMipMap's twin (the same two
  instructions); here it is PauseManager_c's "disabled" query.
- The class name dPlayerMdl_c and everything marked "(by use)" are descriptions, not symbols.
