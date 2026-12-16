# HANDOFF: stage6/dol-lib (EAD's libraries, DOL 0x8015F130-0x80171400)

## Status

Branch stage6/dol-lib on main_working (90ea254 when tested, a5dfcd8 merged since). Strict A/B on the user's PC: identical on qs / goal /
d / roy / tower at full length (job stage6-dol-lib-1215-201733, below); merged main_working a5dfcd8
(tools only) after it.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, zig cc with the
build_linux_clang flags, 4-core session.

**Strict A/B** - on the combined tree (this row and dol-sound together, 503 functions, main_working
3ea28fb; the split onto 90ea254 adds only tools/ab_local and RT_DET_STOP / RT_HIDDEN), native
(`RT_GM_VERIFY=count:@<all 503>`) vs `RT_GM_VERIFY=orig:@<all 503>`, four runs at a time:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 21,852 | 0 |
| s_stock_1-1 (420 s) | 18,880 | 0 |
| d_no_input (420 s) | 20,313 | 0 |
| goal recipe (stock 1-1 to 88 s, then right + jumps, RT_TEST_POS=5500,4600,-480; 420 s) | 18,548 | 0 |

This branch built alone: a 60 s smoke run of s_stock_1-1 is identical to the combined native run
over its 3,228 fields.

Local A/B runner (the user's PC; every stage-6 native, 22289, against the PowerPC code), job stage6-dol-lib-1215-201733:

    A/B job stage6-dol-lib-1215-201733 - IDENTICAL
    stage6/dol-lib at 33866c38c5b0, windows, 33.1 min
      qs       native  32000 fields | vs PowerPC (22289 natives): 32000 fields, 0 differ
      goal     native  12000 fields | vs PowerPC (22289 natives): 12000 fields, 0 differ
      d        native  20000 fields | vs PowerPC (22289 natives): 20000 fields, 0 differ
      roy      native  12000 fields | vs PowerPC (22289 natives): 12000 fields, 0 differ
      tower    native   9000 fields | vs PowerPC (22289 natives): 9000 fields, 0 differ

Merged main_working a5dfcd8 afterwards (tools/ab_local and CHANGELOG only - no runtime change).

**Reach** (count runs, the four inputs): **125 of the 263** run.

**Register verify** (`RT_GM_VERIFY=@<45 functions> RT_GM_VERIFY_REGS=1`: the reached ones without
the constructors (a vtable store), the allocators / heaps / __nw / __dl, mDvd's boot functions
(0x8016AF50-0x8016C9E0: a second run stalls the loading), c_dylink (0x8015FE50-0x80160AC0: a second
run relocates the RELs twice), the creates / inits / loads / draws):

| run | fields | functions reached | calls | with differences |
|---|---|---|---|---|
| s_stock_quicksave (300 s, with the self-test) | 12,642 | 88 | 444,383 | 8 |
| s_stock_1-1 (420 s) | 20,113 | 39 | 456,895 | 8 |
| d_no_input (300 s) | 14,142 | 43 | 557,139 | 11 |

Every difference left is a second run's (the PowerPC version runs first with interrupts held off,
then the native on the same registers and memory; the heap, the sound engine, the controllers and
the GX state outside the compared ranges are not put back):
- r5 0x9032 vs 0x1032 (and 0x9032 vs 0): the MSR value OSRestoreInterrupts leaves in r5 - the
  PowerPC run is made with MSR[EE] cleared, the native with it set. Every function that takes the
  interrupt lock shows it.
- poll counts: loops that wait for another thread (DVD, sound, the controllers' reads) or walk a
  list the first run already changed.
- beginPad / endPad (mPad, every frame), fn_8016F5D0 (the Wii Remote data format, WPAD): r6 / r5 /
  r3 = -2 (WPAD_ERR_BUSY: the first run's request is still pending).
- fn_8016AD30 (mColorFader_c's draw): f3, a volatile FPR left by the GX calls (84 of 1,377 calls) -
  GX's shadow state differs on the second run (it skips the writes the first made). Not traced to
  the instruction; the strict A/B matches.
- fn_80163520 (m2d's animation binding): r5, heap pointers 0x50 apart, and polls - it allocates.
- mEf::levelEffect_c cleanup / fade / update, effect_c::follow, fn_8016D640, fn_8016D8E0 (the
  effects): r3 / r5 effect handles and polls - the first run already created / moved the emitter.

**Self-test** (`RT_GM_SELFTEST=eadlib`, s_stock_quicksave, with RT_GM_VERIFY_REGS=1): 58 leaf
functions x 300 rounds over a scratch object: **261,476 calls (with the game's own calls of the
same functions), 0 different**.

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into
default.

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

## CHANGELOG entry (draft)

### Stage 6: EAD's libraries (dol-lib)
What was not native yet of EAD's libraries in the main program (DOL 0x8015F130-0x80171400) is
native: sLib / cLib (c_dylink's REL loader, c_math, c_m3d), the framework's leftovers (fBase_c,
fManager_c, the archive loader), m2d, m3d's animation binders and capture, mAllocator_c,
mColorFader_c, mDvd (the DVD commands and archive loaders), mEf (the effects), mMtx, mPad, mVideo
and mVec - 263 functions in gm_ead_lib.c, structured, named from the symbol map and NSMBW-Decomp's
slices; fn_8015F3B0 / fn_8015F410 moved from gm_pf_family.c, 40 older written-but-off natives of the
range removed in favour of these. Strict A/B identical on quicksave / 1-1 / no input / goal / Roy's castle / the World 3 tower.

## DECOMP.md row (draft)

| dol-lib | gm_ead_lib.c: sLib / cLib / the framework's leftovers, m2d, m3d binders, mAllocator_c, mDvd, mEf, mMtx, mPad, mVideo, mVec - DOL 0x8015F130-0x80171400 (263 functions) | strict A/B identical (qs, s1, d, goal, roy, tower), register verify, count reach, self-test eadlib |

## Open items

1. Unreached (138 of 263): mostly mDvd / mEf / m3d paths these inputs don't take (the
   effects' less used kinds, the archive loaders' error paths, m3d capture). A course with more
   effects would reach more.
2. Six functions stay recompiled: they are entries of gm_m3d_anm.c's OVR_ENTRIES family macro
   (fn_80166110, 801663B0, 80166D10, 80166F90, sub80167a80__Q23m3d11anmTexSrt_cFv, fn_80167BD0);
   moving them means splitting that macro.
3. Most functions are named by address (lib_<5 hex>); field offsets stay numbers.
4. The "written but off" comments in gm_m_2d.c, gm_m_fader.c and others still name natives
   that were removed here; the files' comments need a tidy.
5. The register verify leaves out mDvd's boot functions and c_dylink (their second run breaks the
   boot) - covered by the strict A/B only.
