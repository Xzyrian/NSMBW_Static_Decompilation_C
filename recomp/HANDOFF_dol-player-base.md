# HANDOFF: stage 6, dol-player-base (daPlBase_c, the player's base class: main program 0x800460D0-0x8005B3A0)

Branch `stage6/dol-player-base`, from `main_working` ec055b2, `main_working` 8b86829 (docs only)
merged in before the final runs. One new file, `runtime/gm_pl_base.c` (345 functions,
register-exact, structured, no gotos).

## Extent

The row is one unit: NSMBW-Decomp's `d_a_player_base.cpp` (its slice's .text 0x3F950-0x54C20 =
0x800460D0-0x8005B39F here; USA rev 2 = PAL addresses in this part of the main program), 563
functions in `config/symbols.txt`:

| where | functions |
|---|---|
| `gm_pl_base.c` (this row): moved from `gm_d_player_conv.c` | 134 |
| `gm_pl_base.c` (this row): recompiled only before | 211 |
| already native, left where they are: `gm_d_player_base.c` (instance 2's daPlBase_c natives) | 205 |
| `gm_state_ids.c` (the StateID templates), `rt_menu.c` (3) / `rt_retro.c` (2) hooks | 13 |

What the 345 are: daPlBase_c's methods (the states None .. DemoControl with their actions, walking /
jumping / slipping / the hip attack / jump pads / fountains / clouds / the pipe, door, rail and goal
demos, the control demos, power and speed, background checks and collision set-up, side limits,
pressing, sounds and voices, the z position, the timers), the base versions of the 232 virtuals it declares
(dAcPy_c and daYoshi_c override many: the base version runs for the other class or from the
override), the templates and inline functions the compiler emitted in the unit (NMSndObject<N>'s
start / hold / prepare sound and destructors, the state managers' destructors, four this-adjusting
thunks, sLib::calcTimer<s8>) and the unit's static initialiser (the 37 StateIDs).

- 208 have a stack frame (I2_FN; the prologue replayed from `gm_prologue.c`), 137 are leaves; no
  late frames (gm_check_frames.py), no tail call out of a frame.
- Two jump tables (`switch (ctx->ctr)`, each case ending in break / return; check_jumptables.py).

## Names

- **Methods**: 175 from the vtable (daPlBase_c's vtable 0x803084C8 read slot by slot against
  NSMBW-Decomp's virtual declarations in order - fBase_c .. dActor_c .. daPlBase_c, the
  `STATE_VIRTUAL_FUNC_DECLARE` macros expanded to initialize / execute / finalize: 275 slots, the
  table ends where they do; the 49 names already known - the transliteration's, the symbols -
  all agree); 96 matched to `d_a_player_base.cpp`'s definitions by an alignment that scores the
  calls each makes, the status IDs it tests / sets and the size (anchored by the known and vtable
  names); 51 placed by their order and size alone - their comment says "(the name by its place in
  NSMBW-Decomp's source)": treat those as probable; 23 not in the source (templates, inlines,
  thunks, the static init), described "(by use)". NSMBW-Decomp is a reference only (no license):
  names, no code.
- **Fields**: daPlBase_c's (`PL_`, 152 used), dActor_c / dBaseActor_c's (`AC_`) and fBase_c's
  (`FB_`), from NSMBW-Decomp's class layout: its headers laid out by clang for a 32-bit
  big-endian target give the same offsets as the code (mSquishState 916, mTurnSmokeEffect 1172,
  mpMdlMng 3560, mSndObj 3564, mKey 3748, mStatusFlags 4116, mNowBgCross1 4308, mStateMgr 5220 ...
  - every one gm_d_player_base.c named agrees), fBase_c's members 4 lower (CodeWarrior puts its
  vtable pointer at 0x60, clang at 0). A member inside a class with a vtable stays "member +
  offset". Only offsets from a register that holds `this` (a dataflow over each function) are named.
- **Virtual calls**: `VT_<method>` (50) for slots of daPlBase_c's vtable called through `this`.
- **Status IDs**: `STATUS_<name>` (118) for the isStatus / onStatus / offStatus / setStatus
  arguments, from NSMBW-Decomp's `Status_e` (its unofficial names; `STATUS_A5`-style where it has
  none).
- **Addresses**: the StateIDs `SID_<state>` (37, from the static initialiser's dStateBase_c
  constructions: object and name string), the names the other natives already give an address,
  .sdata2 constants by value (`F_0_5`, `D_I2F`), strings by their text (`STR_...`), the rest
  `PB_<section>_<address>` "(by use)" with the word (and the float it reads as). `LIS(name)`: the
  lis half of an address an addi completes.

## How it was made

A conversion script of my own (not committed) on the recompiled bodies (`out/recomp_*.c`): the
prologue's saves and the epilogue's reloads dropped (gm_conv.py's scan; savegpr functions keep
`R(11) = sp + K`), calls as `BL` / `ICALL` (bl / bctrl), tail calls as the PowerPC b, the
statements in the natives' macros (LFS / STFS / FS, gm_u32 ...). Then the control flow
structured: loops from the dominator tree (`for (;;)`, GM_LOOP() exactly on the PowerPC's polling
branches - also the loops entered at their test, where the poll is on the test's branch back into
the body), if / else at post-dominator merges (a return's few statements count as the exit; where
none post-dominates, the first node both arms reach), a branch into another arm's code repeating
that code up to the merge (code size 1.0-1.6x the original's per function), the compiler's
short-circuit chains as `&&` / `||` conditions holding the second test's statements as a comma
expression (in the same order; not where the shared target is a small return and the condition
would hold a call - then nested ifs), the loops' exits to other nodes as their code then `break`.
No gotos, no flags.

A dataflow per function (the registers holding `this` or a known address, constants through
r2 / r13 and lis / addi) names the fields and addresses; the status IDs from the isStatus /
onStatus calls' r4. The script checked: no r0 read between the epilogue's LR reload and the
return; every poll on a back-edge or a loop's entry; the condition chains only over expression
statements.

## Functions moved

- From `runtime/gm_d_player_conv.c` (instance 2's transliteration of daPlBase_c / dAcPy_c, not
  register-exact): 134 static bodies, their comment headers and their `E()` lines deleted (pure
  deletions: 12,427 lines, `diff` shows no added line), and their lines in hle_funcs.txt's
  "the rest the A/B inputs reach" sections (6357 / 6759 / 6860). The file keeps dAcPy_c's.
- The other 211 ran recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 134 lines removed; a new section at the end (`# track B (stage 6):
  daPlBase_c ...`, 345 names).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_pl_base` before `rt_plat_win` / `rt_plat_linux`.
- `runtime/gm_d_player_conv.c`: the removals above.
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`: 185 new prologues).
- `tools/gm_prologues.py` RANGES: no change (instance 2's (0x800460D0, 0x8005B3A0) covers the row).
- Calls by plain symbol to a function now listed -> its `hle_` entry (the recompiled symbol no
  longer exists): `gm_d_player_base.c` (fn_80048EB0, fn_8004D510, fn_8004EDE0, fn_80051590,
  fn_80051930), `gm_py_demo.c`, `gm_menu_select_stock.c`, `gm_en_01 / 10 / 12 / 15 / 16 / 18.c`,
  `gm_obj_02 / 03 / 04 / 06 / 11 / 12 / 13 / 14 / 15 / 16.c` - only the BL / call targets changed
  (the symbol-named ones, e.g. `moveInDirection__10daPlBase_cFPfPf_80052080` ->
  `hle_moveInDirection__10daPlBase_cFPfPf`).

## Directed test (inert without its variable)

`RT_TEST_PLBASE=<frames>`: every <frames> frames of player 1's `daPlBase_c::execute` (in its
entry point, fn_80046BB0 - leave that one out of an `orig:` list) the base class's 126 queries -
the methods that only read the object (no stores, no calls but isStatus), among them the base
versions of the state functions and the empty virtuals dAcPy_c overrides, which no input reaches
- are called on the player through their entry points (the player for a pointer argument, 0 / 1 / 2
in turn for a number, 1.0f for a float) and their r3 / f1 logged (`[plbase]`). The native run's
log and the PowerPC run's must be the same (and the hash: the calls change nothing).

## Verification

Common environment (tools/ab_inputs/README.md), a fresh copy of `recomp/nand/` per run (the
stock save), the build from `build_linux_clang.sh`'s compiler and flags (zig cc -O2).

Strict A/B: a native run vs the same binary with `RT_GM_VERIFY=orig:<all 345>` (for the
RT_TEST_PLBASE runs `orig:<all but fn_80046BB0>`, the hook's entry point), the `.hash` files over
the shorter length (the two runs of a pair get the same wall time; the PowerPC one runs further):

| input | extra | fields compared | different |
|---|---|---|---|
| s_stock_quicksave (560 s) | - | 31,714 | 0 |
| s_stock_1-1 (460 s) | - | 25,121 | 0 |
| d_no_input (320 s) | - | 17,510 | 0 |
| the goal (stock 1-1 input to 88 s, right + jumps; 300 s) | `RT_TEST_POS=5500,4600,-480` (setDemoGoal, the pole, the course clear reached) | 15,419 | 0 |
| 1-1, course_mixed (s_stock_to_course + x_mixed's play from 92 s) | `RT_WARP=0,0,0,0 RT_TEST_PLBASE=60` | 12,389 | 0 |
| 1-castle | `RT_WARP=0,23,0,0 RT_TEST_PLBASE=60` | 14,931 | 0 |
| 7-2 | `RT_WARP=6,1,0,0 RT_TEST_PLBASE=60` | 16,372 | 0 |
| 1-1's bonus room by its pipe | `RT_WARP=0,0,1,3 RT_TEST_PLBASE=60` | 13,746 | 0 |
| 1-tower, area 1 entrance 1 | `RT_WARP=0,21,1,1 RT_TEST_PLBASE=60` | 14,838 | 0 |
| 2-tower's boss room | `RT_WARP=1,21,2,0 RT_TEST_PLBASE=60` | 12,151 | 0 |
| 3-3 on a Yoshi | `RT_WARP=2,2,0,0 RT_TEST_YOSHI=1 RT_TEST_PLBASE=60` | 13,214 | 0 |
| 1-2 with one life (deaths, game over) | `RT_WARP=0,1,0,0 RT_TEST_LIVES=1 RT_TEST_PLBASE=60` | 12,808 | 0 |

The `[plbase]` logs of the hook runs (native vs PowerPC, over the shorter one): identical -
15,624 / 20,916 / 24,004 / 18,522 / 20,790 / 15,120 / 34,776 / 16,506 lines. An earlier build of
the same code (before the final names) also ran identical on the user's own save (game/nand: the
world map at 8-38): s_stock_quicksave 33,474 fields, d_no_input 20,473, the goal input 17,320.
No "GM_FN: no prologue" and no fatal error in any run. `tools/gm_check_frames.py` and
`tools/check_jumptables.py` report nothing.

Reach (RT_GM_VERIFY=count over 14 course / stock runs, the register-verify runs and the hook):
219 of the 345 run. Not reached: 126 - the pipe-roll / water-tank / rail-pipe demos, the control
demos (the cutscenes' scripted walks), the jump pads and the other player's head as a pad, the
fountain and cloud states, the hip attack's base actions and states (dAcPy_c's run instead), the
boss-demo animations, slip / sink-sand / penguin-slip helpers, the base versions dAcPy_c overrides
that read more than the object, NMSndObject's sound templates and destructors. 4 of them are in
the self-test.

Register verify (`RT_GM_VERIFY=@<list> RT_GM_VERIFY_REGS=1`; the list is the 345 minus the
constructor, the destructors and deleting destructors, the static init, preExecute / execute /
postExecute (they run the player's whole frame twice), entryCollision (it puts the collider into
dCc_c's list: run twice the list loops - the game stalled at frame 750) and NMSndObject's sound
starts / position update / thunks (they take sound handles): 316):

| run | functions verified | calls | different |
|---|---|---|---|
| the goal (300 s, ran to the end) | 50 | 689,369 | 194 |
| 1-castle with RT_TEST_PLBASE=60 (the list without half of the queries) | 118 | 521,472 | 8,079 |
| 1-castle, the bonus room, 3-3 on a Yoshi, 1-2: RT_TEST_PLBASE with the whole list (first round) | 174 | 14,287-28,085 | 76-78 |

All the differences are second-run artifacts, the same classes in every run: poll counts
(the sound / effect / quake calls inside run twice - setFootSound, setLandSE, startJump,
checkDispOver, the pipe demos ...); calcHeadAttentionAngle's r3 (it steps the head angles kept in
the model's object, mpMdlMng's model + 508 .. 512, outside the verified range: the second run
starts from the first one's result); changeDemoState's r5 (a bit per player the demo manager
collects: the second run sees the first's bit); executeState_Jump's f2 (left by the jump sound's
stop); memory at player + 0xDFA / 0xDFE (mSndObj + 14 / + 18: the sound object's handle state
after the second sound start) in bgCheck, postBgCross and the pipe demos. No other register or
memory differs. With the whole list, the four hook runs stop in the frame after the hook's first
round (a call to 0 inside nw4r snd's SetPlayerPriority) - only when more than about half of the
126 queries are verified (run twice) in one frame (either half alone runs to the end; the same
hook calls ran 120+ rounds identical in the strict A/B): a verify-mode effect, see open items.

Self-test (`RT_GM_SELFTEST=plbase`, from daPlBase_c::execute's first call - d_no_input's title
demo): the 91 methods that read and write only the object (no calls, no pointers followed) x 300
rounds over random objects and arguments: 27,300 calls, 0 different.

## CHANGELOG entry (draft)

- **Stage 6: dol-player-base - daPlBase_c, the player's base class, native (345 functions).**
  `runtime/gm_pl_base.c`: the rest of the unit d_a_player_base.cpp (0x800460D0-0x8005B39F) - the
  states None .. DemoControl and their actions (walk, jump, slip, hip attack, jump pads, fountains,
  clouds, the pipe / door / rail / goal / control demos), power and speed, background checks,
  collision, side limits, pressing, sounds and voices, the z position, the base versions of the
  232 virtuals it declares, the templates the unit emits (NMSndObject<N>'s sounds, the state managers'
  destructors) and the static initialiser. 134 moved out of the transliteration
  gm_d_player_conv.c, 211 were recompiled only. Register-exact, structured (no gotos); method names
  from the vtable and NSMBW-Decomp's source, fields from its class layout, the status IDs, the
  StateIDs from the static init. Directed test `RT_TEST_PLBASE` (the base class's queries on the
  live player). Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input, the goal and eight course runs (pipes, a tower, a castle, a boss room, Yoshi, deaths) with RT_TEST_PLBASE; register verify 316 functions, only second-run artifacts (polls, the head angles and sound handles outside the object, the demo manager's player bits); self-test plbase 91 x 300, 0 different. HANDOFF_dol-player-base.md.

## docs/DECOMP.md row (draft)

| dol-player-base: daPlBase_c, the player's base class (main program 0x800460D0-0x8005B39F, d_a_player_base.cpp: the rest of the unit - 134 from gm_d_player_conv.c, 211 recompiled only) | gm_pl_base.c | 345 | track B, register-exact, structured; strict A/B (stock inputs, the goal, course / pipe / Yoshi / death runs with RT_TEST_PLBASE), regs, self-test plbase; RT_TEST_PLBASE | **on** | 2026-12-13 (dol-player-base) |

## Open items

- Not reached by any input or the hook: 126 (above). The hook covers only the queries that read
  the object; the control demos (the cutscenes), the pipe-roll / water-tank / rail-pipe demos,
  fountains, clouds and jump pads need courses or hooks that start them (the obj / en rows'
  RT_TEST_SPAWN could place a fountain / jump pad / cloud beside the player).
- The register verify with the hook and the whole list stops after the hook's first round (a
  call to 0 in nw4r snd during the next frame) once more than about half of the queries are run
  twice in one frame; each half runs to the end, and the strict A/B with the same calls is
  identical. Probably the verify's double runs of the frame's sound calls; worth a look with a
  smaller hook period.
- 51 method names are placed by their order and size only ("(the name by its place in
  NSMBW-Decomp's source)"): probable, one-off errors possible (two such were found and corrected
  by the status IDs each tests: updateFunsuiPos / releaseFunsui).
- `gm_d_player_base.c` still has its "written but off" versions of four of these
  (fn_80048170, fn_800483F0, fn_800536A0, fn_800565E0 under `#ifdef PL_BASE_UNREACHED`): building
  with that define would now define them twice - the blocks can go.
- dAcPy_c's transliterated functions stay in gm_d_player_conv.c (the dol-player row).
- The classes' fields inside members that have a vtable (mCc, mBc, the effects, mSndObj, mKey,
  the state managers) stay "member + offset"; mNowBgCross1 / 2's bits (BGC_*) are numeric.
- The conversion script is not committed (as the earlier rows').
