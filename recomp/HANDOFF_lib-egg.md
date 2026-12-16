# HANDOFF: stage 6, lib-egg (EGG, the base library)

Branch `stage6/lib-egg`, from main_working a5dfcd8 (still the tip when this was written: nothing to merge).

**STATUS:** done. Strict A/B on the user's PC (job lib-egg-1): identical on all nine runs.

## Extents

E2 **0x802B7380-0x802DC69C** (EGG): 957 functions, 553 already native (gm_nw4r_g3d.c's bulk conversion, gm_egg.c's EGG::ColorFader). Of the 404 left, **402** are now native in the new **runtime/gm_egg_core.c**; two stay recompiled:
- `tanf` (0x802BE4A0): MSL, never decompiled (STOCK.md);
- `EGG::Math<float>::sqrt` (0x802BE470): its symbol has `<f>` in it, so it can't be an `hle_funcs.txt` name (the same reason gm_nw4r_g3d.c left it off).

The range is EGG's objects linked class by class; NSMBW-Decomp's slices reach only eggColorFader.cpp here, and the symbol map names 140 of the range's functions. The sections of gm_egg_core.c are the class of the last named function at or before each block, so an unnamed function's class is by address, not proven:

| extent (first-last function done) | class (by the named functions around it) | functions |
|---|---|---|
| 802B7870-802B78A0 | EGG::Archive | 2 |
| 802B7D00-802B8A40 | EGG::DvdFile (and the file loading after it: DvdRipper / StreamDecomp by address) | 25 |
| 802B8B80 | EGG::Allocator | 1 |
| 802B8C20-802B9170 | EGG::Heap (the destructor, the heap list walks, becomeCurrentHeap) | 4 |
| 802B9210-802B92E0 | operator new / new[] / delete (global and per-heap) | 8 |
| 802B9500-802B9770 | EGG::ExpHeap | 3 |
| 802B99D0-802B9B00 | EGG::FrmHeap | 3 |
| 802B9C60-802B9EB0 | EGG::UnitHeap | 9 |
| 802BA0F0-802BA3B0 | EGG::AssertHeap, EGG::Disposer | 12 |
| 802BA500 | EGG::Thread | 1 |
| 802BA9F0-802BADF0 | EGG::ConfigurationData (run) | 6 |
| 802BB0E0-802BB540 | EGG::ColorFader (setFrame, fadeIn, fadeOut + 1) | 4 |
| 802BB600-802BBA10 | EGG::AsyncDisplay | 4 |
| 802BBF40-802BBFA0 | EGG::Video (getTickPerVRetrace) | 2 |
| 802BC270-802BC350 | EGG::XfbManager | 2 |
| 802BC5D0-802BC920 | EGG::GraphicsFifo | 6 |
| 802BC980-802BD290 | EGG::CoreController (the read, the rumble) | 5 |
| 802BD360-802BE340 | EGG::CoreControllerMgr | 20 |
| 802BE4D0-802BE530 | EGG::Math<float> | 3 |
| 802BE7C0-802BE830 | EGG::Vector2f / Vector3f | 4 |
| 802BE8D0-802BF300 | EGG::LookAtCamera | 14 |
| 802BF440-802C0110 | EGG::ProjectOrtho / the projections | 27 |
| 802C17D0-802C6530 | EGG::DrawGX (and the draw paths after it, by address) | 29 |
| 802C6790-802C6A20 | EGG::FogManager | 5 |
| 802C6D30-802C78B0 | EGG::Frustum | 3 |
| 802C7E30 | m3d (NSMBW's, after InitTexObjWithResTex) | 1 |
| 802C83D0 | EGG::LightManager | 1 |
| 802C9310-802CB7B0 | EGG::LightManager / LightObj (after AssignAnmScnToLightInfo) | 14 |
| 802CC480-802CCE00 | EGG::LightTexture | 8 |
| 802CD9F0-802CDB70 | EGG::LightTextureManager | 4 |
| 802CE6F0-802CF760 | EGG::ModelEx | 4 |
| 802D0AA0-802D1900 | EGG::Screen | 6 |
| 802D37B0-802D71F0 | EGG::TextureBuffer and the classes after it (by address) | 54 |
| 802D74C0 | EGG::Exception | 1 |
| 802D77E0-802D7900 | EGG::MsgRes | 4 |
| 802D7DF0-802DBC90 | EGG::Effect (its setters) and the effect helpers after it | 62 |
| 802DBCA0-802DC620 | EGG::Effect's recursive emitter setters (the ERecursive helpers its setters call) | 41 |
| | **total** | **402** |

Names: the symbol map's where it has them (42 of the 402), the rest `egg_<5 hex>` with what each calls in its comment. Data addresses are #defines (symbol-map names, vtables by their functions' class, strings by their text, `D_<address>` with the section otherwise; floats `F_<value>`, the int / uint -> double magics `D_I2F_SIGNED_*` / `D_I2F_UNSIGNED_*`).

Converted by script (dol-lib's conv.py / genfile.py, with a row for EGG), branches structured: no gotos, 53 `GM_LOOP()`s, no jump tables in the range. Two functions use a skip flag (fn_802C4700: a break out of two constructs; fn_802B9080's flag was removed by hand - the inner loop's exits both go to the outer loop's next pass). **fn_802CAD00 written by hand**: the converter refuses it because it uses r11 as a temporary between `_savegpr_26` and the epilogue (a field-by-field copy of a 0x6A-byte record into a 0x50-byte one; `R(11) = R(1) + 32` set where the original sets it).

**Functions moved:** EGG::ColorFader's setFrame (fn_802BB0E0), fadeIn (fn_802BB150) and fadeOut (fn_802BB180) were plain `GM_HLE`s in gm_egg.c, written but never listed in hle_funcs.txt (DECOMP.md: "+3 written, off"). They are register-exact natives in gm_egg_core.c now; gm_egg.c lost the three definitions and their helper `cf_fade` (pure deletions plus a one-line pointer comment).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): lib-egg ...", 402 names.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_egg_core.
- tools/gm_prologues.py RANGES: (0x802DC000, 0x802DC6A0) - EGG's tail past the library range 0x80228000-0x802DC000 that was already there; runtime/gm_prologue.c regenerated.
- runtime/gm_egg.c: the three ColorFader `GM_HLE`s and `cf_fade` removed (above).
- Wire step: plain-symbol calls to the 402 (`fn_802B9230`, `__dl__FPv_802B9280`, `tanf`-style `<name>_<ADDR>`) switched to their `hle_` entries, outside comments and strings: 704 references in 79 gm_*.c files (boss_01-03/05, char_change, coin_course, d_acpy, d_bg, d_player_base, da_wm_*, en_01-04/06-13/15-18, file_select, fukidashi, game_display, info, menu_*, nand, obj_01-18, pl_base, profile, py_demo, save_mng, sc_stage, scenes_a/b, wm_connect, wm_csvdata, wm_curve, wm_demo_actor, wm_effect, wm_enemy, wm_path, wm_player, wm_se, yoshi_mdl). operator new / delete are called from most enemy and object files, so this touches many files: if other rows land first, redo it with the same regex (`(?<![A-Za-z0-9_])(<plain names>)(?![A-Za-z0-9_])` -> `hle_<name>`, outside comments) rather than hand-merging.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, build_linux_clang flags (zig cc).

**Strict A/B on the user's PC** (job lib-egg-1, `list: stage6` - every stage-6 native against the PowerPC code; runs qs, s1, goal, d, roy, tower and three RT_WARP courses with s_stock_1-1: dark84 = 7,3,0,0; dark320 = 2,19,0,0; ghost521 = 4,20,0,0):

```
A/B job lib-egg-1 - IDENTICAL
stage6/lib-egg at 6af498182e0e, windows, 34.8 min
  qs       native  32000 fields | vs PowerPC (22428 natives): 32000 fields, 0 differ
  s1       native  20000 fields | vs PowerPC (22428 natives): 20000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (22428 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (22428 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (22428 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (22428 natives): 9000 fields, 0 differ
  dark84   native   6000 fields | vs PowerPC (22428 natives): 6000 fields, 0 differ
  dark320  native   6000 fields | vs PowerPC (22428 natives): 6000 fields, 0 differ
  ghost521 native   6000 fields | vs PowerPC (22428 natives): 6000 fields, 0 differ
```
(6af4981 has the same native code as the tip: the later commit changes only comments, the self-test's argument letters and this file.)

**Strict A/B in my session** (native vs `RT_GM_VERIFY=orig:<the 402>`, same binary): s_stock_1-1 8,000 fields, 0 different; d_no_input 8,000 fields, 0 different (short runs: the full ones are the runner's).

**Reach** (`RT_GM_VERIFY=count:<the 402>`): **32 of 402** over s_stock_quicksave (24,123 fields), d_no_input (20,000), goal (12,000) and 8-4 (RT_WARP=7,3,0,0, 6,000): operator new / new[] / delete, Heap::~Heap / becomeCurrentHeap and two heap-list walks, the DVD file loading (fn_802B7D70 / 7E50 / 7EB0), XfbManager::attach and the XFB copy, AsyncDisplay's retrace handler, GraphicsFifo, the CoreController read and rumble (fn_802BC900-802BCDE0), the thread start (fn_802BA3B0), DrawGX (fn_802C4700, fn_802C6D30), fn_802D67D0, and four of Effect's recursive setters. The rest is dead in these inputs (most of EGG's API that NSMBW links but never calls: the effect setters, the light texture manager's unused paths, the projections, UnitHeap / AssertHeap) - they are covered by the self-test where they are leaves, and otherwise by construction only.

**Register verify** (`RT_GM_VERIFY=@<327 functions: the 402 without constructors / destructors / create / alloc / free / init / mount / load / thread / mutex / heap callers> RT_GM_VERIFY_REGS=1`):

| run | fields | functions reached | with differences |
|---|---|---|---|
| s_stock_1-1 (with the self-test) | 16,000 | 11 (+116 in the self-test) | 9 |
| d_no_input | 16,000 | 12 | 9 |
| s_stock_quicksave | 19,399 | 14 | 9 |
| goal | 12,000 | 14 | 9 |

Every difference is the second run's (the PowerPC version runs first on the same state):
- poll counts only: fn_802BC350 (XfbManager's copy: GXDrawDone waits once, then no more), fn_802BB840 (AsyncDisplay's retrace handler; also r6 / r7 left by OSGetTick and its callees)
- the MSR the PowerPC run sees with EE cleared (1032 vs 9032): r5 of fn_802BC900, fn_802BC910, fn_802BC9C0 (CoreController) and fn_802D67D0
- state the first run changed: fn_802BCDE0 (the controller read: the second KPADRead finds no new samples - r3 and the status byte at +0xB4C), fn_802BC9A0 (r3: the rumble pattern pointer the first run advanced), fn_802B7EB0 (r3 0: OSSendMessage to the queue the first run filled)

**Self-test** (`RT_GM_SELFTEST=eggcore`, hooked on EGG::Heap::becomeCurrentHeap, with RT_GM_VERIFY_REGS=1): 116 leaf functions x 300 rounds over a scratch object (0x2000 bytes at 0x80380000, the low 128 KB compared and put back too): **34,800 calls, 0 different**. (A first version passed small numbers for nine arguments the functions dereference - fn_802D98B0's free-list block and EGG::Effect::setScale's vector among them - and wrote outside the scratch; those arguments are pointers into the scratch now.)

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into default.

## CHANGELOG entry (draft)

### Stage 6: EGG (lib-egg)
EGG's functions that were not native yet (0x802B7380-0x802DC69C, the library's range) are native: the heaps' remaining methods and operator new / delete, the DVD file loading, ExpHeap / FrmHeap / UnitHeap / AssertHeap, ConfigurationData, AsyncDisplay, Video, XfbManager, GraphicsFifo, CoreController / CoreControllerMgr, the cameras and projections, DrawGX, FogManager, Frustum, the light manager and light textures, ModelEx, Screen, TextureBuffer, MsgRes and EGG::Effect with its recursive emitter setters: 402 functions in gm_egg_core.c, structured, named from the symbol map and by class. EGG::ColorFader's setFrame / fadeIn / fadeOut, written but never listed, are register-exact natives now. MSL's tanf and EGG::Math<float>::sqrt stay recompiled. Strict A/B identical on quicksave / 1-1 / no input / goal / Roy's castle / the W3 tower / two dark courses and a ghost house; 32 of the 402 are reached by the inputs, 116 leaves by the self-test.

## DECOMP.md row (draft)

| EGG, the rest (STOCK.md stage 7: heaps / operator new and delete, DvdFile, the heaps' subclasses, ConfigurationData, AsyncDisplay, Video, XfbManager, GraphicsFifo, CoreController, cameras / projections, DrawGX, FogManager, Frustum, LightManager / LightTexture(Manager), ModelEx, Screen, TextureBuffer, MsgRes, Effect) | `gm_egg_core.c` | **402 on** (0x802B7380-0x802DC69C, the recompiled-only ones; tanf and EGG::Math<float>::sqrt stay recompiled) | 2026-12-16: strict A/B (the user's PC, every stage-6 native) identical on qs, s1, goal, d, roy, tower and 3 RT_WARP courses (08-04, 03-20, 05-21); reach 32/402; register verify: second-run artifacts only (polls, MSR EE, the controller read, a full message queue); self-test 116 x 300 |

## Open items

1. **Reach: 32 of 402.** Most of what was left of EGG is code NSMBW links but doesn't call in these inputs (EGG::Effect's setters and their recursive helpers, the projections, UnitHeap / AssertHeap, most of the light textures and TextureBuffer). A directed hook (in the style of RT_TEST_WMSE) that calls EGG::Effect's setters on a live effect would cover the 62 + 41 effect functions; the light-texture paths are worth a run with the fix/light-textures recipe if that investigation comes back here.
2. The class names of unnamed functions are by address (the last named function before them), not proven from vtables: worth a pass if someone maps EGG's vtables.
3. The wire step touches 79 files (operator new / delete are everywhere): if other rows land first, redo it with the same regex rather than hand-merging.
