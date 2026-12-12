# HANDOFF: stage 6, obj-17 (the stage objects TAG_SCROLL .. AC_WAKI_TOBIPUKU)

Branch `stage6/obj-17`, from `stage6/obj-16` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x808AC630-0x808BB7AF** (from TAG_SCROLL's build to WAKI_TOGETEKKYU's, the next row's first), 27 units, all in the new
**runtime/gm_obj_17.c** (362 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x808AC630-0x808AC77F | TAG_SCROLL (383) | daTagScroll_c (0x8097CC64) | 928 | - | 5 |
| 0x808AC780-0x808AC87F | TAG_THUNDER (122) | daTagThunder_c (0x8097CD44) | 920 | - | 5 |
| 0x808AC880-0x808AC9AF | TAG_WATER (123) | daTagWater_c (0x8097CE24) | 920 | - | 3 |
| 0x808AC9B0-0x808ACCDF | TAG_WIND (121) | daTagWind_c (0x8097CF04) | 952 | - | 5 |
| 0x808ACCE0-0x808ACD9F | TARZAN_ROPE (568) | daTarzanRope_c (0x8097CFE4) | 920 | - | 3 |
| 0x808ACDA0-0x808ADFCF | TARZAN_TSUTA (479) | daTarzanTsuta_c (0x8097D168) | 2,032 | - | 25 |
| 0x808ADFD0-0x808AF83F | TARZAN_IVY (480) | daTarzanIvy_c (0x8097D320) | 2,184 | - | 25 |
| 0x808AF840-0x808B000F | AC_TEAM_PUKUPUKU (158) | daTeamPukuPuku_c (0x8097D470) | 1,016 | 1 | 16 |
| 0x808B0010-0x808B0C2F | TOP_BG_FOR_CASTLE_LUDWIG (391) | daTopBGForCastleLudwig_c (0x8097D610) | 2,720 | 1 | 16 |
| 0x808B0C30-0x808B15DF | TORCHILIGHT (558) | daTorchiLight_c (0x8097D9A0) | 1,528 | 1 | 15 |
| 0x808B15E0-0x808B219F | TORIDE_KOKOOPA_DEMO (21) | daTorideKokoopaDemo_c (0x8097DB44) | 1,008 | 2 | 18 |
| 0x808B21A0-0x808B267F | UNIT_CHIKUWA (398) | daUnitChikuwa_c (0x8097DDE8) | 396 | - | 10 |
| 0x808B2680-0x808B310F | UNIT_RAIL (397) | daUnitRail_c (0x8097E0E8) | 340 | - | 14 |
| 0x808B3110-0x808B388F | UNTEI_ROPE (207) | daUnteiRope_c (0x8097E18C) | 1,600 | - | 9 |
| 0x808B3890-0x808B4EBF | WAKI_ANKOH (324) | daWakiAnkoh_c (0x8097E270) | 1,400 | 3 | 28 |
| 0x808B4EC0-0x808B562F | WAKI_FIRE (281) | daWakiFire_c (0x8097E458) | 1,008 | 1 | 17 |
| 0x808B5630-0x808B57EF | WAKI_ICE_ASHIBA (452) | daWakiIceAshiba_c (0x8097E5BC) | 928 | - | 5 |
| 0x808B57F0-0x808B5A2F | WAKI_ICE_ASHIBA_WATER (453) | daWakiIceAshibaWater_c (0x8097E69C) | 936 | - | 6 |
| 0x808B5A30-0x808B5F2F | WAKI_KERONPA (317) | daWakiKeronpa_c (0x8097E77C) | 928 | - | 12 |
| 0x808B5F30-0x808B680F | AC_WAKI_KILLER (316) | daWakiKiller_c (0x8097E860) | 1,008 | 1 | 11 |
| 0x808B6810-0x808B79BF | WAKI_KOKOOPA_FIRE (279) | daWakiKokoopaFire_c (0x8097E9E8) | 1,056 | 1 | 29 |
| 0x808B79C0-0x808B8C1F | AC_WAKI_KOOPA_FIRE (260) | daWakiKoopaFire_c (0x8097EB58) | 1,192 | 2 | 17 |
| 0x808B8C20-0x808B973F | WAKI_PARABOM (132) | daWakiParabom_c (0x8097ED50) | 1,016 | 3 | 22 |
| 0x808B9740-0x808BA84F | AC_WAKI_PUKUPUKU (318) | daWakiPukuPuku_c (0x8097EF40) | 1,080 | 2 | 17 |
| 0x808BA850-0x808BAD2F | AC_WAKI_SEARCH_MAGKILLER (387) | daWakiSearchMagKiller_c (0x8097F100) | 984 | 1 | 10 |
| 0x808BAD30-0x808BAEDF | WAKI_SLIP_PENGUIN2 (197) | daWakiSlipPenguin2_c (0x8097F280) | 936 | - | 4 |
| 0x808BAEE0-0x808BB7AF | AC_WAKI_TOBIPUKU (389) | daWakiTobiPuku_c (0x8097F368) | 992 | 1 | 15 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daTagScroll_c, daTagThunder_c, daTagWater_c, daTagWind_c, daTarzanRope_c, daTarzanTsuta_c, daTarzanIvy_c, daUnteiRope_c, daWakiKeronpa_c, daWakiSlipPenguin2_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 68 from gm_bs_bases.c; 294 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 68 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-17, ... d_basesNP, linked 0x808AC630-0x808BB7AF", with the 362 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_17.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_17.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:122:0:64:32;4810:123:0:96:32;4820:568:0:128:32;4830:479:0:160:32:tarzantsuta;4840:391:0:192:32:W7_shiroboss_bg_U;4850:398:0:224:32:obj_chikuwa_block;4860:397:0:256:32;4870:318:0:288:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 362>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 24,829 | 0 |
| s_stock_1-1 (300 s) | 20,528 | 0 |
| d_no_input (300 s) | 21,997 | 0 |
| the goal recipe (420 s) | 26,715 | 0 |
| course 02-03, area 3, entrance 1 (200 s) | 13,813 | 0 |
| course 08-04, area 2 (200 s) | 14,068 | 0 |
| course 05-01, entrance 3 (200 s) | 13,893 | 0 |
| course 04-02, entrance 1 (200 s) | 13,511 | 0 |
| course 08-24, area 4, entrance 6 (`RT_TEST_POS=4800,3376,-624`) (200 s) | 13,759 | 0 |
| course 01-04, area 2, entrance 7 (`RT_TEST_POS=4800,2032,-376`) (200 s) | 12,844 | 0 |
| course 02-06, entrance 1 (`RT_TEST_POS=4800,3856,-544`) (200 s) | 12,663 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 362>` on the four stock inputs and the course / spawn runs):
**282 of the 362** run - daTagScroll_c 5 / 5, daTagThunder_c 3 / 5, daTagWater_c 3 / 3, daTagWind_c 5 / 5, daTarzanRope_c 3 / 3, daTarzanTsuta_c 23 / 25, daTarzanIvy_c 23 / 25, daTeamPukuPuku_c 14 / 16, daTopBGForCastleLudwig_c 12 / 16, daTorchiLight_c 14 / 15, daTorideKokoopaDemo_c 14 / 18, daUnitChikuwa_c 10 / 10, daUnitRail_c 14 / 14, daUnteiRope_c 0 / 9, daWakiAnkoh_c 27 / 28, daWakiFire_c 16 / 17, daWakiIceAshiba_c 5 / 5, daWakiIceAshibaWater_c 5 / 6, daWakiKeronpa_c 12 / 12, daWakiKiller_c 10 / 11, daWakiKokoopaFire_c 11 / 29, daWakiKoopaFire_c 17 / 17, daWakiParabom_c 10 / 22, daWakiPukuPuku_c 1 / 17, daWakiSearchMagKiller_c 9 / 10, daWakiSlipPenguin2_c 4 / 4, daWakiTobiPuku_c 12 / 15; with the self-test, **309**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=1 2 2 1 | 22 | 30,293 | 5 |
| RT_WARP=7 3 1 0 | 26 | 5,143 | 6 |
| RT_WARP=4 0 0 3 | 23 | 4,415 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ti_execute: a float of the ivy's (+0x448) that the first run already moved (its swing)
- to_b0fb0: poll counts from its tail callee (the member at +1488, through its vtable): the animation state the first run already stepped
- to_executeState_Still: f1, a volatile register its callees leave: the animation's frame, which the first run already stepped
- wa_b3cd0: r12, the member function it calls through __ptmf_scall: picked with dGameCom::rndInt, from the seed the first run already stepped (wa_b4100 or wa_b42b0)
- wa_b4100: poll counts: the random tries (rndInt) start from the seed the first run already stepped
- wa_b42b0: poll counts, as wa_b4100
- wa_b47b0: poll counts: the random numbers (the LCG step it passes on) and the actor it creates, after the first run's
- wa_execute: f3, a volatile register: the random direction (dGameCom::rndInt) its callees pick, from the seed the first run already stepped
- wa_executeState_Waki: f3, as wa_execute (the random direction)
- wf_b51c0: poll counts, as wf_execute
- wf_execute: poll counts: the fire it creates (dStageActor_c::create) after the first run's, and the random numbers (fn_800B30C0)
- wf_executeState_Waki: poll counts, as wf_execute
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj17`, d_no_input): 92 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **27,600 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects TAG_SCROLL .. AC_WAKI_TOBIPUKU (obj-17)
daTagScroll_c, daTagThunder_c, daTagWater_c, daTagWind_c, daTarzanRope_c, daTarzanTsuta_c, daTarzanIvy_c, daTeamPukuPuku_c, daTopBGForCastleLudwig_c, daTorchiLight_c, daTorideKokoopaDemo_c, daUnitChikuwa_c, daUnitRail_c, daUnteiRope_c, daWakiAnkoh_c, daWakiFire_c, daWakiIceAshiba_c, daWakiIceAshibaWater_c, daWakiKeronpa_c, daWakiKiller_c, daWakiKokoopaFire_c, daWakiKoopaFire_c, daWakiParabom_c, daWakiPukuPuku_c, daWakiSearchMagKiller_c, daWakiSlipPenguin2_c and daWakiTobiPuku_c (d_basesNP, 0x808AC630-0x808BB7AF) are native: 362 functions in gm_obj_17.c, structured, their states named from the StateIDs; 68 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| obj-17 | gm_obj_17.c: TAG_SCROLL .. AC_WAKI_TOBIPUKU, 27 profiles in 27 units (362 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj17 |

## Open items

1. Unreached (53 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daTagThunder_c 1, daTarzanTsuta_c 2, daTarzanIvy_c 1, daTopBGForCastleLudwig_c 2, daTorideKokoopaDemo_c 3, daUnteiRope_c 9, daWakiAnkoh_c 1, daWakiIceAshibaWater_c 1, daWakiKokoopaFire_c 13, daWakiParabom_c 5, daWakiPukuPuku_c 14, daWakiTobiPuku_c 1.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
