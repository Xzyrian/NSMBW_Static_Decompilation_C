# HANDOFF: stage 6, en-05 (the enemies EN_COIN_ANGLE .. EN_UP_DOKAN_PAKKUN)

Branch `stage6/en-05`, from `stage6/en-04` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x809E4E60-0x809F565F** (from EN_COIN_ANGLE's build to EN_DOOR's, the next row's first), 17 units, all in the new
**runtime/gm_en_05.c** (350 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x809E4E60-0x809E5FAF | EN_COIN_ANGLE (530) | daEnCoinAngle_c (0x80AE264C) | 2,808 | 2 | 21 |
| 0x809E5FB0-0x809E6C1F | EN_COIN_FLOOR (404) | daEnCoinFloor_c (0x80AE2D14) | 2,328 | 2 | 17 |
| 0x809E6C20-0x809E750F | EN_COIN_JUGEM (402) | daEnCoinJugem_c (0x80AE33E8) | 2,560 | 2 | 17 |
| 0x809E7510-0x809E7DDF | EN_COIN_JUMP (403) | daEnCoinJump_c (0x80AE3AAC) | 2,280 | 1 | 13 |
| 0x809E7DE0-0x809E890F | EN_COIN_VOLT (405) | daEnCoinVolt_c (0x80AE4124) | 2,792 | 1 | 13 |
| 0x809E8910-0x809E954F | EN_COIN_WATER (408) | daEnCoinWater_c (0x80AE47A4) | 2,784 | 1 | 15 |
| 0x809E9550-0x809EA12F | EN_COIN_WIND (406) | daEnCoinWind_c (0x80AE4E1C) | 2,792 | 2 | 17 |
| 0x809EA130-0x809ED40F | EN_CRASHER (139) | daEnCrasher_c (0x80AE5548) | 1,704 | 9 | 68 |
| 0x809ED410-0x809EF87F | EN_CROW (178) | daEnCrow_c (0x80AE5B50) | 1,816 | 8 | 45 |
| 0x809EF880-0x809F05BF | EN_DOWN_DOKAN_FPAKKUN (96) | daEnDokanFPakkunDown_c (0x80AE606C) | 1,888 | 1 | 25 |
| 0x809F05C0-0x809F10DF | EN_LEFT_DOKAN_FPAKKUN (98) | daEnDokanFPakkunLeft_c (0x80AE6424) | 1,888 | 1 | 16 |
| 0x809F10E0-0x809F1C5F | EN_RIGHT_DOKAN_FPAKKUN (97) | daEnDokanFPakkunRight_c (0x80AE67DC) | 1,888 | 1 | 16 |
| 0x809F1C60-0x809F290F | EN_UP_DOKAN_FPAKKUN (95) | daEnDokanFPakkunUp_c (0x80AE6B94) | 1,888 | 1 | 17 |
| 0x809F2910-0x809F345F | EN_DOWN_DOKAN_PAKKUN (92) | daEnDokanPakkunDown_c (0x80AE6F44) | 1,768 | 1 | 13 |
| 0x809F3460-0x809F3F5F | EN_LEFT_DOKAN_PAKKUN (94) | daEnDokanPakkunLeft_c (0x80AE731C) | 1,768 | 1 | 12 |
| 0x809F3F60-0x809F4A5F | EN_RIGHT_DOKAN_PAKKUN (93) | daEnDokanPakkunRight_c (0x80AE76F4) | 1,768 | 1 | 12 |
| 0x809F4A60-0x809F565F | EN_UP_DOKAN_PAKKUN (91) | daEnDokanPakkunUp_c (0x80AE7ACC) | 1,768 | 1 | 13 |

Names: the classes' from the StateID names their static inits register; the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 93 from gm_en_enemies.c; 257 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 93 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-05, ... d_enemiesNP, linked 0x809E4E60-0x809F565F", with the 350 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_05.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_05.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:402:0:64:32;4810:403:0:96:32;4820:408:0:128:32;4830:406:0:160:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 350>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 14,755 | 0 |
| s_stock_1-1 (300 s) | 8,357 | 0 |
| d_no_input (300 s) | 17,087 | 0 |
| the goal recipe (420 s) | 21,928 | 0 |
| course 07-21 (200 s) | 11,302 | 0 |
| 1-1, `RT_TEST_SPAWN` (`4800:402:0:64:32;4810:403:0:96:32;4820:408:0:128:32;4830:406:0:160:32`) (200 s) | 12,228 | 0 |
| course 07-21, area 4 (`RT_TEST_POS=4800,656,-304`) (200 s) | 11,770 | 0 |
| course 04-05, entrance 5 (`RT_TEST_POS=4800,5792,-928`) (200 s) | 12,497 | 0 |
| course 03-05, entrance 1 (`RT_TEST_POS=4800,608,-1472`) (200 s) | 12,496 | 0 |
| course 01-06 (`RT_TEST_POS=4800,1248,-384`) (200 s) | 8,982 | 0 |
| course 01-03, entrance 3 (200 s) | 12,018 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 350>` on the four stock inputs and the course / spawn runs):
**205 of the 350** run - daEnCoinAngle_c 15 / 21, daEnCoinFloor_c 13 / 17, daEnCoinJugem_c 14 / 17, daEnCoinJump_c 10 / 13, daEnCoinVolt_c 10 / 13, daEnCoinWater_c 13 / 15, daEnCoinWind_c 11 / 17, daEnCrasher_c 33 / 68, daEnCrow_c 24 / 45, daEnDokanFPakkunDown_c 6 / 25, daEnDokanFPakkunLeft_c 10 / 16, daEnDokanFPakkunRight_c 10 / 16, daEnDokanFPakkunUp_c 11 / 17, daEnDokanPakkunDown_c 3 / 13, daEnDokanPakkunLeft_c 7 / 12, daEnDokanPakkunRight_c 7 / 12, daEnDokanPakkunUp_c 8 / 13; with the self-test, **257**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=6 20 0 0 | 27 | 224 | 6 |
| RT_WARP=0 0 0 0 "RT_TEST_SPAWN=4800 402 0 64 32;4810 403 0 96 32;4820 408 0 128 32;4830 406 0 160 32" | 21 | 32 | 3 |
| RT_WARP=6 20 3 0 RT_TEST_POS=4800 656 -304 | 27 | 174 | 5 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ec_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ec_execute: a float of the object's (+0x5B4, its walk timer) that the first run already moved
- ec_executeState_Walk: the float at +0x5B4, as ec_execute
- ec_initializeState_Walk: the random time at +0x688 it sets with dGameCom::rndInt, from the seed the first run already stepped
- eca_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eca_execute: the dBg_ctr's list link (+0x53A, in the dBg_ctr at +1332): release then calc put the coin back on the list, which after the first run starts with the coin itself
- ecj_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ecj_execute: a byte (+0x947) of the member at +2256 that the background check sets (fn_80027B00), after the first run's dBg_ctr release and re-entry
- ecj_executeState_Jugemthrow: poll counts and the byte at +0x947, as ecj_execute
- enc_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- enc_execute: a float of the object's (+0x5B4) that the first run already moved
- enc_executeState_Appear: the float at +0x5B4, as enc_execute
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en05`, d_no_input): 94 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **28,200 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_COIN_ANGLE .. EN_UP_DOKAN_PAKKUN (en-05)
daEnCoinAngle_c, daEnCoinFloor_c, daEnCoinJugem_c, daEnCoinJump_c, daEnCoinVolt_c, daEnCoinWater_c, daEnCoinWind_c, daEnCrasher_c, daEnCrow_c, daEnDokanFPakkunDown_c, daEnDokanFPakkunLeft_c, daEnDokanFPakkunRight_c, daEnDokanFPakkunUp_c, daEnDokanPakkunDown_c, daEnDokanPakkunLeft_c, daEnDokanPakkunRight_c and daEnDokanPakkunUp_c (d_enemiesNP, 0x809E4E60-0x809F565F) are native: 350 functions in gm_en_05.c, structured, their states named from the StateIDs; 93 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| en-05 | gm_en_05.c: EN_COIN_ANGLE .. EN_UP_DOKAN_PAKKUN, 17 profiles in 17 units (350 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en05 |

## Open items

1. Unreached (93 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnCoinAngle_c 3, daEnCoinFloor_c 1, daEnCoinJump_c 1, daEnCoinVolt_c 1, daEnCoinWind_c 4, daEnCrasher_c 24, daEnCrow_c 15, daEnDokanFPakkunDown_c 12, daEnDokanFPakkunLeft_c 4, daEnDokanFPakkunRight_c 4, daEnDokanFPakkunUp_c 4, daEnDokanPakkunDown_c 8, daEnDokanPakkunLeft_c 4, daEnDokanPakkunRight_c 4, daEnDokanPakkunUp_c 4.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
