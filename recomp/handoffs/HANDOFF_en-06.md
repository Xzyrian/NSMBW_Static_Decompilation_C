# HANDOFF: stage 6, en-06 (the enemies EN_DOOR .. EN_GAKE_NOKO)

Branch `stage6/en-06`, from `stage6/en-05` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x809F5660-0x80A0414F** (from EN_DOOR's build to EN_GESSO's, the next row's first), 11 units, all in the new
**runtime/gm_en_06.c** (351 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x809F5660-0x809F5ACF | EN_DOOR (228) | daEnDoor_c (0x80AE7EC8) | 1,504 | - | 13 |
| 0x809F5AD0-0x809F7C9F | EN_DOSUN (81), EN_BIGDOSUN (82) | daEnDosun_c (0x80AE8268) | 1,520 | 9 | 53 |
| 0x809F7CA0-0x809F857F | EN_EATJUGEM (85) | daEnEatJugem_c (0x80AE8800) | 1,520 | 1 | 12 |
| 0x809F8580-0x809F86EF | EN_ENV (126) | daEnEnv_c (0x80AE8B68) | 1,352 | - | 6 |
| 0x809F86F0-0x809F8BDF | EN_FIREBROS (110) | daEnFirebros_c (0x80AE8DF4) | 2,128 | - | 17 |
| 0x809F8BE0-0x809F9EFF | EN_FIREBAR (88) | daEnFireBar_c (0x80AE9188) | 9,360 | 1 | 27 |
| 0x809F9F00-0x809FDEBF | EN_FIRESNAKE (194) | daEnFireSnake_c (0x80AE9620) | 5,344 | 14 | 83 |
| 0x809FDEC0-0x809FE86F | EN_FIXATION_ICICLE (511) | daEnFixationIcicle_c (0x80AE9DF8) | 1,464 | 1 | 18 |
| 0x809FE870-0x80A0000F | EN_FRUIT (380) | daEnFruit_c (0x80AEA180) | 1,664 | 1 | 34 |
| 0x80A00010-0x80A024EF | EN_GABON (373) | daEnGabon_c (0x80AEA5B0) | 1,640 | 6 | 49 |
| 0x80A024F0-0x80A0414F | EN_GAKE_NOKO (544) | daEnGakeNoko_c (0x80AEAAA0) | 1,824 | 8 | 39 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnDoor_c, daEnEnv_c, daEnFirebros_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 41 from gm_en_enemies.c; 310 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 41 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-06, ... d_enemiesNP, linked 0x809F5660-0x80A0414F", with the 351 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_06.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_06.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:85:0:64:32;4810:544:0:96:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 351>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 23,861 | 0 |
| s_stock_1-1 (300 s) | 16,151 | 0 |
| d_no_input (300 s) | 18,159 | 0 |
| the goal recipe (420 s) | 22,520 | 0 |
| course 02-02, entrance 2 (`RT_TEST_POS=4800,2272,-464`) (200 s) | 11,740 | 0 |
| course 01-20, area 2, entrance 1 (`RT_TEST_POS=4800,2608,-496`) (200 s) | 13,041 | 0 |
| course 01-03, entrance 1 (`RT_TEST_POS=4800,2784,-608`) (200 s) | 11,543 | 0 |
| course 01-26, entrance 1 (200 s) | 13,381 | 0 |
| course 01-24, entrance 2 (`RT_TEST_POS=4800,6304,-288`) (200 s) | 13,002 | 0 |
| course 03-03, area 2 (200 s) | 11,564 | 0 |
| course 02-03, area 4, entrance 1 (`RT_TEST_POS=4800,6944,-656`) (200 s) | 12,181 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 351>` on the four stock inputs and the course / spawn runs):
**123 of the 351** run - daEnDoor_c 12 / 13, daEnDosun_c 13 / 53, daEnEatJugem_c 7 / 12, daEnEnv_c 6 / 6, daEnFirebros_c 9 / 17, daEnFireBar_c 19 / 27, daEnFireSnake_c 2 / 83, daEnFixationIcicle_c 11 / 18, daEnFruit_c 13 / 34, daEnGabon_c 29 / 49, daEnGakeNoko_c 2 / 39; with the self-test, **195**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=1 1 0 2 RT_TEST_POS=4800 2272 -464 | 18 | 36 | 6 |
| RT_WARP=0 19 1 1 RT_TEST_POS=4800 2608 -496 | 12 | 23 | 1 |
| RT_WARP=0 2 0 1 RT_TEST_POS=4800 2784 -608 | 13 | 21 | 3 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ef3_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ef3_execute: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- ef3_executeState_Wait: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- eg_980: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to (it creates an actor: dStageActor_c::create)
- eg_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eg_execute: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- eg_executeState_Attack: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- eg_initializeState_Attack: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eg_setAnim_f10: cr1 only (a volatile field), left by its callees
- enf_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en06`, x_mixed, `RT_WARP=1,1,0,2` `RT_TEST_POS=4800,2272,-464`): 104 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **31,200 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_DOOR .. EN_GAKE_NOKO (en-06)
daEnDoor_c, daEnDosun_c, daEnEatJugem_c, daEnEnv_c, daEnFirebros_c, daEnFireBar_c, daEnFireSnake_c, daEnFixationIcicle_c, daEnFruit_c, daEnGabon_c and daEnGakeNoko_c (d_enemiesNP, 0x809F5660-0x80A0414F) are native: 351 functions in gm_en_06.c, structured, their states named from the StateIDs; 41 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| en-06 | gm_en_06.c: EN_DOOR .. EN_GAKE_NOKO, 12 profiles in 11 units (351 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en06 |

## Open items

1. Unreached (156 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnDoor_c 1, daEnDosun_c 25, daEnEatJugem_c 2, daEnFirebros_c 4, daEnFireSnake_c 62, daEnFixationIcicle_c 6, daEnFruit_c 16, daEnGabon_c 14, daEnGakeNoko_c 26.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
