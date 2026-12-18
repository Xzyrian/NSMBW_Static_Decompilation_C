# HANDOFF: stage 6, obj-02 (the barrel, the wind tag, Bowser Jr.'s bomb, the boomerang, the Bowser and Bowser Jr. scenes and the other stage objects built at 0x807C0E70-0x807D4F30)

Branch `stage6/obj-02`, from `stage6/obj-01` (fef3f15, which is from main_working 9d0d6e0 - still the latest at the push): merge obj-01 first, or this one alone brings both.

## Extents

d_basesNP, linked **0x807C0E70-0x807D5B0F** (from AC_BLOCK_ONEUP's build to AC_WATER_BUBBLE's, the next row's first), 13 units, all in the new
**runtime/gm_obj_02.c** (373 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807C0E70-0x807C110F | AC_BLOCK_ONEUP (385) | daBlockOneUp_c (0x8095310C) | 920 | - | 6 |
| 0x807C1110-0x807C35AF | BLOCK_TARU (418) | daBlockTaru_c (0x809532D8) | 1,712 | 4 | 46 |
| 0x807C35B0-0x807C437F | AC_BLOCK_WIND_TAG (39) | daBlockWindTag_c (0x80953520) | 1,032 | 3 | 22 |
| 0x807C4380-0x807C6AEF | BOMB_JR_C (304) | daBombJrC_c (0x809537D4) | 1,968 | 7 | 58 |
| 0x807C6AF0-0x807C7EFF | BOOMERANG (108) | daBoomerang_c (0x80953D28) | 1,144 | 5 | 31 |
| 0x807C7F00-0x807C8BAF | BOSS_KAMECK_DEMO (22) | daBossKameckDemo_c (0x80954050) | 1,000 | 2 | 23 |
| 0x807C8BB0-0x807C950F | AC_BOSS_KOOPA_BG_EFFECT (276) | daBossKoopaBGEffect_c (0x80954318) | 1,024 | 1 | 13 |
| 0x807C9510-0x807D007F | BOSS_KOOPA_DEMO (23) | daBossKoopaDemo_c (0x80954AA0) | 40,168 | 7 | 57 |
| 0x807D0080-0x807D2ACF | BOSS_KOOPA_JR_DEMO (26) | daBossKoopaJrDemo_c (0x80955034) | 1,168 | 5 | 47 |
| 0x807D2AD0-0x807D40EF | AC_BOSS_KOOPA_RUBBLE (275) | daBossKoopaRubble_c (0x80955438) | 1,328 | 4 | 26 |
| 0x807D40F0-0x807D4E6F | AC_BOSS_KOOPA_SCAFFOLD (274) | daBossKoopaScaffold_c (0x80955798) | 1,320 | 2 | 17 |
| 0x807D4E70-0x807D4F2F | BRANCH (210) | daBranch_c (0x80955994) | 920 | - | 3 |
| 0x807D4F30-0x807D5B0F | BROS_ICEBALL (118) | daBrosIceball_c (0x80955A78) | 1,000 | 3 | 24 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daBlockOneUp_c, daBranch_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (76, gm_state_ids.c's generated entries).

**Functions moved:** 97 from gm_bs_bases.c; 276 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 97 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-02, ... d_basesNP, linked 0x807C0E70-0x807D5B0F", with the 373 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_02.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Nothing else shared changed (the self-test lives in gm_obj_02.c; the course runs use obj-01's `RT_TEST_SPAWN`).

## How it was made

As obj-01 (the same scripts): converted, the frame locals kept (the dropped-access check: 39 functions checked, 0 missing), restructured (no gotos), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts' fixes made during obj-01 (unique names per address, member vtables told apart from the state templates, tail-call thunks) apply here from the start.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance): the airships' Bowser Jr. rooms (4, 6 and 8: the Jr. scenes and Jr. C's bombs), Bowser's castle's last areas (8-castle: the Bowser scene, its background effect, its scaffold and rubble), 8-tower 2 (Kamek's scene), 2-2 (the barrels), 2-4 (the wind tag), 1-3 (the 1-up block); obj-01's `RT_TEST_SPAWN` creates the boomerang, the rubble, the branch and the ice ball beside player 1 in 1-1 (`4800:108:0:64:32:bros;4820:275:0:96:32:obj_rubble;4840:210:0:128:0;4860:118:0:160:32`). The bomb (BOMB_JR_C) can't be spawned alone: it calls through its parent clown's pointer, and the PowerPC code fails the same way (a call to 0x6368616E) - the 8-airship run reaches it from Jr. C.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 373>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 13,473 | 0 |
| s_stock_1-1 (300 s) | 15,104 | 0 |
| d_no_input (300 s) | 18,556 | 0 |
| the goal recipe (420 s) | 22,277 | 0 |
| 8-airship from its boss entrance (Bowser Jr. C: the Jr. scene, the bombs) | 11,074 | 0 |
| 1-1, `RT_TEST_SPAWN` (the boomerang, the rubble, the branch, the ice ball) | 10,233 | 0 |
| 8-castle, area 4 (the Bowser scene, its effect, the scaffold, the rubble) | 10,294 | 0 |
| 2-2 at the barrels (`RT_TEST_POS`) | 9,985 | 0 |
| 2-4 (the wind tag) | 10,088 | 0 |
| 8-tower 2, area 2 (Kamek's scene) | 11,428 | 0 |
| 1-3 at the 1-up block (`RT_TEST_POS`) | 11,554 | 0 |
| 6-airship's boss room (Bowser Jr. B) | 12,514 | 0 |
| 4-airship's boss room (Bowser Jr. A) | 12,255 | 0 |

All course runs: x_mixed.txt, 200 s, `RT_WARP` to the course (and `RT_TEST_POS` where the object is far from the entrance).

**Reach** (`RT_GM_VERIFY=count:<all 373>` on the four stock inputs and the course / spawn runs):
**188 of the 373** run - daBlockOneUp_c 5 / 6, daBlockTaru_c 17 / 46, daBlockWindTag_c 13 / 22, daBombJrC_c 32 / 58, daBoomerang_c 11 / 31, daBossKameckDemo_c 11 / 23, daBossKoopaBGEffect_c 12 / 13, daBossKoopaDemo_c 24 / 57, daBossKoopaJrDemo_c 27 / 47, daBossKoopaRubble_c 16 / 26, daBossKoopaScaffold_c 3 / 17, daBranch_c 3 / 3, daBrosIceball_c 14 / 24; with the self-test, **260**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| 8-airship (240 s) | 44 | 42,141 | 4 |
| 1-1 with RT_TEST_SPAWN (240 s) | 42 | 2,370 | 5 |
| 8-castle area 4 (240 s) | 39 | 16,421 | 2 |
| 2-2 at the barrels (240 s) | 32 | 161,513 | 0 |
| 8-tower 2 area 2 (240 s) | 25 | 327 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state):
- volatile registers the callees leave that count what the first run already created or found: r5 one or two higher in the ice ball's execute and its helpers (0x807D5380 ..: the effects and sounds the first run started), r5 / r4 in Bowser Jr.'s scene's helpers (0x807D0960, 0x807D1030), f3 / f4 in the Bowser scene's helper 0x807CB3E0 (a path the first run's state change switched);
- poll counts of loops over the actor lists and the scenes' timers (Bowser Jr.'s scene 5,864 against 5,828; 0x807D1030 16 against 775 once the first run had ended the wait; the Bowser scene 1,013 against 1,010);
- Kamek's scene (0x807C7F60): r3 1 against 0 - MakeMarioEnterDemoMode, which the first run already called, answers differently;
- the bomb (0x807C4C50): the byte + 0x15A (a countdown the first run already stepped).
No run stopped. The strict A/B of the same courses is identical.

**Self-test** (`RT_GM_SELFTEST=obj02`, the barrel's execute, 2-2 at the barrels): 127 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **38,100 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the barrel, the wind tag, Bowser Jr.'s bomb, the boomerang, the Bowser / Bowser Jr. / Kamek scenes and the other stage objects at 0x807C0E70 (obj-02)
daBlockOneUp_c, daBlockTaru_c, daBlockWindTag_c, daBombJrC_c, daBoomerang_c, daBossKameckDemo_c, daBossKoopaBGEffect_c, daBossKoopaDemo_c, daBossKoopaJrDemo_c, daBossKoopaRubble_c, daBossKoopaScaffold_c, daBranch_c and daBrosIceball_c (d_basesNP, 0x807C0E70-0x807D5B0F) are native: 373 functions in gm_obj_02.c, structured, their states named from the StateIDs; 97 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and nine course runs.

## DECOMP.md row (draft)

| obj-02 | gm_obj_02.c: AC_BLOCK_ONEUP .. BROS_ICEBALL, 13 profiles in 13 units (373 functions) | strict A/B identical (4 inputs + 9 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj02 |

## Open items

1. Unreached (113 with the self-test): the Bowser scene's later states and the Jr. scenes' battle-end parts (a recorded input that wins those fights), the barrel's carry / throw (player 1 never picks one up), the scaffold's fall, the deleting destructors.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
