# HANDOFF: stage 6, dol-course-flow (dGameCom, dNext_c, dReplayPlay_c, dScoreMng_c, dStageTimer_c, dFlagMgr_c, dGoalManager_c, Pausewindow_c)

Branch `stage6/dol-course-flow`, from main_working c52123d, with a5dfcd8 merged in.
`stage6/dol-bg-collision` is stacked on it and `stage6/dol-yoshi` on that, so the calls between the three
rows link: **merge them in that order** (or only dol-yoshi, which holds all three).

## Extents

All in the new **runtime/gm_d_course_flow.c** (312 functions, 8,456 lines):

| extent | what | functions | reached (count) |
|---|---|---|---|
| 0x800B2C30-0x800B58C0 | dGameCom: random numbers, the display's / messages' / windows' requests to the stage's children, the small scores, the soft lights, the number boxes, the language; its static init | 97 | 53 |
| 0x800BAAC0-0x800BBD10 | the chain link of the chain chomps (its model, the fall, the break); dInfo_c's static init | 8 | 1 |
| 0x800CFBF0-0x800D0610 | dNext_c's deleteInstance / changeScene (the rest of the class is in gm_d_next.c); a list of positions that outlive an area | 11 | 9 |
| 0x800DD770-0x800DE940 | dReplayPlay_c: the title's demos and the hint movies (StartWait, Wait, Play, PlayEnd) | 38 | 24 |
| 0x800E19B0-0x800E45F0 | the scenes' modules, dScoreMng_c, the B-spline and the outline path, the screen's sizes, dStageTimer_c, dCyuukan_c's and dFlagMgr_c (the events) | 59 | 27 |
| 0x8010AF40-0x8010C020 | dGoalManager_c (GOAL_MANAGER): StartWait .. ClearWait | 51 | 35 |
| 0x8015A340-0x8015B930 | Pausewindow_c (PAUSEWINDOW): InitWait .. | 48 | 36 |

**Functions moved:** 10 from gm_pf_family.c (Pausewindow_c's; pure deletions). 302 were recompiled
only. Left where they are: the port's hooks (fn_800B54B0, 800E2580, 800E26F0, 800E27C0 in
rt_aspect.c; startGame 0x800BB780; DoSceneChange 0x800E1E60), the state-ID / state-manager
templates (gm_state_ids.c), dInfo_c (gm_info.c) and dNext_c's other methods (gm_d_next.c).

Names: the symbol map's and NSMBW-Decomp's where its headers have them; the states' from the game's
own strings and tables; "(by use)" where inferred. 2 functions are named by address. Offsets no
header names stay numbers (mostly dGameCom's reads of the stage's layouts).

## Shared-file changes

- runtime/gm_pf_family.c: the 10 functions (bodies and E() lines) removed, 832 lines.
- runtime/gm_d_next.c: its switched-off natives of fn_800CFC60 and fn_800D0100 (listed nowhere, "off:
  not reached") and the #defines only they used removed: the new file defines those entries.
- runtime/hle_funcs.txt: the 10 old lines out, a section of 312 names at the end.
- build.py (before 'rt_plat_win'), build_linux_clang.sh (before rt_plat_linux): gm_d_course_flow.
- tools/gm_prologues.py RANGES: the six ranges that were not covered; runtime/gm_prologue.c regenerated.
- Calls by plain symbol to a function listed now -> its `hle_` entry, in 67 runtime files (the
  boss, en, obj, menu, scene and world map files; no other change in them).

## How it was made

Converted from the recompiled bodies by a script of mine (not committed): each body parsed into a
control-flow graph, the prologue and epilogue folded into `I2_FN`, short-circuit conditions joined,
the graph structured into if / else / for / switch by dominators (no goto anywhere), then named by
data flow (which register holds which object, which address is which global, table or string).

**Offline differential test.** Before any game run every function ran against its PowerPC body over
invented memory, with each callee replaced by the same pseudo-random mock on both sides: the
sequence of calls with their arguments and return addresses, every register at each call's return
and at the end (GPRs, FPRs with both halves, CR, XER, CTR, LR), the memory, and the number of polls
compared. The compare results are also forced at random in half the rounds, to get into branches
random data does not take. 4,000 rounds per function, 1,247,777 calls, and up to 60,000 more
for the functions with branches still untaken: **0 functions different**; 957 of the 960 branch
points taken (the others: two in fn_800D0470's search loop, one in the timer). 210 single edits planted in the three rows' natives: 196 caught,
the rest equivalent or in branches not taken.

## Verification

The user's orig/ + disc, the common environment of tools/ab_inputs/README.md with `RT_DET_UNPACED=1`,
a fresh nand/ per run, build_linux_clang.sh's compiler and flags (zig cc -O2), a pair at a time on two
cores.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 312>`:

| input | extra | fields compared | different |
|---|---|---|---|
| s_stock_quicksave | - | 18,676 | 0 |
| s_stock_1-1 | - | 10,432 | 0 |
| d_no_input | - | 11,934 | 0 |
| the goal | `RT_TEST_POS=5500,4600,-480` | 19,880 | 0 |
| the goal with a pause | `RT_TEST_POS=5500,4600,-480` | 18,072 | 0 |
| the goal with a pause, nearer the pole | `RT_TEST_POS=5500,6300,-480` | 17,106 | 0 |
| the goal inputs on foot (a death) | `RT_TEST_TIME=103` | 20,248 | 0 |
| s_stock_to_course (hurry-up, TIME UP) | `RT_TEST_TIME=12` | 15,559 | 0 |
| course, a chain chomp | `RT_WARP=0,0,0,0 RT_TEST_SPAWN=5700:189:0:160:0:wanwan` | 13,242 | 0 |
| course, a chomp on its stake | `RT_WARP=0,0,0,0 RT_TEST_SPAWN=5600:190:0:128:0:wanwan` | 12,660 | 0 |
| course, 4 players | `RT_WARP=0,0,0,0 RT_TEST_PLAYERS=4` | 20,185 | 0 |
| s_stock_1-1, this branch with 3ea28fb merged | - | 14,191 | 0 |
| s_stock_quicksave, all 952 of the three rows | - | 29,892 | 0 |
| s_stock_1-1, all 952 | - | 20,784 | 0 |
| d_no_input, all 952 | - | 21,360 | 0 |
| the goal, all 952 | `RT_TEST_POS=5500,4600,-480` | 17,271 | 0 |

"All 952": the three rows' functions together, on the build with all three and 3ea28fb merged.
The goal inputs: s_stock_1-1 to 88 s, then `90:004:200000` and a jump every 0.8 s from 92 s; the pause
ones add Plus at 93.3 and 96.5 s. "course" is s_stock_to_course and x_mixed's play from 92 s.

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

**Reach** (`RT_GM_VERIFY=count:` on the goal, the pause, quicksave, no input, the chomp, 4 players, the
time-up and dol-yoshi's runs): **185 of the 312** run, 193 with the self-test.

**Register verify** (`RT_GM_VERIFY=<255: without the constructors, destructors, create, static init and
what allocates or deletes, in 3 batches that do not call each other> RT_GM_VERIFY_REGS=1`):

| run | functions | calls | different: native | different: control |
|---|---|---|---|---|
| the goal, batch 0 (9,600 fields) | 74 | 1,224,990 | 172,688 | 172,688 |
| the goal, batch 1 (9,600 fields) | 16 | 469,627 | 4,239 | 4,239 |
| the goal, batch 2 (9,600 fields) | 1 | 9 | 0 | 0 |

**The control:** the same runs with the PowerPC body as the "native" too (a local build of gm_verify.c,
not committed): the verifier then compares the PowerPC code with itself. Its differences are the
second run's by definition. In every run the counts are the same function by function, and the
logged `DIFFERENT` lines (the first ten of each function) are the same text, values included. So
no difference is the natives'.

What the differences are:
- rndInt, fn_800B2F10 (a float): the generator's seed, which the PowerPC run already advanced
- r5 = 0x9032 against 0x1032 (GetLanguageHBM, DispSizeScale, getGlbPosToLyt, fn_800B4600, 800E28A0): the
  MSR a callee's OSDisableInterrupts reads; the verifier runs the PowerPC version with interrupts off
- fn_800E37D0, fn_800B54C0, ScoreSet: r3 is a counter, a handle or a total the first run already stepped
- fn_800E3930 (dStageTimer_c::execute): r3, its callee's result in the frame where a sound or the
  hurry-up starts (the first run already started it)
- fn_8015AB20: one poll less (the pane lookup's count, another thread's poll in between)

**Self-test** (`RT_GM_SELFTEST=courseflow`, with RT_GM_VERIFY_REGS=1): 42 leaf functions x 300 rounds on a
scratch object: **12,600 calls, 0 different**.

`python3 tools/gm_check_frames.py`: nothing; `python3 tools/check_jumptables.py`: 0 cases running into
default. No "GM_FN: no prologue" in any run.

**Directed test added:** `RT_TEST_TIME=<seconds>` (inert without it): every area's course timer starts at
that many seconds, so the hurry-up and TIME UP come early. It is in fn_800E3930's entry: leave that
function out of an `orig:` list when it is set (the runs above did: 311 listed).

## CHANGELOG entry (draft)

## 2026-12-15 - Claude: stage 6 - the course flow (`gm_d_course_flow.c`)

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

## DECOMP.md row (draft)

| dol-course-flow: dGameCom, the chain link, dNext_c (rest), dReplayPlay_c, dScoreMng_c, the B-spline / outline path, dStageTimer_c, dFlagMgr_c, dGoalManager_c, Pausewindow_c (DOL 0x800B2C30-0x8015B930, 7 extents; 10 from gm_pf_family.c) | gm_d_course_flow.c | 312 | track B, register-exact, structured; offline differential test (1.2 M calls), strict A/B identical (12 inputs), register verify, count 185 / 312, self-test courseflow; RT_TEST_TIME | **on** | 2026-12-15 (dol-course-flow) |

## Open items

1. Not reached by a game run (127): most of dGameCom's requests for other scenes (the display and
   window ones of the credits, the pairing window, the movie messages), the state managers' unused
   virtuals, dReplayPlay_c's StartWait, dGoalManager_c's MessageDisp (a course with a Toad house or
   multiplayer result), the B-spline and the outline path (nothing in these courses rides one), the
   list of positions' add / set. They have the offline test only.
2. Offsets into the stage's layouts and the windows stay numbers: the classes are not in
   NSMBW-Decomp's headers.
3. The chomps' chain link ran only its static init, also with a chomp and its stake spawned: its
   users are the units around it (row dol-koopalings).
