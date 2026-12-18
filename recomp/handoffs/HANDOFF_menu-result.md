# HANDOFF: stage 6, menu-result (the multiplayer results)

Branch `stage6/menu-result`, from `stage6/menu-multi` (fdb9e3d, itself from menu-mode-model and
menu-windows, from main_working 0711f0d - still the latest at the push): it carries the three
earlier rows; merge them first, or this one alone brings all four.

## Extents

d_basesNP, linked **0x807A3F90-0x807ABE1F**, three units (one profile each), all in the new
**runtime/gm_menu_result.c** (242 functions):

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807A3F90-0x807A77AF | POINT_RESULT_DATE_FILE (713) | dPointResultDateFile_c (0x8094CB00) | 2272 | 16 | 93 |
| 0x807A77B0-0x807A89FF | POINT_RESULT_DATE_FILE_FREE (714) | dPointResultDateFileFree_c (0x8094D5F0) | 836 | 4 | 45 |
| 0x807A8A00-0x807ABE1F | POINT_RESULT_MULTI (712) | dPointResultMulti_c (0x8094DC10) | 2392 | 20 | 104 |

**Boundary note:** ASSIGNMENTS gives 0x807A3F90-0x807A8A00 (POINT_RESULT_MULTI's build);
POINT_RESULT_MULTI's unit runs on to menu-select-stock's first build, SELECT_PLAYER at
0x807ABE20 - so the row ends at 0x807ABE1F and the next starts exactly there.

The RESULT scene (scenes-a, 0x8091BBF0) creates the results screen and, by the mode (0x8042A080
& 0x20), the card or the free mode's card, and gives the screen both (+ 580 / + 584). Each class
is a dBase_c with an m2d::EmbedLayout_c (each loads its own archive) and a state machine whose
StateIDs the units' static inits register (40 states, named from the StateID names - "OnSatge"
is the game's). The readings of the cards' fields are "probably" more often than in the other
rows (17 comments): the counting and ranking code is long and only partly walked.

**Left where they are (15 of the range's 257):** the StateID template copies (gm_state_ids.c's
generated entries). **Functions moved:** 3 from gm_bs_bases.c; 239 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 3 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 3 old lines removed; a section at the end, "track B (stage 6):
  POINT_RESULT_DATE_FILE, POINT_RESULT_DATE_FILE_FREE, POINT_RESULT_MULTI - d_basesNP, linked
  0x807A3F90-0x807ABE1F", with the 242 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_menu_result.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.
- **runtime/gm_menu_multi.c** (menu-multi's file): the players' screen's preExecute wrapper also
  calls `mr_test_host` (gm_menu_result.c's test host - inert without its variables), and its
  test comments re-wrapped (no code change).

## How it was made

As the other menu rows (the generic menu scripts): converted, the frame locals kept (the
detector's functions checked, the float restores included), restructured (no gotos), named (17
comments say "probably"; 8 empty functions no StateID or vtable refers to are
`<p>_noop_<address>`). Addresses are #defines; the structural fields too (the layouts, the state
machines); most class-specific fields stay numeric (open item 2).

## Directed tests

- `RT_TEST_RESULT=<frames>[,<at>]` (in gm_menu_result.c; inert without it). No input reaches the
  results. None of the three classes lives in the stock inputs, so the host is the players'
  screen (gm_menu_multi.c's dNumberOfPeopleChange_c, alive from the title on): once, at the
  screens' <at>th frame (30), the results screen, a card and a free-mode card are created as its
  children (fBase_c::createChild; the screen's + 580 / + 584 set as the scene sets them). Then in
  the classes' preExecute wrappers each, once loaded, is shown and every <frames> frames goes to
  the next of its states - **each state once** - through its state machine's changeState; never to
  PlayPointCalc, PlayCountSave or SaveError (they write the save's counts and the nand). The set
  lives in the title only: a later scene's layout heap has no room for it (the layout allocator
  fails), and the title ends about 300 frames after it is made - so <frames> is kept small (10 /
  20). Walking a state twice (a second Initial) or PlayPointCalc ends in an OSPanic in TPL.c (an
  invalid texture palette), hence once each and PlayPointCalc left out (open item 1). Its strict
  A/B leaves the three preExecutes (the hook's wrappers) out of the `orig:` list.
- `RT_GM_SELFTEST=result`: below (run from the same host).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 242>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 27,989 | 0 |
| s_stock_1-1 (300 s) | 16,861 | 0 |
| d_no_input (300 s) | 17,900 | 0 |
| the goal recipe (420 s) | 22,715 | 0 |
| s_stock_1-1, `RT_TEST_RESULT=20` (420 s; the list without the three preExecutes) | 22,596 | 0 |
| s_stock_quicksave, `RT_TEST_RESULT=10` (480 s; the same list) | 26,529 | 0 |

Both test runs walk the same in the native and the PowerPC run (s_stock_1-1: the card's 16
states, the free card's 4, the screen's 17).

**Reach** (`RT_GM_VERIFY=count:<all 242>` on s_stock_quicksave, s_stock_1-1, d_no_input, the goal
recipe and s_stock_1-1 / s_stock_quicksave with `RT_TEST_RESULT`): **183 of the 242** run - the
card 77 / 93, the free card 33 / 45, the results screen 73 / 104; with the self-test, **195**.
Without the test the inputs reach 3 (the static inits).

**Register verify** (`RT_GM_VERIFY=<201: the 242 without the constructors, destructors, creates,
builds, static inits, doDeletes, the layouts' setup, the draws - each registers the layout in the
draw list - and the effects' users (the card's execute, its effect functions and
RankOnStageAnimeEndWait)> RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (600 s), the goal recipe (420 s) | 0 (only the static inits, not in the list) | - | - |
| s_stock_1-1, `RT_TEST_RESULT=20` (600 s; 176: also without the three preExecutes and the 23 executeStates that wait for an animation, an on-stage or a start) | 129 | 17,039 | 13 |

The differences (a full tally in a scratch build with the log cap lifted, not committed: 123) are
second-run artifacts of the layouts' animations and the sounds: poll counts (96 - the screen's
execute, the state machines, the states that start animations, the count's sound start) and
volatile registers the callees leave (f0 17, r5 5, r7 3, r8 2). **No memory difference.**

**Self-test** (`RT_GM_SELFTEST=result`, s_stock_1-1): 77 functions x 300 rounds (the empty ones,
the states' initializes and finalizes that only show / hide panes and set the object's flags, the
three disposes, the cards' rank helpers, rm_tableAt, rm_tick, rm_rankCourses) over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **23,100 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the multiplayer results (menu-result)
dPointResultDateFile_c, dPointResultDateFileFree_c and dPointResultMulti_c (d_basesNP,
0x807A3F90-0x807ABE1F) are native: 242 functions in gm_menu_result.c, structured, their 40 states
named from the StateIDs; 3 moved out of the transliteration. `RT_TEST_RESULT=<frames>[,<at>]`
creates the results in the title and walks their states once. Strict A/B identical on quicksave /
1-1 / no input / goal and with the test.

## DECOMP.md row (draft)

| menu-result | gm_menu_result.c: POINT_RESULT_DATE_FILE, POINT_RESULT_DATE_FILE_FREE, POINT_RESULT_MULTI (242 functions) | strict A/B identical (4 inputs + RT_TEST_RESULT x 2), register verify, count reach, self-test result |

## Open items

1. The test's limits: the results live only in the title (the layout heap elsewhere), each state
   is walked once, and PlayPointCalc / PlayCountSave / SaveError are left out - walking
   PlayPointCalc, or a state twice, ends in TPL.c's "invalid version number for texture palette"
   panic (seen in the native runs; whether the PowerPC versions do the same was not checked -
   probably the results screen's textures set up again outside its scene; not looked into
   further). A
   recorded free-mode / coin-battle course to its results would check the screen in place.
2. Class-specific fields beyond the layouts / state machines stay numeric (the cards' + 1984 ..
   scores, + 2012 / + 2016 ranks (60 bytes a player); the free card's + 736 ..; the screen's
   + 580 / + 584 cards, + 2344 round, + 652 .. courses' scores ...).
3. Unreached (47 with the self-test): the save states (1), the effect-heavy rank animations,
   the dStateMgr_c forwarders the game never calls, the deleting destructors.
4. ab_inputs/README.md could list RT_TEST_RESULT (docs, left to the coordinator).
