# HANDOFF: stage 6, dol-en-base-1 (the enemy base classes 1/3: main program 0x8001CBB0-0x800281C0)

**Status: paused (2026-12-15, at the user's request, waiting for the local A/B runner).** Not pushed
yet. Work is committed on the local branch `stage6/dol-en-base-1` (607ae7e, plus the merge of
`main_working` 90ea254, 9ae6268). Where it stopped: the rebuild after that merge was started and
stopped before it finished; the strict A/B after the merge, the CHANGELOG / DECOMP.md drafts
below in final form and the push are still to do.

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

## Verification (before the merge of 90ea254; build of 18:44)

- Offline equivalence check of each native against its conversion (random registers / memory,
  calls stubbed): 0 of 366 differ.
- Strict A/B native vs `RT_GM_VERIFY=orig:@<the 366>`, fresh nand per run:
  s_stock_quicksave 29,530 fields 0 different; s_stock_1-1 25,204 / 0; d_no_input 17,600 / 0;
  1-1 (s_stock_to_course + x_mixed from 92 s, RT_WARP=0,0,0,0) with RT_TEST_SPAWN of the four bros,
  a Bullet Bill, a ? balloon and a cannon ball 23,076 / 0; boss room (same input, RT_WARP=1,21,2,0)
  27,279 / 0.
- Reach (count:, the spawn run): 73 functions, 470,043 calls; plus the self-test.
- Register verify (the spawn run, 350 functions minus ctors / dtors / create / doDelete / heaps):
  13 with differences, all second-run artifacts: the static initialisers (run twice: the global
  destructor chain; other rows' sinits show the same), callees' state outside the object already
  advanced by the first run (model / animation draw and frames: bros draw CR, matrix calc f1,
  0x80025D20's r3 from the matrix call on a global matrix, +0x5B4 animation frame), poll counts.
- Self-test `RT_GM_SELFTEST=enbase1`: 140 leaf functions x 300 rounds, 0 different.
- gm_check_frames.py and check_jumptables.py: nothing listed.

## Still to do

- Rebuild on the merge, rerun the strict A/B (quicksave, 1-1, no input, spawn, boss room).
- 162 functions are reached by neither the runs nor the self-test (daEnBlockMain_c's hit paths,
  daEnCarry_c, the balloon-coin base, the giant skewer base, most of daBossDemo_c): more spawns or a
  directed hook needed.
- CHANGELOG entry and docs/DECOMP.md row drafts; push.
