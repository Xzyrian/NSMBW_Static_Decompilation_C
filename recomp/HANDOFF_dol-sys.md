# HANDOFF: stage 6, dol-sys (the main program's systems)

Branch `stage6/dol-sys`, from main_working 3ea28fb, with main_working 90ea254 merged in (564fdda).

**STATUS: paused at the user's request (2026-12-15) before the delivery steps.** Done: the
conversion, the build, the frame / jump-table checks and the strict A/B on all four inputs (on the
pre-merge build). Not done yet: the register verify (re-run with the corrected list below), the
self-test run, the count (reach) run, the rebuild + strict A/B on the merged tree, and the push.
Committed locally only; nothing pushed.

## Extents

All in the new **runtime/gm_d_sys.c**: 412 functions (the 411 recompiled-only functions of the
row's ranges, plus dGameKey_c::read, native under rt_menu.c's hook). Per unit (the file's header
has the same table):

| extent | what | functions |
|---|---|---|
| 0x800B03E0-0x800B14E0 | dFader_c, the fader's StateID helpers, dFontMng_c | 25 |
| 0x800B58C0-0x800B80E0 | dGameKey_c / dGameKeyCore_c, dGraph_c | 74 |
| 0x800B80E0-0x800B8440 | the unit after dGraph_c (by use) | 7 |
| 0x800C8950-0x800CA060 | LytBase_c's unit (rest), the unit of main() | 6 |
| 0x800CD1A0-0x800CD710 | dMaskMng | 19 |
| 0x800CD710-0x800CDA70 | dMdActor | 14 |
| 0x800CDA70-0x800CDEC0 | dMessage_c (rest) | 2 |
| 0x800CDEC0-0x800CE800 | the save block (rest), the unit after it | 3 |
| 0x800CE800-0x800CEC10 | the sound helpers (OneofManySoundPlayers, by use) | 10 |
| 0x800D0610-0x800D0910 | dPad (beginPad_BR / endPad_BR) | 3 |
| 0x800D9760-0x800DD770 | dRc_c, the ride colliders, dRemoconMng_c (+ dConnect_c / dExtension_c) | 128 |
| 0x800DE940-0x800DF860 | dRes_c / dResMng_c (rest), the unit after the loader | 4 |
| 0x800DF860-0x800E19B0 | dSaveMng_c (rest), dsChrLib | 14 |
| 0x800E45F0-0x800E5400 | dSys_c (rest), the unit after it | 21 |
| 0x800E5400-0x800E77C0 | TagProcessor_c | 46 |
| 0x800E77C0-0x800E8130 | the float helpers before the frame counter (by use) | 30 |
| 0x800E8130-0x800E8300 | Util::FrameCounter_c | 6 |

Functions already native elsewhere in these ranges (gm_save_mng.c, gm_nand.c, gm_d_lytbase.c,
gm_d_message.c, gm_d_res.c, gm_state_ids.c ...) stay where they are.

How it was made: converted by tools/gm_conv.py's step (two functions with `addic. rN, r1, k`
patched first; main() converted raw), statements put in the natives' macros and addresses named
by a second script, then restructured by a third (if / else, for (;;), break / continue /
return, && / || where the PowerPC tests two conditions in a row; no gotos). Every function's
flow graph after restructuring was checked against the PowerPC one by a bisimulation check
(same statements and conditions in the same order on every path, back-edge polls included;
mutation-tested). Names: config/symbols.txt where it has them, else `sys_<5 hex>` statics with
a "calls ...; uses ..." comment; addresses as #defines (symbol names or D_<addr>), float
constants as F_ / D_.

## Functions moved / removed elsewhere

13 functions had older "written but off" natives (plain GM_HLE, not listed) that now duplicate
the listed ones here; those definitions were deleted (pure deletions):
- gm_d_res.c: 4 GM_HLE lines (0x800DE970, 0x800DEF70, 0x800DF3A0, 0x800DF6E0) and the now-unused statics rs_dtor, in_dtor, rm_dtor
- gm_d_lytbuild.c: 1 GM_HLE line (0x800C91F0; elem_dtor kept, still used)
- gm_d_message.c: 2 GM_HLE lines (0x800CDAB0, 0x800CE740) and ms_dtor, mr_dtor
- gm_d_util.c: all 6 (Util::FrameCounter_c, 0x800E8130-0x800E81E0) - the file is now an empty stub with a comment pointing here, kept so the build lists need no change (the coordinator may remove it and its two build-list entries)

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "# track B (stage 6): dol-sys ...", 411 names.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_d_sys.
- tools/gm_prologues.py RANGES: the 8 ranges ("stage 6 dol-sys"); runtime/gm_prologue.c regenerated.
- runtime/rt_menu.c: its dGameKey_c::read hook calls `gm_sys_gamekey_read` (gm_d_sys.c: starts the self-test, then the native read, verified like the others) instead of orig_read__10dGameKey_cFv; one prototype added.
- Callers switched to `hle_` entries (symbol-only edits, checked mechanically: every changed line differs only in the callee's name): 58 gm_*.c files (the boss, en, obj, da_wm, wm, menu and scene files, gm_d_acpy, gm_d_player, gm_info, gm_pl_base, gm_sc_stage, gm_file_select) - e.g. `fn_800E8130` -> `hle_fn_800E8130`, `setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0` -> `hle_setFader__8dFader_cFQ28dFader_c12fader_type_e`.

## Verification (so far)

Pre-merge build (3ea28fb + this work), the user's orig/ + disc, the common environment, a fresh
nand/ per run, at most four runs in parallel.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:@<all 412>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave | 29,351 | 0 |
| s_stock_1-1 | 28,008 | 0 |
| the goal recipe (s_stock_1-1 to 88 s + jumps, RT_TEST_POS=5500,4600,-480) | 23,323 | 0 |
| d_no_input | 33,965 | 0 |

`python3 tools/gm_check_frames.py`: clean. `python3 tools/check_jumptables.py`: 0 cases running into default.

**Register verify** (first attempt, s_stock_quicksave, 335-function list): the run hung at boot -
the list held the start-up chain (fn_800C9F60 -> 800C9F10 -> 800E48D0, dSys_c's create, which
inits audio / DSP: run twice it waits forever). Before the hang, 22 functions verified, 0
different except second-run artifacts:
- fn_800CD6C0: r3 - a one-time init guarded by a flag (0x80429FA4) the first run already set
- fn_800E51A0: CR0 (EQ instead of LT) - it moves the MEM1 arena's low end; the first run already moved it
- fn_800DC570 (4 calls): r4 - dRemoconMng_c::dConnect_c's constructor (builds a dStateMgr_c): should not have been in the list
Corrected list (323 functions): the 335 minus fn_800C9F10, 800C9F40, 800C9F60, 800CD6C0,
800DC570, 800E51A0, 800E52D0, 800E5330 (start-up / one-time), 800CD1A0, 800CD710 (create /
constructor), 800B66F0, 800B6790 (register colliders in a list). To run next:
`RT_GM_VERIFY=@<list> RT_GM_VERIFY_REGS=1 RT_GM_SELFTEST=dolsys` on s_stock_quicksave and
d_no_input.

**Self-test** `RT_GM_SELFTEST=dolsys` (105 leaf functions x 300 rounds, scratch 0x2000 bytes at
0x80380000 + the low 128 KB compared and restored; started from dGameKey_c::read): not run yet.

## To finish

1. Build the merged tree (`BUILD_TMP=... sh build_linux_clang.sh`; no tools/gen.sh needed - the merge touched only rt_* files and tools/ab_local).
2. Strict A/B again on the merged build (the four inputs above) - or, once ASSIGNMENTS.md says "A/B runner: ON", submit to the user's PC.
3. Register verify with the corrected list + self-test; count run (`RT_GM_VERIFY=count:@<all 412>`) for the reach numbers.
4. Fill in the numbers here, push `stage6/dol-sys`.

## CHANGELOG entry (draft)

### Stage 6: the main program's systems (dol-sys, `gm_d_sys.c`)
dFader_c / dFontMng_c, dGameKey_c / dGraph_c, the rest of LytBase_c's unit and main(), dMaskMng,
dMdActor, the rest of dMessage_c and the save block, dPad, dRc_c and the ride colliders,
dRemoconMng_c (the Wii Remotes' connection and extensions), the rest of dRes_c / dResMng_c and
dSaveMng_c, dSys_c, TagProcessor_c and Util::FrameCounter_c are native: 412 functions in
gm_d_sys.c, structured (no gotos, each flow graph checked against the PowerPC one), named from
the symbol map, register-exact. The 13 older written-but-off natives of the same functions
(gm_d_res.c, gm_d_lytbuild.c, gm_d_message.c, gm_d_util.c) removed; 58 files call the hle_
entries. Strict A/B identical on quicksave / 1-1 / goal / no input.

## DECOMP.md row (draft)

| dol-sys | gm_d_sys.c: dFader_c, dFontMng_c, dGameKey_c, dGraph_c, dMaskMng, dMdActor, dPad, dRc_c, dRemoconMng_c, dSys_c, TagProcessor_c, FrameCounter_c and the rest of LytBase_c / dMessage_c / save block / dRes_c / dSaveMng_c (412 functions, 8 DOL ranges 0x800B03E0-0x800E8300) | strict A/B identical (4 inputs); register verify / self-test pending |

## Open items

1. The steps under "To finish".
2. Most functions are named by address (sys_<addr>); field offsets stay numbers.
3. gm_d_util.c is an empty stub now (see above).
4. gm_check_consts lists the r13 / r2 SDA offsets (136) - the same class of false positive as gm_d_bg.c.
