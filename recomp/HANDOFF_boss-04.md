# HANDOFF: stage 6, boss-04 (the bosses EN_BOSS_KOOPA_DEMO_CAGE .. EN_BOSS_LEMMY)

Branch `stage6/boss-04`, from `stage6/boss-03` with main_working 8b86829 merged in: merge the earlier boss rows first, or this one brings them.

## Extents

d_en_bossNP, linked **0x80B45F20-0x80B59EFF** (from EN_BOSS_KOOPA_DEMO_CAGE's build to EN_BOSS_LUDWIG's, the next row's first), 8 units, all in the new
**runtime/gm_boss_04.c** (443 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80B45F20-0x80B46CEF | EN_BOSS_KOOPA_DEMO_CAGE (615) | daEnBossKoopaDemoCage_c (0x80B7F260) | 1,712 | 3 | 23 |
| 0x80B46CF0-0x80B48CAF | EN_BOSS_KOOPA_DEMO_KAMECK (258) | daEnBossKoopaDemoKameck_c (0x80B7F8D0) | 1,920 | 4 | 28 |
| 0x80B48CB0-0x80B4ADEF | EN_BOSS_KOOPA_DEMO_PEACH (259) | daEnBossKoopaDemoPeach_c (0x80B7FE48) | 1,896 | 6 | 35 |
| 0x80B4ADF0-0x80B4CA0F | EN_BOSS_KOOPA_JR_A (305) | daEnBossKoopaJrA_c (0x80B80404) | 3,480 | 4 | 53 |
| 0x80B4CA10-0x80B4ECAF | EN_BOSS_KOOPA_JR_B (306) | daEnBossKoopaJrB_c (0x80B80B0C) | 3,448 | 8 | 47 |
| 0x80B4ECB0-0x80B5162F | EN_BOSS_KOOPA_JR_C (307) | daEnBossKoopaJrC_c (0x80B813B8) | 3,256 | 5 | 43 |
| 0x80B51630-0x80B5460F | EN_BOSS_LARRY (241) | daEnBossLarry_c (0x80B81E94) | 3,736 | 9 | 72 |
| 0x80B54610-0x80B59EFF | EN_BOSS_LEMMY (244) | daEnBossLemmy_c (0x80B82D40) | 4,080 | 22 | 142 |

Names: the classes' from the StateID names their static inits register; the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 84 from gm_eb_boss.c; 359 were recompiled only.

## Shared-file changes

- runtime/gm_eb_boss.c: the 84 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  boss-04, ... d_en_bossNP, linked 0x80B45F20-0x80B59EFF", with the 443 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_boss_04.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_boss_04.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

**Five loops are rewritten from the restructurer's output** (daEnBossKoopaJrA_c / JrB_c executeState_DemoSt, 0x80B4BA20 / 0x80B4D670, and three in JrC_c, 0x80B4F160 x2 / 0x80B4FB20). In each the original has two back edges into the loop's body, from a first test and from a second after it; the restructurer had made the first a `continue` to the loop's top, which skips the body (boss-01 found the same in 0x80B21A30). The first final run caught it (the airship rooms: three course runs with 5,000-7,500 fields different; a bisection found 0x80B4BA20). The loops are now `for (;;) { first test; if (!(C1)) { second test; if (C2) break; } GM_LOOP(); body }`, checked against the original (both branches to one label), and the A/B above is after the fix. The pipeline rejects that shape from here on (shape_check / fix_two_edges); no other row (all of obj, en, boss) and nothing else in main_working has it.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:615:0:64:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 443>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 29,917 | 0 |
| s_stock_1-1 (300 s) | 18,432 | 0 |
| d_no_input (300 s) | 17,867 | 0 |
| the goal recipe (420 s) | 12,002 | 0 |
| course 03-22, area 2, entrance 1 (200 s) | 6,230 | 0 |
| course 08-24, area 4, entrance 6 (`RT_TEST_POS=4800,3896,-592`) (200 s) | 7,334 | 0 |
| course 01-22, area 2, entrance 1 (200 s) | 12,559 | 0 |
| course 04-38, entrance 2 (200 s) | 12,693 | 0 |
| course 08-38, entrance 2 (200 s) | 12,606 | 0 |
| course 06-38, entrance 2 (`RT_TEST_POS=4800,5968,-720`) (200 s) | 12,233 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 443>` on the four stock inputs and the course / spawn runs):
**221 of the 443** run - daEnBossKoopaDemoCage_c 13 / 23, daEnBossKoopaDemoKameck_c 15 / 28, daEnBossKoopaDemoPeach_c 15 / 35, daEnBossKoopaJrA_c 21 / 53, daEnBossKoopaJrB_c 14 / 47, daEnBossKoopaJrC_c 21 / 43, daEnBossLarry_c 28 / 72, daEnBossLemmy_c 94 / 142; with the self-test, **300**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=2 21 1 1 | 61 | 67 | 4 |
| RT_WARP=7 23 3 6 RT_TEST_POS=4800 3896 -592 | 70 | 242,442 | 10 |
| RT_WARP=0 21 1 1 | 57 | 59 | 2 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ebkdk_474a0: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to
- ebkdk_475a0: the float at +0x63C, its animation's frame: it plays the model and the animation through their vtables (the members at +1352 and +1472), whose state the first run already stepped
- ebkdk_calcModel_71f0: poll counts only (a few calls): its callees run by their hle_ entries in the native version (native loops, not counted)
- ebkdk_execute: the float at +0x63C, its animation's frame: it plays the model and the animation through their vtables (the members at +1352 and +1472), whose state the first run already stepped
- ebkdk_finalUpdate: poll counts only (a few calls): its callees run by their hle_ entries in the native version (native loops, not counted)
- ebkdp_492c0: cr1 only (a volatile field), left by its callees
- ebkdp_49380: the float at +0x5B8, its animation's frame: it plays the model and the animation through their vtables (the members at +1352 and +1472), whose state the first run already stepped
- ebkdp_calcModel_90b0: poll counts only (a few calls): its callees run by their hle_ entries in the native version (native loops, not counted)
- ebkdp_execute: the float at +0x5B8, its animation's frame: it plays the model and the animation through their vtables (the members at +1352 and +1472), whose state the first run already stepped
- ebkdp_finalUpdate: poll counts only (a few calls): its callees run by their hle_ entries in the native version (native loops, not counted)
- ebl_516f0: the collider's list link (+0x158, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from the list the first run already added to
- ebl_execute: the float at +0x674, which the boss's per-frame update (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- en_54750: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to
- en_550e0: r3, the ID of the child it creates (createChild): the second run creates another, the next ID
- en_execute: the float at +0x674, which the boss's per-frame update (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- en_thunk_578c0: the float at +0x674, which the boss's per-frame update (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical (its tail call)
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=boss04`, x_mixed, `RT_WARP=2,21,1,1`): 161 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **48,300 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the bosses EN_BOSS_KOOPA_DEMO_CAGE .. EN_BOSS_LEMMY (boss-04)
daEnBossKoopaDemoCage_c, daEnBossKoopaDemoKameck_c, daEnBossKoopaDemoPeach_c, daEnBossKoopaJrA_c, daEnBossKoopaJrB_c, daEnBossKoopaJrC_c, daEnBossLarry_c and daEnBossLemmy_c (d_en_bossNP, 0x80B45F20-0x80B59EFF) are native: 443 functions in gm_boss_04.c, structured, their states named from the StateIDs; 84 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

## DECOMP.md row (draft)

| boss-04 | gm_boss_04.c: EN_BOSS_KOOPA_DEMO_CAGE .. EN_BOSS_LEMMY, 8 profiles in 8 units (443 functions) | strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss04 |

## Open items

1. Unreached (143 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBossKoopaDemoCage_c 7, daEnBossKoopaDemoKameck_c 7, daEnBossKoopaDemoPeach_c 14, daEnBossKoopaJrA_c 13, daEnBossKoopaJrB_c 23, daEnBossKoopaJrC_c 18, daEnBossLarry_c 27, daEnBossLemmy_c 34.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
