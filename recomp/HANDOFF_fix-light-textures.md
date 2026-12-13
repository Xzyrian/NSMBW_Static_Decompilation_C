# HANDOFF fix/light-textures - blocky shading on 3D models at render_scale > 1

**Result: found and fixed, in the OpenGL renderer only.** The blocks are EGG's light textures:
each one is drawn from a 32 x 32 sphere normal map that the game samples with GX_NEAR, so at
render_scale N every normal fills an N x N block of the light texture (which the port keeps at
the internal resolution), and the models magnify those blocks. The fix draws the light textures
from the same normal map computed at 32 N x 32 N - every pixel gets its own normal, as each pixel
did on a Wii - on the GPU only. New setting `light_texture_hd` (settings.ini, default 1; 0 = the
old picture). Nothing the game computes or reads back changes (checked: run.hash identical, and
every EFB copy read back at 1x byte-identical with the setting on and off).

## The cause, with the evidence

Scene: the title screen (d_no_input with the user's `recomp/nand`, frame 1,800 - the big blue
hill on the right is the sphere of the user's screenshot), GL renderer on Mesa llvmpipe
(surfaceless EGL), `render_scale = 4`. Screenshots in `_stage6_coordination/light_textures/` (the
user's disk only).

1. **It reproduces exactly**: `before_render_scale4_title_frame1800.png` /
   `crop_before_left_after_right.png` (left) show the same screen-aligned squares as
   `light_blocks_screenshot.png`, clearest at the highlight.
2. **The light texture copies stay on the GPU at the internal resolution** - not the read-back
   path. `RT_COPYSTATS=1`:

       [copy] frame 1747: 32x32 at 0,456 fmt 6 intensity 0 half 0 -> 011B7500   (the light textures: 20 a frame, x = 0, 32, ... 608)
       [copy] frame 1748: 32x32 at 0,456 fmt 5 intensity 0 half 0 -> 10334860

   no "EFB copy ... read back to RAM" line, so gl_copy_to_texture made them 128 x 128 (4x) and
   the models sample those. With `RT_GLCPUCOPY=1` (every copy through the CPU at 1x: a 32 x 32
   texture the models sample bilinearly) the hill is **smooth** (`glcpucopy_render_scale4_...png`):
   the 4x copy itself is made of blocks.
3. **What draws them** (a temporary log of the indirect maps; the decompiled EGG code): each
   light texture is a 32 x 32 quad at (32 i, 456) - a base colour, then per light a 3-stage TEV
   pass whose indirect map is

       indirect map 0: 00C71140 32x32 fmt 6 mode0 00000105 lin 0 wrap 1/1

   = the sphere normal map `EGG::LightTexture::initialize` (0x802CB930, gm_nw4r_g3d.c
   `egg_lighttexture_initialize_cb930`) fills on the CPU (0x802C0C70: texel (x, y) = the unit normal
   of a sphere of radius size/2 at (x - size/2, size/2 - y), encoded by 0x802C7D30 as
   127 + 128 n - the constants at r2 - 15484 / - 15480 - in A, B, G, with R = A), RGBA8, and
   `mTexture_c` bytes +12 / +13 (GXInitTexObjLOD's min / mag filter) = 0: **GX_NEAR**, repeat. The
   dumped texture matched that formula to 1 LSB. The quad's texture coordinates run 0 .. 0.99
   (RT_PIXTRACE), so at 1x each pixel reads one texel; at 4x, 4 x 4 pixels read the same one.
   texture_filter can't change it (the game asks for nearest; filter 0 only makes the models'
   sampling of the copy nearest too - the user's observation).

Not the cause: the copy rectangle / viewport / "half" filter (the copies are exact), fog, the
lighting channels, the gradient lookups (64 x 4 I8, bilinear).

## The fix (runtime/rt_gxgl.inc, runtime/rt_core.c)

- `lt_recognise`: an RGBA8, square, power-of-two (4 .. 256) texture sampled nearest as an
  **indirect** map is checked once per texture version against the normal-map formula (within 2
  per component); only EGG's map passes.
- `lt_hires`: for render_scale N > 1 it is replaced (GPU only; the RAM copy and the 1x GL texture
  are untouched) by a 32 N x 32 N map, each texel the normal at its centre ((X + 0.5) / N - 0.5
  in the game's texels - the game's texel x is the normal at x, so this lines up with it); cached
  per size and scale (Options' render_scale change: rebuilt).
- **Read-backs stay the same.** Every 1x read-back takes pixel (N/2, N/2) of each N x N block
  (gl_read_efb, gc_materialize). Programs using the map (`lt_key` in the upper bits of
  `tevkey.nind`: 0 for every other program, so existing keys, shaderkeys_base.bin and the shader
  cache are unchanged) fetch, at exactly those pixels, the game's own texel the old nearest lookup
  would (`texelFetch` of the texel the map keeps at (N/2, N/2) of each block, with the sampler's
  wrap done in integers), so those pixels compute what they did before - bit for bit - and so
  does everything read back. The other pixels use the high-resolution normals.
- `settings.ini light_texture_hd` (rt_core.c's table): 1 (default) on; 0 = the game's map
  (the old picture). Read at start. Has no effect at render_scale 1, in the software renderer,
  with RT_GLCOMPARE, or on HD-pack textures.

The shader for the light passes is new (one or two TEV configurations); it is recorded in
shaderkeys.bin like any other.

## Verification

- **Picture** (llvmpipe, 4x): `after_render_scale4_title_frame1800.png`,
  `crop_before_left_after_right.png`, `highlight_zoom_before_left_after_right.png` - smooth, the
  same light as `reference_render_scale1_title_frame1800.png` (1x), no dot pattern from the kept
  texels. Log: `[gl] light texture normal map 32x32 at 00C71140: drawn at 4x`.
- **Read-backs**: `RT_GLCPUCOPY=1 RT_DUMPCOPIES=1800`, 4x, setting off vs on: all 28 EFB copies of
  frame 1,800 (the 20 light textures and 8 others) **identical, 0 pixels differ**. (A first version
  that only placed the game's texels at (N/2, N/2) without the shader part differed by up to 24 at
  some pixels - the quad's 0.99 scale moves which texel those pixels hit - hence the integer
  lookup.)
- **Hash checks** (common environment, `NSMBW_RENDERER=null`, a fresh copy of the user's
  `recomp/nand` and `recomp/settings.ini` per run, main_working 1d2da74 unchanged vs this branch,
  both `build_linux_clang.sh`'s compiler and flags):

  | input | main_working 1d2da74 | fix/light-textures | compared | differ |
  |---|---|---|---|---|
  | d_no_input (400 s) | 24,452 fields | 23,471 | 23,471 | **0** |
  | s_stock_quicksave (~750 s; the save is near field 28,800) | 39,506 fields | 39,609 | 39,506 | **0** |

  Old baselines in runs/ were not used.
- Windows: `python3 -m ziglang cc -target x86_64-windows-gnu -O2 -w -Iruntime -Iout -c` of
  rt_gxrender.c (includes rt_gxgl.inc) and rt_core.c: clean. `tools/gm_check_frames.py`: nothing
  (no gm_ file touched).
- Software renderer: unchanged code path (nothing in rt_gxrender.c changed); `NSMBW_RENDERER=sw`
  boots and draws (d_no_input, frames dumped to frame 1,200).

## How to see it on Windows

1. Build as usual (build_windows.bat) and start the game with `render_scale = 4` in
   `game\settings.ini` (or Options > render scale 4).
2. Wait at the title screen: the big blue / green hills behind the logo. Their highlight is now
   smooth. `nsmbw_log.txt` has `[gl] light texture normal map 32x32 at ...: drawn at 4x`.
3. To compare: quit, set `light_texture_hd = 0` in settings.ini, start again - the squares are
   back (that's the old renderer). Set it back to 1.
Also worth a look (not checked here): other lit models - the players, a world map, a player's
bubble.

## Files changed

- `runtime/rt_gxgl.inc`: the light-texture section (lt_recognise, lt_hires, lt_key, the
  constants), the indirect maps bound before the program is chosen (gl_build_state), the shader
  generator's lookup for lt programs, `uLtS` (gluni.lts / glprog.u_lts).
- `runtime/rt_core.c`: the `light_texture_hd` setting.
- `HANDOFF_fix-light-textures.md` (this file).

## CHANGELOG entry (draft)

    ## 2026-12-13 - Claude: fix/light-textures - smooth lighting on 3D models at render_scale > 1

    The blocky shading on round models (the title screen's hills): EGG's light
    textures (EGG::LightTextureManager::drawAndCaptureTexture) are drawn from a 32 x 32 sphere normal
    map the game samples with GX_NEAR, so at render_scale N each normal filled an N x N block of the
    light texture (kept at the internal resolution) and the models magnified the blocks. The GL
    renderer now recognises that map by its content and draws the light textures from the same map
    computed at 32 N (each pixel its own normal, as on a Wii) - GPU only. The pixels the 1x
    read-backs take still fetch the game's own texels, so every EFB copy read back is
    byte-identical (all 28 copies of a title frame with RT_GLCPUCOPY); run.hash identical on
    d_no_input and s_stock_quicksave. settings.ini `light_texture_hd` (default 1; 0 = as before).
    rt_gxgl.inc, rt_core.c. Details: HANDOFF_fix-light-textures.md.

## Open items

- Verified on llvmpipe only: the user should look at it on Windows (steps above). The light
  passes' programs use `texelFetch` and integer `%` / `&` on gl_FragCoord (GLSL 3.30).
- Only the indirect-map use of the normal map is handled (the only one NSMBW's light textures
  showed). A light texture copied with "half" (none here) would not keep the read-back invariant.
- Not in the Options menu (settings.ini only, read at start); the coordinator can add a row.
- The models' own sampling of the light texture is the game's bilinear; nothing else in the
  lighting changed (per-vertex lighting, fog, the gradients).
