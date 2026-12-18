# HANDOFF: stage 6, menu-file (the file select, its cards, the title, the pairing screen, the game over)

Branch `stage6/menu-file`, from main_working e2b17b1 (still the latest at the push).

## Extents

d_basesNP, linked **0x8077CB20-0x8078984F**, seven units (one profile each), all in the new
**runtime/gm_file_select.c** (454 functions):

| unit (linked) | profile (id) | class (StateID names; vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8077CB20-0x8077E5CF | DATE_FILE (724) | dDateFile_c (0x80942068) | 3668 | 7 | 53 |
| 0x8077E5D0-0x8077F48F | DEMO_MESSAGE (745) | dDemoMessage_c (0x809424F8) | 612 | 4 | 42 |
| 0x8077F490-0x8078022F | DRAW_GAME (742) | dDrawGame_c (0x80942888) | 596 | 4 | 41 |
| 0x80780230-0x807819BF | EASY_PAIRING (697) | dEasyPairing_c (0x80942DD0) | 684 | 7 | 51 |
| 0x807819C0-0x80782AEF | EVENT_OPENING_TITLE (699) | dEventOpeningTitle_c (0x809432D0) | 632 | 5 | 44 |
| 0x80782AF0-0x8078854F | FILE_SELECT (725) | dFileSelect_c (0x80943DE0) | 736 | 44 | 181 |
| 0x80788550-0x8078984F | GAME_OVER (722) | dGameOver_c (0x80945168) | 892 | 4 | 42 |

**Boundary note:** GAME_OVER's unit sits between FILE_SELECT and INFO_WINDOW (menu-windows' first
unit, build 0x80789850), so it is here - the next row starts exactly at INFO_WINDOW.

Each class is a dBase_c with an m2d::EmbedLayout_c and a state machine whose StateIDs the units'
static inits register (75 states, named from the StateID names, read by evaluating the static
inits), each unit with its copies of the state templates. The date file holds an
mEf::levelEffect_c; the game over's unit destroys a static dWmLib::ForceInCourseList_t at exit
(with the COLLECTION_COIN unit's destructor, 0x80776060).

**Left where they are (36 of the range's 490):** the StateID template copies (35, gm_state_ids.c's
generated entries) and the title's opening check fn_2_14800, which rt_menu.c overrides (`hle_`
calling `orig_`: the user's own behaviour). **Functions moved:** 139 from gm_bs_bases.c; 315 were
recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 139 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 139 old lines removed; a section at the end, "track B (stage 6):
  DATE_FILE, DEMO_MESSAGE, DRAW_GAME, EASY_PAIRING, EVENT_OPENING_TITLE, FILE_SELECT, GAME_OVER ...
  0x8077CB20-0x8078984F", with the 454 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_file_select.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.
- runtime/gm_py_mng.c: `RT_TEST_LIVES=<n>` (py_test_lives, called after py_test_yoshi in
  py_initStage; inert without the variable) - every player starts each stage area with n lives, so
  a death with 1 left is a game over (dGameOver_c).
- runtime/gm_verify.c: **the same change as stage6/menu-coin-course** (byte-identical: the
  `RT_GM_VERIFY=count:<list>` mode, used for the reach numbers below) - whichever merges second
  merges it with no conflict.

## How it was made

As menu-coin-course's (the generic menu scripts): converted, the frame locals kept (the detector's
functions checked, the float restores included), restructured (no gotos), named (9 comments say
"probably"; 16 empty functions no StateID or vtable refers to are `<p>_noop_<address>`). Addresses
are #defines; the structural fields too (the layouts, the state machines); most class-specific
fields stay numeric (open item).

## Directed tests

- `RT_TEST_FILESEL=<frames>` (in gm_file_select.c, the file select's and the pairing screen's
  preExecute wrappers; inert without it): every <frames> frames the screen goes to the next of its
  states through its state machine's changeState - the file select's 40 (all but StartWait,
  OpenWait, ReturnTitle and GameStartWait: the scene changes), the copy and the delete included (on
  the run's own nand copy), and the pairing screen's 7. No input copies or deletes a file or
  reaches the pairing screen's key wait. Its strict A/B leaves the two preExecutes (the hook's
  wrappers) out of the `orig:` list.
- `RT_TEST_LIVES=1` (gm_py_mng.c, above): s_stock_1-1's first death is a game over.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 454>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 30,634 | 0 |
| s_stock_1-1 (300 s) | 18,333 | 0 |
| d_no_input (300 s) | 19,787 | 0 |
| the goal recipe (420 s) | 24,062 | 0 |
| s_stock_quicksave, `RT_TEST_FILESEL=40` (480 s; the list without the two preExecutes) | 30,751 | 0 |
| s_stock_1-1, `RT_TEST_LIVES=1` (420 s) | 26,162 | 0 |

**Reach** (`RT_GM_VERIFY=count:<all 454>` on s_stock_quicksave, d_no_input, s_stock_quicksave with
`RT_TEST_FILESEL=40` and s_stock_1-1 with `RT_TEST_LIVES=1`, plus the register verifies below):
**317 of the 454** run - the date files 42 / 53, the demo message 29 / 42, the draw game 9 / 41,
the pairing screen 29 / 51, the title 31 / 44, the file select 148 / 181, the game over 29 / 42
(the rest: open item 1). Without the tests the inputs reach 143.

**Register verify** (`RT_GM_VERIFY=<357: the 454 without the constructors, destructors, creates,
builds, static inits, doDeletes, the layouts' setup, the draws - each registers the layout in the
draw list - and the effects' users (the date file's and the game over's execute and effect
functions)> RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (600 s) | 36 | 375,685 | 8 |
| d_no_input (300 s) | 34 | 107,440 | 7 |
| s_stock_1-1, `RT_TEST_LIVES=1` (420 s) | 36 | 269,853 | 8 |
| s_stock_quicksave, `RT_TEST_FILESEL=40` (600 s; 317: also without the two preExecutes and the executeStates that wait for an animation) | 32 | 218,996 | 6 |

The differences are second-run artifacts, all in the title (dEventOpeningTitle_c: its execute,
the wipe-out and press-button states) and the demo message's execute: poll counts (192 logged) -
the first run moves the fader's wipe or the layout's animation the state waits for, so the second
run's loop takes another path - and a NaN's payload in a volatile FPR the callees leave (f0 in the
demo message's execute, f6 in the title's: FFF8...07 vs ...03). No memory difference. Under the
register verify a state that waits for an animation or the wipe does not move on (the first run's
animation keeps the second waiting), so the later states' reach comes from the `count:` runs and
their behaviour from the strict A/Bs.

**Self-test** (`RT_GM_SELFTEST=filesel RT_GM_VERIFY_REGS=1`, d_no_input): 27 functions x 300 rounds
(the empty ones, the seven disposes, the title's game-flag clear, the file select's free-card and
choice moves over three scratch cards): **8,100 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the file select, its cards, the title, the pairing screen and the game over (menu-file)
dDateFile_c, dDemoMessage_c, dDrawGame_c, dEasyPairing_c, dEventOpeningTitle_c, dFileSelect_c and
dGameOver_c (d_basesNP, 0x8077CB20-0x8078984F) are native: 454 functions in gm_file_select.c,
structured, their 75 states named from the StateIDs; 139 moved out of the transliteration. The
title's opening check stays rt_menu.c's. `RT_TEST_FILESEL=<frames>` walks the file select's and
the pairing screen's states, `RT_TEST_LIVES=<n>` makes a death a game over. Strict A/B identical on
quicksave / 1-1 / no input / goal and with both tests.

## DECOMP.md row (draft)

| menu-file | gm_file_select.c: DATE_FILE, DEMO_MESSAGE, DRAW_GAME, EASY_PAIRING, EVENT_OPENING_TITLE, FILE_SELECT, GAME_OVER (454 functions) | strict A/B identical (4 inputs + RT_TEST_FILESEL + RT_TEST_LIVES), register verify, count reach, self-test filesel |

## Open items

1. Unreached: the draw game (dDrawGame_c: a coin battle's draw - multiplayer), the demo message's
   later states and the pairing screen's in a real pairing, the dStateMgr_c forwarders the game
   never calls, the deleting destructors and the static destroys at exit.
2. Class-specific fields beyond the layouts / state machines stay numeric (the file select's
   + 588 cards, + 676 choice, + 692 / + 696 copy source and target; the cards' + 3658 lock ...).
3. ab_inputs/README.md could list RT_TEST_FILESEL / RT_TEST_LIVES (docs, left to the coordinator).
