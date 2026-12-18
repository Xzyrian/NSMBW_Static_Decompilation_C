# HANDOFF: stage 6, boss-05 (the bosses EN_BOSS_LUDWIG .. EN_BOSS_WENDY)

Branch `stage6/boss-05`, from `stage6/boss-04` with main_working 8b86829 merged in: merge the earlier boss rows first, or this one brings them.

## Extents

d_en_bossNP, linked **0x80B59F00-0x80B73A7B** (from EN_BOSS_LUDWIG's build to the end of the module's code), 4 units, all in the new
**runtime/gm_boss_05.c** (632 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80B59F00-0x80B5F5DF | EN_BOSS_LUDWIG (247) | daEnBossLudwig_c (0x80B84028) | 4,376 | 22 | 133 |
| 0x80B5F5E0-0x80B6319F | EN_BOSS_MORTON (245) | daEnBossMorton_c (0x80B852F8) | 3,744 | 14 | 101 |
| 0x80B631A0-0x80B671CF | EN_BOSS_ROY (246) | daEnBossRoy_c (0x80B86360) | 4,328 | 17 | 109 |
| 0x80B671D0-0x80B73A7B | EN_BOSS_WENDY (242) | daEnBossWendy_c (0x80B87594) | 3,992 | - | 289 |

Names: the classes' from the StateID names their static inits register; the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 131 from gm_eb_boss.c; 501 were recompiled only.

## Shared-file changes

- runtime/gm_eb_boss.c: the 131 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  boss-05, ... d_en_bossNP, linked 0x80B59F00-0x80B73A7B", with the 632 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_boss_05.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_boss_05.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 632>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 27,461 | 0 |
| s_stock_1-1 (300 s) | 17,677 | 0 |
| d_no_input (300 s) | 19,434 | 0 |
| the goal recipe (420 s) | 24,037 | 0 |
| course 04-22, area 2, entrance 1 (200 s) | 12,047 | 0 |
| course 02-22, area 2, entrance 1 (200 s) | 11,618 | 0 |
| course 07-22, area 2, entrance 1 (200 s) | 11,548 | 0 |
| course 06-22, area 2, entrance 1 (200 s) | 11,278 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 632>` on the four stock inputs and the course / spawn runs):
**287 of the 632** run - daEnBossLudwig_c 58 / 133, daEnBossMorton_c 40 / 101, daEnBossRoy_c 59 / 109, daEnBossWendy_c 130 / 289; with the self-test, **415**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=3 21 1 1 | 78 | 43,463 | 4 |
| RT_WARP=1 21 1 1 | 78 | 40,211 | 4 |
| RT_WARP=6 21 1 1 | 78 | 41,245 | 4 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ebw_6a970: a static initializer: it registers its global object (__register_global_object) on the list the module's first run already put it on, so the list links (and the r3 its callee leaves) differ the second time
- ebw_6d110: a static initializer: it registers its global object (__register_global_object) on the list the module's first run already put it on, so the list links (and the r3 its callee leaves) differ the second time
- ebw_6e1a0: a static initializer: it registers its global object (__register_global_object) on the list the module's first run already put it on, so the list links (and the r3 its callee leaves) differ the second time
- ebw_initLayout: poll counts only: it is called every frame until its archive is loaded (loadArc), and its layout callees (m2d::EmbedLayout_c) run by their hle_ entries in the native version (native loops, not counted)
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=boss05`, x_mixed, `RT_WARP=3,21,1,1`): 253 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **75,900 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the bosses EN_BOSS_LUDWIG .. EN_BOSS_WENDY (boss-05)
daEnBossLudwig_c, daEnBossMorton_c, daEnBossRoy_c and daEnBossWendy_c (d_en_bossNP, 0x80B59F00-0x80B73A7B) are native: 632 functions in gm_boss_05.c, structured, their states named from the StateIDs; 131 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 4 course runs.

## DECOMP.md row (draft)

| boss-05 | gm_boss_05.c: EN_BOSS_LUDWIG .. EN_BOSS_WENDY, 4 profiles in 4 units (632 functions) | strict A/B identical (4 inputs + 4 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss05 |

## Open items

1. Unreached (217 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBossLudwig_c 47, daEnBossMorton_c 45, daEnBossRoy_c 30, daEnBossWendy_c 95.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
