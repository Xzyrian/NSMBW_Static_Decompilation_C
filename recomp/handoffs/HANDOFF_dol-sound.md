# HANDOFF: stage6/dol-sound (the game's sound, DOL 0x80194950-0x8019F0B0)

## Status

Branch stage6/dol-sound on main_working (90ea254 when tested, a5dfcd8 merged since). Strict A/B on the user's PC: identical on qs / goal /
d / roy / tower at full length (job stage6-dol-sound-1215-201733, below); merged main_working a5dfcd8
(tools only) after it.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, zig cc with the
build_linux_clang flags, 4-core session.

**Strict A/B** - on the combined tree (this row and dol-lib together, 503 functions, main_working
3ea28fb; the split onto 90ea254 adds only tools/ab_local and RT_DET_STOP / RT_HIDDEN), native
(`RT_GM_VERIFY=count:@<all 503>`) vs `RT_GM_VERIFY=orig:@<all 503>`, four runs at a time:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 21,852 | 0 |
| s_stock_1-1 (420 s) | 18,880 | 0 |
| d_no_input (420 s) | 20,313 | 0 |
| goal recipe (stock 1-1 to 88 s, then right + jumps, RT_TEST_POS=5500,4600,-480; 420 s) | 18,548 | 0 |

This branch built alone: a 60 s smoke run of s_stock_1-1 is identical to the combined native run
over its 3,296 fields.

Local A/B runner (the user's PC; every stage-6 native, 22266, against the PowerPC code), job stage6-dol-sound-1215-201733:

    A/B job stage6-dol-sound-1215-201733 - IDENTICAL
    stage6/dol-sound at e4c5e3be12e5, windows, 32.9 min
      qs       native  32000 fields | vs PowerPC (22266 natives): 32000 fields, 0 differ
      goal     native  12000 fields | vs PowerPC (22266 natives): 12000 fields, 0 differ
      d        native  20000 fields | vs PowerPC (22266 natives): 20000 fields, 0 differ
      roy      native  12000 fields | vs PowerPC (22266 natives): 12000 fields, 0 differ
      tower    native   9000 fields | vs PowerPC (22266 natives): 9000 fields, 0 differ

Merged main_working a5dfcd8 afterwards (tools/ab_local and CHANGELOG only - no runtime change).

**Reach** (count runs, the four inputs): **126 of the 240** run.

**Register verify** (`RT_GM_VERIFY=@<100 functions> RT_GM_VERIFY_REGS=1`: the reached ones without
the constructors / destructors, the sound system's setup (fn_80194950 allocates, fn_80194B90: a
second run hangs the boot), the loaders that wait for sound data (fn_80195210, 80195300, 80195490,
80195760, 80195820, 8019B560, 8019D480, 8019E2E0: a second load stalls the game), the sound starters
PlaySoundWithFunctionB4 / fn_80194E70 and SndAudioMgr's per-frame update fn_80194C50 (run twice a
frame, the game waits for a sound forever: the title stops at field ~1,080, the demos at ~3,170)):

| run | fields | functions reached | calls | with differences |
|---|---|---|---|---|
| s_stock_quicksave (420 s, with the self-test) | 16,952 | 74 | 179,270 | 12 |
| goal recipe (420 s) | 16,977 | 66 | 172,370 | 12 |
| d_no_input (420 s: fn_8019AB20 runs 268 million times) | 7,731 | 61 | 268,739,429 | 16 |

Every difference left is a second run's (the PowerPC version runs first with interrupts held off,
then the native on the same registers and memory; the heap, the sound engine, the controllers and
the GX state outside the compared ranges are not put back):
- r5 0x9032 vs 0x1032 (and 0x9032 vs 0): the MSR value OSRestoreInterrupts leaves in r5 - the
  PowerPC run is made with MSR[EE] cleared, the native with it set. Every function that takes the
  interrupt lock shows it.
- poll counts: loops that wait for another thread (DVD, sound, the controllers' reads) or walk a
  list the first run already changed.
- r3 of the sound starters (SndObjctPly / SndObjctCmnEmy / SndObjctCmnMap::startSound,
  fn_8019AAB0, fn_80199E90, fn_801974A0, fn_80196830, fn_8019DF40, fn_8019BBA0): the sound handle /
  the started sound - the first run already started it, the second gets another or none.
- fn_8019B660: bytes +0x39 / +0x3E of the sound object (its "playing" flags) and f2 - the first run
  already set them.
- f2 / f0 / r4 in fn_80195D30, fn_8019AB20, fn_8019E080, setSoundPosition (2 of 3,692 calls): the
  volatile registers the sound library's volume / pan computation leaves, from the sound state the
  first run already moved on. Not traced to the instruction; the strict A/B matches.

**Self-test** (`RT_GM_SELFTEST=dolsnd`, host fn_80196690, s_stock_quicksave, with
RT_GM_VERIFY_REGS=1): 23 leaf functions x 300 rounds over a scratch object: **12,661 calls (with
the game's own calls of the same functions), 0 different**.

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into
default.

## What is in it

`runtime/gm_snd.c`: 240 functions, structured, register-exact, GM_HLE_INT entries, self-test
RT_GM_SELFTEST=dolsnd (23 functions, host fn_80196690). Extents (by the named functions): sound
system setup 0x80194950-0x80196190, SndAudioMgr from 0x80196190, NMSndObjectBase from 0x80197300,
SndObjctEmy from 0x80197650, SndObjctCmnEmy from 0x80197F00, SndObjctCmnMap from 0x80198C30,
SndObjctPly from 0x80199FB0, SndSceneMgr from 0x8019BC50, Snd2DCalc from 0x8019ECE0. Most are named
by address (snd_<5 hex>).

## Shared-file changes

- runtime/hle_funcs.txt: a dol-sound section (240 names) at the end.
- Callers in other natives: plain-symbol calls of the newly listed functions changed to `hle_<name>`.
- build.py / build_linux_clang.sh: gm_snd before rt_plat_win / rt_plat_linux.
- tools/gm_prologues.py RANGES: (0x80194950, 0x8019F0B0); runtime/gm_prologue.c regenerated.

## CHANGELOG entry (draft)

### Stage 6: the game's sound (dol-sound)
The game's sound layer (DOL 0x80194950-0x8019F0B0) is native: the sound system's setup,
SndAudioMgr (the 3D sound positions and flags, the BGM), NMSndObjectBase and the sound objects
(SndObjctPly, SndObjctEmy, SndObjctCmnEmy, SndObjctCmnMap), SndSceneMgr and Snd2DCalc - 240
functions in gm_snd.c, structured, named from the symbol map. Strict A/B identical on quicksave /
1-1 / no input / goal.

## DECOMP.md row (draft)

| dol-sound | gm_snd.c: SndAudioMgr, SndSceneMgr, NMSndObjectBase, SndObjctPly / SndObjctEmy / SndObjctCmn*, Snd2DCalc - DOL 0x80194950-0x8019F0B0 (240 functions) | strict A/B identical (qs, s1, d, goal, roy, tower), register verify, count reach, self-test dolsnd |

## Open items

1. Unreached (114 of 240): mostly SndObjctEmy / SndObjctCmnEmy paths for enemies these inputs
   don't meet, and SndSceneMgr's scene changes they don't make.
2. The register verify leaves out the sound setup, the data loaders, the starters and the
   per-frame update (above): covered by the strict A/B only.
3. Most functions are named by address (snd_<5 hex>); field offsets stay numbers.
