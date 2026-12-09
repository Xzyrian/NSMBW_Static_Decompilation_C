# HANDOFF: stage 6, profile (d_profileNP: the profile list's hooks, the controller screen, the yes / no window and its state templates)

Branch `stage6/profile`, from `main_working` 9d0d6e0. One new file, `runtime/gm_profile.c`
(68 functions, register-exact, structured).

## Extents

d_profileNP's .text is 0x807685E0-0x8076A597 (linked). By NSMBW-Decomp's slices:

| range (linked) | source | class (vtable) | size | functions here |
|---|---|---|---|---|
| 0x807685E0-0x807686CF | runtime/rel_init.cpp, global_destructor_chain.c | the module's runtime (_prolog, _epilog, _unresolved, __register_global_object, __destroy_global_chain) | - | 0: not game code, and `__register_global_object` is already a listed name (the main program's) |
| 0x807686D0-0x8076870F | d_profile.cpp | initProfile / finalizeProlog / finalizeEpilog (profileList: 0x8076A788) | - | 3 |
| 0x80768710-0x80768ABF | bases/d_controller_information.cpp | dControllerInformation_c (0x8076B460), CONTROLLER_INFORMATION | 528 | 8 |
| 0x80768AC0-0x8076A50F | bases/d_yes_no_window.cpp | dYesNoWindow_c (0x8076B970), YES_NO_WINDOW; 8 states | 668 | 57 |

- dYesNoWindow_c's 57: build, constructor, destructor, create / execute / draw / doDelete,
  populateLayout, the 24 state functions, the static init, and the unit's template copies: the
  destructors of sStateMgrIf_c / sStateIDChkIf_c / sStateIDChk_c / sStateFctIf_c / sStateIf_c /
  sFState_c / sFStateFct_c / sStateMgr_c / sFStateMgr_c, sStateMgr_c's ten virtuals,
  sFStateFct_c's build / dispose, sFState_c's initialize / execute / finalize and
  sStateIDChk_c::isNormalID - each named from its vtable slot (the vtables are listed in the file).
- The states: from the sFStateID_c PTMF table (0x8076BAD0; finalize, execute, initialize per
  state, in STATE_DEFINE order), checked against NSMBW-Decomp's source.
- Not here: the five StateID template copies already in gm_state_ids.c (fn_1_1810 / 1840 / 1870 /
  1ED0 / 1F30). 68 + 5 = the row's 73.
- The row is "NSMBW-Decomp has it all": names are its, the offsets are this version's (USA rev 2)
  - e.g. dControllerInformation_c's flags at + 520 / + 521 / + 524, dYesNoWindow_c's at + 648 ..
  + 666. Its code was read for meaning only; nothing copied.

## Functions moved

None: all 68 were recompiled only (no transliteration listed them). `tools/gm_prologues.py` had no
range for d_profileNP: added (0x807686D0-0x8076A598).

## Shared-file changes

- `runtime/hle_funcs.txt`: a new section at the end (68 names).
- `build.py` RUNTIME / `build_linux_clang.sh`: `gm_profile` before `rt_plat_win` / `rt_plat_linux`.
- `tools/gm_prologues.py` RANGES: d_profileNP's game code; `runtime/gm_prologue.c` regenerated.

## How it was made

As en-19 (HANDOFF_en-19.md): my conversion script (not committed), with three additions:
- A jump table's `bctr` (initializeState_OpenAnimeEndWait / ClouseAnimeEndWait's switch on the
  window type: tables 0x8076B888 / 0x8076B8FC) becomes a compare of the target: the table only
  holds two targets, one of them the next instruction.
- Compare chains (a `switch` compiled as compares, e.g. ci_execute's state): a case block that
  nothing falls into and that ends with a jump is moved under its compare, so the chain becomes
  if / else if / else.
- A fix found here: with several skip flags pending, a segment is now guarded by all of them (it
  was only by the nearest label's - ci_execute ran its state-1 block for state 2; the strict A/B
  caught it at field 522). en-19's file has a single flag, so it was not affected.
Six skip flags are left (yn_draw / yn_execute's `a && b` / else, two more in yn_populateLayout,
one in yn_executeState_SelectWait).

## Verification

Common environment, a fresh copy of the user's nand/ per run.

Strict A/B (native vs `RT_GM_VERIFY=orig:<all 68>`):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 28,118 | 0 |
| s_stock_1-1 (430 s) | 23,431 | 0 |
| d_no_input (300 s) | 18,472 | 0 |

Reach (`count:` over s_stock_quicksave): 49 of the 68 - the profile hooks, the controller screen
(all 8), and the yes / no window through the quick save's prompt (build, constructor, create,
execute, draw, populateLayout, all 8 states' functions but the few below, the state templates).
Not reached (19): finalizeEpilog (the module is never unloaded), finalizeState_HitAnimeAfterWait,
sStateIDChk_c::isNormalID, sStateMgr_c's initializeState / finalizeState / refreshState / the four
getters, and the nine template destructors (no input destroys a state manager's members on their
own; the window's destructor, reached, destroys them inline). The empty / small ones among them are
in the self-test.

Register verify (`RT_GM_VERIFY_REGS=1`; the 68 minus the builds, constructors, destructors,
creates, createLayout, the static init and the profile hooks - 46), over s_stock_quicksave:

- The 46 at once: the boot stops at the controller screen. ci_execute / ci_draw verified 511
  calls each with one difference (polls: 34 vs 37, 1 vs 0), then no further frames - double-running
  the screen's execute (its sound and the layout's animations, outside the object's range) leaves
  the boot there. Not a native difference (the strict A/B passes through it); not investigated
  further.
- The doDeletes (ci_doDelete, yn_doDelete) double-run free the layout twice: the title never
  starts. Left out, as en-19's are.
- Without those four and yn_execute / yn_draw / sStateMgr_c::executeState (whose double runs step
  the window's states twice): 39 listed, 14 reached through the quick save's window, 12,786 calls,
  14 differences - all poll counts (executeState_OpenAnimeEndWait 10, executeState_InitWait /
  changeState / sFState_c::initialize: the state changes inside run their animations' polls twice).
  No memory or register differs.

Self-test (`RT_GM_SELFTEST=profile`, at boot from the module's prolog hook): 12 functions x 300
rounds, 3,600 calls, 0 different (the small state initializes / finalizes, the empty ones,
isNormalID, sFStateFct_c::dispose).

## CHANGELOG entry (draft)

- **Stage 6: profile - d_profileNP's game code decompiled (68 functions).** `runtime/gm_profile.c`:
  the profile list's prolog / epilog hooks (initProfile, finalizeProlog / finalizeEpilog),
  dControllerInformation_c (the "hold the Wii Remote sideways" screen) and dYesNoWindow_c (the
  yes / no and OK windows: save, quick save, return to the map, hint movies; its 8 states and the
  module's state-template copies). Names from NSMBW-Decomp, this version's offsets. All were
  recompiled only. Register-exact, structured (jump tables as compares, compare chains as
  if / else). Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1 and d_no_input;
  self-test profile 3,600 calls, 0 different; register verify only poll-count artifacts. HANDOFF_profile.md.

## docs/DECOMP.md row (draft)

| profile: d_profileNP (initProfile .., dControllerInformation_c, dYesNoWindow_c + its state templates; 0x807686D0-0x8076A50F) | gm_profile.c | 68 | track B, register-exact, structured; strict A/B (stock inputs), regs, self-test profile |

## Open items

- Not reached: the 19 above. A directed test could open the window with each type (all its
  populateLayout branches: only the quick save's prompt is reached) - none added.
- Register verify of the controller screen's execute / draw stops the boot (above).
- Six skip flags remain (`a && b` with an else, two in yn_populateLayout).
- The module's runtime functions (_prolog, _epilog, _unresolved, __register_global_object,
  __destroy_global_chain) stay recompiled: they are the linker's, and the REL's
  `__register_global_object` shares its name with the main program's listed one.
- The conversion script is not committed.
