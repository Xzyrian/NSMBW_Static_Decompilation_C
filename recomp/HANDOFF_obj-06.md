# HANDOFF: stage 6, obj-06 (the stage objects HANA_MOUNTAIN .. JR_CLOWN_C)

Branch `stage6/obj-06`, from `stage6/obj-05` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x807FD840-0x8080EC4F** (from HANA_MOUNTAIN's build to JR_CLOWN_FOR_JR_C_DEMO's, the next row's first), 13 units, all in the new
**runtime/gm_obj_06.c** (391 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807FD840-0x807FD93F | HANA_MOUNTAIN (173) | daHanaMountain_c (0x8095D034) | 920 | - | 7 |
| 0x807FD940-0x807FEADF | HAND_RIGHT (552) | daHandLight_c (0x8095D1A0) | 1,496 | 1 | 20 |
| 0x807FEAE0-0x807FEE4F | ICE_ASHIBA (454) | daIceAshiba_c (0x8095D38C) | 1,288 | - | 7 |
| 0x807FEE50-0x807FF23F | ICE_ASHIBA_RAIL (456) | daIceAshibaRail_c (0x8095D484) | 1,336 | - | 6 |
| 0x807FF240-0x807FFFAF | ICE_ASHIBA_WATER (455) | daIceAshibaWater_c (0x8095D57C) | 1,288 | 5 | 26 |
| 0x807FFFB0-0x80800D3F | ICECUBE (538) | daIceCube_c (0x8095D868) | 3,488 | 2 | 24 |
| 0x80800D40-0x80801CCF | ICELUMP (537) | daIceLump_c (0x8095DC18) | 1,440 | 2 | 25 |
| 0x80801CD0-0x8080403F | INTERMITTENT (320) | daIntermittent_c (0x8095DE70) | 5,752 | 5 | 46 |
| 0x80804040-0x80804D5F | AC_ITEM_KEY (329) | daItemKey_c (0x8095E148) | 1,096 | 4 | 23 |
| 0x80804D60-0x80804E7F | IWAO_ROCK (344) | daIwaoRock_c (0x8095E380) | 976 | - | 7 |
| 0x80804E80-0x8080693F | JR_CLOWN_A (296) | daJrClownA_c (0x8095E4A8) | 3,464 | 3 | 62 |
| 0x80806940-0x8080B21F | JR_CLOWN_B (297) | daJrClownB_c (0x8095EAE0) | 3,560 | 8 | 72 |
| 0x8080B220-0x8080EC4F | JR_CLOWN_C (298) | daJrClownC_c (0x8095F1C8) | 3,760 | 8 | 66 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daHanaMountain_c, daIceAshibaRail_c, daIwaoRock_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 24 from gm_bs_bases.c; 367 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 24 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-06, ... d_basesNP, linked 0x807FD840-0x8080EC4F", with the 391 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_06.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_06.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 391>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 14,751 | 0 |
| s_stock_1-1 (300 s) | 8,892 | 0 |
| d_no_input (300 s) | 16,012 | 0 |
| the goal recipe (420 s) | 19,767 | 0 |
| course 08-38, entrance 2 (200 s) | 10,642 | 0 |
| course 06-38, entrance 2 (`RT_TEST_POS=4800,5968,-720`) (200 s) | 10,876 | 0 |
| course 04-38, entrance 2 (200 s) | 11,109 | 0 |
| course 03-03, area 2 (200 s) | 10,951 | 0 |
| course 05-21, entrance 16 (`RT_TEST_POS=4800,688,-1016`) (200 s) | 11,300 | 0 |
| course 03-24 (200 s) | 10,906 | 0 |
| 1-1, `RT_TEST_SPAWN` (`4800:173:0:96:0;4810:454:0:128:32:lift_icebox;4820:538:0:160:32;4830:329:0:192:32:I_ship_key;4840:344:0:224:32;4850:455:0:256:32`) (200 s) | 4,831 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 391>` on the four stock inputs and the course / spawn runs):
**245 of the 391** run - daHanaMountain_c 4 / 7, daHandLight_c 18 / 20, daIceAshiba_c 5 / 7, daIceAshibaRail_c 6 / 6, daIceAshibaWater_c 19 / 26, daIceCube_c 1 / 24, daIceLump_c 15 / 25, daIntermittent_c 42 / 46, daItemKey_c 1 / 23, daIwaoRock_c 0 / 7, daJrClownA_c 45 / 62, daJrClownB_c 44 / 72, daJrClownC_c 45 / 66; with the self-test, **306**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=7 37 0 2 | 30 | 80 | 4 |
| RT_WARP=5 37 0 2 RT_TEST_POS=4800 5968 -720 | 25 | 49 | 3 |
| RT_WARP=3 37 0 2 | 24 | 43 | 3 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- jca_4f70: the collider's list link (+0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- jca_5210: r4, which only fn_8000D660 (a tail call, the same code in both runs) sets: it is volatile and nothing reads it, and the callee sees the state the first run left
- jca_5220: r4 from fn_8000D660, as jca_5210
- jcb_6a10: the collider's list link (+0x15A), as jca_4f70
- jcc_b5c0: the collider's list link (+0x15A), as jca_4f70
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj06`, d_no_input): 137 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **41,100 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects HANA_MOUNTAIN .. JR_CLOWN_C (obj-06)
daHanaMountain_c, daHandLight_c, daIceAshiba_c, daIceAshibaRail_c, daIceAshibaWater_c, daIceCube_c, daIceLump_c, daIntermittent_c, daItemKey_c, daIwaoRock_c, daJrClownA_c, daJrClownB_c and daJrClownC_c (d_basesNP, 0x807FD840-0x8080EC4F) are native: 391 functions in gm_obj_06.c, structured, their states named from the StateIDs; 24 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-06 | gm_obj_06.c: HANA_MOUNTAIN .. JR_CLOWN_C, 13 profiles in 13 units (391 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj06 |

## Open items

1. Unreached (85 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daHanaMountain_c 1, daHandLight_c 1, daIceAshiba_c 1, daIceAshibaWater_c 2, daIceCube_c 18, daIceLump_c 6, daIntermittent_c 2, daItemKey_c 14, daIwaoRock_c 3, daJrClownA_c 4, daJrClownB_c 19, daJrClownC_c 14.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
