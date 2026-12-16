# HANDOFF: stage 6, dol-bg-collision (dBc_c, the tilemaps' drawing, m3d::capture_c, the stage camera, dCc_c / dRail_c (rest), BG_GM)

Branch `stage6/dol-bg-collision`, stacked on `stage6/dol-course-flow` (its calls to dGameCom link to
that file): merge that one first. From main_working c52123d, with a5dfcd8
merged in.

## Extents

All in the new **runtime/gm_d_bg_collision.c** (302 functions, 18,991 lines):

| extent | what | functions | reached (count) |
|---|---|---|---|
| 0x80043430-0x80044940 | two object base classes whose top players stand on (StandOnTopCollider) | 21 | 4 |
| 0x8006CF40-0x80076BB0 | dBc_c, an actor against the background: the foot, head and wall sensors against the tiles and against the collision objects (dBg_ctr_c), slopes, pipes, vines, poles, the wire nets, water; the static queries every actor uses (checkGround, checkTenjou, checkWall, checkWater) | 116 | 107 |
| 0x80084690-0x8008C200 | the tilemaps' random tiles and drawing, a tile's change (a block hit, a coin), the light blocks' texture, m3d::capture_c and the background renderers, the stage camera | 126 | 67 |
| 0x8008C200-0x8008DED0 | dCc_c, an actor against an actor: the circle and trapezoid tests, isHit, isHitAtDmg, isInside (the rest is in gm_d_cc.c) | 18 | 9 |
| 0x800D90C0-0x800D9760 | dRail_c: set, calcNextPoint, calcTargetPos, calcSpeed, execute, checkArrive and its destructor (getRailInfoP is in gm_d_rail.c) | 7 | 0 |
| 0x801546C0-0x80156EA0 | BG_GM, the background's actor (create, execute, draw, the BG's panels) | 14 | 12 |

The row says 303: fn_800768D0 was already taken by dol-bg. **Functions moved:** 9 from gm_pf_family.c
(BG_GM's; pure deletions); 293 were recompiled only. Left where they are: the port's hooks
(LoadAnimTile 0x80087B60 in rt_lyt.c, fn_80154F60 in rt_menu.c) and what gm_d_cc.c, gm_bg.c,
gm_d_rail.c and gm_state_ids.c have.

Names: the symbol map's, NSMBW-Decomp's headers (d_bc.hpp, d_cc.hpp, d_rail.hpp, d_bg_ctr.hpp) and the
order of its d_cc.cpp / d_rail.cpp; "(by use)" where inferred. 161 functions are named by address
(the sensors' inner steps, the renderers), each with its calls and globals in its comment. Offsets
no header names stay numbers.

## Shared-file changes

- runtime/gm_pf_family.c: the 9 functions (bodies and E() lines) removed, 639 lines.
- runtime/gm_d_cc.c: five switched-off natives (fn_8008C4B0, 8008C4C0, 8008C590, 8008CDA0, 8008CF80) and the
  bodies and #defines only they used removed, the header comment reworded.
- runtime/gm_d_rail.c: six switched-off natives (fn_800D9130, 9290, 9370, 9420, 9560, 96D0) and the bodies
  and #defines only they used removed (getRailInfoP stays), the header comment reworded.
  (These were written but never listed, "no rail rides in the test runs"; the new file defines those
  entries.)
- runtime/hle_funcs.txt: the 9 old lines out, a section of 302 names at the end.
- build.py (before 'rt_plat_win'), build_linux_clang.sh (before rt_plat_linux): gm_d_bg_collision.
- tools/gm_prologues.py RANGES: the ranges that were not covered; runtime/gm_prologue.c regenerated.
- Calls by plain symbol to a function listed now -> its `hle_` entry, in 47 runtime files (the bosses,
  en, obj, gm_d_acpy, gm_pl_base, gm_d_bg and a few more; no other change in them).

## How it was made

As dol-course-flow (HANDOFF_dol-course-flow.md): a script parses each recompiled body into a control-flow
graph, structures it by dominators with no goto, and names by data flow.

**Offline differential test** (every function against its PowerPC body over invented memory with mocked
callees; calls, arguments, all registers, memory, polls compared): 4,000 rounds per function, 1,207,326
calls, plus 60,000 rounds for the eight functions with branches still untaken (474,265 calls): **0
functions different**. Of the 3,081 branch points 5 were never taken, two of them dead code the compiler
left in checkLink (after an unconditional branch). It found one converter bug, in fn_8006D460 (a
lost pair of parentheses around an "or" inside an "and"), fixed in the converter.

## Verification

The user's orig/ + disc, the common environment of tools/ab_inputs/README.md with `RT_DET_UNPACED=1`,
a fresh nand/ per run, build_linux_clang.sh's compiler and flags (zig cc -O2), a pair at a time on two
cores.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 302>`:

| input | extra | fields compared | different |
|---|---|---|---|
| s_stock_quicksave | - | 28,260 | 0 |
| s_stock_1-1 | - | 16,585 | 0 |
| d_no_input | - | 21,976 | 0 |
| the goal | `RT_TEST_POS=5500,4600,-480` | 17,589 | 0 |
| course 1-2 from the pipe | `RT_WARP=0,1,1,1` | 14,396 | 0 |
| course 7-2 (water) | `RT_WARP=6,1,0,0` | 14,169 | 0 |
| course 1-castle | `RT_WARP=0,23,0,0` | 13,496 | 0 |
| course 1-tower | `RT_WARP=0,21,1,1` | 13,986 | 0 |
| course 4-2 | `RT_WARP=3,1,0,0` | 14,001 | 0 |
| course, 4 players | `RT_WARP=0,0,0,0 RT_TEST_PLAYERS=4` | 18,048 | 0 |
| s_stock_1-1, this branch with 90ea254 merged | - | 12,000 | 0 |
| s_stock_quicksave, all 952 of the three rows | - | 29,892 | 0 |
| s_stock_1-1, all 952 | - | 20,784 | 0 |
| d_no_input, all 952 | - | 21,360 | 0 |
| the goal, all 952 | `RT_TEST_POS=5500,4600,-480` | 17,271 | 0 |

"All 952": the three rows' functions together, on the build with all three and 3ea28fb merged.
"course" is s_stock_to_course and x_mixed's play from 92 s; the goal is s_stock_1-1 to 88 s, then
`90:004:200000` and a jump every 0.8 s from 92 s.

**On the user's PC** (tools/ab_local, every stage-6 native against the PowerPC code): dol-yoshi at 536bb22,
the three rows with 90ea254 merged. After it only the handoffs and main_working's a5dfcd8 (tools/ab_local,
CHANGELOG) came in. yoshi, ice and timeup leave out their hook's function (fn_2_1B82C0, fn_800E3930).

```
A/B job dol-yoshi-stack-1 - IDENTICAL
stage6/dol-yoshi at 536bb2228557, windows, 65.1 min
  qs       native  32000 fields | vs PowerPC (22978 natives): 32000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (22978 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (22978 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (22978 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (22978 natives):  9000 fields, 0 differ
  yoshi    native  13000 fields | vs PowerPC (22977 natives): 13000 fields, 0 differ
  ice      native   8600 fields | vs PowerPC (22977 natives):  8600 fields, 0 differ
  fire     native  12000 fields | vs PowerPC (22978 natives): 12000 fields, 0 differ
  c7-2     native  12000 fields | vs PowerPC (22978 natives): 12000 fields, 0 differ
  c1-2     native  12000 fields | vs PowerPC (22978 natives): 12000 fields, 0 differ
  pause    native  11000 fields | vs PowerPC (22978 natives): 11000 fields, 0 differ
  timeup   native   9000 fields | vs PowerPC (22977 natives):  9000 fields, 0 differ
```

**Reach** (`RT_GM_VERIFY=count:` on the goal, no input, five courses and dol-yoshi's runs): **199 of the 302** run, 216
with the self-test.

**Register verify** (`RT_GM_VERIFY=<252: without the constructors, destructors, create, static init and
what allocates or deletes, in 5 batches that do not call each other> RT_GM_VERIFY_REGS=1`):

| run | functions | calls | different: native | different: control |
|---|---|---|---|---|
| 1-2 from the pipe, batch 0 (9,000 fields) | 68 | 197,130 | 20,419 | 20,419 |
| 1-2 from the pipe, batch 1 (9,000 fields) | 32 | 104,115 | 8,683 | 8,683 |
| 1-2 from the pipe, batch 2 (9,000 fields) | 27 | 672,412 | 55,568 | 55,568 |
| 1-2 from the pipe, batch 3 (9,000 fields) | 10 | 556,703 | 247,596 | 247,596 |
| 1-2 from the pipe, batch 4 (9,000 fields) | 2 | 10,317 | 0 | 0 |
| 1-tower, batch 0 (9,000 fields) | 59 | 273,192 | 10,643 | 10,643 |
| 1-tower, batch 1 (9,000 fields) | 32 | 142,413 | 8,420 | 8,420 |
| 1-tower, batch 2 (9,000 fields) | 20 | 136,973 | 17,088 | 17,088 |

**The control:** the same runs with the PowerPC body as the "native" too (a local build of gm_verify.c,
not committed): the verifier then compares the PowerPC code with itself. Its differences are the
second run's by definition. In every run the counts are the same function by function, and the
logged `DIFFERENT` lines (the first ten of each function) are the same text, values included. So
no difference is the natives'.

The kinds: the random tiles' generator (randomise*, fn_80086D10 / 80086EC0 / 80086FE0, 80086B20: the seed moved
on), list links and counters the first run already stepped (checkLink, fn_8008A2E0 / 8008A5E0 / 8008B030), GX's
shadowed registers (fn_80089B80, 80154D50, 8008A070), interpolations that take a step each call (fn_80089B60),
the sensors on a position the first run already corrected (checkBgPlr, checkFootEnm, fn_8006DFC0, 8006E490,
8006F3E0, 80074470), and poll counts.

**Self-test** (`RT_GM_SELFTEST=bgcollision`, with RT_GM_VERIFY_REGS=1): 32 leaf functions x 300 rounds on a
scratch object: **9,600 calls, 0 different**.

`python3 tools/gm_check_frames.py`: nothing; `python3 tools/check_jumptables.py`: 0 cases running into
default. No "GM_FN: no prologue" in any run.

## CHANGELOG entry (draft)

## 2026-12-15 - Claude: stage 6 - collision and the rest of the background (`gm_d_bg_collision.c`)

302 functions native: dBc_c, every actor's collision with the background (the foot, head and wall
sensors against tiles and collision objects, slopes, pipes, vines, poles, nets, water, and the
static queries), the tilemaps' drawing and tile changes, m3d::capture_c and the background
renderers, the stage camera, the rest of dCc_c's shape tests, dRail_c but its lookup, the objects
with a StandOnTopCollider, BG_GM. 9 moved out of gm_pf_family.c; 11 natives written earlier but
never switched on (gm_d_cc.c, gm_d_rail.c) replaced. Tested offline against the PowerPC bodies on 1.7
million calls over invented memory before any game run.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<all 302>`; register-exact verify): the stock inputs, the goal and 7 directed runs
identical; 199 of 302 reached; self-test `RT_GM_SELFTEST=bgcollision` 9,600 calls, 0 different.

## DECOMP.md row (draft)

| dol-bg-collision: dBc_c, the tilemaps' drawing, m3d::capture_c and the background renderers, the stage camera, dCc_c / dRail_c (rest), BG_GM, the StandOnTopCollider objects (DOL 0x80043430-0x80156EA0, 6 extents; 9 from gm_pf_family.c) | gm_d_bg_collision.c | 302 | track B, register-exact, structured; offline differential test (1.7 M calls), strict A/B identical (11 inputs), register verify, count 199 / 302, self-test bgcollision | **on** | 2026-12-15 (dol-bg-collision) |

## Open items

1. Not reached by a game run (103): the stand-on-top objects (21: only their static parts run), dRail_c (no rail ride in these courses), dCc_c's trapezoid tests, the random tiles of the shore / ghost house / ice tilesets, the belts and the slide, the stage camera's and the renderers' setters and destructors, the broken blocks' pieces. They have the offline test only.
2. The 161 functions named by address: mostly the inner steps of dBc_c's sensors (the symbol map and
   NSMBW-Decomp have no names for them) and the renderers.
3. What the register verify leaves out (allocating, deleting) has the strict A/B and the offline test.
