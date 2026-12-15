# HANDOFF: stage 6, dol-player (dAcPy_c, the player: 0x80126510-0x8014A6F0)

Branch `stage6/dol-player`, from `main_working` ec055b2, with the latest `main_working` (276ae1f,
the scheduled merge with dol-player-base and the bosses) merged in. One new file,
`runtime/gm_d_acpy.c` (437 functions, register-exact, structured, no gotos).

## Extents

d_a_player.cpp's .text: 0x80126510-0x8014A6F0 (0x241E0 bytes, NSMBW-Decomp's slice 0x11FED0-0x1440B0
shifted by 0x80006640 for this unit). 604 functions in the range:

| | functions | where |
|---|---|---|
| already native before this row | 167 | gm_d_player.c (152), the StateID template copies in gm_state_ids.c (8), rt_retro.c's hooks (7) - they stay where they are |
| transliterated (gm_d_player_conv.c) | 224 | moved to gm_d_acpy.c |
| recompiled only | 213 | new in gm_d_acpy.c |

- Class: dAcPy_c, sizeof 11,528 (0x2D08: `PY_SIZE`, each method's verify range). Its StateIDs are
  in .bss, 64 bytes each from 0x80375C30 in NSMBW-Decomp's STATE_DEFINE order (the virtual ones,
  Walk .. Cloud and DemoDown, are referenced 4 bytes lower: `STATE_WALK` = 0x80375C2C).
- Names: the 224 moved functions keep the transliteration's names and comments; 198 of the 213
  new ones are named by aligning the range with NSMBW-Decomp's d_a_player.cpp order (reference
  only, nothing copied), 12 by use (the constructor, create, setSceneChangeInfo,
  setCarryPlayerMode_Fire / _Crouch, initRideSpinMove / endRideSpinMove, getRidePlayer,
  getSandSinkRate, setPressBgDamage, daPyMng_c::getCourseInPlayerModelType,
  setHipAttackOnEnemy), and 3 stay "(by use)": a thunk to getBgPointData (0x80147BC0), the
  static destructor of the two dAcPy_HIO_Speed_c (0x8014A320) and an empty class's deleting
  destructor (0x801446A0). Five functions keep NSMBW-Decomp's names, which are their PAL
  addresses (fn_801395a0, fn_80143060, fn_80143220, fn_80145fd0, fn_80146e40); 0x80127600 is
  NSMBW-Decomp's fn_80127740 (named setJumpTakeOffAnm here, by use).
- Fields: the player's fields known from gm_d_player.c / gm_d_player_base.c (PL_*, PY_*, AC_*)
  are named; the rest stay numeric. Addresses are named (StateIDs, the HIO tables, the
  managers' instances, rodata floats `F_<value>`), or `D_<addr>` "(by use)".

## Functions moved

- From `runtime/gm_d_player_conv.c`: 224 bodies with their comments and their E() lines (23,189
  lines, pure deletions), and their 224 lines in hle_funcs.txt's conv section.
- Nothing else in runtime/ owned the range.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 224 lines removed from the gm_d_player_conv.c section; a new
  section at the end (437 names, `# track B (stage 6): dol-player ...`). Merged with
  dol-player-base's removals from the same section (each side only removed lines; checked
  against the merge base: the result is exactly base - both removals + both new sections).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_d_acpy` before `rt_plat_win` / `rt_plat_linux`.
- `runtime/gm_d_player_conv.c`: the 224 functions removed (above).
- Calls by plain symbol to the 213 newly listed functions now use `hle_` (59 call sites):
  gm_d_player.c 3, gm_en_01.c 10, gm_en_02.c 8, gm_en_08.c 2 (`stunPlayer_80137510` /
  `unstunPlayer_80137650`), gm_en_15.c 5, gm_en_18.c 7, gm_en_19.c 5, gm_obj_03.c 5,
  gm_obj_10.c 1, gm_obj_11.c 1, gm_obj_12.c 4, gm_obj_14.c 1, gm_obj_18.c 3, gm_boss_05.c 4.
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).

## How it was made

A script of my own (not committed) converted the recompiled bodies (out/recomp_*.c): prologue
and epilogue replaced by I2_FN / GM_FN + GM_NV_KEEP (no savegpr, no late frames, no framed tail
calls in the range), calls as BL (to `hle_` for every listed function), r14-r31 writes as NV_R,
the stack through `sp`, then structured (Ramsey's "Beyond Relooper": blocks for merge points,
`for (;;)` loops with GM_LOOP() on every back edge, 82 skip flags for the forward jumps out of
nested code, the jump tables as `switch (ctx->ctr)` with every case ending in break or return -
check_jumptables.py: 0). No irreducible flow; no gotos. Then the names (a register's lis / addi
pair tracked through straight-line code; the player's fields through the registers that hold r3).

## Verification

Common environment (tools/ab_inputs/README.md), a fresh copy of the pristine nand/ per run, the
build from build_linux_clang.sh. Strict A/B: a native run vs the same binary with
`RT_GM_VERIFY=orig:@<all 437>`, the .hash files compared over the shorter length.

On the merged build (276ae1f + this row):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (1,000 s) | 89,169 | 0 |
| s_stock_1-1 (1,000 s) | 89,659 | 0 |
| d_no_input (900 s) | 86,062 | 1 single field (55,803) |
| the goal recipe (900 s) | 83,398 | 0 |
| 1-1 on Yoshi (s_stock_to_course + x_mixed, RT_WARP=0,0,0,0 RT_TEST_YOSHI=0) | 78,771 | 0 |

Self-test on the merged build: 3,300 calls, 0 different. These ran 4 at a time at low priority.

Before the merge (ec055b2 + this row, long runs):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (1,500 s) | 47,723 | 13 single fields |
| s_stock_1-1 | 49,642 | 18 single fields |
| d_no_input | 50,478 | 19 single fields |
| the goal recipe | 49,757 | 19 single fields |
| 7-2 (s_stock_to_course + x_mixed, RT_WARP=6,1,0,0) | 14,662 | 9 single fields |
| 3-3 (RT_WARP=2,2,0,0) | 14,307 | 5 single fields |
| 1-2 from the pipe (RT_WARP=0,1,1,1) | 12,465 | 3 single fields |
| 2-tower, the boss room (RT_WARP=1,21,2,0) | 11,868 | 7 single fields |
| 4-2 (RT_WARP=3,1,0,0) | 15,685 | 6 single fields |
| 1-3 (RT_WARP=0,2,0,0) | 15,989 | 3 single fields |
| 1-1 on Yoshi (RT_TEST_YOSHI=0) | 13,181 | 4 single fields |
| 1-1 with 4 players (RT_TEST_PLAYERS=4) | 21,057 | 10 single fields |

**The single fields are noise, not this row:** each is one field whose hash differs and the next
one agrees again, at different fields in every run. Two native runs of the same binary differ
the same way (s_stock_1-1: 3 single fields in 13,899), and the memory dumps
(`RT_DET_DUMP_AT` + `RT_DET_DUMP_MEM`, tools/memdiff.py) of a native and an orig run are
identical at fields 8,298 and 10,000 of s_stock_1-1 (0 words). They appeared with the machine
heavily loaded (another worker's runs plus up to 20 of mine); my first, shorter A/B on a
quieter machine had none (s_stock_quicksave 12,390, s_stock_1-1 13,375, d_no_input 14,546, the
goal 12,610 fields: 0 different). I did not find what the hash reads mid-write (the hash
covers all of MEM1 / MEM2 but the live stacks; a host thread writing guest memory during it
would do it).

**Reach** (`RT_GM_VERIFY=count:<all 437>`, the stock inputs, the 8 courses above and a sweep of
80 courses - worlds 1-8, levels 1-6, ghost house, tower, castle, airship, x_mixed after the
course start): **209 of 437**. Not reached (228), mostly states the scripted inputs never enter:
the vine / net climbing (Vine*, the net punch and roll), the ropes (TarzanRope*), the poles
(Pole*), hanging (Hang*), the ledge sidle (Kani*), the penguin slide and swim, the cannon /
block / Kani / ride-off jumps, Quake, ElecShock, IceDamage, the Lakitu cloud, eating and being
eaten on Yoshi (PlayerEat, DemoEatDie), Bowser Jr.'s clown car (JrCrown), the door / vine /
cannon demos (DemoOutDoor, DemoInVine, DemoDokanCannon, DemoCannonWarp), carrying players,
setStar / setForcedDamage / setCannonJump, the static destructor and the thunk. The x_mixed
input dies early in most courses (back to the map), so a sweep adds little: 15 functions over
the stock inputs. They need directed tests or recorded play (open items).

**Self-test** (`RT_GM_SELFTEST=acpy`, s_stock_quicksave; runs once from executeState_Walk's
entry): the 11 functions that work on the player alone (no calls, no switch, every load and
store through r3 or the stack): getHangBcOffsetY, setKaniHangStartEffect,
setTarzanRopeActionHasigoMove, getSandSinkRate, daPyMng_c::getCourseInPlayerModelType,
setChukanPowerUpEffect and five state finalizes / initializes; the player filled with random
words, 300 rounds: **3,300 calls, 0 different** (before and after the merge).

**Register verify** (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`, s_stock_1-1, the goal recipe,
1-1 on Yoshi, 1-1 with 4 players, 2-tower, 4-2). The list is the 437 minus the constructor,
the destructor, create, the static init and the HIO destructor (433), split into batches no two
of which call each other directly (a verified call verifies each nested one: 2^depth runs).
- With all 433, the second run of executeLastPlayer links the player's collider into dCc's list
  a second time and the game hangs at the title's first frame; with it out, the double runs of
  the functions that create or move effects (setXxxEffect, the crouch slide's smoke in
  CrouchActionGround, DemoDown, the balloon) corrupt mEf's level effects and the game ends with
  "call to 00000000" in mEf::levelEffect_c (lr 0x8016C798) or 0x80269C90. So: the 58 that reach
  an effect directly were left out, and the runs that still met one (the effects reached through
  daPlBase_c's methods) counted only up to that point.
- **107 functions, 4,489,219 calls; 54 functions 0 different.** The differences are second-run
  artifacts: poll counts (the sound / effect / model calls inside run twice), r3 / r5 a pool slot
  or handle further on (the sounds' handles, the animation binds, the lives count
  initPlayerDownCommon decrements), the byte at + 0xDFA / + 0xDFE (a random voice / animation
  pick: the second run draws the RNG's next number - r7 shows the RNG state in setJumpTakeOffAnm),
  counters a nested call bumps (+ 0x9BF, + 0x20EB, + 0x2B0B, + 0x287B, __sinit's StateID
  numbers), the collider links (+ 0x158 / + 0x15A / + 0x25C, executeLastPlayer and 0x801450A0),
  and the values nested calls leave after seeing the first run's changes (f2 / f3 at the end of
  executeState_Jump, + 0x810 in executeState_Swim). No difference is in code that runs once and
  touches the player only; the strict A/B, with no double runs, is the check for these.

Checkers on the merged tree: `tools/gm_check_frames.py` clean, `tools/check_jumptables.py`
0 cases running into default.

## CHANGELOG entry (draft)

- **Stage 6: dol-player - dAcPy_c, the player, decompiled (437 functions).**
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

## docs/DECOMP.md row (draft)

| `dAcPy_c` - the player: actions, states, power-ups, Yoshi, carrying, demos (stage 6, dol-player) | `gm_d_acpy.c` | **437 on** (all of d_a_player.cpp's not native elsewhere, 0x80126510-0x8014A6F0) | 2026-12-14: strict A/B memory identical (s_stock_quicksave / s_stock_1-1 / d_no_input / goal ~50k fields each, 8 courses); self-test 11 x 300; register-exact verify 107 functions (4.49 M calls, second-run artifacts only); 209 of 437 reached |

## Open items

- **228 functions not reached** by any input (list above): they are register-exact conversions
  of the recompiled code and the transliteration, structured by the same script as the 209
  that are verified, but no run has executed them. A directed test that puts the player on a
  vine, a rope, a pole, a ledge, in the penguin suit or at a door (RT_TEST_POS in a course that
  has one) or recorded play would cover most.
- Register verify of the effect-reaching functions needs a verifier that also restores mEf's
  effect lists (or a way to run the second call with effects off); the strict A/B covers them.
- The hash's single-field noise under load (above): worth a look in rt_det.c, not this row's.
- Fields beyond those gm_d_player*.c names stay numeric; the five PAL-address names from
  NSMBW-Decomp could get real names.
