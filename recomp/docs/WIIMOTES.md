# Wii Remotes (up to 4 real ones)

## For the player

**Pair once:** Options > Controls > **Pair Wii
Remotes**, then press the red **SYNC** button in the remote's battery compartment. The game pairs
it with the PC "for good": the remote stores the PC like it stores a Wii. Do this for each remote
(the pairing keeps looking until you choose **Stop Pairing** or leave with 1).

**After that:** just press any button on the remote - it connects to the PC by itself (also after
a reboot), and the game picks it up. No Windows Bluetooth settings needed. A remote takes the next
free player slot when it connects.

**Closing the game** switches the remotes off (their Bluetooth link is dropped; they stay
paired), however it is closed: the window's X, Alt+F4, the HOME Menu's **Wii Menu** (the game's
own way to quit), closing the console window or Ctrl+C there, Windows logging off or shutting down,
a fatal error, and after a crash. Not on a restart (Options' Save & Restart, an update): the new
copy keeps them. `nsmbw_log.txt` says what happened: `[wm] closing: 2 Wii Remotes on this radio
(2 open in the game)`, then `closing: Wii Remote ... off -> ok` (or `failed` with the error), or
`closing: no Wii Remote connected`.

- Use the **SYNC** button. A remote that can't be paired (or one in 1+2 mode) is still connected
  for the session - the dialog says so.
- A remote paired the old way in Windows' Bluetooth settings: press its SYNC button while the
  dialog is pairing and it is paired again properly.
- **Forget:** select a player's row and press 2: the game forgets that remote and Windows forgets
  the pairing.

**Player slots:** a remote that connects takes the **next free player slot** (the lowest one
without the keyboard or another remote); when it disconnects, the slot is free again. Positions
aren't remembered - only which remotes are paired (they reconnect with any button). In Controls,
select a player and press **Left/Right** to change its controller for this session: None,
Keyboard or one of the known remotes; taking one another player has swaps the two, and a remote
set to None sits out (no lights) until it disconnects or is picked again. The keyboard is always
some player's (player 1 at first; this one *is* remembered) - it can be moved, not removed, so
keyboard + 3 remotes works (a 4th remote gets no slot while the keyboard has one). While player 1's slot has nothing connected, the keyboard also drives
player 1 (the game's own menus only listen to player 1). `wiimotes.ini` (next to `settings.ini`):
`keyboard = N` and `known = <address>` per paired remote (older files with `slotN = ...` are
converted).

**Lights** show the player number:

| Player | 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| Lights | `1000` | `0100` | `0010` | `0001` |

(Until 2026-12-01 the 8-player mod had players 5-8 too, on two neighbouring lights; it was
removed - docs/STOCK.md.)

## How it works

| Piece | File |
|---|---|
| Real remotes on Windows: up to 8 HID devices (4 of them in player slots) (057E:0306 / 0330), each with a reader and a writer thread; its Bluetooth address from the HID serial number string | `runtime/rt_plat_win.c` (`plat_wm_*`) |
| Pairing (SYNC button; PIN = the PC's Bluetooth address, reversed): Windows Bluetooth API (`bthprops.cpl`, loaded at runtime); remembered remotes that are neither connected nor authenticated are removed; inquiry for "Nintendo RVL-CNT-01(-TR)"; a PIN without 0 bytes goes through `BluetoothAuthenticateDevice` (one WCHAR per byte, as Dolphin); a PIN **with** a 0 byte can't (the text ends there - error 1244; the user's PC address ends in :00), so `BluetoothAuthenticateDeviceEx` + a `BluetoothRegisterForAuthenticationEx` callback answering with the binary PIN, on its own thread with a 20 s limit; then `BluetoothEnumerateInstalledServices`; HID service switched on (also when pairing failed: the remote then works for the session) | `runtime/rt_plat_win.c` |
| Slots (keyboard / remote / none), memory, lights, each slot's buttons for the game (`remotes_game_buttons`) | `runtime/rt_remotes.c` |
| The game's 4 Wii Remotes (WPAD channels 0-3): WUD (the layer under WPAD) is native, so their HID reports go straight to WPAD - no Bluetooth stack, L2CAP or HCI (since 2026-10-16); keyboard remotes are emulated, real ones pass straight through | `runtime/rt_wiimote.c` |
| SYSCONF BT.DINF holds the 4 emulated remotes (registered + active, so remote i = channel i); patched at boot | `runtime/rt_ios.c`, `tools/make_nand.py` |
| GameCube controller ports (serial interface): always empty | `runtime/rt_si.c` |
| The dialog | `runtime/rt_menu.c` (`controls_draw` / `controls_input`) |
| Remotes off when the game closes: `IOCTL_BTH_DISCONNECT_DEVICE` (0x41000C) on the radio with each remote's address - the remote powers off when its link goes. On its own thread, at most 3 s (a Bluetooth call that hangs doesn't keep the game open), once whichever way the game closes: `plat_quit` (WM_CLOSE via `plat_pump`, `hle_OSReturnToMenu` in rt_os.c), `console_ctrl` (SetConsoleCtrlHandler), WM_ENDSESSION, `atexit` (exit(): rt_fatal), `crash_filter` | `runtime/rt_plat_win.c` (`wm_shutdown`, `plat_quit`) |

**Player numbers:** the game's player p is Wii Remote channel p (its `dRemoconMng_c` keeps a
connection per player; the connection's +4 is its channel), so slot n = player n. The remotes
connect one at a time in slot order (each after the one before has been in for 30 frames).

**A real remote taking over a channel:** a channel first connects as an emulated remote, then
the real remote takes over its HID reports (`real_attach`, rt_wiimote.c). WPAD reads calibration
and extension data from a remote while it sets the channel up; a read the emulated remote is
still answering is finished before the real one takes over - cut off, WPAD waits for the rest
forever and the channel stays busy (`WPADProbe` -2), so the game never sees that player. (Found
2026-12-01: the 8-player module's connection code used to disconnect such a remote, which hid
it; the game's own code doesn't.)

**SI note:** SITransfer holds a port's first transfer until "last transfer + delay"; the system
time is negative early on here (low memory 0x800030D8 = -1 high word), which put that a minute
ahead - the type probes waited ~70 s. `hle_SITransfer` treats a port that never transferred as
long ago.

## Testing (Linux, headless)

- `RT_FAKE_WM=n` - n pretend remotes (addresses AABBCC00000i) that answer like real ones;
  `RT_FAKE_WM_SCRIPT="remote:frame:buttons hex:frames,..."` presses their buttons,
  `RT_FAKE_WM_GONE="remote:frame,..."` takes one away, `RT_FAKE_WM_PAIRED="frame:remote,..."`
  pretends it was just paired. Their lights are logged (`[fakewm]`).
- `RT_BTN_TRACE=1` - logs each slot's buttons for the game when they change.
- `RT_CONTROLS_AT=frame` - opens the Controls screen at the title.

Verified 2026-12-01 (game's own 4-player code, headless): keyboard in slot 1 + 4 fake remotes ->
remotes in slots 2-4 (lights 0100, 0010, 0001), the 4th "no player slot (all taken)"; the game's
Select Players (4) and character select: players 2-4 join on their remotes (Luigi, the two
Toads), Start Game, 1-1 with four players.

Verified with the 8-player module (before 2026-12-01): 8 remotes -> players 1-8 in order (CHAN_0-3, then
CHAN_GC_0-3), lights 1000 ... 1001; a remote leaving -> "Remocon Shutdown"; multiplayer
character select: players 2 (remote) and 5, 6 (GC ports) join, move and choose; the Controls
screen; slots: keyboard in slot 3 with remotes in 1, 2, 5, 6; keyboard in slot 2 (its presses reach slot 2
only, the title's "2" still reaches player 1), a paired remote taking the first free slot,
Left/Right cycling and swapping. **Not verified:** real Bluetooth pairing and real remotes on Windows (no hardware here).
