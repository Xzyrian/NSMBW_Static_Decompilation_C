# HANDOFF: stage 6, lib-snd (nw4r snd, the sound engine)

Branch `stage6/lib-snd`, from main_working a5dfcd8 (still the tip when this was written: nothing to merge).

**STATUS:** done. Strict A/B on the user's PC (job lib-snd-1): identical on all nine runs.

## Extents

E2 **0x802605D0-0x802856F0** (nw4r snd): 849 functions, 432 already native (gm_nw4r_g3d.c's bulk conversion of the library). The other **417** are now native in the new **runtime/gm_nw4r_snd_core.c**; none stay recompiled.

How the range was found: the symbol map's nw4r::snd names (BasicSound 0x80266250 .. Voice_SetADPCMLoop 0x80281950) sit between g3d's last function (fn_8025FE30, ends 0x802605CC; G3dInit at 0x8025EEB0) and ef (fn_802856F0 calls into ef at 0x802945E0; nw4r::ef::Effect's constructor at 0x80285810). The first function, fn_802605D0, builds the AX manager's arrays (its static init at 0x80260860; fn_80260950 calls AXFXGetHooks); the last, fn_80285660, is a 16-bit biquad / IIR step (snd). The row's estimate (~760 / ~380 native / ~377 to do) was low by 89.

The symbol map names few functions here (23 of 849) and NSMBW-Decomp has no nw4r snd source, so the sections of gm_nw4r_snd_core.c are the class of the last named function at or before each block (nw4r snd's objects are linked file by file in the order of their source files' names, which matches the named functions' order): an unnamed function's class is by address, not proven.

| extent (first-last function done) | class (by the named functions around it) | functions |
|---|---|---|
| 80260800-80262DB0 | before AxVoice_SetADPCM: the AX manager, the aux effects' hooks, the voices' DSP setup (by use) | 23 |
| 80262E90-80265FB0 | nw4r::snd::detail::AxVoice (and the files after it up to BasicSound) | 19 |
| 80267300-802728D0 | nw4r::snd::detail::BasicSound (and the files after it: the channels, the heaps, the MML / sequence players by use) | 187 |
| 80272A80-80272C00 | nw4r::snd::detail::SeqSound | 5 |
| 80272E30-802753E0 | nw4r::snd::SeqSoundHandle (and the files after it) | 32 |
| 80275560-80275750 | nw4r::snd::SoundActor | 8 |
| 80275780-8027A150 | nw4r::snd::SoundArchive (the archive, its file reader and loader, the archive player) | 20 |
| 8027A200-8027B0C0 | nw4r::snd::SoundHandle (the sound heap, by use) | 24 |
| 8027B2E0-8027F440 | nw4r::snd::SoundStartable (the sound system / thread, the stream player, by address) | 43 |
| 8027F890-802810A0 | nw4r::snd::detail::StrmSound | 19 |
| 80281EF0-80285650 | nw4r::snd::detail::Voice (the voice manager, WaveSound / Wsd, the filters, by address) | 37 |
| | **total** | **417** |

Names: the symbol map's where it has them (10 of the 417: BasicSound::SetPlayerPriority / SetVolume / SetPan, SoundActor::GetPlayingSoundCount / detail_SetupSoundWithAmbientInfo / detail_ConvertLabelStringToSoundId, SoundArchive::ReadSoundInfo, SoundHandle::DetachSound, AxVoice_SetADPCM, StrmSound_SetTrackVolume), the rest `nsnd_<5 hex>` with what each calls in its comment. Data addresses are #defines (symbol-map names, vtables by their functions' class, strings by their text, `D_<address>` with the section otherwise; floats `F_<value>`, the int / uint -> double magics `D_I2F_*`).

Converted by script (lib-egg's conv.py / genfile.py / genout.py with a row for snd), branches structured: no gotos, 182 `GM_LOOP()`s, no jump tables left in the range (the two it has are in older natives). One function uses a skip flag (fn_8026F770: a break out of two loops). Four leaves make their stack frame after their first instructions (BasicSound::SetVolume 0x80267420, fn_80267920, fn_802679C0, fn_80267A60: a scratch slot for the int <-> float conversions): the converter now moves such a `stwu` first when nothing before it touches r1 or LR, and they start with `GM_FRAME(32); GM_NV_KEEP;` (gm_check_frames.py is clean).

**Functions moved:** none (all 417 were recompiled only).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): lib-snd ...", 417 names.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_nw4r_snd_core.
- tools/gm_prologues.py RANGES: no change (the library range 0x80228000-0x802DC000 covers it); runtime/gm_prologue.c regenerated.
- Wire step: plain-symbol calls to the 417 (`fn_8026xxxx`, `<name>_<ADDR>`) switched to their `hle_` entries, outside comments and strings: 38 references in 6 files (gm_d_player_base.c 1, gm_en_06.c 8, gm_obj_07.c 8, gm_pl_base.c 14, gm_scenes_a.c 1, gm_wm_se.c 6). If other rows land first, redo it with the same regex (`(?<![A-Za-z0-9_])(<plain names>)(?![A-Za-z0-9_])` -> `hle_<name>`, outside comments) rather than hand-merging.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, build_linux_clang flags (zig cc).

**Strict A/B on the user's PC** (job lib-snd-1, `list: stage6` - every stage-6 native against the PowerPC code; dark84 = RT_WARP 7,3,0,0; dark320 = 2,19,0,0; ghost521 = 4,20,0,0, all with s_stock_1-1):

```
A/B job lib-snd-1 - IDENTICAL
stage6/lib-snd at 1f979bd0e749, windows, 41.7 min
  qs       native  32000 fields | vs PowerPC (22443 natives): 32000 fields, 0 differ
  s1       native  20000 fields | vs PowerPC (22443 natives): 20000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (22443 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (22443 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (22443 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (22443 natives): 9000 fields, 0 differ
  dark84   native   6000 fields | vs PowerPC (22443 natives): 6000 fields, 0 differ
  dark320  native   6000 fields | vs PowerPC (22443 natives): 6000 fields, 0 differ
  ghost521 native   6000 fields | vs PowerPC (22443 natives): 6000 fields, 0 differ
```
(1f979bd has the same native code as the tip: the later commit adds only this file.)

**Strict A/B in my session** (native vs `RT_GM_VERIFY=orig:@<the 417>`, same binary): s_stock_1-1, 6,000 fields, identical.

**Reach** (`RT_GM_VERIFY=count:@<the 417>`): **139 of 417** over s_stock_1-1 (6,000 fields), s_stock_quicksave (32,884) and d_no_input (33,018), 0 different. The hottest: fn_80264400 (345,181 calls in 6,000 fields), fn_80264220 / fn_80263A70 / fn_802628A0 (the voices' per-frame update), fn_80261E70; the game-side calls BasicSound::SetVolume / SetPan / SetPlayerPriority, SoundArchive::ReadSoundInfo, SoundActor::GetPlayingSoundCount and SoundHandle::DetachSound all reached. The rest is code these inputs don't reach (the effects other than the one the game sets up, the remote speakers, the NAND / memory archives, most of the MML commands, stream-sound tracks).

**Register verify** (`RT_GM_VERIFY=@<287 functions> RT_GM_VERIFY_REGS=1`; the 417 without the ones that must not run twice: constructors / destructors / static init, the allocators and frees and the heap / DVD / thread / message / alarm callers; the functions that link a node into a list (fn_80229160 / fn_80229110 / ut::LinkListImpl callers - run twice, a node inserted twice makes a cycle and the boot hangs at field 3); the sound heap's allocators fn_8027A330 / fn_8027A3A0 / fn_8027A410 / fn_8027BCC0 and their callers (fn_802770D0 through a virtual call: the second allocation exhausts the heap); fn_802833B0 (polled in a wait loop: 899 M calls)). The verify runs every listed call twice with memory snapshots, so they are slow: s_stock_1-1 609 fields, d_no_input 1,646 fields in 560 s each; 73 and 20 functions reached.

Every difference is the second run's (the PowerPC version runs first on the same state):
- the MSR the PowerPC run sees with EE cleared (r5 1032 vs 9032, left by OSDisableInterrupts / OSRestoreInterrupts): fn_80260ED0, fn_80267D30, fn_8026D860, fn_8026D9B0, fn_8026DAA0, fn_8026DB00, fn_802701A0, fn_80270B80, fn_80277E90, fn_8027A750, fn_8027A7D0, fn_8027AE20, fn_8027AEC0, fn_8027BAF0, fn_8027D160, fn_8027DBD0, fn_80283300, fn_80283530 (most of the sound engine runs with interrupts off);
- poll counts: fn_8027CA70 (57 vs 9), fn_8027CD20 (10 vs 20);
- state the first run changed: fn_8027CD20 (a state byte at +0xB4 the first run advanced: 0x92 vs 0x80), the allocators in the first lists (fn_8027A330 / fn_8027BCC0 / fn_8027A3A0 / fn_8027A410 / fn_802770D0: r3 the next block, or 0 once the heap is full) - excluded from the final list.

**Self-test** (`RT_GM_SELFTEST=nw4rsnd`, hooked on SoundArchive::ReadSoundInfo, with RT_GM_VERIFY_REGS=1): 54 leaf functions x 300 rounds over a scratch object (0x2000 bytes at 0x80380000, the low 128 KB compared and put back too): **16,200 calls, 0 different**.

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into default.

## CHANGELOG entry (draft)

### Stage 6: nw4r snd (lib-snd)
nw4r snd's functions that were not native yet (0x802605D0-0x802856F0, the sound engine's range: 849 functions, 432 already native in gm_nw4r_g3d.c) are native: the AX manager and voices, the aux effects, BasicSound and the sounds, the players and the MML sequence tracks, the sound archive with its files and loader, the sound heap and instance pools, the 3D sound, the sound / task threads, the stream player, the voice manager and the filters - 417 functions in gm_nw4r_snd_core.c, structured, named from the symbol map and by address. Four leaves that make their frame late start with GM_FRAME. Strict A/B identical on quicksave / 1-1 / no input / goal / Roy's castle / the W3 tower / two dark courses and a ghost house; 139 of the 417 are reached by the inputs, 54 leaves by the self-test.

## DECOMP.md row (draft)

| nw4r snd, the rest (STOCK.md stage 7: the AX manager / voices, effects, BasicSound and the sounds, the players and MML tracks, the sound archive and its files, the sound heap, 3D sound, the threads, the stream player, the voice manager) | `gm_nw4r_snd_core.c` | **417 on** (0x802605D0-0x802856F0, the recompiled-only ones; none left recompiled) | 2026-12-16: strict A/B (the user's PC, every stage-6 native) identical on qs, s1, goal, d, roy, tower and 3 RT_WARP courses (08-04, 03-20, 05-21); reach 139/417; register verify: second-run artifacts only (MSR EE, polls, a state byte, the heap); self-test 54 x 300 |

## Open items

1. **Reach: 139 of 417.** Much of the rest is code NSMBW links but these inputs don't run (the remote speakers, the NAND / memory archives, many MML commands, the effect types the game doesn't set up). A directed hook that plays a sound through the Wii Remote speaker would reach the remote-speaker code.
2. The class names of unnamed functions are by address (the last named function before them), not proven: worth a pass if someone maps nw4r snd's vtables (the older natives' names in gm_nw4r_g3d.c - snd_*, sndp_* - help too).
3. The register verify reaches little (73 / 20 functions) because it is slow on the sound engine's hot paths and must leave out the list inserts and the heap; the strict A/B is the real check here.
4. The wire step touches 6 files: if other rows land first, redo it with the same regex.
