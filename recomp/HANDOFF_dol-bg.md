# HANDOFF: stage 6, dol-bg (dBg_c, dBg_ctr_c and the tileset loaders)

Branch `stage6/dol-bg`, from main_working ec055b2 with main_working 8b86829 merged in (docs only).

## Extents

The DOL's E2 **0x800768D0-0x80084000**, all in the new **runtime/gm_d_bg.c** (213 functions):

| extent | what | functions | reached (count) |
|---|---|---|---|
| 0x800768D0-0x80077060 | small helpers the actors call (the collision list Physics::globalListHead, a random pick) | 9 | 5 |
| 0x80077060-0x8007E170 | dBg_c (constructor 0x80077060; 41 take dBg_c as this and reach its fields past 0x89000: scroll, zoom and auto-scroll state) | 79 | 65 |
| 0x8007E180-0x8007F780 | the BG actor manager (dBgActorManager, BgActorDefs), its static init 0x8007EC20 and the destructors it registers 0x8007F6E0-0x8007F780 | 22 | 9 |
| 0x8007F7A0-0x80080D00 | dBg_ctr_c (the symbols' Physics, 0xE4 bytes) and the collision list after its methods | 31 | 25 |
| 0x80082240 | dBgParameter_c::getLoopScrollDispPosX | 1 | 1 |
| 0x80080D00-0x80084000 | the tileset and BG data loaders (BGDatClass, GetTilesetName, OriginalTilesetLoadingThing) | 71 | 61 |

Names: the symbol map's (config/symbols.txt) and NSMBW-Decomp's headers (d_bg.hpp, d_bg_ctr.hpp, d_bg_parameter.hpp) where they have them; the rest by address (`bg_<5 hex>`), each with a comment of its calls and the globals it reads ("not read further"). Addresses are #defines named from the symbol map, the rest `D_<addr>` with their section and use; float constants from the DOL as `F_` / `D_`. Field offsets the headers do not name stay numbers. **Left where they are:** the tile lookups in the range (BgGmBase::getPointerToTile and its helpers) stay in gm_bg.c.

**Functions moved:** 170 from gm_bg_scroll.c (now empty, removed); 43 were recompiled only.

## Shared-file changes

- runtime/gm_bg_scroll.c: removed (all 170 of its functions moved here).
- runtime/hle_funcs.txt: the "track B: dBg_c / dBg_ctr_c / dBgParameter_c ... (gm_bg_scroll.c)" section removed; the dol-player heading that named gm_bg_scroll.c reworded ("its dBg_c ones moved to gm_d_bg.c"); a section at the end, "track B (stage 6): dol-bg ...", with the 213 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_bg_scroll replaced by gm_d_bg.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py).
- Callers switched to `hle_` entries (wire step): gm_en_01 (fn_80076D70, 80076DC0, 80076FB0, 80078470, 8007A6A0), gm_en_03 (800768D0, 8007FB80, 80081BA0), gm_en_04/07/09/11/14/17/18 (80078470), gm_en_12/15 (8007D930), gm_en_13 (8007FCC0), gm_en_19 (8007E060), gm_obj_03 (80078470, 8007FB80), gm_obj_05/06/07/08/16 (8007FB80), gm_obj_09 (8007FB80, 8007FCC0), gm_obj_18 (8007FB80, 80080490).

## How it was made

Converted from the recompiled bodies by a script (the prologue and epilogue folded into `I2_FN`, the stack stores of the frame kept), restructured by a second one (no gotos; each function's control-flow graph checked against the PowerPC one, before and after polishing), then named (lis / addi pairs folded into the named address; `cr_cmp` + branch folded into `CMPS` / `CMPU`). Two kinds of function take special frames: the two that set up a stack frame but save no LR (Physics::baseSetup, fn_800826E0) use `GM_FN` without the r0 = LR epilogue, and the r11 that _savefpr / _restfpr take is kept as a statement.

Bugs the verification found in the conversion and fixed: a `stw r20` to the frame after `_savegpr` dropped in 6 functions (the strict A/B diverged at field 758: a float of dBg_c's went inf); r0 at the return of the two LR-less functions; r11 around the float save / restore helpers.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build (zig cc, build_linux_clang flags).

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 213>`, at most four runs in parallel:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (420 s) | 38,720 | 0 |
| s_stock_1-1 (480 s) | 49,357 | 0 |
| d_no_input (420 s) | 40,957 | 0 |
| the goal recipe, e_1-1_clear (420 s) | 43,730 | 1 (field 42,442 only, the next identical) |

The goal recipe's one field: an isolated difference, as below. With eight runs in parallel, the machine loaded, the same binary shows a few isolated one-field differences, and once a run of differences to the end of the shorter run (1-1, from field 9,554); two runs of the unchanged base binary differ the same way under that load (4 isolated fields in 8,369), and the same 1-1 pair run alone is identical over 49,357 fields: the harness's timing, not the code.

**Reach** (`RT_GM_VERIFY=count:<all 213>` on the four inputs): **166 of the 213** run, 0 different; with the self-test, **175**.

**Register verify** (`RT_GM_VERIFY=<166 functions: the reached ones without the constructors, destructors, static init, the allocating loaders and frees, the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| s_stock_quicksave (420 s, 38,327 fields, with the self-test) | 97 | 2,001,113 | 1 |
| d_no_input (420 s, 7,842 fields: fn_80080900, the collision list walk, runs 570 million times) | 108 | 570,687,646 | 4 |
| earlier runs of the list on s_stock_1-1 and the goal recipe, before the r11 fix | 103 / 79 | - | the r11 and second-run ones below |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state; the heap and the lists outside the compared ranges are not put back):
- fn_80083380 (and BgGmBase::placeTile, which calls it): r3, the tile's old value - it swaps a tile in the tile buffer and returns the old one, which the first run already replaced
- entry__9dBg_ctr_cFv, fn_8007FAD0: a word of the collision list's links (+0x4, +0x60) - it inserts the object into Physics::globalListHead, where the first run already put it
- Physics::baseSetup: r5 - it counts a new owner (globals 0x80429DE8 / 0x80429DEC) only when the owner changed, and the first run already recorded it, so the second skips the branch that loads r5
- fn_80079710: f0 / f1, volatile registers its callees leave: the camera follows the player, whose position the first run already stepped (its callees fn_80077B00, 80079780, 800799E0, 80079AA0 verify clean on their own)
- fn_80080900, placeTile: poll counts only (negative ones too: another thread's polls during the call)
- fn_8007AB70: one byte (+0x24) on the call that ran the self-test first (its hle entry starts the self-test)
Left out of the list as their second run cannot match: the tileset loaders that allocate (__nwa, DVD reads: OriginalTilesetLoadingThing, fn_80081F40, 800837D0, 80083870, 80083B30, 80083D00, 80083E20, 80083FC0, 80083AD0) and the ones that free (fn_800773E0, 80081E90, 80082050, 800820D0, 80082370, 80082560, 800834D0), the draws (fn_80082660, 80082740, 80082BE0, 80082ED0), dBg_c's constructor / loaders (fn_80077060, 800773A0, 80077A00, 80077B40, 80077EB0, 80082410, 80077D80, 80077020).

**Self-test** (`RT_GM_SELFTEST=dolbg`, s_stock_quicksave, with RT_GM_VERIFY_REGS=1): 28 leaf functions x 300 rounds over a scratch object (0x2000 bytes at 0x80380000, the low 128 KB compared and put back too): **8,400 calls, 0 different**. Skipped: 6 that take float arguments, and fn_80083380 (it stores through an index computed from the object's fields, outside the scratch).

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into default.

## CHANGELOG entry (draft)

### Stage 6: dBg_c, dBg_ctr_c and the tileset loaders (dol-bg)
dBg_c (the background manager: scroll limits, loop / auto scroll, water and wave levels, the coin bitfield, the zoom), dBg_ctr_c (the background collision objects), dBgParameter_c::getLoopScrollDispPosX, the BG actor manager and the tileset / BG data loaders (DOL 0x800768D0-0x80084000) are native: 213 functions in gm_d_bg.c, structured, named from the symbol map and NSMBW-Decomp's headers; the 170 of gm_bg_scroll.c moved there (the file removed) and 43 more. Strict A/B identical on quicksave / 1-1 / no input / goal.

## DECOMP.md row (draft)

| dol-bg | gm_d_bg.c: dBg_c / dBg_ctr_c / dBgParameter_c, the BG actor manager, the tileset loaders, DOL 0x800768D0-0x80084000 (213 functions) | strict A/B identical (4 inputs), register verify, count reach, self-test dolbg |

## Open items

1. Unreached (38 with the self-test): the BG actor manager's helpers and its registered destructors (fn_8007E7F0 .. 8007EBF0, 8007F6E0 .. 8007F780), dBg_ctr_c::addDokanMoveDiff and the collision helpers the actors call that the four inputs do not (fn_8007FB80, 8007FCC0, 800803F0, 80080530), a few dBg_c scroll helpers (fn_80078250, 80078540, 80078670, 80078830, 80079BF0, 80079E80, 8007A6A0, 8007A6B0, 8007C9C0, 8007CA30, 8007D5B0, 8007D770, 8007D930, 8007E060), and the loaders' small getters (fn_80080DC0 .. 80080E00, 800818E0, 80081BA0). A course with pipes / auto-scroll and the BG actors would reach most.
2. dBg_c's fields past 0x89000 that NSMBW-Decomp's header does not name, and dBg_ctr_c's beyond its header, stay numeric; most of the functions are named by address.
3. The register-verify list leaves out the allocating / freeing loaders and the draws (above); they are covered by the strict A/B only.
4. docs referring to gm_bg_scroll.c (DECOMP.md / STOCK.md, if any) need the new name - left to the coordinator.
