# HANDOFF: stage 6, dol-koopalings (the Koopalings' base class and the chain chomps' chains in the main program)

Branch `stage6/dol-koopalings`, from `main_working` 5869cd4 (still the latest at the push).
One new file, `runtime/gm_d_koopalings.c`: 310 functions, all recompiled only before (none moved),
register-exact, structured, no gotos.

## Extent

| class / unit | addresses | functions |
|---|---|---|
| dEnTorideKokoopa_c: the Koopalings in the towers and the castles, and Kamek (the base of the classes in gm_boss_01 - 05.c; 28 states of its own) | 0x800A8710-0x800B03DF | 235 |
| dIggyWanKusari_c, the chain of Iggy's chain chomp (OBJ_IGGY_WANWAN; six states) | 0x800B9050-0x800BAABF | 35 |
| curves through keys: an integer, a number, a vector at a time (by use) | 0x800E8300-0x800E8AAF | 6 |
| dWanKusari_c, the chain chomp's chain (EN_WANWAN; the same six states) | 0x800E8B30-0x800EA53F | 34 |

In the row's ranges but left where they are: mVideo::create (0x800E8AB0), under the port's hook in
rt_aspect.c; six StateID template copies (0x800BA550 / 580 / 5B0, 0x800E9FD0, 0x800EA000 / 030) in
gm_state_ids.c.

The row calls dEnTorideKokoopa_c the tower Koopalings' base. The castle classes (gm_boss_01 / 02.c)
call it as well, so the file describes it as the base of both.

## Names

NSMBW-Decomp's headers where the class is there (dEnBoss_c's and dEn_c's virtual functions by slot,
dActor_c's fields, SOUND_e, the profile names), the symbol map, and the states' names from the
game's own strings - names only, no code. Everything else is described "(by use)". Offsets,
addresses, constants, vtable slots and flags are #defines.

Made by a conversion script of my own (not committed, as the earlier rows') on the recompiled
bodies, then named. Repeated pieces (a hit on a Koopaling, his end, an animation started, a voice
by Koopaling, the search for a key, the StateIDs) are shared helpers.

## Functions moved

None.

## Shared-file changes

- `runtime/hle_funcs.txt`: a new section at the end (310 names).
- `build.py` RUNTIME, `build_linux_clang.sh`: `gm_d_koopalings` after `gm_d_enemy_boss_effects`.
- `tools/gm_prologues.py` RANGES: 0x800A8710-0x800B03E0, 0x800B9050-0x800BAAC0 and
  0x800E8300-0x800EA540 (not covered before); `runtime/gm_prologue.c` regenerated (18,907 functions).
- `tools/ab_local/lists/dol-koopalings.txt`: new, the row's 310 names for the A/B runner.
- Calls by plain symbol to a function now listed -> its `hle_` entry, nothing else on those lines
  (352 calls): `gm_boss_01.c` (60), `gm_boss_02.c` (86), `gm_boss_03.c` (46), `gm_boss_04.c` (49),
  `gm_boss_05.c` (73), `gm_en_03.c` (1), `gm_en_18.c` (9), `gm_obj_02 / 03 / 05 / 07 / 08 / 13 / 14.c`
  (2, 3, 2, 6, 9, 4, 2).

**For the merge:** a branch made before this one that calls any of the 310 by its plain symbol
will not link; the calls go through `hle_`.

## Directed test (inert without its variable)

`RT_TEST_KOOPA="<frame>:<what>[:<n>][;...]"`, for what no input reaches by itself. `<what>`:
`state <n>` (the Koopaling's state 0-27, in the order of KK_STATES), `set <n>` (setFumi / Fire /
Star / Quake / ShellDamage 0-4, ...Dead 5-9), `hit <n>` (his collision callback n with player 1's
collider: 0 the touch, 2 the star, 8 a hip attack, 14 a fireball), `guard <n>` (player 1 takes no
damage for n frames, so that a fight lasts), `chain <n>` and `iggy <n>` (the state 0-5 of a chain
chomp's chain, of that of Iggy's). It runs in a Koopaling's preExecute and in the two chains'
executes: **leave fn_800A8C60, fn_800E8C00 and fn_800B9120 out of an `orig:` list with it**.

Places: the towers `RT_WARP=<world - 1>,21,1,1` (straight into the room; with `guard` from frame
5300 on the fight goes on by itself); the castles `<world - 1>,23,1,1` with
`RT_TEST_POS=4800,2512,-1408`; Iggy's chain chomp `4,23,1,1` with `RT_TEST_POS=5400,2200,-1590` and
r_castle_roy.txt; chain chomps `6,1,0,0`.

## Verification

**Strict A/B on the user's PC:** job `dol-koopalings-1`, submitted with the push; its result goes here.

Here, only a check: Larry's and Lemmy's towers with the directed hits, 8,600 fields each, native
against `orig:` of the row's 307 (without the three functions of the directed test): 0 different.

**Register verify.** A private, stricter build of gm_verify.c (not committed; the one of
HANDOFF_dol-enemy-boss-effects.md): before each verified call all of MEM1 and MEM2 is saved, the
PowerPC version runs, everything is put back, the native runs from the same state, then all 88 MB,
every register and the polls are compared (the dead stack below r1 left out). The first 12 calls of
each function, then one in 400; a function called inside a verified one is not verified again there.

| run | functions | calls | different |
|---|---|---|---|
| Larry's tower, a stomp | 87 | 512 | 0 |
| Roy's tower, hip attacks to his end | 77 | 529 | 0 |
| Wendy's tower, a stomp, BigJump_St, the star's end | 83 | 576 | 0 |
| Morton's tower, a quake, SlideHit, the shell's end | 94 | 630 | 0 |
| Lemmy's castle, a shell, the star, fire's end | 57 | 442 | 0 |
| Wendy's castle | 64 | 449 | 0 |
| Larry's tower, the states one after another | 108 | 745 | 0 |
| Iggy's tower, the states one after another | 86 | 626 | 0 |
| 7-2, the chain chomp's chain, its states | 28 | 211 | 0 |
| Iggy's castle, the chain of his chain chomp, its states | 37 | 289 | 0 |

5,009 calls, 192 functions, 0 different.

**Self-test** (`RT_GM_SELFTEST=koopa RT_GM_VERIFY_REGS=1`, at the first Koopaling's preExecute or
chain): 57 functions x 400 rounds, 0 different. Its first version did report differences, all from the test
itself: (1) the states that only pass on to a links' function made the verify run that one inside,
where it puts back the chain but not its links, so the second run started one step further - those
five states are out of the self-test now; (2) integers and random words read as numbers were NaNs,
whose bits depend on how the compiler orders an addition or folds a load and a store - the data has
no NaNs any more.

**Offline harness** (mine, not committed): all 310, the PowerPC body against the native with every
callee stubbed, random registers / objects / callee results; registers, CR, CTR, CA, the calls and
their order, the memory written and the polls compared. 775,000 calls, 1,126 of 1,154 branch points,
0 differing; after the last renames 217,000 calls, 1,116 points, 0 differing. Four errors planted on
purpose were all found.

**Reach:** 248 of the 310 run in the game here (eight towers, seven castles, Iggy's chain chomp,
7-2). Of the other 62, the self-test runs 31; the last 31 ran only in the offline harness: 19 empty
virtual functions, six sounds, executeState_ShellAtk, hitCallback_PenguinSlide, setBattleReady,
tenmetsuProc / Fin and the chain chomp's "the links go". The boss classes override most of them.

`tools/gm_check_frames.py` and `tools/check_jumptables.py` report nothing. Every changed gm_*.c
compiles for Windows here (zig cc -target x86_64-windows-gnu).

## CHANGELOG entry (draft)

- **Stage 6: dol-koopalings - the Koopalings' base class and the chain chomps' chains, native (310
  functions).** `runtime/gm_d_koopalings.c`: dEnTorideKokoopa_c (the fights in the towers and the
  castles: jumps, the wand, hits, the shell, the ends, the scenes before the fight),
  dIggyWanKusari_c and dWanKusari_c (the chains' links: loose, following, tight, let go), and the
  curves through keys. All recompiled only before. Register-exact, structured (no gotos). Directed
  test `RT_TEST_KOOPA` (a Koopaling's states and hits, a player without damage, the chains'
  states). Verified: a full-memory register verify over ten runs (5,009 calls, 0 different); self-test koopa 57 x 400, 0
  different; strict A/B: (the job's result). HANDOFF_dol-koopalings.md.

## docs/DECOMP.md row (draft)

| dol-koopalings: the Koopalings' base class and the chain chomps' chains (main program 0x800A8710-0x800B03DF, 0x800B9050-0x800BAABF, 0x800E8300-0x800EA53F: dEnTorideKokoopa_c, dIggyWanKusari_c, the curves through keys, dWanKusari_c - all recompiled only before) | gm_d_koopalings.c | 310 | track B, register-exact, structured; strict A/B (the job's result), full-memory register verify, self-test koopa; RT_TEST_KOOPA | **on** | 2026-12-16 (dol-koopalings) |

## Open items

- The strict A/B's result (above).
- 31 functions ran only in the offline harness (above).
- Kamek's room (`RT_WARP=7,21,1,1`): player 1 falls as he enters and the course ends, so only 29
  functions of the row ran with him.
- In Larry's tower the forced stomp at frame 6000 leaves the room without a running Koopaling (no
  preExecute from about 300 frames later, no end of the course); the PowerPC code does the same
  (0 of 8,600 fields differ), so it comes from forcing the hit there. Not traced.
- Two players and more were not run; nor was anything looked at on a screen (the null renderer).
