# Back to stock: removing the 8-player mod (plan, 2026-12-01)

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

Lost on the way and noted for later: online above 4 (until the new online design), the
module's own bug fixes (to check one by one in stage 1: the replaced d_enemies / d_player
functions are where they would be), the dummies (rev1_a only).
