# HANDOFF: stage 6, lib-g3d (nw4r g3d, the 3D library)

Branch `stage6/lib-g3d`, from main_working a5dfcd8.

**STATUS:** done. Strict A/B on the user's PC (job stage6-lib-g3d-1216-073324): identical on all five runs.

## Extents

The row's range, confirmed: **0x80239930-0x80260950** (738 functions). It starts after nw4r math's
geometry (IntersectionAABB at 0x80239710 and the AABB / frustum test at 0x80239780 are math's)
with g3d's common resource helpers (0x80239930: the ResName compare; 0x80239980 ...: the BP / XF
display-list writers) and ends after the unit of G3dInit / ScnProc and the GX light / fog wrappers
(its static init 0x80260860 and array destructor 0x802608D0); nw4r snd begins at 0x80260950 (the
AxManager unit: AXFXGetHooks, AxVoice_SetADPCM). 468 of the 738 were already native (gm_nw4r_g3d.c
and the port's hooks in rt_aspect.c); the other **270** (all "recompiled only") are in the new
**runtime/gm_nw4r_g3d_core.c**.

| first function | class (by the last named function at or before it) | functions |
|---|---|---|
| 802399B0 | the resources' common helpers (display-list writers) | 1 |
| 80239EA0 | ResFile | 1 |
| 8023B700 | ResMdl | 6 |
| 8023CB60 | ResMatTevColor (and the ResMat / ResTev pieces after it) | 20 |
| 8023D170 | ResMatMisc | 2 |
| 802418F0 | ResAnmChr | 3 |
| 80242A40 | BindAnmScn's unit | 4 |
| 80242E20 | AnmObjVisRes | 19 |
| 802440B0 | AnmObjMatClrRes | 23 |
| 80245890 | AnmObjTexPatRes | 23 |
| 80246E90 | AnmObjTexSrtRes | 27 |
| 80248D20 | AnmObjChrRes | 14 |
| 80249BA0 | G3dObj | 2 |
| 80249D30 | AnmObj (and the indirect-matrix writer 0x80249DD0) | 13 |
| 8024D750 | G3DState | 18 |
| 80253E20 | Camera (SetViewportJitter ...; the draw / calc helpers after it) | 39 |
| 80257620 | ScnObj | 17 |
| 802594E0 | ScnRoot | 10 |
| 8025A380 | ScnMdlSimple | 9 |
| 8025C5B0 | ScnMdl::CopiedMatAccess | 2 |
| 8025EB00 | ScnMdl / G3dInit's unit | 5 |
| 8025F230 | ScnProc's unit, the light / fog wrappers (GXInitLight*, GXSetFog by their calls) | 12 |

The class column is by address (nw4r is linked file by file, but only ~70 g3d functions have
symbol names; NSMBW-Decomp has no g3d source or slices), so an unnamed function's class is not
proven. Names: the symbol map's (ScnMdlSimple::Construct, Camera::SetViewportJitter), the rest
`g3d_<5 hex>` with what they call.

Converted by script (lib-egg's converter: prologues folded into I2_FN / GM_FN, branches structured;
no PowerPC-branch gotos, one skip flag), one function by hand: **0x80249DD0** (the indirect texture
matrix written into the GX FIFO, GXSetIndTexMtx's math inlined: its frame is made after its first
loads, which the converter refuses; helpers g3d_ind_any_ge / all_lt / scale keep CR0 as the
original leaves it).

**Functions moved:** none (all 270 were recompiled only; no transliteration file had g3d code).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): lib-g3d ...", 270 names.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_nw4r_g3d_core.
- tools/gm_prologues.py: no change (RANGES already covers 0x80228000-0x802DC000); runtime/gm_prologue.c regenerated (287 prologues added).
- Wire step: plain-symbol calls to the 270 switched to their `hle_` entries: gm_da_wm_actors_a.c, gm_da_wm_actors_c.c, gm_en_09.c, gm_en_10.c, gm_en_15.c, gm_en_17.c, gm_obj_04.c, gm_obj_09.c, gm_obj_12.c, gm_obj_15.c, gm_obj_16.c, gm_scenes_b.c (fn_80241A00, fn_8023D170, fn_8023DC10, SetViewportJitter ...; 22 call sites). Mechanical: redo with the same regex rather than hand-merge on a conflict.
- No older GM_HLE definitions of these names existed.

## Verification

My session: orig/ + disc from the user's folder, the common environment, a fresh nand/ per run,
build_linux_clang flags (zig cc).

**Strict A/B in my session** (native vs `RT_GM_VERIFY=orig:<all 270>`):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (200 s) | 10,421 | 0 |
| roy (r_castle_roy, RT_WARP=1,23,1,1, RT_TEST_POS, stop 12,000) | 12,000 | 0 |
| f1 (x_mixed, 6-6 with fire, RT_WARP=5,5,0,0, stop 9,000) | 9,000 | 0 |

(A first quicksave pair run three at once on 4 cores had one isolated field, 5,368, with the next
field agreeing again - the known hash noise under load; the rerun was identical.)

**Strict A/B on the user's PC** (job stage6-lib-g3d-1216-073324, `--runs qs,goal,d,roy,tower`, every stage-6 native against the PowerPC code):

```
A/B job stage6-lib-g3d-1216-073324 - IDENTICAL
stage6/lib-g3d at 0d181c88a5cf, windows, 48.2 min
  qs       native  32000 fields | vs PowerPC (22296 natives): 32000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (22296 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (22296 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (22296 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (22296 natives): 9000 fields, 0 differ
```
(c604ec4, the tip, changes only this file.)

**Reach** (`RT_GM_VERIFY=count:<all 270>`; qs, goal, d, roy, tower, 08-04 dark RT_WARP=7,3,0,0, 03-20 dark 2,19,0,0, 05-21 ghost house 4,20,0,0, 6-6 fire): **16 of 270**:
fn_80250710 (every input, the locked-cache / DMA copy: 13,000-128,000 calls), fn_8025AB10 (132,424, d), fn_80252020 (43,410, d), fn_80241A00, fn_8023CD90, fn_80256610, fn_80256F90, fn_8025C370, ScnMdlSimple::Construct, fn_80258680, fn_80252FB0 / fn_80253570 (once per course start, roy and f1), fn_80239EA0, fn_8023EAE0 / EB00 / EBF0. The earlier bulk conversion (gm_nw4r_g3d.c, 2026-11-13) took every convertible g3d function the A/B inputs reached, so this row is mostly what no input reaches: the animation kinds and scene-object features NSMBW doesn't use in these courses (Vis / MatClr / TexPat / TexSrt animation objects, ScnMdl's copied materials, the camera's other projections, lights / fog setters). The self-tests below cover 99 of the leaves; the rest is checked only by being converted by the same script as the verified ones.

**Register verify** (`RT_GM_VERIFY=@<13 reached: all of the above but fn_80250710 (it waits on the locked-cache DMA and yields), ScnMdlSimple::Construct and fn_80258680 (construction / registration)> RT_GM_VERIFY_REGS=1`; d, roy, f1): 10 of 13 never different. The three "second run" artifacts:
- fn_80252FB0 / fn_80253570 (1 call each, r3 0 vs 0x11 / a byte in the array): an in-place sort (quicksort and its insertion-sort helper, 12-byte elements in .bss): the first run sorts the array, so the second sees it sorted and returns another swap count. The strict A/B over the same inputs is identical.
- fn_8025AB10 (43,420 of 132,424 on d): r5 0x9032 vs 0x1032 (and poll counts): r5 is a word read from the object after the first run set its 0x8000 flag bit; and fn_80252020 (2,041 of 86,820): poll counts only.

**Self-test** (`RT_GM_SELFTEST=g3dcore`, from fn_80250710, reached at boot): 99 leaves x 300 rounds, 0 different.

**Checks:** `python3 tools/gm_check_frames.py` and `python3 tools/check_jumptables.py` report nothing.

## CHANGELOG entry draft

- **Stage 6: nw4r g3d's remaining functions native (lib-g3d).** The 270 functions of g3d
  (0x80239930-0x80260950) that were still recompiled only are register-exact natives in
  gm_nw4r_g3d_core.c: the resource lookups and display-list writers, the animation objects (Vis,
  MatClr, TexPat, TexSrt, Chr), G3DState, the camera, the scene objects (ScnObj, ScnRoot,
  ScnMdlSimple, ScnMdl) and ScnProc's unit with the light / fog wrappers; with the older natives the
  whole of g3d's 738 functions is native. Strict A/B identical (quick save, Roy, 6-6); 16 of the 270
  reached by the inputs, 99 leaves self-tested.

## docs/DECOMP.md row

| nw4r g3d, the rest (lib-g3d): resources, animation objects, G3DState, camera, scene objects, ScnProc / lights / fog - 0x80239930-0x80260950 | `gm_nw4r_g3d_core.c` | 270 | 2026-12-16 (strict A/B; 16 reached, 99 self-tested, register verify) |

## Open items

- 254 of the 270 are reached by no input; a directed test would need a model using the unused animation kinds (TexSrt / TexPat / Vis / MatClr on a ScnMdl) - probably a test scene, not a game input.
- Class names by address: the ~70 named g3d symbols are the only anchors; a pass with vtables (the TYPE_NAME strings at 0x802F85xx-0x802F9018 name 12 classes) could firm them up.
