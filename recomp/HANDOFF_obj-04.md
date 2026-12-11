# HANDOFF: stage 6, obj-04 (the stage objects CIRCLE_RIGHT .. AC_FLOOR_HOLE_DOKAN)

Branch `stage6/obj-04`, from `stage6/obj-03` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x807E38B0-0x807F0DAF** (from CIRCLE_RIGHT's build to FLOOR_JR_A's, the next row's first), 16 units, all in the new
**runtime/gm_obj_04.c** (358 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807E38B0-0x807E3B5F | CIRCLE_RIGHT (550) | daCircleRight_c (0x80958784) | 1,056 | - | 6 |
| 0x807E3B60-0x807E4DBF | AC_DOKAN_CANNON (545) | daDokanCannon_c (0x80958900) | 1,624 | 1 | 18 |
| 0x807E4DC0-0x807E4E8F | DUMMY_ACTOR (747) | daDummyActor_c (0x80958A94) | 920 | - | 4 |
| 0x807E4E90-0x807E526F | DUMMY_DOOR (205) | daDummyDoor_c (0x80958BC0) | 1,016 | - | 7 |
| 0x807E5270-0x807E531F | DUMMY_DOOR_CHILD (204) | daDummyDoorChild_c (0x80958CA4) | 920 | - | 2 |
| 0x807E5320-0x807E53CF | DUMMY_DOOR_PARENT (203) | daDummyDoorParent_c (0x80958D84) | 920 | - | 2 |
| 0x807E53D0-0x807E70FF | ELASTIC_KINOKO (523) | daElasticKinoko_c (0x80958E88) | 1,336 | 9 | 45 |
| 0x807E7100-0x807E768F | ELASTIC_KINOKO_PARENT (522) | daElasticKinokoParent_c (0x80959268) | 992 | 2 | 12 |
| 0x807E7690-0x807E84DF | FALL_FIRE (280) | daFallFire_c (0x809595D8) | 1,448 | 3 | 25 |
| 0x807E84E0-0x807E90FF | FIRE_BLITZ (282) | daFireBlitz_c (0x809597E8) | 1,344 | 4 | 28 |
| 0x807E9100-0x807E9D1F | BROS_FIREBALL (107) | daFireBall_Bros_c (0x80959A40) | 1,368 | 1 | 20 |
| 0x807E9D20-0x807EAB7F | PAKKUN_FIREBALL (106) | daFireBall_Pakkun_c (0x80959C60) | 1,376 | 1 | 20 |
| 0x807EAB80-0x807ECB5F | AC_FLAGON (64), AC_4SWICHAND (65), AC_4SWICHOR (66), AC_RANDSWICH (67), AC_CHNGESWICH (68), AC_IFSWICH (69), AC_RNSWICH (70) | daFlagObj_c (0x80959EC0) | 1,016 | 7 | 37 |
| 0x807ECB60-0x807EEC8F | AC_FLOOR_DOKAN_EIGHT (611) | daFloorDokanEight_c (0x8095A368) | 14,168 | 1 | 93 |
| 0x807EEC90-0x807EF7AF | AC_FLOOR_GYRATION (609) | daFloorGyration_c (0x8095A658) | 1,272 | 1 | 12 |
| 0x807EF7B0-0x807F0DAF | AC_FLOOR_HOLE_DOKAN (610) | daFloorHoleDokan_c (0x8095A8B0) | 2,776 | 1 | 27 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daCircleRight_c, daDummyActor_c, daDummyDoor_c, daDummyDoorChild_c, daDummyDoorParent_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 61 from gm_bs_bases.c; 297 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 61 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-04, ... d_basesNP, linked 0x807E38B0-0x807F0DAF", with the 358 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_04.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_04.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 358>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 20,771 | 0 |
| s_stock_1-1 (300 s) | 8,709 | 0 |
| d_no_input (300 s) | 16,428 | 0 |
| the goal recipe (420 s) | 23,337 | 0 |
| course 09-02, entrance 5 (`RT_TEST_POS=4800,6688,-720`) (200 s) | 11,497 | 0 |
| course 02-05, entrance 1 (200 s) | 11,865 | 0 |
| course 03-20 (200 s) | 11,493 | 0 |
| course 01-01 (`RT_TEST_POS=4800,1400,-560`) (200 s) | 11,439 | 0 |
| course 05-21, area 3, entrance 7 (200 s) | 12,080 | 0 |
| course 09-01, entrance 1 (200 s) | 11,689 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 358>` on the four stock inputs and the course / spawn runs):
**144 of the 358** run - daCircleRight_c 6 / 6, daDokanCannon_c 1 / 18, daDummyActor_c 4 / 4, daDummyDoor_c 5 / 7, daDummyDoorChild_c 0 / 2, daDummyDoorParent_c 1 / 2, daElasticKinoko_c 25 / 45, daElasticKinokoParent_c 10 / 12, daFallFire_c 4 / 25, daFireBlitz_c 1 / 28, daFireBall_Bros_c 2 / 20, daFireBall_Pakkun_c 18 / 20, daFlagObj_c 21 / 37, daFloorDokanEight_c 21 / 93, daFloorGyration_c 11 / 12, daFloorHoleDokan_c 14 / 27; with the self-test, **203**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=8 1 0 5 RT_TEST_POS=4800 6688 -720 | 27 | 10,645 | 0 |
| RT_WARP=1 4 0 1 | 14 | 577 | 2 |
| RT_WARP=2 19 0 0 | 18 | 78,122 | 0 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- pf_e9e20: it adds one to a global counter (0x809983B8, outside the object the verify puts back) and returns its parity, so the second run sees the count one higher (r0)
- pf_ea0d0: the collider's list link (+0x159, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj04`, s_stock_quicksave): 79 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **23,700 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects CIRCLE_RIGHT .. AC_FLOOR_HOLE_DOKAN (obj-04)
daCircleRight_c, daDokanCannon_c, daDummyActor_c, daDummyDoor_c, daDummyDoorChild_c, daDummyDoorParent_c, daElasticKinoko_c, daElasticKinokoParent_c, daFallFire_c, daFireBlitz_c, daFireBall_Bros_c, daFireBall_Pakkun_c, daFlagObj_c, daFloorDokanEight_c, daFloorGyration_c and daFloorHoleDokan_c (d_basesNP, 0x807E38B0-0x807F0DAF) are native: 358 functions in gm_obj_04.c, structured, their states named from the StateIDs; 61 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

## DECOMP.md row (draft)

| obj-04 | gm_obj_04.c: CIRCLE_RIGHT .. AC_FLOOR_HOLE_DOKAN, 22 profiles in 16 units (358 functions) | strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj04 |

## Open items

1. Unreached (155 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daDokanCannon_c 12, daDummyDoor_c 2, daDummyDoorChild_c 2, daDummyDoorParent_c 1, daElasticKinoko_c 10, daFallFire_c 14, daFireBlitz_c 14, daFireBall_Bros_c 12, daFlagObj_c 5, daFloorDokanEight_c 71, daFloorHoleDokan_c 12.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
