# HANDOFF: stage 6, menu-select-stock (the players' choice, the menus' background, the credits' count, the item stock, THE END, the time-up)

Branch `stage6/menu-select-stock`, from `stage6/menu-result` (4c42257, which carries menu-multi,
menu-mode-model and menu-windows, from main_working 0711f0d - still the latest at the push):
merge those first, or this one alone brings all five.

## Extents

d_basesNP, linked **0x807ABE20-0x807B40AF** (the row as ASSIGNMENTS gives it, up to AC_BG_WATER's
build 0x807B40B0), seven units (one profile each), all in the new
**runtime/gm_menu_select_stock.c** (280 functions):

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807ABE20-0x807AD5FF | SELECT_PLAYER (700) | dSelectPlayer_c (0x8094E828) | 640 | 8 | 53 |
| 0x807AD600-0x807ADADF | SEQUENCE_BG (721) | dSequenceBG_c (0x8094F098) | 640 | - | 10 |
| 0x807ADAE0-0x807AF37F | STAFF_CREDIT_SCORE (743) | dStaffCreditScore_c (0x8094F338) | 696 | 8 | 56 |
| 0x807AF380-0x807B203F | STOCK_ITEM (695) | dStockItem_c (0x8094FCF0) | 2272 | 8 | 68 |
| 0x807B2040-0x807B254F | STOCK_ITEM_SHADOW (696) | dStockItemShadow_c (0x809503E8) | 640 | - | 10 |
| 0x807B2550-0x807B32DF | THE_END (744) | dTheEnd_c (0x809504C8) | 588 | 4 | 42 |
| 0x807B32E0-0x807B40AF | TIME_UP (702) | dTimeUp_c (0x80950868) | 608 | 4 | 41 |

Each class is a dBase_c with an m2d::EmbedLayout_c; all but the background and the shadow have a
state machine whose StateIDs the units' static inits register (32 states, named from the StateID
names; the background's and the shadow's class names are made from their profiles). The stock's
unit destroys a static dWmLib::ForceInCourseList_t array at exit (as menu-file's game over); its
class holds the players' effects (dEf::followEffect_c, + 812 .., 276 bytes each). The background
replaces its picture from the scene's Layout/textures/sequenceBGTexture.

**Left where they are (25 of the range's 305):** the StateID template copies (gm_state_ids.c's
generated entries). **Functions moved:** 74 from gm_bs_bases.c; 206 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 74 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 74 old lines removed; a section at the end, "track B (stage 6):
  SELECT_PLAYER, SEQUENCE_BG, STAFF_CREDIT_SCORE, STOCK_ITEM, STOCK_ITEM_SHADOW, THE_END, TIME_UP -
  d_basesNP, linked 0x807ABE20-0x807B40AF", with the 280 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_menu_select_stock.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Nothing else shared changed (the tests live in gm_menu_select_stock.c).

## How it was made

As the other menu rows (the generic menu scripts): converted, the frame locals kept (the
detector's functions checked, the float restores included), restructured (no gotos). One function
the restructurer could not take - the stock's choice step (0x807B08F0: two loops entered at
their tests) - written by hand from the recompiled body (the same instructions, polls and
returns). One symbol-named function (dStockItem_c::getIconPictureIDforPlayer, 0x807AFBA0) keeps
its symbol as the `hle_` entry. Named (6 comments say "probably"; 7 empty functions no StateID
or vtable refers to are `<p>_noop_<address>`). Addresses are #defines; the structural fields too
(the layouts, the state machines); most class-specific fields stay numeric (open item 2).

## Directed tests

- `RT_TEST_STOCK=<frames>[,<at>]` (in gm_menu_select_stock.c, the five state classes' preExecute
  wrappers; inert without it). The stock inputs create the players' choice and the item stock but
  leave them in their first states, and never reach the credits' count, THE END or the time-up.
  With the variable: once, at the players' choices' <at>th frame (30), the credits' count, THE
  END and the time-up are created as the first choice's children (fBase_c::createChild); then each
  of these, and the game's own players' choices and item stocks, once loaded is shown and every
  <frames> frames goes to the next of its states - each once - through its state machine's
  changeState. Its strict A/B leaves the five preExecutes (the hook's wrappers) out of the
  `orig:` list.
- `RT_GM_SELFTEST=stock`: below.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 280>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 27,559 | 0 |
| s_stock_1-1 (300 s) | 17,003 | 0 |
| d_no_input (300 s) | 17,973 | 0 |
| the goal recipe (420 s) | 22,159 | 0 |
| s_stock_1-1, `RT_TEST_STOCK=20` (420 s; the list without the five preExecutes) | 20,976 | 0 |
| s_stock_quicksave, `RT_TEST_STOCK=20` (480 s; the same list) | 24,053 | 0 |

Both test runs walk the same in the native and the PowerPC run (s_stock_1-1: the choice's 8
states, the credits' count's 8, the stock's 8, THE END's 4, the time-up's 4).

**Reach** (`RT_GM_VERIFY=count:<all 280>` on s_stock_quicksave, s_stock_1-1, d_no_input, the goal
recipe and s_stock_1-1 / s_stock_quicksave with `RT_TEST_STOCK=20`): **217 of the 280** run - the
players' choice 41 / 53, the background 10 / 10, the credits' count 43 / 56, the stock 55 / 68,
the shadow 10 / 10, THE END 29 / 42, the time-up 29 / 41; with the self-test, **224**. Without the
test the inputs reach 45 (the background, the shadow, the choice's and the stock's create and
first states).

**Register verify** (`RT_GM_VERIFY=<197: the 280 without the constructors, destructors, creates,
builds, static inits, the static destroy, doDeletes, the layouts' setup, the draws - each
registers the layout in the draw list -, the effect member's constructor and the effects' users
(the stock's item use, its player effects, HitAnimeEndWait's initialize)> RT_GM_VERIFY_REGS=1`):

| run | reached | calls | functions with differences |
|---|---|---|---|
| s_stock_quicksave (600 s) | 9 | 93,029 | 1 |
| the goal recipe (420 s) | 9 | 18,071 | 1 |
| s_stock_1-1, `RT_TEST_STOCK=20` (600 s; 168: also without the six preExecutes, the stock's player effects and the 23 executeStates that wait for an animation, a start or a window) | 124 | 731,031 | 29 |

Without the test the one difference is sb_setTexture's poll count (4,908 against 4,915 - twice
on quicksave, once on the goal recipe): the first run's TexMap::ReplaceImage binds the picture's
TPL in place (TPLBind turns its offsets into pointers once), so the second run's bind finds it
done. With the test (a full tally in a scratch build with the log cap lifted, not committed:
10,176 differences) there are poll counts (6,785 - the executes, the state machines and the
states that start animations, mostly the stock's), volatile registers the callees leave (f4
3,222 in the stock's changeState, f0 / f1 / f2 / f12, ps1_3 27, r6 49, r3 6 the states' callees
leave, r7 / r8) and **11 memory differences, all in the stock's effect members** (+ 2013 / + 2035:
inside the fifth of its dEf::followEffect_c, + 812 + 276 x 4 - a followed position stepping and
its state): the first run's effect calls (through the effects' vtables) already moved them. The
strict A/B with the same test is identical.

**Self-test** (`RT_GM_SELFTEST=stock`, s_stock_1-1): 48 functions x 300 rounds (the empty ones,
the states' initializes and finalizes that only show / hide panes and set the object's flags, the
five disposes, si_tableAt, si_getIconPictureID, si_setShadowCount) over a scratch object whose
words are small numbers or pointers into the scratch - the low 128 KB compared and put back too:
**14,400 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the players' choice, the menus' background, the credits' count, the item stock, THE END and the time-up (menu-select-stock)
dSelectPlayer_c, dSequenceBG_c, dStaffCreditScore_c, dStockItem_c, dStockItemShadow_c, dTheEnd_c
and dTimeUp_c (d_basesNP, 0x807ABE20-0x807B40AF) are native: 280 functions in
gm_menu_select_stock.c, structured (one function by hand), their 32 states named from the
StateIDs; 74 moved out of the transliteration. `RT_TEST_STOCK=<frames>[,<at>]` creates the
credits' count, THE END and the time-up and walks the five state classes' states. Strict A/B
identical on quicksave / 1-1 / no input / goal and with the test.

## DECOMP.md row (draft)

| menu-select-stock | gm_menu_select_stock.c: SELECT_PLAYER, SEQUENCE_BG, STAFF_CREDIT_SCORE, STOCK_ITEM, STOCK_ITEM_SHADOW, THE_END, TIME_UP (280 functions) | strict A/B identical (4 inputs + RT_TEST_STOCK x 2), register verify, count reach, self-test stock |

## Open items

1. Unreached (56 with the self-test): the stock's item use with a real stock and players (its
   effects), the credits' high-score path, the dStateMgr_c forwarders the game never calls, the
   deleting destructors and the static destroy at exit. A recorded input that opens the world
   map's item stock and uses an item would check it in place.
2. Class-specific fields beyond the layouts / state machines stay numeric (the stock's + 2208
   choice, + 2228 .. stock, + 2224 row, + 784 shadow; the credits' + 648 / + 664 counts ...).
3. ab_inputs/README.md could list RT_TEST_STOCK (docs, left to the coordinator).
