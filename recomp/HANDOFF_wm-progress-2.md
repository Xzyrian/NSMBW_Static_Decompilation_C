# HANDOFF: stage 6, wm-progress round 2 (reaching the world map's save-progress code)

Branch `stage6/wm-progress`, from main_working ec055b2, latest main_working (276ae1f) merged in.
**One real bug fixed (dWmLib 0x800FB4B0), one directed-test extension, one input file.**

## Changes

| file | change |
|---|---|
| runtime/gm_wm_lib.c | **fix**: `wl_nextRoute` (0x800FB4B0, the route a map takes from a route) had its last branch inverted - when fn_800FB900 returns 0 the PowerPC code copies the numbered route (`strncpy` at 0x800FB61C), otherwise it asks fn_800FB7F0 for the route on from it; the native did the opposite. Only a map whose numbered routes ("mt..a0" ..) lead from a cleared course takes that path, so no stock input reached it. |
| runtime/gm_scenes_b.c | `RT_TEST_PROGRESS=<n>:<point>`: the optional `:<point>` sets dInfo_c + 68 (the map player's point, as wm_load fills it from the save's byte 5) before dScWMap_c's create, so the map player starts on that point. Inert without the variable, and without `:` it is the old hook. |
| tools/ab_inputs/s_stock_map_enter.txt | new input: s_stock_1-1 up to 64 s (title, file select, character select, onto the world map), then 2 every 2 s from 66 s - enters the course the map player stands on. |

No function added or moved; hle_funcs.txt and the build lists are unchanged.

## What reaches the targets

Count runs, `RT_GM_VERIFY=count:` the 408 natives of gm_wm_enemy.c, gm_da_wm_objects.c, gm_wm_lib.c,
gm_wm_scene.c, gm_wm_demo_actor.c + daWmManta_c's 14 + daWmStop_c's 10 + fn_80101F00 (240 s each).
"Before": the union of s_stock_1-1, s_stock_quicksave, d_no_input and the round-1 hook runs
(RT_TEST_WORLD=2; 2+PROGRESS=2; 4+5; 5+5). "After": that plus the inputs below.

| target | before | after | by |
|---|---|---|---|
| the 408 together | 211 | **261** | |
| dWmEnemy_c (gm_wm_enemy.c) | 29 / 75 | 36 / 75 | World 1 cleared (`RT_TEST_WORLD=1 RT_TEST_PROGRESS=2`) |
| gm_da_wm_objects.c | 67 / 149 | 86 / 149 | Worlds 2, 7 cleared (most from World 7) |
| gm_wm_lib.c | 68 / 121 | 91 / 121 | Worlds 1-8 cleared |
| gm_wm_demo_actor.c | 24 / 36 | 25 / 36 | |
| **dWmLib 0x800FCCA0** | 0 | **reached** | a world's tower cleared: `RT_TEST_WORLD=n RT_TEST_PROGRESS=n+1`, n = 1, 3, 5 |
| **0x80101F00** | 0 | **reached** | `s_stock_map_enter.txt` + `RT_TEST_WORLD=1 RT_TEST_PROGRESS=2:7` (the tower; `:8` the castle, also World 3 `RT_TEST_WORLD=3 RT_TEST_PROGRESS=4:7`) |
| **daWmManta_c** | 0 / 14 | **12 / 14** | `RT_TEST_WMACTOR=2000:687:0:0:0:togezo` (the existing hook) |
| daWmStop_c | 0 / 10 | 0 / 10 | unreachable, see below |

Findings behind them:
- **fn_800FCA50** (the random course may appear) needs course 2 of World 1 cleared, the map
  world's start course (38) cleared - the stock save has 38 cleared in every world - one player and
  **the map world's tower (21) cleared** (Worlds 1 and 9: always). Round 1 ran `PROGRESS=n` on
  World n, whose tower it leaves uncleared - hence never true. With the world itself cleared
  (`PROGRESS=n+1`) it is true and 0x800FCCA0 picks the course (fn_800FCBB0 at the map's creation).
- **0x80101F00** is dScCrsin_c's effect-resource list (0x809201A0, initializeState_effectResWaitProc):
  ids added for the course's loaded sprites when one is a boss (sprites 189 Larry, 192 castle
  Larry, 211 / 405 Bowser Jr., 336-347 the Koopalings, 349-381 their castles, 383 Kamek, 419 Bowser
  ...). Only a course entered from the map runs it with the course's sprites loaded: with `RT_WARP`
  the list is still empty when the state runs. Hence the start-point extension.
- **daWmManta_c / daWmStop_c**: a log of every world-map profile created (fBase_c's make) on all
  nine maps, first entry and cleared, never shows WM_MANTA (687) or WM_STOP (639); no code
  or data table creates them by constant (the only table holding 687, 0x80938B58 in d_basesNP's
  .rodata, is not referenced from code we have). The manta's model is Object/togezo.arc's
  g3d/togezo.brres - it is created and runs through RT_TEST_WMACTOR (12 of 14; the destructor and
  doDelete need the map to close while it lives). **daWmStop_c loads "cobStop" from the world map's
  resources, and no cobStop archive exists on the disc**: created through the hook, its
  createModel reaches 5 of its 10 functions and the game stops (a call to 0). It is a leftover actor
  the shipped game never makes; left unverified on purpose.
- **A copy of the user's own save** (slot 2: Worlds 1-6 and 8 open, 60 courses cleared, map
  enemies placed in Worlds 1-5), moved to slot 1 of a run's nand copy: the count runs are the same
  as the stock save's with RT_TEST_PROGRESS (162 / 151-156 of 408), nothing new - not used. It was
  never committed and the original was only read.

## Still unreached, and why

- dWmEnemy_c's lose path (init_lose, mode_lose, procDemoLoseBase / End, demoJump, calcBlowOffPos,
  isMainCast, GetIndex, the player-coming check's wrapper, isWaitWalkEnd and ~15 one-line
  accessors): a map enemy loses only when its ambush course is won or the player runs into it with a
  star. That needs a recorded play of an enemy course (tools\record_play.bat) - not done here.
- daWmManta_c's destructor and doDelete; all of daWmStop_c (above).
- About 60 functions of gm_da_wm_objects.c belong to objects of maps / states not opened (World 9's,
  switches pressed, cutscenes of later worlds).

## Verification

- Strict A/B, native vs `RT_GM_VERIFY=orig:@<the 2,296 world-map natives: gm_wm_*.c, gm_da_wm_*.c,
  gm_yoshi_mdl.c, less fn_2_16B4B0 (RT_TEST_WMACTOR's hook) + fn_80101F00>`, common environment,
  fresh nand per run, before the merge (10 pairs run at once, 300 s):

  | input | fields | different |
  |---|---|---|
  | s_stock_1-1 (no hook, 300 s alone) | 13,402 | 0 |
  | s_stock_1-1, `RT_TEST_WORLD=n RT_TEST_PROGRESS=n+1`, n = 1 .. 8 | 5,179 / 5,627 / 5,827 / 5,453 / 5,309 / 4,999 / 5,419 / 5,190 | 0 / 0 / 1* / 0 / 0 / 1* / 0 / 0 |
  | s_stock_map_enter, `RT_TEST_WORLD=1 RT_TEST_PROGRESS=2:7` (the tower) | 5,527 | 0 |
  | s_stock_1-1, `RT_TEST_WMACTOR=2000:687:0:0:0:togezo` (the manta) | 5,529 | 0 |

  After merging 276ae1f: six pairs run at once, 400 s:

  | input | fields | different |
  |---|---|---|
  | s_stock_1-1 (no hook) | 7,584 | 1* |
  | s_stock_quicksave (no hook) | 7,910 | 0 |
  | World 1 cleared (`RT_TEST_WORLD=1 RT_TEST_PROGRESS=2`) | 8,345 | 0 |
  | World 5 cleared (`RT_TEST_WORLD=5 RT_TEST_PROGRESS=6`, the fixed route) | 7,599 | 0 |
  | the tower (s_stock_map_enter, `RT_TEST_WORLD=1 RT_TEST_PROGRESS=2:7`) | 7,234 | 0 |
  | the manta (`RT_TEST_WMACTOR=2000:687:0:0:0:togezo`) | 7,912 | 0 |

  \* A single field that differs and the next agrees again is noise of the harness, not code:
  three native runs of the same build and input (World 5 cleared, 120 s) differ from each other
  the same way (1-4 isolated fields each, e.g. field 2,527 in one pair). Only persistent
  differences count.
- **The difference found and fixed**: before the fix, World 5 cleared diverged from field 1,538 (the
  map's creation) on, World 4 cleared at 1,955 (185 fields). Bisected by file (gm_wm_lib.c), by
  chunk, then by function to 0x800FB4B0; register verify showed only the polls differing (555
  against 453: the wrong route's search), a trace of both versions per call then showed the
  inverted branch after fn_800FB900. After the fix both are identical.
- `python3 tools/gm_check_frames.py` and `python3 tools/check_jumptables.py`: nothing reported
  (after the merge).

## README lines (draft, tools/ab_inputs/README.md)

> `s_stock_map_enter.txt` (wm-progress-2): s_stock_1-1 up to 64 s, then 2 every 2 s - enters the
> course the world map's player stands on. With `RT_TEST_PROGRESS=<n>:<point>` (the map player starts
> on that point) a chosen course is entered from the map, its sprites loaded as in play (RT_WARP
> skips that): `RT_TEST_WORLD=1 RT_TEST_PROGRESS=2:7` World 1's tower, `:8` its castle (dScCrsin_c's
> boss effects, 0x80101F00). `RT_TEST_WORLD=n RT_TEST_PROGRESS=n+1` (the world cleared, its tower
> too) runs the map's random course (dWmLib 0x800FCCA0) on Worlds 1, 3 and 5. The world map's manta:
> `RT_TEST_WMACTOR=2000:687:0:0:0:togezo`.

## CHANGELOG entry (draft)

### Stage 6: the world map's save progress reached (wm-progress-2)
A world cleared with `RT_TEST_PROGRESS=n+1` (its tower too) turns on the map's random course
(dWmLib 0x800FCCA0), `RT_TEST_PROGRESS=<n>:<point>` starts the map player on a point so the new
`s_stock_map_enter` input enters World 1's tower or castle from the map (dScCrsin_c's boss effects,
0x80101F00), and the manta runs through RT_TEST_WMACTOR: 211 -> 261 of the 408 open world-map
natives reached. Fixed: dWmLib's route lookup (0x800FB4B0) took the wrong numbered route on a map
whose courses are cleared (a branch inverted) - Worlds 4 and 5 cleared now play as the PowerPC code.
WM_STOP is never made by the game and its model archive is not on the disc. Strict A/B identical.

## DECOMP.md row (draft)

| wm-progress-2 | gm_wm_lib.c fix (0x800FB4B0); RT_TEST_PROGRESS `:<point>`; s_stock_map_enter.txt | 0x800FCCA0, 0x80101F00 and daWmManta_c reached, 261 / 408; strict A/B identical on 10 inputs; dWmEnemy_c's lose modes and daWmStop_c open (HANDOFF_wm-progress-2.md) |

## Open items

1. dWmEnemy_c's lose modes: a recorded play that wins a map enemy's course (record_play.bat).
2. ab_inputs/README.md: the lines above (left to the coordinator).
3. daWmStop_c: dead in the shipped game; could be marked so in DECOMP.md rather than left "open".
