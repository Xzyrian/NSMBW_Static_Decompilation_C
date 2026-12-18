# HANDOFF: stage 6, scenes-b (the stage and world-map scenes' REL parts, the world select, the world-map camera and menus)

Branch `stage6/scenes-b`, from `stage6/scenes-a` (304d5b3, which carries the five menu rows, from
main_working 0711f0d - still the latest at the push): merge those first, or this one alone
brings all seven.

## Extents

d_basesNP, linked **0x80923C20-0x80932F6F** (the row as ASSIGNMENTS gives it, up to DTEST's build
0x80932F70), six units (one profile each), all in the new **runtime/gm_scenes_b.c** (390
functions):

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80923C20-0x8092674F | STAGE (5) | dScStage_c (0x8098DC58) | 4632 | - | 39 |
| 0x80926750-0x8092881F | WORLD_MAP (3) | dScWMap_c (0x8098E258) | 236 | - | 46 |
| 0x80928820-0x8092B3EF | WORLD_SELECT (689) | dWorldSelect_c (0x8098E3E8) | 700 | 13 | 78 |
| 0x8092B3F0-0x8092BB1F | WORLD_SELECT_GUIDE (690) | dWorldSelectGuide_c (0x8098EB20) | 568 | - | 14 |
| 0x8092BB20-0x8092F02F | WORLD_CAMERA (622) | dWorldCamera_c (0x8098EF58) | 1864 | - | 48 |
| 0x8092F030-0x80932F6F | COURSE_SELECT_MANAGER (705) | dCourseSelectManager_c (0x8098F018) | 1392 | 35 | 165 |

dScStage_c's and dScWMap_c's REL parts: their DOL parts are already native (gm_sc_stage.c,
gm_wm_scene.c). The class names are the StateID names' and, for the four without states, the
profiles' / the DOL parts'. Four units destroy a static dWmLib::ForceInCourseList_t array at
exit.

**Left where they are (10 of the range's 400):** the StateID template copies (gm_state_ids.c's
generated entries). **Functions moved:** 142 from gm_bs_bases.c - among them dScWMap_c's create
wrapper with wm-coverage's tests (below); 248 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 142 bodies and `E()` lines removed - and **wm-coverage's
  RT_TEST_WORLD / RT_TEST_PLAYERS (bs_test_world / bs_test_players) moved out with dScWMap_c's
  create** (fn_2_1B9E20, whose `E()` wrapper called them): they are now sw_test_world /
  sw_test_players in gm_scenes_b.c, called by the same function's wrapper, unchanged.
- runtime/hle_funcs.txt: their 142 old lines removed; a section at the end, "track B (stage 6):
  STAGE, WORLD_MAP (their REL parts), WORLD_SELECT, WORLD_SELECT_GUIDE, WORLD_CAMERA,
  COURSE_SELECT_MANAGER - d_basesNP, linked 0x80923C20-0x80932F6F", with the 390 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_scenes_b.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.
- runtime/gm_da_wm_player.c: two plain-symbol calls to fn_2_1C3A40 (now listed) made `hle_`
  (the wiring script's fix, as the rules ask).

## How it was made

As scenes-a (the generic menu scripts): converted, the frame locals kept (the detector's
functions checked, the float restores included), restructured (no gotos), named - the scenes'
phase functions by their pattern, the state functions from the StateIDs, the rest by use (8
comments say "probably"; 23 empty functions no StateID or vtable refers to are
`<p>_noop_<address>`). **77 functions keep an address name** (`<p>_<address>`: the camera's 34,
the world map's 13, the stage's 10, the menus' 10, the world select's 7, the guide's 3): their
comment says "not read further" and lists their calls and fields - open item 1. Two plain calls
to symbol-named functions of this file (SaveGame) made `hle_`.

## Directed tests

- `RT_TEST_WMMENU=<frames>` (in gm_scenes_b.c, the world select's and the course select
  manager's preExecute wrappers; inert without it). On the world map the stock inputs leave the
  map's menus (the stock, the collection, the save, the title question ...) and the world select
  in their first states. With the variable each, once loaded, goes every <frames> frames to the
  next of its states - each once - through its state machine's changeState; never to the ones
  that save (NowSave, InterruptNowSave, SaveError: the nand) or hand over to a scene change
  (TitleSceneChangeWait; the world select's SceneChangeWait, DecisionAnimeEndWait,
  World9DeMoEndWait).
- `RT_TEST_WORLD` / `RT_TEST_PLAYERS` (wm-coverage's, moved here unchanged).
- Their strict A/Bs leave the two preExecutes and dScWMap_c's create (the hooks' wrappers) out
  of the `orig:` list.
- `RT_GM_SELFTEST=scenesb`: below.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 390>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 26,045 | 0 |
| s_stock_1-1 (300 s) | 16,487 | 0 |
| d_no_input (300 s) | 19,484 | 0 |
| the goal recipe (420 s) | 21,403 | 0 |
| s_stock_quicksave, `RT_TEST_WMMENU=10` (480 s; the list without the three hook wrappers) | 25,338 | 0 |
| s_stock_quicksave, `RT_TEST_WORLD=2 RT_TEST_WMMENU=10` (480 s; the same) | 27,357 | 0 |

Both test runs walk the same in the native and the PowerPC run (the menus' 31 states, the world
select's first 2 - it is loaded only briefly).

**Reach** (`RT_GM_VERIFY=count:<all 390>` on s_stock_quicksave, s_stock_1-1, d_no_input, the goal
recipe and s_stock_quicksave with `RT_TEST_WMMENU=10`, with and without `RT_TEST_WORLD=2`):
**263 of the 390** run - the stage's part 36 / 39, the world map's 42 / 46, the world select 28 /
78, the guide 11 / 14, the camera 20 / 48, the menus 126 / 165; with the self-test, **314**.
Without the test the inputs reach 143.

**Register verify** (`RT_GM_VERIFY=<255: the 390 without the constructors, destructors, creates,
builds, static inits, doDeletes, the layouts' setup, the draws, every phase that loads, queues,
frees, makes or creates, the stage's and the world map's preExecutes and executes, the ready /
loaded checks, the scene changes, the effects' users, and twelve address-named functions found to
wait for loads or draw from the game's random numbers (the stage's 243f0, 24e70, 251d0, 25200,
255c0; the map's 273b0, 27fb0, 280c0, 281b0, 282d0, 285e0; the camera's 2e8b0, dGameCom::rnd) -
a second run would load twice or find the first run's load done> RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (600 s) | 65 | 1,122,235 | 6 |
| the goal recipe (420 s) | 44 | 961,157 | 1 |
| s_stock_quicksave, `RT_TEST_WMMENU=10` (480 s; 228: also without the three hook wrappers and the executeStates that wait) | 120 | 803,907 | 12 |
| s_stock_quicksave, `RT_TEST_WORLD=2 RT_TEST_WMMENU=10` (the same) | 125 | 319,575 | 14 |

All second-run artifacts, none a memory difference: without the test, the menus' execute and
state machine (poll counts in their layout's animation code; a few cr); with it (a full tally in
a scratch build with the log cap lifted, not committed: 132 and 125 differences) also the world
select's pane step ws_28da0 (r3: it adds an offset to a pane's position outside the object - the
first run already moved it, so the value it read first differs), ws_290d0 (r5, the same kind),
the world select's and the guide's executes (r8, f0, polls: their animations), the menus' helper
cs_2f670 (f2, r5) and the states that start the stock's animations.

**Self-test** (`RT_GM_SELFTEST=scenesb`, s_stock_quicksave): 134 functions x 300 rounds (the empty
ones, the states' initializes and finalizes that only show / hide panes and set the object's
flags, the two disposes, the small helpers and flag accessors) over a scratch object whose words
are small numbers or pointers into the scratch - the low 128 KB compared and put back too:
**40,200 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage and world-map scenes' REL parts, the world select, the world-map camera and menus (scenes-b)
dScStage_c's and dScWMap_c's REL parts, dWorldSelect_c, dWorldSelectGuide_c, dWorldCamera_c and
dCourseSelectManager_c (d_basesNP, 0x80923C20-0x80932F6F) are native: 390 functions in
gm_scenes_b.c, structured, their 48 states named from the StateIDs; 142 moved out of the
transliteration (wm-coverage's RT_TEST_WORLD / RT_TEST_PLAYERS with them). `RT_TEST_WMMENU=<frames>`
walks the world map's menus and the world select. Strict A/B identical on quicksave / 1-1 / no
input / goal and with the tests.

## DECOMP.md row (draft)

| scenes-b | gm_scenes_b.c: STAGE, WORLD_MAP (REL parts), WORLD_SELECT, WORLD_SELECT_GUIDE, WORLD_CAMERA, COURSE_SELECT_MANAGER (390 functions) | strict A/B identical (4 inputs + RT_TEST_WMMENU, + RT_TEST_WORLD=2), register verify, count reach, self-test scenesb |

## Open items

1. 77 functions are named by address only ("not read further"): mostly the world-map camera's
   movement and the stage's / map's loading steps. Their behaviour is covered by the strict A/Bs
   where reached; their names are left to a later pass.
2. Unreached (76 with the self-test): the camera's paths for map moves the inputs never make, the world select
   past its first states (it loads rarely), the world map's later worlds' and World 9's paths, the
   dStateMgr_c forwarders the game never calls, the deleting destructors and the static destroys.
3. The classes' own fields stay numeric.
4. ab_inputs/README.md could list RT_TEST_WMMENU (docs, left to the coordinator).
