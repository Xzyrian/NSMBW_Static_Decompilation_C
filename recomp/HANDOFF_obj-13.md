# HANDOFF: stage 6, obj-13 (the stage objects MIST_INTERMITTENT .. OBJ_IGGY_WANWAN)

Branch `stage6/obj-13`, from `stage6/obj-12` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8086C900-0x8087C8FF** (from MIST_INTERMITTENT's build to OBJ_KAMECK's, the next row's first), 16 units, all in the new
**runtime/gm_obj_13.c** (350 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8086C900-0x8086CADF | MIST_INTERMITTENT (321) | daMistIntermittent_c (0x80970DD4) | 936 | - | 8 |
| 0x8086CAE0-0x8086CE3F | MOUSE_HOLE (429) | daMouseHole_c (0x80970ED8) | 1,192 | - | 7 |
| 0x8086CE40-0x8086CF5F | MT_HANACHAN (334) | daMtHanachan_c (0x80970FC0) | 976 | - | 7 |
| 0x8086CF60-0x8086E67F | NEEDLE_FOR_KOOPA_JR_B (390) | daNeedleForKoopaJrB_c (0x80971150) | 14,736 | 4 | 28 |
| 0x8086E680-0x8086EEAF | AC_NEXTGOTO_BLOCK (226) | daNextGotoBlock_c (0x80971598) | 1,048 | 1 | 10 |
| 0x8086EEB0-0x808724EF | NICE_BOAT (476) | daNiceBoat_c (0x809717A4) | 3,608 | 4 | 80 |
| 0x808724F0-0x80872BCF | AC_NICE_COIN (592), AC_NICE_COIN_REGULAR (593) | daNiceCoin_c (0x80971A20) | 1,008 | 2 | 14 |
| 0x80872BD0-0x8087320F | NOBORIBOU_OBAKE (206) | daNoboribouObake_c (0x80971BF8) | 1,032 | - | 10 |
| 0x80873210-0x808743DF | NUT (542) | daNut_c (0x80971D10) | 1,224 | 2 | 26 |
| 0x808743E0-0x8087467F | OBJ_CENTER (419) | daObjCenter_c (0x80971EAC) | 928 | - | 4 |
| 0x80874680-0x808753CF | OBJ_CENTER2 (420) | daObjCenter2_c (0x80971F90) | 1,000 | 3 | 17 |
| 0x808753D0-0x80875ADF | AC_OBJ_CLEAR_BLOCK (516) | daObjClearBlock_c (0x80972188) | 1,008 | 1 | 12 |
| 0x80875AE0-0x808760EF | OBJ_FRUITTREE (561) | daObjFruittree_c (0x809723D8) | 1,472 | - | 6 |
| 0x808760F0-0x8087751F | OBJ_GRASS (125) | daObjGrass_c (0x80972770) | 9,344 | - | 9 |
| 0x80877520-0x8087872F | OBJ_IGGY_SLED (268) | daObjIggySled_c (0x809728A0) | 2,088 | 2 | 26 |
| 0x80878730-0x8087C8FF | OBJ_IGGY_WANWAN (269) | daObjIggyWanwan_c (0x80972DA0) | 2,840 | 8 | 86 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daMistIntermittent_c, daMouseHole_c, daMtHanachan_c, daNoboribouObake_c, daObjCenter_c, daObjFruittree_c, daObjGrass_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 98 from gm_bs_bases.c; 252 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 98 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-13, ... d_basesNP, linked 0x8086C900-0x8087C8FF", with the 350 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_13.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_13.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:321:0:64:32;4810:334:0:96:32;4820:390:0:128:32:boss_koopaJr_toge;4830:516:0:160:32;4840:125:0:192:32;4850:268:0:224:32;4860:269:0:256:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 350>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 11,011 | 0 |
| s_stock_1-1 (300 s) | 6,721 | 0 |
| d_no_input (300 s) | 13,589 | 0 |
| the goal recipe (420 s) | 21,325 | 0 |
| course 06-06, area 2, entrance 1 (`RT_TEST_POS=4800,688,-1216`) (200 s) | 10,236 | 0 |
| 1-1, `RT_TEST_SPAWN` (`4800:321:0:64:32;4810:334:0:96:32;4820:390:0:128:32:boss_koopaJr_toge;4830:516:0:160:32;4840:125:0:192:32;4850:268:0:224:32;4860:269:0:256:32`) (200 s) | 11,968 | 0 |
| course 04-38, entrance 4 (200 s) | 11,451 | 0 |
| course 01-05, entrance 4 (`RT_TEST_POS=4800,2064,-752`) (200 s) | 9,607 | 0 |
| course 03-21, entrance 6 (200 s) | 11,185 | 0 |
| course 04-21, area 2 (200 s) | 11,061 | 0 |
| course 01-03, entrance 5 (`RT_TEST_POS=4800,2032,-656`) (200 s) | 10,652 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 350>` on the four stock inputs and the course / spawn runs):
**182 of the 350** run - daMistIntermittent_c 8 / 8, daMouseHole_c 7 / 7, daMtHanachan_c 5 / 7, daNeedleForKoopaJrB_c 16 / 28, daNextGotoBlock_c 8 / 10, daNiceBoat_c 56 / 80, daNiceCoin_c 10 / 14, daNoboribouObake_c 8 / 10, daNut_c 26 / 26, daObjCenter_c 4 / 4, daObjCenter2_c 9 / 17, daObjClearBlock_c 8 / 12, daObjFruittree_c 6 / 6, daObjGrass_c 7 / 9, daObjIggySled_c 2 / 26, daObjIggyWanwan_c 2 / 86; with the self-test, **226**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=5 5 1 1 RT_TEST_POS=4800 688 -1216 | 48 | 2,170 | 8 |
| RT_WARP=0 0 0 0 "RT_TEST_SPAWN=4800 321 0 64 32;4810 334 0 96 32;4820 390 0 128 32 boss_koopaJr_toge;4830 516 0 160 32;4840 125 0 192 32;4850 268 0 224 32;4860 269 0 256 32" | 12 | 1,879 | 3 |
| RT_WARP=3 37 0 4 | 22 | 8,588 | 5 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- nfkjb_6d550: the collider's list link (+0x159, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- ni_6f2a0: poll counts: the random-number loop (the LCG step 0x19660D / 0x3C6EF35F it passes on) starts from the seed the first run already stepped
- ni_6f750: poll counts: loops over state the first run already moved, and its callees run by their hle_ entries (native loops, not counted)
- ni_6fc50: f0, a volatile register its matrix callees leave
- ni_70130: poll counts, as ni_6f2a0 (the random numbers)
- ni_70870: the collider's list link (+0xB8C) that addToList sets: the first run already put it on the list
- ni_70de0: poll counts, as ni_6f750
- nu_73ee0: r3 (it returns nothing: a void entry), a volatile register its callees leave
- nu_executeState_Move: poll counts, as nu_executeState_Wait, and f0, a volatile register its callees leave
- nu_executeState_Wait: poll counts only: its callees run by their hle_ entries (native loops, not counted)
- og_execute: 2 calls in about 700: a blade's float (+0x830 of one, +0x1F0 of another) that the first run's player test already moved
- og_setCarryFall: f3, a volatile register its callees leave
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj13`, s_stock_quicksave): 76 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **22,800 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects MIST_INTERMITTENT .. OBJ_IGGY_WANWAN (obj-13)
daMistIntermittent_c, daMouseHole_c, daMtHanachan_c, daNeedleForKoopaJrB_c, daNextGotoBlock_c, daNiceBoat_c, daNiceCoin_c, daNoboribouObake_c, daNut_c, daObjCenter_c, daObjCenter2_c, daObjClearBlock_c, daObjFruittree_c, daObjGrass_c, daObjIggySled_c and daObjIggyWanwan_c (d_basesNP, 0x8086C900-0x8087C8FF) are native: 350 functions in gm_obj_13.c, structured, their states named from the StateIDs; 98 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-13 | gm_obj_13.c: MIST_INTERMITTENT .. OBJ_IGGY_WANWAN, 17 profiles in 16 units (350 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj13 |

## Open items

1. Unreached (124 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daNeedleForKoopaJrB_c 7, daNextGotoBlock_c 1, daNiceBoat_c 16, daNoboribouObake_c 2, daObjCenter2_c 5, daObjClearBlock_c 2, daObjGrass_c 2, daObjIggySled_c 21, daObjIggyWanwan_c 68.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
