# HANDOFF: stage 6, wm-progress (a save-progress hook for the world map) - a partial result

Branch `stage6/wm-progress`, from `stage6/scenes-b` (2fabdac; it carries the menu and scene rows):
merge those first, or this one alone brings them all. Only gm_scenes_b.c changes here.

## What it adds

`RT_TEST_PROGRESS=<1-9>` (gm_scenes_b.c, in dScWMap_c's create wrapper with wm-coverage's
RT_TEST_WORLD / RT_TEST_PLAYERS, before them; inert without the variable): before the world map's
create, the current save (dSaveMng_c::getSaveGame(-1), a dMj2dGame_c - gm_mj2d.c's layout) gets
worlds 1 .. n unlocked (WORLD_COMPLETION_e WORLD_UNLOCKED, + 50 + w) and every course of worlds
1 .. n - 1 cleared by both exits (COURSE_COMPLETION_e GOAL_NORMAL | GOAL_SECRET, + 108 + 4 x (42 w
+ c)); world n's courses are left as they were. Logs `[test] RT_TEST_PROGRESS: ...`. Used with
`RT_TEST_WORLD=n`. The writes go to the run's own nand copy's save in memory only.

## What it reaches - and what it does not

Count runs (`RT_GM_VERIFY=count:` the 408 natives of gm_wm_enemy.c, gm_da_wm_objects.c,
gm_wm_lib.c, gm_wm_scene.c and gm_wm_demo_actor.c; s_stock_1-1, 240 s), RT_TEST_WORLD alone
against RT_TEST_WORLD + RT_TEST_PROGRESS:

| world | without the progress | with it |
|---|---|---|
| 2 (`RT_TEST_PROGRESS=2`) | 151 / 408 | 141 / 408 |
| 4 (`RT_TEST_PROGRESS=5`) | 129 / 408 | 126 / 408 |
| 5 (`RT_TEST_PROGRESS=5`) | 132 / 408 | 129 / 408 |

The progress changes what the map does - the world's first-entry cutscene (dCsSeqMng_c,
fn_80101630 679 calls against 1) no longer plays, the map's course checks see cleared courses
(IsCourseUraOtasukeClearSimple ..), setNextWorldScene is called on World 5 - but **it does not
reach wm-coverage's open items**: dWmEnemy_c's modes (17 of 75 on World 5 either way - the
enemies are there, their modes need the player to move and clear courses on the map), daWmManta_c
and daWmStop_c, and dWmLib's 0x800FCCA0: its condition fn_800FCA50 (course 2 of World 1
cleared, the map's world's start course per fn_800FCA20, one player, fn_800FCAF0) is called 13
times in every run and never lets it through - also with `RT_TEST_PROGRESS=5 RT_TEST_WORLD=4`
(World 4 fully cleared; 126 / 408 against 129 without). Why was not looked into further (the map's
world, WM_WORLD, and fn_800FCAF0's reading are the places to start). So **the row stays open**: what it
probably needs is a recorded input that plays on the map (the enemies' modes follow the player)
and a closer reading of fn_800FCA50's conditions - see open items.

## Shared-file changes

- runtime/gm_scenes_b.c (scenes-b's file): sw_test_progress and its call in fn_2_1B9E20's
  wrapper.

## Verification

- Strict A/B - native vs `RT_GM_VERIFY=orig:<the 408 world-map natives above and gm_scenes_b.c's
  390 less the three hook wrappers>`, s_stock_1-1, 240 s: `RT_TEST_WORLD=2 RT_TEST_PROGRESS=2`
  6,258 fields, **0 different**; `RT_TEST_WORLD=5 RT_TEST_PROGRESS=5` 6,205 fields, **0
  different** (the orig runs are slow with 795 functions on the PowerPC side, hence the few
  fields).
- scenes-b's own verification (HANDOFF_scenes-b.md) is unchanged: the hook is inert without its
  variable.

## CHANGELOG entry (draft)

### Stage 6: RT_TEST_PROGRESS, a save-progress hook for the world map (wm-progress, partial)
`RT_TEST_PROGRESS=<n>` unlocks worlds 1-n and clears worlds 1-(n-1) in the current save before the
world map opens (with `RT_TEST_WORLD=n`). It changes the map's progress code (no first-entry
cutscene, cleared courses) but does not yet reach the map enemies' modes, the manta, the stop
marker or 0x800FCCA0. Strict A/B identical.

## DECOMP.md row (draft)

| wm-progress | gm_scenes_b.c: RT_TEST_PROGRESS (a directed test, no functions) | strict A/B identical with RT_TEST_WORLD 2 / 5; does not reach the open items - see HANDOFF_wm-progress.md |

## Open items

1. The remaining world-map code (dWmEnemy_c's modes, daWmManta_c, daWmStop_c, 0x800FCCA0) still
   needs a recorded input that walks the map with a progressed save (this hook can provide the
   save), and fn_800FCA50's conditions read against the map's state. Not done here.
2. ab_inputs/README.md could list RT_TEST_PROGRESS (docs, left to the coordinator).
