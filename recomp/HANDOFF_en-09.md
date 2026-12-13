# HANDOFF: stage 6, en-09 (the enemies EN_ITEM .. EN_JUGEM_BODY)

Branch `stage6/en-09`, from `stage6/en-08` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x80A26AC0-0x80A38A3F** (from EN_ITEM's build to EN_JUMPDAI's, the next row's first), 10 units, all in the new
**runtime/gm_en_09.c** (361 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A26AC0-0x80A2D64F | EN_ITEM (60) | daEnItem_c (0x80AF1210) | 3,688 | 21 | 121 |
| 0x80A2D650-0x80A2E72F | EN_ITEM_IVY (567) | daEnItemIvy_c (0x80AF1BF8) | 1,792 | 3 | 25 |
| 0x80A2E730-0x80A2E84F | EN_IWAO (343) | daEnIwao_c (0x80AF1FD0) | 1,320 | - | 7 |
| 0x80A2E850-0x80A318AF | EN_JELLY_FISH (353) | daEnJellyFish_c (0x80AF2370) | 2,256 | 5 | 47 |
| 0x80A318B0-0x80A3226F | EN_JIMEN_BIG_FPAKKUN (102) | daEnJimenBigFpakkun_c (0x80AF27F8) | 1,920 | - | 21 |
| 0x80A32270-0x80A329AF | EN_JIMEN_BIG_PAKKUN (100) | daEnJimenBigPakkun_c (0x80AF2AD0) | 1,920 | - | 12 |
| 0x80A329B0-0x80A3381F | EN_JIMEN_FPAKKUN (101) | daEnJimenFPakkun_c (0x80AF2DD0) | 1,920 | 3 | 23 |
| 0x80A33820-0x80A3431F | EN_JIMEN_PAKKUN (99) | daEnJimenPakkun_c (0x80AF31D8) | 1,912 | 2 | 12 |
| 0x80A34320-0x80A367EF | EN_JUGEM (83), EN_JUGEM_COIN (84) | daEnJugem_c (0x80AF3618) | 1,832 | 6 | 48 |
| 0x80A367F0-0x80A38A3F | EN_JUGEM_BODY (86) | daEnJugemBody_c (0x80AF3AF0) | 2,096 | 4 | 45 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnIwao_c, daEnJimenBigFpakkun_c, daEnJimenBigPakkun_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 117 from gm_en_enemies.c; 244 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 117 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-09, ... d_enemiesNP, linked 0x80A26AC0-0x80A38A3F", with the 361 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_09.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_09.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:60:0:64:32;4810:567:0:96:32;4820:343:0:128:32;4830:84:0:160:32;4840:86:0:192:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 361>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 26,664 | 0 |
| s_stock_1-1 (300 s) | 17,039 | 0 |
| d_no_input (300 s) | 17,150 | 0 |
| the goal recipe (420 s) | 22,520 | 0 |
| course 02-05, entrance 2 (`RT_TEST_POS=4800,4736,-640`) (200 s) | 11,605 | 0 |
| course 08-04, area 2, entrance 2 (200 s) | 11,024 | 0 |
| course 02-03, area 4, entrance 1 (`RT_TEST_POS=4800,7595,-752`) (200 s) | 12,530 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 361>` on the four stock inputs and the course / spawn runs):
**199 of the 361** run - daEnItem_c 61 / 121, daEnItemIvy_c 14 / 25, daEnIwao_c 5 / 7, daEnJellyFish_c 37 / 47, daEnJimenBigFpakkun_c 6 / 21, daEnJimenBigPakkun_c 7 / 12, daEnJimenFPakkun_c 13 / 23, daEnJimenPakkun_c 7 / 12, daEnJugem_c 24 / 48, daEnJugemBody_c 25 / 45; with the self-test, **261**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=1 4 0 2 RT_TEST_POS=4800 4736 -640 | 24 | 1,348 | 6 |
| RT_WARP=7 3 1 2 | 18 | 231 | 5 |
| RT_WARP=1 2 3 1 RT_TEST_POS=4800 7595 -752 | 22 | 3,960 | 2 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ej_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ej_initializeState_EntryJugem: poll counts, as ej_create, and r3 (it returns nothing), a volatile register its callees leave: the address of what they allocate, after the first run's
- ejb_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ejbf_finalUpdate: poll counts only (3 calls in 1,300 and 11 in 3,891): its callees run by their hle_ entries in the native version (native loops, not counted), over state the first run already moved
- ejf_2ec80: f1, a volatile register its callee (anmTexSrt_c::setFrameForEntry) leaves: the texture animation's frame, which the first run already stepped
- ejf_30e70: a float of the object's (+0x618, its texture animation's rate) from the animation state the first run already stepped
- ejf_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ejf_execute: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- ejf_initializeState_Wait: the random time at +0x890 (the LCG step 0x19660D / 0x3C6EF35F it passes on), from the seed the first run already stepped
- ejp_339d0: a byte of the object's (+0x773) it sets with dGameCom::rndInt, from the seed the first run already stepped
- ejp_33a70: the float at +0x5B4, the movement the first run already applied (HandleYSpeed / doSpriteMovement)
- enjf_executeState_Wait: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en09`, s_stock_quicksave): 99 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **29,700 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_ITEM .. EN_JUGEM_BODY (en-09)
daEnItem_c, daEnItemIvy_c, daEnIwao_c, daEnJellyFish_c, daEnJimenBigFpakkun_c, daEnJimenBigPakkun_c, daEnJimenFPakkun_c, daEnJimenPakkun_c, daEnJugem_c and daEnJugemBody_c (d_enemiesNP, 0x80A26AC0-0x80A38A3F) are native: 361 functions in gm_en_09.c, structured, their states named from the StateIDs; 117 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

## DECOMP.md row (draft)

| en-09 | gm_en_09.c: EN_ITEM .. EN_JUGEM_BODY, 11 profiles in 10 units (361 functions) | strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en09 |

## Open items

1. Unreached (100 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnItem_c 36, daEnItemIvy_c 5, daEnJellyFish_c 9, daEnJimenBigFpakkun_c 7, daEnJimenBigPakkun_c 4, daEnJimenFPakkun_c 5, daEnJimenPakkun_c 3, daEnJugem_c 15, daEnJugemBody_c 16.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
