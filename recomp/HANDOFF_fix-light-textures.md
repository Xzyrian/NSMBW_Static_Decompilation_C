# HANDOFF fix/light-textures - blocky shading on 3D models, blurry coins at render_scale > 1

Two renderer bugs of the same family: an EFB copy the GL renderer held at the Wii's size while
the picture is rendered N times larger. Part 1 (below): the blocky lighting. **Part 2 (the
user's second report, "coins look very low resolution / blurry"): the animated tiles** - coins,
blue coins, ? blocks, brick blocks - section "Part 2" further down.

**Result: found and fixed, in the OpenGL renderer only.** The blocks are EGG's light textures:
each one is drawn from a 32 x 32 sphere normal map that the game samples with GX_NEAR, so at
render_scale N every normal fills an N x N block of the light texture (which the port keeps at
the internal resolution), and the models magnify those blocks. The fix draws the light textures
from the same normal map computed at 32 N x 32 N - every pixel gets its own normal, as each pixel
did on a Wii - on the GPU only. New setting `light_texture_hd` (settings.ini, default 1; 0 = the
old picture). Nothing the game computes or reads back changes (checked: run.hash identical, and
every EFB copy read back at 1x byte-identical with the setting on and off).

# Part 2 - blurry coins (and ? blocks, brick blocks: every animated tile)

**Result: found and fixed, GL renderer only.** Coins in a course are not drawn as models: the
game (its tile animation manager) draws the spinning coin, the ? block, the brick block, the blue
coin and the dashed outline into a 32 x 32 corner of the EFB each frame and copies each into its
slot of the course's 1024 x 1024 RGB5A3 tileset - a copy into part of a bigger texture (row stride
= the tileset's). The tiles are then drawn from the tileset. The port's GPU path for such copies
(`gl_copy_into_texture`, rt_gxgl.inc) blitted the copy into the tileset's GL texture, which has
the tileset's 1x size: at render_scale 4 the 128 x 128 picture was shrunk to 32 x 32 and the tile
magnified 4x on screen - a 1x coin, smoothed. On a Wii (1x) the tile was 1:1, so sharp.

Evidence (s_stock_1-1, 1-1, render_scale 1; title, render_scale 4):
- RT_PIXTRACE on a coin pixel (frame 6,600, 157,262): the coin is a quad (prim 00) textured from
  `map 0: 10332960 1024x1024 fmt 5` at u 0.94-0.96 - the tileset, not a model.
- RT_COPYSTATS: `32x32 at 0,456 fmt 5 -> 10334860` (inside 10332960: block 248 of row 0 = x 992),
  and its siblings at 10334760 (960,0), 10344760 (960,32), 10343860 / 960 / A60 (480 / 512 / 544, 32).
- Dumping the copied regions as stored (frame 1,800 of the title, 4x;
  `tile_regions_old_top_new_bottom.png` in `_stage6_coordination/light_textures/`): coin, coin,
  blue coin, brick block, ? block, dashed outline - old 32 x 32, new 128 x 128.
- In the course (s_stock_1-1 at render_scale 2 - llvmpipe draws the world map at 1 fps at 4x -
  frame 6,400, the first coins / ? block / bricks of 1-1): `coins_1-1_render_scale2_old_top_new_bottom.png`,
  `coins_zoom_render_scale2_...png` - the old coins are visibly soft, the new ones sharp; at 4x the
  old ones are twice as soft again.
- No other copy is held at 1x in the scenes checked (title, world map, 1-1's start): no
  "read back to RAM" line at 4x; the world map's 640 x 456 copy and 1-1's 640 x 456 copy stay GPU
  copies at the internal resolution (gl_copy_to_texture). The world map's item menu background is
  a "half" copy, blurred by design.

## The fix

A texture that receives such a copy (at render_scale N > 1, `animated_tiles_hd = 1`, the default)
gets a second GL texture N times its size (at most 4096 a side: `TILE_HD_MAX_SIZE`; 1024 x 1024 at
4x = 4096 x 4096, 64 MB): first the 1x texture enlarged with the filter it is drawn with
(bilinear; nearest with texture_filter 0), then every copy blitted into it 1:1 (GL_NEAREST at the
full scale). Draws of that texture (gl_build_state's stage textures) bind it instead. Dropped and
rebuilt at the next copy when the texture is re-decoded, render_scale or texture_filter changes;
its mipmaps (texture_filter 2-5) are regenerated once when it is next drawn, not per copy. RAM is
untouched (as before: the tileset's RAM keeps its own bytes). `animated_tiles_hd = 0` = the old
path. Log: `[gl] texture 10332960 1024x1024 receives EFB copies: kept at 4x (4096x4096)`.

The rest of the tileset (ground, grass: drawn from the same texture) is drawn from the enlarged
copy: title frame 1,800 at 4x, old vs new: 9.6% of pixels differ, by 1-2 levels except 35 pixels
(at most 13) - bilinear applied twice at the 1x texel centres; side by side it is the same picture.

Verification: run.hash identical to main_working 1d2da74 again with both parts (the table in
Part 1, second line of each input); Windows compile clean; animated_tiles_hd 0 / 1 differ only
in the picture.

# Part 1 - the light textures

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
  `recomp/nand` and `recomp/settings.ini` per run, main_working unchanged (1d2da74, then ec055b2 after the merge) vs this branch,
  both `build_linux_clang.sh`'s compiler and flags):

  | input | main_working 1d2da74 | fix/light-textures | compared | differ |
  |---|---|---|---|---|
  | d_no_input (400 s) | 24,452 fields | 23,471 | 23,471 | **0** |
  | s_stock_quicksave (~750 s; the save is near field 28,800) | 39,506 fields | 39,609 | 39,506 | **0** |
  | d_no_input, both parts (Part 2's commit) | 28,504 | 28,288 | 28,288 | **0** |
  | s_stock_quicksave, both parts | 41,544 | 41,222 | 41,222 | **0** |
  | d_no_input, merged with main_working ec055b2 (vs ec055b2 unchanged) | 25,610 | 25,769 | 25,610 | **0** |
  | s_stock_quicksave, merged with ec055b2 | 46,346 | 46,377 | 46,346 | **0** |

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

Part 2 (coins): start a course (1-1: the coins and the ? block at the start) at render_scale 4 -
coins, ? blocks and brick blocks are as sharp as the rest of the picture; `nsmbw_log.txt` has
`[gl] texture ... receives EFB copies: kept at 4x (4096x4096)`. To compare: `animated_tiles_hd = 0`
in settings.ini, restart - the soft coins are back.

## Files changed

- `runtime/rt_gxgl.inc`: the light-texture section (lt_recognise, lt_hires, lt_key, the
  constants), the indirect maps bound before the program is chosen (gl_build_state), the shader
  generator's lookup for lt programs, `uLtS` (gluni.lts / glprog.u_lts).
- `runtime/rt_core.c`: the `light_texture_hd` and `animated_tiles_hd` settings.
- `runtime/rt_gxgl.inc` (Part 2): the "textures with EFB copies at the internal resolution"
  section (tile_hires, tile_hires_make, gltexhis), gl_copy_into_texture blits into it, the stage
  textures bind it.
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

    Blurry coins (and ? blocks, brick blocks, blue coins - every animated tile): the game draws
    each tile animation's frame into the EFB and copies it into the course's 1024 x 1024 tileset;
    the GL renderer blitted that copy into the tileset's 1x GL texture, so at render_scale N the
    tile was a 1x picture magnified N times. A texture that receives such copies now has a GL copy
    at N times its size (at most 4096 a side): the 1x texture enlarged with its filter, the EFB
    copies blitted into it 1:1, drawn instead of the 1x one. GPU only (RAM untouched as before);
    run.hash identical. settings.ini `animated_tiles_hd` (default 1; 0 = as before).

## Open items

- Verified on llvmpipe only: the user should look at it on Windows (steps above). The light
  passes' programs use `texelFetch` and integer `%` / `&` on gl_FragCoord (GLSL 3.30).
- Only the indirect-map use of the normal map is handled (the only one NSMBW's light textures
  showed). A light texture copied with "half" (none here) would not keep the read-back invariant.
- Not in the Options menu (settings.ini only, read at start); the coordinator can add a row.
- The models' own sampling of the light texture is the game's bilinear; nothing else in the
  lighting changed (per-vertex lighting, fog, the gradients).
- Part 2: the enlarged tileset costs GPU memory - 64 MB for a 1024 x 1024 tileset at 4x (85 MB
  with texture_filter 2-5's mipmaps, regenerated once a frame when a copy changed it). Above 4x
  the tileset stays at 4096 (copies scaled down to it). Neither setting is in the Options menu.
- Part 2: the tileset's other tiles are the 1x texture enlarged bilinearly and then sampled
  bilinearly - the same picture to the eye (max 13 levels at 35 pixels of a title frame), not
  bit-identical on screen. A tileset the game samples with GX_NEAR while texture_filter is 1-5
  would be enlarged bilinearly (NSMBW's are bilinear).
- Scenes checked for other 1x copies: the title, its opening, the world map, 1-1's start. Not
  checked: castles / towers / airships / water levels, bosses, the ending - RT_COPYSTATS at
  render_scale 4 lists each copy kind once; a "read back to RAM" line or a copy into a
  texture would be the next suspect.
