# HANDOFF: stage 6, dol-layout-1 (the DOL's 2D: d2d's rest, m3d::proc_c, dCourseSelectGuide_c, TileRenderer, dSmallScore_c's rest)

Branch `stage6/dol-layout-1`, from main_working c52123d, with main_working 3ea28fb merged in (the render_scale tileset fix in rt_gxgl.inc and its CHANGELOG entry; nothing of this row's files).

## Extents

The DOL's E2 **0x80006780-0x80015D60**: every function there that was recompiled only - **300** - is in the new **runtime/gm_d_layout_1.c**, register-exact and structured:

| extent | what | in gm_d_layout_1.c | already native elsewhere (left where they are) | reached (count) |
|---|---|---|---|---|
| 0x80006780-0x80006790 | the DVD / debugger stubs (DVDDiskCheck, DBClose) | 1 | - | 1 |
| 0x80006790-0x80007510 | d_2d.cpp's resource side: m2d::EmbedLayoutBase_c's archive load / free (dDvd::loader_c), nsmbw::ArcResourceAccessor (its destructor, GetResource), d2d::drawBtween (fn_800067D0) | 21 | 16 (gm_d_2d.c: d2d::draw / drawBefore / drawAfter, ResAccMult_c, Multi_c, the find*ByName) | 16 |
| 0x80007510-0x8000D740 | the 2D / GX drawing helpers after it (MakeScene, the immediate-mode GX draws of the lighting / mask / texture effects and their texture-object set-up, the material cull mode) | 39 | 2 (gm_d_2d.c) | 20 |
| 0x8000D740-0x8000FBF0 | m3d::proc_c (returnUnknown) and its users: the projection / scene-proc helpers, the anim and light-set helpers (by use) | 42 | - | 14 |
| 0x8000FBF0-0x800141E0 | dCourseSelectGuide_c (d_CourseSelectGuide.cpp): the constructor / destructor, createLayout, execute, draw, doDelete, ScissorMaskSet, WaKuPosSet, RestNumberDisp, RestAlphaDisp, CourseNumberSet, CollectionCoinSet, isArrowDispRequest, WorldCourseNumberWrite, ControllerConnectCheck, all 96 state functions (8 state machines x 4 states x initialize / execute / finalize), the state-manager thunks and the unit's static init (0x800129A0) | 144 | 3 (gm_state_ids.c: dStateBase_c's doBegin / doExecute / doEnd) | 56 |
| 0x800141E0-0x80014330 | dStateBase_c pieces (by use) | 2 | 2 (gm_state_ids.c) | 0 |
| 0x80014330-0x80014F10 | TileRenderer (constructor, destructor, setPosition, setVars), TileRenderer::List (add, remove), the scene leafs that draw them (by use) | 34 | 3 (gm_d_smallscore.c) | 30 |
| 0x80014F10-0x80015D60 | dSmallScore_c (d_SmallScore.cpp): constructor, destructor, createLayout, doDelete, setPlayer1upColor, setPlayer1000Color, setPlayer100Color, chgColor, setNormalOrBlueColor, ScissorMaskSet, BigSmallAnime, MakeStart, UpMove, DispWait, GoalScoreDisp, CreateSmallScore, PosSet | 17 | 3 (gm_d_smallscore.c: execute, draw, PositionSet) | 12 |
| **total** | | **300** | 29 | **149** (192 with the self-test) |

Names: the symbol map's where it has them (TileRenderer's, SetCullModeForMaterial, m3d::proc_c::returnUnknown, the mis-attributed SDK names the symbol map gives some of these addresses - DVDDiskCheck, DBClose, CBGetBytesAvailableForRead, WPADGetDpdSensitivity, GKI_init_timer_list, MakeScene - kept as the HLE names since that is what the other files call), and NSMBW-Decomp's d_CourseSelectGuide.cpp / d_SmallScore.cpp for **127** functions, matched by source order and checked by size (the empty initialize / finalize states are 4 bytes; GoalScoreDisp is the lone 4-byte `blr` between DispWait and PositionSet) - those names are in each function's comment, "(NSMBW-Decomp)". The rest are named by address, `<unit>_<5 hex>`, "(by use)", each with a comment of its size, its calls and its virtual calls. Addresses are #defines (201: the symbol map's names, SDA names, `S_` strings, `F_` / `D_` float constants from the DOL, `GX_FIFO` for 0xCC008000); field offsets that the headers do not name stay numbers.

**Functions moved:** none from other files' bodies; all 300 were recompiled only. One duplicate entry removed (below).

## Shared-file changes

- runtime/gm_d_2d.c: **one line removed**, `GM_HLE(fn_800067D0) { GM_TAIL(F_M2D_BETWEEN, 0); }` (d2d::drawBtween). fn_800067D0 was not listed in hle_funcs.txt, so that entry was never active; it now lives (listed, register-exact) in gm_d_layout_1.c and the two definitions would clash at link.
- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): dol-layout-1 ...", with the 300 names.
- build.py (RUNTIME, after gm_d_bg, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_d_layout_1 added.
- tools/gm_prologues.py RANGES: `(0x80006780, 0x80015D60)` added; runtime/gm_prologue.c regenerated (sh tools/gen.sh && python3 tools/gm_prologues.py).
- Callers switched to `hle_` entries (plain-symbol calls to now-listed functions; only `BL(.., name)` / `name(ctx, base);` code changed, comments untouched):
  - gm_boss_04, gm_da_wm_actors_a, gm_obj_07, gm_obj_12, gm_yoshi_mdl: 8000D660
  - gm_boss_05, gm_char_change, gm_file_select, gm_game_display, gm_menu_result, gm_menu_select_stock, gm_menu_windows, gm_profile: CBGetBytesAvailableForRead
  - gm_coin_course, gm_fukidashi, gm_menu_mode_model, gm_menu_multi: 80006AA0, 80006AF0, 80006BE0, 80006BF0, CBGetBytesAvailableForRead
  - gm_d_bg: 8000F270, 8000F2E0, 8000F320, 80014630, 80014640, 80014670, 80014680, 80014690, 800146C0, 80014710, 80014750, 800147E0, 80014910, GKI_init_timer_list
  - gm_da_wm_actors_b: 80014970, 80014A20, 80014A30, 80014B30, 80014BE0
  - gm_en_03: 8000F0F0, 8000F1B0, 80014660, 800146A0, 800146F0 and TileRenderer's ctor / dtor / setPosition / setVars / List::add / List::remove
  - gm_en_04: 80008A70, 80008C50, 80009220, 80009400, 800099D0, 80009BD0, 800146A0 and TileRenderer's six
  - gm_en_05: 800146A0, 800146F0 and TileRenderer's (all but setVars); gm_en_13: TileRenderer's six; gm_en_14: 800146F0 and TileRenderer's (all but setVars)
  - gm_en_09: 8000D500; gm_en_15: 800077A0, 80007860
  - gm_obj_01: 8000AFA0, 8000D000, 8000D660; gm_obj_02: 8000D5B0; gm_obj_03: 8000D5B0, 8000E060; gm_obj_06: 8000D500, 8000D660; gm_obj_08: 8000D660, 8000D930; gm_obj_09: 8000AB50; gm_obj_13: 8000A0C0, 8000A3D0, 8000D500, 8000D5B0; gm_obj_14: 80007BC0, 80007DE0, 80008440, 800086C0, 8000D500, 8000D5B0; gm_obj_17: 8000F030
  - gm_scenes_a: 800067D0, CBGetBytesAvailableForRead, MakeScene; gm_scenes_b: 800067D0, 8000FC30, 80010140, 80010290, 80010950, 80010B10, 80010B40, 800125C0, CBGetBytesAvailableForRead, MakeScene

## How it was made

Converted from the recompiled bodies by a script (the prologue and epilogue folded into `I2_FN`, the frame's stack stores kept, `_savegpr` / `_restgpr` users keeping r11 = sp + frame), restructured by a second one (Ramsey-style: dominator tree, loop headers, merge nodes; **0 gotos**, 40 loops (`for (;;)`), 12 `do { } while (0)` blocks, 3 skip flags, 1 switch - CourseNumberSet's jump table, each case ending in break and a `default: rt_fatal`), then named (lis / addi pairs folded into the named address, `cr_cmp` + branch folded into `CMPS` / `CMPU`, float loads / stores as `LFS` / `STFS` / `LFD` / `STFD`, `FS` for frsp). Calls stay as the original made them: `BL(ra, callee)`, the virtual calls through CTR (`BCTRL`), tail calls as the callee's call; `GM_LOOP()` on each back edge.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the build of build_linux_clang.sh's flags (zig cc); at most four runs in parallel.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 300>`, the final code before the merge, 600 s each:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave | 29,209 | 0 |
| s_stock_1-1 | 30,406 | 0 |
| d_no_input | 27,618 | 0 |
| the goal recipe (s_stock_1-1's start, then `RT_TEST_POS=5500,4600,-480` and walking right: setDemoGoal at frame 6,919, the course clear and its small scores) | 27,030 | 0 |

After merging main_working 3ea28fb and rebuilding, the same four (420 s each): **21,927 / 20,308 / 25,798 / 22,143 fields, 0 different** (the goal recipe reached setDemoGoal in both runs). An earlier round on the same code (before the comments / self-test hook were added) gave the same: 25,803 / 25,879 / 25,821 / 23,701 fields, 0 different. No "no prologue" in any log.

**Reach** (`RT_GM_VERIFY=count:<all 300>` on the four inputs, 600 s): **149 of the 300** run, 0 different; with the self-test's 86 leaf functions, **192**.

**Register verify** (`RT_GM_VERIFY=<99 functions> RT_GM_VERIFY_REGS=1`, 420 s each): the reached ones without the constructors / destructors (17), the static init (0x800129A0), the loaders, allocators and frees (13: the archive requests / removes, the two createLayouts, the doDeletes, the mAllocator set-ups, MakeScene), the GX draws (13) and six boot-time functions whose second run stalls boot (below).

| run | functions reached | calls | with differences |
|---|---|---|---|
| s_stock_quicksave (20,010 fields) | 80 | 643,129 | 16 |
| s_stock_1-1 (20,688 fields) | 80 | 666,845 | 16 |
| d_no_input (22,562 fields) | 39 | 7,449,965 | 5 |
| the goal recipe (19,929 fields) | 80 | 426,114 | 18 |

Every difference is the second run's (the verifier runs the PowerPC version first and then the native one on the state it left; the heap and lists outside the compared ranges are not put back):
- **poll counts only** - dCourseSelectGuide_c::execute (fn_80010950), CourseNumberSet (fn_80010B50), executeState_GuideOnStageAnimeEndCheck (fn_80011310), the state-manager thunk fn_80010FE0.
- **timers and state the first run already advanced** - the course select guide's state functions decrement their on-stage timers and change state (executeState_WorldCourseOnStageWait fn_80010F70, executeState_GuideOnStageWait fn_80011240, executeState_GuideDisp fn_80011420, executeState_ScrollGuideOnStageWait fn_800122C0: r0 / r3 / CR, the timer one lower, the state already changed), and the state manager's execute thunk fn_80012810 (r3 / r4 of the state it called). ControllerConnectCheck (fn_800126A0: r3) only rewrites its text boxes when the attached extension changed, which the first run already recorded.
- **r5 = 0x9032 vs 0x1032** - ScissorMaskSet of both classes (fn_800105C0, fn_800156B0) and dSmallScore_c::MakeStart (fn_80015860, which calls it): a volatile register dGameCom::GetAspectRatio leaves - the MSR with EE cleared by an interrupt disable on the path the first call takes; the functions' own stores match.
- **a counter / a refcount bumped twice** - the texture-object set-ups fn_80007BC0, 80009220 (one byte at +0x6 one higher), fn_80008A70 (r3: fn_80007510 reports "already set up" the second time).
- **allocations** - the scene leafs fn_80014A20 / fn_80014A30 (r3: the next block).
- **TileRenderer::List::remove** - the list links at +0x4 / +0x8 already cleared by the first run's unlink (r5 once: the neighbour it no longer finds).
- **fn_8000F2E0** (goal recipe only) - a 5-instruction virtual-call thunk: f7, which its callee (an animation's frame update) leaves; the thunk's own registers match.

Left out of the list as their second run cannot match and breaks the boot: DVDDiskCheck (0x80006780, a tail call into the DVD driver's command issue: the second issue waits for ever), fn_80007230 (an archive's resource lookup: poll counts only, but run twice it stalls the title screen), fn_80007520 (a camera / projection set-up that returns 1 once, then 0), fn_8000A0C0 (a texture-object set-up: its counter at +0x6), fn_8000F4B0 (allocates a scene object: r3, the next block), fn_8000D660 (r4, a volatile its callee fn_8025C8E0 leaves when the flag it sets is already set). They are covered by the strict A/B only.

**Self-test** (`RT_GM_SELFTEST=dollayout1`, s_stock_quicksave, with RT_GM_VERIFY_REGS=1; hooked on executeState_GuideDisp's entry): 86 leaf functions x 300 rounds over a scratch object (0x2000 bytes at 0x80380000, the object at +0x1000; the low 128 KB compared and put back too): **25,800 calls, 0 different**. Some random pointers in the scratch make a few functions store to unmapped hardware addresses (the log's "[hw] unexpected hardware register write", the same three words from both versions); nothing reads them back.

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into default.

## CHANGELOG entry (draft)

## 2026-12-15 - Claude: stage 6 - the DOL's 2D: d2d's rest, m3d::proc_c, dCourseSelectGuide_c, TileRenderer, dSmallScore_c's rest (`gm_d_layout_1.c`)

DOL 0x80006780-0x80015D60, 300 functions native (all that were recompiled only there): d_2d.cpp's
resource side (the layout archives' load / free, nsmbw::ArcResourceAccessor, d2d::drawBtween), the
GX drawing helpers after it (MakeScene, the immediate-mode draws and their texture-object set-ups),
m3d::proc_c and its users, the world map's course select guide dCourseSelectGuide_c whole (its 8
state machines' 96 state functions, CourseNumberSet's course names, the collection coins, the rest
counts, the controller check), TileRenderer and its list, and dSmallScore_c's rest (the colours,
MakeStart, UpMove, DispWait, CreateSmallScore). Written by converting the recompiled bodies with a
script, structured (no gotos) and named from the symbol map and NSMBW-Decomp (127 functions);
tools/gm_prologues.py covers 0x80006780-0x80015D60 now.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 300>`; register-exact verify): s_stock_quicksave,
s_stock_1-1, d_no_input and the goal recipe identical (29,209 / 30,406 / 27,618 / 27,030 fields);
149 of the 300 reached; register verify of 99 on the four inputs: only the second run's differences
(state already advanced, polls, allocations); self-test dollayout1 86 x 300, 0 different.

## DECOMP.md row (draft)

| dol-layout-1: the DOL's 2D - d2d's resource side and GX helpers, m3d::proc_c and its users, dCourseSelectGuide_c whole, TileRenderer, dSmallScore_c's rest (DOL 0x80006780-0x80015D60) | gm_d_layout_1.c | 300 | track B, register-exact, structured; strict A/B identical (4 inputs), register verify, count 149 / 300, self-test dollayout1 | **on** | 2026-12-15 (dol-layout-1) |

## Open items

1. **Unreached (108 with the self-test):** the GX draw variants and their set-ups the four inputs never draw (fn_800077A0, 80007860, 80008440, 800086C0, 8000AA70-8000D5B0: 17), d_2d.cpp's ArcResourceAccessor destructor and three loader helpers (fn_800067E0, 80006870, 80006930, 80006D90), m3d::proc_c's users that the inputs' actors do not create (0x8000D740-0x8000FBA0: 23), dCourseSelectGuide_c's destructor-side thunks 0x8000FE50-0x800100D0 (10), its Up / Down / Left / Right arrows' state functions (28), the Shadow and ScrollGuide states past their OnStageWait (11) - the arrows and the map-view scroll, which a directed world-map input that walks between courses and scrolls the map view would reach -, seven 16-byte state thunks 0x80012850-0x800128F0, the two dStateBase_c pieces (fn_800141E0, 80014200), four TileRenderer scene-leaf helpers (fn_800147E0, 800148B0, 800149C0, 80014B80), and dSmallScore_c::setPlayer1upColor / setNormalOrBlueColor (a 1-up popup / the blue variant).
2. Six boot-time functions (above) are covered by the strict A/B only; the register-verify list also leaves out the ctors / dtors, the static init, the loaders / allocators and the GX draws.
3. Field offsets of dCourseSelectGuide_c / dSmallScore_c stay numbers (NSMBW-Decomp's headers name most of them; a later naming pass could add #defines), and the 173 functions without a decomp name are named by address.
4. The symbol map's SDK names for several addresses here (DVDDiskCheck, DBClose, CBGetBytesAvailableForRead, WPADGetDpdSensitivity, GKI_init_timer_list) are wrong (they are game code: a DVD tail call, an empty stub, an 8-byte getter, ...) but other files call them by those names, so they were kept.
