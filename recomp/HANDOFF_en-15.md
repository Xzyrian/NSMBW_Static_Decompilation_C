# HANDOFF: stage 6, en-15 (d_enemiesNP, profiles built at 0x80A8D5F0-0x80A9A490: EN_PUKUPUKU_PARENT .. EN_RULETBLOCK)

Branch `stage6/en-15`, from `main_working` d9802fe (still the latest when pushed). One new file,
`runtime/gm_en_15.c` (374 functions, register-exact, structured).

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The first starts at
EN_PUKUPUKU_PARENT's build 0x80A8D5F0, after en-14's last unit (EN_TOGEPUKU, built at
0x80A888A0); the last ends at 0x80A9B6DF, where en-16's EN_SAKASA_TOGEZO begins. EN_LR_STOP_UP
and EN_LR_STOP_DW are one unit (their builds are adjacent, 0x80A98070 / 0x80A980C0; one class,
vtable 0x80B063B8). EN_REMOCON_TORIMOCHI (0x80A97A50-0x80A97B6F) and EN_ROT_PAKKUN
(0x80A98FF0-0x80A9919F) are small units of their own, each with its own vtable.

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A8D5F0-0x80A8E6DF | EN_PUKUPUKU_PARENT (157) | daEnPukuPukuParent_c (0x80B03DC0) | 2,104 | Move | 20 |
| 0x80A8E6E0-0x80A8FCCF | EN_RAIL_POLY_CHILD (490) | daEnRailPolyChild_c (0x80B03F50; three small vtables 0x80B041D0 / 0x80B04210 / 0x80B04250) | 1,840 | WaitCtParent, Move | 56 |
| 0x80A8FCD0-0x80A9086F | EN_RAIL_POLY_ICE (488) | daEnRailPolyIce_c (0x80B04458; three small vtables 0x80B046E8-0x80B04768) | 1,840 | - | 41 |
| 0x80A90870-0x80A9152F | EN_RAIL_POLY_PARENT (489) | daEnRailPolyParent_c (0x80B04888) | 1,032 | RailMove, RailMoveWait, RailMoveEnd, Drop | 20 |
| 0x80A91530-0x80A926DF | EN_RAIL_POLYGON (487) | daEnRailPoly_c (no vtable in the unit's data) | 1,816 | RailMove, RailMoveEnd, Drop | 28 |
| 0x80A926E0-0x80A939CF | EN_REDRING (495) | daEnRedRing_c (0x80B05088) | 2,048 | Wait, Vanish, Kill | 24 |
| 0x80A939D0-0x80A94DCF | EN_REDCOIN (409) | daEnRedcoin_c (0x80B05488) | 1,704 | Wait, Move, GetDemo, EatOut | 29 |
| 0x80A94DD0-0x80A97A4F | EN_REMOCON_CANNON (294) | daEnRemoconCannon_c (0x80B05998) | 2,912 | Wait, Waken, Control, Fire, FireEnd, Recover | 56 |
| 0x80A97A50-0x80A97B6F | EN_REMOCON_TORIMOCHI (120) | daEnRemoconTorimochi_c (0x80B05E60) | 1,320 | - | 7 |
| 0x80A97B70-0x80A9806F | EN_REVERSE (166) | daEnReverse_c (0x80B06100) | 1,400 | - | 10 |
| 0x80A98070-0x80A9844F | EN_LR_STOP_UP (335), EN_LR_STOP_DW (336) | daEnLrStopUp_c (0x80B063B8) | 1,320 | - | 6 |
| 0x80A98450-0x80A98FEF | EN_LIFT_ROTATION_FULL (421) | daEnRotBlock_c (0x80B06668) | 1,616 | Search, Move | 21 |
| 0x80A98FF0-0x80A9919F | EN_ROT_PAKKUN (337) | daEnRotPakkun_c (0x80B069B8) | 1,416 | - | 8 |
| 0x80A991A0-0x80A9A48F | EN_ROTATION_GHOST (369) | daEnRotarionGhost_c (0x80B06D50) | 2,040 | RotetionMove | 23 |
| 0x80A9A490-0x80A9B6DF | EN_RULETBLOCK (505) | daEnRouletBlock_c (0x80B070D8; a daEnBlockMain_c) | 2,008 | Wait (virtual), HitEnd | 25 |

- 374 functions = every recompiled function in 0x80A8D5F0-0x80A9B6DF except the StateID template
  copies there (`gm_state_ids.c`, shared). The row's "~374".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
  Class names from the StateID strings the static inits register (with the game's own
  spellings: daEnRotarionGhost_c, RotetionMove, daEnRouletBlock_c); the stateless ones made from
  their profiles. NSMBW-Decomp has no source for these units.
- daEnRouletBlock_c is like en-18's white block: StateID_Wait is a virtual state whose PTMFs are
  vtable slots ({0, slot, 0x60} at 0x80B073D0: 0x2EC initialize, 0x2F0 execute, 0x2F4
  finalize; its superID getter returns mNoState); HitEnd has ordinary PTMFs. Named by hand.
- Units with more than one vtable (the rail polygons' child and ice): the main class unprefixed,
  the others `c<n>_vfXX` by slot (they are not fBase_c vtables).
- Courses (sprite data): EN_REDRING and EN_REDCOIN in most courses (1-1's red coins at
  x 4672 .. 4896, 4-1's ring at x 1984); EN_REMOCON_CANNON in the x-26 courses (area 2);
  EN_LR_STOP_UP / _DW in the x-36 courses; EN_RAIL_POLY_PARENT in 3-20, 3-21, 4-4, 5-21, 5-24;
  EN_RULETBLOCK in 1-6 (area 3), 2-3, 3-3, 3-4, 4-24, 5-3, 7-3, 7-21, 8-22, 9-8. No course places
  EN_PUKUPUKU_PARENT, the other rail polygons, EN_REMOCON_TORIMOCHI, EN_REVERSE,
  EN_LIFT_ROTATION_FULL, EN_ROT_PAKKUN or EN_ROTATION_GHOST.

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 19 functions - ten static inits,
  the roulette block's superID getter, and eight of the red coin's (create, execute, draw,
  doDelete, modelSetup, the Wait state's initialize / execute, destructor). Their bodies (with
  their comments) and E() lines deleted, and their 19 lines in hle_funcs.txt's d_enemiesNP
  section. Each body was referenced only by its own E() line (grep). The transliteration's
  comments are kept in the new functions' comments, its names where it had them.
- The other 355 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 19 lines removed from the d_enemiesNP section; a new section at the
  end (374 names, `# track B (stage 6): en-15 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_15` after `gm_en_16`, before
  `rt_plat_win` / `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the 19 functions removed (1,886 lines).
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-16: the recompiled bodies converted by my script (not committed) and restructured (28 skip
flags, no gotos), named by a second script. No converter change was needed in this row.

## Directed tests (inert without their variables)

- `RT_TEST_EN15="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from
  EN_LR_STOP_UP / _DW's execute wrapper (fn_3_F5600, an empty execute: every frame from the start
  of an x-36 course), so in 1-36: `RT_WARP=0,35,0,0`. Used, in two runs:
  `4300:157:0:96:0:pukupuku;4300:490:0:-96:32:test_lift;4350:488:0:64:0:ice;4350:487:0:-64:0:test_lift;4400:421:0:160:0:test_lift;4450:369:0:-160:32:teresa;4500:505:0:48:48:block_roulette;4550:166:0:128:0`
  and `4300:120:0:96:0;4300:337:0:-96:32;4350:409:0:64:32:obj_coin;4350:495:0:-64:32:red_ring;4400:489:0:160:0`
  (all thirteen created).
- `RT_GM_SELFTEST=en15` runs from the same hook. Leave fn_3_F5600 out of an `orig:` list when
  either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags.

Strict A/B (a native run vs `RT_GM_VERIFY=orig:<all 374>`; the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 31,466 | 0 |
| s_stock_1-1 (430 s; its red coins) | 28,284 | 0 |
| d_no_input (300 s) | 22,255 | 0 |
| 1-36, RT_TEST_EN15 (the eight spawns) | 12,043 | 0 |
| 1-36, RT_TEST_EN15 (the five spawns) | 11,781 | 0 |
| 1-36 (the LR stops) | 11,861 | 0 |
| 4-1 at the red ring (RT_TEST_POS=4100,1800,-330) | 11,926 | 0 |
| 1-26 area 2 (the remote-steered cannons) | 13,160 | 0 |
| 3-21 (a rail polygon parent) | 11,646 | 0 |
| 5-24 at the rail polygon parents (RT_TEST_POS=4100,950,-440) | 12,003 | 0 |
| 1-6 area 3 (a roulette block) | 11,902 | 0 |
| 7-3 at the roulette block (RT_TEST_POS=4100,7500,-540) | 11,557 | 0 |

Reach (`RT_GM_VERIFY=count` over the course runs, the spawn runs, s_stock_1-1 and the register
runs): 164 functions; with the self-test, 224 of 374. Not reached: the rail polygon child's and
ice's movement and their small vtables (they need a parent and a rail), the remote cannon's
Waken / Control / Fire / FireEnd / Recover (they need the remote's tilt), the red ring's Vanish /
Kill and the red coin's Move / GetDemo / EatOut (the ring must be passed through), EN_REVERSE's
execute and draw (it deletes itself without its course data), the rotation ghost's hit
callbacks, the roulette block's hit paths.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 374 minus builds,
creates, destructors, static inits, doDeletes, heap / model creation, the ActivePhysics list
functions, the level effects' players and every function that reaches one by a direct call
(rmc_execute, rmc_f59D0, rr_executeState_Wait, rg_executeState_RotetionMove) and the red ring's
and the rotation ghost's executes (their states do) - 277):

| run | functions verified | calls | differences |
|---|---|---|---|
| 1-36, the eight spawns (the Boo-like rotation ghost left out) | 27 | 188 | 3 |
| 1-36, the five spawns | 22 | 54,336 | 100 |
| 4-1 at the red ring | 14 | 2,465 | 202 |
| 1-26 area 2 | 10 | 478,212 | 26,747 |
| 3-21 | 1 | 1 | 0 |
| 1-6 area 3 | 8 | 221 | 208 |
| 5-24 | 5 | 3,783 | 0 |

64 functions verified, 539,206 calls. The differences are in 6 functions, all second-run
artifacts: CR left by m3d's draw-list entry (rr_draw, rmc_draw, rb_draw) and by the animation
bind in rr_initializeState_Wait (m3d's bindAnim, a second bind of the same model), the poll count
of a rail polygon callback, rb_executeState_Wait's f1 (left by the block's callees on the state
the first run changed). The first spawn run stops advancing (the game hangs, as en-17's Boo spawn
did with the register verify on) a little after its spawns, with or without the rotation ghost:
its numbers are up to there. The strict A/B is identical on every course above.

Self-test (`RT_GM_SELFTEST=en15`, 1-36): 85 functions x 300 rounds, 25,500 calls, 0 different.

## CHANGELOG entry (draft)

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

## docs/DECOMP.md row (draft)

| en-15: daEnPukuPukuParent_c .. daEnRouletBlock_c, 16 profiles (d_enemiesNP 0x80A8D5F0-0x80A9B6DF) | gm_en_15.c | 374 | track B, register-exact, structured; strict A/B (stock inputs + 1-36 / 4-1 / 1-26 / 3-21 / 5-24 / 1-6 / 7-3 and spawns), regs, self-test en15; RT_TEST_EN15 |

## Open items

- 150 functions not reached (above): most need a rail and a parent (the rail polygons), the
  remote's tilt (the cannon) or the player passing a red ring.
- Helpers without a transliteration name are by address (`<unit>_fXXXX`); class-own virtuals past
  dEn_c's are vfXXX; the rail polygons' small vtables `c<n>_vfXX`.
- `RT_TEST_EN15` duplicates the other rows' spawn hooks: once one is shared, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
