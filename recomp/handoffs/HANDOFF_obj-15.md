# HANDOFF: stage 6, obj-15 (the stage objects PEACH_CASTLE_SEQUENCE_MGR_OBJ .. AC_ROT_CANNON)

Branch `stage6/obj-15`, from `stage6/obj-14` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8088DC90-0x8089C8DF** (from PEACH_CASTLE_SEQUENCE_MGR_OBJ's build to ROT_DOKAN's, the next row's first), 24 units, all in the new
**runtime/gm_obj_15.c** (372 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8088DC90-0x8088E67F | PEACH_CASTLE_SEQUENCE_MGR_OBJ (360) | daPeachCastleSequenceMgrObj_c (0x809776A0) | 184 | 1 | 38 |
| 0x8088E680-0x8088FF8F | PEACH_FOR_AIRSHIP_DEMO (313) | daPeachForAirshipDemo_c (0x80977900) | 1,616 | 3 | 37 |
| 0x8088FF90-0x808912BF | PEACH_FOR_CASTLE_DEMO (29) | daPeachForCastleDemo_c (0x80977DB0) | 1,488 | 4 | 31 |
| 0x808912C0-0x8089394F | POW_BLOCK (417) | daPowBlock_c (0x80978290) | 1,464 | 7 | 46 |
| 0x80893950-0x808958EF | AC_PROP_BLOCK (413) | daPropBlock_c (0x809785D0) | 2,192 | 4 | 40 |
| 0x808958F0-0x8089627F | REMO_DOOR (208) | daRemoDoor_c (0x80978A10) | 1,072 | 3 | 17 |
| 0x80896280-0x8089763F | REMO_LINE_LIFT (590) | daRemoLineLift_c (0x80978C58) | 1,528 | 4 | 26 |
| 0x80897640-0x80897F6F | REMO_SLIDE_DOOR (209) | daRemoSlideDoor_c (0x80978ED8) | 1,080 | 3 | 16 |
| 0x80897F70-0x808984DF | AC_REVERSEBLOCK (234) | daReverseblock_c (0x809790D4) | 1,448 | - | 10 |
| 0x808984E0-0x8089858F | RIVER_BARREL (47) | daRiverBarrel_c (0x809791B8) | 976 | - | 2 |
| 0x80898590-0x8089863F | RIVER_COIN (44) | daRiverCoin_c (0x809792A8) | 976 | - | 2 |
| 0x80898640-0x808986EF | RIVER_ITEM (43) | daRiverItem_c (0x80979398) | 976 | - | 2 |
| 0x808986F0-0x8089879F | RIVER_LIFT (46) | daRiverLift_c (0x80979488) | 976 | - | 2 |
| 0x808987A0-0x808988BF | RIVER_MGR (50) | daRiverMgr_c (0x80979578) | 976 | - | 7 |
| 0x808988C0-0x8089896F | RIVER_PAIPO (42) | daRiverPaipo_c (0x80979668) | 976 | - | 2 |
| 0x80898970-0x80898A1F | RIVER_PAKKUN (49) | daRiverPakkun_c (0x80979758) | 976 | - | 2 |
| 0x80898A20-0x80898ACF | RIVER_PUKU (48) | daRiverPuku_c (0x80979848) | 976 | - | 2 |
| 0x80898AD0-0x80898B7F | RIVER_STARCOIN (45) | daRiverStarcoin_c (0x80979938) | 976 | - | 2 |
| 0x80898B80-0x8089A03F | ROT_BARNAR (549) | daRotBarnar_c (0x80979AC0) | 5,576 | 2 | 32 |
| 0x8089A040-0x8089A43F | LIFT_ROTATION_FULL_CHIKA (422) | daLiftRotationFullChika_c (0x80979D10) | 1,392 | - | 7 |
| 0x8089A440-0x8089A84F | LIFT_ROTATION_FULL_COLOR (424) | daLiftRotationFullColor_c (0x80979E24) | 19,000 | - | 6 |
| 0x8089A850-0x8089AB9F | LIFT_ROTATION_FULL_KINOKO (423) | daLiftRotationFullKinoko_c (0x80979F78) | 1,296 | - | 5 |
| 0x8089ABA0-0x8089B28F | AC_HOUSE_LIGHT (617) | daHouseLight_c (0x8097A0A8) | 1,120 | 1 | 12 |
| 0x8089B290-0x8089C8DF | AC_ROT_CANNON (547) | daRotCannon_c (0x8097A280) | 2,392 | 3 | 26 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daReverseblock_c, daRiverBarrel_c, daRiverCoin_c, daRiverItem_c, daRiverLift_c, daRiverMgr_c, daRiverPaipo_c, daRiverPakkun_c, daRiverPuku_c, daRiverStarcoin_c, daLiftRotationFullChika_c, daLiftRotationFullColor_c, daLiftRotationFullKinoko_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 61 from gm_bs_bases.c; 311 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 61 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-15, ... d_basesNP, linked 0x8088DC90-0x8089C8DF", with the 372 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_15.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_15.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:360:0:64:32;4810:313:0:96:32;4820:29:0:128:32;4830:208:0:160:32;4840:209:0:192:32;4850:47:0:224:32;4860:44:0:256:32;4870:43:0:288:32;4880:46:0:320:32;4890:50:0:352:32;4900:42:0:384:32;4910:49:0:416:32;4920:48:0:448:32;4930:45:0:480:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 372>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 15,421 | 0 |
| s_stock_1-1 (300 s) | 10,797 | 0 |
| d_no_input (300 s) | 17,526 | 0 |
| the goal recipe (420 s) | 22,856 | 0 |
| course 01-02, area 2 (`RT_TEST_POS=4800,1376,-480`) (200 s) | 11,546 | 0 |
| course 04-38 (`RT_TEST_POS=4800,992,-720`) (200 s) | 10,965 | 0 |
| course 07-04 (200 s) | 12,301 | 0 |
| course 01-03 (200 s) | 11,338 | 0 |
| course 01-26 (200 s) | 12,932 | 0 |
| course 07-01, area 2, entrance 1 (200 s) | 11,095 | 0 |
| course 01-05, entrance 4 (200 s) | 10,924 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 372>` on the four stock inputs and the course / spawn runs):
**142 of the 372** run - daPeachCastleSequenceMgrObj_c 5 / 38, daPeachForAirshipDemo_c 2 / 37, daPeachForCastleDemo_c 5 / 31, daPowBlock_c 18 / 46, daPropBlock_c 30 / 40, daRemoDoor_c 1 / 17, daRemoLineLift_c 19 / 26, daRemoSlideDoor_c 1 / 16, daReverseblock_c 8 / 10, daRiverBarrel_c 0 / 2, daRiverCoin_c 0 / 2, daRiverItem_c 0 / 2, daRiverLift_c 0 / 2, daRiverMgr_c 0 / 7, daRiverPaipo_c 0 / 2, daRiverPakkun_c 0 / 2, daRiverPuku_c 0 / 2, daRiverStarcoin_c 0 / 2, daRotBarnar_c 25 / 32, daLiftRotationFullChika_c 7 / 7, daLiftRotationFullColor_c 6 / 6, daLiftRotationFullKinoko_c 5 / 5, daHouseLight_c 9 / 12, daRotCannon_c 1 / 26; with the self-test, **200**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=0 1 1 0 RT_TEST_POS=4800 1376 -480 | 11 | 33 | 3 |
| RT_WARP=3 37 0 0 RT_TEST_POS=4800 992 -720 | 8 | 8 | 1 |
| RT_WARP=6 3 0 0 | 19 | 190,673 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- lrfc_9a2f0: poll counts: its model set-up allocates after the first run's, and runs by its hle_ entries (native loops, not counted)
- lrfc_9a370: f1, which only its tail callee (the texture animation at +1344, through its vtable) sets: the animation's frame, which the first run already stepped
- pb_91850: the collider's list link (+0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- rll_execute: 5 calls in 10,034: a float of the lift's (+0x460) and a loop's poll count, the remote-controlled movement the first run already applied
- ro_995f0: the collider's list link (+0x4E4) that ActivePhysics_AddToList sets: the first run already put it on the list
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj15`, d_no_input): 84 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **25,200 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects PEACH_CASTLE_SEQUENCE_MGR_OBJ .. AC_ROT_CANNON (obj-15)
daPeachCastleSequenceMgrObj_c, daPeachForAirshipDemo_c, daPeachForCastleDemo_c, daPowBlock_c, daPropBlock_c, daRemoDoor_c, daRemoLineLift_c, daRemoSlideDoor_c, daReverseblock_c, daRiverBarrel_c, daRiverCoin_c, daRiverItem_c, daRiverLift_c, daRiverMgr_c, daRiverPaipo_c, daRiverPakkun_c, daRiverPuku_c, daRiverStarcoin_c, daRotBarnar_c, daLiftRotationFullChika_c, daLiftRotationFullColor_c, daLiftRotationFullKinoko_c, daHouseLight_c and daRotCannon_c (d_basesNP, 0x8088DC90-0x8089C8DF) are native: 372 functions in gm_obj_15.c, structured, their states named from the StateIDs; 61 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-15 | gm_obj_15.c: PEACH_CASTLE_SEQUENCE_MGR_OBJ .. AC_ROT_CANNON, 24 profiles in 24 units (372 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj15 |

## Open items

1. Unreached (172 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daPeachCastleSequenceMgrObj_c 27, daPeachForAirshipDemo_c 27, daPeachForCastleDemo_c 19, daPowBlock_c 25, daPropBlock_c 9, daRemoDoor_c 11, daRemoLineLift_c 5, daRemoSlideDoor_c 9, daReverseblock_c 2, daRiverBarrel_c 2, daRiverCoin_c 2, daRiverItem_c 2, daRiverLift_c 2, daRiverMgr_c 3, daRiverPaipo_c 2, daRiverPakkun_c 2, daRiverPuku_c 2, daRiverStarcoin_c 2, daRotBarnar_c 1, daHouseLight_c 1, daRotCannon_c 17.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
