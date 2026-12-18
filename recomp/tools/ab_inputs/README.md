# A/B test inputs (instance 1's set, 2026-11-15)

> Running these on the user's PC instead of in a session: tools/ab_local (`ab_runner.py`; presets
> `qs`, `s1`, `d`, `goal`, `roy`, `tower` stop at a fixed field with `RT_DET_STOP`).

> **On stock (0.1.85+, the 8-player module removed):** the menus changed (Singleplayer goes
> through the character select), so the inputs below that play a level (a, c, e, hm, wm and the
> x_mixed set) reach the world map and stay there. b and d (the title, the attract demos) still
> work. For a level on stock: `s_stock_1-1.txt` (title, file select, character select, the world
> map, 1-1 played and cleared, ~24,000 fields in 420 s) and `s_stock_select.txt` (the same with
> more presses in the menus); both with the common environment below, no extra settings.
> `s_stock_quicksave.txt` (2026-12-03) is s_stock_1-1 and then a save: on the world map, Plus,
> down twice to Quick Save, 2 to confirm (dSaveMng_c::prepareSave and the quick save start), back
> at the title 2 through to the file select and the character select (loadQuickSaveData and the
> temp save start) - ~28,000 fields; it needs about 480 s of game frames. (The world map's menu
> only opens from 405 s: s_stock_1-1 holds right + 2 from 104 s for 300 s, and the menu waits
> for them to be let go.) No input here reaches startNandSave or the header-only save. s_stock_1-1 doesn't reach 1-1's goal on stock (Mario
> dies at the first Goombas, x ~1060): for the goal, the stock 1-1 input up to 88 s, then
> `90:004:200000` and a jump (`100`, 500 ms) every 0.8 s from 92 s, with
> `RT_TEST_POS=5500,4600,-480` (player 1 put near the end; the pole is at x 6704) - the goal, the
> course clear, the world map, 1-2 started in ~170 s. For an area entered by a pipe (the players'
> order into it): `RT_WARP=0,0,1,3` (1-1's bonus room). A pause in the course: add `93.3:0010:150,96.5:0010:150` (Plus;
> the next jump's 2 picks Continue). Speech bubbles: none of these inputs shows one - `RT_TEST_BUBBLE=frame,player,kind[;...]`
> shows them (dGameCom::showFukidashi; e.g. `5500,0,20;6200,0,1` in 1-2 after the stock 1-1
> input up to 88 s and `RT_WARP=0,1,0,255`). World-map sounds of kinds 2-6 (none of these
> inputs plays one): `RT_TEST_WMSE=frame,sound[;...]` (dWmSeManager_c::playSound at the map
> player; the world map's update runs from frame ~1,533 of s_stock_1-1 until ~6,200, e.g.
> `2000,30;2060,72;2120,78;2180,86;2240,107;2300,117`). The world map's self-tests
> (`RT_GM_SELFTEST=wmse,wmlib,wmconnect,wmenpath,wmcsv,wmdemo,wmenemy,scstage,wmscene,wmeffect`) run
> on the world map or at boot: s_stock_1-1 or s_stock_quicksave reach them. Code no input reaches: `RT_TEST_YOSHI=<color 0-3>`
> (player 1 starts every area on a Yoshi), `RT_TEST_WORLD=<1-9>` (that world's map whatever the
> save says), `RT_TEST_PLAYERS=<2-4>` (players 2..n in the game: the sub players walk) - inert
> without the variable; details in HANDOFF_wm-coverage.md. The menus: `RT_TEST_CHARSEL=<frames>` (player 1's
> character card steps through its 19 states), `RT_TEST_MENUS=<frames>` (opens the Star Coin
> screen, the continue and the world map's menu), `RT_TEST_FILESEL=<frames>` (the file select and
> the pairing screen step through their states, copy and delete included - on the run's own nand
> copy), `RT_TEST_LIVES=<n>` (every player starts each area with n lives: 1 makes a death a game
> over). Their wrappers are the classes' preExecutes: leave those out of an `orig:` list, or the
> hook doesn't run in the PowerPC run (HANDOFF_menu-*.md). The other menus and scenes: `RT_TEST_WINDOWS`,
> `RT_TEST_MODEMODEL`, `RT_TEST_MULTI`, `RT_TEST_RESULT`, `RT_TEST_STOCK`, `RT_TEST_SCENE`,
> `RT_TEST_WMMENU` (each opens or steps its screens; same rule for an `orig:` list), and
> `RT_TEST_PROGRESS=<1-9>` (worlds 1..n unlocked and 1..n-1 cleared in the save before the map
> loads; with `RT_TEST_WORLD=n`) - usage in each row's handoffs/HANDOFF_<row>.md. World-map actors: `RT_TEST_WMACTOR=<frame>:<profile>:<param
> hex>[:dx:dz[:arc]][;...]` (created beside the first Toad house; leave fn_2_16B4B0 out of an
> `orig:` list). Enemy spawns: `RT_TEST_EN10` .. `RT_TEST_EN19` (each row's HANDOFF); the bosses: their rows' course runs and `RT_TEST_SPAWN` (HANDOFF_boss-0N.md). The world map's hooks `RT_TEST_PROGRESS`, `RT_TEST_WORLD` and `RT_TEST_PLAYERS` run in dScWMap_c's create (fn_2_1B9E20): leave fn_2_1B9E20 out of an `orig:` list with them, or the PowerPC side skips the hook and the runs part at the map's creation. The world map's save progress (wm-progress-2): `s_stock_map_enter.txt` (s_stock_1-1 up to 64 s, then 2 every 2 s - enters the course the map player stands on); `RT_TEST_PROGRESS=<n>:<point>` starts the map player on that point, so a course is entered from the map with its sprites loaded (RT_WARP skips that): `RT_TEST_WORLD=1 RT_TEST_PROGRESS=2:7` World 1's tower, `:8` its castle (dScCrsin_c's boss effects, 0x80101F00); `RT_TEST_WORLD=n RT_TEST_PROGRESS=n+1` (the world and its tower cleared) runs the map's random course (dWmLib 0x800FCCA0) on Worlds 1, 3, 5; the manta: `RT_TEST_WMACTOR=2000:687:0:0:0:togezo`. The player's base class: `RT_TEST_PLBASE=<period>` (its queries on the live player every period frames; with RT_WARP for courses - HANDOFF_dol-player-base.md; leave fn_80046BB0, the hook's entry, out of an `orig:` list). Long
> verify lists: `RT_GM_VERIFY=orig:@<file>`. Baseline for these: the same binary with
> `RT_GM_VERIFY=orig:<the functions>`.

Each file is one `RT_AUTOPRESS` value (`seconds:mask:ms`, comma separated; with
`RT_AUTOPRESS_FRAMES=1` the seconds are game-frame seconds; masks are Wii Remote core bits in hex:
`100` 2, `200` 1, `800` A, `400` B, `0010` plus, `1000` minus, `8000` HOME, `004` / `001` the
d-pad, right / left with the remote sideways). Common environment:

    NSMBW_RENDERER=null RT_DETERMINISTIC=1 RT_DET_UNPACED=1 RT_BOOT_KEYBOARD=0 \
    RT_AUTOPRESS_FRAMES=1 RT_DET_HASH_LIVE=1 RT_DET_HASH=<out>.hash \
    RT_AUTOPRESS="$(cat <file>)" ./nsmbw_clang . <extracted>

with a fresh copy of the pristine `nand/` per run. Extra settings per input:

| input | file | extra |
|---|---|---|
| a - 1-1 played (runs right, jumps every 1.3 s: deaths, restarts, stomps, coins) | `a_1-1.txt` | - |
| b - the title's demo plays (mask 1 never leaves the title) | `b_title_demos.txt` | - |
| c - 4-1 played | `a_1-1.txt` | `RT_WARP=3,0,0,0` |
| d - no input (the attract demos) | `d_no_input.txt` | - |
| e - the 1-1 clear (instance 2's) | `e_1-1_clear.txt` | `RT_TEST_POS=2700,6640,-560` |
| hm - 1-1 with the HOME menu and the pause menu opened four times | `hm_home_pause.txt` | - |
| wm - the 1-1 clear, then the world map's menu, HOME, d-pad | `wm_world_map.txt` | `RT_TEST_POS=2700,6640,-560` |

Compare two builds' `.hash` files line by line (field, -, hash) over the shorter length; any
differing field is a difference. A run of 640 s wall time gives about 28,000-55,000 fields.

## More inputs (instance 2's set, 2026-11-18)

Picked by function coverage: a coverage build (every recompiled function's entry counted) ran
every regular / tower / castle / airship stage with input a's pattern and with `x_mixed.txt`,
plus one level entrance of each type; these eight add the most functions the seven above don't
reach (about 1,440 more, +20%, including 72 of the converted-but-off player / camera functions).
`x_mixed.txt` holds right and runs in segments (run / fireball), jumps of varied length every
1.3 s, ground pounds (down in the air), shakes (spin, propeller) and presses up (doors, vines).
`RT_WARP` here starts at a given area and entrance (4th / 3rd number), so pipe / door / vine
exits are played from the start. "powerup" edits the copied `nsmbw-save.json` before the run:
`sed -i 's/"powerup":"[a-z]*"/"powerup":"fire"/g'` (all characters). Runs of 240 s.

| input | file | extra |
|---|---|---|
| f1 - 6-6 with fire | `x_mixed.txt` | `RT_WARP=5,5,0,0`, powerup fire |
| p1 - 1-5 from area 1, entrance 2 (type 21) | `x_mixed.txt` | `RT_WARP=0,4,1,2` |
| p2 - 1-tower (1-22) from area 1, entrance 1 (type 23) | `x_mixed.txt` | `RT_WARP=0,21,1,1` |
| p3 - 1-20 from area 2, entrance 8 (type 15) | `x_mixed.txt` | `RT_WARP=0,19,2,8` |
| p4 - 2-tower (2-22) from area 2, entrance 0 (type 27, the boss room) | `x_mixed.txt` | `RT_WARP=1,21,2,0` |
| p5 - 1-2 from area 1, entrance 1 (a pipe) | `x_mixed.txt` | `RT_WARP=0,1,1,1` |
| s1 - 7-2 | `x_mixed.txt` | `RT_WARP=6,1,0,0` |
| s2 - 3-3 | `x_mixed.txt` | `RT_WARP=2,2,0,0` |

## Regression recipes (fix/stage6-regressions, 2026-12-12)

`s_stock_to_course.txt` is `s_stock_1-1.txt` cut before 87 s: title, file select, character
select, the world map and 1-1 started (frame ~5,220) - with `RT_WARP` that start is the warped
course, and then no input. `RT_TEST_PEEK="<frames>;<spec>[,<spec>...]"` (rt_det.c, inert without
it) logs words every <frames> game frames ("peek" log): a spec is a hex address, `*<pointer
address>+<hex offset>` (a word of the object the pointer points at) or `#<vtable>@<hex offset of
the vtable pointer>+<hex offset>` (the first object in MEM1 with that vtable); `:f` prints a float.

| recipe | input | extra | what to look at |
|---|---|---|---|
| Roy's castle (2-castle, the boss room; the wall's rumble must stop) | `r_castle_roy.txt` (s_stock_to_course, right 9 s from 89 s, a jump every 1.3 s from 100 s) | `RT_WARP=1,23,1,1 RT_TEST_POS=5400,2200,-1590 RT_TEST_PEEK="20;*8042A008+14:f,*8042A008+38"` | dQuake_c's second channel's target (`+0x14`) is 2 from frame ~6,420 (the walls move) and must drop to 0 at frame 6,573 (OBJ_ROY's timer, fn_2_60090): `frame 6620: ...=0`. Before the fix it stayed 2 (the shake never ended). Strict A/B: native vs `RT_GM_VERIFY=orig:@<the stage-6 list>` |
| 3-tower, the first rotating block (fixed, HANDOFF_fix-3-tower.md) | `s_stock_to_course.txt` | `RT_WARP=2,21,0,0 RT_TEST_POS=5620,700,-4850 RT_TEST_PEEK="10;8154B804+AC:f,8154B804+B0:f,#80955DF0@60+104,#80955DF0@60+3E4"` | player 1's y (`8154B804+B0`) lands on the block's top bar (-4865 at frame 5,640) and rides it as it swings ±45° (between -4850 and -4917); the cage's shape list (`+3E4`) is 0x809971B0. Before the fix: 0x809971C8, and he fell through to the floor (-5184 at frame 5,720) |
| 3-tower, climbing past the first rotating block | `t_tower_climb.txt` (s_stock_to_course, then right 0.47 s at 95 s and a jump at 102.083 s) | `RT_WARP=2,21,0,0 RT_TEST_POS=5620,700,-4850 RT_TEST_PEEK="10;8154B804+AC:f,8154B804+B0:f"` | player 1 rides the block to its top corner as it tilts and jumps up through the one-way ledge in the ceiling gap above it: on the ledge at (679, -4768) from frame 6,170 on (the chamber of the second block). Before the fix he never got onto the block |

## Recorded play (instance 2, 2026-11-19)

Inputs a person plays, for what the scripted ones can't do (Yoshi, water, vines, bosses ...):
`tools\record_play.bat NAME` copies the game's starting state (`nand`, `settings.ini`,
`wiimotes.ini`, `profiles.json`) to `game\recordings\NAME\start\` and starts the game in
deterministic mode with `RT_REC=game\recordings\NAME\input.rec` (the keyboard's buttons per video
field, "field mask" in hex where they change) and a memory hash every 60 fields (`check.hash`).
Keyboard only, no save states, not online, not the PC port's Options / Controls menus.

Replay: a fresh copy of `start\`, then the common environment with `RT_REPLAY=<input.rec>` in place
of `RT_AUTOPRESS`. A replay hashed with `RT_DET_HASH_EVERY=60 RT_DET_HASH_LIVE=1` gives the same
`check.hash` as the recording (field and hash columns) - that's the check that it plays the same
game; then it is an input like the others (instance 2's bench names them `r_NAME`).
