# HANDOFF: fix/stage6-regressions (Roy's endless shake, the 3-tower's rotating blocks)

Branch `fix/stage6-regressions`, from `main_working` a510baf (still the latest at the push). Bug 1
is found and fixed (one native of obj-02, and ten more natives of six rows with the same mistake).
Bug 2 is reproduced in numbers but is **not** a stage-6 native: it happens identically with every
native switched to its PowerPC version and in a build of dae7b88 (before the stage-6 menus) - open,
see below.

## Bug 1: Roy's stomp - the screen keeps shaking until the stage is exited

**Where it is:** the fight against Roy in the World 2 castle (2-castle, EN_BOSS_CASTLE_ROY with
OBJ_ROY, the room whose walls move). The tower fight (2-tower, EN_BOSS_ROY) was checked first: its
stomps start and stop dQuake_c normally and the native and PowerPC runs are identical there.

**Recipe** (`tools/ab_inputs/README.md`, "Regression recipes"): `r_castle_roy.txt` (the new
`s_stock_to_course.txt` - s_stock_1-1 cut before 87 s - then right for 9 s from 89 s and a jump
every 1.3 s from 100 s), `RT_WARP=1,23,1,1 RT_TEST_POS=5400,2200,-1590`, observed with the new
`RT_TEST_PEEK="20;*8042A008+14:f"` (dQuake_c::m_instance, its second channel's target). From frame
~6,420 the walls move and the target is 2 (the screen offset +0x28 / +0x2C swings ±1 / 0..2); at
frame 6,573 OBJ_ROY's state ends it (target 0, the shake decays and dQuake_c's on-flag +0x38
clears by frame 6,600). In the native run the target stayed 2 until Mario died and the stage was
left - the user's endless shake.

**Proof:** native vs `RT_GM_VERIFY=orig:@<every stage-6 function>` (hle_funcs.txt after
fn_80105FB0, 9,704 names): 10,104 fields compared, 3,511 different from field 6,594 (frame 6,573).
A write watch (`RT_DET_WATCH_AT=6560 RT_DET_WATCHW=815E450C`) in the PowerPC run showed the writer:
OBJ_ROY's state function 0x80886C30 (d_basesNP, obj-14's range, recompiled only). Its third step
counts its timer (+1688) against a limit it copies into its own stack frame (sp + 8), calls
fn_2_60090 (0x807CD840) with (&timer, &limit, &table), and stops the quake (fn_800D8A80) when the
timer reaches the limit. `RT_GM_VERIFY=orig:fn_2_60090` alone made the run identical to the full
PowerPC run (6,718 fields, 0 different). (An `orig:` halving of the list went wrong first: a run cut
short compares as "0 different" over its few fields - the probes now require the full length.)

**Root cause:** fn_2_60090 (obj-02, `runtime/gm_obj_02.c`, `bkp_cd840`; a helper in
BOSS_KOOPA_DEMO's unit that OBJ_ROY, OBJ_WENDY, OBJ_KAMECK and BOSS_KOOPA_DEMO call: where *value
lies between *lo and *hi, 0..1). The PowerPC body loads r5 and r4 and sets r0 *before* its
`stwu r1, -32(r1)`. `tools/gm_prologues.py` stops at code before the frame (by design: "code before
the frame: leave it"), so `gm_prologue.c` has size 0 for 0x807CD840 and the native's
`GM_FN(0x807CD840u)` made no frame. Its float-conversion temporaries `sp + 8` / `sp + 12` /
`sp + 16` / `sp + 20` then landed in the **caller's** frame: 0x43300000 over OBJ_ROY's copied
limit at sp + 8, so the timer never reached it. Not one of the earlier rows' known mistakes (a loop
that never runs, a `continue`, dropped stack accesses): the frame itself was missing. en-17's
converter had met the same shape (syb_vf29C, td_vf294) and wrote GM_FRAME at the top; the other
rows' converters did not.

**Fix:** `GM_FRAME(32); GM_NV_KEEP;` at the top instead of `GM_FN(0x807CD840u); GM_NV_KEEP;` - the
same registers (the instructions before the PowerPC frame leave r1 alone), the same back-chain
word and locals, in its own frame. The function's comment now says what it does.

**The same pattern elsewhere** - every native that starts with GM_FN / I2_FN for a PowerPC body
that makes its frame after other code (the new `tools/gm_check_frames.py` lists them: 11 before,
0 after). All had the same consequence (their locals written into the caller's frame), all fixed
the same way (GM_FRAME(n) first; the instructions before the frame never touch r1):

| function | address | native | file (row) | frame |
|---|---|---|---|---|
| fn_2_60090 | 0x807CD840 | bkp_cd840 | gm_obj_02.c (obj-02) | 32 |
| fn_2_5E340 | 0x807CBAF0 | bkp_cbaf0 | gm_obj_02.c (obj-02) | 32 |
| fn_2_4DD40 | 0x807BB4F0 | bn_bb4f0 | gm_obj_01.c (obj-01) | 32 |
| fn_2_4DF40 | 0x807BB6F0 | bn_bb6f0 | gm_obj_01.c (obj-01) | 16 |
| fn_2_183810 | 0x808F0FC0 | te_183810 | gm_da_wm_actors_b.c (wm-actors-03) | 16 |
| fn_2_1899F0 | 0x808F71A0 | bo_1899f0 | gm_da_wm_actors_b.c (wm-actors-03) | 48 |
| fn_2_1A59C0 | 0x80913170 | em_1a59c0 | gm_da_wm_actors_c.c (wm-actors-04) | 16 |
| fn_2_170500 | 0x808DDCB0 | sh_170500 | gm_da_wm_kinoko.c (wm-actors-02) | 16 |
| fn_2_15C30 | 0x807833E0 | fs_copyNoSelect | gm_file_select.c (menu-file) | 16 |
| fn_2_3A650 | 0x807A7E00 | rf_rankOf | gm_menu_result.c (menu-result) | 48 |
| fn_2_1BB8D0 | 0x80929080 | ws_worldIndex | gm_scenes_b.c (scenes-b) | 16 |

obj-02's other natives (the row of the bug) have no other function of that shape; neither have the
en-* rows (en-17 / en-18 / en-19 / en-16 fixed theirs in their converters).

**Verification** (the common environment, a fresh nand/ per run, the build of
`build_linux_clang.sh`'s compiler and flags; "orig" = the same binary with
`RT_GM_VERIFY=orig:@<the 9,704 stage-6 names>` - the baseline):

| run | fields compared | different |
|---|---|---|
| Roy's castle recipe, before the fix | 10,104 | 3,511 (from field 6,594) |
| Roy's castle recipe, after (through Roy's fight, Mario's death and the world map) | 18,696 | 0 |
| s_stock_quicksave (560 s / 760 s) | 32,880 | 0 |
| the goal recipe (s_stock_1-1 to 88 s, then `90:004:200000` and a jump every 0.8 s from 92 s, `RT_TEST_POS=5500,4600,-480`; the goal at frame 6,919) | 25,857 | 0 |
| d_no_input | 16,950 | 0 |

After the fix the castle recipe's quake target is 0 at frame 6,620 (as in the PowerPC run).
Register verify (`RT_GM_VERIFY=<the 11> RT_GM_VERIFY_REGS=1`): on the castle recipe fn_2_60090
450 calls, fn_2_170500 2, fn_2_1899F0 2; on s_stock_quicksave fn_2_170500 3, fn_2_1899F0 3 - 0
different. Self-tests (`RT_GM_SELFTEST=wmactorsc,wmkinoko,result,scenesb` on the world map):
fn_2_1A59C0, fn_2_170500, fn_2_3A650, fn_2_1BB8D0 300 calls each, 0 different. Not reached by any
run here: fn_2_183810, fn_2_15C30, fn_2_4DD40, fn_2_4DF40, fn_2_5E340 (the same one-line change).
Windows compile (`python3 -m ziglang cc -target x86_64-windows-gnu`, build.py's flags) of every
changed file: OK.

## Bug 2: World 3 tower - the rotating blocks have no collision (open)

**What is there:** 3-tower (03-22, `RT_WARP=2,21,...`) area 0 has CAGE_BLOCK (sprite 438, profile
425, obj-03 - not decompiled; its functions are gm_bs_bases.c transliterations or recompiled)
under OBJ_CENTER / OBJ_CENTER2 (sprites 96 / 149, rotation controllers, obj-13 - not decompiled).
The first block (680, -4984) swings ±45° (+0x104, 0x2000); it is three dBg_ctr_c (at +0x418,
0xE4 apart; the other three of its six are unset): a 240 x 48 bar along the bottom and two 120 x 120
quarters (lower right, upper left), linked in the ctr list (head 0x80429DE4 = the first).

**Recipe:** `s_stock_to_course.txt`, `RT_WARP=2,21,0,0 RT_TEST_POS=5620,700,-4850
RT_TEST_PEEK="10;8154B804+AC:f,8154B804+B0:f,#80955DF0@60+104"`: at frame 5,620 the block is level
(angle 0x0435 .. 0xFE54); player 1 falls from -4850 at x 700 through the lower-right quarter's top
(-4984) and its bottom (-5104) to the floor (-5184 at frame 5,720). Likewise at x 650 (the upper-left
quarter) and from inside (740, -4960). Only static tiles stop him (the pivot's top, -4976).

**Not a stage-6 native, nor any switchable native:** identical (hash files equal, the same fall)
with `RT_GM_VERIFY=orig:@<the stage-6 list>`; with `RT_GM_VERIFY=orig` and the transliterations made
switchable (`-DGM_BS_VERIFY -DGM_BG_VERIFY -DGM_PL_VERIFY -DGM_PF_VERIFY -DGM_EN_VERIFY
-DGM_EB_VERIFY -DGM_G3D_VERIFY -DGM_STAGE_VERIFY -DGM_M3D_VERIFY -DGM_EGG_VERIFY -DGM_UT_VERIFY`);
and in an experiment build where every GM_HLE of every gm_*.c ran its `orig_` body when one exists
(400 natives). The same fall in a full build of dae7b88 (before the stage-6 menus). The player's
background check against dBg_ctr_c (dBc_c, 0x8006CF40-0x800767F0) is recompiled code apart from the
tile lookups (gm_bg.c) and dBg_ctr_c's helpers (gm_bg_scroll.c, switched above). So the cause is
older than stage 6 and outside the natives: the runtime's own hooks (rt_*.c), the recompiler, or the
data - or this placement is not how the blocks are meant to be met (they collide only with what
reaches them in play?). Not found yet.

Next steps proposed: a play recording (`tools\record_play.bat`) of the user climbing the first
blocks in 3-tower, replayed here, to get the exact frame where the player passes through; then a
write watch on player 1's background-cross word (rt_retro.c's PL_BG_CROSS1) and a step through
dBc_c's ctr check (0x80071DC0 / 0x800722C0 / 0x80072790 call fn_80080670, the ctr's
near test) at that frame. A git bisect needs a commit where the blocks work: dae7b88 fails already.

## Shared-file changes

- `runtime/gm_obj_02.c`, `gm_obj_01.c`, `gm_da_wm_actors_b.c`, `gm_da_wm_actors_c.c`,
  `gm_da_wm_kinoko.c`, `gm_file_select.c`, `gm_menu_result.c`, `gm_scenes_b.c`: the 11 natives'
  first line (GM_FN -> GM_FRAME(n), with a comment); bkp_cd840's description.
- `runtime/rt_det.c`: `RT_TEST_PEEK` (a test hook, inert without the variable - words, pointer
  members or an object found by its vtable, logged every n game frames).
- `tools/gm_check_frames.py` (new): the late-frame check above; exit 1 if a native has the pattern.
- `tools/ab_inputs/s_stock_to_course.txt`, `r_castle_roy.txt` (new) and README.md's "Regression
  recipes" section (both recipes).
- No hle_funcs.txt / build list / prologue changes; VERSION untouched.

## CHANGELOG entry draft

**Fix: Roy's castle kept shaking (stage-6 regression).** In 2-castle the rumble of the moving walls
never stopped after Roy's stomp: OBJ_ROY's timer compares against a limit kept in its stack frame,
and the native of fn_2_60090 (obj-02, the ratio helper it calls) wrote its float temporaries into
that frame - its PowerPC body makes its frame after three instructions, gm_prologue.c has no size
for such a frame, so `GM_FN` made none. Fixed with `GM_FRAME(32)`, and the same in the ten other
natives of that shape (obj-01, obj-02, wm-actors-02 / 03 / 04, menu-file, menu-result, scenes-b);
`tools/gm_check_frames.py` finds them. Recipe `r_castle_roy.txt` (README); verified: the recipe
identical to the PowerPC run (18,696 fields), s_stock_quicksave / goal / d_no_input identical,
register verify and self-tests 0 different. `RT_TEST_PEEK` logs memory words in a test run. The
3-tower's rotating blocks (no collision) are reproduced (recipe in the README) but not caused by a
native - still open.
