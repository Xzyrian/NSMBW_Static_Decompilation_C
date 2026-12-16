# HANDOFF: stage 6, dol-sys (the main program's systems)

Branch `stage6/dol-sys`, from main_working 3ea28fb, with main_working 90ea254 merged in (564fdda) and a5dfcd8 (tools/ab_local and CHANGELOG only).

**STATUS:** the conversion, the build, the frame / jump-table checks, the strict A/B in the
session (four inputs, pre-merge build), the register verify, the self-test and the reach count
(merged build), and the strict A/B on the user's PC (five inputs, identical): done.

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

**Strict A/B on the user's PC** (tools/ab_local):

```
A/B job stage6-dol-sys-1215-200846 - IDENTICAL
stage6/dol-sys at bd31c57c7cf1, windows, 34.7 min
  qs       native  32000 fields | vs PowerPC (22437 natives): 32000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (22437 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (22437 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (22437 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (22437 natives): 9000 fields, 0 differ
```

Merged build (main_working 90ea254 merged), the same environment:

**Reach** (`RT_GM_VERIFY=count:@<all 412>` on s_stock_quicksave and the goal recipe, plus the
no-input register run): **200 of the 412** run (181 on quicksave, 183 on the goal recipe), 0
different; **262** with the self-test. The 150 never reached are mostly dGameKeyCore_c's shake /
pointer helpers (0x800B6520-0x800B82D0), dRemoconMng_c's extension states (0x800DBC00-0x800DD180,
no Nunchuk / extension change in the inputs), the ride colliders' constructors / init,
TagProcessor_c's picture / number tags and the float helpers 0x800E77C0-0x800E80D0, the
destructors (0x800B09A0, 0x800C91F0, 0x800CDAB0, 0x800CE740, 0x800DE970 ...).

**Register verify** (`RT_GM_VERIFY=@<323 functions> RT_GM_VERIFY_REGS=1`; the list is the 412
minus constructors / destructors / create / static init / allocators, and minus 12 more found
by a first attempt: fn_800C9F10, 800C9F40, 800C9F60 - the start-up chain into dSys_c's create,
which inits audio / DSP and hangs when run twice; 800CD6C0, 800E51A0, 800E52D0, 800E5330 - one-time
start-up (a flag, the MEM1 arena, the heaps, the function chain); 800DC570, 800CD710 -
constructors; 800CD1A0 - creates an actor; 800B66F0, 800B6790 - add colliders to a list):

| run | functions reached | calls | with differences |
|---|---|---|---|
| s_stock_quicksave (600 s, with the self-test) | 192 | 14,158,114 | 21 |
| d_no_input (600 s; fn_800DD090 / 800DC980 run 2-3 times a frame per remote) | 122 | 822,502,495 | 19 |

Every difference is the second run's (the PowerPC version runs first, then the native on the
state it left; only 4 bytes at the object are put back) or a poll count:
- poll counts only: beginPad_BR, painter__8dGraph_cFv (GX waits), calc__8dFader_cFv (some), fn_800E63A0 (some), fn_800CD520, fn_800E5820, fn_800CD840
- the Wii Remote reads: execute__13dRemoconMng_cFv, endPad_BR (r5 0x9032 for 0x1032: the KPAD status the first read already took), read__10dGameKey_cFv (f2), beginPad_BR (f11), fn_800B5C60 (+0x90, a key's edge byte: 01 / 00 swapped - the previous state the first run already stored)
- dRemoconMng_c::dConnect_c's state machine: fn_800DC980 (CR0), fn_800DD090 (r3) - the state the first run already changed
- the fader: draw__8dFader_cFv (f5), calc__8dFader_cFv (r3: already finished), startFadeIn / startFadeOut (r3 0: already fading) - fields past the 4 bytes put back
- TagProcessor_c's text tags: fn_800E6310 / 800E68B0 (f0, the text writer's cursor), fn_800E63A0 / 800E6680 / 800E5AD0 (r5), fn_800E65E0 (r3), preProcess (r3) - the read pointer and the writer (arguments in r4 / r5, not put back) already advanced
- fn_800CD9C0 (r3: an address from the heap - it allocates), addToList__13BasicColliderFv (the list's links): should not be in the list (allocate / register)
All of these run identically in the strict A/B.

**Self-test** `RT_GM_SELFTEST=dolsys` (s_stock_quicksave, with RT_GM_VERIFY_REGS=1): 102 leaf
functions x 300 rounds over a scratch object (0x2000 bytes at 0x80380000 + the low 128 KB,
compared and put back): **30,600 calls, 0 different** (no self-tested function is in the lists
above). Left out: the three leaves that walk a list (fn_800B0EB0, dRc_c::chkLink, fn_800DFD20) -
the first attempt hung in chkLink: random links make a cycle it never leaves.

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

| dol-sys | gm_d_sys.c: dFader_c, dFontMng_c, dGameKey_c, dGraph_c, dMaskMng, dMdActor, dPad, dRc_c, dRemoconMng_c, dSys_c, TagProcessor_c, FrameCounter_c and the rest of LytBase_c / dMessage_c / save block / dRes_c / dSaveMng_c (412 functions, 8 DOL ranges 0x800B03E0-0x800E8300) | strict A/B identical (4 inputs), register verify, count reach (200 / 262 with the self-test), self-test dolsys |

## Open items

1. Most functions are named by address (sys_<addr>); field offsets stay numbers.
2. gm_d_util.c is an empty stub now (see above).
3. gm_check_consts lists the r13 / r2 SDA offsets (136) - the same class of false positive as gm_d_bg.c.
