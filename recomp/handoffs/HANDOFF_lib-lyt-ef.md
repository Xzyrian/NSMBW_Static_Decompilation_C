# HANDOFF: stage 6, lib-lyt-ef (nw4r ef and lyt)

Branch `stage6/lib-lyt-ef`, from main_working a5dfcd8.

**STATUS:** done. Strict A/B on the user's PC (job stage6-lib-lyt-ef-1216-072924): identical on all five runs.

## Extents

The row's range, confirmed from the symbol map and the older natives' names in gm_nw4r_g3d.c:
**nw4r ef 0x802856F0-0x802AB4EF** (from ef::DrawOrder, right after snd's WSD player / ADPCM helpers at 0x80285660; 284 functions: 198 already native, 86 recompiled only) and **nw4r lyt 0x802AB4F0-0x802B737F** (LytInit up to EGG::Archive at 0x802B7380, where lib-egg starts; 250 functions: 190 already native, 2 hooked by rt_lyt.c, 58 recompiled only). All **144** recompiled-only functions are in the new **runtime/gm_nw4r_lyt_ef.c**; the older natives stay in gm_nw4r_g3d.c and Layout::CalculateMtx / Draw stay rt_lyt.c's hooks.

| extent (first-last function done) | what | functions |
|---|---|---|
| 80285880-802865A0 | nw4r::ef::Effect | 7 |
| 80286940-80286F00 | ef::EffectSystem (by use) | 4 |
| 80287190-80289320 | ef::Emitter (by use) | 4 |
| 8028E310-80291100 | ef's animation curves (by use) | 14 |
| 802919B0-802925D0 | ef::Particle (by use) | 2 |
| 80292B20 | ef::ParticleManager (by use) | 1 |
| 80295970-80296640 | ef's matrix / vector utilities (by use) | 4 |
| 80298720-80298ED0 | ef's emitter forms (by use) | 3 |
| 8029CEC0-8029D1F0 | ef::DrawStrategyBuilder / DrawStrategyImpl (by use) | 3 |
| 8029DD40-8029F420 | ef::DrawBillboardStrategy (by use) | 8 |
| 802A0910-802A1860 | ef::DrawDirectionalStrategy (by use) | 6 |
| 802A2290-802A6430 | ef's free / line / point / stripe draw strategies (by use), fn_802A47C0 included | 16 |
| 802A6F80-802AB4C0 | ef::DrawSmoothStripeStrategy (by use) | 14 |
| 802AB810-802AC1E0 | nw4r::lyt (lyt_init, Pane) | 11 |
| 802ACA70 | lyt::GroupContainer | 1 |
| 802AD080-802AE3D0 | lyt::Layout | 15 |
| 802AF240-802B4C40 | lyt::TextBox and the unnamed units after it (Window, Material, TexMap by NW4R's file order) | 22 |
| 802B51A0-802B5500 | lyt::AnimTransformBasic | 2 |
| 802B5CA0-802B60B0 | lyt::AnimResource | 4 |
| 802B6400 | lyt::ResourceAccessor | 1 |
| 802B6740-802B6950 | lyt::ArcResourceAccessor | 2 |

Names: the symbol map's (16 lyt functions) and the rest by address (`lyef_<5 hex>`), each with what it calls. ef has almost no symbol names, so its section headers come from the older natives' names around each block (gm_nw4r_g3d.c) and NW4R's ef file order, marked "(by use)". NSMBW-Decomp has no ef / lyt sources or slices: nothing to match against.

Converted by the lib-egg / dol-lib scripts (conv.py, genfile.py, genout.py; branches structured, no gotos; 11 functions use a skip flag where a jump leaves two constructs). Two additions:
- **Late frames:** three leaves (fn_8028E5E0 / 8028E6F0 / 8028E7E0) make their 32-byte frame after a compare: they start with `GM_FRAME(32); GM_NV_KEEP;`.
- **By hand: fn_802A47C0** (a 0x7AC-byte stripe drawer). It allocates a cos / sin table below its frame (stwux, the back chain kept), uses r31 as the frame pointer and pops through the back chain. The six identical passes (cull mode, an empty 8-vertex strip to the GX FIFO, the drawer) are one helper, `lyef_a47c0_pass`. At the end it puts r1 back to the frame and leaves r10 / r11 as the epilogue does.

**Functions moved:** none (all 144 were recompiled only).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): lib-lyt-ef ...", 144 names.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_nw4r_lyt_ef.
- tools/gm_prologues.py: RANGES already covered 0x80228000-0x802DC000. runtime/gm_prologue.c was regenerated.
- **tools/recomp.py** (load_hle, 2 lines): a listed name with characters C can't take gets a sanitized identifier (`[^A-Za-z0-9_]` -> `_`) for its `hle_` / `orig_` functions. Two lyt symbols have `<w>` in them (Layout::SetTagProcessor, TextBox::GetTextDrawRect): they are listed by their symbol name and their entries are `hle_..._w_`, and RT_GM_VERIFY lists name them with `_w_`. No name listed before had such characters (they would not have compiled), so nothing else changes.
- Wire step: the plain-symbol calls to the 144 switched to their `hle_` entries: gm_menu_result.c (8), gm_menu_multi.c (1), gm_menu_select_stock.c (1), gm_boss_05.c (1). This is mechanical: redo it with the same regex if it conflicts.

## Verification

Done in my session with the user's orig/ + disc, the common environment, a fresh nand/ per run and the build_linux_clang flags (zig cc).

**Strict A/B on the user's PC** (`list: stage6`, qs / goal / d / roy / tower): job `stage6-lib-lyt-ef-1216-072924`:

```
A/B job stage6-lib-lyt-ef-1216-072924 - IDENTICAL
stage6/lib-lyt-ef at 8252e50455be, windows, 54.6 min
  qs       native  32000 fields | vs PowerPC (22168 natives): 32000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (22168 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (22168 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (22168 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (22168 natives): 9000 fields, 0 differ
```
(8252e50 has the same code as the tip; later commits change only this file.)

**Strict A/B in my session** (native vs `RT_GM_VERIFY=orig:@<the 144>`): s_stock_quicksave (400 s) **19,494 fields, 0 different**.

**Reach** (`RT_GM_VERIFY=count:@<the 144>`; s_stock_quicksave, d_no_input, the goal recipe, Roy's castle, x_mixed in 6-6 with fire / 7-2 / 3-3 / 8-3 / 5-21): **6 of 144** -
TextBox::GetTextDrawRect (up to 385k calls), fn_802B3300 (TextBox, ~4k), Layout::SetTagProcessor (~300-580), fn_802ADD30 (Layout, 6-6 only), and two emitter-form functions, fn_80298720 (16) / fn_80298B80 (4), in the attract demos only.
The other 138 were not reached by any input. They are mostly the less common ef draw strategies (directional, free, line, point, stripe, smooth stripe), the animation-curve variants and the lyt functions the game's layouts never use. That is likely why the older conversions, which took the reached functions, left them recompiled only. They are covered by the self-test where they are pure, and otherwise only by their structure matching the recompiled body.

**Register verify** (`RT_GM_VERIFY=@<the 6 reached> RT_GM_VERIFY_REGS=1`, s_stock_quicksave 360 s, d_no_input 360 s, 6-6 with fire 240 s): **0 real differences**.
- fn_802B3300, SetTagProcessor and fn_802ADD30: 0 different (3,687 / 270 / 32 calls ...).
- GetTextDrawRect: only poll counts differ, the native's second run always one poll fewer than the PowerPC run (qs 264,598 of 385,522 calls; d 99 of 16,228). The registers and memory agree. It is a second-run artifact: the body has no loop and calls the same functions in the same order (SetFontSize, fn_802AF4F0, the TextWriter's destructor, fn_802AC340), so the poll comes from a callee's state that the first run changed. The strict A/B over the same calls is identical.
- fn_80298720 / fn_80298B80 take a new particle each time they run (r3 is a pointer 0x1C8 further on in the second run). They are allocators by the rule, so they are left out of the register verify and checked by the A/B (d_no_input reaches them).

**Self-test** (`RT_GM_SELFTEST=lytef`, from Layout::SetTagProcessor): **41 functions x 300 rounds, 0 different**.

**Checks:** `tools/gm_check_frames.py` and `tools/check_jumptables.py` both report nothing.

## CHANGELOG entry (draft)

- **lib-lyt-ef: nw4r ef and lyt, the rest native** (gm_nw4r_lyt_ef.c, 144 functions). The functions of nw4r ef (0x802856F0-0x802AB4EF: Effect, EffectSystem, Emitter, the animation curves, Particle, the emitter forms, the draw strategies) and nw4r lyt (0x802AB4F0-0x802B737F: Pane, Layout, TextBox, the animations, the resource accessors) that were recompiled only are register-exact natives. 143 were converted by script and the stripe drawer fn_802A47C0 (a table on the stack) by hand. tools/recomp.py takes listed names with `<w>`. Strict A/B identical (quicksave in the session; on the user's PC identical on qs / goal / d / roy / tower), register verify 0 real differences, self-test lytef 41 x 300. Only 6 of the 144 are reached by any input: the rest look unused by the shipped game.

## docs/DECOMP.md table row

| lib-lyt-ef: nw4r ef (0x802856F0-0x802AB4EF) and lyt (0x802AB4F0-0x802B737F), the functions not native before | gm_nw4r_lyt_ef.c | 144 | track B, register-exact, structured; strict A/B identical, register verify, self-test lytef 41 x 300; 138 not reached by any input | **on** | 2026-12-16 (lib-lyt-ef) |

## Open items

- **Reach:** 138 of 144 have no input that reaches them. A directed hook could create an effect whose emitter uses a stripe / directional / smooth-stripe draw strategy (an effect resource the game doesn't ship, built in memory), but that is a fabricated input, not the game. If one is wanted, it fits in a later row.
- The ef section headers are "by use": no symbol names confirm the classes.
- GetTextDrawRect's one-poll second-run artifact: explained above, not a difference in the game's run.
