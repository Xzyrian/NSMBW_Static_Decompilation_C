# HANDOFF: stage 6, obj-10 (the stage objects AC_LIFT_REMOCON_BALANCE_CLINCH .. AC_LIFT_SPINROTATION_SYNC)

Branch `stage6/obj-10`, from `stage6/obj-09` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8083EB00-0x8084E8CF** (from AC_LIFT_REMOCON_BALANCE_CLINCH's build to LIFT_TORIDE_ROLL's, the next row's first), 13 units, all in the new
**runtime/gm_obj_10.c** (362 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8083EB00-0x8083EBCF | AC_LIFT_REMOCON_BALANCE_CLINCH (463) | daLiftRemoconBalanceClinch_c (0x80967F60) | 976 | - | 4 |
| 0x8083EBD0-0x8083FECF | AC_LIFT_REMOCON_SEESAW (460), AC_LIFT_BOSS_REMOCON_SEESAW (509) | daLiftRemoconSeesaw_c (0x809680A4) | 1,376 | 1 | 25 |
| 0x8083FED0-0x80841B3F | AC_LIFT_REMOCON_XLINE (465) | daLiftRemoconXline_c (0x809682C8) | 1,912 | 3 | 35 |
| 0x80841B40-0x8084291F | AC_LIFT_RIDE_HMOVE (432) | daLiftRideHMove_c (0x80968524) | 1,480 | 3 | 19 |
| 0x80842920-0x80844BFF | LIFT_RIDE_OFF (588) | daLiftRideOff_c (0x80968778) | 3,856 | 3 | 54 |
| 0x80844C00-0x8084594F | AC_LIFT_RIDE_VMOVE (457) | daLiftRideVMove_c (0x809689BC) | 1,440 | 3 | 17 |
| 0x80845950-0x808468EF | AC_LIFT_RIDEMOVE (484) | daLiftRideMove_c (0x80968BCC) | 1,424 | 3 | 21 |
| 0x808468F0-0x8084873F | AC_LIFT_SCALES (506) | daLiftScales_c (0x80968E40) | 1,472 | 6 | 41 |
| 0x80848740-0x8084998F | AC_LIFT_SCALES_STEP (507) | daLiftScalesStep_c (0x8096910C) | 1,544 | 4 | 41 |
| 0x80849990-0x8084A4CF | AC_LIFT_SEESAW (458) | daLiftSeesaw_c (0x80969490) | 1,192 | 2 | 18 |
| 0x8084A4D0-0x8084C30F | AC_LIFT_SLIDE_KINOKO (528) | daLiftSlideKinoko_c (0x809696A0) | 1,832 | 8 | 44 |
| 0x8084C310-0x8084DF2F | AC_LIFT_SPINROTATION (503) | daLiftSpinRotation_c (0x80969AB8) | 1,792 | 4 | 29 |
| 0x8084DF30-0x8084E8CF | AC_LIFT_SPINROTATION_SYNC (504) | daLiftSpinRotationSync_c (0x80969D18) | 1,800 | 1 | 14 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daLiftRemoconBalanceClinch_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 151 from gm_bs_bases.c; 211 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 151 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-10, ... d_basesNP, linked 0x8083EB00-0x8084E8CF", with the 362 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_10.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_10.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:509:0:64:32;4810:507:0:96:32;4820:458:0:128:32:test_lift`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 362>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 27,005 | 0 |
| s_stock_1-1 (300 s) | 15,662 | 0 |
| d_no_input (300 s) | 16,472 | 0 |
| the goal recipe (420 s) | 21,847 | 0 |
| course 05-04, entrance 2 (200 s) | 10,933 | 0 |
| course 04-05 (`RT_TEST_POS=4800,1808,-912`) (200 s) | 11,066 | 0 |
| course 06-04, entrance 1 (200 s) | 10,731 | 0 |
| course 01-02, entrance 5 (200 s) | 10,742 | 0 |
| course 02-02, entrance 8 (200 s) | 10,871 | 0 |
| course 08-05 (200 s) | 10,193 | 0 |
| course 01-20, area 3, entrance 8 (200 s) | 10,611 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 362>` on the four stock inputs and the course / spawn runs):
**189 of the 362** run - daLiftRemoconBalanceClinch_c 4 / 4, daLiftRemoconSeesaw_c 22 / 25, daLiftRemoconXline_c 18 / 35, daLiftRideHMove_c 11 / 19, daLiftRideOff_c 43 / 54, daLiftRideVMove_c 9 / 17, daLiftRideMove_c 1 / 21, daLiftScales_c 20 / 41, daLiftScalesStep_c 19 / 41, daLiftSeesaw_c 1 / 18, daLiftSlideKinoko_c 39 / 44, daLiftSpinRotation_c 1 / 29, daLiftSpinRotationSync_c 1 / 14; with the self-test, **252**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=4 3 0 2 | 11 | 322 | 3 |
| RT_WARP=3 4 0 0 RT_TEST_POS=4800 1808 -912 | 32 | 4,773 | 2 |
| RT_WARP=5 3 0 1 | 11 | 101 | 3 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- lro_42c30: f0, a volatile register its matrix callees (applyRotationX / Z) leave; nothing reads it after the return
- lro_43000: a random value it keeps at +0x4F0: the generator (the LCG step 0x19660D / 0x3C6EF35F it passes on) is the one the first run already stepped
- lro_43850: the collider's list link (+0xBBC) that BasicCollider::addToList sets: the first run already put it on the list
- ls_47510: poll counts: the children it creates (createChild) allocate and search, after the first run's
- lsk_executeState_ShrinkMove: poll counts only, as lsk_executeState_StretchMove
- lsk_executeState_StretchMove: poll counts only: the native version calls its callees by their hle_ entries (native loops, not counted), the PowerPC version runs them as PowerPC
- lss_initializeState_Disp: it puts the step on a list (head at 0x8099BB50) and keeps the old head (+0x4F8): after the first run the head is the step itself, so the second run links it to itself
- lss_state_initialize: the same list link (+0x542 of the state's owner; r4, the old head), as lss_initializeState_Disp
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj10`, x_mixed, `RT_WARP=4,3,0,2`): 92 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **27,600 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects AC_LIFT_REMOCON_BALANCE_CLINCH .. AC_LIFT_SPINROTATION_SYNC (obj-10)
daLiftRemoconBalanceClinch_c, daLiftRemoconSeesaw_c, daLiftRemoconXline_c, daLiftRideHMove_c, daLiftRideOff_c, daLiftRideVMove_c, daLiftRideMove_c, daLiftScales_c, daLiftScalesStep_c, daLiftSeesaw_c, daLiftSlideKinoko_c, daLiftSpinRotation_c and daLiftSpinRotationSync_c (d_basesNP, 0x8083EB00-0x8084E8CF) are native: 362 functions in gm_obj_10.c, structured, their states named from the StateIDs; 151 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-10 | gm_obj_10.c: AC_LIFT_REMOCON_BALANCE_CLINCH .. AC_LIFT_SPINROTATION_SYNC, 14 profiles in 13 units (362 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj10 |

## Open items

1. Unreached (110 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daLiftRemoconSeesaw_c 1, daLiftRemoconXline_c 11, daLiftRideHMove_c 4, daLiftRideOff_c 6, daLiftRideVMove_c 5, daLiftRideMove_c 13, daLiftScales_c 10, daLiftScalesStep_c 15, daLiftSeesaw_c 13, daLiftSlideKinoko_c 1, daLiftSpinRotation_c 21, daLiftSpinRotationSync_c 10.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
