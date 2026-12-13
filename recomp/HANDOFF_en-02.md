# HANDOFF: stage 6, en-02 (the enemies EN_BIG_HANACHAN .. EN_BLACK_PAKKUN)

Branch `stage6/en-02`, from `stage6/en-01` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x809B1F00-0x809BEDBF** (from EN_BIG_HANACHAN's build to EN_BLOCK's, the next row's first), 13 units, all in the new
**runtime/gm_en_02.c** (353 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x809B1F00-0x809B423F | EN_BIG_HANACHAN (175) | daEnBigHanachan_c (0x80AD7F18) | 2,360 | 2 | 53 |
| 0x809B4240-0x809B662F | EN_BIG_ICICLE (553) | daEnBigIcicle_c (0x80AD83A0) | 2,544 | 9 | 52 |
| 0x809B6630-0x809B73DF | EN_BIG_MET (543) | daEnBigMet_c (0x80AD8960) | 1,944 | 2 | 28 |
| 0x809B73E0-0x809B88FF | EN_BIG_TOGETEKKYU (90) | daEnBigTogetekkyu_c (0x80AD8D20) | 1,944 | 2 | 31 |
| 0x809B8900-0x809B9E2F | EN_BIGBLOCK (499) | daEnBigBlock_c (0x80AD9158) | 2,080 | 4 | 32 |
| 0x809B9E30-0x809BA2CF | EN_BIGPILE_LEFT (182) | daEnBigpileLeft_c (0x80AD95D8) | 1,744 | - | 15 |
| 0x809BA2D0-0x809BA6CF | EN_BIGPILE_RIGHT (181) | daEnBigpileRight_c (0x80AD9888) | 1,744 | - | 9 |
| 0x809BA6D0-0x809BAA1F | EN_BIGPILE_UNDER (179) | daEnBigpileUnder_c (0x80AD9B38) | 1,744 | - | 10 |
| 0x809BAA20-0x809BAD6F | EN_BIGPILE_UPPER (180) | daEnBigpileUpper_c (0x80AD9DE8) | 1,744 | - | 10 |
| 0x809BAD70-0x809BC52F | EN_MORTON_BIGPILE (187) | daEnMortonBigPile_c (0x80ADA0C8) | 1,704 | 6 | 51 |
| 0x809BC530-0x809BDA7F | EN_BIRIKYU (141) | daEnBirikyu_c (0x80ADA5F8) | 1,840 | 3 | 29 |
| 0x809BDA80-0x809BE23F | EN_BIRIKYU_MAKER (143) | daEnBirikyuMaker_c (0x80ADA9E8) | 1,584 | - | 17 |
| 0x809BE240-0x809BEDBF | EN_BLACK_PAKKUN (557) | daEnBlackPakkun_c (0x80ADACA8) | 1,536 | 2 | 16 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnBigpileLeft_c, daEnBigpileRight_c, daEnBigpileUnder_c, daEnBigpileUpper_c, daEnBirikyuMaker_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 21 from gm_en_enemies.c; 332 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 21 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-02, ... d_enemiesNP, linked 0x809B1F00-0x809BEDBF", with the 353 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_02.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_02.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:543:0:64:32;4810:499:0:96:32;4820:143:0:128:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 353>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 38,006 | 0 |
| s_stock_1-1 (300 s) | 24,037 | 0 |
| d_no_input (300 s) | 26,813 | 0 |
| the goal recipe (420 s) | 29,171 | 0 |
| course 03-03, area 3, entrance 5 (200 s) | 16,537 | 0 |
| course 05-02, entrance 2 (`RT_TEST_POS=4800,2896,-512`) (200 s) | 15,626 | 0 |
| course 06-22, area 2, entrance 1 (200 s) | 15,286 | 0 |
| course 07-24, entrance 1 (200 s) | 14,774 | 0 |
| course 04-24 (`RT_TEST_POS=4800,944,-420`) (200 s) | 15,212 | 0 |
| course 08-02, entrance 3 (200 s) | 13,722 | 0 |
| course 03-22, entrance 6 (200 s) | 13,470 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 353>` on the four stock inputs and the course / spawn runs):
**180 of the 353** run - daEnBigHanachan_c 30 / 53, daEnBigIcicle_c 28 / 52, daEnBigMet_c 8 / 28, daEnBigTogetekkyu_c 18 / 31, daEnBigBlock_c 4 / 32, daEnBigpileLeft_c 11 / 15, daEnBigpileRight_c 8 / 9, daEnBigpileUnder_c 10 / 10, daEnBigpileUpper_c 10 / 10, daEnMortonBigPile_c 30 / 51, daEnBirikyu_c 13 / 29, daEnBirikyuMaker_c 0 / 17, daEnBlackPakkun_c 10 / 16; with the self-test, **255**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=2 2 2 5 | 16 | 29 | 2 |
| RT_WARP=4 1 0 2 RT_TEST_POS=4800 2896 -512 | 36 | 14,388 | 13 |
| RT_WARP=5 21 1 1 | 21 | 48 | 2 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ebh_Normal_VsPlHitCheck: poll counts only: its callees run by their hle_ entries in the native version (native loops, not counted)
- ebh_b2280: poll counts, as ebh_create
- ebh_b22f0: the byte at +0x77E (the heap block it allocates with __nw: its address): the first run's block is still held, so the second run gets another
- ebh_b2590: poll counts, as ebh_create
- ebh_b2e50: the byte at +0x92D, a count kept with the heap arrays it allocates (__nwa): the second run allocates after the first
- ebh_b30f0: poll counts: the wiggler's body history lives in arrays it allocates on the heap (ebh_b2e50: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- ebh_b3270: the background-check result at +0x619 (dBc_c::set, then the check): from the body positions, the wiggler's body history lives in arrays it allocates on the heap (ebh_b2e50: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- ebh_create: poll counts: the heap and the lists after the first run's create
- ebh_doDelete: poll counts, as ebh_dtor
- ebh_draw: cr1 (a volatile field) and poll counts: the wiggler's body history lives in arrays it allocates on the heap (ebh_b2e50: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- ebh_dtor: poll counts: the destructor frees the heap arrays the first run already freed
- ebh_execute: poll counts: the wiggler's body history lives in arrays it allocates on the heap (ebh_b2e50: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- ebh_executeState_Dush: poll counts: the wiggler's body history lives in arrays it allocates on the heap (ebh_b2e50: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- ebi_b4fd0: poll counts, as ebi_create (createChild)
- ebi_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- emb_bb380: the collider's list link (+0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- emb_create: poll counts, as ebi_create
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en02`, x_mixed, `RT_WARP=2,2,2,5`): 132 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **39,600 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_BIG_HANACHAN .. EN_BLACK_PAKKUN (en-02)
daEnBigHanachan_c, daEnBigIcicle_c, daEnBigMet_c, daEnBigTogetekkyu_c, daEnBigBlock_c, daEnBigpileLeft_c, daEnBigpileRight_c, daEnBigpileUnder_c, daEnBigpileUpper_c, daEnMortonBigPile_c, daEnBirikyu_c, daEnBirikyuMaker_c and daEnBlackPakkun_c (d_enemiesNP, 0x809B1F00-0x809BEDBF) are native: 353 functions in gm_en_02.c, structured, their states named from the StateIDs; 21 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| en-02 | gm_en_02.c: EN_BIG_HANACHAN .. EN_BLACK_PAKKUN, 13 profiles in 13 units (353 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en02 |

## Open items

1. Unreached (98 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBigHanachan_c 14, daEnBigIcicle_c 14, daEnBigMet_c 4, daEnBigTogetekkyu_c 9, daEnBigBlock_c 15, daEnBigpileLeft_c 3, daEnBigpileRight_c 1, daEnMortonBigPile_c 12, daEnBirikyu_c 8, daEnBirikyuMaker_c 15, daEnBlackPakkun_c 3.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
