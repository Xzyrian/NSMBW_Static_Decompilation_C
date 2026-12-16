# HANDOFF: stage 6, dol-en-base-3 (the enemy and object base classes 3/3: main program 0x80035320-0x80040920, 0x80041860-0x80043430, 0x80044940-0x800460D0)

Branch `stage6/dol-en-base-3`, from `main_working` 118d4ed (still the latest when pushed). One new
file, `runtime/gm_en_base_3.c`.

## Extent

`runtime/gm_en_base_3.c`: 369 functions, register-exact, structured (no gotos), all recompiled only
before. Nothing moved: none of them was in a transliteration file.

| part | range | functions |
|---|---|---|
| daEnNetNoko_c (the climbing Koopa on a fence; by its StateIDs) | 0x80035320-0x8003656F | 28 |
| daEnObjCoinBlock_c (by its StateIDs) | 0x80036570-0x80037E9F | 36 |
| daEnShell_c (NSMBW-Decomp's d_a_en_shell.cpp) | 0x80037EA0-0x8003C62F | 87 |
| daEnShell_c's StateID base getters after the unit (by use) | 0x8003C630-0x8003C9EF | 2 |
| daEnSuperBigPile_c (by its StateIDs) | 0x8003C9F0-0x8003DBCF | 47 |
| daEnTogezoBase_c (NSMBW-Decomp's d_a_en_togezo_base.cpp) | 0x8003DBD0-0x8004053F | 62 |
| daEnTogezoBase_c's StateID base getters after the unit (by use) | 0x80040540-0x8004091F | 4 |
| daLiftDownOnBase_c (by its StateIDs) | 0x80041860-0x8004342F | 57 |
| daNetEnemy_c (by its StateIDs) | 0x80044940-0x80044E4F | 13 |
| the pipe base (by use: obj_dokan_A / obj_dokan_B's resources) | 0x80044E50-0x800460CF | 33 |

Not here: the 61 StateID template copies in the ranges (sFStateVirtualID_c<...> / sFStateID_c<...>),
which stay in gm_state_ids.c.

## Names

- The classes: from their StateIDs' name strings (`daEnNetNoko_c::StateID_DieFumi` ...).
- Virtuals: the class vtables (daEnShell_c 0x80305950, daEnTogezoBase_c 0x803063F8, daNetEnemy_c
  0x80307580, daEnNetNoko_c 0x8030533C, daEnSuperBigPile_c 0x80305F10, daLiftDownOnBase_c 0x80307914 /
  0x80307068, and the pipe / lift units' 0x80306F78, 0x80306D60, 0x80307A74, 0x80307B48, 0x80309DA0)
  slot by slot against NSMBW-Decomp's headers (reference only, nothing copied). Slots past the
  base's are the class's own (`vf<offset>`, by use).
- States: the StateIDs' member pointers ({0, vtable offset, 0x60} for the virtual ones, {function, 0,
  -1} for the others) paired with their name strings in order.
- d_a_en_shell.cpp and d_a_en_togezo_base.cpp: NSMBW-Decomp has their source; the functions between
  two named ones by its definition order (only where the counts agree).
- The units' static initialisers from .ctors (0x802ED9E0); the 12-byte StateID base getters by
  their body (the symbol of the address they return).
- 287 of 369 named this way; the other 82 by address (`<unit>_<5 hex>`), each with what it calls.

## Shared-file changes

- `runtime/hle_funcs.txt`: a new section at the end (369 names).
- `build.py` RUNTIME / `build_linux_clang.sh`: `gm_en_base_3` after `gm_en_base_1` (before
  `rt_plat_win` / `rt_plat_linux`).
- `tools/gm_prologues.py` RANGES: (0x80035320, 0x80040920), (0x80041860, 0x80043430),
  (0x80044940, 0x800460D0); `runtime/gm_prologue.c` regenerated.
- Wire step (calls by plain symbol to the now-listed functions switched to their `hle_` entries;
  BL targets and tail calls only, comments untouched): gm_actor_core (3), gm_en_03 (1), 04 (1),
  05 (4), 12 (13), 13 (20), 14 (4), 16 (9), 17 (2), 19 (2), gm_en_base_1 (1), gm_obj_09 (5),
  12 (5), 14 (12). Mechanical: redo with the same rule on a conflict rather than hand-merge.
- New: `tools/ab_lists/dol-en-base-3.txt` (this row's 369 names, for the local A/B's
  `"list": "file:..."`).

## Verification

The user's game files, the common environment, a fresh nand/ per run, build_linux_clang's flags
(zig cc). "course" below is s_stock_to_course + x_mixed's play from 92 s.

**Strict A/B on the user's PC** (tools/ab_local, job `dol-en-base-3-1`, `list: file:tools/ab_lists/dol-en-base-3.txt`):
every run identical; the spawn run stopped early on both sides alike.

    A/B job dol-en-base-3-1 - ERROR (the spawn run ended early on both sides, see below)
    stage6/dol-en-base-3 at 1ba31e05aa90, windows, 33.7 min
      qs       native  32000 fields | vs PowerPC (369 natives): 32000 fields, 0 differ
      goal     native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      d        native  20000 fields | vs PowerPC (369 natives): 20000 fields, 0 differ
      roy      native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      tower    native   9000 fields | vs PowerPC (369 natives): 9000 fields, 0 differ
      spawn    native   5218 fields (incomplete) | vs PowerPC (369 natives): 5218 fields, 0 differ
      climb    native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      skewer   native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      spiny    native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      spiketop native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      koopa    native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      lift     native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      pipe     native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ
      met      native  12000 fields | vs PowerPC (369 natives): 12000 fields, 0 differ

The verdict says ERROR only because the spawn run ended early: both the native and the PowerPC
run stop at field 5,218 with the same fatal call to 0 in m3d::mdl_c::calcWorld (lr 0x8016A1C8),
right after the last spawned Spiny (profile 57) is created. It is the same recipe problem as the
lift / Buzzy Beetle spawns in this session (an actor created outside its course with a model it
can't bind), not a native: the two runs agree on every field up to it. A spawn recipe without the
later Spinies (two Koopas, a cliff Koopa and two Spinies created at frames 4810 / 4820, which ran
9,000 fields here without stopping) is the one to use if the coordinator wants a full-length
spawn run.

Runs in the job: qs, goal, d, roy, tower, and on the course input: spawn (1-1, RT_TEST_SPAWN
two Koopas, two Spinies, a ceiling Spiny, a cliff Koopa), climb (4-24 at the climbing Koopas),
skewer (4-24 area 3 at the giant skewer), spiny (2-2 at the Spinies), spiketop (2-3), koopa (1-20),
lift (1-22), pipe (1-24), met (6-3).

In this session (native vs `RT_GM_VERIFY=orig:@<this row's 369>`):

| input | fields compared | different |
|---|---|---|
| 4-24 at the climbing Koopas (RT_WARP=3,23,0,0 RT_TEST_POS=4100,1100,-336) | 17,164 | 0 |
| 1-1 + RT_TEST_SPAWN (Koopas, Spinies, a cliff Koopa, Buzzy Beetles, a sinking lift, pipes) | 5,218 | 0 |

The spawn runs stop at field 5,218 on both sides alike: a Buzzy Beetle created without its archive
calls a null model function, and the sinking lift created outside its course hangs - a recipe
problem, not a native (the PowerPC side does the same at the same field). The job's spawn recipe
leaves both out.

- Reach (`RT_GM_VERIFY=count:`, the course runs 4-24 / 2-2 / 1-22 / 1-24 and the spawns): 91
  functions, 2.58 million calls; with the self-test, 201 of 369.
- Register verify (`RT_GM_VERIFY=<327: not the constructors, destructors, creates, doDeletes,
  deleteReadys, static initialisers>` with RT_GM_VERIFY_REGS=1; 4-24, 14,000 fields, 32 functions
  reached): 3 with differences, all second-run artifacts - fn_80035820 (daEnNetNoko_c, poll count
  4025 vs 3989), fn_80035B10 (daEnNetNoko_c's texture-pattern setup: CR1 from the animation
  callees, whose state the first run changed), daNetEnemy_c::execute 0x80044960 (the state machine
  moves the actor again: f1 and the poll counts). On the 1-1 spawn run, 0x8003C010 (a member's
  deleting destructor) showed r5 = the MSR from the heap's second free: a destructor, now left out
  of the list.
- Self-test `RT_GM_SELFTEST=enbase3` (from 0x80036A70, which every course reaches): 146 leaf
  functions x 300 rounds, 0 different.
- `tools/gm_check_frames.py` and `tools/check_jumptables.py` list nothing; a no-input run of the
  final build matches the pre-change build's over 3,000 fields.

## CHANGELOG entry (draft)

- **Stage 6: dol-en-base-3 - the enemy and object base classes in the main program (3/3) native
  (369 functions).** `runtime/gm_en_base_3.c`: 0x80035320-0x80040920, 0x80041860-0x80043430,
  0x80044940-0x800460CF - daEnNetNoko_c (the climbing Koopas), daEnObjCoinBlock_c,
  daEnShell_c (the shell enemies' base: sleep, carry, kick and slide, wake-up, the hit checks),
  daEnSuperBigPile_c (the giant skewers' push / return), daEnTogezoBase_c (the Spiny: walk, the
  rolled-up ball, the changes), daLiftDownOnBase_c (the lifts that sink when stood on),
  daNetEnemy_c (the fence enemies) and the pipe base (by use), with the units' static
  initialisers. All recompiled only before. Register-exact, structured (no gotos); the classes
  and states from their StateIDs, the virtuals from the vtables (NSMBW-Decomp's slot order,
  reference only), the two units NSMBW-Decomp has by its definition order, the rest by use.
  Verified: local A/B identical on qs, goal, d, roy, tower and eight course runs (1-20, 1-22, 1-24, 2-2, 2-3, 4-24 twice, 6-3), the 1-1 spawn run identical up to where both sides stop alike; register verify,
  only second-run artifacts; self-test enbase3 146 x 300, 0 different. HANDOFF_dol-en-base-3.md.

## docs/DECOMP.md row (draft)

| dol-en-base-3: daEnNetNoko_c, daEnObjCoinBlock_c, daEnShell_c, daEnSuperBigPile_c, daEnTogezoBase_c, daLiftDownOnBase_c, daNetEnemy_c, the pipe base (main program 0x80035320-0x80040920, 0x80041860-0x80043430, 0x80044940-0x800460CF, 369 recompiled only) | gm_en_base_3.c | 369 | track B, register-exact, structured; local A/B (qs, goal, d, roy, tower, courses, spawns), regs, self-test enbase3 | **on** | 2026-12-16 (dol-en-base-3) |

## Open items

- 168 functions are reached neither by the runs nor by the self-test: most of daEnObjCoinBlock_c's
  states, daEnSuperBigPile_c, daLiftDownOnBase_c's moves and the pipe base, much of daEnShell_c's
  carry / kick paths. They need a course where the player carries and kicks shells, the sinking
  lifts ridden, or a directed hook (RT_TEST_SPAWN can't make the lift: it hangs outside its course).
- The job runner's spawn runs leave fn_2_1B82C0 (the RT_TEST_SPAWN hook's scene execute) out of the
  list automatically here (it isn't in this row's list file); with the full stage-6 list it must be
  in `exclude` (as dol-en-base-1 found).
- The conversion / naming scripts are not committed (as the earlier rows'); they are the lib-egg
  converter (conv.py, genfile.py) with this row's names (vtables, StateIDs, NSMBW-Decomp's order).
