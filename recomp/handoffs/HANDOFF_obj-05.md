# HANDOFF: stage 6, obj-05 (the stage objects FLOOR_JR_A .. HAMMER)

Branch `stage6/obj-05`, from `stage6/obj-04` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x807F0DB0-0x807FD83F** (from FLOOR_JR_A's build to HANA_MOUNTAIN's, the next row's first), 15 units, all in the new
**runtime/gm_obj_05.c** (359 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807F0DB0-0x807F195F | FLOOR_JR_A (300) | daFloorJrA_c (0x8095AA78) | 2,216 | 3 | 24 |
| 0x807F1960-0x807F1A0F | FLOOR_JR_B (301) | daFloorJrB_c (0x8095AECC) | 2,216 | - | 2 |
| 0x807F1A10-0x807F2D3F | FLOOR_JR_C (302) | daFloorJrC_c (0x8095B1A0) | 1,704 | 2 | 31 |
| 0x807F2D40-0x807F4EDF | FLOOR_JR_C_MGR (303) | daFloorJrCMgr_c (0x8095B4F4) | 1,280 | 1 | 64 |
| 0x807F4EE0-0x807F50DF | FLYDOKAN_DOWN (218) | daFlydokanDown_c (0x8095B878) | 1,376 | - | 5 |
| 0x807F50E0-0x807F53AF | FLYDOKAN_LEFT (219) | daFlydokanLeft_c (0x8095B968) | 1,376 | - | 4 |
| 0x807F53B0-0x807F55BF | FLYDOKAN_RIGHT (220) | daFlydokanRight_c (0x8095BA58) | 1,376 | - | 4 |
| 0x807F55C0-0x807F579F | FLYDOKAN_UP (217) | daFlydokanUp_c (0x8095BB48) | 1,376 | - | 3 |
| 0x807F57A0-0x807F70CF | FOO_BALL (333) | daFooBall_c (0x8095BC88) | 2,000 | 7 | 43 |
| 0x807F70D0-0x807F7A9F | FREEFALL (491) | daFreefall_c (0x8095C140) | 1,136 | 2 | 19 |
| 0x807F7AA0-0x807F8A6F | AC_FREEZER (565) | daFreezer_c (0x8095C308) | 3,496 | 2 | 37 |
| 0x807F8A70-0x807FB4AF | GABON_ROCK (374) | daGabonRock_c (0x8095C748) | 1,824 | 8 | 50 |
| 0x807FB4B0-0x807FC75F | AC_GEAR_GYRATION (612) | daGearGyration_c (0x8095CB48) | 3,200 | 2 | 46 |
| 0x807FC760-0x807FCBAF | AC_GROUPID (40) | daGroupid_c (0x8095CCF4) | 920 | - | 7 |
| 0x807FCBB0-0x807FD83F | HAMMER (115) | daHammer_c (0x8095CDF8) | 1,112 | 2 | 20 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daFloorJrB_c, daFlydokanDown_c, daFlydokanLeft_c, daFlydokanRight_c, daFlydokanUp_c, daGroupid_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 16 from gm_bs_bases.c; 343 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 16 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-05, ... d_basesNP, linked 0x807F0DB0-0x807FD83F", with the 359 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_05.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_05.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 359>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 26,142 | 0 |
| s_stock_1-1 (300 s) | 15,781 | 0 |
| d_no_input (300 s) | 17,643 | 0 |
| the goal recipe (420 s) | 21,297 | 0 |
| course 08-38, entrance 2 (200 s) | 10,854 | 0 |
| course 02-02, entrance 2 (`RT_TEST_POS=4800,2272,-464`) (200 s) | 11,500 | 0 |
| course 03-20 (200 s) | 11,626 | 0 |
| course 06-38, entrance 2 (`RT_TEST_POS=4800,5968,-720`) (200 s) | 11,375 | 0 |
| course 01-24 (200 s) | 11,478 | 0 |
| course 01-05, entrance 1 (200 s) | 11,318 | 0 |
| course 04-38, entrance 2 (200 s) | 11,094 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 359>` on the four stock inputs and the course / spawn runs):
**137 of the 359** run - daFloorJrA_c 14 / 24, daFloorJrB_c 2 / 2, daFloorJrC_c 27 / 31, daFloorJrCMgr_c 29 / 64, daFlydokanDown_c 0 / 5, daFlydokanLeft_c 0 / 4, daFlydokanRight_c 0 / 4, daFlydokanUp_c 0 / 3, daFooBall_c 6 / 43, daFreefall_c 15 / 19, daFreezer_c 1 / 37, daGabonRock_c 24 / 50, daGearGyration_c 11 / 46, daGroupid_c 7 / 7, daHammer_c 1 / 20; with the self-test, **197**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=7 37 0 2 | 15 | 363 | 5 |
| RT_WARP=1 1 0 2 RT_TEST_POS=4800 2272 -464 | 7 | 576 | 1 |
| RT_WARP=2 19 0 0 | 8 | 3,879 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- fjc_f22d0: the collider's list link (+0x159/+0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- fjc_f2420: the dBg_ctr's list link (+0x58A) that dBg_ctr_c::entry sets from a count the first run already stepped
- fjcm_mvtB5D8_14: the array it allocates (the pointer at +0x14): the first run's block is still held, so the second run gets another address
- fjcm_mvtB5D8_C: the array it allocates (the pointer at +8), as fjcm_mvtB5D8_14
- fjcm_mvtB7D4_10: the array it allocates (the pointer at +8), as fjcm_mvtB5D8_14
- fre_f72a0: poll counts: the sound-position loop the first run already stepped
- gr_executeState_Bind: the collider's list link (+0x15A), as fjc_f22d0
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj05`, x_mixed, `RT_WARP=7,37,0,2`): 82 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **24,600 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects FLOOR_JR_A .. HAMMER (obj-05)
daFloorJrA_c, daFloorJrB_c, daFloorJrC_c, daFloorJrCMgr_c, daFlydokanDown_c, daFlydokanLeft_c, daFlydokanRight_c, daFlydokanUp_c, daFooBall_c, daFreefall_c, daFreezer_c, daGabonRock_c, daGearGyration_c, daGroupid_c and daHammer_c (d_basesNP, 0x807F0DB0-0x807FD83F) are native: 359 functions in gm_obj_05.c, structured, their states named from the StateIDs; 16 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-05 | gm_obj_05.c: FLOOR_JR_A .. HAMMER, 15 profiles in 15 units (359 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj05 |

## Open items

1. Unreached (162 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daFloorJrA_c 4, daFloorJrCMgr_c 29, daFlydokanDown_c 3, daFlydokanLeft_c 4, daFlydokanRight_c 4, daFlydokanUp_c 3, daFooBall_c 20, daFreefall_c 1, daFreezer_c 31, daGabonRock_c 17, daGearGyration_c 31, daHammer_c 15.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
