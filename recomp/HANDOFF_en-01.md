# HANDOFF: stage 6, en-01 (the enemies EN_AKOYA .. EN_BEANS_KURIBO)

Branch `stage6/en-01`, from `main_working` 82017b4.

## Extents

d_enemiesNP, linked **0x809A2F60-0x809B1EFF** (from EN_AKOYA's build to EN_BIG_HANACHAN's, the next row's first), 8 units, all in the new
**runtime/gm_en_01.c** (338 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x809A2F60-0x809A5FAF | EN_AKOYA (289) | daEnAkoya_c (0x80AD5B40) | 2,368 | 10 | 77 |
| 0x809A5FB0-0x809A621F | EN_AUTOSCR (124) | daEnAutoscr_c (0x80AD60C8) | 1,320 | - | 5 |
| 0x809A6220-0x809A899F | EN_BAKUBAKU (227) | daEnBuku_c (0x80AD63A0) | 1,768 | 5 | 50 |
| 0x809A89A0-0x809A9F5F | EN_BARAMAKI_GESSO (150) | daEnBaramakiGesso_c (0x80AD67F8) | 4,456 | 1 | 37 |
| 0x809A9F60-0x809AB13F | EN_BARNAR (155) | daEnBarnar_c (0x80AD6C3C) | 2,456 | 2 | 31 |
| 0x809AB140-0x809AD09F | EN_BARREL (496) | daEnBarrel_c (0x80AD7000) | 1,496 | 10 | 46 |
| 0x809AD0A0-0x809B002F | EN_BASABASA (131) | daEnBasa_c (0x80AD75C8) | 2,216 | 7 | 52 |
| 0x809B0030-0x809B1EFF | EN_BEANS_KURIBO (292) | daEnBeansKuribo_c (0x80AD7AE8) | 1,560 | 4 | 40 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnAutoscr_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 18 from gm_en_enemies.c; 320 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 18 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-01, ... d_enemiesNP, linked 0x809A2F60-0x809B1EFF", with the 338 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_01.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_01.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:155:0:64:32:fire_cannon`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 338>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 31,662 | 0 |
| s_stock_1-1 (300 s) | 18,979 | 0 |
| d_no_input (300 s) | 22,995 | 0 |
| the goal recipe (420 s) | 25,652 | 0 |
| course 04-04, area 2, entrance 8 (`RT_TEST_POS=4800,1184,-720`) (200 s) | 13,922 | 0 |
| course 05-02, area 2, entrance 3 (200 s) | 12,594 | 0 |
| course 01-04, area 2, entrance 7 (`RT_TEST_POS=4800,3136,-304`) (200 s) | 13,064 | 0 |
| 1-1, `RT_TEST_SPAWN` (`4800:155:0:64:32:fire_cannon`) (200 s) | 13,086 | 0 |
| course 04-02, entrance 1 (`RT_TEST_POS=4800,3072,-528`) (200 s) | 12,635 | 0 |
| course 05-04, entrance 2 (`RT_TEST_POS=4800,3312,-240`) (200 s) | 11,596 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 338>` on the four stock inputs and the course / spawn runs):
**161 of the 338** run - daEnAkoya_c 30 / 77, daEnAutoscr_c 5 / 5, daEnBuku_c 41 / 50, daEnBaramakiGesso_c 2 / 37, daEnBarnar_c 25 / 31, daEnBarrel_c 14 / 46, daEnBasa_c 32 / 52, daEnBeansKuribo_c 12 / 40; with the self-test, **223**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=3 3 1 8 RT_TEST_POS=4800 1184 -720 | 25 | 76 | 4 |
| RT_WARP=4 1 1 3 | 12 | 208 | 1 |
| RT_WARP=0 3 1 7 RT_TEST_POS=4800 3136 -304 | 19 | 1,957 | 2 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ea_a3e00: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to (createChild)
- ea_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eb3_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eb_a6910: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eb_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eb_execute: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eb_executeState_Swim: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en01`, x_mixed, `RT_WARP=3,3,1,8` `RT_TEST_POS=4800,1184,-720`): 96 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **28,800 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_AKOYA .. EN_BEANS_KURIBO (en-01)
daEnAkoya_c, daEnAutoscr_c, daEnBuku_c, daEnBaramakiGesso_c, daEnBarnar_c, daEnBarrel_c, daEnBasa_c and daEnBeansKuribo_c (d_enemiesNP, 0x809A2F60-0x809B1EFF) are native: 338 functions in gm_en_01.c, structured, their states named from the StateIDs; 18 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

## DECOMP.md row (draft)

| en-01 | gm_en_01.c: EN_AKOYA .. EN_BEANS_KURIBO, 8 profiles in 8 units (338 functions) | strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en01 |

## Open items

1. Unreached (115 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnAkoya_c 26, daEnBuku_c 7, daEnBaramakiGesso_c 29, daEnBarnar_c 1, daEnBarrel_c 12, daEnBasa_c 16, daEnBeansKuribo_c 24.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
