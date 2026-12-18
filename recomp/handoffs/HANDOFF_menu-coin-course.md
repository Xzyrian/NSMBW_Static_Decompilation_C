# HANDOFF: stage 6, menu-coin-course (the Star Coin screen, the continue, the course clear / menu / time up)

Branch `stage6/menu-coin-course`, from main_working e2b17b1 (still the latest at the push).

## Extents

d_basesNP, linked **0x80773F70-0x8077CB1F**, seven units (one profile each), all in the new
**runtime/gm_coin_course.c** (312 functions):

| unit (linked) | profile (id) | class (StateID names / profile; vtable) | size | functions |
|---|---|---|---|---|
| 0x80773F70-0x8077618F | COLLECTION_COIN (692) | dCollectionCoin_c (0x8093FA80) | 2908 | 59 |
| 0x80776190-0x807765AF | COLLECTION_COIN_BASE (691) | dCollectionCoinBase_c (0x8093FF70; no states) | 628 | 10 |
| 0x807765B0-0x8077761F | COLLECTION_COIN_DATE (740) | dCollectionCoinDate_c (0x80940120) | 652 | 39 |
| 0x80777620-0x8077968F | CONTINUE (726) | dContinue_c (0x80940780) | 740 | 69 |
| 0x80779690-0x8077A78F | COURSE_CLEAR (716) | dCourseClear_c (0x80940F80) | 888 | 45 |
| 0x8077A790-0x8077BB3F | COURSE_SELECT_MENU (693) | dCourseSelectMenu_c (0x809415E8) | 632 | 48 |
| 0x8077BB40-0x8077CB1F | COURSE_TIME_UP (703) | dCourseTimeUp_c (0x80941A60) | 904 | 42 |

**Boundary note:** the row names five profiles; COURSE_CLEAR's build (0x80779690) lies inside the
row's range and COURSE_TIME_UP's unit sits between COURSE_SELECT_MENU and DATE_FILE (menu-file's
first unit, build 0x8077CB20), so both are here - the next row starts exactly at DATE_FILE.

Each class is a dBase_c with an m2d::EmbedLayout_c; six have a state machine whose StateIDs the
units' static inits register (7 + 3 + 11 + 5 + 6 + 4 states; named from the StateID names, read
by evaluating the static inits), each unit with its copies of the state templates (sFStateFct_c's
build / dispose, sFState_c's initialize / execute / finalize, the dStateMgr_c forwarders, the
deleting destructors). Three units also destroy a static dWmLib::ForceInCourseList_t at exit.

**Left where they are (30 of the range's 342):** the StateID template copies (gm_state_ids.c's
generated entries). **Functions moved:** 131 from gm_bs_bases.c; 181 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 131 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 131 old lines removed; a section at the end, "track B (stage 6):
  COLLECTION_COIN, _BASE, _DATE, CONTINUE, COURSE_CLEAR, COURSE_SELECT_MENU, COURSE_TIME_UP ...
  0x80773F70-0x8077CB1F", with the 312 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_coin_course.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py; the range was covered) - the new entries.
- **runtime/gm_verify.c: a new mode, `RT_GM_VERIFY=count:<list>`** - the decompiled versions run
  once (nothing compared) and the report ("called ...") counts the listed functions' calls. A
  register verify runs each call twice; for these menus that changes the path (a state waiting
  for an animation sees the animation the first run started and never moves on), so the reach of
  the later states is measured with `count:` and their behaviour with the strict A/B. Other modes
  unchanged.

## How it was made

As menu-charchange's (HANDOFF_menu-charchange.md), with the scripts made generic for the menu rows
(the classes, vtables, StateIDs, state templates and structural fields found from the units
themselves): converted, the frame locals kept (20 functions with locals, every access present),
restructured (no gotos), named (9 comments say "probably"). Addresses are #defines (the vtables,
profiles, StateIDs, the units' data / rodata / bss by unit); the structural fields too (the
layouts, the state machines); most class-specific fields stay numeric (open item).

## Directed test: RT_TEST_MENUS

The stock menus (rt_menu.c) open neither the Star Coin screen nor the world map's menu, and no
input reaches the continue screen. `RT_TEST_MENUS=<frames>` (inert without it; in the three
classes' preExecute wrappers) tells them every <frames> frames to open, as the game's own callers
do: the coin screen's visible flag (+ 2893, once its layout is loaded, + 2892), the continue's
(+ 725) and its start request (+ 726), the menu's open flag (+ 625) when it is closed. Their states
then run by themselves (the coin screen waits in KeyWait for a key). Its strict A/B leaves the
three preExecutes (the hook's wrappers) out of the `orig:` list.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 312>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 30,381 | 0 |
| s_stock_1-1 (300 s) | 18,177 | 0 |
| d_no_input (300 s) | 19,507 | 0 |
| the goal recipe (420 s) | 23,572 | 0 |
| s_stock_1-1, `RT_TEST_MENUS=120` (300 s; the list without the three preExecutes) | 16,134 | 0 |
| the goal recipe, `RT_TEST_MENUS=120` (420 s; the same list) | 22,740 | 0 |

**Reach** (`RT_GM_VERIFY=count:<all 312>` with `RT_TEST_MENUS=120` on s_stock_1-1 and on the goal
recipe, and the two register verifies below): **214 of the 312** run - the coin screen 33 / 59, its
base 10 / 10, its dates 27 / 39, the continue 54 / 69, the course clear 31 / 45, the menu 36 / 48,
the time up 23 / 42 (the rest: open item 1). The course clear and the time up run at the goal; the
coin screen's dates, the continue and the menu live on the world map (their per-frame code runs in
every world-map input).

**Register verify** (`RT_GM_VERIFY=<...> RT_GM_VERIFY_REGS=1`; the list without the constructors,
destructors, creates, builds, static inits, doDeletes, the layouts' setup, the draws - each
registers the layout in the draw list - and the effects' creators: the course clear's and the time
up's execute and effect position, the continue's effects - an effect created twice crashed the
first goal run):

| run | list | reached | calls | functions with differences |
|---|---|---|---|---|
| the goal recipe (600 s) | 217 | 68 | 420,767 | 5 |
| s_stock_1-1, `RT_TEST_MENUS=120` (300 s) | 197 (also without the 3 preExecutes and the 17 executeStates that wait for an animation) | 74 | 3,177,123 | 10 |

The differences are second-run artifacts: poll counts (71 of the logged ones) and leftover volatile
registers (f0 - a NaN's payload -, r7, r8, r10) in the executes and the states that start or wait
for a layout animation or a sound: the first run starts the animation or the sound (their objects
lie outside the class), so the second run's isAnimOn / startSystemSe take another path. No memory
difference. Under the register verify a state that waits for an animation never moves on (the
first run's animation keeps the second run waiting), which is why the later states' reach comes
from the `count:` runs and their behaviour from the strict A/Bs above.

**Self-test** (`RT_GM_SELFTEST=coincourse RT_GM_VERIFY_REGS=1`, s_stock_1-1): 13 functions x 300
rounds (the empty functions, the six disposes, the continue's digit table, the coin screen's
per-course flags into a child): **3,900 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the Star Coin screen, the continue, the course clear, the world map's menu and the time up (menu-coin-course)
dCollectionCoin_c, dCollectionCoinBase_c, dCollectionCoinDate_c, dContinue_c, dCourseClear_c,
dCourseSelectMenu_c and dCourseTimeUp_c (d_basesNP, 0x80773F70-0x8077CB1F) are native: 312
functions in gm_coin_course.c, structured, their states named from the StateIDs; 131 moved out of
the transliteration. `RT_TEST_MENUS=<frames>` opens the screens the stock menus don't;
`RT_GM_VERIFY=count:<list>` counts which natives an input reaches. Strict A/B identical on
quicksave / 1-1 / no input / goal and with the test.

## DECOMP.md row (draft)

| menu-coin-course | gm_coin_course.c: COLLECTION_COIN, _BASE, _DATE, CONTINUE, COURSE_CLEAR, COURSE_SELECT_MENU, COURSE_TIME_UP (312 functions) | strict A/B identical (4 inputs + RT_TEST_MENUS x 2), register verify, count reach, self-test coincourse |

## Open items

1. Unreached even with the test: the coin screen's world change (it needs left / right on the
   screen: WorldChangeWait / EndWait, prevWorld) and exit, the time up's later states, the
   dStateMgr_c forwarders the game never calls (initialize / finalize / refresh / get*), the
   deleting destructors and the static destroys at exit.
2. Class-specific fields beyond the layouts / state machines stay numeric (the coin screen's world
   index + 2884 and table + 1148, the continue's + 676 count and + 724 .. + 736 flags, the menu's
   + 616 choice and + 624 .. + 628 flags ...).
3. ab_inputs/README.md could list RT_TEST_MENUS and `count:` (docs, left to the coordinator).
