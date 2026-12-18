# HANDOFF: stage 6, boss-03 (the bosses EN_BOSS_IGGY .. EN_BOSS_KOOPA)

Branch `stage6/boss-03`, from `stage6/boss-02` with main_working 8b86829 merged in: merge the earlier boss rows first, or this one brings them.

## Extents

d_en_bossNP, linked **0x80B34EF0-0x80B45F1F** (from EN_BOSS_IGGY's build to EN_BOSS_KOOPA_DEMO_CAGE's, the next row's first), 3 units, all in the new
**runtime/gm_boss_03.c** (403 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80B34EF0-0x80B38FEF | EN_BOSS_IGGY (243) | daEnBossIggy_c (0x80B7BB78) | 3,712 | 18 | 109 |
| 0x80B38FF0-0x80B3DF1F | EN_BOSS_KAMECK (195) | daEnBossKameck_c (0x80B7CB2C) | 4,664 | 24 | 151 |
| 0x80B3DF20-0x80B45F1F | EN_BOSS_KOOPA (257) | daEnBossKoopa_c (0x80B7E750) | 5,576 | 17 | 143 |

Names: the classes' from the StateID names their static inits register; the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 62 from gm_eb_boss.c; 341 were recompiled only.

## Shared-file changes

- runtime/gm_eb_boss.c: the 62 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  boss-03, ... d_en_bossNP, linked 0x80B34EF0-0x80B45F1F", with the 403 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_boss_03.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_boss_03.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 403>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 27,854 | 0 |
| s_stock_1-1 (300 s) | 17,471 | 0 |
| d_no_input (300 s) | 19,939 | 0 |
| the goal recipe (420 s) | 24,989 | 0 |
| course 05-22, area 2, entrance 1 (200 s) | 12,999 | 0 |
| course 08-24, area 4, entrance 6 (`RT_TEST_POS=4800,3776,-704`) (200 s) | 12,862 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 403>` on the four stock inputs and the course / spawn runs):
**136 of the 403** run - daEnBossIggy_c 67 / 109, daEnBossKameck_c 27 / 151, daEnBossKoopa_c 42 / 143; with the self-test, **246**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=4 21 1 1 | 64 | 64 | 2 |
| RT_WARP=7 23 3 6 RT_TEST_POS=4800 3776 -704 | 80 | 14,583 | 7 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ebi_34fa0: the collider's list link (+0x158, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from the list the first run already added to
- ebi_execute: the float at +0x674, which the boss's per-frame update (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- en_3e490: the byte at +0x5FA (a block it allocates with __nw / __nwa: its address): the first run's block is still held, so the second run gets another
- en_3e520: a byte of the collider's at +0x78B (ActivePhysics_InitWithStruct / AddToList): its list state, from the list the first run already added to
- en_3ecc0: poll counts only (1 call in 86): its matrix callees run by their hle_ entries in the native version (native loops, not counted)
- en_40df0: cr1 only (a volatile field), left by its callees
- en_40ee0: the float at +0x674, which the boss's per-frame update (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- en_execute: the float at +0x674, which the boss's per-frame update (DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical; and poll counts
- en_mvtEBA8_C: f0, a volatile register its callees leave (164 calls in 12,728)
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=boss03`, x_mixed, `RT_WARP=4,21,1,1`): 183 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **54,900 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the bosses EN_BOSS_IGGY .. EN_BOSS_KOOPA (boss-03)
daEnBossIggy_c, daEnBossKameck_c and daEnBossKoopa_c (d_en_bossNP, 0x80B34EF0-0x80B45F1F) are native: 403 functions in gm_boss_03.c, structured, their states named from the StateIDs; 62 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 2 course runs.

## DECOMP.md row (draft)

| boss-03 | gm_boss_03.c: EN_BOSS_IGGY .. EN_BOSS_KOOPA, 3 profiles in 3 units (403 functions) | strict A/B identical (4 inputs + 2 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss03 |

## Open items

1. Unreached (157 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBossIggy_c 31, daEnBossKameck_c 71, daEnBossKoopa_c 55.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
