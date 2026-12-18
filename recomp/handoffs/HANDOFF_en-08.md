# HANDOFF: stage 6, en-08 (the enemies EN_HELPOS .. EN_IGAPUKU)

Branch `stage6/en-08`, from `stage6/en-07` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x80A15F40-0x80A26ABF** (from EN_HELPOS's build to EN_ITEM's, the next row's first), 8 units, all in the new
**runtime/gm_en_08.c** (382 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A15F40-0x80A1607F | EN_HELPOS (109) | daEnHelpos_c (0x80AEE1C4) | 1,320 | - | 4 |
| 0x80A16080-0x80A1912F | EN_HIMANBROS (116) | daEnHimanBros_c (0x80AEE558) | 1,864 | 11 | 70 |
| 0x80A19130-0x80A1C13F | EN_HNSWICH (72), EN_PSWICH (73), EN_QSWICH (74), EN_BIG_HNSWICH (498), EN_BOSS_KOOPA_SWITCH (75), EN_BOSS_KOOPA_BIG_SWITCH (76) | daEnHnswich_c (0x80AEED70) | 2,224 | 8 | 60 |
| 0x80A1C140-0x80A2000F | EN_IBARAMUSHI (323) | daEnIbaramushi_c (0x80AEF598) | 3,760 | 5 | 78 |
| 0x80A20010-0x80A209CF | EN_ICEBROS (113) | daEnIceBros_c (0x80AEFA44) | 2,128 | 1 | 20 |
| 0x80A209D0-0x80A223CF | EN_ICICLE (339) | daEnIcicle_c (0x80AEFF08) | 1,576 | 8 | 46 |
| 0x80A223D0-0x80A24A6F | EN_IGA_KURIBO (200) | daEnIgaKuribo_c (0x80AF0488) | 1,944 | 7 | 55 |
| 0x80A24A70-0x80A26ABF | EN_IGAPUKU (192) | daEnIgaPuku_c (0x80AF09F0) | 2,120 | 5 | 49 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnHelpos_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 13 from gm_en_enemies.c; 369 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 13 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-08, ... d_enemiesNP, linked 0x80A15F40-0x80A26ABF", with the 382 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_08.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_08.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:109:0:64:32;4810:74:0:96:32;4820:498:0:128:32;4830:192:0:160:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 382>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 23,051 | 0 |
| s_stock_1-1 (300 s) | 15,477 | 0 |
| d_no_input (300 s) | 16,177 | 0 |
| the goal recipe (420 s) | 21,654 | 0 |
| course 05-03 (`RT_TEST_POS=4800,1200,-480`) (200 s) | 11,154 | 0 |
| course 03-03, area 2 (200 s) | 11,851 | 0 |
| course 06-02, area 4, entrance 2 (200 s) | 12,691 | 0 |
| course 02-02, area 3, entrance 2 (`RT_TEST_POS=4800,1729,-2192`) (200 s) | 12,962 | 0 |
| course 09-07 (`RT_TEST_POS=4800,2216,-432`) (200 s) | 14,304 | 0 |
| course 01-01, area 2, entrance 5 (200 s) | 14,516 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 382>` on the four stock inputs and the course / spawn runs):
**148 of the 382** run - daEnHelpos_c 2 / 4, daEnHimanBros_c 24 / 70, daEnHnswich_c 22 / 60, daEnIbaramushi_c 44 / 78, daEnIceBros_c 1 / 20, daEnIcicle_c 26 / 46, daEnIgaKuribo_c 19 / 55, daEnIgaPuku_c 10 / 49; with the self-test, **223**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=4 2 0 0 RT_TEST_POS=4800 1200 -480 | 27 | 443 | 5 |
| RT_WARP=2 2 1 0 | 16 | 72 | 4 |
| RT_WARP=5 1 3 2 | 15 | 74 | 4 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ei2_21310: poll counts only: its callee (fn_800944C0) runs by its hle_ entry in the native version (native loops, not counted)
- ei2_21400: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to (createChild)
- ei2_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ei2_initializeState_DownWait: the collider's list links (+0x158 / +0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from the list and a global count the first run already changed
- ei_1cba0: the collider's list links (+0x158 / +0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from the list and a global count the first run already changed
- ei_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ei_execute: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ei_executeState_Wait: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ei_reviveCc: a collider's list link (+0xC8C): reviveCc puts the collider back on the list the first run already put it on, so the second run leaves the link null
- en_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- en_execute: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- en_executeState_Walk: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- en_initializeState_Walk: the random walk time at +0x67C (the LCG step 0x19660D / 0x3C6EF35F it passes on), from the seed the first run already stepped
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en08`, x_mixed, `RT_WARP=4,2,0,0` `RT_TEST_POS=4800,1200,-480`): 99 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **29,700 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_HELPOS .. EN_IGAPUKU (en-08)
daEnHelpos_c, daEnHimanBros_c, daEnHnswich_c, daEnIbaramushi_c, daEnIceBros_c, daEnIcicle_c, daEnIgaKuribo_c and daEnIgaPuku_c (d_enemiesNP, 0x80A15F40-0x80A26ABF) are native: 382 functions in gm_en_08.c, structured, their states named from the StateIDs; 13 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

## DECOMP.md row (draft)

| en-08 | gm_en_08.c: EN_HELPOS .. EN_IGAPUKU, 13 profiles in 8 units (382 functions) | strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en08 |

## Open items

1. Unreached (159 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnHelpos_c 2, daEnHimanBros_c 35, daEnHnswich_c 24, daEnIbaramushi_c 27, daEnIceBros_c 10, daEnIcicle_c 11, daEnIgaKuribo_c 25, daEnIgaPuku_c 25.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
