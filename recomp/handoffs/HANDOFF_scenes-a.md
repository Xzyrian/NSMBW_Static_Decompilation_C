# HANDOFF: stage 6, scenes-a (the title, course-in, results, game over, movie and other scenes)

Branch `stage6/scenes-a`, from `stage6/menu-select-stock` (fc917b6, which carries the five menu
rows, from main_working 0711f0d - still the latest at the push): merge those first, or this one
alone brings all six.

## Extents

d_basesNP, linked **0x809160F0-0x80923C1F**, eleven units (one profile each), all in the new
**runtime/gm_scenes_a.c** (488 functions):

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x809160F0-0x8091796F | OTASUKE_INFO (709) | dOtasukeInfo_c (0x8098ACF0) | 624 | 8 | 58 |
| 0x80917970-0x8091A2FF | GAME_SETUP (10) | dScGameSetup_c (0x8098B1D0) | 528 | 11 | 84 |
| 0x8091A300-0x8091BA5F | MULTI_PLAY_COURSE_SELECT (11) | dScMulti_c (0x8098B760) | 476 | 4 | 56 |
| 0x8091BA60-0x8091CB7F | RESULT (711) | dScResult_c (0x8098BAC0) | 472 | 2 | 47 |
| 0x8091CB80-0x8091EB6F | WORLD_9_DEMO (4) | dScWorld9DeMo_c (0x8098BDA8) | 472 | 10 | 78 |
| 0x8091EB70-0x8091EC1F | AUTO_SELECT (1) | dScAutoSelect_c (dScene_c's) | 116 | - | 2 |
| 0x8091EC20-0x8092106F | CRSIN (7) | dScCrsin_c (0x8098C548) | 968 | 10 | 66 |
| 0x80921070-0x8092206F | GAMEOVER (9) | dScGameOver_c (0x8098C9E0) | 204 | 6 | 56 |
| 0x80922070-0x8092397F | MOVIE (8) | dScMovie_c (0x8098D320) | 420 | - | 31 |
| 0x80923980-0x80923B6F | RESTART_CRSIN (6) | dScRestartCrsin_c (0x8098D408) | 116 | - | 8 |
| 0x80923B70-0x80923C1F | SELECT (2) | dScSelect_c (dScene_c's) | 116 | - | 2 |

**Boundary note:** ASSIGNMENTS gives the row as 0x809160F0-0x80923B70 (SELECT's build); SELECT is
in the row's list and its unit runs to STAGE's build (scenes-b's first, 0x80923C20) - so the row
ends at 0x80923C1F and scenes-b starts exactly there.

The scenes are dScene_c's (their create runs a FunctionChain of phases - the light, the 3D scene,
the cameras, the archives, the sounds, the children - and their draw is set as the draw hook,
0x8042A058); OTASUKE_INFO is a layout class (the Super Guide's notice in a course). Seven of them
have state machines whose StateIDs the units' static inits register (51 states, named from the
StateID names). The class names are the StateID names'; AUTO_SELECT, MOVIE, RESTART_CRSIN and
SELECT have none - named from their profiles (AUTO_SELECT and SELECT are only a build and a
destructor around dScene_c).

**Left where they are (39 of the range's 527):** the StateID template copies (35, gm_state_ids.c's
generated entries) and **four of GAME_SETUP's functions rt_gamesetup.c overrides** (its `hle_`
calling `orig_`: the user's menu flow - executeState_FileSelect fn_2_1AAFE0, executeState_FadeOut
fn_2_1AB1B0, executeState_FadeIn fn_2_1AB280, executeState_ConnectionCheck fn_2_1AB570).
**Functions moved:** 144 from gm_bs_bases.c (four of them, GameSetupDrawFunc, GameSetup::LoadScene,
LoadBlmap, LoadBlight, symbol-named); 344 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 144 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 144 old lines removed; a section at the end, "track B (stage 6):
  OTASUKE_INFO, GAME_SETUP, MULTI_PLAY_COURSE_SELECT, RESULT, WORLD_9_DEMO, AUTO_SELECT, CRSIN,
  GAMEOVER, MOVIE, RESTART_CRSIN, SELECT - d_basesNP, linked 0x809160F0-0x80923C1F", with the 488
  names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_scenes_a.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Nothing else shared changed (the tests live in gm_scenes_a.c; rt_gamesetup.c untouched).

## How it was made

As the menu rows (the generic menu scripts, which take the scenes as they are): converted, the
frame locals kept (the detector's functions checked, the float restores included), restructured
(no gotos), named - the scenes' recurring phase functions by their pattern (`<p>_loadLight`,
`<p>_makeScene`, `<p>_setupCamera`, `<p>_queueArcs`, `<p>_arcsLoaded`, `<p>_loadSound`,
`<p>_createChildren`, `<p>_childrenReady`, `<p>_setDraw` / `<p>_clearDraw`, `<p>_drawScene` ...),
the rest by use (11 comments say "probably"; 13 empty functions no StateID or vtable refers to
are `<p>_noop_<address>`). Addresses are #defines; the structural fields too (the state machines,
CRSIN's and the notice's layouts); the scenes' own fields stay numeric (open item 3).

## Directed tests

- `RT_TEST_SCENE=<profile>[,<at>[,<param>]]` (in gm_scenes_a.c, the title scene's execute
  wrapper; inert without it). The stock inputs go from the title (GAME_SETUP) to the courses
  (CRSIN, STAGE) and never reach the results, World 9's demo, the game over or the movie scenes.
  With the variable, once, at the title scene's <at>th execute (600; 200 here - the quicksave's
  title lasts about 470), the game is sent to scene <profile> (DoSceneChange(profile, param, 1) -
  dScene_c::setNextScene, as the scenes do it; rt_lyt.c logs it). Run here: RESULT (711),
  WORLD_9_DEMO (4), GAMEOVER (9), MOVIE (8). MULTI_PLAY_COURSE_SELECT (11) is left out: entered
  so, without a mode, its course cards look for a picture that is not in the archive
  ("MultiCorseSelectTexture/SMNE01") and the game panics in TPL.c (open item 1). Its strict A/B
  leaves the title's execute (the hook's wrapper) out of the `orig:` list.
- `RT_GM_SELFTEST=scenes`: below.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 488>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 27,102 | 0 |
| s_stock_1-1 (300 s) | 16,456 | 0 |
| d_no_input (300 s) | 17,654 | 0 |
| the goal recipe (420 s) | 23,802 | 0 |
| s_stock_quicksave, `RT_TEST_SCENE=711,200` (RESULT; 300 s; the list without the title's execute) | 22,391 | 0 |
| s_stock_quicksave, `RT_TEST_SCENE=4,200` (WORLD_9_DEMO; the same) | 18,053 | 0 |
| s_stock_quicksave, `RT_TEST_SCENE=9,200` (GAMEOVER; the same) | 17,156 | 0 |
| s_stock_quicksave, `RT_TEST_SCENE=8,200` (MOVIE; the same) | 19,427 | 0 |

**Reach** (`RT_GM_VERIFY=count:<all 488>` on s_stock_quicksave, s_stock_1-1, d_no_input, the goal
recipe and s_stock_quicksave with `RT_TEST_SCENE` = 711, 4, 9, 8): **268 of the 488** run - the
notice 11 / 58, the title 55 / 84, the multiplayer course select's scene 1 / 56, the results' 31 /
47, World 9's demo 49 / 78, AUTO_SELECT 0 / 2, the course-in 54 / 66, the game over 35 / 56, the
movie 24 / 31, the restart 8 / 8, SELECT 0 / 2; with the self-test, **320**. Without the test the inputs reach
156 (the title, the course-in, the restart, the movie in d_no_input's demo).

**Register verify** (`RT_GM_VERIFY=<224: the 488 without the constructors, destructors, creates,
builds, static inits, doDeletes, the layouts' setup, the draws and the draw hooks' set-up; every
phase that loads, queues, frees, makes or creates (the light, the 3D scene, the cameras, the
archives, the sounds, the children, the stage's heap); the scenes' preExecutes (they step the
create phases), the restart's preExecute and execute (they start the game), every loaded / ready
check, and all of CRSIN - a loader scene whose every state waits for or starts a load. A second
run of any of those loads, creates or starts twice, or finds the first run's load done: the
first attempts stuck the course-in or sent the game to the demo> RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (420 s) | 29 | 9,007 | 2 |
| the goal recipe (420 s) | 29 | 38,000 | 2 |
| s_stock_quicksave, `RT_TEST_SCENE=4,200` (400 s; 200: also without the title's execute and the executeStates that wait) | 47 | 12,745 | 6 |
| s_stock_quicksave, `RT_TEST_SCENE=9,200` (the same) | 34 | 9,086 | 2 |
| s_stock_quicksave, `RT_TEST_SCENE=711,200` (the same) | 30 | 206,012 | 1 |
| s_stock_quicksave, `RT_TEST_SCENE=8,200` (the same) | 20 | 1,896 | 1 |

Every difference (14 in all, the log cap lifted on the test runs - a scratch build, not committed)
is a second-run artifact of a sound or a wait the first run already went through: the title's
VoiceEndWait (0 polls against 22: the first run's voice has ended) and its state machine's
finalize, the title's state initialize leaving r3 (a callee's result: the voice already started),
the game over's state execute (0 polls against 6,675: the first run's wait is over), and condition
registers the state machines' callees leave (cr, World 9's and the title's). No memory
difference. Before the loaders were left out, the second runs found the first runs' loads done
(polls in the tens of thousands against hundreds), started the game twice and stuck the
course-in - hence the list.

**Self-test** (`RT_GM_SELFTEST=scenes`, s_stock_quicksave): 111 functions x 300 rounds (the empty
ones, the states' initializes and finalizes that only set the scene's flags and counters, the seven
disposes, the children-loaded checks, the draws that only test a flag) over a scratch object
whose words are small numbers or pointers into the scratch - the low 128 KB compared and put back
too: **33,300 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the title, course-in, results, World 9 demo, game over and movie scenes (scenes-a)
dOtasukeInfo_c, dScGameSetup_c, dScMulti_c, dScResult_c, dScWorld9DeMo_c, dScAutoSelect_c,
dScCrsin_c, dScGameOver_c, dScMovie_c, dScRestartCrsin_c and dScSelect_c (d_basesNP,
0x809160F0-0x80923C1F) are native: 488 functions in gm_scenes_a.c, structured, their 51 states
named from the StateIDs; 144 moved out of the transliteration; the four GAME_SETUP functions
rt_gamesetup.c overrides stay its. `RT_TEST_SCENE=<profile>[,<at>[,<param>]]` sends the title to
any scene. Strict A/B identical on quicksave / 1-1 / no input / goal and with the test on four
scenes.

## DECOMP.md row (draft)

| scenes-a | gm_scenes_a.c: OTASUKE_INFO, GAME_SETUP, MULTI_PLAY_COURSE_SELECT, RESULT, WORLD_9_DEMO, AUTO_SELECT, CRSIN, GAMEOVER, MOVIE, RESTART_CRSIN, SELECT (488 functions) | strict A/B identical (4 inputs + RT_TEST_SCENE x 4), register verify, count reach, self-test scenes |

## Open items

1. MULTI_PLAY_COURSE_SELECT's scene: entered from the title without a mode it panics (TPL.c, a
   missing card picture) - its 55 other functions are reached only as far as that (a count run:
   33); a recorded input through the multiplayer menu to the course select would check it.
2. Unreached (168 with the self-test): the multiplayer course select (1), the Super Guide's
   notice (it shows after eight deaths in a course), World 9's save states, AUTO_SELECT and SELECT
   (never entered), the dStateMgr_c forwarders the game never calls, the deleting destructors.
3. The scenes' own fields stay numeric (the children's pointers + 184 .., the title's + 208 ..,
   CRSIN's ...).
4. ab_inputs/README.md could list RT_TEST_SCENE (docs, left to the coordinator).
