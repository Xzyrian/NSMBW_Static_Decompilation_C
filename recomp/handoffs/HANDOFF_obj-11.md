# HANDOFF: stage 6, obj-11 (the stage objects LIFT_TORIDE_ROLL .. CASTLE_LUDWIG_BLITZ_MGR)

Branch `stage6/obj-11`, from `stage6/obj-10` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8084E8D0-0x8085CD2F** (from LIFT_TORIDE_ROLL's build to MANHOLE's, the next row's first), 17 units, all in the new
**runtime/gm_obj_11.c** (353 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8084E8D0-0x8084EE0F | LIFT_TORIDE_ROLL (431) | daLiftTorideRoll_c (0x80969E98) | 1,080 | 2 | 13 |
| 0x8084EE10-0x8084F1AF | AC_WAKILIFT (140) | daWakilift_c (0x8096A070) | 936 | - | 4 |
| 0x8084F1B0-0x8084F6AF | AC_WAKILIFT_STEP (472) | daWakiliftStep_c (0x8096A154) | 1,408 | - | 6 |
| 0x8084F6B0-0x80850FFF | AC_LIFT_WATERWHEEL (486) | daLiftWaterWheel_c (0x8096A2A8) | 2,256 | 2 | 42 |
| 0x80851000-0x80851B3F | EN_LIFT_WHEEL (461) | daEnLw_c (0x8096A488) | 1,912 | 1 | 18 |
| 0x80851B40-0x80851ECF | LIFT_ZEN_HAMMER (426) | daLiftZenHammer_c (0x8096A618) | 1,504 | - | 7 |
| 0x80851ED0-0x8085223F | LIFT_ZEN_KAITEN_KANAAMI (428) | daLiftZenKaitenKanaami_c (0x8096A768) | 1,280 | - | 7 |
| 0x80852240-0x8085314F | LIFT_ZEN_KAIHEI (446) | daLiftZenKaihei_c (0x8096A8A8) | 1,424 | 2 | 27 |
| 0x80853150-0x8085429F | LIFT_ZEN_SHIRO (450) | daLiftZenShiro_c (0x8096AC10) | 1,432 | 3 | 35 |
| 0x808542A0-0x80854EFF | LIFT_ZEN_SHIRO_YOGAN (445) | daLiftZenShiroYogan_c (0x8096AE60) | 1,376 | 2 | 26 |
| 0x80854F00-0x808552EF | LIFT_ZEN_SUISYA (427) | daLiftZenSuisya_c (0x8096B158) | 2,192 | - | 7 |
| 0x808552F0-0x8085749F | AC_LIGHT_BLOCK (412) | daLightBlock_c (0x8096B2B8) | 1,776 | 5 | 42 |
| 0x808574A0-0x808581AF | LINE_KINOKO_BLOCK (477) | daLineKinokoBlock_c (0x8096B748) | 1,496 | 3 | 20 |
| 0x808581B0-0x8085944F | LINE_SPIN_LIFT (474) | daLineSpinLift_c (0x8096B95C) | 1,792 | 3 | 26 |
| 0x80859450-0x8085BCBF | LINE_TRAIN (589) | daLineTrain_c (0x8096BBD0) | 5,016 | 4 | 52 |
| 0x8085BCC0-0x8085BDCF | CASTLE_LUDWIG_BLITZ (277) | daCastleLudwigBlitz_c (0x8096BF48) | 1,784 | - | 1 |
| 0x8085BDD0-0x8085CD2F | CASTLE_LUDWIG_BLITZ_MGR (278) | daLudwigFire_c (0x8096BE70) | 960 | 1 | 20 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daWakilift_c, daWakiliftStep_c, daCastleLudwigBlitz_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 45 from gm_bs_bases.c; 308 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 45 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-11, ... d_basesNP, linked 0x8084E8D0-0x8085CD2F", with the 353 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_11.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_11.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:431:0:64:32;4810:472:0:96:32;4820:461:0:128:32:test_lift;4830:277:0:160:32;4840:278:0:192:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 353>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 13,659 | 0 |
| s_stock_1-1 (300 s) | 10,921 | 0 |
| d_no_input (300 s) | 17,240 | 0 |
| the goal recipe (420 s) | 20,410 | 0 |
| course 08-07 (200 s) | 9,893 | 0 |
| course 05-01, entrance 4 (`RT_TEST_POS=4800,5728,-456`) (200 s) | 11,385 | 0 |
| course 06-24, entrance 2 (`RT_TEST_POS=4800,1008,-1344`) (200 s) | 11,213 | 0 |
| course 08-38, entrance 3 (`RT_TEST_POS=4800,3456,-728`) (200 s) | 10,737 | 0 |
| course 07-24, entrance 1 (`RT_TEST_POS=4800,2416,-608`) (200 s) | 8,872 | 0 |
| course 02-05, area 2 (200 s) | 10,539 | 0 |
| course 06-01, entrance 5 (`RT_TEST_POS=4800,5248,-384`) (200 s) | 10,843 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 353>` on the four stock inputs and the course / spawn runs):
**218 of the 353** run - daLiftTorideRoll_c 6 / 13, daWakilift_c 4 / 4, daWakiliftStep_c 5 / 6, daLiftWaterWheel_c 33 / 42, daEnLw_c 1 / 18, daLiftZenHammer_c 6 / 7, daLiftZenKaitenKanaami_c 6 / 7, daLiftZenKaihei_c 18 / 27, daLiftZenShiro_c 21 / 35, daLiftZenShiroYogan_c 13 / 26, daLiftZenSuisya_c 6 / 7, daLightBlock_c 17 / 42, daLineKinokoBlock_c 19 / 20, daLineSpinLift_c 21 / 26, daLineTrain_c 40 / 52, daCastleLudwigBlitz_c 0 / 1, daLudwigFire_c 2 / 20; with the self-test, **273**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=7 6 0 0 | 33 | 108,034 | 11 |
| RT_WARP=4 0 0 4 RT_TEST_POS=4800 5728 -456 | 25 | 3,188 | 6 |
| RT_WARP=5 23 0 2 RT_TEST_POS=4800 1008 -1344 | 19 | 2,761 | 3 |

Every difference but lw_executeState_Move's (open item 3) is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- lt_59620: poll counts: the destructor frees what the first run already freed
- lt_59940: poll counts: loops over state the first run already moved
- lt_59b30: poll counts and the member's float at +0x78, as lt_mvtBCB0_C
- lt_5ab70: f3, a volatile register setPosition (RideableActorCollider) leaves
- lt_calcModel_9bf0: r3, a volatile register setDrawMatrix (a void call) leaves
- lt_execute: the member's float at +0x78 (+0x469 of the train), as lt_mvtBCB0_C
- lt_executeState_Move: f0 (volatile, left by its callees) and poll counts, as lt_59940
- lt_mvtBCB0_C: a float of the member's (+0x78) that the first run already moved (an animation frame)
- lt_mvtBCD8_10: poll counts, as lt_59940
- lt_mvtBCD8_C: the member's float at +0x78, as lt_mvtBCB0_C
- lt_setAnim_9ec0: cr0 / cr1 only (volatile fields), left by its callees
- lw_4fa70: poll counts: its tail callee (lw_thunk_50a00) loops over state the first run already moved, and the native version calls its callees by their hle_ entries (native loops, not counted)
- lw_50330: the collider's list link (+0x4A4) that BasicCollider::addToList sets: the first run already put it on the list
- lw_calcModel_390: r3, a volatile register setDrawMatrix (a void call) leaves
- lw_calcModel_a30: r3, as lw_calcModel_390
- lw_executeState_Move: **not explained**: r29 on return. The native puts r14-r31 back unconditionally (GM_NV_KEEP), so 0x814A3CFC is the value it was called with; the PowerPC version returns 0x45B42D0D (a float, 5765.6) - its epilogue reloads r29 from its frame (+68), which nothing in the function writes, so under the verify something its callees do leaves that word changed. The strict A/B of the same run (the PowerPC version for real) is identical. See the open items
- lw_thunk_50a00: poll counts, as lw_4fa70
- lzk_525a0: f1, which only its tail callee (the anim at +1020, through its vtable) sets: the animation's frame, which the first run already stepped
- lzk_executeState_MoveNormal: f3, as lzk_525a0 (the anim's frame)
- lzk_setAnim_2520: cr0 / cr1 only (volatile fields), left by its callees
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj11`, d_no_input): 82 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **24,600 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects LIFT_TORIDE_ROLL .. CASTLE_LUDWIG_BLITZ_MGR (obj-11)
daLiftTorideRoll_c, daWakilift_c, daWakiliftStep_c, daLiftWaterWheel_c, daEnLw_c, daLiftZenHammer_c, daLiftZenKaitenKanaami_c, daLiftZenKaihei_c, daLiftZenShiro_c, daLiftZenShiroYogan_c, daLiftZenSuisya_c, daLightBlock_c, daLineKinokoBlock_c, daLineSpinLift_c, daLineTrain_c, daCastleLudwigBlitz_c and daLudwigFire_c (d_basesNP, 0x8084E8D0-0x8085CD2F) are native: 353 functions in gm_obj_11.c, structured, their states named from the StateIDs; 45 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-11 | gm_obj_11.c: LIFT_TORIDE_ROLL .. CASTLE_LUDWIG_BLITZ_MGR, 17 profiles in 17 units (353 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj11 |

## Open items

1. Unreached (80 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daLiftTorideRoll_c 1, daWakiliftStep_c 1, daLiftWaterWheel_c 4, daEnLw_c 16, daLiftZenHammer_c 1, daLiftZenKaitenKanaami_c 1, daLiftZenKaihei_c 1, daLiftZenShiro_c 4, daLiftZenShiroYogan_c 3, daLiftZenSuisya_c 1, daLightBlock_c 22, daLineSpinLift_c 2, daLineTrain_c 6, daCastleLudwigBlitz_c 1, daLudwigFire_c 16.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. **daLiftWaterWheel_c::executeState_Move (0x80850720), r29 under the register verify - not explained.** The PowerPC version returns r29 = 0x45B42D0D where it was called with 0x814A3CFC (the native returns the entry value: GM_NV_KEEP). The PowerPC epilogue reloads r29 from its frame + 68, which the function itself never writes; its callees are cvtSndObjctPos, fn_801995A0, the state change through the vtable, and this row's lw_504d0 (by its hle_ entry, a GM_FN frame below). The strict A/B of that course is identical, so nothing the game keeps sees it; worth a look if another row's verify shows a non-volatile register.
4. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
