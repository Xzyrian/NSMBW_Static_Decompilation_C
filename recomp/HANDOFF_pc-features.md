# HANDOFF: feature/pc-features (PC-side features from the user's list)

Branch `feature/pc-features`, from `main_working` 82017b4 (still the latest when pushed - the
merge of main_working is a no-op). Five commits, one per item, in the order asked, then this file.
Only the port's own code: no `runtime/gm_*.c`, no `out/`, no VERSION change.

| # | Commit | Item |
|---|---|---|
| 2 | 1c97efb | Version numbering: automatic in build_windows.bat |
| 3 | f0b667f | Volume: master / music / sound-effect sliders (host side only) |
| 4 | 6c8aec2 | Boot: the keyboard screen's 2 clicks like the console screen's |
| 5 | a853f30 | Wii Remotes off whichever way the game closes |
| 6 | (none)  | 4:3 mode: proposal only, below |

## rt_menu.c, rt_bootscreen.c

**What changed.**
- **Yes / No.** A newer version on the server no longer downloads by itself. The screen asks
  **"Update to version X?"**; nothing is downloaded before the answer (the worker thread waits:
  `UPD_ASK`, `update_answer`). Left / Right chooses, 2 / A confirms, 1 / B is No; Yes is chosen
  at first. For the first second the screen takes no button, so a 2 still being mashed through
  the boot can't answer it (seen in testing with 0.6 s).
- **No is remembered for that version** (my choice, as the prompt asked me to decide):
  `update/declined.txt` holds it. Later starts don't ask again for it; they show **"Version X
  skipped"** for 3 s with "2: Update now" (2 downloads it after all). A newer version asks
  again. Why: someone who chose to stay on a version isn't asked at every start, and the update
  stays one button away. Deleting `update/declined.txt` brings the question back. (Online still
  needs the host's version.)
- **Layout** (redone with the user during the session - see the screenshots they approved):
  headline at the top (the layout's own text box, the game's outlined font, `UPD_TEXT_Y` 118),
  then the content, then Yes / No (lowered a little), then a footer with "Current version X" at
  the right (raised into the panel's frame). **What changed** is in a white window that scrolls
  with Up / Down (scroll bar when it doesn't fit), dark text; under it only "6.0 MB to download".
  All small text is the game's **plain message font** (`mj2d00_MessageFont_32_I4.brfnt`, read by
  the PC from the disc folder - not from guest memory), drawn with only the letters' fill (the
  font's dark edge dropped: no outline); on the panel it is white with a soft shadow. The user
  asked, step by step: a larger font, a scrollable window for a longer message, a font other than
  the outlined one, no blue, a white box, no outlined text, no control hints (Yes / No and
  scrolling are obvious), "Current version", the size line only saying the size, the version
  raised and Yes / No lowered. The only
  hints left are for buttons that aren't on screen: "1: Skip (download it next time)" while
  downloading and "2: Update now" on "Version X skipped".

**Try it on Windows.** The screen only asks when the server has a newer version than the build:
build one that is older than what's on the server, e.g. `build_windows.bat --version 0.1.0`, and
start it. After "Hold the Wii Remote sideways": "Update to version 0.1.101?" (the server's current
notes, if any, in the window). Try Right (No), 2: the title starts, `game\update\declined.txt` says
0.1.101. Start again: "Version 0.1.101 skipped" for 3 s; press 2 during it: the download starts.
Delete `update\declined.txt` to be asked again.

**Verified (Linux, GL/llvmpipe, frames dumped):** a local range-capable HTTP server with a signed
0.2.0 (6 MB, a 9-line changelog): the question, scrolling, Left / Right, Yes -> download -> install
-> restart; No -> "Not updating" -> title, `declined.txt` written; the next start with it ->
"Version 0.2.0 skipped" -> title.

## 2. Version numbering (build.py, build_windows.bat

`build_windows.bat` now runs `build.py --auto-version` instead of `--ask-version`:
- **the same code** (a rebuild) -> the same number;
- **VERSION edited by hand** (and above the players') -> kept.

The last choice is `out/version_stamp.txt` ("<version> <fingerprint>"; out/ is never committed). By
hand: `build_windows.bat --version 0.2.0` (also remembered for this code, so the next automatic
build of changed code goes on from it) or `build_windows.bat --ask-version` (the old question).
VERSION is still the file the game is built from and is written as before; this branch doesn't
commit it.

**Try it:** double-click `build_windows.bat`: "Version of this build: 0.1.103 (automatic: the code
changed since 0.1.102)   (players have 0.1.101)". Run it again without changes: "... - the same
code as the last build".

**Verified:** the rules in a scratch copy (first use with the user's 0.1.102 > players' 0.1.101:
kept; same code: kept; changed: +1; players ahead: their number +1; VERSION edited by hand: kept;
no server: from VERSION; a CRLF checkout of the same code: same).

## 3. Volume (rt_audio.c, rt_ax.c, rt_sfx.c, rt_core.c, rt_menu.c, rt.h)

- `settings.ini`: `volume_master`, `volume_music`, `volume_sfx` (0-100, default 100), local to the
  PC in an online game (`setting_is_local`). Options on the title screen has three slider rows
  (Master Volume, Music Volume, Sound Effects Volume) before Controls: Left / Right in steps of 10,
  2 steps up (round to 0), heard at once; Save writes them, Cancel puts them back. The panel is a
  little taller (rows 22 px; it starts at y 176).
- **Host side only.** Nothing is written to guest memory: the AX mixer's output buffer, the AUX
  buffers and every PB stay exactly what the game computes. The PC's version of each output frame
  is kept beside it (`host_out`, by address, with a copy of the game's samples to check it is still
  current) and the audio DMA (`audio_tick`) plays that. All of it is `RT_LOCAL` (not in save
  states / rollback). At 100 / 100 / 100 the old path runs untouched.
- **Music vs sound effects:** all of NSMBW's music is streamed (Sound/stream/*.brstm: the courses,
  world maps, title, fanfares, course clear, death) and nw4r marks a stream voice in its PB
  (`is_stream`, AXSetVoiceType). Everything else is a sound effect: wave sounds and sequences of
  the sound archive. Its only BGM sequences (`SEQ_BGM_*_V`) play `BANK_BGM_NULL` - silent, the
  enemies' dance timing. So the split is clean. AUX returns (reverb, computed by the game on the
  CPU) are split by music's share of that AUX send in the frame (an approximation; reverb is mostly
  effects). The retro characters' own sounds (rt_sfx.c) count as effects.
- Gain = (percent / 100)^2 (perceptual steps).

**Try it:** title screen, 2, Options, down to Music Volume, Left: the title music gets quieter.
Save; restart: still set (settings.ini).

**Verified:** s_stock_quicksave, 70 s, `volume_music = 0` vs default, audio dumped
(`RT_AUDIO_WAV`): the title music is gone (RMS 2000-3200 -> 0 for every second of it), the boot's
click and the menu sounds stay (1200 = 1200, etc.); run.hash identical over all 2,481 fields. A
full-length check is in the hash table below. Options screenshot checked (GL).

## 4. "Hold the Wii Remote sideways" - the second 2 (rt_bootscreen.c, rt_lyt.c, docs/BOOT_SCREEN.md)

The two presses are a keyboard player 1's: 2 on the console's screen (the boot plays
`SE_SYS_BUTTON_SKIP`, 133, from fn_1_380 - found with `RT_SELOG=1`) and 2 on our "Do not hold your
keyboard sideways" screen, which was silent. Kept two presses; the second now plays the same sound
(`boot_kb_hold` gets the guest context from `hle_DoSceneChange` and calls
`SndAudioMgr::startSystemSe(133, 1)`), then waits 0.25 s so it is heard before the boot fades out.
With a Wii Remote as player 1 there is only the console's press, as before. Deterministic runs skip
the keyboard screen (`RT_BOOT_KEYBOARD=0` / RT_DETERMINISTIC), so no recipe changes.

**Try it:** keyboard as player 1 (the default), start the game: 2 on "Hold the Wii Remote
sideways" clicks, 2 on "Do not hold your keyboard sideways" clicks too.

**Verified:** `RT_BOOT_KEYBOARD=1 RT_SELOG=1`: SE 133 at frame 602 (the console's) and at frame
722 (ours), then the title.

## 5. Wii Remotes off on exit (rt_plat_win.c, rt_plat_linux.c, rt_os.c, hle_funcs.txt, docs/WIIMOTES.md)

The window's X / Alt+F4 already called `wm_shutdown` (IOCTL_BTH_DISCONNECT_DEVICE per remote,
2026-10-14). The user's logs show the reason it may have looked broken: a close logs
"[win] window closed" and, when no remote was found, nothing more - and other ways of closing
didn't disconnect at all. Now:
- **Every way out** goes through it once: WM_CLOSE (X, Alt+F4) -> `plat_quit`; the HOME Menu's
  **Wii Menu** (`OSReturnToMenu`, and `OSReturnToDataManager` = fn_801B3B40, HLE'd in rt_os.c: on
  a PC there is no system menu, so the game closes - before, the SDK asked IOS to launch the system
  menu and then panicked); the **console window's X / Ctrl+C** (`SetConsoleCtrlHandler`: the exe is
  a console program, and closing its console killed it without disconnecting); **Windows logging
  off / shutting down** (WM_ENDSESSION); **exit()** (`atexit`: rt_fatal); a crash (as before).
  Not on a restart (Save & Restart, an update): the new copy keeps the remotes.
- It runs on its own thread with a 3 s limit (a hung Bluetooth call can't keep the game open) and
  at most once, from any thread (InterlockedExchange).
- It always logs what it found: `[wm] closing: 2 Wii Remotes on this radio (2 open in the game)`,
  `closing: Wii Remote ... off -> ok` or `failed` + `(error N)`, or `closing: no Wii Remote
  connected`. If remotes still stay on, that log line says why.
- The crash path was already there (after the crash box); kept.

**Try it:** connect a remote, play, then close with the X, with Alt+F4, with the console window's
X, and with HOME > Wii Menu: the remote's lights go out each time; `game\nsmbw_log.txt` ends with
the `[wm] closing:` lines.

**Verified:** Windows build compiles (zig, x86_64-windows-gnu). No Bluetooth hardware here: the
disconnect itself is untested, as before.

## Shared-file changes

- `runtime/rt.h`: `plat_quit`; the volume API (`VOL_*`, `audio_volume*`, `audio_gain_q15`,
  `audio_volume_key`); `UPD_ASK` / `UPD_DECLINED` / `UPD_REFUSED` (appended to the enum),
  `update_answer`, `update_notes`.
- `runtime/rt_core.c`: three settings (`volume_*`) and their `setting_is_local` entries.
- `runtime/rt_lyt.c`: `boot_kb_hold(ctx, base)` (was `boot_kb_hold(void)`).
- `runtime/rt_sfx.c`: the retro sounds scaled by the effects and master volume (identical at 100).
- `runtime/hle_funcs.txt`: `OSReturnToMenu`, `fn_801B3B40` (after `OSFatal`, mid-file - away from
  the end where the decompile rows append). Regenerating changes only recomp_017 / 026 / 027 (their
  callers) and recomp_table.c.

## Hash checks (common environment, fresh nand/ per run)

Built main_working 82017b4 unchanged (`build_linux_clang.sh`) and this branch (clean
`build_linux_clang.sh`), each run in its own folder with a fresh `nand/`:

|---|---|---|---|---|
| s_stock_quicksave (2,400 s) | 130,849 fields | 131,248 | 130,849 | **0** |
| d_no_input (1,500 s) | 79,030 | 80,534 | 79,030 | **0** |
| s_stock_quicksave with `volume_master = 70`, `volume_music = 0`, `volume_sfx = 40` (final code, 1,200 s) | 130,849 | 75,218 | 75,218 | **0** |

The quicksave input ends near field 28,800; the runs go on far past it (the title's demos
afterwards). The audio of a `volume_music = 0` run lost the title music and kept the sound effects
(RMS per second, item 3).

Old baselines in runs/ were not used.

## 4:3 mode - proposal (no change made; the user decides)

**What it does today.** `settings.ini aspect_4_3 = 1` - **the default** - (Options "Aspect Ratio
4:3") makes the game fill a 4:3 window with gameplay and no letterbox. `0` is the game's native
16:9 (the console is told its TV is 16:9: SCGetAspectRatio = 1; anamorphic EFB). Where:
- `runtime/rt_aspect.c`: `hle_SCGetAspectRatio` (4:3 TV); **`mVideo::create`: the logical screen
  keeps its height (224) and narrows its width from 408.7 to 298.7** - so it shows *less playfield
  horizontally* than 16:9 (and than the Wii's own 4:3 letterbox, which shows the 16:9 playfield);
  three world <-> layout constants patched in guest memory (0x8042C58C/90/9C); the letterbox
  screen rectangle and ratio functions forced to full screen; a scissor hack for m2d layouts; the
  world map's two 3D screens enlarged; cutscene ortho screens rescaled; a `dGameCom::GetAspectRatio`
  override for one caller; and `aspect_camera_fix`: in fixed-camera rooms the camera is moved to
  follow the players horizontally (it writes dBgParameter_c / dBg_c every frame), because exit
  pipes at the sides would be off screen.
- `runtime/rt_core.c` (the setting, default 1), `runtime/rt_menu.c` (the Options row, which needs
  a restart; window sizes per aspect; the Controls / Online backgrounds), `rt_plat_win.c`
  (`picture_rect`, the default window sizes).

**Its problems.**
- **It changes what the game computes.** The camera's width decides when actors are created and
  deleted (enemies spawn at the screen edge plus a margin), what is culled, when autoscroll /
  camera limits apply and how the multiplayer camera zooms. 4:3 sees 27% less width, so enemies
  load later and closer, ones that would have been seen aren't, and the camera fix moves the camera
  itself in small rooms. It is gameplay, not presentation.
- **Multiplayer.** The multiplayer camera zooms out by height levels; with the width cut, players
  leave the screen sooner (and get bubbled / killed by the edge sooner). Online, the setting isn't
  per-PC (`aspect_4_3` is not in `setting_is_local`), so every player gets the host's - which is
  right for determinism but means a 16:9 player plays a 4:3 game when the host uses 4:3.
- **It is the default**, so every deterministic recipe, every baseline and every A/B so far runs in
  this non-original mode (any decompiled function is checked against the hacked camera).
- The patches are scattered constants and per-caller hacks (link-register checks, guest-memory
  writes of game constants); each new screen or cutscene can need another. TODO.md already records
  the user's verdict (2026-10-15): "4:3 must show more playfield vertically instead of zooming in
  (the current implementation is wrong)".

**Option A - remove it** (my recommendation). Keep only the game's own two modes: 16:9 and the
Wii's 4:3 TV mode (SCGetAspectRatio = 0: the game letterboxes the same 16:9 playfield itself).
Both use the same logical screen (408.7 x 224), so they should compute the same game (to confirm
with a hash run when it's done) - the option becomes presentation only and could even be per-PC online.
Work: delete the rt_aspect.c hooks except `hle_SCGetAspectRatio` (and RT_VPLOG if wanted) and
their hle_funcs.txt entries, `aspect_camera_fix` and its call in rt_menu.c; Options "Aspect Ratio"
becomes "16:9 / 4:3 (letterbox)"; make 16:9 the default. Because the default changes what the game
computes, **every baseline must be recorded again once** (the coordinator should merge it between
rows and announce it, like fix/3-tower). Small: about a day with the checks.

**Option B - define it properly:** "4:3 shows the same width as 16:9 and more height". The logical
screen would keep the width (408.7) and grow to 306.5 high. Work: the camera's zoom levels are
heights, so every zoom table and the multiplayer zoom would need a 4:3 version; zones shorter than
the new height show what's outside them (needs clamping or bars); actors spawn by the vertical edge
too, so it is still different gameplay - online it must stay the host's setting, and the
recipes / baselines need a decision (run both modes?). Layout, HUD and cutscene positions need the
same audit as today. Large: weeks, with a per-world playtest.

## CHANGELOG entry draft

```
## 2026-12-13 - Claude: automatic version, volume, boot click, remotes off

User's list (users ultimate list of ultimate changes.txt), the PC-side items:
- build_windows.bat picks the version by itself: the next patch number when the code changed
  (a fingerprint of what players download), the same for a rebuild; --version X / --ask-version
  by hand. (build.py)
- Volume: master / music / sound effects in settings.ini and Options. Host side only - guest
  memory untouched, run.hash identical. Music = streamed voices (all of NSMBW's BGM is BRSTM).
  (rt_audio.c, rt_ax.c)
- Boot: the keyboard screen's 2 plays SE_SYS_BUTTON_SKIP like the console screen's.
- Wii Remotes off whichever way the game closes: X / Alt+F4, HOME > Wii Menu (OSReturnToMenu now
  closes the PC port), the console window, Windows logging off, exit(); 3 s limit; logged.
- 4:3 mode: proposal only (HANDOFF_pc-features.md) - the user decides.
Hash checks: s_stock_quicksave and d_no_input identical to main_working 82017b4.
```

## Open items

- Windows: none of it has been run on Windows (it compiles). The Wii Remote disconnect needs real
  remotes; the log lines now say what happened.
- Item 1's keyboard: Left / Right / Up / Down on the keyboard are the remote's d-pad held
  sideways, as everywhere in our menus.
- Observed, not changed: `python3 tools/gm_prologues.py` on an unchanged main_working rewrites
  `runtime/gm_prologue.c` (drops entries such as fn_2_98430, fn_2_E2AD0) - the committed file
  doesn't match what the script generates now. I reverted it; the decompile workers / coordinator
  may want to look.
- 4:3: waiting for the user's choice (above).
