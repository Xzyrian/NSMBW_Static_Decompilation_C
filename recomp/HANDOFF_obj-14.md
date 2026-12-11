# HANDOFF: stage 6, obj-14 (the stage objects OBJ_KAMECK .. PEACH_CASTLE_SEQUENCE_MGR)

Branch `stage6/obj-14`, from `stage6/obj-13` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8087C900-0x8088DC8F** (from OBJ_KAMECK's build to PEACH_CASTLE_SEQUENCE_MGR_OBJ's, the next row's first), 22 units, all in the new
**runtime/gm_obj_14.c** (350 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8087C900-0x8087F51F | OBJ_KAMECK (502) | daObjKameck_c (0x80973CC0) | 5,664 | 5 | 37 |
| 0x8087F520-0x8087FE1F | OBJ_KINOKO (577) | daObjKinoko_c (0x8097422C) | 1,616 | - | 11 |
| 0x8087FE20-0x80881B1F | OBJ_LARRY (272) | daObjLarry_c (0x809743D8) | 2,064 | 4 | 31 |
| 0x80881B20-0x80882E9F | OBJ_LUDWIG (255) | daObjLudwig_c (0x80974870) | 2,192 | 4 | 32 |
| 0x80882EA0-0x8088516F | OBJ_MORTON (270) | daObjMorton_c (0x80974CE0) | 1,992 | 17 | 71 |
| 0x80885170-0x808856DF | OBJ_MOVE_ON_GHOST (586) | daObjMoveOnGhost_c (0x80975450) | 18,960 | - | 9 |
| 0x808856E0-0x808858EF | OBJ_PIPE_DOWN (582) | daObjPipeDown_c (0x80975584) | 1,488 | - | 3 |
| 0x808858F0-0x80885AFF | OBJ_PIPE_LEFT (584) | daObjPipeLeft_c (0x80975664) | 1,488 | - | 3 |
| 0x80885B00-0x80885D0F | OBJ_PIPE_RIGHT (583) | daObjPipeRight_c (0x80975744) | 1,488 | - | 3 |
| 0x80885D10-0x80885F1F | OBJ_PIPE_UP (580) | daObjPipeUp_c (0x80975824) | 1,488 | - | 3 |
| 0x80885F20-0x8088629F | OBJ_PIPE_UP_NG (581) | daObjPipeUpNg_c (0x80975904) | 1,488 | - | 6 |
| 0x808862A0-0x8088738F | OBJ_ROY (271) | daObjRoy_c (0x80975AD0) | 2,576 | 3 | 21 |
| 0x80887390-0x8088794F | OBJ_SEAWEED (399) | daObjSeaweed_c (0x80975F40) | 1,480 | - | 6 |
| 0x80887950-0x8088853F | OBJ_SNOW (382) | daObjSnow_c (0x80976268) | 6,088 | - | 9 |
| 0x80888540-0x80888EDF | OBJ_SPARKS (381) | daObjSparks_c (0x80976590) | 4,880 | - | 9 |
| 0x80888EE0-0x8088923F | OBJ_SPIN_ASHIBA (574) | daObjSpinAshiba_c (0x809768E8) | 1,456 | - | 6 |
| 0x80889240-0x8088953F | OBJ_SPIN_CHILD (573) | daObjSpinChild_c (0x809769E4) | 18,968 | - | 5 |
| 0x80889540-0x80889DFF | OBJ_SPIN_PARENT (572) | daObjSpinParent_c (0x80976AF4) | 1,088 | - | 15 |
| 0x80889E00-0x8088C2AF | OBJ_WENDY (273) | daObjWendy_c (0x80976D40) | 109,776 | 5 | 29 |
| 0x8088C2B0-0x8088CF0F | PALM_TREE (475) | daPalmTree_c (0x80977094) | 1,376 | - | 18 |
| 0x8088CF10-0x8088DC5F | PEACH_CASTLE_BLOCK (361) | daPeachCastleBlock_c (0x809771B8) | 1,960 | 2 | 22 |
| 0x8088DC60-0x8088DC8F | PEACH_CASTLE_SEQUENCE_MGR (359) | daPeachCastleSequenceMgr_c (0x00000000) | 920 | - | 1 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daObjKinoko_c, daObjMoveOnGhost_c, daObjPipeDown_c, daObjPipeLeft_c, daObjPipeRight_c, daObjPipeUp_c, daObjPipeUpNg_c, daObjSeaweed_c, daObjSnow_c, daObjSparks_c, daObjSpinAshiba_c, daObjSpinChild_c, daObjSpinParent_c, daPalmTree_c, daPeachCastleSequenceMgr_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 58 from gm_bs_bases.c; 292 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 58 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-14, ... d_basesNP, linked 0x8087C900-0x8088DC8F", with the 350 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_14.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_14.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:502:0:64:32;4810:272:0:96:32;4820:255:0:128:32;4830:270:0:160:32;4840:584:0:192:32;4850:583:0:224:32;4860:581:0:256:32;4870:271:0:288:32;4880:273:0:320:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 350>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 24,937 | 0 |
| s_stock_1-1 (300 s) | 15,973 | 0 |
| d_no_input (300 s) | 17,328 | 0 |
| the goal recipe (420 s) | 19,604 | 0 |
| course 01-24 (200 s) | 11,170 | 0 |
| course 04-38, entrance 6 (`RT_TEST_POS=4800,4256,-592`) (200 s) | 10,943 | 0 |
| course 02-02 (200 s) | 10,811 | 0 |
| course 01-05 (`RT_TEST_POS=4800,1152,-752`) (200 s) | 10,996 | 0 |
| course 09-07 (`RT_TEST_POS=4800,1504,-296`) (200 s) | 11,054 | 0 |
| course 04-21 (200 s) | 10,340 | 0 |
| course 08-38 (200 s) | 11,077 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 350>` on the four stock inputs and the course / spawn runs):
**111 of the 350** run - daObjKameck_c 5 / 37, daObjKinoko_c 11 / 11, daObjLarry_c 5 / 31, daObjLudwig_c 1 / 32, daObjMorton_c 1 / 71, daObjMoveOnGhost_c 9 / 9, daObjPipeDown_c 0 / 3, daObjPipeLeft_c 0 / 3, daObjPipeRight_c 0 / 3, daObjPipeUp_c 3 / 3, daObjPipeUpNg_c 0 / 6, daObjRoy_c 1 / 21, daObjSeaweed_c 6 / 6, daObjSnow_c 7 / 9, daObjSparks_c 7 / 9, daObjSpinAshiba_c 6 / 6, daObjSpinChild_c 4 / 5, daObjSpinParent_c 14 / 15, daObjWendy_c 1 / 29, daPalmTree_c 15 / 18, daPeachCastleBlock_c 14 / 22, daPeachCastleSequenceMgr_c 1 / 1; with the self-test, **201**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=0 23 0 0 | 15 | 61,685 | 3 |
| RT_WARP=3 37 0 6 RT_TEST_POS=4800 4256 -592 | 15 | 8,387 | 1 |
| RT_WARP=1 1 0 0 | 10 | 61 | 2 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- objs_execute: 1 call in 123: a spark's value (+0x615) drawn from the random generator (dGameCom::rndInt / fn_800B2F10), whose seed the first run already stepped
- osa_890b0: poll counts: its callees (the model set-up) allocate after the first run's, and run by their hle_ entries (native loops, not counted)
- pcb_8d420: r5, a volatile register its callee (blockResult) leaves
- pcb_execute: f1, a volatile register its callees leave (it returns in r3)
- pt_8c3b0: ps1 of f3 (the second half of a paired single), a volatile register the matrix callees leave
- pt_8c920: the collider's list link (+0x43C) that BasicCollider::addToList sets: the first run already put it on the list
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj14`, d_no_input): 100 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **30,000 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects OBJ_KAMECK .. PEACH_CASTLE_SEQUENCE_MGR (obj-14)
daObjKameck_c, daObjKinoko_c, daObjLarry_c, daObjLudwig_c, daObjMorton_c, daObjMoveOnGhost_c, daObjPipeDown_c, daObjPipeLeft_c, daObjPipeRight_c, daObjPipeUp_c, daObjPipeUpNg_c, daObjRoy_c, daObjSeaweed_c, daObjSnow_c, daObjSparks_c, daObjSpinAshiba_c, daObjSpinChild_c, daObjSpinParent_c, daObjWendy_c, daPalmTree_c, daPeachCastleBlock_c and daPeachCastleSequenceMgr_c (d_basesNP, 0x8087C900-0x8088DC8F) are native: 350 functions in gm_obj_14.c, structured, their states named from the StateIDs; 58 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-14 | gm_obj_14.c: OBJ_KAMECK .. PEACH_CASTLE_SEQUENCE_MGR, 22 profiles in 22 units (350 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj14 |

## Open items

1. Unreached (149 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daObjKameck_c 20, daObjLarry_c 20, daObjLudwig_c 18, daObjMorton_c 35, daObjPipeDown_c 3, daObjPipeLeft_c 3, daObjPipeRight_c 3, daObjPipeUpNg_c 6, daObjRoy_c 12, daObjSnow_c 2, daObjSparks_c 2, daObjSpinChild_c 1, daObjSpinParent_c 1, daObjWendy_c 17, daPalmTree_c 3, daPeachCastleBlock_c 3.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
