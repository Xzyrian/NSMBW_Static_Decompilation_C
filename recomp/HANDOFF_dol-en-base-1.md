# HANDOFF: stage 6, dol-en-base-1 (the enemy base classes 1/3: main program 0x8001CBB0-0x800281C0)

Branch `stage6/dol-en-base-1`, from `main_working` 3ea28fb, `main_working` 90ea254 merged in
before the final runs. One new file, `runtime/gm_en_base_1.c`.

## Extent

One new file, `runtime/gm_en_base_1.c`: 366 functions, register-exact, structured (no gotos), all
recompiled only before.

| part | range | functions |
|---|---|---|
| daBossDemo_c | 0x8001CBB0-0x8001DA4F | 50 |
| daBullet_c | 0x8001DA50-0x8001F6BF | 64 |
| dEn_c helpers / the giant skewer base (by use) | 0x8001F6C0-0x800207FF | 42 |
| daEnBlockMain_c | 0x80020800-0x800238BF | 91 |
| daEnBrosBase_c | 0x800238C0-0x800267EF | 85 |
| (no names) | 0x800267F0-0x80026BAF | 2 |
| daEnCarry_c | 0x80026BB0-0x800272EF | 9 |
| the balloon-coin base (by use) | 0x800272F0-0x800281BF | 23 |

Left recompiled (open items): the three `sStateStateMgr_c<dActorMultiState_c ...>` methods
(getStateID 0x80020FF0, executeState 0x80024100, getOldStateID 0x80025AA0: their mangled names are
no C identifier for hle_funcs.txt), and seven weak copies whose names the RELs' symbol maps also
have (dEn_c::isFunsui / beginFunsui / endFunsui / calcBoyonScale / isQuakeDamage,
dIceInfo::~dIceInfo, m3d::anmChr_c::~anmChr_c): hle_funcs.txt lists by name, so listing one also
replaces the REL copies and the link fails on duplicate orig_ symbols. The 40 StateID template
copies in the range stay in gm_state_ids.c.

## Names

115 virtuals named from the class vtables, slot by slot against NSMBW-Decomp's headers (reference
only); the seven static initialisers (.ctors table 0x802ED9E0) named `*_sinit`; the rest by address
with a "(by use)" comment of their calls and data.

## Shared-file changes

- `runtime/hle_funcs.txt`: a new section at the end (366 names).
- `build.py` RUNTIME / `build_linux_clang.sh`: `gm_en_base_1` before `rt_plat_win` / `rt_plat_linux`.
- `tools/gm_prologues.py` RANGES: (0x8001CBB0, 0x800281C0); `runtime/gm_prologue.c` regenerated.
- Calls by plain symbol to the now-listed functions switched to `hle_` entries (BL targets only):
  gm_en_02 (8), 03 (62), 04 (43), 05 (39), 07 (3), 12 (2), 13 (12), 14 (5), 15 (8), 18 (5),
  19 (8), gm_obj_01 (3), 02 (17), 03 (7), 14 (3), 17 (3).

## Verification

Local A/B on the user's PC (tools/ab_local), job `dol-en-base-1-1`, the whole stage-6 list:

    A/B job dol-en-base-1-1 - DIFFERS
    stage6/dol-en-base-1 at 32173b464a5d, windows, 35.2 min
      qs       native  32000 fields | vs PowerPC (22392 natives): 32000 fields, 0 differ
      goal     native  12000 fields | vs PowerPC (22392 natives): 12000 fields, 0 differ
      d        native  20000 fields | vs PowerPC (22392 natives): 20000 fields, 0 differ
      roy      native  12000 fields | vs PowerPC (22392 natives): 12000 fields, 0 differ
      tower    native   9000 fields | vs PowerPC (22392 natives): 9000 fields, 0 differ
      spawn    native  20000 fields | vs PowerPC (22392 natives): 20000 fields, 14782 differ (0 isolated, 14782 persistent; first at field 5218)
      bossroom native  20000 fields | vs PowerPC (22392 natives): 20000 fields, 0 differ

The spawn run's difference is the job, not a native: RT_TEST_SPAWN's hook runs in dScStage_c's
execute entry (fn_2_1B82C0, gm_scenes_b.c), which the stage-6 list contains, so the PowerPC side
spawned nothing. Found by bisecting the list in this session (the difference stays with this row's
366 left out of the list; 22,026 -> 5,507 -> 1,377 -> 345 -> 86 -> 20 -> 5 -> fn_2_1B82C0).
Rerun with `"exclude": ["fn_2_1B82C0"]`:

    A/B job dol-en-base-1-2 - IDENTICAL
    stage6/dol-en-base-1 at 32173b464a5d, windows, 17.0 min
      spawn    native  20000 fields | vs PowerPC (22391 natives): 20000 fields, 0 differ

"spawn" = s_stock_to_course + x_mixed's play from 92 s, RT_WARP=0,0,0,0,
RT_TEST_SPAWN=4800:112:0:96:0:bros;4810:110:0:160:0:bros;4820:111:0:224:0:bros;
4830:113:0:-96:0:bros;4840:127:0:300:16:killer;4850:221:0:64:48:hatena_balloon;
4860:347:0:128:32:houdai_ball (the four Bros, a Bullet Bill, a ? balloon, a cannon ball);
"bossroom" = the same input with RT_WARP=1,21,2,0.

In this session (before the merge of 90ea254; native vs `RT_GM_VERIFY=orig:@<this row's 366>`):
s_stock_quicksave 29,530 fields 0 different; s_stock_1-1 25,204 / 0; d_no_input 17,600 / 0;
spawn 23,076 / 0; bossroom 27,279 / 0. After the merge: builds, gm_check_frames.py and
check_jumptables.py list nothing, a no-input smoke run (7,542 fields) is identical to the earlier
native run.

- Offline equivalence check of each native against its conversion (random registers / memory,
  calls stubbed): 0 of 366 differ (a mutation test: 38 of 40 negated conditions caught).
- Reach (count:, the spawn run): 73 functions, 470,043 calls; the self-test covers 140 more.
- Register verify (the spawn run; 344 functions: not the constructors, destructors, creates,
  doDeletes, heaps or static initialisers): 13 with differences, all second-run artifacts - the
  static initialisers (in the first list: run twice, the global destructor chain; other rows'
  sinits show the same), state outside the object that the first run already advanced (model /
  animation draws and frames: daEnBrosBase_c's draw CR from the model's draw, the matrix
  calculation's f1, 0x80025D20's r3 from a matrix call on a global matrix, the animation frame at
  +0x5B4, daBullet_c's execute +0x15A), and poll counts.
- Self-test `RT_GM_SELFTEST=enbase1`: 140 leaf functions x 300 rounds, 0 different.

## CHANGELOG entry (draft)

- **Stage 6: dol-en-base-1 - the enemy base classes in the main program (1/3) native (366
  functions).** `runtime/gm_en_base_1.c`: 0x8001CBB0-0x800281BF - daBossDemo_c (the boss rooms'
  start / end demos), daBullet_c (the Bullet Bill / cannon-ball base: eaten, spat, reflected, the
  hit reactions), the dEn_c helpers and the giant skewer base (by use), daEnBlockMain_c (the
  hittable blocks' up / down moves), daEnBrosBase_c (the Bros: throwing, the deaths, ice),
  daEnCarry_c and the balloon-coin base (by use), with the units' static initialisers. All
  recompiled only before. Register-exact, structured (no gotos); the virtuals named from the
  vtables (NSMBW-Decomp's slot order, reference only), the rest by use. Verified: local A/B
  identical on qs, goal, d, roy, tower and a boss room (the whole stage-6 list), spawned Bros /
  Bullet Bill / balloon / cannon ball; register verify, only second-run artifacts;
  self-test enbase1 140 x 300, 0 different. HANDOFF_dol-en-base-1.md.

## docs/DECOMP.md row (draft)

| dol-en-base-1: daBossDemo_c, daBullet_c, the giant skewer base, daEnBlockMain_c, daEnBrosBase_c, daEnCarry_c, the balloon-coin base (main program 0x8001CBB0-0x800281BF, 366 recompiled only) | gm_en_base_1.c | 366 | track B, register-exact, structured; local A/B (qs, goal, d, roy, tower, spawn, boss room), regs, self-test enbase1 | **on** | 2026-12-16 (dol-en-base-1) |

## Open items

- 162 functions are reached neither by the runs nor by the self-test:
  most of daEnBlockMain_c's hit paths, daEnCarry_c, the balloon-coin base, the
  giant skewer base, most of daBossDemo_c's demo states. They need spawns of the blocks / carried
  enemies / balloon coins beside the player, or a directed hook.
- Left recompiled: the three sStateStateMgr_c methods and the seven same-named weak copies (above);
  listing the weak copies needs recomp.py to list by address.
- The job runner's spawn runs must exclude fn_2_1B82C0 (dScStage_c's execute, the RT_TEST_SPAWN
  hook): worth a line in tools/ab_local/README.md.
- The conversion scripts are not committed (as the earlier rows').
