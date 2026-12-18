# HANDOFF: stage 6, obj-16 (the stage objects ROT_DOKAN .. TAG_ENVSOUND)

Branch `stage6/obj-16`, from `stage6/obj-15` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8089C8E0-0x808AC62F** (from ROT_DOKAN's build to TAG_SCROLL's, the next row's first), 19 units, all in the new
**runtime/gm_obj_16.c** (350 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8089C8E0-0x8089E17F | ROT_DOKAN (531) | daRotDokan_c (0x8097A4F0) | 1,280 | 3 | 33 |
| 0x8089E180-0x8089FE5F | AC_ROT_DOKAN_CANNON (548) | daRotDokanCannon_c (0x8097A788) | 2,568 | 3 | 29 |
| 0x8089FE60-0x808A0A4F | AC_ROTATION_GHOST_PARENT (368) | daRotarionGhostParent_c (0x8097A9D0) | 1,120 | 4 | 22 |
| 0x808A0A50-0x808A1FDF | AC_SHIP_CANNON (546) | daShipCannon_c (0x8097ACB8) | 1,632 | 4 | 30 |
| 0x808A1FE0-0x808A294F | AC_SHIP_GEAR (613) | daShipGear_c (0x8097AF88) | 1,344 | 1 | 13 |
| 0x808A2950-0x808A2A6F | SHIP_WINDOW (370) | daShipWindow_c (0x8097B0F0) | 976 | - | 7 |
| 0x808A2A70-0x808A346F | SINKDOKAN_DOWN (214) | daSinkdokanDown_c (0x8097B1E0) | 1,624 | - | 11 |
| 0x808A3470-0x808A3E3F | SINKDOKAN_LEFT (215) | daSinkdokanLeft_c (0x8097B2E8) | 1,624 | - | 10 |
| 0x808A3E40-0x808A481F | SINKDOKAN_RIGHT (216) | daSinkdokanRight_c (0x8097B3F0) | 1,624 | - | 10 |
| 0x808A4820-0x808A51FF | SINKDOKAN_UP (213) | daSinkdokanUp_c (0x8097B4F8) | 1,624 | - | 10 |
| 0x808A5200-0x808A797F | SLIDE_BLOCK (416) | daSlideBlock_c (0x8097B618) | 3,552 | 7 | 49 |
| 0x808A7980-0x808A821F | SLIP_PENGUIN2_GLASSES (199) | daSlipPenguin2Glasses_c (0x8097BB20) | 1,120 | 2 | 14 |
| 0x808A8220-0x808A833F | SLOW_QUICK_TAG (20) | daSlowQuickTag_c (0x8097BCDC) | 920 | - | 7 |
| 0x808A8340-0x808A8C4F | AC_LIGHT_WATER (618) | daLightWater_c (0x8097BDE8) | 1,216 | 1 | 14 |
| 0x808A8C50-0x808A992F | SPANA (372) | daSpana_c (0x8097BF90) | 1,128 | 2 | 20 |
| 0x808A9930-0x808A9BBF | SPIN_WIRE (575) | daSpinWire_c (0x8097C200) | 1,040 | - | 6 |
| 0x808A9BC0-0x808AA2CF | AC_STAND (616) | daStand_c (0x8097C330) | 1,304 | 1 | 12 |
| 0x808AA2D0-0x808AC39F | AC_STRONGBOX (293) | daStrongBox_c (0x8097C668) | 2,312 | 8 | 47 |
| 0x808AC3A0-0x808AC62F | TAG_ENVSOUND (400) | daTagEnvsound_c (0x8097C9D8) | 1,352 | - | 6 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daShipWindow_c, daSinkdokanDown_c, daSinkdokanLeft_c, daSinkdokanRight_c, daSinkdokanUp_c, daSlowQuickTag_c, daSpinWire_c, daTagEnvsound_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 34 from gm_bs_bases.c; 316 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 34 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-16, ... d_basesNP, linked 0x8089C8E0-0x808AC62F", with the 350 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_16.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_16.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:531:0:64:32;4810:370:0:96:32;4820:214:0:128:32;4830:215:0:160:32;4840:216:0:192:32;4850:213:0:224:32;4860:199:0:256:32;4870:20:0:288:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 350>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 27,503 | 0 |
| s_stock_1-1 (300 s) | 17,060 | 0 |
| d_no_input (300 s) | 18,357 | 0 |
| the goal recipe (420 s) | 21,810 | 0 |
| 1-1, `RT_TEST_SPAWN` (`4800:531:0:64:32;4810:370:0:96:32;4820:214:0:128:32;4830:215:0:160:32;4840:216:0:192:32;4850:213:0:224:32;4860:199:0:256:32;4870:20:0:288:32`) (200 s) | 4,909 | 0 |
| course 08-38, entrance 3 (200 s) | 11,779 | 0 |
| course 03-04 (`RT_TEST_POS=4800,1616,-432`) (200 s) | 10,900 | 0 |
| course 04-38, entrance 6 (`RT_TEST_POS=4800,4280,-576`) (200 s) | 11,239 | 0 |
| course 05-21, entrance 16 (200 s) | 10,990 | 0 |
| course 08-04, entrance 1 (200 s) | 10,612 | 0 |
| course 03-21, area 2 (200 s) | 10,649 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 350>` on the four stock inputs and the course / spawn runs):
**203 of the 350** run - daRotDokan_c 13 / 33, daRotDokanCannon_c 28 / 29, daRotarionGhostParent_c 18 / 22, daShipCannon_c 18 / 30, daShipGear_c 11 / 13, daShipWindow_c 5 / 7, daSinkdokanDown_c 8 / 11, daSinkdokanLeft_c 7 / 10, daSinkdokanRight_c 7 / 10, daSinkdokanUp_c 7 / 10, daSlideBlock_c 20 / 49, daSlipPenguin2Glasses_c 9 / 14, daSlowQuickTag_c 5 / 7, daLightWater_c 13 / 14, daSpana_c 1 / 20, daSpinWire_c 6 / 6, daStand_c 11 / 12, daStrongBox_c 10 / 47, daTagEnvsound_c 6 / 6; with the self-test, **256**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=0 0 0 0 "RT_TEST_SPAWN=4800 531 0 64 32;4810 370 0 96 32;4820 214 0 128 32;4830 215 0 160 32;4840 216 0 192 32;4850 213 0 224 32;4860 199 0 256 32;4870 20 0 288 32" | 7 | 9 | 4 |
| RT_WARP=7 37 0 3 | 20 | 137,655 | 5 |
| RT_WARP=2 3 0 0 RT_TEST_POS=4800 1616 -432 | 3 | 20 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- rd_9ca00: poll counts: its callee rd_9ca60 allocates after the first run's
- rd_9ca60: the array it allocates (__nwa, the pointer at +0x3FC): the first run's block is still held, so the second run gets another address
- rd_9d060: cr0 only: its one-time table set-up is guarded by a global flag (0x8099EA70) that the first run set, so the second run's test of it comes out the other way (the table it would write is the same)
- rd_9d120: the dBg_ctr's list link (+0x408) that dBg_ctr_c::entry sets: the first run already put it on the list
- rdc_calcModel_e750: r3, a volatile register setDrawMatrix (a void call) leaves
- rdc_execute: poll counts: its callees run by their hle_ entries (native loops, not counted) and loop over state the first run already moved
- rdc_executeState_RotationWait: poll counts, as rdc_execute
- rdc_mvtA868_C: r5, a volatile register: the conversion word (0x80000000 | n) of a count the first run already stepped
- sb_a5980: the collider's list link (+0x159/+0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- te_execute: poll counts only: its callees run by their hle_ entries (native loops, not counted)
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj16`, x_mixed, `RT_WARP=0,0,0,0`): 95 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **28,500 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects ROT_DOKAN .. TAG_ENVSOUND (obj-16)
daRotDokan_c, daRotDokanCannon_c, daRotarionGhostParent_c, daShipCannon_c, daShipGear_c, daShipWindow_c, daSinkdokanDown_c, daSinkdokanLeft_c, daSinkdokanRight_c, daSinkdokanUp_c, daSlideBlock_c, daSlipPenguin2Glasses_c, daSlowQuickTag_c, daLightWater_c, daSpana_c, daSpinWire_c, daStand_c, daStrongBox_c and daTagEnvsound_c (d_basesNP, 0x8089C8E0-0x808AC62F) are native: 350 functions in gm_obj_16.c, structured, their states named from the StateIDs; 34 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-16 | gm_obj_16.c: ROT_DOKAN .. TAG_ENVSOUND, 19 profiles in 19 units (350 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj16 |

## Open items

1. Unreached (94 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daRotDokan_c 19, daRotDokanCannon_c 1, daRotarionGhostParent_c 1, daShipCannon_c 5, daShipGear_c 1, daSinkdokanDown_c 1, daSinkdokanLeft_c 1, daSinkdokanRight_c 1, daSinkdokanUp_c 1, daSlideBlock_c 25, daSlipPenguin2Glasses_c 3, daSpana_c 16, daStrongBox_c 19.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
