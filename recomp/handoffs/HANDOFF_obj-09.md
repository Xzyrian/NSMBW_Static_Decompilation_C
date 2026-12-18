# HANDOFF: stage 6, obj-09 (the stage objects LARRY_FIRE .. AC_LIFT_REMOCON_BALANCE)

Branch `stage6/obj-09`, from `stage6/obj-08` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8082ED70-0x8083EAFF** (from LARRY_FIRE's build to AC_LIFT_REMOCON_BALANCE_CLINCH's, the next row's first), 17 units, all in the new
**runtime/gm_obj_09.c** (389 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8082ED70-0x8083069F | LARRY_FIRE (262) | daLarryFire_c (0x80965418) | 1,752 | 4 | 38 |
| 0x808306A0-0x80830C4F | LASTACTOR_STAGE (748) | daLastactorStage_c (0x809656F8) | 132 | - | 6 |
| 0x80830C50-0x8083340F | LEMMY_BALL (266) | daLemmyBall_c (0x80965890) | 2,208 | 13 | 66 |
| 0x80833410-0x8083343F | LEMMY_FOOTHOLD (31) | daLemmyFoothold_c (0x809660A0) | 1,704 | - | 1 |
| 0x80833440-0x808349EF | LEMMY_FOOTHOLD_MAIN (32) | daLemmyFootholdMain_c (0x80966350) | 1,704 | 5 | 37 |
| 0x808349F0-0x80835A0F | AC_LIFT_BALANCE (462) | daLiftBalance_c (0x80966818) | 1,184 | 3 | 20 |
| 0x80835A10-0x8083670F | LIFT_DOKAN (447) | daLiftDokan_c (0x80966A58) | 1,384 | 2 | 34 |
| 0x80836710-0x80836B2F | LIFT_DOWN_ON (585) | daLiftDownOn_c (0x80966D90) | 1,264 | - | 6 |
| 0x80836B30-0x8083737F | LIFT_DOWN_ON_NORMAL (587) | daLiftDownOnNormal_c (0x80966EC8) | 1,576 | - | 12 |
| 0x80837380-0x8083802F | AC_LIFT_FALL (459) | daLiftFall_c (0x80967010) | 1,432 | 3 | 17 |
| 0x80838030-0x808392FF | LIFT_HURIKO (483) | daLiftHuriko_c (0x809672A0) | 1,360 | 2 | 28 |
| 0x80839300-0x808395CF | LIFT_HURIKO_CENTER (482) | daLiftHurikoCenter_c (0x80967484) | 1,016 | - | 6 |
| 0x808395D0-0x8083968F | AC_LIFT_ICE_SPRING (536) | daLiftIceSpring_c (0x80967564) | 920 | - | 3 |
| 0x80839690-0x8083A6DF | AC_LINE_LIFT (473) | daLiftLine_c (0x80967644) | 1,664 | 3 | 21 |
| 0x8083A6E0-0x8083B4EF | AC_LIFT_OBJBG_HMOVE (434), AC_LIFT_OBJBG_HMOVE_BIG (435) | daLiftObjbgHMove_c (0x80967838) | 39,736 | 2 | 24 |
| 0x8083B4F0-0x8083C02F | AC_LIFT_OBJBG_VMOVE (433) | daLiftObjbgVMove_c (0x80967A54) | 39,704 | 2 | 19 |
| 0x8083C030-0x8083EAFF | AC_LIFT_REMOCON_BALANCE (464) | daRemoconBalance_c (0x80967CF8) | 1,640 | 3 | 51 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daLastactorStage_c, daLemmyFoothold_c, daLiftDownOn_c, daLiftDownOnNormal_c, daLiftHurikoCenter_c, daLiftIceSpring_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 85 from gm_bs_bases.c; 304 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 85 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-09, ... d_basesNP, linked 0x8082ED70-0x8083EAFF", with the 389 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_09.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_09.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:262:0:64:32;4810:748:0:96:32;4820:266:0:128:32;4830:31:0:160:32;4840:32:0:192:32:boss_lemmy_ashiba;4850:462:0:224:32:test_lift;4860:536:0:256:32;4870:434:0:288:32;4880:435:0:320:32;4890:433:0:352:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 389>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 11,759 | 0 |
| s_stock_1-1 (300 s) | 7,881 | 0 |
| d_no_input (300 s) | 17,825 | 0 |
| the goal recipe (420 s) | 20,951 | 0 |
| course 01-20, area 3, entrance 7 (200 s) | 10,787 | 0 |
| course 01-22 (200 s) | 10,938 | 0 |
| course 08-24, entrance 1 (`RT_TEST_POS=4800,3792,-592`) (200 s) | 10,628 | 0 |
| course 09-02 (`RT_TEST_POS=4800,1072,-672`) (200 s) | 9,806 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 389>` on the four stock inputs and the course / spawn runs):
**104 of the 389** run - daLarryFire_c 8 / 38, daLastactorStage_c 6 / 6, daLemmyBall_c 9 / 66, daLemmyFoothold_c 0 / 2, daLemmyFootholdMain_c 4 / 36, daLiftBalance_c 1 / 20, daLiftDokan_c 1 / 34, daLiftDownOn_c 0 / 6, daLiftDownOnNormal_c 10 / 12, daLiftFall_c 10 / 17, daLiftHuriko_c 23 / 28, daLiftHurikoCenter_c 0 / 6, daLiftIceSpring_c 0 / 3, daLiftLine_c 1 / 21, daLiftObjbgHMove_c 1 / 24, daLiftObjbgVMove_c 1 / 19, daRemoconBalance_c 29 / 51; with the self-test, **184**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=0 19 2 7 | 38 | 27,183 | 2 |
| RT_WARP=0 21 0 0 | 32 | 8,232 | 4 |
| RT_WARP=7 23 0 1 RT_TEST_POS=4800 3792 -592 | 20 | 169,564 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- lh_38260: the model it sets up (m3d::mdl_c::setup allocates): the first run's block is still held, so the second gets another address (+0x6, a pointer's low half)
- lh_382d0: it adds to the vector its caller passes (r5) and keeps the result (+0x40): the second run adds to what the first left
- lh_calcModel_83a0: r3, a volatile register setDrawMatrix (a void call) leaves
- lrb_mvt7DF8_C: r4, a volatile register its callees (matrix helpers, by their hle_ entries) leave; nothing reads it after the return
- ls_execute: poll counts (loop back-edges) only, about 10,040 fewer each call: daLastactorStage_c::execute runs the stage's managers, and the native version calls them by their hle_ entries (native loops, not counted) where the PowerPC version runs them as PowerPC
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj09`, s_stock_quicksave): 105 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **31,500 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects LARRY_FIRE .. AC_LIFT_REMOCON_BALANCE (obj-09)
daLarryFire_c, daLastactorStage_c, daLemmyBall_c, daLemmyFoothold_c, daLemmyFootholdMain_c, daLiftBalance_c, daLiftDokan_c, daLiftDownOn_c, daLiftDownOnNormal_c, daLiftFall_c, daLiftHuriko_c, daLiftHurikoCenter_c, daLiftIceSpring_c, daLiftLine_c, daLiftObjbgHMove_c, daLiftObjbgVMove_c and daRemoconBalance_c (d_basesNP, 0x8082ED70-0x8083EAFF) are native: 389 functions in gm_obj_09.c, structured, their states named from the StateIDs; 85 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 4 course runs.

## DECOMP.md row (draft)

| obj-09 | gm_obj_09.c: LARRY_FIRE .. AC_LIFT_REMOCON_BALANCE, 18 profiles in 17 units (389 functions) | strict A/B identical (4 inputs + 4 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj09 |

## Open items

1. Unreached (205 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daLarryFire_c 22, daLemmyBall_c 39, daLemmyFoothold_c 2, daLemmyFootholdMain_c 22, daLiftBalance_c 13, daLiftDokan_c 26, daLiftDownOn_c 6, daLiftDownOnNormal_c 2, daLiftFall_c 2, daLiftHuriko_c 2, daLiftHurikoCenter_c 6, daLiftIceSpring_c 2, daLiftLine_c 16, daLiftObjbgHMove_c 17, daLiftObjbgVMove_c 12, daRemoconBalance_c 16.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
