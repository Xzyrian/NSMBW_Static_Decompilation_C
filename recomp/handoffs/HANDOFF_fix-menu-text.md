# Handoff: fix/menu-text (issue #2: the title menus' text drawn as black blocks)

Branch `fix/menu-text`, from `working` 2cfa991 (still the tip when pushed). Port code only
(runtime/rt_menu.c, runtime/rt_gxgl.inc); no runtime/gm_*.c, no out/, no VERSION.

## The cause

rt_menu.c draws its text (`gtext`) from an atlas that `font_load_obj` builds out of the game's
own font and hands to `ui_register_texture`, which makes a GL texture. **GL calls only work on
the thread that holds the GL context** - with the OpenGL renderer and two or more cores that is
the render thread (rt_gxthread.c, since f56b4b8 on 2026-12-02), not the game thread.

- Before 4beee77 the atlas was built by `font_load_boot()`, called from the update screen, which
  ran inside `menu_draw` - on the render thread. It worked, and since it ran first (`gf.ok` set),
  the other path never ran.
- 4beee77 removed the update screen and `font_load_boot` with it. Since then the atlas is built
  only by `font_load(textbox)`, called from `menu_layout_hook` - the game's layout drawing, **on
  the game thread**. There `glGenTextures` does nothing (no current context), the texture name is
  left uninitialised (`GLuint t;`), `ui_register_texture` returns a slot anyway, `gf.ok` is set,
  and every glyph is drawn from a texture that was never made: sampled as opaque black, times the
  text colour - black blocks.

The suspects in the prompt are ruled out: the font object is the same in both paths (the title's
text box font `R32(textbox + 0xE4)` is 0x80358848 = G_FONT_PRESS, logged), the font loads and
decodes fine on the first try (`game font: 18 sheets 64x1024 (format 2), cells 60x63, height 64`),
and the same binary draws letters with the render thread off - so neither feature/perf's texture
uploads / vertex rings nor the 16:9 default (8b29f41) are involved.

### The frames (OpenGL, Mesa llvmpipe, RT_DUMP_DIR; in `_stage6_coordination\menu-text\`, not in the repo)

Recipe: settings_ab.ini, `RT_BOOT_KEYBOARD=0 RT_AUTOPRESS_FRAMES=1
RT_AUTOPRESS=9:100:300,21:100:300,23:001:200,24:001:200,26:100:300` (2 past the "hold
sideways" screen, 2 at the title opens the list, down twice, 2 opens Options), dumps every 30
frames from 1230.

- `before_fix_title_list_blocks.png`, `before_fix_options_blocks.png` - working 2cfa991: the
  Singleplayer / Multiplayer / Options list and the whole Options screen are black bars.
- `before_fix_RT_GXTHREAD0_*.png` - **the same binary** with `RT_GXTHREAD=0` (graphics on the
  game thread, which then has the context): letters. This is the proof of the cause (it stands
  in for "font_load_boot put back": that function did exactly this, on the drawing thread).
- `after_fix_title_list.png`, `after_fix_options.png` - fix/menu-text with the render thread on:
  letters, identical to the RT_GXTHREAD=0 frames.
- `after_fix_16x9_render_scale2_options.png` - aspect_4_3 = 0, render_scale = 2: letters.
- `after_fix_options_after_live_resolution_change_3x.png` - Resolution changed live in Options,
  1x -> 2x -> 3x (log: internal resolution 1280x1056, then 1920x1584): the text stays right at
  every step.
- `after_fix_boot_keyboard_screen.png` - `RT_BOOT_KEYBOARD=1`: the boot's keyboard screen; all 35
  dumped frames (0-2100) are pixel-identical between the unfixed and the fixed build.

## The fix

- rt_menu.c: the atlas is built in `menu_draw` (the thread with the GL context, with or without
  the render thread) by a new `font_ensure()`: every frame until it is built, it checks whether
  the "Press 2 to Start" font object (G_FONT_PRESS 0x80358848) has loaded (FINF and TGLP
  relocated) and then builds the atlas from it - by itself, at boot, before the title; no update
  screen and no title layout needed. Up to FONT_TRIES (3) builds from a loaded font, as before.
- The game-thread call (`if (!gf.ok && press_ready) font_load(press_pane);` in
  `menu_layout_hook`) and `font_load(textbox)` are gone; the title-layout log line now also logs
  the text box's font (it is G_FONT_PRESS: `title layout: press 81679A74 (... font 80358848)`).
- The font's offsets are named (RESFONT_FINF, FINF_*, TGLP_*, FONT_MAX_*, FONT_ATLAS_MAX_W,
  TEXTBOX_FONT); `font_load_obj` is otherwise the same code. `gf.ok` is set only when a texture
  was made (if none was, the menus use the built-in font instead of black blocks).
- Nothing written to guest memory: the font is only read, as `gtext` already did on the drawing
  thread. Deterministic / null-renderer runs: `ui_register_texture` returns 0 without GL, as before.

## Shared-file changes

- `recomp/runtime/rt_gxgl.inc` (`ui_register_texture`): `GLuint t = 0;` and, if `glGenTextures`
  made no texture (a call without a GL context on this thread), log once per call and return 0
  instead of a slot holding an unmade texture. 3 lines.
- `recomp/runtime/rt_menu.c`: the font section and one line each in `menu_layout_hook` and
  `menu_draw` (above).

## Checks

- Linux clang build (build_linux_clang.sh) and the OpenGL frames above.
- Windows: rt_menu.c and rt_gxrender.c (which includes rt_gxgl.inc) compile for
  x86_64-windows-gnu (zig cc); no Windows-specific code touched.
- `python3 tools/gm_check_frames.py`: nothing; `python3 tools/check_jumptables.py`: 0.
- A/B on the user's PC: job `fix-menu-text-1` (ref fix/menu-text, runs qs/s1/d/goal/roy/tower,
  mode native, baseline compare) - identical everywhere:

      A/B job fix-menu-text-1 - IDENTICAL
      fix/menu-text at b7c2e91ae422, windows, 8.4 min
        qs       native  32000 fields | vs baseline: 32000 fields, 0 differ
        s1       native  20000 fields | vs baseline: 20000 fields, 0 differ
        d        native  20000 fields | vs baseline: 20000 fields, 0 differ
        goal     native  12000 fields | vs baseline: 12000 fields, 0 differ
        roy      native  12000 fields | vs baseline: 12000 fields, 0 differ
        tower    native   9000 fields | vs baseline: 9000 fields, 0 differ

  (`working` was still 2cfa991 when this was recorded: nothing to merge. This commit changes only
  this handoff.)

## CHANGELOG entry draft

    - The title menus' text is letters again, not black blocks (fixes #2). rt_menu.c built the
      game-font atlas for its own menus (Singleplayer / Multiplayer, Options, Controls) from the
      title's layout - on the game thread, where the OpenGL calls do nothing when the graphics run
      on a render thread of their own, so the menus sampled a texture that was never made. It
      went unnoticed while the update screen (removed in 4beee77) built the atlas first, on the
      render thread. The atlas is now built where the menus are drawn, from the "Press 2 to
      Start" font as soon as it has loaded, and ui_register_texture reports failure when no
      texture was made. Checked with OpenGL frame dumps (title list, Options, 16:9 at 2x, a live
      resolution change); the game computes the same (A/B identical).

## Open items

- A look on the user's Windows build (render thread on): the title list and Options should show
  letters at boot without anything else.
- Not changed, noticed on the way: `ui_register_texture`'s limit of 8 textures is a bare number.
