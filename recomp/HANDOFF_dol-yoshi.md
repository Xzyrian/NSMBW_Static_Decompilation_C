# HANDOFF: stage 6, dol-yoshi (daYoshi_c, the player's fireballs and iceballs)

Branch `stage6/dol-yoshi`, stacked on `stage6/dol-bg-collision` and `stage6/dol-course-flow` (Yoshi and the
balls call dBc_c and dGameCom): merge those first. From main_working c52123d, with a5dfcd8
merged in.

## Extents

All in the new **runtime/gm_d_yoshi.c** (338 functions, 11,065 lines):

| extent | what | functions | reached (count) |
|---|---|---|---|
| 0x80040920-0x80041860 | daFireBall_Base_c, the fireballs' base class (Move, EatIn, EatNow, Kill) | 43 | 22 |
| 0x8011A410-0x8011B500 | daFireBall_Player_c (PL_FIREBALL) | 25 | 20 |
| 0x801232B0-0x80124C00 | daIceBall_c (ICEBALL): FireMove, Move, EatIn, EatNow, Kill | 39 | 27 |
| 0x8014B2C0-0x801546C0 | daYoshi_c (YOSHI): daPlBase_c's virtuals for him, the states without a rider (AloneWait, BlockOut, DamageRun, StartRideOn), the flutter jump, the tongue (a state machine of its own: EatNone, Eat, EatMouth, EatOut), the fruits and the egg | 231 | 146 |

**Functions moved:** 153 from gm_pf_family.c (all of daYoshi_c's there; pure deletions); 185 were
recompiled only. Left where they are: the port's hook on setRideOnPlayer (0x8014EA30, rt_retro.c) and
the state-manager templates (gm_state_ids.c).

Names: the state IDs and their functions are the game's own strings and tables; the virtuals' come
from daPlBase_c's vtable order in NSMBW-Decomp's d_a_player_base.hpp, daIceBall_c's from its source
order; the symbol map's; "(by use)" where inferred; daPlBase_c's fields as in gm_pl_base.c. 52
functions are named by address.

## Shared-file changes

- runtime/gm_pf_family.c: the 153 functions (bodies and E() lines) removed, 7,086 lines; the header
  comment says where daYoshi_c went.
- runtime/hle_funcs.txt: the 153 old lines out, a section of 338 names at the end; gm_pf_family.c's
  heading reworded.
- build.py (before 'rt_plat_win'), build_linux_clang.sh (before rt_plat_linux): gm_d_yoshi.
- tools/gm_prologues.py RANGES: the ranges that were not covered; runtime/gm_prologue.c regenerated.
- config/symbols.txt: 0x80040BC0's symbol is a template's name (`getStateID__82sStateMgr_c<13dActorState_c,...>CFv`),
  which hle_funcs.txt / a C name can't carry: renamed getStateID__sStateMgr_dActorState_c.
- runtime/gm_py_mng.c: the directed test RT_TEST_POWERUP (below), beside RT_TEST_YOSHI and RT_TEST_LIVES.
- Calls by plain symbol to a function listed now -> its `hle_` entry, in 8 runtime files (gm_d_acpy,
  gm_en_03 / 08, gm_obj_02 / 03 / 04 / 07, gm_yoshi_mdl).

## How it was made

As dol-course-flow (HANDOFF_dol-course-flow.md): a script parses each recompiled body into a control-flow
graph, structures it by dominators with no goto, and names by data flow.

**Offline differential test** (every function against its PowerPC body over invented memory with mocked
callees; calls, arguments, all registers, memory, polls compared): 4,000 rounds per function, 1,352,000
calls, **0 functions different**; of the 1,282 branch points 2 were never taken (one each in fn_8014D2D0
and fn_8014E370). It found one converter bug, in fn_80152130 (a lost pair of parentheses around an "or"
inside an "and"), fixed in the converter.

## Verification

The user's orig/ + disc, the common environment of tools/ab_inputs/README.md with `RT_DET_UNPACED=1`,
a fresh nand/ per run, build_linux_clang.sh's compiler and flags (zig cc -O2), a pair at a time on two
cores.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 338>`:

| input | extra | fields compared | different |
|---|---|---|---|
| course 1-1 on a Yoshi | `RT_WARP=0,0,0,0 RT_TEST_YOSHI=0` | 13,055 | 0 |
| course 3-3 on a Yoshi | `RT_WARP=2,2,0,0 RT_TEST_YOSHI=1` | 13,610 | 0 |
| course 1-1, Fire | `RT_WARP=0,0,0,0 RT_TEST_POWERUP=2` | 14,245 | 0 |
| course 1-1, Ice | `RT_WARP=0,0,0,0 RT_TEST_POWERUP=6` | 13,870 | 0 |
| course 7-2, Ice | `RT_WARP=6,1,0,0 RT_TEST_POWERUP=6` | 14,155 | 0 |
| moves, on a Yoshi, with Goombas and Koopas spawned to eat | `RT_WARP=0,0,0,0 RT_TEST_YOSHI=0 RT_TEST_SPAWN=...` | 13,500 | 0 |
| moves, Fire | the same with `RT_TEST_POWERUP=2` | 12,000 | 0 |
| moves, Ice (*) | the same with `RT_TEST_POWERUP=6` | 8,645 | 0 |
| the goal on a Yoshi | `RT_TEST_YOSHI=2 RT_TEST_POS=5500,4600,-480` | 12,000 | 0 |
| TIME UP on a Yoshi | `RT_TEST_YOSHI=1 RT_TEST_TIME=12` | 10,000 | 0 |
| s_stock_quicksave, all 952 of the three rows | - | 29,892 | 0 |
| s_stock_1-1, all 952 | - | 20,784 | 0 |
| d_no_input, all 952 | - | 21,360 | 0 |
| the goal, all 952 | `RT_TEST_POS=5500,4600,-480` | 17,271 | 0 |

"All 952": the three rows' functions together, on the build with all three and 3ea28fb merged; the runs
from "moves" on list all 952 too, on the build with 90ea254.
"course" is s_stock_to_course and x_mixed's play from 92 s (it runs, jumps and presses 1 in segments: the
tongue, the fireballs); "moves" is a script of crouches, turns,
ground pounds, flutter jumps and tongue / fireball presses from 93 s, with a Goomba or a Koopa spawned
before each press (RT_TEST_SPAWN's hook function fn_2_1B82C0 is not one of these rows', so both runs
spawn the same); the goal is s_stock_1-1 to 88 s, then `90:004:200000` and a jump every 0.8 s.
(*) This run ends at field 8,645 on both sides with "call to 00000000", under m3d::mdl_c::calcWorld from an
enemy's model (fn_800315F0). It ends at the same field, every hash before it the same, with the whole
project in PowerPC (`orig:` with 29,947 names, all but the two hooks' functions): no native causes it. See
the open items.

**Directed test added:** `RT_TEST_POWERUP=<0-6>` (inert without it): player 1's character starts every
stage area with that power-up (0 small, 1 Super, 2 Fire, 3 Mini, 4 Propeller, 5 Penguin, 6 Ice).
No input here picks up a flower, so the balls had never run. (dol-player-parts may want the same
hook: it is 10 lines in gm_py_mng.c's initStage, easy to keep once.)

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

**Reach** (`RT_GM_VERIFY=count:` on the ten runs above): **215 of the
338** run, 237 with the self-test.

**Register verify** (`RT_GM_VERIFY=<295: without the constructors, destructors, create, static init and
what allocates or deletes, in batches that do not call each other> RT_GM_VERIFY_REGS=1`):

| run | functions | calls | different: native | different: control |
|---|---|---|---|---|
| 1-1, Fire, batch 0 (8,500 fields) | 34 | 2,649 | 341 | 341 |
| 1-1, Fire, batch 1 (8,500 fields) | 12 | 957 | 0 | 0 |
| 1-1, Ice, batch 0 (8,500 fields) | 34 | 3,683 | 191 | 191 |
| 1-1, Ice, batch 1 (8,500 fields) | 2 | 191 | 0 | 0 |
| 1-1 on a Yoshi, batch 0 (861 fields) | 49 | 140 | 12 | 12 |
| 1-1 on a Yoshi, batch 1 (5,721 fields) | 19 | 33,007 | 61 | 61 |
| 1-1 on a Yoshi, batch 2 (5,721 fields) | 9 | 2,460 | 16 | 16 |
| 1-1 on a Yoshi, fewer functions, batch 0x (5,541 fields) | 58 | 32,622 | 1,775 | 1,775 |
| 1-1 on a Yoshi, fewer functions, batch 1x (5,721 fields) | 15 | 24,201 | 46 | 46 |

**The control:** the same runs with the PowerPC body as the "native" too (a local build of gm_verify.c,
not committed): the verifier then compares the PowerPC code with itself. Its differences are the
second run's by definition. In every run the counts are the same function by function, and the
logged `DIFFERENT` lines (the first ten of each function) are the same text, values included. So
no difference is the natives'.

The kinds: sound and effect handles (the r3 / r4 / r5 values of Walk, Jump, the balls' hits), timers and
animation frames the first run already stepped, state IDs already changed, poll counts. On a Yoshi the
double run itself breaks the game, in the control exactly as in the native: executeLastPlayer enters the
collider into dCc_c's list twice (the run stops advancing at field 861; as HANDOFF_dol-player.md found
for the player), and a second foot effect ends in a call to 0 (field 5,721). The "fewer functions"
batches leave out executeLastPlayer and the walk and jump states.

**Self-test** (`RT_GM_SELFTEST=yoshi`, with RT_GM_VERIFY_REGS=1, on a Yoshi run): 49 leaf functions x 300
rounds on a scratch object: **14,700 calls, 0 different**.

`python3 tools/gm_check_frames.py`: nothing; `python3 tools/check_jumptables.py`: 0 cases running into
default. No "GM_FN: no prologue" in any run.

## CHANGELOG entry (draft)

## 2026-12-15 - Claude: stage 6 - Yoshi, the fireballs and the iceballs (`gm_d_yoshi.c`)

338 functions native: daYoshi_c whole (the player's virtuals for him, the states without a rider,
the flutter jump, the tongue's state machine, the fruits and the egg), daFireBall_Base_c,
daFireBall_Player_c and daIceBall_c. 153 moved out of the transliteration gm_pf_family.c, which loses
7,086 lines. Tested offline against the PowerPC bodies on 1.35 million calls over invented memory
before any game run.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<all 338>`; register-exact verify): the stock inputs, the goal and 9 directed runs
identical; 215 of 338 reached; self-test `RT_GM_SELFTEST=yoshi` 14,700 calls, 0 different. New:
`RT_TEST_POWERUP=<0-6>` starts player 1 with that power-up.

## DECOMP.md row (draft)

| dol-yoshi: daYoshi_c, daFireBall_Base_c, daFireBall_Player_c, daIceBall_c (DOL 0x80040920-0x801546C0, 4 extents; 153 from gm_pf_family.c) | gm_d_yoshi.c | 338 | track B, register-exact, structured; offline differential test (1.35 M calls), strict A/B identical (10 inputs), register verify, count 215 / 338, self-test yoshi; RT_TEST_POWERUP | **on** | 2026-12-15 (dol-yoshi) |

## Open items

1. Not reached by a game run (123): the balls being eaten (EatIn / EatNow), the iceball in water / lava / poison, Yoshi's BlockOut, SitJump, Slip, Turn, Cloud and Funsui states, the fruits and the egg, the star, the goal's run and the cutscene poses, the pipe's positions, the state managers' unused virtuals. They have the offline test only.
2. **Worth a look:** the crash of the Ice "moves" run above, not investigated further. It may be only the
   test (enemies spawned in a course that doesn't load all they need), or freezing an enemy may crash the
   port in real play. To repeat: `RT_WARP=0,0,0,0 RT_TEST_POWERUP=6` with Goombas and Koopas spawned beside
   the player (RT_TEST_SPAWN, profiles 51 and 54) and iceballs thrown at them.
3. 52 functions named by address; offsets no header names stay numbers.
4. What the register verify leaves out (allocating, deleting) has the strict A/B and the offline test.
