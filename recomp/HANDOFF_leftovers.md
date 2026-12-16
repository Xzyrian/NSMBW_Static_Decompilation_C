# HANDOFF: stage 6, leftovers (MD_CAMERA, DTEST, WM_TEST, WM_TEST2)

Branch `stage6/leftovers`, from main_working ec055b2, with main_working 276ae1f merged in (the scheduled merge: bosses, daPlBase_c, the DOL survey); the numbers below are from the merged build.

## What was left

The row listed CHARACTER_CHANGE_INDICATOR, _SELECT_ARROW, _SELECT_BASE, _SELECT_CONTENTS,
EVENT_OPENING_TITLE, NUMBER_OF_PEOPLE_CHANGE, MD_CAMERA, GAME_SETUP, DTEST, WM_TEST and WM_TEST2
(d_basesNP, ~56). A listing of every d_basesNP function against hle_funcs.txt and the runtime's
`hle_` entries (main_working ec055b2) found:

- **28 not native** - MD_CAMERA (11, still in gm_bs_bases.c's transliteration), DTEST (9) and
  WM_TEST / WM_TEST2 (8; the two profiles share one class). All are in this row's new file.
- **21 native in the user's own files**, as `hle_` overrides that call the PowerPC version
  (`orig_`) and add the PC features around it: rt_chars.c (fn_2_E90, fn_2_1290, fn_2_2510, fn_2_2600,
  fn_2_26D0, fn_2_26F0, fn_2_2770, fn_2_3170, fn_2_5AB0 - the character change indicator and
  the select arrow / base / contents), rt_gamesetup.c (fn_2_2DF0, fn_2_32A00, fn_2_33A30,
  fn_2_33D60, fn_2_33DA0, fn_2_343F0, fn_2_345C0, fn_2_1AAFE0, fn_2_1AB1B0, fn_2_1AB280, fn_2_1AB570 -
  the event opening title, the number-of-people change, GAME_SETUP) and rt_menu.c (fn_2_14800).
  Not touched here: open item 1.
- Not this row's: the linker's `_prolog` / `_epilog` / `_unresolved`, the five dEn_c weak copies at
  0x807B8390.. (left by obj-01: their names repeat across modules), sStateMgr_c's 0x808361D0 /
  0x808361F0 and m3d's 0x8085EE40 / 0x8085EE50 (generated template entries).

After this row gm_bs_bases.c is empty and is removed.

## Extents

d_basesNP, all in the new **runtime/gm_leftovers.c** (28 functions):

| unit (linked) | profiles (id) | class (vtable) | size | functions |
|---|---|---|---|---|
| 0x809157A0-0x809160EF | MD_CAMERA (395) | dMdCamera_c (0x8098AA68) | 668 | 11 |
| 0x80932F70-0x8093342F | DTEST (605) | daDTest_c (0x8098FDFC) | 1,224 | 9 |
| 0x80933430-0x80933783 | WM_TEST (15), WM_TEST2 (16) | daWmTest_c (0x8098FEE8) | 352 | 8 |

- **dMdCamera_c**: the opening movie's camera. A dBase_c holding an EGG::Screen (+ 112), an
  EGG::LookAtCamera (+ 248), an EGG::ProjectOrtho (+ 384) and a second LookAtCamera (+ 480). Each
  frame, unless the movie scene holds it, it puts its eye / target / up into the 3D camera, sizes
  the screen to the TV mode (4:3 or 16:9) with the movie scene's zoom and offsets, and assigns both
  cameras. Build, constructor, create, doDelete, execute, draw, set-position, calc, assign, the
  deleting destructor and the unit's static init.
- **daDTest_c**: a test actor no course places (the name is its allocator's string,
  "daDTest_c::m_allocator"). A dStageActor_c with a heap and models it never loads (createModel
  returns 1); execute puts the unit's static scale / angle on it and calculates its matrix; draw
  does nothing. Build, create, execute, draw, doDelete, createModel, calc, the deleting destructor
  and the unit's static init (in .ctors: runs at the module's link).
- **daWmTest_c** (named from the profiles): a world-map actor with a player model (dPyMdlMng_c,
  + 340) in player 1's character and power-up, turning in place; WM_TEST2 stands elsewhere and
  larger. The two builds, create, the model set-up, execute, draw, doDelete and the deleting
  destructor.

Names: the profiles' (dProf_getName's table at 0x80320840), the vtable slots' (fBase_c's,
NSMBW-Decomp's headers) and the symbols of what they call; fields "(by use)" where nothing names
them.

**Functions moved:** 12 from gm_bs_bases.c (MD_CAMERA's 11 and DTEST's static init); 16 were
recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: removed (its last 12 functions moved here).
- runtime/hle_funcs.txt: gm_bs_bases.c's section (12 names) removed; a section at the end,
  "track B (stage 6): leftovers - MD_CAMERA, DTEST, WM_TEST, WM_TEST2 in d_basesNP", with the 28.
- build.py (RUNTIME) and build_linux_clang.sh: gm_bs_bases removed; gm_leftovers added before
  'rt_plat_win' / rt_plat_linux.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - DTEST's and WM_TEST's 13 entries
  (MD_CAMERA's were there already).

No other runtime file calls these functions by plain symbol.

## How it was made

tools/gm_conv.py on the recompiled bodies, then restructured by hand (no gotos), register-exact
(gm_i2.h: the base registers the PowerPC code sets up for its loads are set too), named. The
WM_TEST / WM_TEST2 builds share one body with the address passed (`FNADDR` for gm_prologues.py).

## Directed tests

No new hook: obj-01's `RT_TEST_SPAWN` creates DTEST in 1-1 (`RT_WARP=0,0,0,0`, x_mixed.txt,
`4800:605:0:64:32;4810:605:1:-64:32`) and the world-map rows' `RT_TEST_WMACTOR` creates WM_TEST /
WM_TEST2 on the s_stock_1-1 world map (`2500:15:0:100:0;2700:16:0:-100:0;2900:15:1:0:150`).
MD_CAMERA needs none: d_no_input's attract loop reaches all 11.

`RT_GM_SELFTEST=leftovers` (any input: it runs at the module's link, from DTEST's static init):
the functions with no player / scene dependence - DTEST's draw, createModel, execute, calc and
WM_TEST's doDelete - 300 rounds each over a scratch object.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build
(Windows, zig cc), two runs at once. (With four to fourteen at once on this busy machine,
single isolated fields differed between runs - also between two runs of the same binary; with two
at once those are gone.)

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 28>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave | 92,774 | 0 |
| s_stock_1-1 | 73,099 | 0 |
| d_no_input (MD_CAMERA) | 55,950 | 0 |
| the goal recipe (to 1-2) | 60,921 | 0 |
| 1-1, `RT_TEST_SPAWN` DTEST (x_mixed.txt) | 31,727 | 0 |
| s_stock_1-1, `RT_TEST_WMACTOR` WM_TEST / WM_TEST2 | 47,069 | 0 |
| control (before the merge): native vs native, d_no_input | 53,268 | 0 |
| control (before the merge): orig vs orig, d_no_input | 53,969 | 0 |

**Reach** (`RT_GM_VERIFY=count:<all 28>`): **27 of the 28** - the stock inputs reach the two static inits; d_no_input all 11 of
MD_CAMERA (execute 10,191 calls); the DTEST spawn run all 9; the WM_TEST run 7 of 8. Unreached:
daWmTest_c's draw (fn_2_1C5EC0) - with NSMBW_RENDERER=null the map's actors aren't drawn.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups and static inits> RT_GM_VERIFY_REGS=1`): 

| run | functions | calls | with differences |
|---|---|---|---|
| d_no_input (MD_CAMERA execute, draw, set-position, calc, assign) | 5 | 67,550 | 0 |
| DTEST spawn (execute, draw, createModel, calc) | 4 | 2,962 | 0 |
| WM_TEST run (execute) | 1 | 7,050 | 158 |

daWmTest_c's execute: r5 and ps1 of f3 only, both left by its last callee (dPyMdlMng_c::play, by its
`hle_` entry) - the second run's artifact: the player model's animation the first run already
stepped (the values swap between the two runs from call to call). The strict A/B of the same run
is identical.

**Self-test** (`RT_GM_SELFTEST=leftovers`): 5 functions x 300 rounds (calc 3 calls a round): **2,100 calls, 0 different**.

`tools/gm_check_frames.py` and `tools/check_jumptables.py`: nothing reported.

## CHANGELOG entry (draft)

### Stage 6: the leftovers - MD_CAMERA, DTEST, WM_TEST, WM_TEST2 (leftovers)
dMdCamera_c (the opening movie's camera), daDTest_c and daWmTest_c (test actors no course or map
places; WM_TEST and WM_TEST2 are one class) are native: 28 functions in gm_leftovers.c,
structured, register-exact. gm_bs_bases.c, d_basesNP's transliteration, is empty and removed.
Strict A/B identical on quicksave / 1-1 / no input / goal and the DTEST and WM_TEST spawn runs.

## DECOMP.md row (draft)

| leftovers | gm_leftovers.c: MD_CAMERA, DTEST, WM_TEST / WM_TEST2 (28 functions); gm_bs_bases.c removed | strict A/B identical (4 inputs + 2 spawn runs), register verify, count reach, self-test leftovers |

## Open items

1. The 21 functions the user's rt_chars.c / rt_gamesetup.c / rt_menu.c override still call their
   PowerPC versions (`orig_`). Making them native means natives here and a one-word change in each
   of those files (`orig_` to the native); left for the user to decide.
2. Windows: `RT_GM_VERIFY`'s report is written by atexit / SIGTERM, but closing the window ends
   the process with ExitProcess (rt_plat_win.c plat_quit), so a Windows run prints no report. The
   reach, register-verify and self-test numbers above come from a local build whose plat_quit
   called exit(0) instead (not committed; the game code is the same).
4. Run the A/B at most two at a time on a shared machine: with more, load noise shows up as
   isolated single-field differences (see Verification).
5. ASSIGNMENTS.md now adds three to this row (from dol-scope): dScStage_c::setNextScene (under
   rt_lyt.c's / rt_gamesetup.c's hook) and dWmLib's stubs fn_800FA61C / fn_800FA620. Not in this
   branch: they were added after the work above; a follow-up.
