# HANDOFF - agent B (B2 finished it): the world map scene's DOL classes, 0x80101580-0x80103E30

## Extent and files (95 natives + setNextScene's native = 96 functions, all of the range but one)
| File | Classes | Functions |
|---|---|---|
| `runtime/gm_sc_stage.c` | dProf_getName, dScRestartCrsin_c::startTitle, dScStage_c's DOL part (0x801017B0-0x80102640, without getLoopPosX), incl. the unit's static init / dtor (0x801025D0 / 0x80102640) | 32 HLE entries + `gm_sc_setNextScene` (setNextScene's native) |
| `runtime/gm_wm_scene.c` | dCsSeqMng_c (0x801015A0-0x80101790 incl. static init / dtor), dScWMap_c's DOL part (0x80102660-0x80102C80 incl. static init / dtor), dWmBgmSync_c (0x80102CA0-0x80102EF0 incl. static init / dtor) | 27 |
| `runtime/gm_wm_effect.c` | dWmEffectManager_c (0x80102F10-0x801037A0 incl. static init / dtor), a timed sine wave (0x801037C0-0x80103AA0, by use), a path follower (0x80103AC0-0x80103E20, by use) | 36 |

Left out of the range on purpose:
- `getLoopPosX__10dScStage_cFf` (0x80101AA0) - already native in gm_d_stage.c, left there.
- `fn_80101580` (28 bytes) - the previous unit's static-object destructor (`__destroy_arr` on 0x8031D378), not these classes; left alone.
- `setNextScene__10dScStage_c...` (0x80102260) - its hle entry stays rt_lyt.c's (it logs the stage exit); that entry now calls `gm_sc_setNextScene` (gm_sc_stage.c), which does the `gm_verify` dispatch itself, so `RT_GM_VERIFY=orig:...setNextScene...` still selects the original.
`gmb_sinit36` / `gmb_sdtor36` (the 36-byte static objects' init / dtor shape) are defined once in gm_sc_stage.c and used by all three files.

## Shared-file changes (all of them)
- `runtime/hle_funcs.txt`: 62 names removed from the transliteration's block (below); the new section appended at the end (verbatim below; 95 names - setNextScene's line is untouched, it stays where it was).
- `runtime/gm_wmc_worldmap.c`: the 62 functions below removed (static body + `E()` line).
- `runtime/rt_lyt.c`: `hle_setNextScene__...` calls `gm_sc_setNextScene(ctx, base)` (declared inline) instead of `orig_setNextScene__...` (1 line -> 2).
- `runtime/gm_info.c`: 2 calls `bta_sys_register_80101FD0` -> `hle_bta_sys_register` (the function is listed now).
- `runtime/gm_py_demo.c`: 2 calls `fn_80102220` -> `hle_fn_80102220` (listed now).
- `runtime/gm_save_mng.c`: 1 call `fn_80102A80` -> `hle_fn_80102A80` (listed now).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_sc_stage`, `gm_wm_scene`, `gm_wm_effect` after `gm_wm_se`.
- `tools/gm_prologues.py`: no change (the range is in (0x800F32F0, 0x80106DF0)).
NOTE for the merge script: the moved names are removed from the old block AND re-added in the new section, so "base minus agent list" is empty - use the explicit list below.

## Functions removed from gm_wmc_worldmap.c (62)
```
fn_801015A0 GetCutName__11dCsSeqMng_cFv fn_80101630 fn_80101670 fn_80101690 fn_80101720 fn_80101940 
fn_80101950 fn_80101960 setChangePosFunc__10dScStage_cFi fn_80101BE0 fn_80101BF0 fn_80101C60 fn_8010
1CE0 fn_80101D40 fn_80101DC0 fn_80101E20 fn_80101EA0 fn_80101F00 fn_80101F50 fn_801020F0 createRepla
yDataHeap__10dScStage_cFPQ23EGG4HeapUli fn_801024A0 fn_80102580 setTitleReplayRandomTable__10dScStag
e_cFv fn_801025D0 fn_80102660 fn_80102670 _Z20SetSomeConditionShitiij fn_80102730 IsCourseType__9dSc
WMap_cFiiQ29dScWMap_c12CourseType_e fn_80102790 fn_80102C10 fn_80102CA0 fn_80102E00 fn_80102E80 fn_8
0102F10 fn_80102F90 fn_80103000 fn_80103090 fn_801030E0 fn_80103150 fn_801031B0 fn_80103220 fn_80103
310 playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c fn_80103410 fn_80103440 endEffe
ct__18dWmEffectManager_cFi fn_80103500 fn_80103580 fn_80103730 fn_801037C0 fn_80103840 fn_801038F0 f
n_80103A10 fn_80103A20 fn_80103A30 fn_80103AC0 fn_80103B00 fn_80103D40 fn_80103E20
```

## hle_funcs.txt section (verbatim, appended at the end)
```
# track B (stage 6): the world map scene's DOL classes - dScStage_c's DOL functions, dScRestartCrsin_c::startTitle,
# dProf_getName (gm_sc_stage.c); dCsSeqMng_c, dScWMap_c's DOL functions, dWmBgmSync_c (gm_wm_scene.c);
# dWmEffectManager_c, the sine wave, the path follower (gm_wm_effect.c)
dProf_getName__FUs
startTitle__17dScRestartCrsin_cFUcb
fn_801018C0
fn_80101940
fn_80101950
fn_80101960
fn_80101990
setChangePosFunc__10dScStage_cFi
fn_80101BE0
fn_80101BF0
fn_80101C60
fn_80101CE0
fn_80101D40
fn_80101DC0
fn_80101E20
fn_80101EA0
fn_80101F00
fn_80101F50
bta_sys_register
fn_80101FF0
fn_80102060
fn_801020F0
play__10dScStage_cFv
fn_801021B0
createReplayDataHeap__10dScStage_cFPQ23EGG4HeapUli
fn_80102220
fn_801024A0
fn_80102580
fn_801025A0
setTitleReplayRandomTable__10dScStage_cFv
fn_801025D0
fn_80102640
fn_801015A0
GetCutName__11dCsSeqMng_cFv
fn_80101630
fn_80101670
fn_80101690
FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi
fn_80101720
fn_80101790
fn_80102660
fn_80102670
setNextWorldScene__9dScWMap_cFUcUcUc
_Z20SetSomeConditionShitiij
fn_80102700
fn_80102730
IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e
fn_80102790
fn_801027C0
fn_80102A40
fn_80102A60
fn_80102A80
fn_80102C10
fn_80102C80
fn_80102CA0
getAnmRate__12dWmBgmSync_cFf
fn_80102E00
fn_80102E80
fn_80102EF0
fn_80102F10
fn_80102F90
fn_80103000
fn_80103090
fn_801030E0
fn_80103150
fn_801031B0
fn_80103220
fn_80103310
playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c
fn_80103410
fn_80103420
fn_80103440
endEffect__18dWmEffectManager_cFi
fn_80103500
fn_80103580
fn_80103730
fn_801037A0
fn_801037C0
fn_80103840
fn_801038F0
fn_80103A10
fn_80103A20
fn_80103A30
fn_80103AA0
fn_80103AC0
fn_80103B00
fn_80103B40
fn_80103C80
fn_80103C90
fn_80103CA0
fn_80103D30
fn_80103D40
fn_80103D90
fn_80103DB0
fn_80103E20
```

## Verification (final binary /home/claude/wB/bin/nsmbw; runs in /home/claude/w/runs)
- Strict A/B, native vs `RT_GM_VERIFY=orig:<all 96>` (same binary):
  - s_stock_quicksave (900 s): **identical, 39,976 fields** (b_qs_n2 / b_qs_o2).
  - d_no_input (600 s / 580 s): **identical, 27,576 fields** (b_d_n / b_d_o) - the title's demo replays (createReplayDataHeap, play, the replay players).
- Against the baselines: b_qs_n2 vs qs_base **identical (32,314)** (s_stock_quicksave's first part is s_stock_1-1, so this covers abb_s1's stretch too); b_d_n vs abb_d **identical (24,219)**.
- The goal recipe (RT_TEST_POS) was not run on the final binary (wrap-up requested); the quicksave input already covers the course -> world map -> save -> title scene changes.
- Register verify (`RT_GM_VERIFY=<58 functions> RT_GM_VERIFY_REGS=1`, s_stock_quicksave 600 s, b_qs_v): 0 differences in all of them but one call of `setTitleReplayRandomTable` (r3 9 vs 11 - it shuffles with the game's random generator, so the second run gets the next numbers: a second-run artifact). Calls / differences:
```
FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi 4 0
GetCutName__11dCsSeqMng_cFv 1236916 0
IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e 1153 0
_Z20SetSomeConditionShitiij 187 0
bta_sys_register 9 0
dProf_getName__FUs 424 0
endEffect__18dWmEffectManager_cFi 2 0
fn_801015A0 2473872 0
fn_80101630 20 0
fn_80101670 12 0
fn_80101690 8 0
fn_80101940 8 0
fn_80101950 7665 0
fn_80101960 7662 0
fn_80101990 3 0
fn_80101BE0 7104 0
fn_80101BF0 4048 0
fn_80101F50 3 0
fn_801021B0 29391 0
fn_801024A0 1 0
fn_80102580 2 0
fn_80102660 2 0
fn_80102670 2 0
fn_80102700 6 0
fn_80102730 9 0
fn_80102790 5 0
fn_80102A40 1 0
fn_80102A60 3 0
fn_80102A80 2 0
fn_80102CA0 63273 0
fn_80102E00 128556 0
fn_80103150 2 0
fn_80103410 2 0
fn_80103440 4 0
fn_80103500 8 0
fn_80103580 168 0
fn_801037C0 21091 0
fn_80103D40 2 0
fn_80103E20 2 0
getAnmRate__12dWmBgmSync_cFf 1009 0
play__10dScStage_cFv 26834 0
setChangePosFunc__10dScStage_cFi 3 0
setTitleReplayRandomTable__10dScStage_cFv 1 1
```
  Left out of the register verify (allocate / free / register / scene changes / start effects; covered by the strict A/B): the replay players' create / unload / unload-all / end and createReplayDataHeap, the three name lists' add / free, startTitle, fn_801018C0 (to the title), setNextScene, setNextWorldScene, every static init / dtor, dWmEffectManager_c's create / ctor / dtors / destroy, execute, the entry frame, play-at and playEffect, the path follower's ctor / dtor.
- Self-tests (`RT_GM_SELFTEST=scstage,wmscene,wmeffect`, in b_qs_n2): 13 + 11 + 14 functions x 300 rounds, **0 differences**:
  scstage: dProf_getName, 0x80101950 / 0x80101940 / 0x80101960, 0x80101BF0 (the loop wrap), 0x80101F00 / 0x80101F50, 0x80102580 / 0x801025A0, setCollectionCoin (bta_sys_register), setChangePosFunc, 0x801021B0, 0x801024A0 (the replay file names);
  wmscene: dCsSeqMng_c 0x801015A0 / GetCutName / 0x80101630 / 0x80101670 / 0x80101690 / the request (FUN_801017c0), IsCourseType, the course-type ors (SetSomeConditionShit / 0x80102700), 0x80102A60, 0x80102790;
  wmeffect: the name table 0x80103580, the free entry 0x80103500, the entry allocation 0x80103440 / 0x80103410 / 0x80103420, endEffect, the path follower 0x80103D40 / 0x80103D90 / 0x80103E20, the sine wave 0x80103A10 / 0x80103A20 / 0x801038F0 / 0x80103840 / 0x801037C0.
- Clean with -Wall -Wextra; the Windows (zig x86_64-windows-gnu) compile of the three files and rt_lyt.c is OK.

## CHANGELOG draft
## 2026-12-04 - Claude: stage 6 - the world map scene's DOL classes decompiled (`gm_sc_stage.c`, `gm_wm_scene.c`, `gm_wm_effect.c`)

The DOL stretch 0x801015A0-0x80103E20: 96 functions native, 62 of them moved out of the
transliteration gm_wmc_worldmap.c.

- **runtime/gm_sc_stage.c** (new): dProf_getName, dScRestartCrsin_c::startTitle (and the way to the
  title), dScStage_c's DOL functions - the loop type and the x-position wrap, setChangePosFunc, the
  course's name lists, the word list, setCollectionCoin, the four replay players of the title's
  demos (create, play, unload, createReplayDataHeap, the replay file names, the random table),
  the counts, and setNextScene (after a course: the title, the free modes' results / game over,
  the ending, the world map); the unit's static object. setNextScene's entry stays rt_lyt.c's (it
  logs the exit) and calls the native.
- **runtime/gm_wm_scene.c** (new): dCsSeqMng_c (the cutscene sequence's cut, its name and
  argument, the requests), dScWMap_c's DOL functions (the next world-map scene, the CS_W%X names,
  the course types, the world map's state from / to the save game, the "all cleared" flags),
  dWmBgmSync_c (the world map's animations in step with the music: getAnmRate, the frames); each
  unit's static object.
- **runtime/gm_wm_effect.c** (new): dWmEffectManager_c (85 effect entries: create / init /
  destroy, the frame, playEffect / endEffect, the entries, the effect names) and the two small
  helpers after it (a timed sine wave, a path follower; by use).

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 96>`; register-exact verify):
- s_stock_quicksave identical (39,976 fields) and identical to the stage-6 baseline; d_no_input
  (the title's replays) identical (27,576) and identical to its baseline;
- register verify over 58 of them on s_stock_quicksave: 0 differences but one second-run artifact
  (setTitleReplayRandomTable shuffles with the game's random numbers);
- self-tests 38 x 300 (scstage, wmscene, wmeffect): 0 differences.

**Open:** the goal run not repeated on the final binary; not reached by our inputs: the sine
wave's start / step and the path follower's movement (self-test only, or not at all), the word
list's add.

## docs/DECOMP.md row draft
| `dScStage_c` (DOL part) / `dScRestartCrsin_c::startTitle` / `dProf_getName`; `dCsSeqMng_c`, `dScWMap_c` (DOL part), `dWmBgmSync_c`; `dWmEffectManager_c` + its two helpers (the game's own world map scene classes, STOCK.md stage 6) | `gm_sc_stage.c`, `gm_wm_scene.c`, `gm_wm_effect.c` | **96 on** (0x801015A0-0x80103E20 but getLoopPosX (gm_d_stage.c) and 0x80101580 (the previous unit's); 62 moved from gm_wmc_worldmap.c) | 2026-12-04: strict A/B identical against `RT_GM_VERIFY=orig:<the 96>` on s_stock_quicksave (39,976 fields) and d_no_input (27,576); both identical to their baselines; register-exact verify 0 differences but a second-run artifact (the replay random table); self-test 38 x 300 0 differences |

## TODO.md / STOCK.md wording
TODO stage 6: "..., the world map's sounds dWmSeManager_c (`gm_wm_se.c`; ...), the world map scene's DOL classes - dScStage_c's / dScWMap_c's DOL parts, dCsSeqMng_c, dWmBgmSync_c, dWmEffectManager_c (`gm_sc_stage.c`, `gm_wm_scene.c`, `gm_wm_effect.c`); next: ..."
STOCK.md: "..., the world map's sounds and the world map scene's DOL classes done".

## tools/ab_inputs/README.md
Nothing new (no directed test added): d_no_input reaches the title's replays, s_stock_quicksave the scene changes.

## Open items
- The goal recipe A/B was not rerun on the final binary.
- Not called by the quicksave input (functions in the register-verify list with no "verified" line): the sine wave's start / step (0x801038F0 / 0x80103840 - self-test only), the path follower's move / dir / setPos / toPoint and its two path calls (0x80103B40, 0x80103CA0, 0x80103D90, 0x80103DB0, 0x80103C80, 0x80103C90, 0x80103D30), the word-list add (0x80101F00). Functions left out of the register verify have no call counts.
- `fn_80101580` belongs to the previous unit (whoever does 0x800FDC80-0x80101580 should take it).
