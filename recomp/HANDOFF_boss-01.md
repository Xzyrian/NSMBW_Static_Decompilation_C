# HANDOFF: stage 6, boss-01 (the bosses EN_BOSS_CASTLE_IGGY .. EN_BOSS_CASTLE_LEMMY)

Branch `stage6/boss-01`, from `main_working` 1d2da74.

## Extents

d_en_bossNP, linked **0x80B1CBA0-0x80B26A2F** (from EN_BOSS_CASTLE_IGGY's build to EN_BOSS_CASTLE_LUDWIG's, the next row's first), 3 units, all in the new
**runtime/gm_boss_01.c** (346 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80B1CBA0-0x80B2148F | EN_BOSS_CASTLE_IGGY (251) | daEnBossCastleIggy_c (0x80B75ED0) | 4,264 | 18 | 192 |
| 0x80B21490-0x80B234DF | EN_BOSS_CASTLE_LARRY (248) | daEnBossCastleLarry_c (0x80B76BE0) | 4,360 | 8 | 67 |
| 0x80B234E0-0x80B26A2F | EN_BOSS_CASTLE_LEMMY (253) | daEnBossCastleLemmy_c (0x80B776F8) | 4,408 | 10 | 87 |

Names: the classes' from the StateID names their static inits register; the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 51 from gm_eb_boss.c; 295 were recompiled only.

## Shared-file changes

- runtime/gm_eb_boss.c: the 51 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  boss-01, ... d_en_bossNP, linked 0x80B1CBA0-0x80B26A2F", with the 346 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_boss_01.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_boss_01.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

**0x80B21A30 (daEnBossCastleLarry_c, by use) is structured by hand.** Its loop has two back edges into the body (from the test at the top and from the one after the call); the restructurer had turned the first into a `continue` to the top test, which spins whenever that test holds. The strict A/B of Larry's room caught it (6,349 fields different; a bisection over the 64 functions the room reaches found this one). It now matches the original (the A/B above is after the fix), and the pipeline rejects that shape (`for (;;) { compare; if (..) { GM_LOOP(); continue; }`) from here on; no other file (all of obj, en, boss and the merged tree) has it.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 346>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 24,234 | 0 |
| s_stock_1-1 (300 s) | 16,765 | 0 |
| d_no_input (300 s) | 18,502 | 0 |
| the goal recipe (420 s) | 24,591 | 0 |
| course 03-24, area 2, entrance 1 (`RT_TEST_POS=4800,2512,-1408`) (200 s) | 12,956 | 0 |
| course 01-24, area 2, entrance 1 (`RT_TEST_POS=4800,2512,-1408`) (200 s) | 12,731 | 0 |
| course 05-24, area 2 (`RT_TEST_POS=4800,2496,-1408`) (200 s) | 13,572 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 346>` on the four stock inputs and the course / spawn runs):
**112 of the 346** run - daEnBossCastleIggy_c 41 / 192, daEnBossCastleLarry_c 33 / 67, daEnBossCastleLemmy_c 38 / 87; with the self-test, **210**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=2 23 1 1 RT_TEST_POS=4800 2512 -1408 | 32 | 46,131 | 1 |
| RT_WARP=0 23 1 1 RT_TEST_POS=4800 2512 -1408 | 52 | 32,799 | 5 |
| RT_WARP=4 23 1 0 RT_TEST_POS=4800 2496 -1408 | 48 | 1,476,301 | 9 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ebci_1d010: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebci_1d260: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebci_1d2e0: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebci_1d340: r3, which only its tail callee (the animation at +1540, through its vtable + 20) sets: the animation's state, which the first run already stepped
- ebci_1f4c0: the float at +0x674, which the castle boss's per-frame update (fn_800AE510, DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebci_1fb50: the byte at +0x5FB (the block it allocates with __nw: its address): the first run's block is still held, so the second run gets another
- ebci_calcModel_da80: poll counts only (a few calls): its callees run by their hle_ entries in the native version (native loops, not counted)
- ebci_execute: the float at +0x674, which the castle boss's per-frame update (fn_800AE510, DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebci_postExecute: poll counts only (a few calls): its callees run by their hle_ entries in the native version (native loops, not counted)
- ebcl_21680: poll counts only, the native (second) run more loop iterations: it walks the actor lists and heap the first run already added to (dStageActor_c::create)
- ebcl_21d20: the float at +0x674, which the castle boss's per-frame update (fn_800AE510, DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebcl_execute: the float at +0x674, which the castle boss's per-frame update (fn_800AE510, DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical
- ebcl_thunk_21e40: the float at +0x674, which the castle boss's per-frame update (fn_800AE510, DOL code, the same in both runs) sets every call from state outside the object that the first run already stepped; the strict A/B of the same rooms is identical (its tail call)
The strict A/B of the same runs is identical.

The first `RT_WARP=2 23 1 1` (Lemmy's room) verify run listed daEnBossCastleLemmy_c's 34 functions too and stopped after the warp (`call to 00000000`, lr 0x8016C798). Under the verify every listed call runs twice, so the class steps twice a frame (its own differences were a count one ahead per call) and runs ahead of the game. The run above is the same one without those 34: no crash. Their strict A/B in that room is identical, and the self-test covers them.

**Self-test** (`RT_GM_SELFTEST=boss01`, x_mixed, `RT_WARP=2,23,1,1` `RT_TEST_POS=4800,2512,-1408`): 147 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **44,100 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the bosses EN_BOSS_CASTLE_IGGY .. EN_BOSS_CASTLE_LEMMY (boss-01)
daEnBossCastleIggy_c, daEnBossCastleLarry_c and daEnBossCastleLemmy_c (d_en_bossNP, 0x80B1CBA0-0x80B26A2F) are native: 346 functions in gm_boss_01.c, structured, their states named from the StateIDs; 51 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

## DECOMP.md row (draft)

| boss-01 | gm_boss_01.c: EN_BOSS_CASTLE_IGGY .. EN_BOSS_CASTLE_LEMMY, 3 profiles in 3 units (346 functions) | strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss01 |

## Open items

1. Unreached (136 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBossCastleIggy_c 85, daEnBossCastleLarry_c 22, daEnBossCastleLemmy_c 29.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
