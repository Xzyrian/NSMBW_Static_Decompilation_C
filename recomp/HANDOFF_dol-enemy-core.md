# HANDOFF: stage 6, dol-enemy-core (the rest of dEn_c, dEnBoss_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c)

Branch `stage6/dol-enemy-core`, from main_working 3ea28fb, with main_working 90ea254 merged in (tools/ab_local, rt_det / rt_plat changes: none touch these functions; rebuilt, frame and jump-table checks clean, smoke run fine).

Paused once (the user's request, 2026-12-15) and resumed with the A/B on the user's PC (tools/ab_local). Not done: polishing the names (dEnBoss_c's functions are named by address) and the CFG cross-check other rows did.

## Extents

The DOL's E2 **0x80094E80-0x8009ACA0, 0x8009E670-0x800A2870, 0x800A70B0-0x800A8710**: every function there that was not native yet, 270, now in the new **runtime/gm_d_enemy_core.c**. The 126 "older" ones (natives already on in gm_d_enemy.c, gm_d_enemy_death.c, gm_d_enemy_carry.c, gm_state_ids.c ...) stay where they are; the 40 template instances in the range (sStateID / state-method templates other classes share) are left alone.

| extent | what | new natives | already native (left) | reached by the inputs (count) | + the self-test |
|---|---|---|---|---|---|
| 0x80094E80-0x80098350 | d_enemy: dEn_c (and the dEnFumiProc_c / state-method thunks after it) | 55 | 44 | 43 | 44 |
| 0x80098350-0x8009ACA0 | d_enemy_boss: dEnBoss_c | 122 | 8 | 19 | 79 |
| 0x8009E670-0x8009EAF0 | dEnBoyoMng_c and helpers | 4 | 8 | 3 | 4 |
| 0x8009EAF0-0x8009F5F0 | d_enemy_carry: dEnemyCarry_c | 15 | 8 | 4 | 8 |
| 0x8009F5F0-0x8009F7C0 | dEnCombo_c | 6 | 1 | 5 | 5 |
| 0x8009F7C0-0x800A2870 | d_enemy_death: the hit callbacks, death setters and states, the death sounds | 40 | 31 | 37 | 37 |
| 0x800A70B0-0x800A7DA0 | dEnemyMng_c | 19 | 8 | 6 | 11 |
| 0x800A7DA0-0x800A8710 | d_enemy_state: the ice and eat states | 9 | 18 | 7 | 7 |
| | **total** | **270** | 126 | **124** | **195** |

Unit boundaries from NSMBW-Decomp's slices (reference only; no code taken from it). Names: NSMBW-Decomp's where it has them (about 95 functions: e.g. dEn_c::preExecute, the hitCallback_*, setDeathInfo_*, the death states and sounds, dEnemyCarry_c's states, dEnemyMng_c's), the symbol map's in each comment ("the symbols' X"), the rest by address (`boss_<5 hex>`, `mng_<5 hex>` ...). Each function's comment lists its calls and the globals it reads. Addresses are #defines named from config/symbols.txt; other data `D_<addr>` with section and use; float constants `F_<value>`; sizes EN_SIZE 0x524, EN_CARRY_SIZE 0x528, EN_BOSS_SIZE 0x600 (by use), EN_MNG_SIZE 0x160, BOYO_SIZE 0x40. Field offsets stay numbers.

**Functions moved:** none of the 270 was on before; 79 of them had written-but-off bodies in gm_d_enemy.c (28), gm_d_enemy_carry.c (11) and gm_d_enemy_death.c (40) - those bodies, their GM_HLE entries and the static helpers only they used are removed (the new versions replace them); 191 were recompiled only.

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): dol-enemy-core ...", with the 270 names.
- tools/gm_prologues.py: RANGES + the three extents; runtime/gm_prologue.c regenerated.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_d_enemy_core added.
- runtime/gm_d_enemy.c, gm_d_enemy_carry.c, gm_d_enemy_death.c: the written-but-off entries of these functions and their now-unused static helpers removed; the comments that listed them point to gm_d_enemy_core.c.
- Callers switched to `hle_` entries (wire step, a symbol now listed must be called through its hle entry): plain `<name>_ADDR` calls (185) in gm_boss_01/04/05, gm_d_acpy, gm_en_01..19, gm_obj_02/03/05/12/13/14/15; plain `fn_XXXXXXXX` calls (86) in gm_boss_02/03, gm_en_*, gm_obj_01/02/05/09/13/17, gm_scenes_b. Only the callee's name changed in each.

## How it was made

Converted from the recompiled bodies by a script (prologue / epilogue folded into `I2_FN` or `GM_FRAME`, the frame's LR / non-volatile saves dropped, calls as `BL`, the frame's other stack stores kept), structured by a second one (no gotos: if / else, `for (;;)` with break / continue, 4 functions keep a `skip_<label>` flag where the flow crosses: 0x80095240, 0x80098900, 0x80098B60, 0x800A0B30), then named (lis / addi pairs folded into the named address; `cr_cmp` + branch into `CMPS` / `CMPU` where adjacent). `python3 tools/gm_check_frames.py` and `python3 tools/check_jumptables.py` report nothing.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, zig cc with build_linux_clang's flags; at most four runs in parallel.

**Strict A/B in this session** (before the merge) - native vs the same binary with `RT_GM_VERIFY=orig:<all 270>` (the directed test's: all but beforeExecute__5dEn_cFv, the hook's entry):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (500 s) | 20,547 | 0 |
| s_stock_1-1 (440 s) | 18,235 | 0 |
| d_no_input (440 s) | 19,856 | 0 |
| the goal recipe (stock 1-1 to 88 s, then right + jumps, RT_TEST_POS=5500,4600,-480; the goal, 1-2 started) | 8,875 | 0 |
| Roy's castle (r_castle_roy, RT_WARP=1,23,1,1 RT_TEST_POS=5400,2200,-1590) | 7,511 | 0 |
| 6-6 with fire (x_mixed, RT_WARP=5,5,0,0, powerup fire) | 10,867 | 0 |
| the directed test (below) | 7,987 | 0 (and the two runs' "encore" logs identical, 76 lines) |

**Strict A/B on the user's PC** (tools/ab_local, after the merge; the PowerPC side replaces every stage-6 native):

    A/B job dol-enemy-core-1 - DIFFERS
    stage6/dol-enemy-core at 375fe7c6065f, windows, 33.7 min
      qs       native  32000 fields | vs PowerPC (22296 natives): 32000 fields, 0 differ
      goal     native  12000 fields | vs PowerPC (22296 natives): 12000 fields, 0 differ
      d        native  20000 fields | vs PowerPC (22296 natives): 20000 fields, 0 differ
      roy      native  12000 fields | vs PowerPC (22296 natives): 12000 fields, 0 differ
      tower    native   9000 fields | vs PowerPC (22296 natives): 9000 fields, 0 differ
      encore   native   8000 fields | vs PowerPC (22295 natives): 8000 fields, 2591 differ (0 isolated, 2591 persistent; first at field 5409)
      f1       native  10000 fields | vs PowerPC (22296 natives): 10000 fields, 0 differ

The encore run's difference is the job's, not the code's: with every stage-6 native on the PowerPC side, the stage scene's execute (fn_2_1B82C0, scenes-b) runs as PowerPC code there, and RT_TEST_SPAWN's hook lives in its native entry - the PowerPC run spawns no Goombas (the first difference at field 5409, the first spawn's frame). The in-session A/B (only these 270 on the PowerPC side) was identical with the same hook. Rerun with fn_2_1B82C0 also excluded:

    A/B job dol-enemy-core-2 - IDENTICAL
    stage6/dol-enemy-core at 375fe7c6065f, windows, 5.6 min
      encore   native   8000 fields | vs PowerPC (22294 natives): 8000 fields, 0 differ

So all seven runs are identical at full length. **With RT_TEST_SPAWN, leave fn_2_1B82C0 out of an orig: list.**

**Directed test - RT_TEST_ENCORE=`<frame>:<period>`** (new, inert without the variable): from game frame <frame>, every <period> frames, the first live enemy whose dEn_c::preExecute runs gets the next of 63 cases through its entry point (the hit callbacks with its own mCc and player 1's, the death setters, the stomp / spin / Yoshi jump and score setters, sounds, effects, the combo, the enemy manager's counters, the revival balloon, the ice). r3 / f1 logged ("encore"). A killed enemy is left alone 600 frames. Recipe: `s_stock_to_course.txt`, `RT_TEST_ENCORE=5400:6`, `RT_TEST_SPAWN=` 16 Goombas (`5390+30i:51:0:300+4i:32`, i = 0..15), 180 s. Leave beforeExecute__5dEn_cFv out of an orig: list with it, and fn_2_1B82C0 (the stage scene's execute, where RT_TEST_SPAWN runs).

**Self-test - RT_GM_SELFTEST=encore** (on the first enemy's preExecute, its 0x600 bytes randomised and put back): the 83 leaves (dEnBoss_c's small virtuals and queries, dEnBoyoMng_c, dEnemyCarry_c's throw state, dEnCombo_c's scores, dEnemyMng_c's counters), 300 rounds: **24,900 calls, 0 different**.

**Reach** (`RT_GM_VERIFY=count:<all 270>`: the stock inputs, goal, Roy's castle, 6-6 fire, 2-tower boss room p4, the directed test): **124 of 270**; with the self-test's leaves **195**.

**Register verify** (`RT_GM_VERIFY=<117: the reached ones without the destructors, static inits, allocating / actor-creating ones> RT_GM_VERIFY_REGS=1`), first look only:

| run | functions reached | calls | with differences |
|---|---|---|---|
| the directed test | 88 | 14,456 | 24 |
| Roy's castle | 40 | 6,205 | 5 |

The kinds seen, all where the first (PowerPC) run changes something outside the function's ranges that the second sees: the sound functions (playEnemyDownSound2, spinfumiSE ... : the sound engine's polls, 132 vs 102), the combo counters (calcPlFumiCnt / calcPlComboCnt: r3 2 vs 1, the player's counter counted twice), the state-method thunks fn_80098230 / 80098250 / 800982E0 / 80098300 (the state they call runs twice: +0x210 / +0x21C counters), collisionCallback and the directed test's hit callbacks (the other actor already hit), beforeExecute (the hook runs only in the native: 255 polls vs 0), fn_800983C0 (49 vs 48 polls). Two belonged to the left-out kinds and were in the list by mistake: fn_800984B0 is a deleting destructor (destroys its sound objects, then frees itself: r5 0x9032 vs 0x1032 after the second run) and fn_80098700 makes a heap at +0x524 and loads into it (byte +0x52A of the heap header differs: the heap made twice). Earlier, the static inits fn_8009A320 / 8009F070 / 800A1E20 / 800A82C0 differed the same way (state-ID registration counters). The strict A/B above is identical on every input, these included.

## Open items

- Not reached: dEnemyCarry_c's carry state (needs a carryable enemy picked up), dEnBoss_c's damage paths (a boss beaten), the dieFumi state (stomps go through the enemies' own code), dEnemyMng_c's 0x800A7540-0x800A79A0 helpers, the state-method thunks 0x80098290-0x80098330.
- Polish: dEnBoss_c's names by address; a few `cr_cmp_s` + `if (CR_BIT ...)` pairs the folding left where the compare and the branch are apart.

## CHANGELOG entry (draft)

## 2026-12-15 - Claude: stage 6 - the rest of dEn_c, dEnBoss_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c decompiled (`gm_d_enemy_core.c`)

The enemy base classes' functions that were not native yet: 270 in 0x80094E80-0x8009ACA0, 0x8009E670-0x800A2870 and 0x800A70B0-0x800A8710 (dEn_c's hit callbacks, death setters, death states and sounds, its stomp / spin / Yoshi scores and jumps; dEnBoss_c whole but its 8 older natives; dEnBoyoMng_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c, the ice and eat states). 79 of them had written-but-off bodies in gm_d_enemy*.c, replaced.

- **runtime/gm_d_enemy_core.c** (new): register-exact, structured; names from NSMBW-Decomp's headers where it has them, else by address.
- **RT_TEST_ENCORE**=`frame:period` (new, a directed test): the next of 63 cases on the first live enemy every period frames, through the entry points, in the native and the PowerPC runs alike. Inert without the variable.
- **RT_GM_SELFTEST=encore**: the 83 leaves on random contents.
- Verified: strict A/B identical on 7 inputs (quicksave, 1-1, no input, the goal, Roy's castle, 6-6 with fire, the directed test); self-test 24,900 calls 0 different; reach 124 / 270 (195 with the self-test).

## DECOMP.md row (draft)

| dol-enemy-core: the rest of dEn_c, dEnBoss_c, dEnBoyoMng_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c (DOL 0x80094E80-0x8009ACA0, 0x8009E670-0x800A2870, 0x800A70B0-0x800A8710) | gm_d_enemy_core.c | 270 | track B, register-exact, structured; strict A/B identical (7 runs, local A/B jobs dol-enemy-core-1 / -2), register verify (first look), count 124 / 270, self-test encore (195) | **on** | 2026-12-15 (dol-enemy-core) |
