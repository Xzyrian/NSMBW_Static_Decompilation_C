# Mods

A mod is a folder in the game's `mods/` folder. The game itself only has the loader: it finds the
mods, puts their files on the disc and loads their code (`runtime/rt_mods.c`). The Mods menu is a
mod like any other, from the ModLib project; without it, `mods/mods.toml` can be edited by hand.

    game/mods/
      mods.toml              the order (first = most important) and which are off
      my-mod/
        mod.toml             what the mod is
        files/               the disc's files/ again: Stage/01-01.arc, Layout/..., Sound/...
        textures/            HD textures, named as Dolphin names them
        plugin.dll           code

A mod needs at least one of `files/`, `textures/` and `plugin.dll`. A new mod is on, after the
others. Changes count from the next start of the game.

## mod.toml

Every line is optional.

    id = "my-mod"                    # the folder's name if left out
    name = "My Mod"
    version = "1.0"
    authors = ["Somebody"]
    description = "What it does."
    api = 1                          # the mod API the code needs
    requires = ["other-mod"]         # ids: doesn't run without them
    conflicts = ["third-mod"]        # ids: doesn't run together with them
    safe_start = true                # for mod managers, see below
    personal = true                  # changes nothing of the game: the other players of an online game don't need it
    source = "https://github.com/me/my-mods"     # where a mod updater finds new versions: a git repository
    source_folder = "dist/my-mod"    # the ready-made mod's folder in it (left out: the whole repository)
    source_branch = "main"           # left out: the repository's default branch

## Files

A file replaces the disc's file of the same path (upper and lower case are the same), whatever its
size, or is added. Where two mods have the same file, the one that comes first in the order wins.
The new file list is made at start (`rt_disc.c` overlay), so the game finds everything by its path
as usual. Left out: `rels/`, because the game's code is in the exe.

A folder named like an archive of the disc changes only what is in it. This adds a picture to the
item menu, and any number of mods can each add their own:

    files/Layout/stockItem/stockItem.arc/arc/timg/im_new_00.tpl

A mod can also be one `.arc` file right in `mods/`, as mods for the Wii game have it: an archive with
the disc's folders (`Layout/`, `Object/`, `Stage/` ...) in it. One with code for the Wii game
(`rels/`, `code/`) doesn't run: that code can't work here, and its files alone would not fit the game.

The Wii's limits still hold: a file has to fit the memory the game sets aside for it.

## Code

`plugin.dll` exports `nsmbw_mod_init` and uses what the game hands it: `runtime/mod_api.h` says
what there is. API 1 has a screen in the Options menu, drawing, the game's memory, a call every
frame, and managing the mods. API 2 adds hooks.

### Hooks

A hook is a function of the mod that gets the calls of a game function: it can look at and change
the arguments, run the original or not, and change the result.

    static const mod_host *host;
    static void fire_ok(void *user, mod_call *call) {
        host->original(call);
        if (host->result(call)) host->log(user, "a fireball");
    }
    /* in nsmbw_mod_init */
    host->hook(self, host->find("isFireBallEnable__19daFireBall_Player_cFiQ219daFireBall_Player_c12CreateKind_e"), fire_ok, self);

- Names are those in `config/symbols.txt` and `config/d_...NP/symbols.txt`; an address works too.
- Several mods can hook the same function: the first in the order runs first, and its
  `original` runs the next one's.
- Hooks are added in `nsmbw_mod_init` only. A mod that fails to start leaves none behind.
- API 9: a mod can run the game field by field (`session_start`), which is what online play needs.
  - The mod gives every player's buttons for each field, and can go back up to 48 fields and run them again. The same
    exe, mods, NAND files and buttons then give the same game on two PCs, to the last byte; `state_hash` checks it and
    `session_print` says what to compare before starting. One of these is the picture's shape: two PCs that booted with 16:9
    and 4:3 are different games already, unless one loads the other's whole state.
  - A mod that changes nothing of the game, such as one that only shows something on this PC, says `personal = true` in its
    mod.toml. `session_print` leaves it out, so one player can have it on without the others. It doesn't count for a mod with
    `files/`, hooks or `keep_state`.
  - `keep_state` makes a mod's own variables part of the game's state, so they go back with it. A mod that changes the
    game by variables of its own needs it to work online. `game_memory` is part of it by itself.
  - Fields that run again call `on_frame` only for mods that use `keep_state`. Hooks always run. So **a mod that changes the
    game from `on_frame` must call `keep_state`**, also when it has nothing of its own to keep: without it, its changes are
    missing after the game went back.
  - `buttons`, `key`, `typed`, `mouse` and `local_buttons` are this PC's: in a session (`session_state`) nothing of the game may depend on them.
  - A whole state (`state_data`, `state_set`) is for a player who joins midway. It holds the game's stacks, so **who sends
    one can run any code on the PC that loads it**: only take one from someone the player chose to play with.
  - How it works: `runtime/rt_session.c`.
- API 8: a mod can draw over the running game and be used with the mouse and the keyboard, as an editor needs:
  - `add_overlay` calls a function of the mod for each picture; it draws with the same functions as a mod's screen, and with
    `make_image` (a picture from memory), `image_part` (a part of it) and `plain_text` (a font that can be read when it is small).
    Drawing functions, `make_image` and `drop_image` are for the draw thread only, so only for such a function.
  - `mouse`, `key`, `typed` and `buttons` say what the player does. With `take_input` the game itself gets none of it.
  - `read_disc` reads a file of the disc (with the mods' files in it), `free_disc` gives it back.
  - `game_memory` is memory the game's own functions can use; it stays as long as the game runs.
  - `call_f` calls a game function that also takes or returns floating point numbers.
- API 7: `MOD_PIXEL(2.5)`, a filter's pixel size that isn't whole. With such a filter the internal resolution goes up
  to the next one at which its pixels are all the same size (2.5: 2x, 4x, 6x, 8x).
- API 6: `add_palette_filter`, the same with only the colours of a palette, chosen by brightness.
- API 5: `add_filter` draws chosen 3D models with big pixels and other colours. It gives a colour; every
  material whose konst colour 0 is that gets the filter. OpenGL only, `runtime/rt_gxgl.inc` (flt_draw).
- API 4: what a mod updater needs. New versions wait in `mods/.new` and take their place at the next
  start, before anything is loaded; the version before stays in `mods/.old`.
- API 3: `share` and `shared` let mods find each other, such as a menu that lists what others add.
- Where a native file calls one of its own static helpers instead of the `hle_` function, the hook
  doesn't get that call.
- How it works: `runtime/rt_modhook.c`.

A plugin is a normal program part with everything your account can do on the PC. Only use ones you trust.

## When something goes wrong

- The game crashed while starting with mods (before about 10 seconds): the next start runs only the
  mods with `safe_start = true`, so the Mods menu can turn the bad one off. If that one crashes too,
  the start after it runs none.
- `mods = 0` in `settings.ini` starts without mods.
- `nsmbw_log.txt` has a `[mods]` line for each mod that is on, and why another isn't.
- Deterministic runs (recordings, the A/B tests) have no mods, unless `RT_MODS=1` is set.
