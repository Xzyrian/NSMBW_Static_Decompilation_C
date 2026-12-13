# HANDOFF: stage 6, en-07 (the enemies EN_GESSO .. EN_HANACHAN)

Branch `stage6/en-07`, from `stage6/en-06` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x80A04150-0x80A15F3F** (from EN_GESSO's build to EN_HELPOS's, the next row's first), 12 units, all in the new
**runtime/gm_en_07.c** (400 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A04150-0x80A083DF | EN_GESSO (149) | daEnGesso_c (0x80AEB028) | 1,848 | 21 | 101 |
| 0x80A083E0-0x80A0965F | EN_GESSO_CHILD (152) | daEnGessoChild_c (0x80AEB978) | 1,480 | 5 | 31 |
| 0x80A09660-0x80A0971F | EN_GHOST_JUGEM (137) | daEnGhostJugem_c (0x80AEBDF0) | 1,320 | - | 3 |
| 0x80A09720-0x80A0BE6F | EN_GOALPOLE (151) | daEnGlpole_c (0x80AEC0F8) | 2,736 | 4 | 43 |
| 0x80A0BE70-0x80A0D32F | EN_GOKUBUTO_BIGPILE_UNDER (185) | daEnGokubutoBigPileUnder_c (0x80AEC564) | 1,704 | 2 | 33 |
| 0x80A0D330-0x80A0E73F | EN_GOKUBUTO_BIGPILE_UPPER (186) | daEnGokubutoBigPileUpper_c (0x80AEC994) | 1,704 | 2 | 27 |
| 0x80A0E740-0x80A0F51F | EN_GREENCOIN (410) | daEnGreenCoin_c (0x80AECDF0) | 1,584 | 2 | 17 |
| 0x80A0F520-0x80A1025F | EN_GURA_ROCK (492) | daEnGuraRock_c (0x80AED190) | 1,160 | 3 | 20 |
| 0x80A10260-0x80A111AF | EN_GURA_YUKA (493) | daEnGuraYuka_c (0x80AED3C8) | 1,184 | 1 | 18 |
| 0x80A111B0-0x80A11B6F | EN_GURUGURU (148) | daEnGuru_c (0x80AED550) | 1,496 | 1 | 15 |
| 0x80A11B70-0x80A131DF | EN_HAMMERBROS (112) | daEnHammerBros_c (0x80AED880) | 2,152 | 2 | 37 |
| 0x80A131E0-0x80A15F3F | EN_HANACHAN (174) | daEnHanachan_c (0x80AEDCE0) | 2,440 | 6 | 55 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnGhostJugem_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 44 from gm_en_enemies.c; 356 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 44 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-07, ... d_enemiesNP, linked 0x80A04150-0x80A15F3F", with the 400 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_07.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_07.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:152:0:64:32;4810:137:0:96:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 400>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 13,071 | 0 |
| s_stock_1-1 (300 s) | 7,669 | 0 |
| d_no_input (300 s) | 16,814 | 0 |
| the goal recipe (420 s) | 21,803 | 0 |
| course 04-04, area 2, entrance 2 (200 s) | 10,571 | 0 |
| course 06-22, entrance 4 (200 s) | 10,417 | 0 |
| course 05-02, entrance 1 (`RT_TEST_POS=4800,1088,-368`) (200 s) | 10,316 | 0 |
| course 01-33 (200 s) | 11,618 | 0 |
| course 08-01 (200 s) | 10,554 | 0 |
| course 03-22, entrance 5 (200 s) | 11,216 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 400>` on the four stock inputs and the course / spawn runs):
**224 of the 400** run - daEnGesso_c 60 / 101, daEnGessoChild_c 10 / 31, daEnGhostJugem_c 0 / 3, daEnGlpole_c 29 / 43, daEnGokubutoBigPileUnder_c 27 / 33, daEnGokubutoBigPileUpper_c 25 / 27, daEnGreenCoin_c 15 / 17, daEnGuraRock_c 13 / 20, daEnGuraYuka_c 1 / 18, daEnGuru_c 11 / 15, daEnHammerBros_c 3 / 37, daEnHanachan_c 30 / 55; with the self-test, **281**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=3 3 1 2 | 27 | 73 | 3 |
| RT_WARP=5 21 0 4 | 26 | 27 | 2 |
| RT_WARP=4 1 0 1 RT_TEST_POS=4800 1088 -368 | 26 | 179 | 8 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- eg_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eg_execute: a byte of the collider's (+0x165, in the ActivePhysics at +328): its hit state, from the collider list the first run already processed
- eg_executeState_InDokan: a float of the object's (+0x5B4) that the first run already moved (its animation's frame, which the model's animation objects keep outside the object)
- egbu_c130: the collider's list link (+0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- engbu_d5f0: the collider's list link (+0x158), as egbu_c130
- enh_13450: poll counts, as enh_create
- enh_134c0: the byte at +0x77E (the heap block it allocates with __nw: its address): the first run's block is still held, so the second run gets another
- enh_13750: poll counts: the wiggler's body history lives in arrays it allocates on the heap (enh_137e0: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- enh_137e0: the pointer at +0x91C (the array it allocates with __nwa): the first run's block is still held, so the second run gets another address
- enh_14500: the background-check result at +0x618 (dBc_c::set, then the check): from the body positions, the wiggler's body history lives in arrays it allocates on the heap (enh_137e0: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- enh_create: poll counts: the wiggler's body history lives in arrays it allocates on the heap (enh_137e0: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from; and the heap and lists after the first run's create
- enh_execute: the float at +0x5BC: the wiggler's body history lives in arrays it allocates on the heap (enh_137e0: __nwa), outside the object the verify puts back, so the PowerPC run's update is what the native run starts from
- enh_executeState_Walk: the float at +0x5BC, as enh_execute
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en07`, g_goal, `RT_TEST_POS=5500,4600,-480`): 116 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **34,800 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_GESSO .. EN_HANACHAN (en-07)
daEnGesso_c, daEnGessoChild_c, daEnGhostJugem_c, daEnGlpole_c, daEnGokubutoBigPileUnder_c, daEnGokubutoBigPileUpper_c, daEnGreenCoin_c, daEnGuraRock_c, daEnGuraYuka_c, daEnGuru_c, daEnHammerBros_c and daEnHanachan_c (d_enemiesNP, 0x80A04150-0x80A15F3F) are native: 400 functions in gm_en_07.c, structured, their states named from the StateIDs; 44 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

## DECOMP.md row (draft)

| en-07 | gm_en_07.c: EN_GESSO .. EN_HANACHAN, 12 profiles in 12 units (400 functions) | strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en07 |

## Open items

1. Unreached (119 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnGesso_c 27, daEnGessoChild_c 17, daEnGhostJugem_c 2, daEnGlpole_c 7, daEnGokubutoBigPileUnder_c 4, daEnGokubutoBigPileUpper_c 2, daEnGreenCoin_c 1, daEnGuraRock_c 2, daEnGuraYuka_c 14, daEnGuru_c 2, daEnHammerBros_c 25, daEnHanachan_c 16.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
