# HANDOFF: stage 6, dol-enemy-boss-effects (Bowser Jr.'s base classes and the effects in the main program)

Branch `stage6/dol-enemy-boss-effects`, from `main_working` 118d4ed (still the latest at the push).
One new file, `runtime/gm_d_enemy_boss_effects.c`: 347 functions, all recompiled only before (none
moved), register-exact, structured, no gotos.

## Extent

| class / unit | addresses | functions |
|---|---|---|
| dEf (the rest: the effects' names by the number of players), dEf::dLevelEffect_c | 0x8008F920-0x8008FE2F | 6 |
| the pieces of a breaking block (by use: big brick, wooden box, icicle, volcanic rock, candlestick, Kamek's block) | 0x8008FE30-0x800908EF | 9 |
| the effect actor, the base of them all (by use) | 0x800908F0-0x8009099F, 0x80092290-0x800922FF | 5 + 2 |
| the pieces of a background tile (by use) | 0x800909A0-0x800910FF | 7 |
| the pieces of ice (by use) | 0x80091100-0x8009185F | 11 |
| the links of a broken chain (by use) | 0x80091860-0x80091F5F | 11 |
| the splashes on water, lava and poison (by use) | 0x80091F60-0x8009228F | 7 |
| dEffectBreakMgr_c / dEffActorMng_c, the effect actors' manager | 0x80092300-0x80092BFF | 17 |
| BGGMEffectRenderer and the group renderer (by use) | 0x80092C00-0x80092F0F | 9 |
| EffectManager_c | 0x80092F10-0x80094E7F | 34 |
| dEnBossKoopaJrBase_c (eleven states of its own) | 0x8009ACA0-0x8009E66F | 106 |
| dEnFumiCheck_c / dEnFumiProc_c (is it a stomp), with the car's eight StateID helpers | 0x800A2870-0x800A2BEF | 12 |
| dEnJrClownBase_c, the Junior Clown Car (eight states) | 0x800A2BF0-0x800A70AF | 111 |

In the row's ranges but left where they are: dEf::createPlayerEffect (3) and
createPlayerEffect_change (3) at 0x8008FB60-0x8008FD1F, under the port hooks in rt_retro.c; the
StateID template copies in gm_state_ids.c.

## Names

NSMBW-Decomp's headers where the class is there (dEnBoss_c's virtual functions by slot,
dBossLifeInf_c / dBossLife_Common_c, dEnFumiCheck_c, dEf, daPlBase_c's status numbers) and the
symbol map - names only, no code. Everything else is described "(by use)". Offsets, addresses,
constants, vtable slots and flags are #defines.

Made by a conversion script of my own (not committed, as the earlier rows') on the recompiled
bodies, then named by a dataflow; repeated pieces (a hit on Bowser Jr., an animation started, the
pieces' movement, the groups' matrices, the StateIDs) are shared helpers.

## Functions moved

None.

## Shared-file changes

- `runtime/hle_funcs.txt`: a new section at the end (347 names).
- `build.py` RUNTIME, `build_linux_clang.sh`: `gm_d_enemy_boss_effects` after `gm_nw4r_ut_math`.
- `tools/gm_prologues.py` RANGES: 0x8008F920-0x80094E80 and 0x800A2870-0x800A70B0 (not covered
  before); `runtime/gm_prologue.c` regenerated (18,113 functions).
- `tools/ab_local/lists/dol-enemy-boss-effects.txt`: new, the row's 347 names for the A/B runner.
- Calls by plain symbol to a function now listed -> its `hle_` entry, nothing else on those lines
  (325 calls): `gm_boss_04.c` (79), `gm_obj_06.c` (58), `gm_scenes_a / b.c` (46, 20),
  `gm_obj_07.c` (18), `gm_d_yoshi.c` (15), `gm_obj_08.c` (14), `gm_obj_02.c` (10) and a few each in
  `gm_actor_core.c`, `gm_boss_02.c`, `gm_d_bg_collision.c`, `gm_d_enemy_core.c`,
  `gm_d_player_parts.c`, `gm_d_sys.c`, `gm_en_01 / 02 / 04 / 06 / 08 - 12 / 14 / 16 / 18 / 19.c`,
  `gm_en_base_1.c`, `gm_obj_04 / 05 / 09 / 11 / 14 / 15.c`.

**For the merge:** a branch made before this one that calls any of the 347 by its plain symbol
will not link; the calls go through `hle_`.

## Directed test (inert without its variable)

`RT_TEST_EBFX="<frame>:<what>[:<n>][;...]"`, at player 1 in a course, for what no input reaches by
itself. `<what>`: `tile <n>` (a background tile breaks; bits 8-11 the colour), `ice <n>`,
`block <n>` (kind 0-8; the kind's archive must be loaded in the course, else one log line),
`chain <n>`, `splash <n>` (0-7), `shared <n>` (the 13 shared effects), `jr <n>` (Bowser Jr.'s
setFumi / Fire / Star / ShellDamage 0-3 and ...Dead 4-7), `hit <n>` (his collision callback n with
player 1's collider: 0 the touch, 2 the star, 8 a hip attack, 14 a fireball - this one goes through
his life to his end). It runs in dEffActorMng_c's execute (fn_800923D0): **leave fn_800923D0 out of
an `orig:` list with it**. `RT_TEST_PLPARTS`'s `star` keeps the player alive meanwhile.

Places: Bowser Jr. `RT_WARP=3,37,0,2`, `5,37,0,2`, `7,37,0,2` (the 4, 6 and 8 airships, straight
into his room); blocks `3,21,0,0` (kinds 0-2), `2,2,2,0` (3), `7,0,0,0` (4, 5), `6,20,2,0` (6); the chain `6,1,0,0`.

## Verification

**Strict A/B on the user's PC** (the runner, a Windows build): 14 runs, 163,500 fields, 0 different.

```
A/B job dol-enemy-boss-effects-1 - IDENTICAL
stage6/dol-enemy-boss-effects at a4ab26bd19ba, windows, 18.3 min
  qs       native  32000 fields | vs PowerPC (347 natives): 32000 fields, 0 differ
  s1       native  20000 fields | vs PowerPC (347 natives): 20000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (347 natives): 20000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (347 natives): 12000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (347 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (347 natives): 9000 fields, 0 differ
  jr_a     native   9000 fields | vs PowerPC (346 natives): 9000 fields, 0 differ
  jr_b     native   9500 fields | vs PowerPC (346 natives): 9500 fields, 0 differ
  jr_c     native   9500 fields | vs PowerPC (346 natives): 9500 fields, 0 differ
  fx       native   6500 fields | vs PowerPC (346 natives): 6500 fields, 0 differ
  blocks_w4 native   6000 fields | vs PowerPC (346 natives): 6000 fields, 0 differ
  blocks_w3 native   6000 fields | vs PowerPC (346 natives): 6000 fields, 0 differ
  blocks_w7 native   6000 fields | vs PowerPC (346 natives): 6000 fields, 0 differ
  blocks_w8 native   6000 fields | vs PowerPC (346 natives): 6000 fields, 0 differ
```

The first six are the presets. The others use the directed test (so without fn_800923D0): jr_a / b / c
the 4, 6 and 8 airships' fights with hits on Bowser Jr., `fx` the effects in 7-2, `blocks_*` the
breaking blocks' kinds 0-6. Only the handoff changed after a4ab26b.

Here, only a check: the 4 airship's fight with three hits and his end, `RT_WARP=3,37,0,2`, 8,000
fields, native against `orig:` of the row's 346 (without fn_800923D0): 0 different.

**Register verify.** The usual one (`RT_GM_VERIFY_REGS=1`) does not get through this row's
courses: with the list minus constructors, effects and drawing, the 4 and 6 airships stop as the
fight starts ("call to 00000000", lr 0x8016C798: a level effect inside an object whose memory the verify
puts back, but which stays in the global list), and a control that runs the PowerPC version twice
stops at the same field (compared for the 4 airship: the same hashes and messages). So I used a stricter one, a private
build of gm_verify.c (not committed): before each verified call all of MEM1 and MEM2 is saved, the
PowerPC version runs, the result is kept, everything is put back, the native runs from the same
state, and then **all 88 MB**, every register (GPR, FPR with ps1, CR, LR, CTR, CA) and the polls are
compared (the dead stack below r1 left out). The first 25 calls of each function, then one in 400;
a function called inside a verified one is not verified again there. It also takes the constructors,
allocations and creates that the usual one can't.

| run | functions | calls | different |
|---|---|---|---|
| 4 airship, Bowser Jr. (star, hip attack, star: his end) | 122 | 2,496 | 1 |
| 6 airship (a stomp, the last stomp) | 106 | 2,044 | 0 |
| 8 airship (a touch, six fireballs, a touch) | 106 | 2,093 | 0 |
| 7-2, the directed effects | 40 | 718 | 0 |
| the 4 tower, blocks 0-2 | 39 | 717 | 0 |
| the goal recipe, to the map and 1-2 | 30 | 709 | 0 |

8,777 calls, 156 functions, 1 different: one byte at 0x8042A5AB after fn_800A3AE0. The control
(the PowerPC version twice from the same state) reports the same byte at the same call, so it is
not the native's (not traced further).

**Self-test** (`RT_GM_SELFTEST=ebfx RT_GM_VERIFY_REGS=1`, at dEffActorMng_c's first execute): 67
functions x 300 rounds, 20,100 calls, 0 different.

**Offline harness** (mine, not committed): all 347, the PowerPC body against the native with every
callee stubbed, random registers / objects / callee results; registers, CR, CTR, CA, the calls and
their order, the memory written and the polls compared. 867,500 calls, 1,271 of 1,300 branch points,
0 differing; again on the final source 208,200 calls, 1,268 points, 0 differing. Two errors planted
on purpose were both found.

**Reach:** 288 of the 347 run in the game here. The other 59 ran only in the offline harness: 12
destructors and static destructors, the effect actor's four empty virtual functions, the
DemoAwake / Stoop / DieFall / DieFumi states of Bowser Jr.'s base and the Move / Damaged ones of the
car's, the damage colours' tenmetsuProc / Fin, setFireDead and setShellDead, his two score
functions, doDelete, the sweat, and small ones of the car (its knock-back, its sounds and smoke);
part of these the three Jr. classes may simply override.

`tools/gm_check_frames.py` and `tools/check_jumptables.py` report nothing. Every changed gm_*.c
compiles for Windows here (zig cc -target x86_64-windows-gnu); the A/B job linked and ran the Windows
build.

## CHANGELOG entry (draft)

- **Stage 6: dol-enemy-boss-effects - Bowser Jr.'s base classes and the effects, native (347
  functions).** `runtime/gm_d_enemy_boss_effects.c`: dEnBossKoopaJrBase_c (the fights on the
  airships: states, hits, life, the aura), dEnJrClownBase_c (the Junior Clown Car: propeller,
  steering, spin attack, faces), dEnFumiProc_c (is it a stomp), EffectManager_c (the effect system,
  its files, the groups' matrices, the copied screen, the shared effects), BGGMEffectRenderer, and
  dEffectBreakMgr_c / dEffActorMng_c with their effect actors (the pieces of blocks, tiles, ice and
  chains, the splashes). All recompiled only before. Register-exact, structured (no gotos). Directed
  test `RT_TEST_EBFX` (broken blocks, tiles, ice, chains, splashes, the shared effects, hits on
  Bowser Jr.). Verified: strict A/B identical over 14 runs (163,500 fields: the
  stock inputs, the goal, Roy, the tower, the three fights, the directed effects); a full-memory register verify over six runs (8,777
  calls; the one difference is in the PowerPC-against-itself control too); self-test ebfx 67 x 300,
  0 different. HANDOFF_dol-enemy-boss-effects.md.

## docs/DECOMP.md row (draft)

| dol-enemy-boss-effects: Bowser Jr.'s base classes and the effects (main program 0x8008F920-0x80094E7F, 0x8009ACA0-0x8009E66F, 0x800A2870-0x800A70AF: dEf, dEffectBreakMgr_c / dEffActorMng_c and the effect actors, BGGMEffectRenderer, EffectManager_c, dEnBossKoopaJrBase_c, dEnFumiProc_c, dEnJrClownBase_c - all recompiled only before) | gm_d_enemy_boss_effects.c | 347 | track B, register-exact, structured; strict A/B (14 runs), full-memory register verify with a control, self-test ebfx; RT_TEST_EBFX | **on** | 2026-12-16 (dol-enemy-boss-effects) |

## Open items

- 59 functions not reached in the game (above).
- The block kinds 7 and 8 (Kamek's block) were not spawned: his course ended before the directed
  test.
- Two players and more were not run; nor was anything looked at on a screen (the null renderer).
