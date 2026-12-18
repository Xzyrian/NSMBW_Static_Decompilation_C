# HANDOFF: stage 6, menu-multi (the multiplayer course select, the players' screen, the Super Guide's questions)

Branch `stage6/menu-multi`, from `stage6/menu-mode-model` (b36a064, which is from
`stage6/menu-windows`, from main_working 0711f0d - still the latest at the push): it carries both
earlier rows; merge them first, or this one alone brings all three.

## Extents

d_basesNP, linked **0x80798960-0x807A3F8F**, four units (one profile each), all in the new
**runtime/gm_menu_multi.c** (281 functions):

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80798960-0x8079D57F | MULTI_COURSE_SELECT (701) | dMultiCourseSelect_c (0x80949BE0) | 1316 | 18 | 101 |
| 0x8079D580-0x8079F66F | MULTI_COURSE_SELECT_CONTENTS (739) | dMultiCourseSelectContents_c (0x8094ACE0) | 692 | 7 | 59 |
| 0x8079F670-0x807A2D2F | NUMBER_OF_PEOPLE_CHANGE (694) | dNumberOfPeopleChange_c (0x8094B660) | 1808 | 11 | 65 |
| 0x807A2D30-0x807A3F8F | OTEHON_CLEAR (717) | dOtehonClear_c (0x8094BC18) | 188 | 8 | 56 |

**Boundary note:** ASSIGNMENTS gives the row as its three profiles (0x80798960-0x8079F670, the
last one's build); NUMBER_OF_PEOPLE_CHANGE's unit and OTEHON_CLEAR's (no other row names it) run
on to menu-result's first build, POINT_RESULT_DATE_FILE at 0x807A3F90 - so the row ends at
0x807A3F8F and the next starts exactly there.

The course select is the multiplayer modes' (free mode / coin battle): its scene
(MULTI_PLAY_COURSE_SELECT, scenes-a, 0x8091A4F0) creates it with twenty course cards (+ 732 ..)
and a yes / no window, and loads the cards' pictures (Layout/textures/MultiCorseSelectTexture);
the select loads the cards' layout and shares it (as menu-mode-model's manager does).
dNumberOfPeopleChange_c is the players' join screen; dOtehonClear_c (no layout) is probably the
world map's questions after a Super Guide ("otehon") play - the world map scene creates it. Each
has a state machine whose StateIDs the units' static inits register (44 states, named from the
StateID names). OTEHON_CLEAR's unit destroys a static dWmLib::ForceInCourseList_t array at exit.

**Left where they are (26 of the range's 307):** the StateID template copies (20,
gm_state_ids.c's generated entries) and **six of the players' screen's functions rt_gamesetup.c
overrides** (its `hle_` calling `orig_`: the user's menu flow - fn_2_32A00, fn_2_33A30,
fn_2_33D60 / fn_2_33DA0 (NowEntrantRecruit's initialize / execute), fn_2_343F0, fn_2_345C0
(ButtonDecision's execute)). **Functions moved:** 25 from gm_bs_bases.c; 256 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 25 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 25 old lines removed; a section at the end, "track B (stage 6):
  MULTI_COURSE_SELECT, MULTI_COURSE_SELECT_CONTENTS, NUMBER_OF_PEOPLE_CHANGE, OTEHON_CLEAR -
  d_basesNP, linked 0x80798960-0x807A3F8F", with the 281 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_menu_multi.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Nothing else shared changed (the tests live in gm_menu_multi.c; rt_gamesetup.c untouched).

## How it was made

As the other menu rows (the generic menu scripts): converted, the frame locals kept (the
detector's functions checked, the float restores included), restructured (no gotos), named (10
comments say "probably"; 9 empty functions no StateID or vtable refers to are
`<p>_noop_<address>`). Addresses are #defines; the structural fields too (the layouts, the state
machines); most class-specific fields stay numeric (open item 3).

## Directed tests

- `RT_TEST_MULTI=<frames>` (in gm_menu_multi.c, the four classes' preExecute wrappers; inert
  without it). No input reaches the multiplayer course select, and the players' screen and the
  Super Guide's questions only wait in their first states. The players' screen lives from the
  title on; with the variable it queues the cards' picture archive at its first frame and waits
  for it (QueueArcLoad, EnsureAllArcsAreLoaded - as the scene does), and 300 frames on creates a
  course select as its child as the scene does it (fBase_c::createChild) - with **two cards, not
  twenty** (the select's twenty slots share them: the layout heap outside that scene has no room
  for twenty). Then each of these objects, and the players' screen and the Super Guide's questions
  themselves, every <frames> frames goes to the next of its states through its state machine's
  changeState; the created ones are shown once loaded and the questions switched on (+ 180 /
  + 181); never to NextSceneWait, StoryModeCourseSelectExitWait or SceneChangeWait (they hand over
  to a scene change). Its strict A/B leaves the four preExecutes (the hook's wrappers) out of the
  `orig:` list.
- `RT_GM_SELFTEST=multi`: below.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 281>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 28,410 | 0 |
| s_stock_1-1 (300 s) | 15,521 | 0 |
| d_no_input (300 s) | 17,111 | 0 |
| the goal recipe (420 s) | 21,288 | 0 |
| s_stock_1-1, `RT_TEST_MULTI=20` (420 s; the list without the four preExecutes) | 28,835 | 0 |
| s_stock_quicksave, `RT_TEST_MULTI=60` (480 s; the same list) | 36,319 | 0 |

(The fields compared are those both runs reached: the PowerPC run is slower, so in a fixed time
it walks fewer states - 1,379 against the native run's 1,464 on s_stock_1-1.)

**Reach** (`RT_GM_VERIFY=count:<all 281>` on s_stock_quicksave, s_stock_1-1, d_no_input, the goal
recipe and s_stock_1-1 / s_stock_quicksave with `RT_TEST_MULTI=20`): **209 of the 281** run - the
course select 77 / 101, its cards 42 / 59, the players' screen 50 / 65, the Super Guide's questions
40 / 56; with the self-test, **225**. Without the test the inputs reach 61 (the players' screen's
waiting states, the questions' create).

**Register verify** (`RT_GM_VERIFY=<231: the 281 without the constructors, destructors, creates,
builds, static inits, the static destroy, doDeletes, the layouts' setup, the draws - each
registers the layout in the draw list - and the effects' users (the cards' effect and
ClearAnimeEndWait)> RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (480 s) | 40 | 442,681 | 6 |
| the goal recipe (420 s) | 40 | 401,864 | 6 |
| d_no_input | - (only the static inits and the players' screen's create, not in the list) | - | - |
| s_stock_1-1, `RT_TEST_MULTI=20` (600 s; 204: also without the four preExecutes and the 23 executeStates that wait for an animation, an exit or a window) | 120 | 29,207 | 21 |

The differences are second-run artifacts. Without the test they are all the players' screen's
(it runs from the title on): a full tally of the quicksave run (the log cap lifted in a scratch
build, not committed: 40,305 differences in 452,653 calls) has poll counts (9,675 - its execute,
its state machine and InitialSetup run its layout's animations, which the first run advanced) and
volatile registers the animation code leaves (ps1_15 30,605 - the animation frame -, r5 17 in
np_placePlayers, f12 6, r3 1 in np_dispPlayers - a virtual's result it leaves -, cr 1). With the
test (205 differences): poll counts (90: the executes, the state machines, the cards' message
writes - they find the first run's text in the boxes), volatile registers (ps1_15 34, r5 54, r7
10, f12 7, r6 1 in mcs_colours - the first run did the colour tables' one-time set-up, so the
second skips it -, r3 8 the states' callees leave, cr 1). **No memory difference.**

**Self-test** (`RT_GM_SELFTEST=multi`, s_stock_1-1): 77 functions x 300 rounds (the empty ones,
the states' initializes and finalizes that only show / hide panes and set the object's flags, the
four disposes, the course select's world choice and entry list, the rodata lookups, mcc_showName,
mcs_panePos) over a scratch object whose words are small numbers or pointers into the scratch -
the low 128 KB compared and put back too (a small number used as a pointer lands there):
**23,100 calls, 0 different**. Left out: what writes the remote and player managers
(np_storeEntries, np_storeChoices, the InitialSetup finalize) and the StoryModeCourseSelectExitWait
initialize (it writes through its players' card pointers: with random contents it reaches outside
the scratch).

## CHANGELOG entry (draft)

### Stage 6: the multiplayer course select, the players' screen and the Super Guide's questions (menu-multi)
dMultiCourseSelect_c, dMultiCourseSelectContents_c, dNumberOfPeopleChange_c and dOtehonClear_c
(d_basesNP, 0x80798960-0x807A3F8F) are native: 281 functions in gm_menu_multi.c, structured, their
44 states named from the StateIDs; 25 moved out of the transliteration; the six players'-screen
functions rt_gamesetup.c overrides stay its. `RT_TEST_MULTI=<frames>` creates a course select and
walks the four classes' states. Strict A/B identical on quicksave / 1-1 / no input / goal and with
the test.

## DECOMP.md row (draft)

| menu-multi | gm_menu_multi.c: MULTI_COURSE_SELECT, MULTI_COURSE_SELECT_CONTENTS, NUMBER_OF_PEOPLE_CHANGE, OTEHON_CLEAR (281 functions) | strict A/B identical (4 inputs + RT_TEST_MULTI x 2), register verify, count reach, self-test multi |

## Open items

1. Unreached (56 with the self-test): the states the walk leaves out (the scene changes), the
   course select's paths with a real mode and save (the coin battle's ranking entries, the world
   pages past the first), the dStateMgr_c forwarders the game never calls, the deleting
   destructors and the static destroy at exit. A recorded input into the multiplayer menus (free
   mode / coin battle) would check the course select in place, with its twenty cards.
2. The six rt_gamesetup.c overrides are the user's menu flow, not decompilation (as ASSIGNMENTS
   says): they still call the PowerPC versions (`orig_`).
3. Class-specific fields beyond the layouts / state machines stay numeric (the course select's
   + 732 cards, + 1280 world, + 1284 worlds, + 1088 .. entries; the players' screen's + 1680 ..
   entries, + 1732 players; the questions' + 180 / + 181 ...).
4. ab_inputs/README.md could list RT_TEST_MULTI (docs, left to the coordinator).
