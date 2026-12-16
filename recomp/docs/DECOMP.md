# Decompiling the game code (track B)

> **2026-12-01: the 8-player module is removed (docs/STOCK.md).** Everything below about the
> module's functions (`mod_...`, `mfn_...`, `tools/mod_class_funcs.py`, `linked/mod_*.json`) is
> history: those tools and the files of the module's versions (gm_mj2d_*, gm_save_mng, gm_info,
> gm_py_mng, gm_py_demo, gm_py_key, gm_py_player, gm_d_gamedisplay, gm_d_fukidashi*,
> gm_d_gamecom, gm_d_nand, gm_d_sc_wmap, gm_d_sc_stage, gm_d_wm_se / _subplayer / _map /
> _player, gm_d_course_*, gm_d_select_player, gm_d_continue, gm_d_stock_item, gm_d_multi_course,
> gm_d_staff_credit, gm_d_small_score, gm_mj_conv) are gone - the game's own versions of those
> classes run recompiled again, to be decompiled on the game's code (STOCK.md stage 6). The
> method, the tests and every file on the game's own code are unchanged.

Track B of `docs/NATIVE_ROADMAP.md`: the game's own code becomes readable C, class by class,
replacing the recompiled PowerPC translation (`fn_XXXXXXXX`, `mod_fn_...`). The goal is source
someone can read and change, that does exactly what the game did.

Files: `runtime/gm.h` (the conventions below), `runtime/gm_verify.c` (testing),
`runtime/gm_<class>.c` (one per class or close group of classes).

## How a function is replaced

1. Find its recompiled name. Game functions: `fn_<address>` (USA rev 2), or the symbol name.
   The 8-player module's: `mod_<name>` without the `_<module address>` suffix, e.g.
   `mod_fn_800CE060` for `mod_fn_800CE060_8180D094` (the module's replacement of the game's
   `800CE060`). `python3 tools/mod_class_funcs.py <class>` lists a class's module functions
   with their recompiled names, sizes and source names (from `linked/mod_source_names.json`).
   The recompiled bodies are in `out/recomp_*.c` (`grep -n "void mod_fn_800CE060_" out/*.c`).
2. List the name in `runtime/hle_funcs.txt` under a `# track B: <class> (<file>)` heading. The
   recompiler then calls `hle_<name>(ctx, base)` and keeps its translation as `orig_<name>()`.
3. Write the class in `runtime/gm_<class>.c`:
   - readable functions (`dMj2dGame_getCoin(self, player)`), named after the class and its
     source names (NSMBW-Decomp for the game, PAL addresses ported with our address map;
     mkwcat's nsmbw-project for the module);
   - the field offsets as named constants, each checked against the recompiled code that reads it;
   - at the end, the entry points: `GM_HLE_VOID(name, lo, len) { ... }` or
     `GM_HLE_INT(name, lo, len) { GM_RET(...); }` that take the PowerPC arguments
     (`GM_ARG(0)` = r3 ...) and call the readable functions. `[lo, lo + len)` is the memory the
     call may change (for the verifier).
4. Add the file to `build.py` (`RUNTIME`) and `build_linux_clang.sh` (just before `rt_plat_*`).

## Objects stay in guest memory

As long as any recompiled function still touches an object, it stays where the game put it, in
the Wii's big-endian layout: decompiled code reads and writes it through `gm_u8/u16/u32/s8/...`
(`gm_u32(self + MJ2D_SCORE)`), never through a native struct. Native structs come per subsystem
once nothing recompiled is left touching it. Variables of our own go in guest memory or in an
`RT_STATE_FILE` file, so save states and rollback keep working.

## Exactness

The deterministic replay (`RT_DETERMINISTIC=1`) must stay identical, so a decompiled function
must do what the PowerPC code did, to the bit:

- **The same memory writes and return value.** Sign or zero extension as the PowerPC code leaves
  r3 (`lbz` -> zero-extended, `extsb` -> `gm_s8`), 32-bit wrap-around of `mulli` / `rlwinm`
  address arithmetic, signed vs unsigned compares as the code has them (`cmplw` vs `cmpw`).
  Bugs are kept: the module's `std::bitset<70>` sets a bit in all three words, so ours does too.
- **The same guest calls, in the same order.** A function not decompiled yet is called with
  `GM_CALL(address, n, args...)` (or `GM_VCALL` for a virtual call); it keeps its own polls.
- **The same number of loop back-edges.** The recompiled code polls (`PPC_POLL`) on every loop
  back-edge, and in deterministic mode every 256th poll advances the virtual clock and may
  deliver an interrupt. A decompiled loop calls `GM_LOOP()` as often as the PowerPC loop branches
  back: a counted loop (`mtctr` / `bdnz`) of n iterations branches back n - 1 times, so the loop
  ends `if (i < n - 1) GM_LOOP();`. Not only loops: *any* branch to a lower address polls - the
  compiler sometimes places an `if`'s other half above it, so a plain `goto` back polls once
  (`dInfo_c::initStage` has two). Read the recompiled body for where the `PPC_POLL()`s are.
- **Addresses from the code, computed by a script.** (`python3 -c "print(hex(0x80330000 - 27048))"` - CHANGELOG 38: six vtable addresses worked out by hand were wrong.) Then `python3 tools/gm_check_consts.py` flags any address constant the recompiled code never uses.
- **Addresses from the code, computed with care.** `lis r3, 0x8043; addi r3, r3, -24200` is
  `0x80430000 - 0x5E88 = 0x8042A178` (the `addi` is signed). Three of `dInfo_c`'s globals were
  first wrong this way, and one array offset: the self-test showed two, rechecking every
  constant found the third. It happened again with the game's dInfo_c (2026-12-03: `0x80360000 - 29356`
  is m_startInfo at 0x80358D54, not 0x8035B354); the strict A/B caught it at the first stage
  start, a state written at that field (RT_SNAP_SAVE) and compared byte by byte showed where.

- **The same non-volatile registers at each call.** Before calling another function the PowerPC
  code often holds its own values in r14-r31 (the callee saves them into its frame). Those dead
  stack words can end up in the heap later (the game copies uninitialised locals), so a native
  should put the same values into `ctx->r[N]` before a nested call and restore the entry values
  on return - see `NV_KEEP` in gm_bg.c (CHANGELOG 37: 4 heap words differed without it). Also
  set `ctx->lr` to the PowerPC return address before calling another native directly.

What a native function changes differently, harmlessly: the guest stack below the stack pointer
(the PowerPC version's frame, dead after it returns) and volatile registers saved in a thread's
context at a switch. `RT_DET_HASH_LIVE=1` leaves both out of the state hash, and the SDK's private stacks
(OSSwitchFiber, 4 KB each: the Wii remote libraries' alarm handlers, `rt_det.c`).
One more, rarer: the game sometimes copies an uninitialised local into an object, so a dead
stack word the PowerPC version left (a back-chain pointer) can show up for a field in a heap
object, where the native version leaves 0. That is a single-field difference in the A/B hashes
that heals at once; check it with `RT_DET_DUMP_AT` / `RT_DET_PEEK` (a stack address vs 0) rather
than accept it blindly. Once many functions are native such words can persist (an object
lives on with the copied word), and then the hashes never match again: compare the whole memory
instead - `RT_DET_DUMP_AT=F RT_DET_DUMP_MEM=1` in both runs, then
`python3 tools/memdiff.py before.hash.mem after.hash.mem after.hash.pages`. A handful of words,
each a code address (a saved LR) in the PowerPC run, at a late field, means the game never read
them; anything else is a real difference.

## Testing

Two checks, both with the same binary:

- **Function by function:** `RT_GM_VERIFY=1` (or a comma list of names) runs the PowerPC version
  of each decompiled function first, on the same registers and memory, with interrupts held off;
  then puts the memory back and runs the decompiled one. Return value, memory `[lo, lo + len)`
  and poll count must agree; differences go to the `gm` log with the arguments (first 10 per
  function), and the totals are printed at exit:
  `gm: verified mod_fn_800CE0F0    1234 calls, 0 different`. `RT_GM_VERIFY_FATAL=1` stops at
  the first difference.
- **Every function, with random inputs:** `RT_GM_SELFTEST=1` (or class tags: `mj2d`) makes a
  class's file call each of its entry points with random arguments in range and random object
  contents, against the PowerPC version, once - the first time the game uses the class (the object,
  the options it reads and the poll counter are put back afterwards). This reaches the functions
  a test run doesn't: `dMj2dGame_c` runs 400 rounds of all 48. A self-test changes nothing the
  game sees, but it isn't meant for deterministic comparisons.
- **What a range must cover.** The PowerPC version runs first and its writes inside the ranges
  are put back; writes outside them stay. So the ranges have to cover everything the function and
  the guest functions it calls change (a guest call that sets a value is harmless twice, one that
  counts is not), and the self-test randomises those same ranges.
- **Inputs that play:** `RT_AUTOPRESS` masks are Wii Remote core bits: 2 = `100`, 1 = `200`,
  d-pad down = `004` (right with the remote sideways); `001` is d-pad left. Our title menu takes
  only 2 or A. Start: `100` (2) every 2 s from 8 s to 66 s (title -> Single player -> Game Select
  -> 1-1), then `70:204:300000` (right + run held) and a jump `:100:350` every 1.3 s from 71 s -
  deaths, restarts, stomps, coins. Add ``. `RT_WARP=w,l,a,e` (0-based) swaps the first
  level started (`3,0,0,0` = 4-1). The old sequence with mask `1` never leaves the title: it only
  runs the title's demo plays (real levels with enemies - a useful second test).
- **Stack frames:** a native function must leave the guest stack as the PowerPC code would:
  the game copies uninitialised stack words into the heap and keeps stack addresses. Start each
  decompiled function with `GM_FN(address)` (gm.h): it pushes the PowerPC frame and replays its
  prologue - the saved LR (`ctx->lr` at entry), saved GPRs / FPRs / `psq_st` - from the table in
  `runtime/gm_prologue.c`, and pops it on every return. That table is generated:
  `python3 tools/gm_prologues.py` reads the prologues from `out/recomp_*.c` for the addresses
  named in `FN(` / `GM_FN(` lines - rerun it after adding functions or a module (a missing address
  logs `GM_FN: no prologue for X`; extend `RANGES` in the script for a new address range).
  `GM_FRAME(n)` pushes a bare frame of n bytes. What is still not exact: a native's own locals,
  and a guest function called with `GM_CALL` saves LR = 0 instead of the real return address.
- **The 8-player module patches some functions at entry** (`if (g_mod_on) { mod_X(...); return; }`
  at the top of the recompiled body). Replacing such a function with `GM_HLE` silently turns the
  module's version off. `python3 tools/check_hle_mod.py` lists the hle'd functions whose body
  starts with that handover; each must call the module itself when `g_mod_on` (see
  `gm_s_state.c`: `fn_8015F910`, `fn_8015FC10`).
- **Which functions to switch on:** only those a test run reaches. To find them, redefine
  `GM_HLE` for a moment in the file so each entry logs its first call to a file (see CHANGELOG
  36), put all names in `hle_funcs.txt`, run the three inputs, keep the reached ones (and empty
  bodies), list the rest in the file as written but off.
- `GM_CALL(f, n, ..., GM_CALL(...))` doesn't compile: a macro isn't expanded inside itself.
- **Finding which native causes a blip** (part 42): patch `GM_HLE` in gm.h for the session
  (don't commit it) so each entry can fall back to its PowerPC version at run time:
  `#define GM_HLE(name) __attribute__((weak)) void orig_##name(ppc_context *, uint8_t *); static void gmb_##name(ppc_context *, uint8_t *); void hle_##name(ppc_context *ctx, uint8_t *base) { static int off_ = -1; if (off_ < 0) off_ = gm_off_(__FILE__, #name); if (off_ && orig_##name) { orig_##name(ctx, base); return; } gmb_##name(ctx, base); } static void gmb_##name(ppc_context *ctx, uint8_t *base)`
  with `gm_off_` matching `RT_GM_OFF` ("all", or a comma list of file and function names). One
  build, then bisect with ~100 s runs against base0 (`RT_DET_DUMP_AT` at the blip's field shows
  the words). Natives call each other directly, so turning an entry off only reroutes the calls
  from recompiled code: bisect by file first. Part 42 found this way: gm_s_state.c (no NV mirror,
  LR = 0, the module's sStateID_c::number inlined instead of called, a missing frame) behind the
  4359 / 5191 blips, gm_f_base.c (the packs didn't copy their pointers to member functions to the
  stack) behind 1984-1985, and a tools/gm_prologues.py bug (below).
- **gm_prologues.py and r0:** a prologue's `mflr r0; stw r0, ...` is the LR save; until part 42
  the scanner kept treating r0 as LR after it was reloaded, so a later store of r0 (data the
  function copies to its frame before its first call) was replayed as the LR: 16 functions had
  wrong words in their replayed frames. Fixed.
- **Volatile registers:** a callee can store a volatile register it never set (a variadic
  function spills r3-r10; nw4r's animation results copy uninitialised stack words), so in the
  hottest paths a native leaves the callee's volatile registers as they come back (no
  save / restore around the call) - see fBase_commonPack's ptmf_scall. GM_CALL / GM_CALLR restore
  r0-r12 after the call; the single-word blip left in 1-1 (field 863, a ChrAnmResult's unused
  rawR.z, 1.0 vs 0) is this kind of residue.
- **`GM_CALLR(ra, f, n, ...)`** (gm_nv.h) is GM_CALL with LR = the PowerPC return address (the
  `ctx->lr = 0x...` before the call in out/recomp_*.c) instead of 0: a callee with a frame saves
  LR, and that dead stack word can be copied later (part 41: a heap's adjust, called from
  mHeap::adjustFrmHeap, left 0 where the game had 0x8016E790 - a 2-field blip in 1-1). Tail
  calls: `GM_CALLR(ctx->lr, ...)`. Use it in new code; `tools/gm_callr.py file.c` converts the
  unambiguous GM_CALLs of a file (part 41 ran it on instance 1's older files).
- **Register-exact natives, `RT_GM_VERIFY_REGS=1`** (part 44): with `RT_GM_VERIFY=<list>` it also
  compares every register the PowerPC version leaves (r0-r31, FPRs, ps1, CR, LR, CTR, XER) and logs
  the first one that differs. New natives - leaves especially, they are called the most - pass it:
  mirror the last compare's CR field (cror bits included), the record forms' CR0, XER[CA] of
  addc / subfic, the temporaries in r0 / r4-r12 / f0-f13 and both paired-single halves (lfs and
  single arithmetic set both, fmr / fneg / fabs / frsp / lfd only ps0); a framed function ends with
  r0 = its entry LR (the epilogue's reload). Guest calls whose registers are the result:
  **`GM_CALLV(ra, f, n, ...)`** (no save / restore) and **`GM_TAIL(f, n, ...)`** (b f). See
  gm_s_lib.c / gm_c_lib.c. The older natives fail it (to be fixed: TODO).
- **Verifying a native whose calls change memory outside its ranges** (layout / animation calls):
  RT_GM_VERIFY runs the PowerPC version and then the native, so those calls happen twice - the
  memory compare is meaningless there, but the register compare still holds where the second run
  sees the same state. gm_d_wipe.c builds that way with `-DGM_WIPE_VERIFY` (compile that one file
  with it, link a separate test binary); its draws can't be verified at all (a layout entered
  twice stalls the game). Poll-count differences in such runs come from the doubled animation.
- **ps1 of f14-f31 leaks** (part 48): the PowerPC code saves an FPR with stfd / lfd (ps0 only), so
  the second half comes back as the callees left it and the caller sees that. GM_NV_KEEP restores
  ps1 only for the FPRs the original prologue saves with psq_st (needs GM_FN for that function);
  a native that loads an FPR it keeps must set both halves as lfs would (NV_FL). Finding a word
  written differently: `RT_DET_WATCH_AT=<field> RT_DET_WATCH=<page> RT_DET_WATCHW=<word>` (rt_det.c)
  logs each write to it with a backtrace and registers; compare base and build.
- **Instance 2's natives (`gm_i2.h`)**: the module classes (gm_mj2d_*.c, gm_save_mng.c, gm_info.c,
  gm_py_mng.c) are register-exact the same way, with a few helpers: `CMPS` / `CMPU` (compares into
  CR0), `NONZERO(t, d, v)` (addic / subfe), `SRAWI31`, `BL(ra, fn)` (a call as bl: LR = the return
  address, the callee's registers are the result - natives call other natives through their
  `hle_` entries with the registers set, so the callee's residue is the PowerPC one) and
  `I2_FN(addr)` (GM_FN + GM_NV_KEEP + r0 = LR at the end). Loops that keep their state in
  r25-r31 keep it there (`NV_R`) whenever they call out, so callees save the same words.
  `RT_GM_VERIFY=<list>` with long lists works (the list buffer is 16 KB; it was 1 KB, and names
  past it were silently not verified), a call may give up to 16 ranges, and a self-test entry
  whose letters start with `!` is a static function (the letters start at r3).
- **Guest calls that draw random numbers** (dGameCom::rnd / rndInt, cRandom_c at 0x80429F44) are
  state too: the verify's double run draws twice and the second draw differs, so a function that
  shuffles (daPyDemoMng_c::genCourseInList) lists the random state as one of its ranges.
- **Natives whose virtual calls change the world** (daPyMng_c::update, executeLastPlayer /
  executeLastAll: each player's frame) can't be verified call by call - the double run plays the
  players twice; their test is the A/B. Likewise a native whose result comes from a counter the
  first run already moved (daPyMng_c::addScore returns the HUD's score) or that starts a sound
  twice (decRest: one poll more), and the self-test must not reach a function that starts music
  (setCourseInStarBGM in a self-test kept the title from going on).
- **Test with no input too**: the attract demos (title left alone, ~19,000 fields) reach enemies and models the recorded inputs don't (part 55 found a divergence and 11 blips there). Run it in every A/B.
- **Parallel A/B runs need separate game roots**: the runs rewrite nand/shared2/sys/SYSCONF, so two copies started together from one root can boot from different SYSCONF contents (a difference from field 1, part 52). Give each its own root - links to recomp/'s files plus a fresh copy of nand/.
- **A computed `GM_FN` address** (`a = end ? 0x... : 0x...`) needs `/* FNADDR */` on the line holding the addresses too (part 51: three functions ran frameless and blipped 1-1 until marked). Check every A/B log for "GM_FN: no prologue".
- **`GM_FN(x)` with an address that isn't a literal on that line** (a table, a parameter): mark
  the line(s) holding the addresses `/* FNADDR */`, or tools/gm_prologues.py won't generate their
  prologues (the log says "GM_FN: no prologue for ..." and no frame is pushed).
- **Plain `GM_HLE`** functions run decompiled even with `RT_GM_VERIFY=orig`: their A/B baseline is
  a build without them in `hle_funcs.txt` (`BUILD_TMP=/tmp/base ./build_linux_clang.sh`).
- **The strict A/B (instance 1's files, 2026-10-18):** `RT_GM_VERIFY=orig` doesn't remove a
  native's side effects on the stack, so compare against a build with none of the files at all:
  cut `hle_funcs.txt` before the line `# track B (instance 1): cLib ...`, drop
  `gm_c_list gm_f_list gm_f_base gm_f_manager gm_s_state gm_d_base gm_d_actor gm_d_enemy gm_d_enemy_death gm_d_enemy_carry gm_bg gm_m3d gm_m3d_scene gm_m3d_anm gm_m_mtx gm_m_heap gm_m_allocator gm_m_fader gm_d_cc gm_m_2d gm_m_frustum gm_state_ids` from the
  runtime list (their `orig_` names don't exist without the hle entries), build it to another
  `BUILD_TMP`, then run both with the same inputs and compare the per-field hashes and the memory
  (`RT_DET_DUMP_AT`, `tools/memdiff.py`). Part 35's result (1-1 to field 15 778, title demos to
  18 184): memory identical at field 12 000, hashes identical but for a few single fields that
  heal (a module quicksort that reads uninitialised stack floats, and the LR = 0 above). This A/B
  found two real bugs the per-function verifier could not (see CHANGELOG 35).
- **The whole game:** a deterministic run with fixed inputs (`RT_AUTOPRESS`), once with
  `RT_GM_VERIFY=orig` (the PowerPC versions run instead: the "before") and once without (the
  decompiled versions), both with `RT_DET_HASH=file RT_DET_HASH_LIVE=1`. The per-field hashes must
  match field for field.

```sh
P="$(tr -d '\n ' < inputs.txt)"
env NSMBW_RENDERER=null RT_DETERMINISTIC=1 RT_DET_UNPACED=1 RT_AUTOPRESS_FRAMES=1 \
    RT_AUTOPRESS="$P" RT_DET_HASH_LIVE=1 RT_DET_HASH=before.hash RT_GM_VERIFY=orig ./nsmbw_linux game
env ... RT_DET_HASH=after.hash ./nsmbw_linux game
cmp before.hash after.hash
```

`RT_GM_VERIFY=orig:name,...` instead runs only the listed PowerPC implementations and leaves every
other native enabled. Use this to isolate world-changing functions without double-invoking them.
`RT_AUTOPRESS_FRAMES=1` makes the autopress times count game-frame seconds (the usual `8`, `10`, ...
script stays in those units). **Part 71's frame-4900 replay was a false positive:** it entered
`StateID_DemoDown` before reaching the world map, so it tested death, not a clear. The corrected,
repeatable genuine 1-1 clear (from `recomp/`) is:

```sh
P=""
for t in $(seq 8 2 32); do P="${P}${P:+,}${t}:100:300"; done
P="${P},60:204:300000"
export NSMBW_RENDERER=null RT_DETERMINISTIC=1 RT_DET_UNPACED=1
export RT_AUTOPRESS_FRAMES=1 RT_AUTOPRESS="$P"
export RT_TEST_POS="2700,6640,-560"
timeout 40s ./out/nsmbw.exe game
```

On Windows the game log is `nsmbw_log.txt` in the same directory. The warp leaves right+run unheld
until frame 3600 so the camera (initially around x=603) can catch up and load `EN_GOALPOLE` at frame
3645. `setDemoGoal` follows at frame 3655 with the player at `(6698.2, -592.0)` and the castle at
x=6944; pole, jump, pose, castle, `ProcGoalSettleUp`, `ProcGoalEnd`, and the world-map transition
from `8005C648` then occur without `StateID_DemoDown`. The opt-in position hook sets both current
and last positions. A bounded scroll-limit hold, active only for this test's frame window and only
before the goal demo starts, permits that camera catch-up; normal scrolling resumes at the goal or
after 1200 frames. Assist-mode settlement still needs a separate input.

The verifier catches what it should: a sign-extension slip in `getCoin` (`gm_u8` for `gm_s8`)
showed as 92 of 400 self-test calls different, a missing `GM_LOOP()` in
`getTotalWorldCollectCoin` as "83 polls (PowerPC 125)" on every call.

**Floating point.** Use the recompiler's primitives from `ppc_context.h`: `ldfs(base, a)` /
`stfs(base, a, d)` for float loads and stores and `frsp(x)` around each single-precision
operation (`fadds a, b` is `frsp(a + b)` on doubles; `fmadds` is `frsp(a * c + b)`, written as
one expression, as the recompiler writes it). Then the results match bit for bit. Comparisons
(`a < b`) behave like `fcmpu` (false with a NaN).

**Addresses from NSMBW-Decomp's slices** (`slices/wiimj2d.json`, `.text` offsets): add
0x80006780 for this game (USA rev 2) - e.g. d_base.cpp's 0x65CA0 is dBase_c's constructor at
0x8006C420. Then check against the recompiled names (`out/recomp_table.c`) and the module's replacements (`linked/mod_patches.json` "replace").

## Status

| Class | File | Functions | Verified |
|---|---|---|---|
| `dMj2dGame_c` (the game's own save slot, STOCK.md stage 6: 0x980 bytes, revision 14.0, 4 players) | `gm_mj2d.c` | **all 48 on** | 2026-12-03: register-exact verify of every one on s_stock_1-1 (up to 43k calls each) + self-test 47 x 300; strict A/B identical (s_stock_1-1, d_no_input) |
| `dMj2dHeader_c` (the game's own save file header, stage 6) | `gm_mj2d.c` | **all 9 on** | 2026-12-03: as dMj2dGame_c (self-test 9 x 300) |
| `dSaveMng_c` (the game's own save manager, STOCK.md stage 6: construction, the slots and their copy, the file image and its CRCs, the four NAND save starts in a 16 KB aligned frame built by hand, prepareSave / initLoadGame / loadQuickSaveData) | `gm_save_mng.c` | **19 on** (all of the class, 0x800E0180-0x800E1940) | 2026-12-03: register-exact verify of 12 (0 different, up to 54,279 calls) on s_stock_1-1 and the new s_stock_quicksave; self-test 7 x 300; strict A/B identical on d_no_input and s_stock_quicksave (31,991 fields: the quick save, continuing from it, the temp save). No input reaches startNandSave or the header-only save |
| `dNandThread_c` (the game's own save file thread, STOCK.md stage 6: the commands, the thread's loop, existence / space checks, save with the banner, load with its size / "SMNE" / CRC checks, delete, the NAND results) | `gm_nand.c` | **24 on** (all of the class, 0x800CEC10-0x800CFBE0) | 2026-12-03: strict A/B identical on s_stock_quicksave (32,314 fields; the written wiimj2d.sav and banner.bin byte-identical) and d_no_input; self-test 4 x 300 (setResult over every NAND result, checkCRC with right and wrong CRCs); register-exact verify of the leaves called from PowerPC code. The thread's loop is native, blocking in OSWaitCond on its fiber |
| `daPyDemoMng_c` (the game's own players' demo manager, STOCK.md stage 6: the goal, the course clear and its fireworks, the control demos, the course-out list and the order into the next area) | `gm_py_demo.c` | **51 on** (all of the class, 0x8005B3A0-0x8005D7C0) | 2026-12-03: the goal (stock 1-1 input + RT_TEST_POS near the pole) and a pipe entrance (RT_WARP=0,0,1,3): strict A/B identical against `RT_GM_VERIFY=orig:<the class>`, register-exact verify 0 differences but poll counts / rndInt's seed in the calls that can't run twice; s_stock_1-1, d_no_input, s_stock_quicksave identical; self-test 14 x 300. Not reached by any input: the fireworks, the control demos, fn_8005D6B0, more than one player |
| `dGameDisplay_c` (the game's own in-game HUD, STOCK.md stage 6: the layout, lives / coins / time / score / Star Coins, the boxes behind the players, the grey-out, the effects, the pause and goal states, the state templates, the static init) | `gm_game_display.c` | **59 on** (all of the class, 0x801576E0-0x80159E70 + 0x80159F10) | 2026-12-03: strict A/B identical against `RT_GM_VERIFY=orig:<the class>` over the goal (RT_TEST_POS) and a pause; s_stock_1-1, d_no_input, s_stock_quicksave identical; register-exact verify 0 differences but the goal-state counters run twice; self-test 6 x 300. The constructors / create / draw / destructors can't be verified (run twice they double-list). Not reached: a Star Coin collected, ALT_MODE, 0 lives, the free modes, a player behind a box, 100 coins |
| `dfukidashiManager_c` / `dfukidashiInfo_c` (the game's own speech bubbles, STOCK.md stage 6: the manager, the bubbles' layout, position, colours, message and states, the state templates, the static init) | `gm_fukidashi.c` | **57 on** (all: 0x80156EA0-0x80157360, 0x800B14E0-0x800B2850 + 0x800B28F0) | 2026-12-03: strict A/B identical against `RT_GM_VERIFY=orig:<the classes>` with bubbles shown by `RT_TEST_BUBBLE` (1-1, 1-2, one timing out to Exit); the goal run, s_stock_1-1, d_no_input, s_stock_quicksave identical; register-exact verify 0 differences but where a second run must differ; self-test 4 x 300. No input shows a bubble by itself |
| gm_obj_03.c: AC_WATER_BUBBLE .. CHUKAN_POINT, 12 profiles in 12 units (358 functions) | strict A/B identical (4 inputs + 8 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj03 | **on** | 2026-12-12 (obj-03) |
| gm_obj_04.c: CIRCLE_RIGHT .. AC_FLOOR_HOLE_DOKAN, 22 profiles in 16 units (358 functions) | strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj04 | **on** | 2026-12-12 (obj-04) |
| gm_obj_05.c: FLOOR_JR_A .. HAMMER, 15 profiles in 15 units (359 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj05 | **on** | 2026-12-12 (obj-05) |
| gm_obj_06.c: HANA_MOUNTAIN .. JR_CLOWN_C, 13 profiles in 13 units (391 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj06 | **on** | 2026-12-12 (obj-06) |
| gm_obj_07.c: JR_CLOWN_FOR_JR_C_DEMO .. KAZAN_ROCK, 13 profiles in 13 units (372 functions) | strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj07 | **on** | 2026-12-12 (obj-07) |
| gm_obj_08.c: KERONPA_FIRE .. LADDER, 12 profiles in 12 units (362 functions) | strict A/B identical (4 inputs + 2 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj08 | **on** | 2026-12-12 (obj-08) |
| gm_obj_09.c: LARRY_FIRE .. AC_LIFT_REMOCON_BALANCE, 18 profiles in 17 units (389 functions) | strict A/B identical (4 inputs + 4 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj09 | **on** | 2026-12-12 (obj-09) |
| gm_obj_10.c: AC_LIFT_REMOCON_BALANCE_CLINCH .. AC_LIFT_SPINROTATION_SYNC, 14 profiles in 13 units (362 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj10 | **on** | 2026-12-12 (obj-10) |
| gm_obj_11.c: LIFT_TORIDE_ROLL .. CASTLE_LUDWIG_BLITZ_MGR, 17 profiles in 17 units (353 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj11 | **on** | 2026-12-12 (obj-11) |
| gm_obj_12.c: MANHOLE .. MINI_GAME_WIRE_MESH_MGR_OBJ, 16 profiles in 16 units (376 functions) | strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj12 | **on** | 2026-12-12 (obj-12) |
| gm_obj_13.c: MIST_INTERMITTENT .. OBJ_IGGY_WANWAN, 17 profiles in 16 units (350 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj13 | **on** | 2026-12-12 (obj-13) |
| gm_obj_14.c: OBJ_KAMECK .. PEACH_CASTLE_SEQUENCE_MGR, 22 profiles in 22 units (350 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj14 | **on** | 2026-12-12 (obj-14) |
| gm_obj_15.c: PEACH_CASTLE_SEQUENCE_MGR_OBJ .. AC_ROT_CANNON, 24 profiles in 24 units (372 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj15 | **on** | 2026-12-12 (obj-15) |
| gm_obj_16.c: ROT_DOKAN .. TAG_ENVSOUND, 19 profiles in 19 units (350 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj16 | **on** | 2026-12-12 (obj-16) |
| gm_obj_17.c: TAG_SCROLL .. AC_WAKI_TOBIPUKU, 27 profiles in 27 units (362 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj17 | **on** | 2026-12-12 (obj-17) |
| gm_obj_18.c: WAKI_TOGETEKKYU .. WM_ANCHOR, 17 profiles in 16 units (354 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj18 | **on** | 2026-12-12 (obj-18) |
| the world map's actors WM_SWITCH .. WM_DIRECTOR (fortress, tower, Boo, Spiny, lava pillar, Koopalings, Kamek, Hammer Bro., W3 palm, director) | gm_da_wm_actors_b.c | 364 | d_basesNP 0x808EF8E0-0x808FCB5F | stage 6: strict A/B identical (1-1, quicksave, no input, goal, RT_TEST_WMACTOR, Worlds 3 / 8); register verify; self-test wmactorsb; structured | **on** | 2026-12-11 (wm-actors-03) |
| the world map's enemies, Bowser's castle, the thorns, the cutscene manager, and the stage's intermittent lava, Yoshi's egg / fire, ending, zoom pipes, camera (WM_IBARA .. WM_CS_SEQ_MNG) | gm_da_wm_actors_c.c | 368 | d_basesNP 0x808FCB60-0x8091579F | stage 6: strict A/B identical (1-1, quicksave, no input, goal, RT_TEST_SPAWN, Worlds 5 / 8); register verify; self-test wmactorsc; structured | **on** | 2026-12-11 (wm-actors-04) |
| leftovers: MD_CAMERA, DTEST, WM_TEST / WM_TEST2 (28 functions); gm_bs_bases.c removed | gm_leftovers.c | 28 | strict A/B identical (4 inputs + 2 spawn runs), register verify, count reach, self-test leftovers | **on** | 2026-12-16 (leftovers) |
| dol-boot: dScBoot_c (BOOT), dReset::Manage_c / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c, m3d::anmChr_c's unit (by use), dWmActor_c (rest), dfukidashiInfo_c's static init; DOL 0x800F1920-0x800F2AF0, 0x80106DD0-0x8010AF40, 0x801573B0, 0x8015B930-0x8015F130 (308 functions) | gm_d_boot.c | 308 | strict A/B identical (5 inputs + no-save boot), register verify, count reach 238/308, self-test dolboot | **on** | 2026-12-16 (dol-boot) |
| dol-layout-1: the DOL's 2D - d2d's resource side and GX helpers, m3d::proc_c and its users, dCourseSelectGuide_c whole, TileRenderer, dSmallScore_c's rest (DOL 0x80006780-0x80015D60) | gm_d_layout_1.c | 300 | track B, register-exact, structured; strict A/B identical (4 inputs), register verify, count 149 / 300, self-test dollayout1 | **on** | 2026-12-15 (dol-layout-1) |
| dol-layout-2: the warnings (dWarningManager_c and its five windows), the wipes' loaders, dSmallScoreManager_c (rest), WII_STRAP, CURSOR (DOL 0x80015D60-0x8001CBB0, 0x8010C020-0x8010F860) | gm_d_layout_2.c | 319 | track B, register-exact, structured; strict A/B identical (4 inputs + 2 RT_TEST_WARN recipes), register verify, count reach, self-test layout2 | **on** | 2026-12-15 (dol-layout-2) |
| dol-player-parts: the player's parts (main program 0x8005D7E0-0x8005E99F, 0x800CA060-0x800CD19F, 0x800D0910-0x800D90BF, 0x8014A6F0-0x8014B2BF: the models, input, HIO, poles, effects, pause, light masks, propeller, quake, player ice - 164 from gm_pf_family.c, 213 recompiled only) | gm_d_player_parts.c | 377 | track B, register-exact, structured; strict A/B (stock inputs, the goal, 9 course runs), regs with a control, self-test plparts; RT_TEST_PLPARTS | **on** | 2026-12-15 (dol-player-parts) |
| dol-course-flow: dGameCom, the chain link, dNext_c (rest), dReplayPlay_c, dScoreMng_c, the B-spline / outline path, dStageTimer_c, dFlagMgr_c, dGoalManager_c, Pausewindow_c (DOL 0x800B2C30-0x8015B930, 7 extents; 10 from gm_pf_family.c) | gm_d_course_flow.c | 312 | track B, register-exact, structured; offline differential test (1.2 M calls), strict A/B identical (12 inputs), register verify, count 185 / 312, self-test courseflow; RT_TEST_TIME | **on** | 2026-12-15 (dol-course-flow) |
| dol-bg-collision: dBc_c, the tilemaps' drawing, m3d::capture_c and the background renderers, the stage camera, dCc_c / dRail_c (rest), BG_GM, the StandOnTopCollider objects (DOL 0x80043430-0x80156EA0, 6 extents; 9 from gm_pf_family.c) | gm_d_bg_collision.c | 302 | track B, register-exact, structured; offline differential test (1.7 M calls), strict A/B identical (11 inputs), register verify, count 199 / 302, self-test bgcollision | **on** | 2026-12-15 (dol-bg-collision) |
| dol-yoshi: daYoshi_c, daFireBall_Base_c, daFireBall_Player_c, daIceBall_c (DOL 0x80040920-0x801546C0, 4 extents; 153 from gm_pf_family.c) | gm_d_yoshi.c | 338 | track B, register-exact, structured; offline differential test (1.35 M calls), strict A/B identical (10 inputs), register verify, count 215 / 338, self-test yoshi; RT_TEST_POWERUP | **on** | 2026-12-15 (dol-yoshi) |
| the actor core (STOCK.md stage 6: daLightBase_c, daRotObjsBase_c, daSpinChildBase_c, dActor_c / dStageActor_c rest, dActorGroupIdMng_c, dActorMng_c, dActorState_c, dHeapAllocator_c, dAttention_c, dAudio, dBase_c / dBaseActor_c rest, dCd_c rest, dCyuukan_c, dDvd, d_dylink) | `gm_actor_core.c` | **311 on** (0x800613B0-0x8006CF40, 0x8008DED0-0x8008F920, recompiled-only ones) | 2026-12-15: strict A/B (the user's PC, every stage-6 native) identical on qs, s1, goal, d, roy, tower and 3 RT_WARP courses (08-04, 03-20, 05-21); reach 158/311 (with RT_WARP 08-04, 03-20, 05-21, the W3 tower); register verify: second-run artifacts only (polls, MSR EE, state outside ranges); self-test 59 x 300 | **on** | 2026-12-16 (dol-actor-core) |
| dol-enemy-core: the rest of dEn_c, dEnBoss_c, dEnBoyoMng_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c (DOL 0x80094E80-0x8009ACA0, 0x8009E670-0x800A2870, 0x800A70B0-0x800A8710) | gm_d_enemy_core.c | 270 | track B, register-exact, structured; strict A/B identical (7 runs, local A/B jobs dol-enemy-core-1 / -2), register verify (first look), count 124 / 270, self-test encore (195) | **on** | 2026-12-15 (dol-enemy-core) |
| dol-en-base-1: daBossDemo_c, daBullet_c, the giant skewer base, daEnBlockMain_c, daEnBrosBase_c, daEnCarry_c, the balloon-coin base (main program 0x8001CBB0-0x800281BF, 366 recompiled only) | gm_en_base_1.c | 366 | track B, register-exact, structured; local A/B (qs, goal, d, roy, tower, spawn, boss room), regs, self-test enbase1 | **on** | 2026-12-16 (dol-en-base-1) |
| dol-lib: sLib / cLib / the framework's leftovers, m2d, m3d binders, mAllocator_c, mDvd, mEf, mMtx, mPad, mVideo, mVec - DOL 0x8015F130-0x80171400 (263 functions) | gm_ead_lib.c | 263 | strict A/B identical (qs, s1, d, goal, roy, tower), register verify, count reach, self-test eadlib | **on** | 2026-12-16 (dol-lib) |
| dol-sound: SndAudioMgr, SndSceneMgr, NMSndObjectBase, SndObjctPly / SndObjctEmy / SndObjctCmn*, Snd2DCalc - DOL 0x80194950-0x8019F0B0 (240 functions) | gm_snd.c | 240 | strict A/B identical (qs, s1, d, goal, roy, tower), register verify, count reach, self-test dolsnd | **on** | 2026-12-16 (dol-sound) |
| dol-sys: dFader_c, dFontMng_c, dGameKey_c, dGraph_c, dMaskMng, dMdActor, dPad, dRc_c, dRemoconMng_c, dSys_c, TagProcessor_c, FrameCounter_c and the rest of LytBase_c / dMessage_c / save block / dRes_c / dSaveMng_c (412 functions, 8 DOL ranges 0x800B03E0-0x800E8300) | gm_d_sys.c | 411 | strict A/B identical (4 inputs), register verify, count reach (200 / 262 with the self-test), self-test dolsys | **on** | 2026-12-16 (dol-sys) |
| EGG, the rest (STOCK.md stage 7: heaps / operator new and delete, DvdFile, the heaps' subclasses, ConfigurationData, AsyncDisplay, Video, XfbManager, GraphicsFifo, CoreController, cameras / projections, DrawGX, FogManager, Frustum, LightManager / LightTexture(Manager), ModelEx, Screen, TextureBuffer, MsgRes, Effect) | `gm_egg_core.c` | **402 on** (0x802B7380-0x802DC69C, the recompiled-only ones; tanf and EGG::Math<float>::sqrt stay recompiled) | 2026-12-16: strict A/B (the user's PC, every stage-6 native) identical on qs, s1, goal, d, roy, tower and 3 RT_WARP courses (08-04, 03-20, 05-21); reach 32/402; register verify: second-run artifacts only (polls, MSR EE, the controller read, a full message queue); self-test 116 x 300 | **on** | 2026-12-16 (lib-egg) |
| nw4r g3d, the rest (lib-g3d): resources, animation objects, G3DState, camera, scene objects, ScnProc / lights / fog - 0x80239930-0x80260950 | `gm_nw4r_g3d_core.c` | 270 | 2026-12-16 (strict A/B; 16 reached, 99 self-tested, register verify) | **on** | 2026-12-16 (lib-g3d) |
| lib-lyt-ef: nw4r ef (0x802856F0-0x802AB4EF) and lyt (0x802AB4F0-0x802B737F), the functions not native before | gm_nw4r_lyt_ef.c | 144 | track B, register-exact, structured; strict A/B identical, register verify, self-test lytef 41 x 300; 138 not reached by any input | **on** | 2026-12-16 (lib-lyt-ef) |
| nw4r snd, the rest (STOCK.md stage 7: the AX manager / voices, effects, BasicSound and the sounds, the players and MML tracks, the sound archive and its files, the sound heap, 3D sound, the threads, the stream player, the voice manager) | `gm_nw4r_snd_core.c` | **417 on** (0x802605D0-0x802856F0, the recompiled-only ones; none left recompiled) | 2026-12-16: strict A/B (the user's PC, every stage-6 native) identical on qs, s1, goal, d, roy, tower and 3 RT_WARP courses (08-04, 03-20, 05-21); reach 139/417; register verify: second-run artifacts only (MSR EE, polls, a state byte, the heap); self-test 54 x 300 | **on** | 2026-12-16 (lib-snd) |
| lib-ut-math | nw4r ut 0x80228DD0-0x802331A0, math 0x80237A60-0x80239E30 | gm_nw4r_ut_math.c | 160 (+116 older in gm_nw4r_g3d.c / gm_nw4r_ut.c) | strict A/B lib-ut-math-2; reach 6 / 160; self-test 65 | **on** |
| dol-actors-ice: dIceMng_c / freezeMgr_c, daEnEatCoin_c, daEnHatenaBalloon_c, daEnemyIce_c, daFarBg_c, daIce_c, dLastActor_c, daMask_c (main program 0x800B8440-0x800B904F, 0x8010F860-0x8011A40F, 0x8011B500-0x801232AF, 0x80124C00-0x8012650F; 373 recompiled only) | gm_d_actors_ice.c | 373 | track B, register-exact, structured; strict A/B identical (ice power-up, spawns, the stock presets), register verify, count reach 190 / 226 with the self-test, self-test actorsice | **on** | 2026-12-16 (dol-actors-ice) |
| dol-en-base-2: daEnDfpakkun_c, daEnDoor_c, daEnDpakkun_c / daEnDpakkunBase_c, daEnJimenPakkunBase_c, daEnKuriboBase_c, daEnLkuriboBase_c (main program 0x800281C0-0x8003531F, 366 recompiled only) | gm_en_base_2.c | 366 | track B, register-exact, structured; strict A/B (two spawn runs; job dol-en-base-2-1: qs, goal, d, roy, tower, spawns), regs, self-test enbase2 | **on** | 2026-12-16 (dol-en-base-2) |
| dol-en-base-3: daEnNetNoko_c, daEnObjCoinBlock_c, daEnShell_c, daEnSuperBigPile_c, daEnTogezoBase_c, daLiftDownOnBase_c, daNetEnemy_c, the pipe base (main program 0x80035320-0x80040920, 0x80041860-0x80043430, 0x80044940-0x800460CF, 369 recompiled only) | gm_en_base_3.c | 369 | track B, register-exact, structured; local A/B (qs, goal, d, roy, tower, courses, spawns), regs, self-test enbase3 | **on** | 2026-12-16 (dol-en-base-3) |
| dol-enemy-boss-effects: Bowser Jr.'s base classes and the effects (main program 0x8008F920-0x80094E7F, 0x8009ACA0-0x8009E66F, 0x800A2870-0x800A70AF: dEf, dEffectBreakMgr_c / dEffActorMng_c and the effect actors, BGGMEffectRenderer, EffectManager_c, dEnBossKoopaJrBase_c, dEnFumiProc_c, dEnJrClownBase_c - all recompiled only before) | gm_d_enemy_boss_effects.c | 347 | track B, register-exact, structured; strict A/B (14 runs), full-memory register verify with a control, self-test ebfx; RT_TEST_EBFX | **on** | 2026-12-16 (dol-enemy-boss-effects) |
| dol-koopalings: the Koopalings' base class and the chain chomps' chains (main program 0x800A8710-0x800B03DF, 0x800B9050-0x800BAABF, 0x800E8300-0x800EA53F: dEnTorideKokoopa_c, dIggyWanKusari_c, the curves through keys, dWanKusari_c - all recompiled only before) | gm_d_koopalings.c | 310 | track B, register-exact, structured; strict A/B (the job's result), full-memory register verify, self-test koopa; RT_TEST_KOOPA | **on** | 2026-12-16 (dol-koopalings) |
| dol-level-mech: the lifts' models / mushroom platforms, dLineMng_c, dWaterManager_c, dWmBgmSync_c / dWmMapModel_c (main program 0x800BBD10-0x800C894F, 0x800EA540-0x800F191F; 377 recompiled only) | gm_d_level_mech.c | 377 | track B, register-exact, structured; strict A/B (the stock presets, 6 line-lift / water courses) | **on** | 2026-12-16 (dol-level-mech) |
| dol-player: dAcPy_c, the player - actions, states, power-ups, Yoshi, carrying, demos (DOL 0x80126510-0x8014A6F0; with gm_d_player.c's 152 the whole unit) | gm_d_acpy.c | 437 | track B, register-exact, structured; strict A/B identical (stock, goal, 8 courses incl. Yoshi and 4 players), register verify, self-test acpy; 228 not reached (vines, ropes, poles, ledges, the penguin, doors) | **on** | 2026-12-15 (dol-player) |
| dol-bg: dBg_c / dBg_ctr_c / dBgParameter_c, the BG actor manager, the tileset loaders (DOL 0x800768D0-0x80084000; gm_bg_scroll.c removed) | gm_d_bg.c | 213 | track B, register-exact, structured; strict A/B identical (4 inputs), register verify, count 166 / 213, self-test dolbg | **on** | 2026-12-15 (dol-bg) |
| wm-progress-2: the world map's save progress reached; dWmLib's route lookup 0x800FB4B0 fixed (a branch inverted); RT_TEST_PROGRESS `:<point>`, s_stock_map_enter.txt | gm_wm_lib.c, gm_scenes_b.c | (fix) | 261 / 408 open world-map natives reached; strict A/B identical on 10 inputs; daWmStop_c dead in the shipped game (no cobStop archive) | **on** | 2026-12-15 (wm-progress-2) |
| dol-player-base: daPlBase_c, the player's base class (main program 0x800460D0-0x8005B39F, d_a_player_base.cpp: the rest of the unit - 134 from gm_d_player_conv.c, 211 recompiled only) | gm_pl_base.c | 345 | track B, register-exact, structured; strict A/B (stock inputs, the goal, course / pipe / Yoshi / death runs with RT_TEST_PLBASE), regs, self-test plbase; RT_TEST_PLBASE | **on** | 2026-12-13 (dol-player-base) |
| boss-01: EN_BOSS_CASTLE_IGGY .. EN_BOSS_CASTLE_LEMMY, 3 profiles (d_en_bossNP 0x80B1CBA0-0x80B26A2F) | gm_boss_01.c | 346 | track B, register-exact, structured; strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss01 | **on** | 2026-12-14 (boss-01) |
| boss-02: EN_BOSS_CASTLE_LUDWIG .. EN_BOSS_CASTLE_WENDY, 4 profiles (d_en_bossNP 0x80B26A30-0x80B34EEF) | gm_boss_02.c | 376 | track B, register-exact, structured; strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss02 | **on** | 2026-12-14 (boss-02) |
| boss-03: EN_BOSS_IGGY .. EN_BOSS_KOOPA, 3 profiles (d_en_bossNP 0x80B34EF0-0x80B45F1F) | gm_boss_03.c | 403 | track B, register-exact, structured; strict A/B identical (4 inputs + 2 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss03 | **on** | 2026-12-14 (boss-03) |
| boss-04: EN_BOSS_KOOPA_DEMO_CAGE .. EN_BOSS_LEMMY, 8 profiles (d_en_bossNP 0x80B45F20-0x80B59EFF) | gm_boss_04.c | 443 | track B, register-exact, structured; strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss04 | **on** | 2026-12-14 (boss-04) |
| boss-05: EN_BOSS_LUDWIG .. EN_BOSS_WENDY, 4 profiles (d_en_bossNP 0x80B59F00-0x80B73A7B) | gm_boss_05.c | 632 | track B, register-exact, structured; strict A/B identical (4 inputs + 4 course / RT_TEST_SPAWN runs), register verify, count reach, self-test boss05 | **on** | 2026-12-14 (boss-05) |
| en-01: EN_AKOYA .. EN_BEANS_KURIBO, 8 profiles (d_enemiesNP 0x809A2F60-0x809B1EFF) | gm_en_01.c | 338 | track B, register-exact, structured; strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en01 | **on** | 2026-12-13 (en-01) |
| en-02: EN_BIG_HANACHAN .. EN_BLACK_PAKKUN, 13 profiles (d_enemiesNP 0x809B1F00-0x809BEDBF) | gm_en_02.c | 353 | track B, register-exact, structured; strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en02 | **on** | 2026-12-13 (en-02) |
| en-03: EN_BLOCK .. EN_BOUNCE_BALL, 17 profiles (d_enemiesNP 0x809BEDC0-0x809CFFAF) | gm_en_03.c | 382 | track B, register-exact, structured; strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en03 | **on** | 2026-12-13 (en-03) |
| en-04: EN_BOYON .. EN_COIN, 14 profiles (d_enemiesNP 0x809CFFB0-0x809E4E5F) | gm_en_04.c | 392 | track B, register-exact, structured; strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en04 | **on** | 2026-12-13 (en-04) |
| en-05: EN_COIN_ANGLE .. EN_UP_DOKAN_PAKKUN, 17 profiles (d_enemiesNP 0x809E4E60-0x809F565F) | gm_en_05.c | 350 | track B, register-exact, structured; strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en05 | **on** | 2026-12-13 (en-05) |
| en-06: EN_DOOR .. EN_GAKE_NOKO, 12 profiles (d_enemiesNP 0x809F5660-0x80A0414F) | gm_en_06.c | 351 | track B, register-exact, structured; strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en06 | **on** | 2026-12-13 (en-06) |
| en-07: EN_GESSO .. EN_HANACHAN, 12 profiles (d_enemiesNP 0x80A04150-0x80A15F3F) | gm_en_07.c | 400 | track B, register-exact, structured; strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en07 | **on** | 2026-12-13 (en-07) |
| en-08: EN_HELPOS .. EN_IGAPUKU, 13 profiles (d_enemiesNP 0x80A15F40-0x80A26ABF) | gm_en_08.c | 382 | track B, register-exact, structured; strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en08 | **on** | 2026-12-13 (en-08) |
| en-09: EN_ITEM .. EN_JUGEM_BODY, 11 profiles (d_enemiesNP 0x80A26AC0-0x80A38A3F) | gm_en_09.c | 361 | track B, register-exact, structured; strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en09 | **on** | 2026-12-13 (en-09) |
| en-10: daEnJumpdai_c .. daEnKeronpa_c, 9 profiles (d_enemiesNP 0x80A38A40-0x80A48F7F) | gm_en_10.c | 352 | track B, register-exact, structured; strict A/B (stock inputs + 3-35 / 3-34 / 6-33 / 6-1 / 4-3 / 1-22 / 1-24 / 7-24 / 8-3 and spawns), regs, self-test en10; RT_TEST_EN10 | **on** | 2026-12-11 (en-10) |
| en-11: daEnKiller_c .. daEnLargeKuribo_c, 14 profiles (d_enemiesNP 0x80A48F80-0x80A5B09F) | gm_en_11.c | 360 | track B, register-exact, structured; strict A/B (stock inputs + 3-2 / 9-3 / 7-2 / 7-4 / 7-22 / 9-8 / 8-24 / 4-24 / 5-21 / 1-2 / 1-35 and spawns), regs, self-test en11; RT_TEST_EN11 | **on** | 2026-12-11 (en-11) |
| the world map's actors WM_ANTLION .. WM_KILLERBULLET (courses, castle, pipes, ghost house, Wiggler, Bullet Bills, ...) | gm_da_wm_actors_a.c | 374 | d_basesNP 0x808C8400-0x808D78CF | stage 6: strict A/B identical (1-1, quicksave, no input, goal, Worlds 5 / 6); register verify; self-test wmactorsa; structured | **on** | 2026-12-10 (wm-actors-01) |
| the world map's Toad houses (1-up, red, star, base), Toad balloon, Toad, Bowser Jr., airship | gm_da_wm_kinoko.c | 147 | d_basesNP 0x808D78D0-0x808DE62F | stage 6: strict A/B identical (1-1, quicksave, no input, RT_TEST_WMACTOR, goal); register verify; self-test wmkinoko; structured | **on** | 2026-12-10 (wm-actors-02) |
| en-12: daEnLiftBuranko_c .. daEnMet_c, 16 profiles (d_enemiesNP 0x80A5B0A0-0x80A69C5F) | gm_en_12.c | 382 | track B, register-exact, structured; strict A/B (stock inputs + 1-5 / 2-6 / 9-8 / 5-22 / 6-38 / 5-3 / 4-38 / 6-3 / 8-1 / 8-38 and spawns), regs, self-test en12; RT_TEST_EN12 | **on** | 2026-12-10 (en-12) |
| en-13: daEnMiddleKuribo_c .. the EN_OBJ_POL needles, 20 profiles (d_enemiesNP 0x80A69C60-0x80A7AB7F) | gm_en_13.c | 396 | track B, register-exact, structured; strict A/B (stock inputs + 1-20 / 7-5 / 4-21 / 4-24 / 1-34 / 1-5 / 2-6 / 5-4 and spawns), regs, self-test en13; RT_TEST_EN13 | **on** | 2026-12-10 (en-13) |
| en-14: daEnObjPolToride_c .. daEnPuku_c, 17 profiles (d_enemiesNP 0x80A7AB80-0x80A8D5EF) | gm_en_14.c | 413 | track B, register-exact, structured; strict A/B (stock inputs + 1-4 / 3-5 / 1-22 / 1-20 / 3-21 / 4-1 / 8-5 / 7-6 / 7-5 / 6-5 and spawns), regs, self-test en14; RT_TEST_EN14 | **on** | 2026-12-10 (en-14) |
| en-15: daEnPukuPukuParent_c .. daEnRouletBlock_c, 16 profiles (d_enemiesNP 0x80A8D5F0-0x80A9B6DF) | gm_en_15.c | 374 | track B, register-exact, structured; strict A/B (stock inputs + 1-36 / 4-1 / 1-26 / 3-21 / 5-24 / 1-6 / 7-3 and spawns), regs, self-test en15; RT_TEST_EN15 | **on** | 2026-12-10 (en-15) |
| en-16: daEnSakasaTogezo_c .. daEnStarCoin_c, 10 profiles (d_enemiesNP 0x80A9B6E0-0x80AAB40F) | gm_en_16.c | 364 | track B, register-exact, structured; strict A/B (stock inputs + 2-5 / 2-33 / 6-2 / 3-1 / 3-24 / 1-2 and spawns), regs, self-test en16; RT_TEST_EN16 | **on** | 2026-12-09 (en-16) |
| en-17: the giant skewers .. daEnDokanWakidashi_c, 17 profiles (d_enemiesNP 0x80AAB410-0x80ABBD4F) | gm_en_17.c | 360 | track B, register-exact, structured; strict A/B (stock inputs + 4-1 / 3-21 / 3-20 / 2-3 / 2-4 / 2-2 / 3-22 / 6-24 / 4-38 / 1-6 / 4-24 / 1-4), regs, self-test en17; RT_TEST_EN17 | **on** | 2026-12-09 (en-17) |
| en-18: daEnWakiIgaPuku_c .. daEnWhiteBlock_c, 12 profiles (d_enemiesNP 0x80ABBD50-0x80AC9F6F) | gm_en_18.c | 355 | track B, register-exact, structured; strict A/B (stock inputs + 4-1 / 5-1 / 7-2 / 2-5 / 5-24 / 4-33 / 7-33 / 6-3 / 7-5), regs, self-test en18; RT_TEST_EN18 | **on** | 2026-12-09 (en-18) |
| en-19: daEnWrturn_c, daEnWoodBox_c, daEnYajirushi_c, daEnZoom_c (d_enemiesNP 0x80AC9F70-0x80ACD1F7) | gm_en_19.c | 66 | track B, register-exact, structured; strict A/B (stock inputs + 4-castle / 4-tower / 4-airship / 2-5), regs, self-test en19; RT_TEST_EN19 / RT_TEST_EN19_TURN | **on** | 2026-12-09 (en-19) |
| obj-02 | gm_obj_02.c: AC_BLOCK_ONEUP .. BROS_ICEBALL, 13 profiles in 13 units (373 functions) | strict A/B identical (4 inputs + 9 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj02 | **on** | 2026-12-09 (obj-02) |
| obj-01 | gm_obj_01.c: AC_BG_WATER .. BLOCK_LIGHT, 22 profiles in 17 units (350 functions) | strict A/B identical (4 inputs + 11 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj01 | **on** | 2026-12-09 (obj-01) |
| profile: d_profileNP (initProfile .., dControllerInformation_c, dYesNoWindow_c + its state templates; 0x807686D0-0x8076A50F) | gm_profile.c | 68 | track B, register-exact, structured; strict A/B (stock inputs), regs, self-test profile | **on** | 2026-12-09 (profile) |
| STAGE, WORLD_MAP (REL parts), WORLD_SELECT, WORLD_SELECT_GUIDE, WORLD_CAMERA, COURSE_SELECT_MANAGER (390 functions) | `gm_scenes_b.c` | **on** | 2026-12-06 (scenes-b): strict A/B identical (4 inputs + RT_TEST_WMMENU, + RT_TEST_WORLD=2), register verify, count reach, self-test scenesb |
| OTASUKE_INFO, GAME_SETUP, MULTI_PLAY_COURSE_SELECT, RESULT, WORLD_9_DEMO, AUTO_SELECT, CRSIN, GAMEOVER, MOVIE, RESTART_CRSIN, SELECT (488 functions) | `gm_scenes_a.c` | **on** | 2026-12-06 (scenes-a): strict A/B identical (4 inputs + RT_TEST_SCENE x 4), register verify, count reach, self-test scenes |
| SELECT_PLAYER, SEQUENCE_BG, STAFF_CREDIT_SCORE, STOCK_ITEM, STOCK_ITEM_SHADOW, THE_END, TIME_UP (280 functions) | `gm_menu_select_stock.c` | **on** | 2026-12-06 (menu-select-stock): strict A/B identical (4 inputs + RT_TEST_STOCK x 2), register verify, count reach, self-test stock |
| POINT_RESULT_DATE_FILE, POINT_RESULT_DATE_FILE_FREE, POINT_RESULT_MULTI (242 functions) | `gm_menu_result.c` | **on** | 2026-12-06 (menu-result): strict A/B identical (4 inputs + RT_TEST_RESULT x 2), register verify, count reach, self-test result |
| MULTI_COURSE_SELECT, MULTI_COURSE_SELECT_CONTENTS, NUMBER_OF_PEOPLE_CHANGE, OTEHON_CLEAR (281 functions) | `gm_menu_multi.c` | **on** | 2026-12-06 (menu-multi): strict A/B identical (4 inputs + RT_TEST_MULTI x 2), register verify, count reach, self-test multi |
| MODE_SELECT, MODEL_PLAY_ARROW, MODEL_PLAY_BASE, MODEL_PLAY_DATE, MODEL_PLAY_GUIDE, MODEL_PLAY_MANAGER (299 functions) | `gm_menu_mode_model.c` | **on** | 2026-12-06 (menu-mode-model): strict A/B identical (4 inputs + RT_TEST_MODEMODEL x 2), register verify, count reach, self-test modemodel |
| INFO_WINDOW, LETTER_WINDOW, MESSAGE_WINDOW, MINI_GAME_CANNON, MINI_GAME_WIRE (252 functions) | `gm_menu_windows.c` | **on** | 2026-12-06 (menu-windows): strict A/B identical (4 inputs + RT_TEST_WINDOWS x 2), register verify, count reach, self-test windows |
| DATE_FILE, DEMO_MESSAGE, DRAW_GAME, EASY_PAIRING, EVENT_OPENING_TITLE, FILE_SELECT, GAME_OVER (454 functions) | `gm_file_select.c` | **on** | 2026-12-05 (menu-file): strict A/B identical (4 inputs + RT_TEST_FILESEL + RT_TEST_LIVES), register verify, count reach, self-test filesel |
| COLLECTION_COIN, _BASE, _DATE, CONTINUE, COURSE_CLEAR, COURSE_SELECT_MENU, COURSE_TIME_UP (312 functions) | `gm_coin_course.c` | **on** | 2026-12-05 (menu-coin-course): strict A/B identical (4 inputs + RT_TEST_MENUS x 2), register verify, count reach, self-test coincourse |
| the character select's four layout classes (CHARACTER_CHANGE_INDICATOR / _SELECT_ARROW / _SELECT_BASE / _SELECT_CONTENTS), 198 functions | `gm_char_change.c` | **on** | 2026-12-05 (menu-charchange): strict A/B identical (4 inputs + RT_TEST_CHARSEL), register verify, self-test charsel |
| `dWmSeManager_c` (the game's own world-map sound effects, STOCK.md stage 6: create / destroy, the sound objects, the update (positions, 3D volume / priority / pan), the held entries, play / hold / foot / stop, the sound tables, the unit's static object) | `gm_wm_se.c` | **34 on** (all: 0x80103E40-0x80105FB0; eight moved from gm_wmc_worldmap.c) | 2026-12-03: strict A/B identical against `RT_GM_VERIFY=orig:<the class>` on s_stock_quicksave (33,783 fields) and with 28 sounds of every kind played by `RT_TEST_WMSE` on the world map (11,322); s_stock_quicksave, s_stock_1-1 and d_no_input against the baselines identical; register-exact verify 0 differences but the poll counts and handle slots of a second start of a sound (non-idempotent); self-test 12 x 300 (the tables over every index and world, the entries) 0 differences |
| the world map's objects: note block, Peach, Peach's castle, sand pillar, sinking ship, small cloud, start point (d_basesNP 0x808E3710-0x808E876F) | `gm_da_wm_objects.c` | **149 on** | 2026-12-05 (wm-rel-objects): stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-test wmobjs; structured |
| daWmMap_c, daWmManta_c (REL), daWmSubPlayer_c, daWmStop_c, the map players' shared code (d_basesNP 0x808DE630-0x808E370C, 0x808E8770-0x808EF8DC) | `gm_da_wm_map.c`, `gm_da_wm_subplayer.c` | **204 on** | 2026-12-04 (wm-map-sub): stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-tests wmmap2 / wmsub; structured |
| daWmPlayer_c (REL part; the DOL part with wm-dol-actors) (d_basesNP 0x809027D0-0x8090CE1C) | `gm_da_wm_player.c` | **154 on** | 2026-12-04 (wm-player): stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify (double-run artifacts only); self-test wmplayer2; structured |
| dWmObjActor_c, dWmPath_c, dWmViewClip_c, dYoshiMdl_c, daWmMap_c / daWmPlayer_c (DOL functions), the actors' demo steps (by use) (0x800FD590-0x80101598) | `gm_wm_obj_actor.c`, `gm_wm_path.c`, `gm_yoshi_mdl.c`, `gm_wm_map.c`, `gm_wm_player.c` | **126 on** | 2026-12-04 (wm-dol-actors): stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-tests wmobj / wmpath / yoshimdl / wmmap / wmplayer; structured |
| dWmConnect_c (whole, with wm-connect), the world map's curve (by use) | gm_wm_connect.c, gm_wm_curve.c | 26 (+ 14 in wm-connect) | 0x800F2AD0-0x800F32F0, 0x80105FD0-0x80106DEC | stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-tests wmconnect / wmcurve |
| dCsvData_c, dWmDemoActor_c, dWmEnPath_c, dWmEnemy_c, dWmConnect_c (lookups) | gm_wm_csvdata.c, gm_wm_demo_actor.c, gm_wm_enemy.c, gm_wm_connect.c | 167 | 0x800F32F0-0x800F926C | stage 6: strict A/B identical (quicksave, 1-1, no input); register verify; self-tests wmconnect / wmenpath / wmcsv / wmdemo / wmenemy |
| `dWmLib` (the game's own world-map library, STOCK.md stage 6: names, course numbers / types, the courses' status, the Toad houses, the airship, the enemies' revival, directions, model nodes, the view box, the random course of each world, the continue point, the unit's static object) | `gm_wm_lib.c` | **121 on** (all: 0x800F9270-0x800FD570; 49 moved from gm_wmc_worldmap.c) | 2026-12-04: strict A/B identical against `RT_GM_VERIFY=orig:<the unit>` on s_stock_quicksave (40,538 fields) and identical to qs_base; register-exact verify 0 differences; self-test 73 x 200 (the pure queries over random worlds / courses / names / vectors) 0 differences |
| `dScStage_c` (DOL part) / `dScRestartCrsin_c::startTitle` / `dProf_getName`; `dCsSeqMng_c`, `dScWMap_c` (DOL part), `dWmBgmSync_c`; `dWmEffectManager_c` + its two helpers (the game's own world map scene classes, STOCK.md stage 6) | `gm_sc_stage.c`, `gm_wm_scene.c`, `gm_wm_effect.c` | **96 on** (0x801015A0-0x80103E20 but getLoopPosX (gm_d_stage.c) and 0x80101580 (the previous unit's); 62 moved from gm_wmc_worldmap.c) | 2026-12-04: strict A/B identical against `RT_GM_VERIFY=orig:<the 96>` on s_stock_quicksave (39,976 fields) and d_no_input (27,576); both identical to their baselines; register-exact verify 0 differences but a second-run artifact (the replay random table); self-test 38 x 300 0 differences |
| `dScWMap_c` (module: world-map layout / actor creation and saved course restoration; instance 2) | `gm_d_sc_wmap.c` | **all 4 on** | 2026-11-08: Part 83 corrected the world-dependent per-player profile table and indexed creation parameters; final clean native / PowerPC A/B matched all 1,367 events |
| `dWmSeManager_c` (module: world-map sound actors, spatial updates, slot dispatch and player sounds; instance 2) | `gm_d_wm_se.c` | **all 7 on** | 2026-11-08: Part 84's directed native / PowerPC A/B matched all 1,387 ordinary and test events; final clean A/B matched all 1,367 events |
| `daWmSubPlayer_c` / `NodeTrail_c` (module: companion models, ordering, walking speed and position history; instance 2) | `gm_d_wm_subplayer.c` | **all 9 on** | 2026-11-08: Part 85's directed native / PowerPC calls on all eight live companions matched all 1,400 ordinary and test events; final clean A/B matched all 1,367 events |
| `daWmMap_c` (module: ordinary and Ibara route-access queries; instance 2) | `gm_d_wm_map.c` | **all 2 on** | 2026-11-08: Part 86's directed calls on the live map covered both override states, matched all 1,370 events and passed full-register checks; final clean A/B matched all 1,367 events |
| `daWmPlayer_c` (module: world-map player and companions, entry / model state, guide input, route gating and game start; instance 2) | `gm_d_wm_player.c` | **all 13 on** | 2026-11-08: Part 88's directed native / PowerPC calls covered route overrides, queries, model updates, entry flags and guide handling, matching all 37 added events; final clean A/B matched all 1,367 events |
| `dCourseSelectGuide_c` (module: eight-player course-select icons, remaining-life numbers and alpha; instance 2) | `gm_d_course_guide.c` | **all 5 on** | 2026-11-08: Part 89's separate directed native / PowerPC runs covered 1 / 4 / 5 / 8 players, life-number caches and alpha stepping, matching all 1,379 events; final clean A/B matched all 1,367 events |
| `dCourseSelectManager_c` (module: course-select execution, continues, key dispatch, stock items, save / pairing states and power-up queries; instance 2) | `gm_d_course_manager.c` | **all 11 on** | 2026-11-08: Part 90's directed A/Bs covered every method and both stock-item directions, each matching all 1,421 events; strict query register checks found no differences; final clean A/B matched all 1,367 events |
| `dSelectPlayer_c` (module: player-select layout, cursor, member input, page wrapping and exit states; instance 2) | `gm_d_select_player.c` | **all 11 on** | 2026-11-08: Part 91's directed A/B covered layout / start states, cursor selections and ten safe directional / page-wrap cases, matching all 1,419 events; final clean A/B matched all 1,367 events |
| `dContinue_c` (module: continue-menu layout, card positions, digit effects and count-up states; instance 2) | `gm_d_continue.c` | **all 13 on** | 2026-11-08: Part 92's directed A/B covered all 13 methods, selected registers and live layout changes, matching all 7,257 events; final clean A/B matched all 1,367 events |
| `dStockItem_c` (module: stock-item layout, eight-player positioning, item updates / selection and window states; instance 2) | `gm_d_stock_item.c` | **all 8 on** | 2026-11-08: Part 93's directed A/B matched all 1,508 retained events, including 97 directed result / state-hash cases; final clean A/B matched all 1,409 retained events |
| `dMultiCourseSelect_c` (module: eight-player course panes / positions, favorite courses, play counts and rank stars; instance 2) | `gm_d_multi_course.c` | **all 4 on** | 2026-11-08: Part 94's Free / Coin / page-10 directed A/Bs each matched all 1,029 retained events, including 14 directed results per run; final clean A/B matched all 1,409 retained events |
| `dStaffCreditScore_c` (module: eight-player credit coin totals, high scores and winner animations; instance 2) | `gm_d_staff_credit.c` | **all 9 on** | 2026-11-08: Part 95's directed A/B covered layout success / failure, counters, score ties and winner states, matching all 1,432 retained events including 16 directed results; final clean A/B matched all 1,409 retained events |
| `dSmallScore_c` (module: popup player colors, connected-player cycling and display-wait completion; instance 2) | `gm_d_small_score.c` | **all 4 on** | 2026-11-08: Part 96's directed A/B covered all player colors, color thresholds / wrapping, timed waits, animation, visibility and scale restoration, matching all 1,439 retained events including 30 directed log events; final clean A/B matched all 1,409 retained events |
| `dInfo_c` (the game's own session info, STOCK.md stage 6: the world map's state, Free Mode / Coin Battle records, the checkpoint started from, the stocked items' accessors, startGame and the stage start) | `gm_info.c` | **22 on** (all of the class, 0x800BB090-0x800BBC80; startGame under rt_lyt.c's hook) | 2026-12-03: register-exact verify of 18 on s_stock_1-1 / s_stock_select; self-test 16 x 300 (with the stocked items' accessors); strict A/B identical (s_stock_1-1, d_no_input) |
| `daPyMng_c` (the game's own player manager, STOCK.md stage 6 - entries, characters, lives / coins / score, Yoshis, the music, createCourseInit, initGame / initStage / update, the quakes, the save checks) | `gm_py_mng.c` | **67 on** (all of the class; getPlayer / setPlayer / startMissBGM under their rt_* hooks) | 2026-12-03: strict A/B identical on s_stock_1-1, d_no_input, s_stock_select (22-24k fields each); register-exact verify of 55 on s_stock_1-1; self-test 23 x 300 |
| `daPyDemoMng_c` (module: the players' demo manager - course-in / course-out / goal lists, goal / control demos and stage-start toride; instance 2) | `gm_py_demo.c` | **all 27 on** | 2026-11-07: Part 73 fixed calcNotGoalPlayer's key-flag address and ported executeGoalDemo_Pole; both clear A/Bs match all 1,367 events. Part 74 enabled the nine control-demo / toride methods. Directed live-player calls covered all nine; strict query checks found no differences, and the isolated native / PowerPC A/B matched all 1,129 gameplay / scene / state / test events |
| `dGameDisplay_c` (module: the in-game HUD; instance 2) | `gm_d_gamedisplay.c` | **all 29 on** | 2026-11-08: Part 79 completed 1-up effects, grayscale colours and Star Coin display. Directed native / PowerPC A/B matched all 1,371 ordinary and test events; final clean A/B matched all 1,367. Earlier methods used register-exact self-tests and isolated A/Bs; setTime / rest-coin call paths still need directed input |
| `dfukidashiManager_c` (module: the eight speech-bubble layouts and their session-info flags; instance 2) | `gm_d_fukidashi.c` | **all 9 on** | 2026-11-08: Part 77's ordinary native / PowerPC A/B matched all 1,367 events; directed value and flag calls covered the three otherwise unreached methods and matched on both implementations |
| `dfukidashiInfo_c` (module: one 572-byte speech-bubble child layout; instance 2) | `gm_d_fukidashi_info.c` | **all 6 on** | 2026-11-08: Part 78's final ordinary native / PowerPC A/B matched all 1,367 events; directed calls covered every method and two movement-counter branches with no declared-memory or full-register differences |
| `dGameCom` (module: score creation, speech bubbles, player colours / entry and course-clear queries; instance 2) | `gm_d_gamecom.c` | **all 6 on** | 2026-11-08: Part 80's directed native / PowerPC A/B matched all 11 test events, including all eight player slots and real HUD / window colouring; strict query register checks found no differences; final clean A/B matched all 1,367 events |
| `cLineMg_c` / `cTreeNd_c` / `cTreeMg_c` (cLib lists and trees; instance 1) | `gm_c_list.c` | 10 | 2026-10-17 |
| `fLiMgBa*` / `fLiNdBaLink_c` / `fTrMgBa*` (framework lists of bases; instance 1) | `gm_f_list.c` | 8 | 2026-10-17 |
| `fBase_c` (the base of every actor / scene; instance 1) | `gm_f_base.c` | 28 | 2026-10-17 (A/B + memory compare) |
| `fManager_c` (the main loop, searches; instance 1) | `gm_f_manager.c` | 5 | 2026-10-17 (A/B + memory compare) |
| `sStateID_c` / `sStateMethod_c` / `sStateMethodUsr_FI_c` (state machines; instance 1) | `gm_s_state.c` | 20 | 2026-10-17 (A/B + memory compare) |
| `dBase_c` / `dBaseActor_c` (the base of every actor; instance 1) | `gm_d_base.c` | 35 | 2026-10-17 (A/B + memory compare) |
| `dActor_c` (lifecycle, construct, kinds, tables, deleteActor, player search, zone checks, carry ...; instance 1) | `gm_d_actor.c` | 42 of ~70 (+14 written, off) | 2026-10-17 (A/B + memory compare) |
| `dEn_c` (the enemy base: movement, collision dispatch, stomps, ground / walls, liquids, carry ...; instance 1) | `gm_d_enemy.c` | 44 of 76 (+28 written, off; 4 are the module's) | 2026-10-17 (A/B + memory compare, 0 differences) |
| `dEn_c` death and states (hitCallback_*, setDeathInfo_*, Die* / Ice / Eat* states, the state-ID template, dEnCombo_c; instance 1) | `gm_d_enemy_death.c` | 42 of 82 (+40 written, off) | 2026-10-18 (strict A/B + memory compare) |
| sFStateVirtualID_c<T> / sFStateID_c<T> - every class's copy (state calls, root, number, isSameName, destructors; instance 1) | `gm_state_ids.c` (generated by `tools/gm_state_ids.py`) + `gm_state_ids_impl.h` | 2946 | 2026-10-18 (strict A/B + memory compare) |
| `dEnemyCarry_c` (carryable enemies; instance 1) | `gm_d_enemy_carry.c` | 0 of 11 (all written, off: not reached) | - |
| background tile lookups (dBc_c::getUnitType / Kind, dBgGm_c units, TilemapClass; instance 1) | `gm_bg.c` | 16 | 2026-10-18 (strict A/B + memory compare) |
| mLib m3d - banm_c / fanm_c, calcRatio_c, bmdl_c / smdl_c / mdl_c (+ its calc-world callback), scnLeaf_c (instance 1) | `gm_m3d.c` | 68 | 2026-10-18 (strict A/B + memory compare) |
| mLib m3d - the scene (m_3d.cpp: create, light / fog managers, calcWorld / calcView / draw, pushBack, proc_c; instance 1) | `gm_m3d_scene.c` | 28 of 29 (+1 written, off) | 2026-10-18 (A/B + memory compare) |
| mLib m3d - animations (banm_c base, anmChr_c, anmChrBlend_c, anmVis_c, anmMatClr_c / anmTexPat_c / anmTexSrt_c - one implementation for the three; instance 1) | `gm_m3d_anm.c` | 73 of 87 (+14 written, off) | 2026-10-18 (A/B + memory compare) |
| mLib mMtx_c / mVec3_c (rotations, toRot, normalize, rotX / rotY; instance 1) | `gm_m_mtx.c` | 13 of 18 (+5 written, off) | 2026-10-18 (A/B + memory compare) |
| mLib mHeap (exp / frame / unit heaps, costs, adjust, the game heaps; instance 1) | `gm_m_heap.c` | 19 of 21 (+2 written, off) | 2026-10-18 (A/B + memory compare) |
| mLib allocators (mAllocatorDummyHeap_c, mAllocator_c, mHeapAllocator_c; instance 1) | `gm_m_allocator.c` | 26 of 28 (+2 written, off) | 2026-10-18 (A/B + memory compare) |
| mLib faders (mFader_c, mFaderBase_c, mColorFader_c but its draw; instance 1) | `gm_m_fader.c` | 12 of 14 (+2 written, off) | 2026-10-18 (A/B + memory compare) |
| `dCc_c` collision (list, checkCollision / execute, the box / loop / circle / box-circle checks; instance 1) | `gm_d_cc.c` | 19 of 24 (+5 written, off; trapezoid checks still recompiled) | 2026-10-18 (A/B + memory compare) |
| mLib m2d (the layout draw list, FrameCtrl_c, ResAccIf_c, Simple_c, AnmResV2_c, AnmGroupBase_c; instance 1) | `gm_m_2d.c` | 25 of 33 (+8 written, off) | 2026-10-18 (A/B + memory compare) |
| mLib mFrustum_c (set x2, intersectSphere / intersectAABB; instance 1) | `gm_m_frustum.c` | 4 | 2026-10-23 (A/B + memory compare; the set()s register-exact) |
| mLib mColor::lerp (instance 1) | `gm_m_color.c` | 0 of 1 (written, off: not reached) | - |
| `dCdFile_c` course data lookups / range checks (instance 1) | `gm_d_cd.c` | 24 of 25 (+1 written, off) | 2026-10-23 (register-exact verify + A/B) |
| `dActorCreateMng_c` creating the course actors (instance 1) | `gm_d_actorcreate.c` | 18 of 22 (+4 written, off) | 2026-10-23 (A/B + memory compare; register-exact verify of 4) |
| The layout wipes dWipeCircle_c / Dokan / Kuppa / Mario (calc, draw, set-ups, end check, setStatus, fades) and mWipeFader_c (instance 1) | `gm_d_wipe.c` | 32 of 35 (+3 mWipeFader_c written, off: not reached) | 2026-10-24 (A/B + memory compare; register-exact verify of 28 with `-DGM_WIPE_VERIFY`) |
| Score pop-ups dSmallScore_c / dSmallScoreManager_c (execute, draw, PosSet), the five-slot layout manager (0x8010C380), the 2D GX state keeper (0x80014330; instance 1) | `gm_d_smallscore.c` | 10 | 2026-10-24 (A/B + memory compare; register-exact verify of 7 with `-DGM_SS_VERIFY`) |
| dSys_c (the frame driver execute(), render / frame helpers, setBlack, clear colour, frame rate, effect heaps, dylink phases) and dScene_c (the scene base, createNextScene, fades; instance 1) | `gm_d_scene.c` | 29 (create / manager phases / setNextScene not here) | 2026-10-24 (A/B + memory compare) |
| `dNext_c` scene changes through next-gotos (instance 1) | `gm_d_next.c` | 9 of 11 (+2 written, off: changeScene / deleteInstance; execute is the module's) | 2026-10-24 (A/B; register-exact self-test `RT_GM_SELFTEST=next` of 7: random next data / positions on the live course) |
| `LytBase_c` (m2d::EmbedLayout_c) layout animations: start / loop / reverse / end set-ups, AnimePlay, isAnime / isAllAnime (instance 1) | `gm_d_lytbase.c` | 9 (the rest: gm_d_lytbuild.c) | 2026-10-26 (register-exact verify of 8 + A/B) |
| `LytBase_c` - ctor / dtor, build, resources, pane registers, AnmResV2_c / AnmGroup_c array pieces, SetScissorMask, doDelete (instance 1) | `gm_d_lytbuild.c` | 21 (+ 1 element destructor off) | 2026-10-29 (register-exact verify + A/B) |
| `LytTextBox_c` - setMessage / setText (instance 1) | `gm_d_lyttextbox.c` | 5 | 2026-10-29 (register-exact verify + A/B) |
| `dMessage_c` / `MsgRes_c` - the message archive (instance 1) | `gm_d_message.c` | 11 (+ 2 destructors off) | 2026-10-29 (register-exact verify + A/B) |
| `dSelectCursor_c` - the menus' cursor (instance 1; execute / draw in `gm_d_smallscore.c`) | `gm_d_selectcursor.c` | 11 | 2026-10-29 (register-exact verify + A/B) |
| `dCoin_c::execute`, `dCurtainMng_c`, `dDvd` / `dDvd::loader_c` (instance 1) | `gm_d_misc.c` | 7 | 2026-10-30 (A/B) |
| `Util::FrameCounter_c` (instance 1) | `gm_d_util.c` | 0 (6 written but off: never called by the tests) | 2026-10-30 |
| nw4r::ut `List_*` / `detail::LinkListImpl`, `IsValidBinaryFile` (instance 1) | `gm_nw4r_ut.c` | 10 | 2026-10-30 (register-exact verify + A/B) |
| `EGG::ColorFader` (instance 1) | `gm_egg.c` | 5 (+3 written, off: setFrame / fadeIn / fadeOut never called) | 2026-10-30 (A/B) |
| nw4r g3d / math leaves from the call profile: ResMdl / ResMat / ResNode getters, Sin/CosFIdx, matrix copies, the texture / BP / fog / z-compare state writes, display list calls, Camera matrices, SetScnObjOption, list dispatches; MSL strcmp / memcmp / strncmp and libm sin / cos / tan, Camera projection matrices, ScnObj::SetMtx, lyt pane positions, mTexture_c, EGG::Vector3f::normalise, the 2D GX state setters, the texture-buffer manager / allocator, the animation key / texture-entry lookups, scene change, ScnObj world matrix, G3DState::Invalidate, node world matrices, the texture-matrix cache, mTexture_c's EFB copy, the material flush, lights to light settings, the hermite keyframe evaluators, matrix inverse / rotation (instance 1) ; from 2026-11-13 the whole library range 0x80228000-0x802DC000 through `tools/gm_conv.py` (instance 1): every convertible function the five A/B inputs reach - g3d / lyt / snd / ut / math / EGG | `gm_nw4r_g3d.c` | 1,939 (+1 written, off: EGG::Math<float>::sqrt, no hle_funcs.txt name; ~1,240 convertible but unreached - mostly dead in play, see CHANGELOG (107) - and 230 refused not added) | 2026-11-15 (strict A/B, seven inputs `tools/ab_inputs/`; the first 198 + 127 also register-exact verify) |
| the enemy module `d_enemiesNP` (`fn_3_*`, 0x809A2EE0-0x80ACD1F8: the enemy actor classes on `dEn_c`, blocks, coins, items, the goal pole; instance 1, from 2026-11-15) | `gm_en_enemies.c` | 855 on of 7,698 (the ones the seven A/B inputs reach; 6,562 convertible, 1,029 native already as state-ID copies, 107 refused) | 2026-11-15 (strict A/B, seven inputs `tools/ab_inputs/`; probe with all 6,562 identical too) |
| `dWmActor_c` (the world map actor base) and the `dCsvData_c` getters (instance 1) | `gm_d_wm.c` | 26 (+ 7 written but off: never called by the tests) | 2026-10-27 (register-exact verify + A/B) |
| `dScStage_c::getLoopPosX` (instance 1) | `gm_d_stage.c` | 1 | 2026-10-27 (register-exact verify + A/B) |
| `d2d` - the draw-list wrappers, `d2d::Multi_c`, `ResAccMult_c` (instance 1) | `gm_d_2d.c` | 18 (+ drawBtween off; constructors / the mod's ArcResourceAccessor pieces not) | 2026-10-27 (register-exact verify + A/B) |
| `dRes_c` - the archive manager, `dRes_c::info_c`, `dResMng_c` (instance 1) | `gm_d_res.c` | 26 (+ the 3 destructors / plain copyRes off) | 2026-10-27 (register-exact verify + A/B) |
| the rest of fBase_c / fManager_c / dBase_c / dBaseActor_c: default virtuals, post steps, the base matrix (instance 1) | `gm_f_base.c`, `gm_f_manager.c`, `gm_d_base.c` | 12 (+6 written, off) | 2026-10-26 (register-exact verify + A/B) |
| `dRail_c` rails (instance 1) | `gm_d_rail.c` | 1 of 7 (+6 written, off: no rail rides in the tests) | 2026-10-23 (register-exact verify + A/B) |
| sLib helpers (addCalc, addCalcAngle, chase*, chaseAngle*, sPhase_c, cCounter_c; instance 1) | `gm_s_lib.c` | 13 of 14 (+1 written, off) | 2026-10-23 (register-exact verify + A/B) |
| cLib helpers (addCalcPos, chasePos, targetAngle*, cM atan2s / random, cRandom_c, cOwnerSetMg_c; instance 1) | `gm_c_lib.c` | 16 of 19 (+3 written, off) | 2026-10-23 (register-exact verify + A/B) |

"Verified": the self-test (every function, 400 / 200 random rounds) with no difference, the real
game under `RT_GM_VERIFY=1` (boot, file select, world map, 1-1, a Toad house: 24 of the 48
`dMj2dGame_c` functions reached, about 32 000 calls) with no difference, and the A/B replay with
identical per-field hashes (20 584 fields for `dMj2dGame_c`). The containers (instance 1): `RT_GM_VERIFY=1` over 5400 frames
(boot to 1-1) with 0 of 114 M calls different; A/B replay 25 440 fields, identical but for two
single fields explained above (an uninitialised local).

The verifier's poll count leaves out polls an interrupt or another thread made during the call
(`ppc_poll_foreign`, `rt_core.c`), and it reads all ranges back before restoring any (ranges may
overlap).

The module's class list and what is native: `NATIVE_PORT.md` (`python3 tools/native_port_status.py`).
Next (roadmap order): the rest of the 8-player module's menu and world-map classes, currently
`dScStage_c`; then the player (`dAcPy_c` / `daPlBase_c`), then the camera / scroll code.
