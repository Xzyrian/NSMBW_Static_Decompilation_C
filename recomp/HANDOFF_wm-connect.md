# HANDOFF: stage 6, wm-connect (DOL 0x800F32F0-0x800F9250 and the units' tails)

Branch `stage6/wm-connect`, from `main_working` 65ddba1. For the coordinator: what is in it, how it
was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited here).

## What the range is

NSMBW-Decomp's slices (`slices/wiimj2d.json`) and the .ctors order (0x802EDB4C-0x802EDB58: one
static init per unit) give four translation units and the tail of a fifth. Each unit ends with its
static init and a 0x1C destroy function for the unit's static 36-byte object (the header object
every world-map unit has; `gm_wm_unit.h` writes both once).

| unit (USA addresses) | class | functions here | file |
|---|---|---|---|
| d_wm_connect.cpp, 0x800F2AF0-0x800F345C (not sliced upstream) | dWmConnect_c | 5 of 16 (0x800F32F0-0x800F345C) | gm_wm_connect.c |
| d_wm_csvdata.cpp, 0x800F3460-0x800F5FCC | dCsvData_c | 42 (all) | gm_wm_csvdata.c |
| d_wm_demo_actor.cpp, 0x800F5FD0-0x800F6F3C | dWmDemoActor_c | 36 (all) | gm_wm_demo_actor.c |
| d_wm_en_path.cpp, 0x800F6F40-0x800F73F4 | dWmEnPath_c | 9 (all) | gm_wm_connect.c |
| d_wm_enemy.cpp, 0x800F7400-0x800F926C | dWmEnemy_c | 75 (all) | gm_wm_enemy.c |

**167 functions**, all native and register-exact (3,114 lines: 329 + 1,154 + 560 + 1,071, plus the 40-line header).

Extents worked out (the boundaries the assignment didn't state):
- **fn_800F9250 belongs here, not to dWmLib**: it is d_wm_enemy.cpp's static destroy (the
  function its static init 0x800F91E0 registers). dWmLib starts at 0x800F9270
  (GetStartPointNameFromRouteName, PAL 0x800F9380 in NSMBW-Decomp's symbols). Taken here - the
  dWmLib worker should not take it.
- **dWmConnect_c starts before the range**: its unit is 0x800F2AF0-0x800F345C (0x800F2AD0 is
  d_wm_actor.cpp's static destroy). The 11 functions 0x800F2AF0, 2B60, 2BC0, 2D40, 2DF0, 2EB0,
  2F20, 30C0, 3190, 31E0, 3270 (dWmConnect_c's construction from the map model and its lookups,
  by their callers in daWmMap_c) are **not** taken: they are outside the assigned range and may be
  another worker's. None of them is native anywhere yet. Open item for the coordinator.
- dWmEnPath_c (d_wm_en_path.cpp) has no static init and no static object; dWmDemoActor_c's vtable
  is 0x8031BE58, dWmEnemy_c's 0x8031BF68, dWmEnPath_c's 0x8031BEC8, dCsvData_c's 0x8031BE20;
  dWmEnemy_c's mode table (member function pointers) is at 0x802F33CC.

Names: from NSMBW-Decomp's sources (d_wm_csvdata.cpp, d_wm_demo_actor.cpp, d_wm_en_path.cpp,
d_wm_enemy.cpp; the hle names stay the symbols' fn_ names, the comments carry the upstream ones),
the vtable slots by the headers, otherwise "(by use)". Every offset / address / constant is a named
#define; the strings of the CSV parser are annotated with their text.

## Functions moved

- **51 from gm_wmc_worldmap.c** (static bodies, E() lines and hle_funcs.txt lines removed; no
  other runtime file called them): GetPointFromIndex__12dWmConnect_cFi, fn_800F3330, 33C0, 33D0;
  fn_800F3460, 3500, 35A0, 35E0, 39D0, 3E20, 3E80, 4870, 4B50, 4DA0, 4F80, 5050, 5130, 5310,
  53A0, 5420, 54D0, 59E0, 5A90, 5C10, 5D40, 5E60, 5F10, 5F40; fn_800F6020, 60D0, 60E0, 6110,
  6130, 6320, 6390, 6410, 6810, 6910, 6920, 6940, 69F0, 6AB0, 6B50, 6C40, 6CB0, 6D60, 6DD0,
  6DE0, 6EB0; fn_800F9080, 91E0.
- **16 from gm_d_wm.c** (part 57's dCsvData_c getters, 0x800F56B0-0x800F5A80): 11 were plain
  `GM_HLE` (not switchable by `RT_GM_VERIFY=orig`, not register-checked), 5 were written but off.
  Moved so the class has one owner and every function is verifiable; gm_d_wm.c keeps dWmActor_c
  (its header comment updated, the getters' helpers removed). This is a shared file outside the
  listed edits - flagged for the merge.
- 100 functions were recompiled-only before (the 5 off getters among them).

## Shared files touched

- runtime/hle_funcs.txt: 62 names removed (51 + 11), a new section at the end (167 names).
- runtime/gm_wmc_worldmap.c: the 51 bodies and E() lines removed.
- runtime/gm_d_wm.c: the 16 getters and their helpers removed (above).
- build.py / build_linux_clang.sh: gm_wm_connect, gm_wm_csvdata, gm_wm_demo_actor, gm_wm_enemy
  before rt_plat_win / rt_plat_linux.
- runtime/gm_prologue.c: regenerated (`tools/gm_prologues.py`; the range was already in RANGES).
- New: runtime/gm_wm_unit.h (the units' static object: init / destroy).

## Verification

Build: `sh tools/gen.sh && python3 tools/gm_prologues.py` then build_linux_clang.sh (zig cc). Game
files: the user's orig/ (main.dol + the 4 RELs) and the extracted disc. Every run: the common
environment of tools/ab_inputs/README.md, its own root (links to recomp/ + a fresh nand/).

**Strict A/B** - the same binary, native vs `RT_GM_VERIFY=orig:<all 167>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (640 s: the whole input - save, title, file select - and past it) | 39,467 | 0 |
| the goal recipe (README: 1-1 to 88 s, then right + jumps, `RT_TEST_POS=5500,4600,-480`: the goal at frame 6,919, the course clear, the world map, 1-2) | 14,177 | 0 |
| s_stock_1-1 | 19,286 | 0 |
| d_no_input (rerun on the final binary) | 18,260 | 0 |

(A first run differed from field 1: dWmDemoActor_c's static object was written at a wrong
address - 0x8031BED0 for 0x8031BE30. Found by `RT_DET_DUMP_AT=2 RT_DET_DUMP_MEM=1` + memdiff (7
words), fixed; memory identical at field 2 after.)

**Register verify** (`RT_GM_VERIFY=<144> RT_GM_VERIFY_REGS=1`, s_stock_quicksave, 54,492 fields):
84 of the 144 functions reached, **7,140,334 calls; 0 differences in 79 of them**. The other 5 are
second-run artifacts only (the verify runs the PowerPC version, then the native, on the same input):
- ModelCalc 0x800F8820 (51,972 of 52,006 calls) - poll counts and once f12: it plays the model's
  animation (the model's vtable + 28) and calcWorld, which then run twice on an advanced frame;
- execute 0x800F77A0 (25,983 of 26,001) - poll counts: the enemy's whole frame (the BGM sync, the
  mode, the derived class's calc / effect) runs twice;
- DrawShadow 0x800F6920 (every call) - r3: the shadow's draw entry, which the second run finds
  already registered (0 instead of 1);
- csCommand 0x800F8230 (8 of 52,002) and doWalk 0x800F7DA0 (8 of 504) - the low byte of the walk
  sound's / effect's handle (+ 1756 / + 1760): a second start gets the next handle.
None shows in the A/B (above), which compares the whole game per field.

Left out of that list (23): the static inits / destroys (8), the constructors (dWmDemoActor_c,
dWmEnPath_c), the destructors (4), the two `create`s, the ones that allocate or free
(initRouteStruct, destroyRouteStruct, SetRouteInfo, initializeBase, CreateShadowModel), and the
two recursive route searches (appendChildFromSubRoute, findSubRoutesForRoute: a verified call
verifies each nested one, 2^depth runs at depth up to 20) - those are covered by the A/B and, for
the searches, by the A/B's world-map load.

**Self-tests** (`RT_GM_SELFTEST=wmconnect,wmenpath,wmcsv,wmdemo,wmenemy RT_GM_VERIFY_REGS=1`, run
from the units' static inits at boot): 73 entries - wmconnect 3 x 300, wmenpath 8 x 300 (a
scratch path built by the constructor / init each round, cyclic or not), wmcsv 29 x 200 (the
getters and every CSV field reader over a random CSV text: names, quoted lists, the type / flag
names, empty fields, CR LF), wmdemo 14 x 300 (the jump parameters, arrival tests, ground height,
direction, scale ramp with random floats), wmenemy 19 x 300 (the small virtuals, modes, blow-off
position, wait-walk end) - **2,040,774 verified calls (95 functions with the nested ones), 0 different**. With the trivial
virtuals of dWmDemoActor_c / dWmEnemy_c added: 89 entries (wmdemo 18, wmenemy 31).

## CHANGELOG entry (draft)

## 2026-12-04 - Claude: stage 6 - the world map's points, routes and enemies: dCsvData_c, dWmDemoActor_c, dWmEnPath_c, dWmEnemy_c and dWmConnect_c's lookups decompiled (`gm_wm_csvdata.c`, `gm_wm_demo_actor.c`, `gm_wm_enemy.c`, `gm_wm_connect.c`)

DOL 0x800F32F0-0x800F926C, 167 functions, all native: the end of d_wm_connect.cpp (dWmConnect_c's
point lookups) and all of d_wm_csvdata.cpp, d_wm_demo_actor.cpp, d_wm_en_path.cpp and
d_wm_enemy.cpp, each unit with its static object (`gm_wm_unit.h`). 51 of them were in the
transliteration gm_wmc_worldmap.c and 16 (the dCsvData_c getters, 11 on as plain GM_HLE, 5 off)
in gm_d_wm.c; they moved here.

- **runtime/gm_wm_csvdata.c**: dCsvData_c, the world map's point / route data - RouteInfoInit,
  ReadCsvData (W<n>/pointW<n>[a].csv and routeW<n>[a].csv from the RouteInfo archive, field by
  field: the point's name and type names - 30 point types and 10 enemy types, "anchor<x|y><n>" -,
  the points / routes a regular or secret exit opens, the route animations; the sub-routes' names,
  actions (Shift-JIS names) and flags), addKeyPoint / SetRouteInfo (the map model's "K" / "R"
  nodes, each route's points found by a depth-limited search over the sub-routes, counted then
  appended, reversed), the getters.
- **runtime/gm_wm_demo_actor.c**: dWmDemoActor_c, the base of the map's cutscene actors - the jump
  (parabola parameters level or not, the demo jump with its scale ramp), turn and arrival tests,
  the shadow model, the ground height on a route, the cutscene manager's queries. Its float code
  follows the PowerPC instruction for instruction.
- **runtime/gm_wm_enemy.c**: dWmEnemy_c, the base of the map's enemies - the path set-up and the
  enemy info, the modes (a member-function-pointer table), the wait / walk to the next point (stop
  and through points), the chase of a walking player, the hits (star / cutscene), the cutscene
  commands (walk, anger, lose, chase), the BGM dance sync, the walk sound and effect.
- **runtime/gm_wm_connect.c**: dWmConnect_c::GetPointFromIndex and the neighbour lookups;
  dWmEnPath_c, an enemy's path over the points (init by names, stepping and turning at the ends).

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 167>`; register-exact verify):
s_stock_quicksave (39,467 fields), s_stock_1-1 (19,286), d_no_input (18,260) and the goal recipe
(14,177: 1-1 cleared, the world map, 1-2) identical; register verify over 84 functions reached
(7.1 million calls): 0 differences but second-run artifacts in ModelCalc / execute (poll counts:
the doubled animation / frame), DrawShadow (its draw entry registered twice) and csCommand /
doWalk (sound / effect handles); self-tests 89 entries (wmconnect, wmenpath, wmcsv, wmdemo,
wmenemy), 2,040,774 verified calls, 0 different.

**Open:** dWmConnect_c's first 11 functions (0x800F2AF0-0x800F3270) are outside this range and not
native; reached by no input (and not pure enough for the self-test): dWmEnemy_c's wait-walk,
anger, lose / star-lose, chase and BGM-dance modes and their virtuals' tail calls (they need a map
whose enemy walks or a lose / anger cutscene: World 2+ after a clear, a star), demoJump,
getCurrentPointInfo, IsRandomWalk, GetNextIndex, the base `IsPlayerComing`; and the
recursive route searches only by the A/B's map loads.

## docs/DECOMP.md table row (draft)

| dCsvData_c, dWmDemoActor_c, dWmEnPath_c, dWmEnemy_c, dWmConnect_c (lookups) | gm_wm_csvdata.c, gm_wm_demo_actor.c, gm_wm_enemy.c, gm_wm_connect.c | 167 | 0x800F32F0-0x800F926C | stage 6: strict A/B identical (quicksave, 1-1, no input); register verify; self-tests wmconnect / wmenpath / wmcsv / wmdemo / wmenemy |

## Open items

1. dWmConnect_c's 11 functions 0x800F2AF0-0x800F3270 (its unit starts there): not native, not in
   this range - assign them (they are small; the daWmMap_c worker or a follow-up).
2. fn_800F9250 is taken here (d_wm_enemy.cpp's static destroy); the dWmLib worker's range should
   start at 0x800F9270.
3. gm_d_wm.c lost its dCsvData_c getters (moved here) - merge note.
4. Reached by no input and not self-tested (15 functions): dWmEnemy_c's modes beyond exec - mode_waitWalk / init_waitWalk, init_lose / mode_lose,
   init/procDemoAnger, procDemoLoseBase / procDemoLoseEnd, mode_DemoContinue, the star-lose tail
   calls, demoJump, getCurrentPointInfo, IsRandomWalk, GetNextIndex, IsPlayerComing. An input on a
   map whose enemy chases (World 2+, after a clear) and one with a star / a lose cutscene would
   reach them; a directed test (like RT_TEST_WMSE) was not added - they need a live enemy actor
   and the cutscene manager's state, more than a call from the update can set up.
5. The register verify reaches 84 of its 144 functions; of the other 60, 45 are self-tested.
