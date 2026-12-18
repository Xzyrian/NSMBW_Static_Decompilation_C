# HANDOFF: stage 6, obj-08 (the stage objects KERONPA_FIRE .. LADDER)

Branch `stage6/obj-08`, from `stage6/obj-07` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8081FDC0-0x8082ED6F** (from KERONPA_FIRE's build to LARRY_FIRE's, the next row's first), 12 units, all in the new
**runtime/gm_obj_08.c** (362 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8081FDC0-0x80820A4F | KERONPA_FIRE (225) | daKeronpaFire_c (0x80962948) | 1,296 | 3 | 19 |
| 0x80820A50-0x80821EFF | KINOKO_LIFT (571) | daKinokoLift_c (0x80962B40) | 4,960 | 3 | 32 |
| 0x80821F00-0x80821FEF | KINOKO_LIFT_PARENT (570) | daKinokoLiftParent_c (0x80962DD4) | 920 | - | 4 |
| 0x80821FF0-0x8082446F | KOKOOPA_BALL (264) | daKokoopaBall_c (0x80962F10) | 1,784 | 5 | 57 |
| 0x80824470-0x808264FF | KOKOOPA_RING (263) | daKokoopaRing_c (0x80963510) | 5,936 | 3 | 28 |
| 0x80826500-0x8082798F | KOKOOPA_SEARCH_FIRE (283) | daKokoopaSearchFire_c (0x80963880) | 1,752 | 4 | 35 |
| 0x80827990-0x8082802F | KOKOOPA_THREEWAY_BLITZ (265) | daKokoopaThreewayBlitz_c (0x80963AD0) | 984 | 1 | 16 |
| 0x80828030-0x80829C9F | KOOPA_FIRE (261) | daKoopaFire_c (0x80963D58) | 1,816 | 4 | 32 |
| 0x80829CA0-0x8082C1BF | KOOPA_JR_FOR_CASTLE_DEMO (28) | daKoopaJrForCastleDemo_c (0x80964090) | 3,152 | 7 | 84 |
| 0x8082C1C0-0x8082CCBF | KOOPA_SHIP_FOR_AIRSHIP_DEMO (314) | daKoopaShipForAirshipDemo_c (0x809647AC) | 1,584 | 1 | 15 |
| 0x8082CCC0-0x8082E1FF | KOOPA_SHIP_FOR_CASTLE_DEMO (27) | daKoopaShipForCastleDemo_c (0x80964B38) | 2,376 | 2 | 23 |
| 0x8082E200-0x8082ED6F | LADDER (478) | daLadder_c (0x80965010) | 1,320 | - | 17 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daKinokoLiftParent_c, daLadder_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 57 from gm_bs_bases.c; 305 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 57 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-08, ... d_basesNP, linked 0x8081FDC0-0x8082ED6F", with the 362 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_08.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_08.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 362>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 11,371 | 0 |
| s_stock_1-1 (300 s) | 9,396 | 0 |
| d_no_input (300 s) | 15,641 | 0 |
| the goal recipe (420 s) | 20,580 | 0 |
| course 07-22, area 2, entrance 1 (200 s) | 10,292 | 0 |
| course 02-04 (200 s) | 9,971 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 362>` on the four stock inputs and the course / spawn runs):
**79 of the 362** run - daKeronpaFire_c 6 / 19, daKinokoLift_c 1 / 32, daKinokoLiftParent_c 0 / 4, daKokoopaBall_c 6 / 57, daKokoopaRing_c 7 / 28, daKokoopaSearchFire_c 27 / 35, daKokoopaThreewayBlitz_c 1 / 16, daKoopaFire_c 14 / 32, daKoopaJrForCastleDemo_c 2 / 84, daKoopaShipForAirshipDemo_c 1 / 15, daKoopaShipForCastleDemo_c 3 / 23, daLadder_c 11 / 17; with the self-test, **180**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=6 21 1 1 | 12 | 12 | 0 |
| RT_WARP=1 3 0 0 | 18 | 4,446 | 2 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- la_2e3d0: f0, a volatile register its callees leave (applyRotationZ's sine and cosine); nothing reads it after the return
- la_execute: one call of 259: the word at +0x404 (a pointer) is set in the native run and null in the PowerPC one, the state the PowerPC run left the ladder in; not traced further (see the open items)
The strict A/B of the same runs is identical.

The first `RT_WARP=6 21 1 1` verify run listed daKokoopaSearchFire_c's 19 functions too, and it stopped after the warp (`call to 00000000`, lr 0x8016C798). Under the verify every listed call runs twice on the same object, so the search fire's timer at +0x4FF stepped two a frame (its differences were only that byte, one ahead per call) and the fire ran ahead of the game. The run above is the same one without those 19: no crash, no differences. Their strict A/B (the same course, single runs) is identical, and the self-test covers them.

**Self-test** (`RT_GM_SELFTEST=obj08`, x_mixed, `RT_WARP=6,21,1,1`): 123 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **36,900 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects KERONPA_FIRE .. LADDER (obj-08)
daKeronpaFire_c, daKinokoLift_c, daKinokoLiftParent_c, daKokoopaBall_c, daKokoopaRing_c, daKokoopaSearchFire_c, daKokoopaThreewayBlitz_c, daKoopaFire_c, daKoopaJrForCastleDemo_c, daKoopaShipForAirshipDemo_c, daKoopaShipForCastleDemo_c and daLadder_c (d_basesNP, 0x8081FDC0-0x8082ED6F) are native: 362 functions in gm_obj_08.c, structured, their states named from the StateIDs; 57 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 2 course runs.

## DECOMP.md row (draft)

| obj-08 | gm_obj_08.c: KERONPA_FIRE .. LADDER, 12 profiles in 12 units (362 functions) | strict A/B identical (4 inputs + 2 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj08 |

## Open items

1. Unreached (182 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daKeronpaFire_c 8, daKinokoLift_c 24, daKinokoLiftParent_c 4, daKokoopaBall_c 33, daKokoopaRing_c 14, daKokoopaSearchFire_c 4, daKokoopaThreewayBlitz_c 11, daKoopaFire_c 13, daKoopaJrForCastleDemo_c 37, daKoopaShipForAirshipDemo_c 13, daKoopaShipForCastleDemo_c 17, daLadder_c 4.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. daLadder_c's execute: the one register-verify difference (+0x404) is put down to the first run's state but not traced to the field's writer.
4. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
