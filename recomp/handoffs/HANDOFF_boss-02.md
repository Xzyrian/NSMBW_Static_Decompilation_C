# HANDOFF: stage 6, boss-02 (the bosses EN_BOSS_CASTLE_LUDWIG .. EN_BOSS_CASTLE_WENDY)

Branch `stage6/boss-02`, from `stage6/boss-01` with main_working 1d2da74 merged in: merge the earlier boss rows first, or this one brings them.

## Extents

d_en_bossNP, linked **0x80B26A30-0x80B34EEF** (from EN_BOSS_CASTLE_LUDWIG's build to EN_BOSS_IGGY's, the next row's first), 4 units, all in the new
**runtime/gm_boss_02.c** (376 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80B26A30-0x80B2ACAF | EN_BOSS_CASTLE_LUDWIG (256) | daEnBossCastleLudwig_c (0x80B782D0) | 4,840 | 14 | 98 |
| 0x80B2ACB0-0x80B2E5CF | EN_BOSS_CASTLE_MORTON (254) | daEnBossCastleMorton_c (0x80B78FB0) | 4,112 | 15 | 93 |
| 0x80B2E5D0-0x80B3257F | EN_BOSS_CASTLE_ROY (249) | daEnBossCastleRoy_c (0x80B79D18) | 4,376 | 20 | 114 |
| 0x80B32580-0x80B34EEF | EN_BOSS_CASTLE_WENDY (250) | daEnBossCastleWendy_c (0x80B7ACC0) | 4,048 | 8 | 71 |

Names: the classes' from the StateID names their static inits register; the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 51 from gm_eb_boss.c; 325 were recompiled only.

## Shared-file changes

- runtime/gm_eb_boss.c: the 51 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  boss-02, ... d_en_bossNP, linked 0x80B26A30-0x80B34EEF", with the 376 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_boss_02.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_boss_02.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 376>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 29,270 | 0 |
| s_stock_1-1 (300 s) | 14,933 | 0 |
| d_no_input (300 s) | 10,287 | 0 |
| the goal recipe (420 s) | 12,170 | 0 |
| course 07-24, area 2, entrance 1 (`RT_TEST_POS=4800,2496,-1424`) (200 s) | 6,245 | 0 |
| course 02-24, area 2, entrance 1 (`RT_TEST_POS=4800,2496,-1408`) (200 s) | 7,280 | 0 |
| course 04-24, area 2, entrance 1 (`RT_TEST_POS=4800,2512,-1408`) (200 s) | 11,814 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 376>` on the four stock inputs and the course / spawn runs):
**89 of the 376** run - daEnBossCastleLudwig_c 26 / 98, daEnBossCastleMorton_c 11 / 93, daEnBossCastleRoy_c 32 / 114, daEnBossCastleWendy_c 20 / 71; with the self-test, **182**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=6 23 1 1 RT_TEST_POS=4800 2496 -1424 | 59 | 62,334 | 6 |
| RT_WARP=1 23 1 1 RT_TEST_POS=4800 2496 -1408 | 57 | 22,314 | 4 |
| RT_WARP=3 23 1 1 RT_TEST_POS=4800 2512 -1408 | 56 | 14,813 | 3 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ebcl_26dd0: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebcl_27050: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebcl_271f0: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebcl_27270: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebcl_293d0: the float at +0x674, which fn_800AE510 (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebcl_execute: the float at +0x674, which fn_800AE510 (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebcr_2e7d0: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebcr_2ee00: the float at +0x674, which fn_800AE510 (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebcr_calcModel_ea30: poll counts only (9 calls in 2,783): its callees run by their hle_ entries in the native version (native loops, not counted)
- ebcr_execute: the float at +0x674, which fn_800AE510 (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebcw_326c0: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebcw_33210: the float at +0x674, which fn_800AE510 (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebcw_execute: the float at +0x674, which fn_800AE510 (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=boss02`, x_mixed, `RT_WARP=6,23,1,1` `RT_TEST_POS=4800,2496,-1424`): 148 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **44,400 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the bosses EN_BOSS_CASTLE_LUDWIG .. EN_BOSS_CASTLE_WENDY (boss-02)
daEnBossCastleLudwig_c, daEnBossCastleMorton_c, daEnBossCastleRoy_c and daEnBossCastleWendy_c (d_en_bossNP, 0x80B26A30-0x80B34EEF) are native: 376 functions in gm_boss_02.c, structured, their states named from the StateIDs; 51 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

## DECOMP.md row (draft)

| boss-02 | gm_boss_02.c: EN_BOSS_CASTLE_LUDWIG .. EN_BOSS_CASTLE_WENDY, 4 profiles in 4 units (376 functions) | strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss02 |

## Open items

1. Unreached (194 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBossCastleLudwig_c 47, daEnBossCastleMorton_c 60, daEnBossCastleRoy_c 57, daEnBossCastleWendy_c 30.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
