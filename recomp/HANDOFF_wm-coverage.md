# HANDOFF: stage 6, wm-coverage (directed tests for the world-map code no input reaches)

Branch `stage6/wm-coverage`, from main_working 6aefd7f (still the latest at the push).
**Three test hooks, all inert without their environment variable - no game function changed, no
function added to hle_funcs.txt, no build change.**

## The hooks

| variable | where | what it does |
|---|---|---|
| `RT_TEST_YOSHI=<color 0-3>` | gm_py_mng.c, `py_initStage` (daPyMng_c::initStage, 0x8005EB10), right after `checkCorrectCreateInfo` | player 1 starts every stage area on a Yoshi of that color: `mCreateItem[its character] |= 2` and `m_yoshiColor[0] = color`, as a pipe taken on Yoshi leaves them for the next area - dAcPy_c's creation then makes the Yoshi. (Earlier hook points - the world map, startStage - don't work: checkCorrectCreateInfo drops the Yoshi bit.) |
| `RT_TEST_WORLD=<1-9>` | gm_bs_bases.c, the wrapper of fn_2_1B9E20 (0x809275D0, the world-map scene's create, which reads its parameter into dScWMap_c::m_WorldNo / m_SceneNo) | the scene's parameter's world nibble set to that world before the create reads it: the world map opens that world's first map whatever the save says. Logs `[test] RT_TEST_WORLD: ...`. |
| `RT_TEST_PLAYERS=<2-4>` | the same wrapper | players 2..n get dInfo_c's remote state 3 (+ 900 + 4 x player: "in the game", as pl_rumble reads it) before the world map is created, so daWmPlayer_c (wp_updateEntries) turns its sub players on. Logs `[test] RT_TEST_PLAYERS: ...`. |

The players hook first sat in daWmPlayer_c's create wrapper (gm_da_wm_player.c); it was moved out
because a hook inside a listed function doesn't run in the strict A/B's PowerPC run (the wrapper's
body is what `orig:` replaces) - the A/B then compares two different games. A hook must sit in a
function the A/B list doesn't contain; both hooks in gm_bs_bases.c's wrapper do (the scene class
isn't a world-map native). Setting `daPyMng_c::mPlayerEntry` alone (the first try) does nothing:
wp_updateEntries rebuilds it every frame from dInfo_c's remote states.

**Shared-file changes:** gm_py_mng.c (py_test_yoshi + its call, 15 lines), gm_bs_bases.c (the
fn_2_1B9E20 wrapper calls bs_test_world / bs_test_players, 26 lines). Nothing else.

## What they reach

Register verify (`RT_GM_VERIFY=<458: wm-restructure's, wm-map-sub's and wm-player's verify lists +
0x800FCCA0, fn_800FD390, 0x80101F00> RT_GM_VERIFY_REGS=1`, s_stock_1-1, 200 s, b_cv4):

| run | functions reached | calls |
|---|---|---|
| no hook | 225 | 21,441,032 |
| `RT_TEST_PLAYERS=4`, world 1 .. `RT_TEST_WORLD=9` (nine runs) | 136 - 235 each, **246 together** | 1.7 - 8.9 million each |

**44 functions no input reached before**: 31 of daWmSubPlayer_c / the players' shared code
(gm_da_wm_subplayer.c: the procs 0 - 7, the walk, the trail, the gaps, the draw, processCutsceneCommand),
7 of daWmPlayer_c (gm_da_wm_player.c: the sub players' models, the auto-walk, the route checks),
4 of the curve (gm_wm_curve.c: 0x80106B40, 0x80106C70, 0x80106D10, 0x80106D30) and 2 of dCsvData_c
(GetSubRouteIdx 0x800F5850, 0x800F5950). The yoshi run (yo4, wm-player's list): 37 of dYoshiMdl_c /
the view clip, none reached before.

The differences in the newly reached functions are double-run artifacts (the register verify runs
each call twice, and state outside a function's ranges moves in the first run): poll counts of
the model managers' animation / calc (sp_execute 0x808EB310, 0x80902EE0, pb_setAnm 0x808EBAA0, the
walk procs, wp_arrive 0x809053C0, the decoration actors' creation 0x808E20F0, the effects 0x808E2F60),
an effect handle one or two higher (the sub players' + 0x1AF: dWmEffectManager_c's counter, which
the first run's playEffect already took), the draw's CR (sp_draw compares the scale against the
model's, which the first run's dPyMdlMng_c::draw moved), random-number leftovers in r6, and
dWmEnemy_c::mode_bgmDance (0x800F7A50: + 0x6BF and XER[CA] - the music beat counter
(dWmBgmSync) the first run consumed). dYoshiMdl_c: setAnm 0x800FEA90 / _setBodyAnm 0x800FEC10
(polls), play 0x800FE8F0 (+ 0x58 / 0x59), _calc 0x800FE760 (+ 0xC0 .. C2), calc2 (polls) - the
animation's double run. The strict A/Bs below are the check: identical everywhere.

## Verification (strict A/B)

Native vs `RT_GM_VERIFY=orig:<wmall: all 845 world-map natives - gm_wm_*.c, gm_da_wm_*.c,
gm_yoshi_mdl.c>`, the common environment, a fresh nand/ per run, the committed build:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (300 s) | 15,766 | 0 |
| s_stock_1-1 (300 s) | 16,361 | 0 |
| d_no_input (300 s) | 18,644 | 0 |
| the goal recipe (420 s) | 23,373 | 0 |
| s_stock_1-1, `RT_TEST_YOSHI=0` (240 s) | 12,956 | 0 |
| s_stock_1-1, `RT_TEST_PLAYERS=2` (240 s) | 17,602 | 0 |
| s_stock_1-1, `RT_TEST_PLAYERS=4` (240 s) | 17,969 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=2` .. `9` (240 s each; a build without the players hook) | 15,442 / 13,739 / 15,394 / 13,608 / 14,190 / 13,538 / 14,512 / 15,119 | 0 each |
| s_stock_1-1, `RT_TEST_WORLD=3 RT_TEST_PLAYERS=4` (240 s) | 18,133 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=5 RT_TEST_PLAYERS=4` (240 s) | 18,100 | 0 |

## CHANGELOG entry (draft)

### Stage 6: directed tests for the world map (wm-coverage)
Three test hooks, inert without their variable: `RT_TEST_YOSHI=<color>` starts player 1 on a Yoshi
(dYoshiMdl_c now runs and verifies), `RT_TEST_WORLD=<1-9>` opens that world's map whatever the save
says, `RT_TEST_PLAYERS=<2-4>` puts players 2..n in the game (the sub players walk). 44 world-map
natives and 37 of dYoshiMdl_c that no input reached now run; strict A/B identical with every hook
and on quicksave / 1-1 / no input / goal.

## DECOMP.md row (draft)

| wm-coverage | test hooks only (gm_py_mng.c, gm_bs_bases.c): RT_TEST_YOSHI / RT_TEST_WORLD / RT_TEST_PLAYERS - no natives added | strict A/B identical with each hook and on the four inputs |

## Open items

1. **dWmEnemy_c's modes, daWmManta_c, daWmStop_c, the World 2+ cutscenes** stay unreached:
   `RT_TEST_WORLD` opens the maps (their models, routes, objects and decorations run, A/B
   identical), but the map enemies, the manta and the stop marker are created from the save's
   progress (dInfo_c's map enemy info, the courses cleared), which the stock save doesn't have for
   World 2+. They need a save file that has played those worlds (a recorded input, or a hook that
   writes dMj2dGame_c's world / course completion before the map is created).
2. **0x800FCCA0** (a world's random course) and **0x80101F00** are not reached by any of these
   runs; fn_800FD390 is reached by every input already. 0x800FCCA0 needs 1-2 cleared and a world
   past 1 with its start not cleared (fn_800FCA50) - again a save with progress.
