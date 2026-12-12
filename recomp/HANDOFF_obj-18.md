# HANDOFF: stage 6, obj-18 (the stage objects WAKI_TOGETEKKYU .. WM_ANCHOR)

Branch `stage6/obj-18`, from `stage6/obj-17` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x808BB7B0-0x808C83FF** (from WAKI_TOGETEKKYU's build to WM_ANTLION's, the next row's first), 16 units, all in the new
**runtime/gm_obj_18.c** (354 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x808BB7B0-0x808BBC7F | WAKI_TOGETEKKYU (295) | daWakiTogetekkyu_c (0x8097F4D4) | 928 | - | 15 |
| 0x808BBC80-0x808BC43F | AC_WAKI_WOODBOX (366) | daWakiWoodBox_c (0x8097F5E8) | 1,312 | 1 | 13 |
| 0x808BC440-0x808BC55F | WALLINSECT_MGR (340) | daWallinsectMgr_c (0x8097F750) | 1,320 | - | 7 |
| 0x808BC560-0x808BE27F | WARP_CANNON (576) | daWarpCannon_c (0x8097FA70) | 1,704 | 10 | 49 |
| 0x808BE280-0x808BEAEF | AC_WATER_BUBBLE_CANNON (555) | daWaterBubbleCannon_c (0x8097FEA0) | 1,320 | 3 | 21 |
| 0x808BEAF0-0x808BEF4F | AC_WATER_BUBBLE_PARENT (554) | daWaterBubbleParent_c (0x809800B0) | 992 | 1 | 10 |
| 0x808BEF50-0x808BF78F | WATER_LIFT (591) | daWaterLift_c (0x8098021C) | 1,392 | 2 | 13 |
| 0x808BF790-0x808C085F | AC_WATER_MOVE (606), AC_WATER_MOVE_REGULAR (607) | daWaterMove_c (0x80980450) | 1,216 | 3 | 22 |
| 0x808C0860-0x808C176F | AC_WATER_XINFINITE_MOVE (608) | daWaterXinfinitMove_c (0x80980640) | 107,720 | 3 | 17 |
| 0x808C1770-0x808C24BF | AC_WATERALL_RAIL (602) | daWaterAllRail_c (0x809808D0) | 107,712 | 3 | 24 |
| 0x808C24C0-0x808C2BAF | AC_WIRE_CIRCLE (534) | daWireCircle_c (0x80980B80) | 1,304 | 1 | 11 |
| 0x808C2BB0-0x808C2FDF | AC_WIRE_FOOTHOLD (566) | daWireFoothold_c (0x80980D10) | 1,240 | - | 8 |
| 0x808C2FE0-0x808C3D8F | AC_WIRE_MOVE (560) | daWireMove_c (0x80980E68) | 1,384 | 3 | 21 |
| 0x808C3D90-0x808C510F | AC_WIRE_REMOCON (535) | daWireRemocon_c (0x809810A8) | 1,600 | 1 | 23 |
| 0x808C5110-0x808C7D1F | WM_2D_PLAYER (698) | da2DPlayer_c (0x809812F0) | 900 | 11 | 78 |
| 0x808C7D20-0x808C83FF | WM_ANCHOR (671) | daWmAnchor_c (0x809819A0) | 500 | - | 22 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daWakiTogetekkyu_c, daWallinsectMgr_c, daWireFoothold_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 99 from gm_bs_bases.c; 255 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 99 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-18, ... d_basesNP, linked 0x808BB7B0-0x808C83FF", with the 354 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_18.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_18.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:340:0:64:32;4810:555:0:96:32;4820:554:0:128:32;4830:591:0:160:32;4840:607:0:192:32;4850:608:0:224:32;4860:698:0:256:32;4870:671:0:288:32:model`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 354>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 34,113 | 0 |
| s_stock_1-1 (300 s) | 17,867 | 0 |
| d_no_input (300 s) | 22,674 | 0 |
| the goal recipe (420 s) | 25,366 | 0 |
| course 05-24, entrance 5 (`RT_TEST_POS=4800,5112,-504`) (200 s) | 12,700 | 0 |
| course 06-06, area 2, entrance 1 (200 s) | 12,938 | 0 |
| course 01-36 (`RT_TEST_POS=4800,872,-672`) (200 s) | 13,041 | 0 |
| course 07-02 (`RT_TEST_POS=4800,1856,-400`) (200 s) | 12,865 | 0 |
| course 08-02, entrance 32 (200 s) | 12,516 | 0 |
| course 02-22, area 4, entrance 6 (200 s) | 13,214 | 0 |
| course 04-22, entrance 2 (200 s) | 13,245 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 354>` on the four stock inputs and the course / spawn runs):
**180 of the 354** run - daWakiTogetekkyu_c 13 / 15, daWakiWoodBox_c 10 / 13, daWallinsectMgr_c 5 / 7, daWarpCannon_c 15 / 49, daWaterBubbleCannon_c 9 / 21, daWaterBubbleParent_c 1 / 10, daWaterLift_c 1 / 13, daWaterMove_c 14 / 22, daWaterXinfinitMove_c 1 / 17, daWaterAllRail_c 20 / 24, daWireCircle_c 10 / 11, daWireFoothold_c 6 / 8, daWireMove_c 16 / 21, daWireRemocon_c 13 / 23, da2DPlayer_c 40 / 78, daWmAnchor_c 6 / 22; with the self-test, **245**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=4 23 0 5 RT_TEST_POS=4800 5112 -504 | 48 | 190,685 | 7 |
| RT_WARP=5 5 1 1 | 52 | 279,936 | 10 |
| RT_WARP=0 35 0 0 RT_TEST_POS=4800 872 -672 | 46 | 160,201 | 9 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- w2p_c56a0: poll counts: the player model's calc (dPyMdlMng_c, by its hle_ entry) loops over the animation state the first run already stepped
- w2p_c59a0: poll counts: the model it creates (dPyMdlMng_c::create allocates) after the first run's
- w2p_execute: poll counts, as w2p_c56a0
- w2p_executeState_MuKiChange: poll counts only: its callees run by their hle_ entries (native loops, not counted)
- w2p_executeState_TargetPlaceMove: poll counts only, as w2p_executeState_MuKiChange
- w2p_setAfterEatScale: f1, the scale it computes from the owner's state the first run already moved
- w2p_state_execute: the state it changes to (the StateID pointer at +8: MuKiChange or TargetPlaceMove): the verify puts back the state object (+0x138 of the player) but not the player before it, which the first run's executeState already moved toward its target
- wc_bc680: f0, a volatile register its matrix callees leave
- wc_bca50: r5, a volatile register its callee (fn_800B45F0) leaves
- wr_c1ac0: poll counts, as wr_execute
- wr_c1c50: f0: it reads a value from dBg_c's global block (+0x90000 - 316) and then writes that word; the first run already wrote it, so the second run reads the first run's value (outside the object the verify puts back)
- wr_execute: poll counts: its callees (by their hle_ entries) and the water's state the first run already moved
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj18`, s_stock_quicksave): 108 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **32,400 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects WAKI_TOGETEKKYU .. WM_ANCHOR (obj-18)
daWakiTogetekkyu_c, daWakiWoodBox_c, daWallinsectMgr_c, daWarpCannon_c, daWaterBubbleCannon_c, daWaterBubbleParent_c, daWaterLift_c, daWaterMove_c, daWaterXinfinitMove_c, daWaterAllRail_c, daWireCircle_c, daWireFoothold_c, daWireMove_c, daWireRemocon_c, da2DPlayer_c and daWmAnchor_c (d_basesNP, 0x808BB7B0-0x808C83FF) are native: 354 functions in gm_obj_18.c, structured, their states named from the StateIDs; 99 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-18 | gm_obj_18.c: WAKI_TOGETEKKYU .. WM_ANCHOR, 17 profiles in 16 units (354 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj18 |

## Open items

1. Unreached (109 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daWakiTogetekkyu_c 2, daWakiWoodBox_c 2, daWarpCannon_c 23, daWaterBubbleCannon_c 4, daWaterBubbleParent_c 4, daWaterLift_c 9, daWaterMove_c 2, daWaterXinfinitMove_c 9, daWaterAllRail_c 1, daWireFoothold_c 2, daWireRemocon_c 8, da2DPlayer_c 32, daWmAnchor_c 11.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
