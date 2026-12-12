# HANDOFF: fix/3-tower (World 3 tower - the rotating blocks had no collision)

Branch `fix/3-tower`, from `main_working` a5de874 (still the latest at the push). **Found and
fixed.** The blocks never worked in the port: the cause has been there since the initial commit
(23db393) and is neither a native nor the recompiler nor the collision code - it is where the
game's own module loader put the REL modules' `.bss`.

## Root cause

**What:** the four REL modules are recompiled for fixed addresses (`tools/link_rels.py` links them
offline; `linked/` -> `tools/recomp.py`). Every `lis` / `addi` pair in the recompiled code and every
address the natives use was linked with link_rels.py's `.bss` address: *buffer + fixSize, rounded
up to the module's bssAlign (8)*. At run time the game links the same modules itself, with its own
code: `DynamicModuleControl::do_link` (0x801605B0) calls `OSLinkFixed(module, bss)` with *buffer +
fixSize rounded up to 32*. The runtime's check (`rt_core.c`, `check_module`) compared only the
`.text` address, so the two `.bss` addresses were never compared:

| module | buffer | fixSize | link_rels.py's .bss | the game's .bss | difference |
|---|---|---|---|---|---|
| d_profileNP | 80768500 | 0x4F84 | 8076D488 | 8076D4A0 | 0x18 |
| d_basesNP | 8076D6C0 | 0x223168 | 80990828 | 80990840 | 0x18 |
| d_enemiesNP | 809A2CE0 | 0x16E780 | 80B11460 | 80B11460 | 0 |
| d_en_bossNP | 80B1C960 | 0x6D170 | 80B89AD0 | 80B89AE0 | 0x10 |

The code never notices (it reaches its `.bss` through its own linked addresses). But OSLink also
relocates the modules' **data** words that point into the `.bss` (R_PPC_ADDR32 in `.rodata` /
`.data`), and those it relocates to the address it is given - so in d_profileNP, d_basesNP and
d_en_bossNP every such word pointed 0x18 / 0x10 bytes past the object the code had built.

**Where it hits the 3-tower:** CAGE_BLOCK (daCageBlock_c, obj-03) picks its collision shapes by its
type (param >> 8 & 7) from a table in d_basesNP's `.rodata` at 0x809363D0: five entries of
{ cc data, pointer to the shape list, shape count }. The shape lists are in the `.bss` (the unit's
static init fills them: 0x809971B0, 0x809971F0, 0x80997240, 0x80997280, 0x809972C0 - 3, 4, 3, 3
and 6 boxes of x1, y1, x2, y2). The pointers are those relocated data words: at run time the table
said 0x809971C8 / 0x80997208 / 0x80997258 / 0x80997298 / 0x809972D8. The block's create
(0x807D5E30) stores the pointer at +0x3E4 (fn_80062600), and the multi-collider base
(fn_80062850, vtable +0xF8) sets each dBg_ctr_c from it (fn_8007FAD0 -> dBg_ctr_c::set). Type 0
(the first block, 680, -4984) should be a U open to the left - top bar (-120, 120)-(120, 72),
right bar (72, 120)-(120, -120), bottom bar (-120, -72)-(120, -120). Reading 24 bytes later
(0x809971C8, the old build's memory) it got (120, -120)-(-120, -72), (120, -120)-(~0, ~0) (the
next words are the list's static-object record: two pointers read as floats) and (0, 0)-(-120,
120) - exactly the "bar along the bottom and two 120 x 120 quarters (lower right, upper left)" of
HANDOFF_fix-stage6-regressions.md, and every box with its corners the wrong way round (x1 > x2,
y1 < y2). The player's checks never met them, so he fell through. All five cages of 3-22 (the only course with CAGE_BLOCK; sprite settings 0x20,
0x110, 0x240, 0x350, 0x430 - types 0..4) had wrong shapes.

**Since:** the initial commit (23db393): link_rels.py's rule and check_module are unchanged since
then. dae7b88 failing (the previous worker's bisect) fits; there is no good commit to bisect to.

## How it was found

1. The previous worker's recipe (`s_stock_to_course.txt`, `RT_WARP=2,21,0,0
   RT_TEST_POS=5620,700,-4850`) with `RT_TEST_PEEK` on the cage (`#80955DF0@60`): its +0x3DC /
   +0x3E0 (the ctr array's begin / end: +0x418 and three ctrs) were right, +0x3E4 (the shape list)
   was **0x809971C8** - not one of the five list addresses the static init fills (0x809971B0 ..).
2. A write watch on that word (`RT_DET_WATCH_AT=5100 RT_DET_WATCHW=815323FC`): written at field
   5,216 by the create, r31 = 0x809363D0 (the table, entry 0), r6 = 0x809971C8 = the table's word.
3. A memory dump (`RT_DET_DUMP_AT=5300 RT_DET_DUMP_MEM=1`) against `linked/d_basesNP.bin`: all five
   pointers of the table are 0x18 higher in memory than in the linked image; the floats beside them
   equal. The module headers in the dump give the `.bss` OSLink was handed (sectionInfo[6]), and
   do_link's code shows why (round32(fixSize)). A scan of the four RELs' relocations
   (R_PPC_ADDR32 from `.rodata` / `.data` into a `.bss`) lists every word that was wrong (below).

So the ground truth here is the game's own loader (the port runs the game's do_link / OSLink, so its
`.bss` choice is the Wii's); no Dolphin session was needed.

## The fix

`runtime/rt_core.c`, `check_module` (the OSLink / OSLinkFixed hook): the `.bss` is linked where the
code was recompiled for it - r4 (OSLink's bss argument) becomes link_rels.py's address for the four
known modules (a new `bss` column in `expected_modules`), and after linking the module's `.bss`
section address is checked like the `.text` (rt_fatal on a mismatch). The log line now says both:

    [os] module d_basesNP linked at 8076D7B0, .bss at 80990828 (the game's choice 80990840) - matches recompiled code

Why this is safe: link_rels.py's `.bss` lies inside the module's own heap block (at or after buffer +
fixSize, ending 0x18 / 0x10 bytes before the block's end, which do_link sets to buffer +
round32(fixSize) + bssSize - unchanged), it is on the module's bssAlign (OSLink checks), and OSLink
still zeroes it after relocating. Nothing else of the heap moves. The other way round (link_rels.py
using round32 and every `.bss` address shifted) would change the recompiled code of every function
touching a module `.bss` and ~1,800 hard-coded addresses in ~50 natives' files (and the split
`lis` / `addi` pairs) - for no behaviour difference. The game's guest image of each module now equals
`linked/<module>.bin` byte for byte (checked in a dump, below) - before, every word relocated
against a `.bss` (text and data) differed.

No change to the recompiler, out/, linked/, hle_funcs.txt, the build lists or any native.

## Every other place the same mistake affected

Only data words matter (code is linked consistently). All R_PPC_ADDR32 relocations from a module's
`.rodata` / `.data` into a `.bss` (`tools`: a scan of orig/*.rel's import tables):

| module | word | pointed to (correct) | what (by position / use) | before the fix |
|---|---|---|---|---|
| d_basesNP | 0x809363D4, E0, EC, F8, 0x80936404 | 0x809971B0, 71F0, 7240, 7280, 72C0 | CAGE_BLOCK's shape lists (types 0-4) | +0x18 - **the 3-tower bug** |
| d_basesNP | 0x80937048 | 0x80998A18 | daFooBall_c StateID_Break, in a 0x20-byte record {4 floats, StateID *, -1, -1, flags} at 0x80937038 - the shape of dEn_c's death-info records | +0x18: mid-object |
| d_basesNP | 0x80938180 | 0x8099A464 | the same kind of record at 0x80938170 (beside daKokoopaBall_c's rodata); the StateID-sized object after daKokoopaBall_c's StateIDs | +0x18 |
| d_basesNP | 0x8093A090 | 0x8099D658 | the same kind of record at 0x8093A080 (beside daObjIggyWanwan_c's rodata, obj-13); the object after its StateIDs | +0x18 |
| d_en_bossNP | 0x80B74678, 0x80B74698 | 0x80B8C11C, 0x80B8C15C | two such records at 0x80B74668 / 0x80B74688; the StateIDs daBossKoopaDemo_c (obj-02) also uses (BKP_BSS_C11C / C15C) | +0x10 |
| d_enemiesNP | 20 words | - | its `.bss` address was already the same | never wrong |
| d_profileNP | none | - | - | - |

The five record-shaped ones: a use of such a pointer as a StateID would have landed 0x18 / 0x10
bytes inside a StateID object (a wrong vtable). Their users weren't identified (no `lis` / `addi` of
the records and no data pointer to them was found, so they are probably reached through a base
pointer plus an offset), and no input here is known to reach them; they are right by construction
now (the dump check below). Worth a look if a bug was ever reported around daFooBall_c, the
objects beside daKokoopaBall_c and daObjIggyWanwan_c, or the d_en_bossNP StateIDs daBossKoopaDemo_c
uses.

**Moving / rotating collision in general is not affected:** dBg_ctr_c (set / calc / the rotated
corners, gm_bg_scroll.c) and the player's checks were right all along. The other users of the same
multi-collider base (fn_80062600 / fn_80062850: LIFT_ZEN_HAMMER, LIFT_ZEN_KAITEN_KANAAMI,
LIFT_ZEN_SUISYA in obj-11) pass their shape lists from code (`lis` / `addi`), not through a data
word, so they always had the right shapes.

## Verification

The common environment, a fresh nand/ per run, `build_linux_clang.sh`'s compiler and flags (zig
cc 0.17.1); "orig" = the same binary with `RT_GM_VERIFY=orig:@<the 15,522 stage-6 names>`
(hle_funcs.txt after fn_80105FB0).

**The 3-tower** (`RT_WARP=2,21,0,0`, s_stock_to_course; player 1's y, `8154B804+B0`):

| run | before (main_working a5de874) | after |
|---|---|---|
| the drop recipe (`RT_TEST_POS=5620,700,-4850`) | through the block to the floor, -5184 at frame 5,720 | lands on the top bar (-4865 at frame 5,640) and rides it: 5,620 .. 6,400 between -4850 and -4917 as it swings ±45° |
| the climb recipe (`t_tower_climb.txt`: walk right 0.47 s at 95 s, jump at 102.083 s) | never gets onto the block (falls to the floor as above) | rides block 1 up to its top corner and jumps through the one-way ledge in the ceiling gap: on the ledge at (679, -4768) from frame 6,170 to the end of the run (6,447) - the chamber above block 1 |
| block 2 (type 1, 648, -4552), in the climb's dump at field 6,420 | shape list 0x80997208 (from the table) | 0x809971F0; it swings ±90° (0x4000 / 0xC000, ~1,120 frames a period) |

**The guest's module images against `linked/`** (memory dumps; a scan of the RELs' relocations):
in the fixed build (the climb's dump, field 6,420) all 198,455 relocated sites of the four modules
(text and data, every relocation kind) equal `linked/<module>.bin`, and the text / ctors / dtors /
rodata sections are equal word for word (only `.data` words the game writes at run time differ). In
the old build (field 5,300) 2,783 sites differed - every one a relocation into a `.bss` (d_basesNP
2,348, d_en_bossNP 411, d_profileNP 14, d_enemiesNP 10: its code's references to the other
modules' `.bss`).

**Strict A/B** (native vs orig, the fixed build):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (through the save, ~810 s of game frames) | 48,641 | 0 |
| the goal recipe (setDemoGoal at frame 6,919, as before) | 27,467 | 0 |
| r_castle_roy (`RT_WARP=1,23,1,1 RT_TEST_POS=5400,2200,-1590`) | 20,528 | 0 |
| d_no_input | 15,236 | 0 |

**Against the old baselines:** the memory hashes can't be equal to runs/qs_base etc. any more - the
fix changes memory at the modules' link (field 5, at boot): the relocated words of the guest's
module images (text and data, now link_rels.py's `.bss`) and the 0x18 / 0x10 bytes OSLink zeroes at
either end. So instead the old build (a5de874, `build_base`) and the fixed one were compared by memory dumps: s_stock_1-1 to field 15,000 (1-1 being played), `RT_DET_DUMP_AT=15000 RT_DET_DUMP_MEM=1`, MEM1 + MEM2 word by word: **2,806 words differ, all of them in the modules' images (2,786: the relocated sites above) or at the edges of their `.bss` (20: the bytes OSLink zeroes), none anywhere else** - the game state is the same; the hash files differ only because of those words (from field 5).

`python3 tools/gm_check_frames.py`: clean. Windows compile (`python3 -m ziglang cc -target
x86_64-windows-gnu`, build.py's flags) of rt_core.c: OK (after a last rewording of its comment, which the
test builds didn't have - no code change). After merging the latest main_working
(a5de874 - nothing new since the branch point) the build and the A/B above are the merged state.

## Open items

- **The rest of the tower by hand.** The scripted climb gets past block 1 into block 2's chamber;
  blocks 2-5 (types 1-4: block 2 a box open at its lower right swinging ±90°, blocks 3 / 4 near the
  top under OBJ_CENTER2, block 5 in zone 4) were not climbed by script - their shape lists are
  right now (the dump check covers all five table entries). A recording of someone playing 3-22 to
  the end in a build of this branch (`tools\record_play.bat`) would close that and make a better
  regression input than the teleport recipes.
- Side note: `RT_SNAP_LOAD` at an early field with a state saved in a course (3-22, field 5,700)
  crashed the host (signal 11 in dBc_c::checkWall right after "resumed"); loading at the field it
  was saved at wasn't tried. Not looked into.

## Shared-file changes

- `runtime/rt_core.c`: `expected_modules` gets a `bss` column; `check_module` links the `.bss` at it
  and checks it (comment explains).
- `tools/link_rels.py`: the docstring only (it claimed its `.bss` reproduces the game's heap layout;
  it says now what the game does and that the runtime links the `.bss` here). Its output is
  unchanged - linked/ and out/ don't need regenerating.
- `tools/ab_inputs/README.md`: the 3-tower row of "Regression recipes" now says fixed, plus the
  climb recipe; `tools/ab_inputs/t_tower_climb.txt` (new: s_stock_to_course + the climb's two
  presses).
- No hle_funcs.txt / build list / prologue / native changes; VERSION untouched.

## CHANGELOG entry draft

**Fix: the 3-tower's rotating blocks had no collision (since the first version).** The REL
modules' `.bss` was not where the recompiled code expects it: the game's own loader
(DynamicModuleControl::do_link) puts it at the buffer + fixSize rounded up to 32, link_rels.py (and
so the recompiled code and every native) at fixSize rounded up to 8 - 0x18 bytes apart in d_basesNP
and d_profileNP, 0x10 in d_en_bossNP. Code never noticed, but OSLink relocated the data words that
point into the `.bss` to the game's address, so they pointed past their objects: CAGE_BLOCK's
table of collision-shape lists, so the 3-tower's five cage blocks got nonsense boxes and the player
fell through. The runtime now links each module's `.bss` at the address the code was recompiled for
and checks it (rt_core.c, like the `.text`). Also fixes five death-info-like records (daFooBall_c
and four others in d_basesNP / d_en_bossNP) whose StateID pointers were off the same way. Recipes:
the drop and the climb in tools/ab_inputs/README.md; verified: the player lands on block 1 and
climbs past it into the next chamber; s_stock_quicksave / goal / r_castle_roy / d_no_input native
vs PowerPC identical.
