# HANDOFF: stage 6, obj-01 (the background liquids, the coin battle's actors, the music blocks and the other stage objects built at 0x807B40B0-0x807C0190)

Branch `stage6/obj-01`, from main_working 9d0d6e0 (still the latest at the push).

## Extents

d_basesNP, linked **0x807B40B0-0x807C0E6F** (from AC_BG_WATER's build to AC_BLOCK_ONEUP's, the
next row's first), seventeen units, all in the new **runtime/gm_obj_01.c** (350 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x807B40B0-0x807B77DF | AC_BG_WATER (596), AC_BG_LAVA (597), AC_BG_POISON (598), AC_BG_SAND (599), AC_BG_CLOUD (600), AC_BG_MOYA (601) | daBGpolygon_c (0x80950B58) | 107,776 | 10 | 74 |
| 0x807B77E0-0x807B884F | AC_AUTOSCROOL_SWICH (367) | daAutoScroolSwich_c (0x8095103C) | 1,920 | 2 | 32 (+ 5 left, below) |
| 0x807B8850-0x807B8EAF | AWA (202) | dAwa_c (0x80951450) | 1,088 | - | 16 |
| 0x807B8EB0-0x807B91BF | BARNAR_MGR (153) | daBarnarMgr_c (0x8095154C) | 936 | - | 11 |
| 0x807B91C0-0x807B9A2F | AC_BATTLE_GAME (35) | daBattleGame_c (0x80951630) | 992 | 4 | 20 |
| 0x807B9A30-0x807BA11F | AC_BATTLE_KINOPIO (36) | daBattleKinopio_c (0x809518FC) | 1,184 | - | 10 |
| 0x807BA120-0x807BAC6F | AC_BATTLE_ITEM (37) | daBattleItem_c (0x80951B70) | 1,776 | 2 | 15 |
| 0x807BAC70-0x807BBC7F | BELT_NEEDLE (319) | daBeltNeedle_c (0x80951D60) | 1,048 | 1 | 21 |
| 0x807BBC80-0x807BBDAF | BG_CENTER (211) | daBgCenter_c (0x80951ECC) | 920 | - | 3 |
| 0x807BBDB0-0x807BD82F | BGM_INTERLOCKING_DUMMY_BLOCK (376) | daBgmInterlockingDummyBlock_c (0x80952010) | 1,552 | 7 | 35 |
| 0x807BD830-0x807BE0FF | BGM_INTERLOCKING_DUMMY_BLOCK_MGR (377) | daBgmInterlockingDummyBlockMgr_c (0x8095256C) | 1,024 | 1 | 30 |
| 0x807BE100-0x807BEA1F | AC_BIGSHELL (614) | daBigShell_c (0x80952850) | 1,504 | 1 | 14 |
| 0x807BEA20-0x807BF76F | BIGHANA_MGR (172) | daBigHanaMgr_c (0x809529B8) | 992 | 3 | 25 |
| 0x807BF770-0x807BFDEF | AC_COPYRIGHT (619) | daCopyRight_c (0x80952BE8) | 1,072 | 1 | 14 |
| 0x807BFDF0-0x807C00AF | AC_BLOCK_COIN (386) | daBlockCoin_c (0x80952D4C) | 920 | - | 6 |
| 0x807C00B0-0x807C018F | AC_BLOCK_GROUP (384) | daBlockGroup_c (0x80952E2C) | 920 | - | 5 |
| 0x807C0190-0x807C0E6F | BLOCK_LIGHT (551) | daBlockLight_c (0x80952F30) | 1,432 | 1 | 14 |

The six background liquids are one class: their six builds are the same code (the profile picks
the kind); its StateIDs are daBGpolygon_c's, so that is its name. The other names: dAwa_c is
NSMBW-Decomp's (d_awa.cpp, read for names only); the others' from their StateID names, or made
from their profiles where the unit registers no state (daBarnarMgr_c, daBattleKinopio_c,
daBgCenter_c, daBlockCoin_c, daBlockGroup_c). The virtuals are named by their vtable slots
(fBase_c .. dActor_c, NSMBW-Decomp's headers; checked against the symbols of the inherited slots).
daAutoScroolSwich_c and daBgmInterlockingDummyBlock_c are dEn_c's; the rest dActorState_c's or
dStageActor_c's.

**Left where they are (63 of the range's 413):** the StateID template copies (58, gm_state_ids.c's
generated entries) and five weak copies of dEn_c's inline functions in daAutoScroolSwich_c's unit
(isFunsui, beginFunsui, endFunsui, calcBoyonScale, isQuakeDamage, 0x807B8390-0x807B83DC):
hle_funcs.txt lists functions by name, and the main program and d_enemiesNP have copies under the
same names, so listing these would replace all three copies (and the link fails on the duplicate
`orig_` bodies). They stay recompiled. **Functions moved:** 47 from gm_bs_bases.c; 303 were
recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 47 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their 47 old lines removed; a section at the end, "track B (stage 6):
  obj-01, the stage objects AC_BG_WATER .. BLOCK_LIGHT - d_basesNP, linked
  0x807B40B0-0x807C0E6F", with the 350 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_01.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.
- runtime/gm_scenes_b.c (2 lines): the stage scene's execute (st_execute's `GM_HLE_INT`) calls
  `obj_test_spawn` first, declared beside the file's other test declarations - the hook of
  RT_TEST_SPAWN below. Inert without the variable.

## How it was made

As the menu rows (the generic scripts), with these additions for stage actors: the build's
inlined constructor gives the vtable (the store to + 96); the vtable slots are named over
dActor_c's whole layout; dBaseActor_c's fields (mPos, mScale, mSpeed, mAngle .. NSMBW-Decomp's
member order) are named defines (AC_*); one-function member vtables are told apart from
sStateIDChk_c's (m3d::banm_c / scnLeaf_c members). Converted, the frame locals kept (the
dropped-access check: 45 functions checked, 0 missing), restructured (no gotos). Named: the
functions left "(by use)" carry a comment of their calls and fields ("not read further");
helpers whose calls say what they are are named so ("probably" in the comment).

One real bug was found and fixed on the way (the script's, not the game's): two different
one-function vtables (an m3d::scnLeaf_c member's, 0x80950C58, and dAwa_c's m3d::banm_c member's)
had been given the shared sStateIDChk_c vtable's name, so daBGpolygon_c's build stored the wrong
vtable and the game failed in a model callback (d_no_input, the 4-1 / castle / poison / sand
warps). The register verify of the background's helpers and an `orig:` bisection found it; the
names are now unique per address (the scripts check it).

## Directed tests

- `RT_TEST_SPAWN="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]"` (gm_obj_01.c,
  `obj_test_spawn`, run every frame of a course from the stage scene's execute; inert without the
  variable): creates the given profiles beside player 1 once the game has shown <frame> frames
  (dStageActor_c::create, layer 0, at player 1's position + dx, dy); `<arc>` is an Object
  archive the object needs and the course may not load, queued first through dResMng_c's
  QueueArcLoad and waited for. For the objects no course places (their parents create them:
  the bubble, the coin battle's Toad and item, the copyright) or that no run reaches. Generic:
  the other obj / en / boss rows can use it.
- `RT_GM_SELFTEST=obj01` (with `RT_WARP=3,0,0,0`, 4-1): below.
- Course warps (`RT_WARP`, `RT_TEST_POS`, x_mixed.txt) reach the placed ones; the course index
  (every course's sprites mapped through the sprite table at 0x8030A040) found the courses.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 350>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 15,431 | 0 |
| s_stock_1-1 (300 s) | 13,127 | 0 |
| d_no_input (300 s) | 19,342 | 0 |
| the goal recipe (420 s) | 23,235 | 0 |
| 4-1, `RT_TEST_SPAWN` (10 objects: the bubble x 4, the autoscroll switch, the belt needle, the flower manager, the block coin, the block group, the light block) | 12,568 | 0 |
| 1-33 (the coin battle course), `RT_TEST_SPAWN` (the battle Toad, the battle item, the copyright) | 13,059 | 0 |
| 2-6 (the music blocks) | 12,255 | 0 |
| 5-1 at the big shell (`RT_TEST_POS`) | 12,187 | 0 |
| 4-airship at the Barnar manager (`RT_TEST_POS`) | 13,175 | 0 |
| 8-6 (the rising lava's params) | 12,390 | 0 |
| 6-5 (water with an event param) | 12,270 | 0 |
| 2-5 (the sand's params) | 11,903 | 0 |
| 5-2, area 2 (poison) | 12,181 | 0 |
| 1-castle (lava) | 12,649 | 0 |
| 3-21 (the fog) | 11,855 | 0 |

All course runs: x_mixed.txt, 200 s, `RT_WARP` to the course (and `RT_TEST_POS` where the object
is far from the entrance). The first full pass had one difference (the 4-1 spawn run, from the
autoscroll switch's create on): the script had named three different daEnBlockMain_c physics
callbacks (and the block's StateIDs) by one truncated symbol name, so the native stored one
address three times; the names are now unique per address (the scripts check), and the pass
above is the fixed build's. A second fix before it: two one-function vtables had been given
sStateIDChk_c's name (see "How it was made"). After the pass only names and comments changed (a
member's vtable named as one, four tail-call thunks named as such) and the self-test's table: the
file compiled without its tests gives the same .text, byte for byte, as the tested one.

**Reach** (`RT_GM_VERIFY=count:<all 350>` on the four stock inputs and the runs above):
**223 of the 350** run - daBGpolygon_c 36 / 74, the
autoscroll switch 18 / 37, the bubble 10 / 16, the Barnar manager 8 / 11, the battle game 12 / 20,
the battle Toad 10 / 10, the battle item 14 / 15, the belt needle 9 / 21, the background centre
3 / 3, the music block 34 / 35, its manager 9 / 30, the big shell 12 / 14, the flower manager
15 / 25, the copyright 12 / 14, the block coin 6 / 6, the block group 5 / 5, the light block 10 /
14; with the self-test, **285**. The stock inputs alone reach 64 (d_no_input's demos play a water
course and the music blocks).

**Register verify** (`RT_GM_VERIFY=<118: the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the flower manager's actor
creation, the state machines' templates and the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| 4-1, `RT_TEST_SPAWN` as above (240 s) | 43 | 634,270 | 4 |
| 1-33, `RT_TEST_SPAWN` as above (240 s; stopped, below) | 32 | 204,845 | 7 |
| 2-6 (240 s) | 35 | 312,105 | 1 |
| d_no_input (300 s) | 31 | 198,678 | 2 |
| 8-6 (240 s) | 20 | 263,355 | 6 |

97 functions verified, 1.6 million calls. Every difference is the second run's:
- the background's wave (bg_b56f0, bg_execute, bg_b5990, bg_b5b00, AutoScroll's execute, the
  thunk 0x807B6E60): poll counts only (4,336 against 4,296 ..) - the first run's fn_800EAA00 /
  fn_800EBBE0 already stepped the liquid's surface, so the second run's loops run a different
  number of times;
- the autoscroll switch's model-node callback (0x807B7BB0, 588 of 1,764 calls): r3, 0x80000019
  against 0x80000039 - the flags fn_80241AA0 returns, whose bit 0x20 the first run's node-matrix
  set already raised;
- the flower manager's Waki initialize (1 of 4): 0 polls against 4 - the first run's
  fn_800A7640 registers the manager with dEnemyMng_c and raises its count (+ 360), so the second
  run skips the table reset;
- the music block's execute (459 of 4,156): poll counts - its animation already played;
- the battle Toad's and item's executes and states: poll counts, and the bytes + 0x460 / + 0x461
  (a member animation's frame, a float's high bytes: 0x3F / 0x40 / 0x42 ..) - played twice. This
  run stopped at a call to 0 in a model's calc (lr 0x8016C798) after these double runs; the
  strict A/B of the same course and spawns is identical.

**Self-test** (`RT_GM_SELFTEST=obj01`, 4-1): 125 functions x 300 rounds (the empty ones, most states'
initializes and finalizes, the dActor_c virtuals' copies, the bubble's speed steps, the managers'
small draws and deletes) over a scratch object whose words are small numbers or pointers into
the scratch - the low 128 KB compared and put back too: **37,500 calls, 0 different**. (The
first pick took four tail-call thunks - 0x807B6E60 .. 0x807B6E90, which jump to fn_8000D000 /
fn_8000AFA0 - for empty functions; they are named `<p>_thunk_<address>` now and left out.)

## CHANGELOG entry (draft)

### Stage 6: the background liquids, the coin battle's actors, the music blocks and the other stage objects at 0x807B40B0 (obj-01)
daBGpolygon_c (AC_BG_WATER / LAVA / POISON / SAND / CLOUD / MOYA), daAutoScroolSwich_c, dAwa_c,
daBarnarMgr_c, daBattleGame_c, daBattleKinopio_c, daBattleItem_c, daBeltNeedle_c, daBgCenter_c,
daBgmInterlockingDummyBlock_c and its manager, daBigShell_c, daBigHanaMgr_c, daCopyRight_c,
daBlockCoin_c, daBlockGroup_c and daBlockLight_c (d_basesNP, 0x807B40B0-0x807C0E6F) are native:
350 functions in gm_obj_01.c, structured, their 33 states named from the StateIDs; 47 moved out of
the transliteration. `RT_TEST_SPAWN` creates any profile beside player 1 in a course (the
archive loaded first if asked). Strict A/B identical on quicksave / 1-1 / no input / goal and
eleven course runs.

## DECOMP.md row (draft)

| obj-01 | gm_obj_01.c: AC_BG_WATER .. BLOCK_LIGHT, 22 profiles in 17 units (350 functions) | strict A/B identical (4 inputs + 11 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj01 |

## Open items

1. Unreached: 65 - the background's Switch / WaitAutoScroll states (an event
switch the courses' params set in no run), the belt needle's move (its belt), the flower
manager's flower creation (its rail), the autoscroll switch's hit, the music-block manager's
state-machine forwarders, the deleting destructors.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list RT_TEST_SPAWN and the course runs (docs, left to the
   coordinator).
