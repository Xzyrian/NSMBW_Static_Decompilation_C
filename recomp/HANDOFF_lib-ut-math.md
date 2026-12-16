# HANDOFF: stage 6, lib-ut-math (nw4r ut and nw4r math)

Branch `stage6/lib-ut-math`, from main_working a5dfcd8.

**STATUS:** done. Strict A/B on the user's PC (job lib-ut-math-2): identical on all five runs. main_working is still a5dfcd8 (the branch's base): nothing to merge.

## Extents

The row's range, confirmed from the code (the estimate was ~320 functions / ~130 native / ~190 to do):

- **ut 0x80228DD0-0x802331A0** (235 functions): starts at ut_list.cpp (NSMBW-Decomp's slice lines up with List_Init at 0x80228DD0, after the SDK's __DBEXIWriteRam), ends with ut's static init (0x80233110).
- **db 0x802331A0-0x80237A60** (103 functions: DirectPrint, Console, Exception, MapFile) - **left out**: STOCK.md stage 7 says "db (debug) skipped".
- **math 0x80237A60-0x80239E30** (41 functions): FExp / FLog first, g3d's ResFile starts at 0x80239E30.

ut + math: 276 functions, 116 already native (106 in gm_nw4r_g3d.c, 10 in gm_nw4r_ut.c - they stay there), **160 recompiled only: all 160 now native in the new runtime/gm_nw4r_ut_math.c**.

| extent | what (by use; NSMBW-Decomp source/lib/nw4r for names only) | new | already native |
|---|---|---|---|
| 80229200-80229360 | ut::CharStrmReader | 3 | 1 |
| 80229360-80229810 | ut::TagProcessorBase<char> | 5 | 1 |
| 80229810-80229CC0 | ut::TagProcessorBase<wchar_t> | 3 | 3 |
| 80229CC0-80229F30 | ut::IOStream / ut::FileStream | 13 | 4 |
| 80229F30-8022A4C0 | ut::DvdFileStream | 6 | 5 |
| 8022A4C0-8022A970 | ut::DvdLockedFileStream | 16 | 4 |
| 8022A970-8022B230 | ut::NandFileStream | 27 | 3 |
| 8022B230-8022B410 | ut::LockedCache | 2 | 6 |
| 8022B410-8022C9C0 | ut::Font / RomFont / ResFontBase / ResFont | 33 | 24 |
| 8022C9C0-8022DDE0 | ut::CharWriter | 2 | 10 |
| 8022DDE0-80230760 | ut::TextWriterBase<char> | 24 | 1 |
| 80230760-80233110 | ut::TextWriterBase<wchar_t> | 19 | 7 |
| 80233110-802331A0 | ut's static init | 0 | 1 |
| 80237A60-80237BA0 | math: arithmetic (FExp / FLog) | 2 | 0 |
| 80237BA0-80238540 | math: triangular, matrix / vector types | 0 | 17 |
| 80238540-80239E30 | math: geometry (PLANE, AABB, frustum, intersections) | 5 | 17 |

Names: this DOL has symbols for few of these (all by address, `utm_<5 hex>`, each with what it calls); the unit headers are by use (vtables, the SDK calls: DVD*, NAND*, LC*, OS mutexes). Converted by the earlier library rows' script (conv.py / genfile.py / genout.py, project-files dol-lib-sound/tools_work), extended for this row:

- **Dynamic frames (16 functions: the printf variants** of CharWriter / TextWriterBase - Printf, VPrintf, the format-string widths and rects): they alloca a buffer (`stwux r1`, r31 = the frame pointer) and pop through the back chain. The natives move R(1) as the PowerPC code does and set R(1) = the frame, R(10) = the caller's stack pointer (and R(11) for the _restgpr ones) before the return, as the epilogue leaves them; the saved registers come back with GM_NV_KEEP.
- **Late frames (2: FExp 0x80237A60, the AABB / frustum test 0x80239780)**: a few loads (no r1) before the stwu - GM_FRAME(n) first, no prologue replay (gm_check_frames.py is clean).
- No gotos; 4 do { } while (0) merge blocks, 3 skip flags.

**Functions moved:** none (all 160 were recompiled only).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): lib-ut-math ...", 160 names.
- tools/recomp.py (load_hle): a listed name that is not a C identifier (`<w>`) becomes one for its `orig_` / `hle_` (`[^A-Za-z0-9_]` -> `_`). **The same two-line change as stage6/lib-lyt-ef's (8252e50), byte for byte** - the two branches merge without a conflict there. Its natives register the sanitized names (`__ct__Q34nw4r2ut17TextWriterBase_w_Fv`), which is what RT_GM_VERIFY lists must name.
- **Merge note for lib-lyt-ef:** its gm_nw4r_lyt_ef.c calls the two functions by their recompiled names (`__ct__Q34nw4r2ut17TextWriterBase_w_Fv_80230780`, `__dt__..._802307E0`, around line 11661 / 11668 at 8252e50); once this branch is in, those two calls must use `hle___ct__Q34nw4r2ut17TextWriterBase_w_Fv` / `hle___dt__Q34nw4r2ut17TextWriterBase_w_Fv` or the link fails.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_nw4r_ut_math.
- tools/gm_prologues.py: no change (0x80228000-0x802DC000 is already in RANGES); runtime/gm_prologue.c regenerated.
- Wire step: plain-symbol calls switched to `hle_`: gm_d_bg.c (fn_802394E0, one call) and gm_scenes_b.c (fn_80238540, two calls).

## Verification

The user's orig/ + extracted disc, the common environment, a fresh nand/ per run, zig cc (the build_linux_clang flags).

**Strict A/B on the user's PC:** job `lib-ut-math-2` (lib-ut-math-1, on the first push without the two wide-text functions, was cancelled), `list: stage6`:

```
A/B job lib-ut-math-2 - IDENTICAL
stage6/lib-ut-math at fdcade446932, windows, 37.5 min
  qs       native  32000 fields | vs PowerPC (22184 natives): 32000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (22184 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (22184 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (22184 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (22184 natives): 9000 fields, 0 differ
```
(The runner's stage6 list takes hle_funcs.txt's names as written, so the two `<w>` names do not match their natives' registered names (`..._w_Fv`) and stay native in the PowerPC run; they were checked in my session against their PowerPC code: 13,209 / 54,445 calls, 0 different.)

**Strict A/B in my session** (native vs `RT_GM_VERIFY=orig:@<the 160>`): d_no_input to RT_DET_STOP=20000: 20,000 fields, identical (`cmp` of the two .hash files); the same with the 158 before the last two were added.

**Reach** (`RT_GM_VERIFY=count:@<the 158>`): s_stock_quicksave (30,434 fields) and d_no_input (20,000): **6 of 160** - TextWriterBase<wchar_t>'s ctor / dtor (492,845 / 2,040,558 calls in qs: lyt's text boxes make one on the stack per measure / draw), the DvdLockedFileStream ctors 0x8022A590 / 0x8022A620, its Read 0x8022A750 (1,426 calls in qs) and the LockedCache enable 0x8022B230; 0 different. The rest of the row is code the game barely uses: the game draws text with lyt (whose CharWriter / TextWriter calls are already native in gm_nw4r_g3d.c), the NAND stream and the printf variants are unused, and the math geometry functions here are called from rarer code (dBg 0x80080994, dWorldCamera 0x8092DA00). No input reaches them; the pure ones are covered by the self-test below.

**Register verify** (`RT_GM_VERIFY=@<the 160> RT_GM_VERIFY_REGS=1`, d_no_input, 20,000 fields): the TextWriterBase<wchar_t> ctor / dtor 13,209 / 54,445 calls, 0 different; 19 lines for the others, all explained:
- fn_8022A590 / fn_8022A620 (DvdLockedFileStream ctors - constructors, excluded by the rules): r5 0x9032 vs 0x1032, the MSR that OSRestoreInterrupts leaves (EE differs in the second run).
- fn_8022A750 (DvdLockedFileStream::Read): r5 the same MSR word, once r3: the second run finds the stream's mutex taken by the first (OSTryLockMutex) and takes the other path - a state change.
- fn_8022B230 (LockedCache enable): 0 polls vs 1,534 - a poll count (its wait loop).

**Self-test** (`RT_GM_SELFTEST=utmath`, run once from fn_8022A750): 65 pure functions x 300 rounds over random arguments and a scratch object, 0 different.

**Checks:** `tools/gm_check_frames.py` and `tools/check_jumptables.py` report nothing.

## CHANGELOG entry draft

- **Stage 6, lib-ut-math: nw4r ut and math** (runtime/gm_nw4r_ut_math.c, 160 functions): the rest of ut (0x80228DD0-0x802331A0: the character stream readers, TagProcessorBase<char / wchar_t>, the file streams - DVD, locked DVD, NAND -, LockedCache, the fonts, CharWriter, TextWriterBase<char / wchar_t> with the printf variants) and math (0x80237A60-0x80239E30: FExp / FLog, the geometry tests) as register-exact natives; db between them skipped (STOCK.md stage 7). The printf variants' dynamic stack buffers (alloca) and two late frames handled. Strict A/B identical (lib-ut-math-2), self-test 65 x 300, register verify only second-run artifacts. HANDOFF_lib-ut-math.md.

## docs/DECOMP.md table row

| lib-ut-math | nw4r ut 0x80228DD0-0x802331A0, math 0x80237A60-0x80239E30 | gm_nw4r_ut_math.c | 160 (+116 older in gm_nw4r_g3d.c / gm_nw4r_ut.c) | strict A/B lib-ut-math-2; reach 6 / 160; self-test 65 |

## Open items

- **nw4r db** (103 functions) is not done, per STOCK.md's plan.
- **Reach:** 154 of the 160 are reached by no input; a directed hook would need code that prints with a TextWriter or uses the NAND stream, which the game itself does not do.
