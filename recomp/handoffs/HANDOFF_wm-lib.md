# Handoff: dWmLib (agent A / A2) - `runtime/gm_wm_lib.c`

## Extent
- The dWmLib unit: **0x800F9270-0x800FD570, 121 functions**, all native in the new
  `runtime/gm_wm_lib.c` (add it to build.py RUNTIME before 'rt_plat_win' and to
  build_linux_clang.sh before rt_plat_linux).
  - 0x800F9270-0x800FC560: route / point names, course numbers and types, the map actors of
    points, screen positions, the courses' open / clear / first-clear / failed status, the
    course-cleared update, the Toad houses, the airship, the enemies' revival, directions,
    model nodes (86).
  - 0x800FC5C0-0x800FD570: the box around the map player, the worlds (2 / 6 / 8), a mode's
    player slot, each world's last course, CheckIfSinglePlayer, the random course of each world
    (kept in dInfo_c + 917 / 927 / 937; picked with dGameCom::rndInt among the cleared courses
    of type 1), the save file's continue point, the airship gone, a course fully cleared by its
    exits, and the unit's static object (sinit 0x800FD500 + its destructor 0x800FD570) (35).
- Not dWmLib: 0x800F9250 (dWmEnemy_c's static destroy, the previous unit; done on
  stage6/wm-connect - not taken here) and
  0x800FD590 onward (other units, each with its own static object at 0x800FD9C0 / 0x800FDFA0;
  in the wm-dol-actors range, not done here).

## Moved out of gm_wmc_worldmap.c (body, E() line, hle_funcs.txt line) - 49
GetStartPointNameFromRouteName__6dWmLibFPCcPc GetEndPointNameFromRouteName__6dWmLibFPCcPc
fn_800F9310 fn_800F9370 fn_800F9930 fn_800F9970 fn_800F9BE0 fn_800F9C50 fn_800F9CD0
fn_800F9DB0 fn_800F9EA0 GetOpenStatus__6dWmLibFii fn_800FA350 fn_800FA5E0 fn_800FA630
fn_800FA6C0 GetClearStatus__6dWmLibFii GetCurrentPlayResultStatus__6dWmLibFiii
IsCourseOmoteClear__6dWmLibFii IsCourseUraClear__6dWmLibFii IsCourseClear__6dWmLibFii
IsCourseFirstOmoteClear__6dWmLibFiii IsCourseFirstUraClear__6dWmLibFiii
IsCourseFirstClear__6dWmLibFii IsCourseOtasukeClearSimple__6dWmLibFii
IsCourseUraOtasukeClearSimple__6dWmLibFii IsCourseOmoteClearSimple__6dWmLibFii
IsCourseUraClearSimple__6dWmLibFii IsCourseFailed__6dWmLibFiii fn_800FB2D0
getStartPointKinokoHouseKindNum__6dWmLibFv fn_800FB4B0 fn_800FBDE0 fn_800FBF30 fn_800FBFB0
fn_800FC040 fn_800FC0A0 getEnemyRevivalCount__6dWmLibFii fn_800FC2D0 fn_800FC370 fn_800FC5C0
fn_800FC7F0 fn_800FCA20 fn_800FCA50 fn_800FCAF0 fn_800FCBB0 fn_800FD2E0 fn_800FD310 fn_800FD500

(merge_agent.py derives these itself from the hle list: they are the base list's names missing
from the agent's list before its section.)

## Changes to shared files
- `runtime/gm_wm_se.c`: two calls now go through the hle names, since the callees are listed
  now: `fn_800FC4F0` -> `hle_fn_800FC4F0` (0x80104D10, 0x80105204) and `fn_800FD180` ->
  `hle_fn_800FD180` (0x80104C38). **Merge note:** any other runtime file (e.g. agent B's) that
  calls a newly listed dWmLib function by its plain `fn_...` / mangled symbol must switch to
  `hle_...` too, or the link fails (undefined reference) - CheckIfSinglePlayer, fn_800FD180,
  fn_800FC4F0, fn_800F9840 (GetCourseTypeFromCourseNo), ...
- `runtime/hle_funcs.txt`: the section below appended; the 49 lines above removed.
- `runtime/gm_wmc_worldmap.c`: the 49 functions above removed.
- tools/gm_prologues.py RANGES: no change (0x800F32F0-0x80106DF0 covers it).

## hle_funcs.txt section (appended verbatim)
See the end of /home/claude/wA/recomp/runtime/hle_funcs.txt from the line
`# track B (stage 6): dWmLib, the world map library ...` (4 comment lines + 121 names).

## Verification
All on s_stock_quicksave (title -> file select -> world map -> 1-1 -> world map -> save -> title),
900 s runs, the machine shared with agent B (so fewer fields than unshared runs).
- **Strict A/B on the final binary** (native `a_qs_n5` vs the same binary with
  `RT_GM_VERIFY=orig:<all 121>`, `a_qs_o5`): **identical over 40,538 fields**; both identical to qs_base (32,314).
- Native against the stage-6 baseline `runs/qs_base`: identical (32,314 fields, all of it).
- Earlier binary (before the last 35 functions' fix below): strict A/B `a_qs_n4` vs `a_qs_o4`
  identical over 39,940 fields; both identical to qs_base.
- **Register verify** (`a_qs_v4`, RT_GM_VERIFY=<the 121 minus the static init / destructor>,
  RT_GM_VERIFY_REGS=1, with the self-test in the same run): 0 differences in every function
  reached, except fn_800FC850 in the self-test (116 of 200) - a real bug (the player-slot
  condition was inverted), **fixed**; the final binary's self-test: `a_st5` (s_stock_1-1, 300 s): 73 functions x 200 rounds, **0 differences** (fn_800FC850 included).
- **Self-test** RT_GM_SELFTEST=wmlib: 73 functions x 200 rounds (the 49 pure queries of the
  first part + 24 of the rest): 0 differences but fn_800FC850 (fixed, above).

## CHANGELOG draft
## 2026-12-04 - Claude: stage 6 - the world map library, dWmLib, decompiled (`gm_wm_lib.c`)

The world map's library of static functions: the whole unit, 121 functions native,
0x800F9270-0x800FD570 (with the unit's static object and its destructor). 49 of them were in
the transliteration gm_wmc_worldmap.c and moved here.

- **runtime/gm_wm_lib.c** (new): route and point names ("R" + start + end, the course of a
  point name, the Toad house points), the course numbers and types, the map actors of points,
  screen positions and quarters, the courses' open / clear (normal, secret, Super Guide) /
  first-clear / failed status in the save file and the play result, the course-cleared update,
  the Toad houses at the start point, the airship (here, anchored, gone), the enemies' revival
  counts, directions between points and their vectors, model nodes, the box around the map
  player, each world's last course, the random course of each world (kept in dInfo_c, picked
  with dGameCom::rndInt among its cleared courses), the save file's continue point, the unit's
  static object. Names from NSMBW-Decomp where they exist (the IsCourse* / Get* family,
  CheckIfSinglePlayer, getPointDir, getModelNodePos ...), otherwise "(by use)".
- A self-test, RT_GM_SELFTEST=wmlib (run on the world map's first GetClearStatus): the queries
  over random worlds, courses, point / route names, vectors and directions on the real save
  file, the world number random (put back).
- gm_wm_se.c: three calls by the hle names of now-listed functions.

**Verified:** strict A/B against `RT_GM_VERIFY=orig:<the unit>` on s_stock_quicksave identical (40,538 fields), and identical to the stage-6 baseline; register-exact verify 0 differences in every function reached; self-test 73 x 200 0 differences.

**Open:** the random course of a world (0x800FCBB0 and its helpers) appears only with 1-2
cleared, one player and the world's tower cleared - no input clears a tower, so the pick
(0x800FCCA0 with dGameCom::rndInt) runs in no test (its counting / search helpers
are in the self-test); fn_800FD390 (a flag table at 0x80429F50) is in no test; the view box's
along-z cases only by the self-test.

## docs/DECOMP.md row
| `dWmLib` (the game's own world-map library, STOCK.md stage 6: names, course numbers / types, the courses' status, the Toad houses, the airship, the enemies' revival, directions, model nodes, the view box, the random course of each world, the continue point, the unit's static object) | `gm_wm_lib.c` | **121 on** (all: 0x800F9270-0x800FD570; 49 moved from gm_wmc_worldmap.c) | 2026-12-04: strict A/B identical against `RT_GM_VERIFY=orig:<the unit>` on s_stock_quicksave (40,538 fields) and identical to qs_base; register-exact verify 0 differences; self-test 73 x 200 (the pure queries over random worlds / courses / names / vectors) 0 differences |

## TODO.md / STOCK.md wording
- TODO stage 6 line: "... the world map's sounds dWmSeManager_c (`gm_wm_se.c`; kinds 2-6 only by
  RT_TEST_WMSE), the world map library dWmLib (`gm_wm_lib.c`); next: ..."
- STOCK.md: "... the speech bubbles, the world map's sounds dWmSeManager_c and the world map
  library dWmLib done (TODO.md, CHANGELOG)."

## tools/ab_inputs/README.md
No new hook. Note for the self-test: `RT_GM_SELFTEST=wmlib` runs on the world map (s_stock_1-1
or s_stock_quicksave reach it).

## Files in /home/claude/wA/recomp to take
runtime/gm_wm_lib.c (new), runtime/gm_wm_se.c (3 calls -> hle names), runtime/gm_wmc_worldmap.c
(49 removed), runtime/hle_funcs.txt (49 removed + the section), build.py / build_linux_clang.sh
('gm_wm_lib' added). Runs: /home/claude/w/runs/a_qs_n5, a_qs_o5 (final A/B), a_qs_v4 (register
verify), a_st5 (final self-test).
