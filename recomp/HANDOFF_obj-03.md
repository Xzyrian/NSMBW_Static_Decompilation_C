# HANDOFF: stage 6, obj-03 (the cannon pipes, the castles' boss doors and keys, the Koopalings' castle scenes, Lemmy's balls, the midway flag and the other stage objects built at 0x807D5B10-0x807E2050)

Branch `stage6/obj-03`, from main_working 8608447, with main_working a510baf merged in (the latest at the push).

## Extents

d_basesNP, linked **0x807D5B10-0x807E38AF** (from AC_WATER_BUBBLE's build to CIRCLE_RIGHT's, the next row's first), 12 units, all in the new
**runtime/gm_obj_03.c** (358 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807D5B10-0x807D5C6F | AC_WATER_BUBBLE (364) | daWaterBubble_c (0x80955C70) | 984 | - | 6 |
| 0x807D5C70-0x807D63EF | CAGE_BLOCK (425) | daCageBlock_c (0x80955DF0) | 2,416 | - | 12 |
| 0x807D63F0-0x807D863F | CANNON_PIPE (569) | daCannonPipe_c (0x80955F40) | 1,904 | 8 | 82 |
| 0x807D8640-0x807D94FF | CASTLE_BOSS_DOOR (33) | daCastleBossDoor_c (0x809564F0) | 1,664 | 3 | 24 |
| 0x807D9500-0x807DAC1F | CASTLE_BOSS_KEY (34) | daCastleBossKey_c (0x80956960) | 2,416 | 7 | 37 |
| 0x807DAC20-0x807DCD8F | CASTLE_KOKOOPA_DEMO_1ST (24) | daCastleKokoopaDemo1st_c (0x80956FA0) | 1,424 | 3 | 33 |
| 0x807DCD90-0x807DDCCF | CASTLE_KOKOOPA_DEMO_2ND (25) | daCastleKokoopaDemo2nd_c (0x80957250) | 1,088 | 1 | 21 |
| 0x807DDCD0-0x807E06AF | CASTLE_LEMMY_BALL (252) | daCastleLemmyBall_c (0x80957590) | 3,104 | 7 | 66 |
| 0x807E06B0-0x807E142F | CASTLE_LEMMY_THROW_BALL (267) | daCastleLemmyThrowBall_c (0x80957CA0) | 1,784 | 1 | 24 |
| 0x807E1430-0x807E1A0F | AC_CHENGE_BLOCK (510) | daChengeBlock_c (0x809580B4) | 960 | - | 6 |
| 0x807E1A10-0x807E204F | CHOROPOO_SHADOW (350) | daChoropooShadow_c (0x809581C8) | 1,416 | 1 | 13 |
| 0x807E2050-0x807E38AF | CHUKAN_POINT (235) | daChukanPoint_c (0x80958520) | 1,248 | 4 | 34 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daWaterBubble_c, daCageBlock_c, daChengeBlock_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (60, gm_state_ids.c's generated entries) and two functions rt_lyt.c owns.

**Functions moved:** 47 from gm_bs_bases.c; 311 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 47 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-03, ... d_basesNP, linked 0x807D5B10-0x807E38AF", with the 358 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_03.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Nothing else shared changed (the self-test lives in gm_obj_03.c; the course runs use obj-01's `RT_TEST_SPAWN`).

## How it was made

As obj-01 / obj-02 (the same scripts, now merged): converted, the frame locals kept (the dropped-access check: 33 functions checked, 0 missing), restructured (no gotos), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. Made on main_working 8608447.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance): Lemmy's castle (3-castle area 2: the Koopaling scenes, Lemmy's balls, the boss door), 2-2 area 3 (the cannon pipes), 6-4 (the Monty Moles' shadows), 4-1 area 2 (the bubbles), the 2 ghost house (the flip blocks), 3-tower 2 (the cages), 1-1 (the midway flag); obj-01's `RT_TEST_SPAWN` creates the boss door, the boss key, Lemmy's thrown ball and the Monty Mole's shadow in 1-1 (`4800:33:0:96:0:boss_shutter;4820:34:0:64:32:key_boss_castle;4860:267:0:160:32:lemmy;4880:350:0:192:0:choropoo`). Lemmy's ball (CASTLE_LEMMY_BALL) can't be spawned alone: it calls through its parent's pointer, and the PowerPC code fails the same way (a call to 0, lr 0x807DE7D4) - the castle run reaches it from Lemmy.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 358>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 15,456 | 0 |
| s_stock_1-1 (300 s) | 8,807 | 0 |
| d_no_input (300 s) | 10,844 | 0 |
| the goal recipe (420 s) | 12,482 | 0 |
| 3-castle, area 2 at Lemmy (`RT_TEST_POS`: the castle scenes, Lemmy's balls, the boss door) | 7,687 | 0 |
| 2-2, area 3 (the cannon pipes) | 7,854 | 0 |
| 6-4 at the Monty Moles (`RT_TEST_POS`: their shadows) | 8,296 | 0 |
| 4-1, area 2 (the water bubbles) | 9,462 | 0 |
| 2-ghost house at the flip blocks (`RT_TEST_POS`) | 5,761 | 0 |
| 3-tower 2 (the cage blocks) | 5,733 | 0 |
| 1-1 at the midway flag (`RT_TEST_POS`) | 5,686 | 0 |
| 1-1, `RT_TEST_SPAWN` (the boss door, the boss key, Lemmy's thrown ball, the Monty Mole's shadow) | 8,493 | 0 |

All course runs: x_mixed.txt, 200 s, `RT_WARP` to the course (and `RT_TEST_POS` where the object is far from the entrance). Made on main_working 8608447; the branch then merged main_working a510baf (en-10, en-11, wm-actors-03 / 04), and these runs are the merged build's (the first pass, on 8608447 alone, was identical too).

**Reach** (`RT_GM_VERIFY=count:<all 358>` on the four stock inputs and the course / spawn runs):
**164 of the 358** run - daWaterBubble_c 6 / 6, daCageBlock_c 5 / 12, daCannonPipe_c 21 / 82, daCastleBossDoor_c 20 / 24, daCastleBossKey_c 16 / 37, daCastleKokoopaDemo1st_c 23 / 33, daCastleKokoopaDemo2nd_c 2 / 21, daCastleLemmyBall_c 25 / 66, daCastleLemmyThrowBall_c 13 / 24, daChengeBlock_c 5 / 6, daChoropooShadow_c 10 / 13, daChukanPoint_c 18 / 34; with the self-test, **227**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| 3-castle area 2 at Lemmy (240 s) | 19 | 47 | 2 |
| 2-2 area 3 (240 s) | 26 | 8,131 | 0 |
| 1-1 with RT_TEST_SPAWN (240 s) | 13 | 30 | 1 |
| 6-4 at the Monty Moles (240 s) | 15 | 8,759 | 0 |
| 2-ghost house at the flip blocks (240 s) | 13 | 6,976 | 0 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state):
- the boss door's set-up helper (0x807D88E0, 5 calls): bytes at + 0x598 .. + 0x59A - the links of its dBg_ctr_c collider, which the first run's dBg_ctr_c::entry already put in the background's list (a registration, as the verify rules expect);
- the Koopaling castle scene's helper (0x807DAE90): poll counts (6,282 against 6,183) - its wait the first run already advanced.
No run stopped. The strict A/B of the same courses is identical.

**Self-test** (`RT_GM_SELFTEST=obj03`, the midway flag's execute, the goal recipe (it passes 1-1's flag)): 101 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **30,300 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the cannon pipes, the castles' boss doors and keys, the Koopalings' castle scenes, Lemmy's balls, the midway flag and the other stage objects at 0x807D5B10 (obj-03)
daWaterBubble_c, daCageBlock_c, daCannonPipe_c, daCastleBossDoor_c, daCastleBossKey_c, daCastleKokoopaDemo1st_c / 2nd_c, daCastleLemmyBall_c, daCastleLemmyThrowBall_c, daChengeBlock_c, daChoropooShadow_c and daChukanPoint_c (d_basesNP, 0x807D5B10-0x807E38AF) are native: 358 functions in gm_obj_03.c, structured, their states named from the StateIDs; 47 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and eight course runs.

## DECOMP.md row (draft)

| obj-03 | gm_obj_03.c: AC_WATER_BUBBLE .. CHUKAN_POINT, 12 profiles in 12 units (358 functions) | strict A/B identical (4 inputs + 8 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj03 |

## Open items

1. Unreached (131 with the self-test): the boss key's and door's after-the-fight states (a recorded input that beats a Koopaling), the cannon pipes' firing with a player inside, the midway flag's later states, the deleting destructors.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
