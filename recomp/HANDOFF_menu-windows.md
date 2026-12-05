# HANDOFF: stage 6, menu-windows (the info, letter and message windows, the Toad houses' mini games)

Branch `stage6/menu-windows`, from main_working 0711f0d (still the latest at the push).

## Extents

d_basesNP, linked **0x80789850-0x8079048F**, five units (one profile each), all in the new
**runtime/gm_menu_windows.c** (252 functions):

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80789850-0x80789BEF | INFO_WINDOW (718) | dInfoWindow_c (0x80945520) | 548 | - | 8 |
| 0x80789BF0-0x8078AD6F | LETTER_WINDOW (746) | dLetterWindow_c (0x809456B8) | 600 | 6 | 46 |
| 0x8078AD70-0x8078BC9F | MESSAGE_WINDOW (734) | dMessageWindow_c (0x80945B40) | 608 | 4 | 42 |
| 0x8078BCA0-0x8078DA5F | MINI_GAME_CANNON (727) | dMiniGameCannon_c (0x80946278) | 744 | 10 | 67 |
| 0x8078DA60-0x8079048F | MINI_GAME_WIRE (728) | dMiniGameWire_c (0x80946F40) | 900 | 17 | 89 |

**Boundary note:** ASSIGNMENTS gives the row as 0x80789850-0x8078DA60 (the last profile's build),
but MINI_GAME_WIRE's unit runs on to MODE_SELECT's build (0x80790490, menu-mode-model's first
unit) - so the row here ends at 0x8079048F and the next row starts exactly at MODE_SELECT.

Each class is a dBase_c with an m2d::EmbedLayout_c; all but the info window have a state machine
whose StateIDs the units' static inits register (37 states, named from the StateID names, read by
evaluating the static inits), each unit with its copies of the state templates. The class names
are the StateID names'; the info window (no states) is named from its profile.

**Left where they are (20 of the range's 272):** the StateID template copies (gm_state_ids.c's
generated entries). **Functions moved:** 30 from gm_bs_bases.c; 222 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 30 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 30 old lines removed; a section at the end, "track B (stage 6):
  INFO_WINDOW, LETTER_WINDOW, MESSAGE_WINDOW, MINI_GAME_CANNON, MINI_GAME_WIRE - d_basesNP, linked
  0x80789850-0x8079048F", with the 252 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_menu_windows.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Nothing else shared changed (the tests live in gm_menu_windows.c).

## How it was made

As menu-file's (the generic menu scripts): converted, the frame locals kept (the detector's
functions checked, the float restores included), restructured (no gotos), named (2 comments say
"probably"; 13 empty functions no StateID or vtable refers to are `<p>_noop_<address>`). Addresses
are #defines (the mini games' prize tables MC_RO_43E0 / MG_RO_44B8 ...); the structural fields too
(the layouts, the state machines); most class-specific fields stay numeric (open item 2).

## Directed tests

- `RT_TEST_WINDOWS=<frames>` (in gm_menu_windows.c, the four state classes' preExecute wrappers;
  inert without it). No input opens the letter or the message window or plays a Toad house's mini
  game. With it: a window whose layout is loaded is shown (its visible flag) and every <frames>
  frames goes to the next of its states through its state machine's changeState; and once, 300
  frames after the letter window's first, the two mini games are created as the letter window's
  children (fBase_c::createChild, profiles 727 / 728) and walked the same way (all 37 states). On
  s_stock_1-1 with 60: 590 walks of the windows, 106 of the mini games. Its strict A/B leaves the
  four preExecutes (the hook's wrappers) out of the `orig:` list.
- `RT_GM_SELFTEST=windows`: below.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 252>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 25,315 | 0 |
| s_stock_1-1 (300 s) | 15,367 | 0 |
| d_no_input (300 s) | 17,150 | 0 |
| the goal recipe (420 s) | 19,467 | 0 |
| s_stock_1-1, `RT_TEST_WINDOWS=60` (420 s; the list without the four preExecutes) | 20,242 | 0 |
| s_stock_quicksave, `RT_TEST_WINDOWS=45` (480 s; the same list) | 22,628 | 0 |

**Reach** (`RT_GM_VERIFY=count:<all 252>` on s_stock_quicksave, s_stock_1-1, d_no_input, the goal
recipe and s_stock_1-1 with `RT_TEST_WINDOWS=60`): **193 of the 252** run - the info window 8 / 8,
the letter window 35 / 46, the message window 29 / 42, the cannon game 51 / 67, the wire game
70 / 89; with the self-test, **207**. Without the test the inputs reach 30 (the windows' create,
layout and idle states; d_no_input only the static inits).

**Register verify** (`RT_GM_VERIFY=<196: the 252 without the constructors, destructors, creates,
builds, static inits, doDeletes, the layouts' setup and the draws - each registers the layout in
the draw list> RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (600 s) | 5 | 90,650 | 0 |
| the goal recipe (420 s) | 5 | 17,118 | 0 |
| d_no_input (300 s) | 0 (it reaches only the static inits, not in the list) | - | - |
| s_stock_1-1, `RT_TEST_WINDOWS=60` (600 s; 172: also without the four preExecutes and the 20 executeStates that wait for an animation) | 130 | 943,551 | 28 |

The differences are second-run artifacts of the layouts' animations: the first (PowerPC) run
advances the animation objects (on the heap, outside the compared object), so the second run's
execute or state finds an animation further on or finished. A full tally of one such run (the
log cap lifted in a scratch build, not committed: 41,292 differences in 931,479 calls) has only:
poll counts (6,193 - in the five executes, which run the animations, and in the state machines'
and states' initializes / finalizes, which start and stop them); volatile registers the
animation code leaves (f12 16,447, ps1_3 12,030, f0 5,086 - finite values and NaN payloads -,
r7 1,148, r8 198, r5 81, ps1_9 20, f11 8, f10 2, r6 1); and 78 memory differences, two kinds:
the letter window's current state (+ 135, the low byte of its sFState_c's StateID pointer: the
second run's animation ended, so it changed state) and the mini games' layouts' last byte
(+ 519, m2d::EmbedLayout_c's: the animation flag the finished animation clears). The strict
A/B with the same test is identical. Under the register verify a state that waits for an
animation does not move on (the first run's animation keeps the second waiting), so the later
states' reach comes from the `count:` runs and their behaviour from the strict A/Bs.

**Self-test** (`RT_GM_SELFTEST=windows`, s_stock_1-1): 55 functions x 300 rounds (the empty ones,
the states' initializes and finalizes that only show / hide panes and set the object's flags, the
four disposes, the prize lookups mc_prizeAt / mg_prizeAt, mc_anyHit, mg_showFace) over a scratch
object whose words are small numbers or pointers into the scratch: **16,500 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the info, letter and message windows and the Toad houses' mini games (menu-windows)
dInfoWindow_c, dLetterWindow_c, dMessageWindow_c, dMiniGameCannon_c and dMiniGameWire_c
(d_basesNP, 0x80789850-0x8079048F) are native: 252 functions in gm_menu_windows.c, structured,
their 37 states named from the StateIDs; 30 moved out of the transliteration.
`RT_TEST_WINDOWS=<frames>` walks the windows' states and creates and walks the two mini games.
Strict A/B identical on quicksave / 1-1 / no input / goal and with the test.

## DECOMP.md row (draft)

| menu-windows | gm_menu_windows.c: INFO_WINDOW, LETTER_WINDOW, MESSAGE_WINDOW, MINI_GAME_CANNON, MINI_GAME_WIRE (252 functions) | strict A/B identical (4 inputs + RT_TEST_WINDOWS x 2), register verify, count reach, self-test windows |

## Open items

1. Unreached (45): the dStateMgr_c forwarders the game never calls (the `<p>_sw_*`), the deleting
   destructors (the objects live until the scene ends), the empty functions nothing refers to
   (the self-test runs them), and mg_writeMessage (the wire game's OpenAnimeEndWait writes it
   only when + 852 is 2 - by use a later turn - and the walk never sets it). The mini games run only from the test's createChild: in the game a Toad
   house creates them - a recorded input into a mini-game Toad house would check them in place.
2. Class-specific fields beyond the layouts / state machines stay numeric (the windows' + 592 /
   + 596 layout-loaded and shown flags, the mini games' + 724 / + 884 round, + 708 .. hits,
   + 812 .. face panes, + 848 face ...).
3. ab_inputs/README.md could list RT_TEST_WINDOWS (docs, left to the coordinator).
