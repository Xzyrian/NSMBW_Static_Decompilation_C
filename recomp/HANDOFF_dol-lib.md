# HANDOFF: stage6/dol-lib (EAD's libraries, DOL 0x8015F130-0x80171400)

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

`runtime/gm_ead_lib.c`: 263 functions, structured (no PowerPC-branch gotos), register-exact, with
GM_HLE_INT entries and a self-test (RT_GM_SELFTEST=eadlib, host beginPad__4mPadFv). By unit
(NSMBW-Decomp slices): s_crc 1, s_lib 4 (fn_8015F3B0 / fn_8015F410 moved from gm_pf_family.c),
s_printf 3, s_StateID 1, c_dylink 33, c_lib 1, c_m3d 2, c_math 2, c_owner_set 1, f_arc_load 3,
f_base 3, f_manager 1, m_2d 13, m_3d 1, anm_mat_clr 2, anm_tex_pat 1, anm_tex_srt 2, anm_vis 3,
m_3d_capture 5, m_allocator 2, m_color 1, m_color_fader 2, m_fader_base 1, m_heap 2, m_mtx 3,
m_vec 2, m_wipe_fader 7, and 161 by address (mDvd, mEf, mPad, mVideo ... 0x8016AF50-0x801713C0).
Left out: 6 functions defined positionally inside gm_m3d_anm.c's OVR_ENTRIES family macro
(fn_80166110, 801663B0, 80166D10, 80166F90, sub80167a80__Q23m3d11anmTexSrt_cFv, fn_80167BD0) -
they stay recompiled.

## Shared-file changes

- runtime/hle_funcs.txt: fn_8015F3B0 / fn_8015F410 removed from the gm_pf_family section; a dol-lib
  section (263 names) at the end.
- runtime/gm_pf_family.c: pf_m_5f3b0 / pf_m_5f410 and their E() lines deleted (moved).
- Older natives that were written but off (not in hle_funcs.txt) and define the same hle_ symbols,
  deleted (pure deletions): gm_c_lib.c fn_80161060 / 801610B0 / 80161120; gm_d_wipe.c fn_80170D30 /
  80170D40 / 80170D80; gm_f_base.c fn_80161D90, onExecute, heapCreated; gm_m3d_anm.c anmVis
  setup / bind / internalBind, getEntryField2C (anmTexSrt), the GET_F lines for anmClr /
  fn_80166380 / anmTexPat / anmTexSrt getEntryField28; gm_m3d_scene.c fn_80164990; gm_m_2d.c
  DrawAllLayoutsAfterXandBeforeY, fn_801634D0, 801639A0, 80163A60, 80163A90, 80163C70, 80163D40,
  80163E10; gm_m_allocator.c fn_8016A4D0, 8016A6E0; gm_m_color.c fn_8016AA70; gm_m_fader.c
  fn_8016DCA0, 8016ABE0; gm_m_heap.c fn_8016E8E0, 8016E9F0; gm_m_mtx.c applyRotationZYX,
  fn_8016F050, zero, fn_80170A90, 80170B40; gm_s_lib.c fn_8015F560. (Their files' "written but off"
  comments still name some of them - to tidy.)
- Callers in other natives: plain-symbol calls of the newly listed functions changed to `hle_<name>`.
- build.py / build_linux_clang.sh: gm_ead_lib before rt_plat_win / rt_plat_linux.
- tools/gm_prologues.py RANGES: (0x8015F130, 0x80171400); runtime/gm_prologue.c regenerated.
