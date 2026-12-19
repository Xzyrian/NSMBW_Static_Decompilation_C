# Controls: keyboard, controllers, and how a press reaches the game

(Wii Remotes: docs/WIIMOTES.md.)

## For the player

**Controllers** - Xbox, PlayStation 3/4/5, Switch Pro and most USB / Bluetooth gamepads: plug it in
(or pair it in Windows' Bluetooth settings) and press a button; the game can already be running.
The first controller plays **together with the keyboard**, so it is player 1 straight away. The
next ones take the next free player slots. The Options menu (F1, or - and + together on any
controller or Wii Remote; it pauses the game) > Controls shows who has what; Left / Right on
a player changes it (Keyboard, Keyboard + controller, a controller of its own, a Wii Remote, None).

| Game (sideways Wii Remote) | Controller | Xbox | PlayStation | Switch Pro | Keyboard |
|---|---|---|---|---|---|
| move | d-pad, left stick | | | | arrows |
| 2: jump, select | lowest face button | A | Cross | B | X |
| 1: run, fireball, back | left and right face buttons | X, B | Square, Circle | Y, A | Z |
| shake: spin jump, pick up, propeller | top face button, right shoulder, right trigger | Y, RB, RT | Triangle, R1, R2 | X, R, ZR | C |
| A: bubble (multiplayer) | left shoulder | LB | L1 | L | A |
| B | left trigger | LT | L2 | ZL | S |
| + (pause) | Start | Menu | Options | + | Enter |
| - | Select (PlayStation: also the touchpad) | View | Share / Create | - | Shift |
| HOME | Guide | Xbox | PS | HOME | Home, H |
| tilt the remote | right stick left / right | | | | Q, W |

**The Options menu** - **F1**, or **- and + together** on any controller or Wii Remote, anywhere in
the game: the game pauses under it. Display, window size, resolution, texture filtering, aspect
ratio, the volumes and **Controls**; Cancel / Save (or 1, F1, - and + again: back to the game as it
was). The game's own screens are as on a Wii: nothing of the port's is drawn on them.

**Change Buttons** (Options menu > Controls): pick an action, 2, then press the new key or button (it
waits 5 seconds). The key or button is then only on that action; an action left without any takes
the old one. "Default buttons" resets the column. One layout for all controllers.

**Tilt**: the platforms, cannons and lights that follow the remote's tilt follow the right stick:
all the way = 90 degrees, as the remote held upright. Let go = level. Q / W tilt it half way (45
degrees). Triggers would have left one hand less for running; with Change Buttons they work too
(Tilt left = LT, Tilt right = RT: also as far as they are pressed).

settings.ini: `controllers` (0 = off), `controller_deadzone` (percent the stick has to move, 45),
`controller_rumble`, `controller_background` (1 = also while another window is in front),
`raw_input` (0 = read the keyboard through the window's messages: for a key remapping tool that
raw input goes past), and `key_<action>` / `pad_<action>` for changed buttons. `wiimotes.ini`:
`controller = keyboard` / `own` (does the first controller play with the keyboard).

A pad SDL doesn't know gets a guessed layout (put it right with Change Buttons), or put the
community's `gamecontrollerdb.txt` (github.com/mdqinc/SDL_GameControllerDB) next to nsmbw.exe.

Not there: the Nunchuk layout. The game reads a Nunchuk through the remote's extension port, which
the emulated remote doesn't have (rt_wiimote.c answers "no extension"); everything it does is on
the sideways layout, so it would only add work, not a way to play.

`nsmbw_log.txt`: `[pads] connected: Xbox Series X Controller (045E:0B12)`, `[remotes] ... -> player
slot 1, with the keyboard`.

## How a press gets to the game

| Step | Where |
|---|---|
| The device tells us: keyboard - raw input on its own thread; controllers - SDL2 on its own thread, every ms; Wii Remotes - a reader thread per remote. The game thread plays no part | rt_plat_win.c, rt_pads.c |
| What it does: key / button -> action -> the sideways remote's button | rt_bind.c |
| The change is queued, per device and button | rt_input.c `input_source_change` / `_set` |
| A video field starts (60 a second): `plat_pump`, then `input_field` decides every device's buttons for this field - **one value**, which the game, recordings (`det_field`) and our menus all use | rt_hw.c, rt_input.c |
| The player slot's emulated remote sends a report with them, twice, before the field's retrace | rt_hw.c, rt_wiimote.c |
| The game samples its pads (`mPad::beginPad`) 0.5 ms into the field, plays the frame and draws it; the picture is copied out and shown at the start of the next field | game, rt_gx*.c |

**No press is lost.** A field shows a button's next queued change, so a key that went down and up
between two fields is down for one, and it stays down until the game has sampled its pads with it
(`mPad`'s own counter): a slow frame takes two fields or more and samples once. Let go and pressed
again in between, the game sees it go up first. At most 4 changes per button wait (after a long
stall only the last two presses are played back).

**Two things cost a whole field each** until 2026-12-15, and are worth knowing:
- KPAD, the SDK's pad library, keeps the newest report back until another one comes after it
  (`KPADRead`, fn_801ED3C0: "count - 1 samples"). With a report every 10 ms the press always missed
  the sample at the field's start. Hence *twice* (`flush_report`).
- The report went out after the retrace, up to 0.5 ms later: a race with that same sample.

In `RT_DETERMINISTIC=1` runs (recordings, the A/B inputs) both are left as they were
(`input_early`): those files play with the timing they were made with.

The word of buttons (rt.h `INPUT_*`): bits 0-15 the remote's, bit 16 the shake, bits 17-22 the tilt
(signed).

**What is left**, at 60 fields a second: on average half a field until the next one starts (8.3 ms,
the game runs on whole fields), and one field in which the game plays and draws the frame and waits
for the retrace to show it (16.7 ms, as on the Wii). Then Windows: a window is composed by the
desktop (up to one refresh of the screen); the game doesn't wait for vsync itself, and the render
thread shows a frame within a millisecond or two of getting it (a queue forms only when the PC can't
keep up, at most 2 frames).

## SDL2

| | covers | costs |
|---|---|---|
| **SDL2 GameController** (chosen) | Xbox, PlayStation (USB and Bluetooth, without extra drivers), Switch Pro, hundreds of generic pads by its layout list; hot-plug, rumble, player lights; Windows and Linux | one DLL (1.6 MB, zlib licence; downloaded by build.py from SDL's release, checksum pinned: tools/fetch_sdl.py); its own idea of focus and windows (kept out: our thread, our focus check) |
| XInput | Xbox pads only, at most 4 | nothing to ship; PlayStation / Switch pads need Steam or DS4Windows |
| Windows.Gaming.Input / GameInput | Xbox, many others on new Windows | C++ / COM, Windows 10+, PlayStation support partial |
| HID by hand (as the Wii Remotes) | what we write | a driver per family: what SDL already is |

`SDL2.dll` is loaded at run time (rt_pads.c): missing, the game runs without controllers. SDL 3 has
the same API under new names; nothing here needs it.

## Measuring

`RT_INPUT_TRACE=<file>` follows every press (also on Windows, with real keys; as a line in
settings.ini: `RT_INPUT_TRACE = C:\trace.txt`): a line per press (when it was handed to the game,
when the game saw it, when the picture was shown) and a summary in the log every 100 presses.

Without a person (Linux and Windows): `RT_KEY_SIM="seed:count:shortest ms:longest ms:gap
ms[:button hex][:start frame]"` presses a key at random times from a thread of its own,
`RT_STALL="every:ms[:where]"` slows every n-th field (0: the game thread, 1: inside plat_pump).

Other tests (Linux): `RT_KEYS="frame:key hex:frames,..."` (real keys through rt_bind.c),
`RT_UNFOCUS="frame:frames"`, `RT_FAKE_PAD=n` with `RT_FAKE_PAD_SCRIPT="pad:frame:input:frames[:%],..."`,
`RT_FAKE_PAD_AT`, `RT_FAKE_PAD_GONE` (SDL virtual controllers, rt_pads.c), `RT_KEY_SIM_WM=1` (RT_KEY_SIM
on a pretend Wii Remote), `RT_BTN_TRACE=1`, `RT_CONTROLS_AT=frame`.
