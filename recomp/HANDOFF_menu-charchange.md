# HANDOFF: stage 6, menu-charchange (the character select's layout classes)

Branch `stage6/menu-charchange`, from main_working e2b17b1 (still the latest at the push).

## Extents

d_basesNP, linked **0x8076D8C0-0x80773F6F**, four units (one profile each), all in the new
**runtime/gm_char_change.c** (198 functions):

| unit (linked) | profile (id) | class (by the profile; vtable) | size | functions here |
|---|---|---|---|---|
| 0x8076D8C0-0x8076DF1F | CHARACTER_CHANGE_INDICATOR (738) | dCharacterChangeIndicator_c (0x8093E408) | 592 | 11 |
| 0x8076DF20-0x8076F40F | CHARACTER_CHANGE_SELECT_ARROW (737) | dCharacterChangeSelectArrow_c (0x8093E598) | 624 | 48 (+ mVec3_c's weak dtor) |
| 0x8076F410-0x80772A8F | CHARACTER_CHANGE_SELECT_BASE (735) | dCharacterChangeSelectBase_c (0x8093EAC0) | 756 | 96 |
| 0x80772A90-0x80773F6F | CHARACTER_CHANGE_SELECT_CONTENTS (736) | dCharacterChangeSelectContents_c (0x8093F540) | 696 | 42 |

The units end at the last one's static init (0x80773C00) and the two StateID functions after it;
COLLECTION_COIN's unit starts at its build, 0x80773F70. Each class is a dBase_c with an
m2d::EmbedLayout_c (+ 112; the base's + 144); the three select classes have a state machine
(+ 520 / + 552 / + 524: the wrapper, sStateIDChk_c, sFStateFct_c, sFState_c, the owner, then the
dStateMgr_c) whose StateIDs the units' static inits register - 5 for the arrow, 20 for the base, 3
for the contents, their initialize / execute / finalize functions named from the StateID names
(the member pointers in the units' data: finalize, execute, initialize). The units also hold their
copies of the state templates (sFStateFct_c's build / dispose, sFState_c's initialize / execute /
finalize, the dStateMgr_c forwarders, sStateIDChk_c::isNormalID, the deleting destructors).

**Left where they are (25 of the range's 223):** the StateID template copies (15, gm_state_ids.c's
generated entries) and the functions the user's own runtime overrides - rt_chars.c (the roster:
the arrows' OnStageWait / HitAnimeEndWait executes fn_2_E90 / fn_2_1290, the base's
isCharacterLocked, calcContentsIcon, initDecidedCharacter, initOption, readyContents,
executeState_SelectWait - fn_2_2510, 2600, 26D0, 26F0, 2770, 3170 -, the contents'
dispNextConPicture fn_2_5AB0) and rt_gamesetup.c (the base's executeState_SelectStartWait,
fn_2_2DF0). Their `hle_` entries are the user's (they call `orig_`); natives there would replace
the user's behaviour. The natives call them through their `hle_` entries.

**Functions moved:** 101 from gm_bs_bases.c (the module's transliteration: their bodies, `E()`
lines and hle_funcs.txt lines), the other 97 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 101 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 101 old lines removed; a section at the end, "track B (stage 6): the
  character select's layout classes ... 0x8076D8C0-0x80773F6F", with the 198 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_char_change.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py; the range was already covered) - the
  new entries for the 97 newly listed functions.

## How it was made

The recompiled bodies converted by a script into the gm_i2.h form, the stack locals of r14-r31
kept (the dropped-access detector's 5 functions with frame locals checked: every access present),
the branches restructured by a second script (no gotos left), then named (the profiles, vtables,
StateIDs; the rest by use - 6 comments say "probably"). Addresses are #defines (the vtables, the
profiles / unit data, the StateIDs in bss, the state templates' vtables, the layout tables, the
floats); the structural fields too (FB_PARAM, FB_VTABLE, the layouts, the state machines,
CB_PLAYER). Most class-specific fields (+ 568, + 644, + 724 ...) stay numeric (open item).

## Directed test: RT_TEST_CHARSEL

The stock menus (rt_gamesetup.c / rt_menu.c) take the cards past most of the base's states (the
cards sit in ConnectWait: no input reaches SelectStartWait .. ExitAnimeEndWait).
`RT_TEST_CHARSEL=<frames>` (inert without it; in the base's preExecute wrapper) moves player 1's
card (CB_PLAYER 0) every <frames> frames to the next of the base's 19 states through its state
machine's changeState (as rt_gamesetup.c's change_state), giving it controller 1 (+ 728) each time
- the states read the controller (a card without one calls through a null pointer). A test of the
code, not a game. Its strict A/B leaves the base's preExecute (the hook's wrapper) out of the
`orig:` list - a hook in a listed function's wrapper doesn't run in the PowerPC run.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 198>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 30,833 | 0 |
| s_stock_1-1 (300 s) | 19,459 | 0 |
| d_no_input (300 s) | 21,158 | 0 |
| the goal recipe (420 s) | 24,669 | 0 |
| s_stock_quicksave, `RT_TEST_CHARSEL=60` (300 s; the list without the base's preExecute) | 19,189 | 0 |

(The cards live from the boot to the end - the base's execute runs ~98,000 times in a quicksave run -
so every input runs their per-frame code.)

**Register verify** (`RT_GM_VERIFY=<144: the 198 without the constructors, destructors, creates,
builds, static inits, doDeletes, the layouts' setup and the four draws> RT_GM_VERIFY_REGS=1`,
s_stock_quicksave, 300 s): **61 reached, 3,605,373 calls**; with `RT_TEST_CHARSEL=60` (the list
without the base's preExecute, the hook's wrapper): **103 reached, 1,166,647 calls**. The draws
are left out because each registers the layout in the draw list (m2d::Base_c::entry): a second
run links the node twice and the list loops (the first verify run hung there). The differences are
second-run artifacts - 120 poll counts in the executes, the states that start a layout animation or
a sound (enableNonLoopAnim, startSystemSe: the first run already started it, so the second run's
animation / sound code loops a different number of times) and a leftover volatile register from
those callees' different paths (f0 in the base's execute, f12 / r7 in the arrow's); no memory
difference. The strict A/Bs above are the check.

**Self-test** (`RT_GM_SELFTEST=charsel RT_GM_VERIFY_REGS=1`, s_stock_quicksave): 13 functions x 300
rounds over a scratch object whose pointers lead into the scratch (the empty functions, isNormalID,
the two disposes, CheckIfWeCantDoStuff, the base's frame panes and decided-character release, the
contents' count): **3,900 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the character select's layout classes (menu-charchange)
dCharacterChangeIndicator_c, dCharacterChangeSelectArrow_c, dCharacterChangeSelectBase_c and
dCharacterChangeSelectContents_c (d_basesNP, 0x8076D8C0-0x80773F6F) are native: 198 functions in
gm_char_change.c, structured (no gotos), their states named from the StateIDs; 101 moved out of the
transliteration. The roster's overrides (rt_chars.c) and the game setup's (rt_gamesetup.c) stay
theirs. `RT_TEST_CHARSEL=<frames>` walks player 1's card through the base's states; strict A/B
identical on quicksave / 1-1 / no input / goal and with the test.

## DECOMP.md row (draft)

| menu-charchange | gm_char_change.c: the character select's four layout classes (CHARACTER_CHANGE_INDICATOR / _SELECT_ARROW / _SELECT_BASE / _SELECT_CONTENTS), 198 functions | strict A/B identical (4 inputs + RT_TEST_CHARSEL), register verify, self-test charsel |

## Open items

1. The class-specific fields beyond the layouts / state machines stay numeric - their writers need
   reading (the base's + 640 / + 644 lists, + 660 .. + 668 flags, + 724 / + 728 / + 736 indices,
   + 748 scale; the contents' + 628 numbers, + 644 .. + 664 counts and characters).
2. The 25 functions left to rt_chars.c / rt_gamesetup.c / gm_state_ids.c have no natives; if the
   roster's overrides should call natives instead of `orig_`, that is the user's code to change.
3. ab_inputs/README.md could list RT_TEST_CHARSEL beside RT_TEST_YOSHI (a doc, left to the
   coordinator).
