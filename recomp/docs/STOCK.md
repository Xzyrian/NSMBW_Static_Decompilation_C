# Back to stock: removing the 8-player mod (plan and status, 2026-12-01)

User, 2026-12-01: root the 8-player mod (mkwcat's nsmbw-project v0.6.5) out of the game and the
decompilation - local play goes back to the game's own 4 players. Decided with the user:

- **Online:** capped at 4 for now. The real online design (many more than 8, slots handled
  differently from local players) comes later - `docs/ONLINE.md` "Direction".
- **Characters:** keep the extra ones (Toadette, Toadsworth, Daisy, Rosalina, Goomba, Retro
  Mario ...) as selectable characters. More characters than players is fine; more will come.
- **Saves:** JSON (`nsmbw-save.json`) or something better - not `wiimj2d.sav`.
- **The mod's options** (settings.ini: skip_opening_movie, infinite_lives, unlock_all_worlds,
  complete_all_levels, death_messages, fall_damage, yoshi_colors, liftable_tiles, bubble_swarm,
  deadly_1up, all_paths_open, shake_with_button, hide_motion_guides, no_powerup_pause,
  always_exit_course): keep all for now; later they likely move to a debug menu.

## Status

- **Stage 1: done (2026-12-01, 0.1.82).** The module is out of the build, the runtime and the
  tools; the game runs its own code for players, menus, saves and controllers. Details and
  checks: CHANGELOG.md, 2026-12-01 "back to stock".
  - Gone: `tools/link_mod.py`, `mod_patches.py`, `mod_funcs.py`, `fetch_mod.py`,
    `check_hle_mod.py`, `mod_class_funcs.py`, `mod_source_names.py`, `native_port_status.py`,
    `NATIVE_PORT.md`; `rt_mod.c`, `rt_title.c` and 28 `gm_*` files of the module's versions;
    676 `mod_` / `mfn_` / `ctor_` names in hle_funcs.txt; the archive on the disc; `MOD_*`
    addresses; players 5-8 (GameCube ports, slots 5-8, lights, title players). `recomp.py` has
    no module path left (no `g_mod_on`, no dual words, no mid-function entries); the converted
    files and gm_d_actor / gm_d_enemy / gm_d_enemy_death / gm_d_player / gm_d_player_base /
    gm_s_state keep only the game's path.
  - Found on the way: the mod build applied its three Riivolution memory patches unconditionally
    (their "original" words didn't match), so `gm_pf_family.c`, converted from that build, had
    `fn_8015BDD0`'s "boot sound loaded" store as a nop - the stock boot hung on the controller
    screen (`ControllerInformationSoundWait`). Fixed (the other two patched functions have no
    natives). And a real Wii Remote taking over a channel cut off WPAD's set-up read, leaving
    the channel busy for good (the module's connection code had hidden it) - fixed in
    rt_wiimote.c (docs/WIIMOTES.md).
  - Checked (Linux, headless, deterministic): boot -> title (the game's four players) ->
    Singleplayer -> File Select -> Select Players -> world map -> 1-1 (deaths, back to the map);
    the 1-1 clear opens 1-2; Select Players 4 -> players 2-4 join on remotes -> 1-1 with four
    players; a 4th remote with the keyboard in slot 1 gets no slot; two runs of the 4-player
    input identical over 9,288 fields. Windows: everything compiles with zig.
- **Stage 2 (menus): done (0.1.85).** File Select is the game's own (Free-for-All / Coin
  Battle, its stock position); Singleplayer / Multiplayer go straight to the 4-card character
  select (no Select Players), player 1 has a card and picks too, Start Game / Back as before
  the strip, "Settings +".
- **Stage 4 (characters): started (0.1.85).** The 12-character roster on the game's select and
  the 4 player types; the character is the look (docs/CHARACTERS.md "On stock").
- **Stage 6 (the game's own classes decompiled): done for the game's code (2026-12-03 - 12-16).**
  Every row is merged: the RELs are 99.8% register-exact native, the main program's game code all
  but 24 tiny functions (1,156 bytes no input reaches); 92.3% of all the game's code by functions
  (87.9% by bytes). EGG and NintendoWare's g3d, snd, lyt/ef and ut/math are native too. What is
  left is the Wii's own code (SDK, C library, HOME Menu, the rest of NintendoWare): stage 7.
- **Stages 3, 5: not started.** Until stage 3 the game saves to `wiimj2d.sav` (the game's own
  file): progress in `nsmbw-save.json` (made by the module) is not read - it is left untouched
  on disk. Until stage 5 the mod's options in settings.ini do nothing (kept,
  marked "not active yet").

## What the mod is in this build

- 775 game functions replaced (by source: d_bases 325, d_static 285, d_player 72, d_enemies 50,
  EGG / mDvd / snd / state / MSL 40), 288 in-place word patches (loop bounds 4 -> 8 ...), 692
  references, its own functions on top. Linked at build time (`tools/link_mod.py`,
  `linked/mod*.json`), loaded by `rt_mod.c`; its archive (`nsmbw-8p.arc`) is added to the disc.
- Moved data: the player tables live in its memory (0x8185xxxx, `MOD_*` in the runtime files).
- Our code built on it: 656 `mod_` / `mfn_` natives in hle_funcs.txt; `gm_mj_conv.c` (312);
  the "module's version" classes (daPyMng_c, daPyDemoMng_c, dGameDisplay_c, dGameCom,
  dMj2dGame_c / Header, dSaveMng_c, dInfo_c, the controller / player overrides, the world map
  and menu classes of parts 80-96); rt_gamesetup.c (setup scene, character select), rt_chars.c
  (roster), rt_charmdl.c, rt_title.c, rt_si.c (players 5-8 on GameCube ports), rt_disc.c, the
  online player map. ~50 runtime files mention it.
- The no-module path exists already: without `linked/mod.json`, `tools/recomp.py` writes
  `MOD_PRESENT 0` and the recompiled code has no `g_mod_on` branches.

## Stages

1. **A stock build that boots and plays.** Build without the module. Every native that
   replaces module code goes (the stock functions they shadowed run recompiled again - the
   native count drops by what was the module's); `rt_mod.c`, the archive on the disc, the
   `MOD_*` addresses and players 5-8 go. Check: title -> file select -> 1-1 with 1 and 4
   players, deterministic replays identical run to run.
2. **Menus on stock.** rt_gamesetup.c / rt_title.c against the game's own dScGameSetup_c
   (stock: Select Players 1-4, then the 4-card character select). Keep press 2 ->
   Singleplayer / Multiplayer -> File Select -> character select.
3. **Saves as JSON, our code.** The save manager reads / writes `nsmbw-save.json` into the
   stock save structures (rt_mod.c's converter already writes the module's JSON format, so
   existing saves keep working). Room for per-profile data (docs/PROFILES.md).
4. **Characters past the 4 bodies.** The roster stays a list separate from the 4 player slots.
   The extra bodies (Toadette, Purple Toadette, Orange / Black Toad) and their models come
   back in our own code (player model classes: gm_pf_family.c has them converted), models from
   the mod's archive as files of ours. Lives / coins / entry are keyed by character in the
   game - the roster has to fit that.
5. **The mod's options in our own code**, same settings.ini keys (later: a debug menu).
6. **Decompilation on stock.** The class work done on the module's versions (parts 61-102,
   117) redone on the game's own classes - closer to NSMBW-Decomp, so easier. Track A (the
   platform) is untouched by all this.

7. **The libraries.** The main program's 0x801A0000-0x80700000 is not the game's code but what
   it is built on (5,918 functions, 36% native on 2026-12-13). The plan (agreed 2026-12-13):
   - **Decompile, then keep and modernize like the game's code:** EGG (Nintendo's game
     framework: heaps, scenes, archives, the light textures, effects plumbing) and nw4r math.
     The math stays exactly the Wii's: game logic uses its results, and a PC math library
     would change them (the A/B and online sync between PCs depend on it).
   - **Decompile, then replace with PC code one piece at a time** (each replacement checked
     against the decompiled original): nw4r g3d (models, animation) -> a PC renderer and model
     loader (glTF later); nw4r snd (sound) -> a PC audio engine; nw4r lyt (menus, HUD) and
     nw4r ef (particle effects) with them. This is where PC formats (PNG, OGG, glTF) come in.
   - **Replace at the boundary, never decompile:** the Wii SDK (already: the renderer for GX,
     rt_wiimote.c for WPAD, rt_audio.c / rt_ax.c for AX, files for NAND, the OS / DVD HLEs) -
     its internals go as nothing calls them; MSL's harmless parts (memcpy, strings) swapped
     for the PC's, its libm kept exact (the same reason as nw4r math).
   - nw4r ut / db: ut as needed; db (debug) skipped.
8. **Readable code.** Register-exact natives are a middle form: they keep the PowerPC's
   registers and the Wii's memory layout so the A/B can prove them identical. The next form,
   class by class, still checked by the same A/B:
   - class layouts: a typed struct per class from how its fields are used (NSMBW-Decomp as a
     reference for names only - it has no license, so nothing is copied);
   - named fields instead of offsets (the compiled code must stay byte-identical: an easy check);
   - real signatures: arguments and return values instead of registers, with generated
     wrappers where readable code meets register-exact code;
   - then idiomatic code. The planned features (the player's ropes, power-ups and characters,
     the camera and online changes) are written on this form, not on the register-exact one.
   Layouts and field names can start on the finished modules (d_basesNP, d_enemiesNP) while
   stage 6 goes on in the main program.

Lost on the way and noted for later: online above 4 (until the new online design), the
module's own bug fixes (to check one by one in stage 1: the replaced d_enemies / d_player
functions are where they would be), the dummies (rev1_a only).
