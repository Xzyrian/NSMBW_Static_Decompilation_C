# HANDOFF: stage6/dol-sound (the game's sound, DOL 0x80194950-0x8019F0B0)

## Status: paused (work in progress, not pushed)

Paused on the user's request (2026-12-15, for the local A/B runner). Committed locally only, on top of
main_working 90ea254. Where it stopped:

- Done: the native file generated, callers wired to the `hle_` entries, the shared-file edits below,
  `gm_check_frames.py` and `check_jumptables.py` clean, full build links.
- Strict A/B, done on the COMBINED tree (both rows together, on main_working 3ea28fb, before the
  split), native (`RT_GM_VERIFY=count:@<all 503>`) vs `RT_GM_VERIFY=orig:@<all 503>`, four runs in
  parallel at a time on 4 cores:

  | input | fields compared | different |
  |---|---|---|
  | s_stock_quicksave (480 s) | 21,852 | 0 |
  | s_stock_1-1 (420 s) | 18,880 | 0 |
  | d_no_input (420 s) | 20,313 | 0 |
  | goal recipe (stock 1-1 to 88 s, then right + jumps, RT_TEST_POS=5500,4600,-480; 420 s) | 18,548 | 0 |

  Reach (count runs, the four inputs): 251 of the 503 functions run (125 lib, 126 sound).
- NOT done yet: the strict A/B on this branch alone after the split onto 90ea254 (the lib branch
  builds; the sound branch is generated but not built), the register verify, the self-test totals.
- Register verify, partial (stopped mid-run, s_stock_1-1 / s_stock_quicksave, ~1,080 fields):
  excluded so far as their second run cannot match: constructors (a vtable store), __nw / __dl /
  allocators, the sound system init (fn_80194950, fn_80194B90: a second run hangs the boot), mDvd's
  boot functions (0x8016AF50-0x8016C9E0: a second run stalls the loading), c_dylink
  (0x8015FE50-0x80160AC0: a second run relocates the RELs twice). Differences still to explain or fix
  (function, calls, different): beginPad 1073/1017 (polls, r6), endPad 1072/1072 (r5 0x9032 vs
  0x1032: MSR EE - the PowerPC run is made with interrupts held off, a verify artifact),
  fn_8016AD30 774/10, fn_80163520 262/109 (polls, r5), fn_80194C50 1069/1068, fn_8016F5D0 12/12,
  fn_80195820 3/3, fn_80194E70 4/3, fn_8019E2E0 4/3, fn_8019B660 6/4, and single ones in
  fn_801972D0, 8019BBA0, 8019DF40, PlaySoundWithFunctionB4, 8019E080, 80195D30, 80195760,
  8019B560, 8019D480, 80195490. Many of the sound ones are likely sound-handle / poll artifacts,
  but each needs a look (the strict A/B being identical says the game state matches).
- Self-tests: eadlib (58 functions) and dolsnd (23 functions, host fn_80196690) start and finish
  in s_stock_quicksave; the totals at exit were not collected yet.

Next steps: build this branch, rerun the strict A/B on the four inputs (or through the local A/B
runner once it is on), finish the register verify list and explain each difference, collect the
self-test totals, then the CHANGELOG / DECOMP.md drafts and push.

## What is in it

`runtime/gm_snd.c`: 240 functions, structured, register-exact, GM_HLE_INT entries, self-test
RT_GM_SELFTEST=dolsnd (23 functions, host fn_80196690). Extents (by the named functions): sound
system setup 0x80194950-0x80196190, SndAudioMgr from 0x80196190, NMSndObjectBase from 0x80197300,
SndObjctEmy from 0x80197650, SndObjctCmnEmy from 0x80197F00, SndObjctCmnMap from 0x80198C30,
SndObjctPly from 0x80199FB0, SndSceneMgr from 0x8019BC50, Snd2DCalc from 0x8019ECE0. Most are named
by address (snd_<5 hex>).

## Shared-file changes

- runtime/hle_funcs.txt: a dol-sound section (240 names) at the end.
- Callers in other natives: plain-symbol calls of the newly listed functions changed to `hle_<name>`.
- build.py / build_linux_clang.sh: gm_snd before rt_plat_win / rt_plat_linux.
- tools/gm_prologues.py RANGES: (0x80194950, 0x8019F0B0); runtime/gm_prologue.c regenerated.
- This branch has NOT been built yet after the split (the combined tree built and passed the A/B).
