# HANDOFF: stage 6, menu-mode-model (the mode select and the hint movies' menu)

Branch `stage6/menu-mode-model`, from `stage6/menu-windows` (c48bd7b, itself from main_working
0711f0d; still the latest at the push) - so it carries menu-windows too: merge that first, or
this one alone brings both.

## Extents

d_basesNP, linked **0x80790490-0x8079895F**, six units (one profile each), all in the new
**runtime/gm_menu_mode_model.c** (299 functions):

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80790490-0x8079172F | MODE_SELECT (723) | dModeSelect_c (0x80947808) | 628 | 6 | 48 |
| 0x80791730-0x80792B3F | MODEL_PLAY_ARROW (732) | dModelPlayArrow_c (0x80947CC0) | 608 | 6 | 48 |
| 0x80792B40-0x80793E9F | MODEL_PLAY_BASE (730) | dModelPlayBase_c (0x809482E0) | 652 | 6 | 50 |
| 0x80793EA0-0x80794FCF | MODEL_PLAY_DATE (731) | dModelPlayDate_c (0x809488F0) | 672 | 2 | 39 |
| 0x80794FD0-0x807952CF | MODEL_PLAY_GUIDE (733) | dModelPlayGuide_c (0x80948B80) | 528 | - | 9 |
| 0x807952D0-0x8079895F | MODEL_PLAY_MANAGER (729) | dModelPlayManager_c (0x80948C78) | 2752 | 19 | 105 |

**Boundary note:** ASSIGNMENTS gives the row as MODE_SELECT, MODEL_PLAY_DATE, MODEL_PLAY_GUIDE
(0x80790490-0x80794FD0); by the rule (stop at the first unit whose profile is the next row's)
it also takes MODEL_PLAY_ARROW and MODEL_PLAY_BASE (inside that range) and MODEL_PLAY_MANAGER
(after it, before menu-multi's MULTI_COURSE_SELECT, build 0x80798960) - no other row names them.
The next row starts exactly at MULTI_COURSE_SELECT.

The model play classes are the hint movies' menu: dScWMap_c creates the manager with its base,
ten dates (one per movie), an arrow, a yes / no window and the guide (gm_bs_bases.c, the world
map scene's create, 0x80924800 ..) and fills the manager's pointers; the manager loads
Layout/modelPlayDate/modelPlayDate.arc for the dates and starts a movie with
dScStage_c::setNextScene. Each class is a dBase_c with an m2d::EmbedLayout_c (the manager has
none); all but the guide have a state machine whose StateIDs the units' static inits register
(39 states, named from the StateID names), each unit with its copies of the state templates. The
manager's unit destroys a static dWmLib::ForceInCourseList_t array at exit (as menu-file's game
over). **dModeSelect_c's layout (Layout/modeSelect/modeSelect.arc) is not on the disc**: nothing
can show it (open item 1).

**Left where they are (25 of the range's 324):** the StateID template copies (gm_state_ids.c's
generated entries). **Functions moved:** 31 from gm_bs_bases.c; 268 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 31 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 31 old lines removed; a section at the end, "track B (stage 6):
  MODE_SELECT, MODEL_PLAY_ARROW, MODEL_PLAY_BASE, MODEL_PLAY_DATE, MODEL_PLAY_GUIDE,
  MODEL_PLAY_MANAGER - d_basesNP, linked 0x80790490-0x8079895F", with the 299 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_menu_mode_model.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Nothing else shared changed (the tests live in gm_menu_mode_model.c).

## How it was made

As menu-windows' (the generic menu scripts): converted, the frame locals kept (the detector's
functions checked, the float restores included), restructured (no gotos). One jump table (in
pm_finalizeState_FadeInEndWait, 0x807960C0: each of the 70 movies' unlock condition, a 16-way
`bctr` on its kind) the
restructurer could not take: written by hand as a C `switch` on the index, the table load and
`ctr` kept (register-exact). Named (2 comments say "probably"; 16 empty functions no StateID or
vtable refers to are `<p>_noop_<address>`). Addresses are #defines; the structural fields too
(the layouts, the state machines); most class-specific fields stay numeric (open item 3).

## Directed tests

- `RT_TEST_MODEMODEL=<frames>[,<at>]` (in gm_menu_mode_model.c, the state classes' preExecute
  wrappers; inert without it). No input reaches the mode select or the hint movies (the world
  map's movie house). An arrow (MODEL_PLAY_ARROW) lives from the title on; with the variable, once,
  <at> (300) frames after the first arrow's first, the set is created as that arrow's children
  as dScWMap_c does it (fBase_c::createChild: the manager, its base, dates, an arrow and a yes / no
  window in its pointers; the guide; a mode select) - with **two dates, not ten** (the manager's
  ten slots share them: the layout heap outside the world map has no room for ten; with ten the
  eleventh layout's animation allocation fails). Then each object of the set whose layout is
  loaded is shown and every <frames> frames goes to the next of its states through its state
  machine's changeState - the manager once its create is done, and never to ModelPlayStartSetup
  (it starts the movie: a scene change). The set lives until the next scene change (about 15
  walks each at 20). Its strict A/B leaves the five preExecutes (the hook's wrappers) out of the
  `orig:` list.
- `RT_GM_SELFTEST=modemodel`: below.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 299>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 26,237 | 0 |
| s_stock_1-1 (300 s) | 17,353 | 0 |
| d_no_input (300 s) | 17,853 | 0 |
| the goal recipe (420 s) | 22,469 | 0 |
| s_stock_1-1, `RT_TEST_MODEMODEL=20` (420 s; the list without the five preExecutes) | 26,150 | 0 |
| s_stock_quicksave, `RT_TEST_MODEMODEL=60` (480 s; the same list) | 31,298 | 0 |

Both test runs walk the same in the native and the PowerPC run (s_stock_1-1: 75 walks).

**Reach** (`RT_GM_VERIFY=count:<all 299>` on s_stock_quicksave, s_stock_1-1, d_no_input, the goal
recipe and s_stock_1-1 / s_stock_quicksave with `RT_TEST_MODEMODEL`): **195 of the 299** run -
the mode select 7 / 48, the arrow 36 / 48, the base 38 / 50, the dates 27 / 39, the guide 9 / 9,
the manager 78 / 105; with the self-test, **219**. Without the test the inputs reach 14 (the
static inits and an arrow's create, layout and idle state).

**Register verify** (`RT_GM_VERIFY=<225: the 299 without the constructors, destructors, creates,
builds, static inits, the static destroy, doDeletes, the layouts' setup, the draws - each
registers the layout in the draw list - and the effects' users (the base's coin-vanish effect
and CollectionCoinCount, the dates' two effects, their animation setter and AnimeEndWait)>
RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (600 s) | 2 (an arrow's execute and its idle state) | 44,739 | 0 |
| the goal recipe (420 s) | 2 | 8,326 | 0 |
| d_no_input | - (it reaches only the static inits and an arrow's create, not in the list) | - | - |
| s_stock_1-1, `RT_TEST_MODEMODEL=20` (600 s; 201: also without the six preExecutes and the 19 executeStates that wait for an animation or the fader) | 124 | 4,013,433 | 27 |

The differences are second-run artifacts of the layouts' animations, as in menu-windows: the
first (PowerPC) run advances the animation objects (outside the compared object), so the second
run finds them further on. A full tally of that run (the log cap lifted in a scratch build, not
committed: 29,083 differences) has only: poll counts (2,460 - in the executes, which run the
animations, the state machines' calls and the states that start them; 7 in pd_setTexts, whose
text writes find the first run's text in the boxes), and volatile registers the animation code
leaves (ps1_1 26,469 - the arrow's animation frame -, f12 133, f2 2, r7 11, r8 3, r5 5). **No
memory difference.** The run's second copy with the normal build: 4,100,565 calls, the same 27
functions.

**Self-test** (`RT_GM_SELFTEST=modemodel`, s_stock_1-1): 73 functions x 300 rounds (the empty
ones, the states' initializes and finalizes that only show / hide panes and set the object's
flags, the five disposes, ms_slidePane, pm_chosenIndex, pm_moveChoice, pm_closeChosen) over a
scratch object whose words are small numbers or pointers into the scratch: **21,900 calls, 0
different**.

## CHANGELOG entry (draft)

### Stage 6: the mode select and the hint movies' menu (menu-mode-model)
dModeSelect_c and the model play classes - dModelPlayManager_c, dModelPlayBase_c,
dModelPlayDate_c, dModelPlayArrow_c, dModelPlayGuide_c (d_basesNP, 0x80790490-0x8079895F) - are
native: 299 functions in gm_menu_mode_model.c, structured (the manager's jump table as a switch),
their 39 states named from the StateIDs; 31 moved out of the transliteration.
`RT_TEST_MODEMODEL=<frames>[,<at>]` creates the hint movies' menu and walks its states. Strict
A/B identical on quicksave / 1-1 / no input / goal and with the test.

## DECOMP.md row (draft)

| menu-mode-model | gm_menu_mode_model.c: MODE_SELECT, MODEL_PLAY_ARROW, MODEL_PLAY_BASE, MODEL_PLAY_DATE, MODEL_PLAY_GUIDE, MODEL_PLAY_MANAGER (299 functions) | strict A/B identical (4 inputs + RT_TEST_MODEMODEL x 2), register verify, count reach, self-test modemodel |

## Open items

1. dModeSelect_c is unreachable: its layout archive is not on the disc, so its create never
   completes (the build, constructor, create and static init run; the self-test covers its pure
   functions). Probably a leftover of the multiplayer menus.
2. Unreached (80 with the self-test): the mode select (1); the manager's paths that need a real
   save's star coins and unlocked movies (the coin payout, the confirmation's "yes"); the
   dStateMgr_c forwarders the game never calls; the deleting destructors and the static destroy at
   exit. The walk never goes to ModelPlayStartSetup, though the manager reaches it once on its own
   in the test. A recorded input into the movie house (a save with star coins) would check the
   menu in place, with its ten dates.
3. Class-specific fields beyond the layouts / state machines stay numeric (the manager's + 176 ..
   + 224 children, + 468 .. the movies' entries (32 bytes each), + 2684 ready, + 2696 page, + 2704
   choice, + 2732 coins ...).
4. ab_inputs/README.md could list RT_TEST_MODEMODEL (docs, left to the coordinator).
