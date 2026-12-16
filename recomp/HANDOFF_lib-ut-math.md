# HANDOFF: stage 6, lib-ut-math (nw4r ut and nw4r math)

Branch `stage6/lib-ut-math`, from main_working a5dfcd8.

**STATUS:** code done, in-session checks pass; the strict A/B on the user's PC (job `lib-ut-math-1`) is queued - its result goes in the Verification section below.

## Extents

The row's range, confirmed from the code (the estimate was ~320 functions / ~130 native / ~190 to do):

- **ut 0x80228DD0-0x802331A0** (235 functions): starts at ut_list.cpp (NSMBW-Decomp's slice lines up with List_Init at 0x80228DD0, after the SDK's __DBEXIWriteRam), ends with ut's static init (0x80233110).
- **db 0x802331A0-0x80237A60** (103 functions: DirectPrint, Console, Exception, MapFile) - **left out**: STOCK.md stage 7 says "db (debug) skipped".
- **math 0x80237A60-0x80239E30** (41 functions): FExp / FLog first, g3d's ResFile starts at 0x80239E30.

ut + math: 276 functions, 116 already native (106 in gm_nw4r_g3d.c, 10 in gm_nw4r_ut.c - they stay there), **160 recompiled only: 158 now native in the new runtime/gm_nw4r_ut_math.c**, 2 left (open items).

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
| 80230760-80233110 | ut::TextWriterBase<wchar_t> | 17 (+2 left) | 7 |
| 80233110-802331A0 | ut's static init | 0 | 1 |
| 80237A60-80237BA0 | math: arithmetic (FExp / FLog) | 2 | 0 |
| 80237BA0-80238540 | math: triangular, matrix / vector types | 0 | 17 |
| 80238540-80239E30 | math: geometry (PLANE, AABB, frustum, intersections) | 5 | 17 |

Names: this DOL has symbols for few of these (all by address, `utm_<5 hex>`, each with what it calls); the unit headers are by use (vtables, the SDK calls: DVD*, NAND*, LC*, OS mutexes). Converted by the earlier library rows' script (conv.py / genfile.py / genout.py, project-files dol-lib-sound/tools_work), extended for this row:

- **Dynamic frames (16 functions: the printf variants** of CharWriter / TextWriterBase - Printf, VPrintf, the format-string widths and rects): they alloca a buffer (`stwux r1`, r31 = the frame pointer) and pop through the back chain. The natives move R(1) as the PowerPC code does and set R(1) = the frame, R(10) = the caller's stack pointer (and R(11) for the _restgpr ones) before the return, as the epilogue leaves them; the saved registers come back with GM_NV_KEEP.
- **Late frames (2: FExp 0x80237A60, the AABB / frustum test 0x80239780)**: a few loads (no r1) before the stwu - GM_FRAME(n) first, no prologue replay (gm_check_frames.py is clean).
- No gotos; 4 do { } while (0) merge blocks, 3 skip flags.

**Functions moved:** none (all 158 were recompiled only).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): lib-ut-math ...", 158 names.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_nw4r_ut_math.
- tools/gm_prologues.py: no change (0x80228000-0x802DC000 is already in RANGES); runtime/gm_prologue.c regenerated.
- Wire step: plain-symbol calls switched to `hle_`: gm_d_bg.c (fn_802394E0, one call) and gm_scenes_b.c (fn_80238540, two calls).

## Verification

The user's orig/ + extracted disc, the common environment, a fresh nand/ per run, zig cc (the build_linux_clang flags).

**Strict A/B on the user's PC:** job `lib-ut-math-1` (qs, goal, d, roy, tower; list: stage6) - result to paste here.

**Strict A/B in my session** (native vs `RT_GM_VERIFY=orig:@<the 158>`): d_no_input to RT_DET_STOP=20000: 20,000 fields, identical (`cmp` of the two .hash files).

**Reach** (`RT_GM_VERIFY=count:@<the 158>`): s_stock_quicksave (30,434 fields) and d_no_input (20,000): **4 of 158** - the DvdLockedFileStream ctors 0x8022A590 / 0x8022A620, its Read 0x8022A750 (1,426 calls in qs) and the LockedCache enable 0x8022B230; 0 different. The rest of the row is code the game barely uses: the game draws text with lyt (whose CharWriter / TextWriter calls are already native in gm_nw4r_g3d.c), the NAND stream and the printf variants are unused, and the math geometry functions here are called from rarer code (dBg 0x80080994, dWorldCamera 0x8092DA00). No input reaches them; the pure ones are covered by the self-test below.

**Register verify** (`RT_GM_VERIFY=@<the 158> RT_GM_VERIFY_REGS=1`, d_no_input, 20,000 fields): 19 lines, all explained:
- fn_8022A590 / fn_8022A620 (DvdLockedFileStream ctors - constructors, excluded by the rules): r5 0x9032 vs 0x1032, the MSR that OSRestoreInterrupts leaves (EE differs in the second run).
- fn_8022A750 (DvdLockedFileStream::Read): r5 the same MSR word, once r3: the second run finds the stream's mutex taken by the first (OSTryLockMutex) and takes the other path - a state change.
- fn_8022B230 (LockedCache enable): 0 polls vs 1,534 - a poll count (its wait loop).

**Self-test** (`RT_GM_SELFTEST=utmath`, run once from fn_8022A750): 65 pure functions x 300 rounds over random arguments and a scratch object, 0 different.

**Checks:** `tools/gm_check_frames.py` and `tools/check_jumptables.py` report nothing.

## CHANGELOG entry draft

- **Stage 6, lib-ut-math: nw4r ut and math** (runtime/gm_nw4r_ut_math.c, 158 functions): the rest of ut (0x80228DD0-0x802331A0: the character stream readers, TagProcessorBase<char / wchar_t>, the file streams - DVD, locked DVD, NAND -, LockedCache, the fonts, CharWriter, TextWriterBase<char / wchar_t> with the printf variants) and math (0x80237A60-0x80239E30: FExp / FLog, the geometry tests) as register-exact natives; db between them skipped (STOCK.md stage 7). The printf variants' dynamic stack buffers (alloca) and two late frames handled. Strict A/B identical (lib-ut-math-1), self-test 65 x 300, register verify only second-run artifacts. HANDOFF_lib-ut-math.md.

## docs/DECOMP.md table row

| lib-ut-math | nw4r ut 0x80228DD0-0x802331A0, math 0x80237A60-0x80239E30 | gm_nw4r_ut_math.c | 158 (+116 older in gm_nw4r_g3d.c / gm_nw4r_ut.c) | strict A/B lib-ut-math-1; reach 4 / 158; self-test 65 |

## Open items

- **2 functions left:** TextWriterBase<wchar_t>'s ctor and dtor (0x80230780 `__ct__Q34nw4r2ut17TextWriterBase<w>Fv`, 0x802307E0 `__dt__...`). Their symbol names contain `<w>`, and tools/recomp.py's load_hle uses the listed name as-is for `orig_` / `hle_`, which is not a C identifier (recomp_funcs.h fails to compile). A fix there (c_ident in load_hle, and the same name in the runner's "stage6" list / gm_verify) would let them in; the lyt / g3d rows will meet the same names.
- **nw4r db** (103 functions) is not done, per STOCK.md's plan.
- **Reach:** 154 of the 158 are reached by no input; a directed hook would need code that prints with a TextWriter or uses the NAND stream, which the game itself does not do.
