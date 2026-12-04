# HANDOFF: stage 6, wm-dol-actors (DOL 0x800FD570-0x801015A0)

Branch `stage6/wm-dol-actors`, from main_working 73d8458 (still the latest when merged before the
push: "Already up to date"). What is in it, how it was checked, what to merge into CHANGELOG / TODO /
DECOMP.md / STOCK.md (not edited here). With this branch the world map's DOL region
(0x800F2AD0-0x80106DEC) is decompiled whole, and the old transliteration gm_wmc_worldmap.c is gone.

## What the range is

| unit (PAL) | class | functions | file |
|---|---|---|---|
| 0x800FD570 | dWmLib's unit (fn_800FD570 stays in gm_wm_lib.c, its owner) | - | - |
| 0x800FD590-0x800FD7DC (the end of dWmLib's unit, by use) | the route material names: 64 names of 14 bytes (+ 8) and a count (+ 4), filled from the map model's materials named "mtR..." | 4 | gm_wm_obj_actor.c (new) |
| d_wm_obj_actor.cpp, 0x800FD7E0-0x800FDA4C | dWmObjActor_c's 15 getters (dWmLib by dScWMap_c::m_WorldNo, CourseNo, PathNode), the static init / destroy | 17 | gm_wm_obj_actor.c |
| d_wm_path.cpp, 0x800FDA50-0x800FDB2C | dWmPath_c (constructor, destructor; 404 bytes) | 2 | gm_wm_path.c (new) |
| 0x800FDB30-0x800FE01C (not sliced upstream; by use) | the world-map actors' demo steps: arrival along a direction, checkArriveTarget dispatch, the effects' / sound's end, a demo state machine, two course-type tests; the static init / destroy | 13 | gm_wm_path.c |
| 0x800FE030-0x800FFFDC (one unit: .ctors 0x800FFFC0) | dWmViewClip_c (set, CheckClipSphere), a static id table's checks, **dYoshiMdl_c** (the Yoshi model, a dPyMdlBase_c: vtable 0x8031C280, its joint callback 0x8031C330), the Yoshi colors' static bits, the unit's static init | 49 | gm_yoshi_mdl.c (new) |
| 0x800FFFE0-0x801008FC | daWmMap_c's DOL functions (GetNodePos, GetNodeCount, the point / node / route lookups), the static init / destroy | 18 | gm_wm_map.c (new) |
| 0x80100900-0x80101598 | daWmPlayer_c's DOL functions (checkWalkPlayers, isPlayerStarMode, setEnemyDieByStar, the point / route animations, the screen position, the rumble, ...), the static init and **fn_80101580** (its static destroy) | 23 | gm_wm_player.c (new) |

**126 functions**, all native and register-exact. The unit boundaries are the .ctors entries
(0x800FD9C0, 0x800FDFA0, 0x800FFFC0, 0x80100830, 0x80101430) and their static destroys. Names from
NSMBW-Decomp where they exist (dWmObjActor_c's getters, dWmPath_c, dWmViewClip_c, GetNodePos /
GetNodeCount, checkWalkPlayers / isPlayerStarMode / setEnemyDieByStar; dYoshiMdl_c's methods by
dPyMdlBase_c's vtable slots), otherwise "(by use)". dYoshiMdl_c sits in this region (not the world
map's own code) - its file is named for it.

**How they were written:** the recompiled bodies were converted by a script (frames as `I2_FN`
with the prologues replayed, calls as `BL`, polls as `GM_LOOP`, the float code instruction for
instruction), then **restructured by a second script** (forward skips -> if / if-else,
back-edges -> loops with break / continue, mid-entry loops entered at their test, the jump to the
end of an enclosing block -> an if-else over the rest, a skip flag where a goto left an inner if)
and 12 functions by hand (the jump-table switches as tables, the compare chains as
`wm_chain`, the float range tests as `wm_fle` / `wm_fge` / `wm_fband`, unrolled code as loops with
no poll). **No PowerPC-branch gotos remain.** Compares are `CMPS` / `CMPU` (CR0 as the PowerPC
code leaves it), non-volatiles `NV_R`, the static objects through gm_wm_unit.h's `wmu_sinit` /
`wmu_destroy`. The offsets, r2 constants (named by value: `F_0_5`, `F_M478` ...), r13 globals and
lis / addi addresses are named #defines.

**Dropped stack accesses:** the converter drops every r14-r31 / f14-f31 stack access as a save or
restore. It now classifies them (a store is a save only while the register still holds the
caller's value; a load is a restore only in the epilogue) - over the 126 bodies it found **12
locals** it would have dropped (fn_800FE560: r30 / r31 stored to sp + 12 .. 36 as arguments by
address; fn_800FEED0: r31 to sp + 8 .. 24; fn_800FF320: r30 reloaded from sp + 196, a float's
integer). All 12 are kept.

## Functions moved

**gm_wm_obj_actor.c** (21; 12 from gm_wmc_worldmap.c, 9 recompiled only): rm_ctor 0x800FD590, rm_read 0x800FD630, rm_get 0x800FD720, rm_has 0x800FD750, oa_GetOpenStatus 0x800FD7E0, oa_GetClearStatus 0x800FD800, oa_GetCurrentPlayResultStatus 0x800FD820, oa_IsCourseOmoteClear 0x800FD840*, oa_IsCourseUraClear 0x800FD860*, oa_IsCourseOtasukeClear 0x800FD880*, oa_IsCourseClear 0x800FD8A0, oa_IsCourseFirstOmoteClear 0x800FD8C0, oa_IsCourseFirstUraClear 0x800FD8E0*, oa_IsCourseFailed 0x800FD900, oa_IsCourseFirstClear 0x800FD920, oa_IsCourseOtasukeClearSimple 0x800FD940*, oa_IsCourseOmoteClearSimple 0x800FD960*, oa_IsCourseUraClearSimple 0x800FD980*, oa_IsCourseUraOtasukeClearSimple 0x800FD9A0*, oa_sinit 0x800FD9C0, oa_destroy 0x800FDA30*

**gm_wm_path.c** (15; 11 from gm_wmc_worldmap.c, 4 recompiled only): pa_ctor 0x800FDA50, pa_dtor 0x800FDAC0, ac_reached 0x800FDB30, ac_arrive 0x800FDC30*, ac_arriveXYZ 0x800FDC60*, ac_arriveXZ 0x800FDC70*, ac_endEffects 0x800FDC80, ac_endSound 0x800FDCF0, ac_startDemo 0x800FDD40, ac_demo 0x800FDD60, ac_isCourseType 0x800FDF10, ac_inCourse 0x800FDF40, ac_nop 0x800FDF90, pa_sinit 0x800FDFA0, pa_destroy 0x800FE010*

**gm_yoshi_mdl.c** (49; 43 from gm_wmc_worldmap.c, 6 recompiled only): vc_set 0x800FE030, vc_CheckClipSphere 0x800FE040, ids_get 0x800FE050, ids_allA 0x800FE060, ids_allB 0x800FE110, ids_nop 0x800FE1C0, ym_ctor 0x800FE1D0, ym_cb_dtor 0x800FE2A0*, ym_dtor 0x800FE2E0, ym_createModel 0x800FE360, ym_initialize 0x800FE3B0, ym_getBodyMdl 0x800FE3F0, ym_loadRes 0x800FE400*, ym_createMdl 0x800FE560, ym_calc 0x800FE760, ym_calc2 0x800FE830, ym_play 0x800FE8F0, ym_draw 0x800FE9E0, ym_setAnm 0x800FEA90, ym_setPersonalAnm 0x800FEAA0, ym_setFootAnm 0x800FEB40, ym_setBodyAnm 0x800FEC10, ym_releaseBodyAnm 0x800FEDD0, ym_setAnmBind 0x800FEED0, ym_setFrame 0x800FF000, ym_setBodyFrame 0x800FF060*, ym_setRate 0x800FF0C0, ym_setBodyRate 0x800FF120, ym_anmResult 0x800FF180, ym_getAnmResFile 0x800FF210, ym_cb_execA 0x800FF230, ym_cb_execC 0x800FF320*, ym_getJointMtx 0x800FF590, ym_headPos 0x800FF660, ym_mtx23 0x800FF680, ym_setMtxJ 0x800FF6A0, ym_getMtxJ 0x800FF6B0, ym_setMtx 0x800FF6C0, ym_getMtx 0x800FF730, ym_tongue 0x800FF740, ym_tongueMtx 0x800FFA50, ym_head 0x800FFC40, ym_tongueLen 0x800FFDB0, ym_setFunbariRate 0x800FFE20, ym_getFaceJointIdx 0x800FFE60*, yc_clearSeen 0x800FFE70, yc_isSet 0x800FFF50*, yc_clearFlag 0x800FFF90, ym_sinit 0x800FFFC0

**gm_wm_map.c** (18; 14 from gm_wmc_worldmap.c, 4 recompiled only): mp_createStatic 0x800FFFE0, mp_findPoint 0x80100030*, mp_getPointPos 0x80100200, mp_getPos 0x80100270, mp_pointIndex 0x801002C0, mp_pointIndexIn 0x801002D0, mp_findStart 0x801002F0, mp_findFlag 0x80100390*, mp_routeCount 0x80100430, mp_routeFrom 0x801004B0, mp_getNode 0x80100530, mp_findNode 0x801005C0, mp_GetNodePos 0x801006C0, mp_nodePos 0x801006E0, mp_nodePos2 0x80100700*, mp_GetNodeCount 0x80100720, mp_sinit 0x80100830, mp_destroy 0x801008E0*

**gm_wm_player.c** (23; 10 from gm_wmc_worldmap.c, 13 recompiled only): pl_checkWalkPlayers 0x80100900, pl_countPlayers 0x80100940*, pl_anmOfPoint 0x80100970, pl_speedOf 0x80100A00, pl_nameOf 0x80100A50*, pl_pointAnm 0x80100AA0, pl_pointWait 0x80100B40*, pl_routeAnm 0x80100BD0, pl_isFaceFront 0x80100CA0, pl_screenPos 0x80100D90, pl_screenPosOf 0x80100DA0, pl_isKind78 0x80100F70, pl_rumble 0x80100F90*, pl_rumble3 0x80101070*, pl_rumble2 0x80101080*, pl_isPlayerStarMode 0x80101090*, pl_allWalked 0x801010B0*, pl_startSound 0x80101110*, pl_setEnemyDieByStar 0x80101170*, pl_starHit 0x80101230*, pl_onShipPoint 0x801012F0*, pl_sinit 0x80101430, pl_destroy 0x80101580*

(`*`: recompiled only - not in gm_wmc_worldmap.c, now listed.)

## Shared-file changes

- `runtime/gm_wmc_worldmap.c`: **deleted** - its last 90 functions were all in this range (every
  E() line); its hle_funcs.txt section (header + 90 names) removed.
- `runtime/hle_funcs.txt`: a new commented section at the end, 126 names ("the world map's last
  DOL units").
- `build.py` / `build_linux_clang.sh`: `gm_wmc_worldmap` out; `gm_wm_obj_actor`, `gm_wm_path`,
  `gm_yoshi_mdl`, `gm_wm_map`, `gm_wm_player` in (before rt_plat_win / rt_plat_linux).
- `runtime/gm_wm_lib.c`: the call to fn_80100940 by plain symbol -> `hle_fn_80100940` (now listed).
- `runtime/gm_wm_enemy.c`: the calls to `isPlayerStarMode__12daWmPlayer_cFv_80101090` /
  `setEnemyDieByStar__..._80101170` (plain, with the old address suffix) -> their `hle_` entries.
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py (25 entries for the newly listed
  functions; the range was already in RANGES).
- `runtime/gm_wm_actors.h` (new): the float register macros, `wm_chain` / `wm_fle` / `wm_fge` /
  `wm_fband`, the self-tests' declarations.
- Docs that mention gm_wmc_worldmap.c (TODO.md, older HANDOFFs, CHANGELOG) are the coordinator's.

## Verification

The user's orig/ + disc, the common environment of tools/ab_inputs/README.md, each run in its
own root with a fresh nand/; the final numbers are from the committed build (after the merge).

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 126>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (640 s) | 28,476 | 0 |
| s_stock_1-1 (300 s) | 14,081 | 0 |
| d_no_input (300 s) | 14,982 | 0 |
| the goal recipe (1-1 cleared, the world map, 1-2; 420 s) | 18,657 | 0 |

(Earlier builds of the branch - before the naming pass - gave the same: quicksave 28,658,
1-1 13,976, no input 16,171 fields, 0 different. The runs are slower than the README's because two
share two cores.)

**Register verify** (`RT_GM_VERIFY=<110> RT_GM_VERIFY_REGS=1`, s_stock_quicksave; left out: the 5
static inits and 4 destroys, the destructors that may delete (dWmPath_c, dYoshiMdl_c and its
callback), the actors' creation (0x800FFFE0) and the Yoshi model's resource / model creation
(0x800FE360, 0x800FE400, 0x800FE560)): 51 of the 110 reached, **1,179,134 calls**. **The only differences are
4 calls of fn_800FDD60** (the actors' demo step machine, 62 calls): poll counts (41 vs 800, 1669 vs
1667, 1639 vs 1637, 0 vs 758) - a second-run artifact: the step calls the actor's virtual
animation functions (set / done / loop), which the PowerPC run has already applied to the actor's
model outside the verified range, so the native's run finds the animation in another state and
loops a different number of times. Memory in the range and every register agree on all 62 calls;
the strict A/B (no double run) is identical.

**Self-tests** (`RT_GM_SELFTEST=wmobj,wmpath,yoshimdl,wmmap,wmplayer RT_GM_VERIFY_REGS=1`,
s_stock_1-1; run once from daWmPlayer_c::checkWalkPlayers' first call on the world map, where the
map, the players and dInfo_c exist): wmobj 17 functions x 300 (the route names' lookups over
scratch names, the 15 getters over random course / node parameters), wmpath 10 x 300 (dWmPath_c's
constructor / destructor without delete over scratch, the arrival checks, the course-type tests),
yoshimdl 12 x 300 (dYoshiMdl_c's matrix / resource / strain-rate / face-joint accessors over a
scratch object, the Yoshi colors' bits), wmmap 11 x 200 (daWmMap_c's lookups over the live map,
read only: points by name / flag / index, the start, node counts, nodes by name, routes),
wmplayer 15 x 300 (the point / route animation switches, speeds, names, the facing band, and the
lookups over the live players / map): 65 entries, 107 functions with the nested calls, **1,153,900 verified calls, 0 different**.

**Reached by no input and not self-tested** (see the open items): dYoshiMdl_c's model work - the
constructor, initialize, _calc / calc2 / play / draw, the animation setters (setAnm,
setPersonalAnm, _setFootAnm, _setBodyAnm, releaseBodyAnm, setAnmBind, setFrame / setBodyFrame /
setRate / setBodyRate, the anim result), the joint callback, getJointMtx, the head / tongue
(0x800FF660, 0x800FF680, 0x800FF740, 0x800FFA50, 0x800FFC40, 0x800FFDB0) - and daWmPlayer_c's
star / rumble path (0x80100F90, 0x80101070, 0x80101080, 0x80101110, 0x80101230,
setEnemyDieByStar), daWmMap_c's 0x80100700. These are the converter's output with the same
structuring as the verified ones; they have no test beyond that.

## CHANGELOG entry (draft)

### Stage 6: the world map's last DOL units (wm-dol-actors)
**The rest of the world map's DOL region is the game's own code** (126 functions, DOL
0x800FD590-0x80101598): dWmObjActor_c's getters and the route material names before them
(gm_wm_obj_actor.c), dWmPath_c and the map actors' demo steps (gm_wm_path.c), dWmViewClip_c and
dYoshiMdl_c - the Yoshi model, which lives in this region - (gm_yoshi_mdl.c), daWmMap_c's and
daWmPlayer_c's DOL functions with their units' static objects (gm_wm_map.c, gm_wm_player.c).
Register-exact and structured: converted from the recompiled bodies by a script, restructured by
a second one (no PowerPC-branch gotos; 12 functions by hand), then named. The converter now keeps
stack locals of r14-r31 (12 in these bodies). gm_wmc_worldmap.c, the old transliteration, is gone:
its last 90 functions moved here.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 126>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (28,476 / 14,081 / 14,982 / 18,657
fields); register verify 51 functions, 1.18 million calls, the only differences the demo step's poll counts (a second-run
artifact); self-tests wmobj / wmpath / yoshimdl / wmmap / wmplayer, 65 entries, 1.15 million verified calls, 0 different.

**Open:** dYoshiMdl_c's model code and daWmPlayer_c's star / rumble path are reached by no input.

## docs/DECOMP.md table row (draft)

| dWmObjActor_c, dWmPath_c, dWmViewClip_c, dYoshiMdl_c, daWmMap_c / daWmPlayer_c (DOL functions), the actors' demo steps (by use) | gm_wm_obj_actor.c, gm_wm_path.c, gm_yoshi_mdl.c, gm_wm_map.c, gm_wm_player.c | 126 | 0x800FD590-0x80101598 | stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-tests wmobj / wmpath / yoshimdl / wmmap / wmplayer; structured |

## Open items

1. **dYoshiMdl_c** (about 30 functions) is reached by no input: no Yoshi in 1-1 or on the World 1
   map. A directed test was tried and dropped: a course starts with the player on Yoshi when
   daPyMng_c::mCreateItem[the character] has CREATE_ITEM_YOSHI (dAcPy_c's creation, 0x80140E10,
   then createYoshi with getYoshiColor), but dInfo_c::startGame (gm_info.c) and
   checkCorrectCreateInfo (gm_py_mng.c) rewrite mCreateItem from the start info at the course
   start, so setting it from the world map (the only place this range runs) doesn't survive. A
   hook after startGame in gm_info.c / gm_py_mng.c (another owner's file) - or a recorded play
   that rides Yoshi (tools/record_play.bat) - would reach the model's create / calc / draw /
   animations, and the in-course Yoshi too.
2. daWmPlayer_c's star path (setEnemyDieByStar, the star hit's effect / rumble / sounds) needs a
   World 2+ map with an enemy and a star used on it (the same gap as dWmEnemy_c's modes in
   ASSIGNMENTS.md).
3. The demo step's poll-count artifact (above) could be silenced with GMV_IGNORE_POLLS if the
   coordinator prefers clean verify logs; left as is so it stays visible.
4. Some fields are named "(by use)" with their offset (YM_544, PL_756, ...): their meaning wasn't
   needed for the decompilation; the upstream headers have them as padding.
