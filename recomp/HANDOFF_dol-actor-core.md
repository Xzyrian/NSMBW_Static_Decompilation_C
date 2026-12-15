# HANDOFF: stage 6, dol-actor-core (the actor core)

Branch `stage6/dol-actor-core`, from main_working 3ea28fb (no newer commits on main_working when last fetched, 2026-12-15).

**STATUS: paused at the user's request (2026-12-15, a local A/B setup is coming).** Committed locally, not pushed. Where it stopped is under "Open items".

## Extents

E2 **0x800613B0-0x8006CF40** and **0x8008DED0-0x8008F920**: the 311 functions of the two ranges that were recompiled only, all in the new **runtime/gm_actor_core.c**. The older natives in these units (gm_d_actor.c, gm_d_base.c, gm_d_actorcreate.c, gm_d_cd.c ...), the state-ID template copies (gm_state_ids.c) and the rt_lyt.c hooks (dAudio::setMainBgmNo / setBgmMode) stay where they are.

| extent | what | functions |
|---|---|---|
| 800613B0-80061D50 | daLightBase_c (by use) | 21 |
| 80061D50-80062B60 | daRotObjsBase_c | 28 |
| 80062B60-80063E00 | daSpinChildBase_c | 33 |
| 80063E00-80064110 | the unit after daSpinChildBase_c (by use) | 2 |
| 80064110-800660C0 | dStageActor_c (NSMBW-Decomp's dActor_c, d_actor.cpp), the rest | 28 |
| 800660C0-80066380 | dActorGroupIdMng_c | 6 |
| 80066380-80066FB0 | dActorMng_c | 23 |
| 80066FB0-80068040 | dActorState_c / dActorMultiState_c | 34 |
| 80068040-80069020 | dActorCreateMng_c, the rest | 4 |
| 80069020-80069240 | dHeapAllocator_c | 8 |
| 80069240-80069530 | dAttention_c | 6 |
| 80069530-8006C090 | dAudio | 74 |
| 8006C090-8006C420 | dAcPy_c helpers (by use) | 6 |
| 8006C420-8006C6D0 | dBase_c, the rest | 3 |
| 8006C6D0-8006CF40 | dBaseActor_c (the symbol map's dActor_c), the rest | 3 |
| 8008DED0-8008ED70 | dCoin_c, dCdFile_c / dCd_c (the symbol map's dCourse_c), dCurtainMng_c | 8 |
| 8008ED70-8008F110 | dCyuukan_c | 8 |
| 8008F110-8008F460 | dDvd / dDvdLoader_c | 4 |
| 8008F460-8008F920 | d_dylink (dDyl / dDynamicModuleControl) | 12 |

Names: the symbol map's; NSMBW-Decomp's (reference only) for 43 functions, where the older natives' comments already used them or a unit lines up one to one with its source file ("by its order"); the rest by address with a calls / uses comment. Converted by a script (prologue folded into I2_FN / GM_FN, branches structured: no gotos), the two sound-handle searches 0x8006BBA0 / 0x8006BDB0 by hand with a helper (audio_findFreeHandle).

**Functions moved:** none (all 311 were recompiled only).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): dol-actor-core ...", 311 names.
- build.py (before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_actor_core.
- tools/gm_prologues.py RANGES: (0x800613B0, 0x8006CF40), (0x8008DED0, 0x8008F920); runtime/gm_prologue.c regenerated.
- Removed 22 older GM_HLE definitions that were never listed in hle_funcs.txt (dead code) and would now clash with the new entries: gm_d_actor.c (fn_80064880, 80064A50, 800656C0, 80064B00, 80064BC0, 80064C00, _vf90, killedByLevelClear, _vfA4, _vfA8, _vfAC, _vf94, _vfCC, _vfD0), gm_d_actorcreate.c (fn_80068140, 80068230, 800682F0, 80068310; with the statics acm_set_next / acm_initial_next they alone used), gm_d_base.c (fn_8006C680, specialDraw1/2__8dActor_cFv), gm_d_cd.c (fn_8008EAF0; with cd_scrl_area). Their block comments now point to gm_actor_core.c.
- Wire step: plain-symbol calls to the 311 switched to their `hle_` entries in 78 gm_*.c files (boss_01-05, char_change, coin_course, d_acpy, d_actor, d_actorcreate, d_base, d_bg, d_cd, da_wm_*, en_01-19, file_select, fukidashi, game_display, info, menu_*, obj_01-18, pl_base, profile, py_demo, py_mng, sc_stage, scenes_a/b, wm_demo_actor, wm_enemy, wm_scene, wm_se, yoshi_mdl). Mechanical; this touches many files, so expect merge conflicts with rows that also wire their callers - redo with the same regex rather than hand-merge.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, build_linux_clang (zig cc).

**Strict A/B** (native vs `RT_GM_VERIFY=orig:<all 311>`), final binary (with the improved verify ranges):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (420 s) | 29,644 | 0 |
| s_stock_1-1 (420 s) | 28,102 | 0 |
| d_no_input (stopped early by the pause) | 13,754 | 0 |
| goal recipe (s_stock_1-1 + jumps, RT_TEST_POS=5500,4600,-480; stopped early) | 13,595 | 0 |

The previous binary (same native code, smaller verify ranges) was identical on all four full runs: quicksave 30,362, 1-1 29,344, no input 22,746, goal 27,307 fields, 0 different; and the first binary: quicksave 26,091, 1-1 26,808, 0 different.

**Reach** (`RT_GM_VERIFY=count:<all 311>`, the four inputs): **130 of 311**, 0 different.

**Register verify** (`RT_GM_VERIFY=<224: without constructors / destructors / static init / allocators and frees / create and Delete callers, dAudio::init (it waits for the sound thread with interrupts off: hangs), the d_dylink functions (a REL module linked twice is fatal)> RT_GM_VERIFY_REGS=1`), previous binary (verify ranges were only the stores through r3 itself):

| run | functions reached | calls | with differences |
|---|---|---|---|
| s_stock_quicksave (31,185 fields, with the self-test) | 123 | 887,151 | 14 |
| s_stock_1-1 (29,450) | 72 | 602,745 | 14 |
| d_no_input (29,532) | 77 | 2,071,073 | 15 |
| goal (29,449) | 72 | 886,477 | 15 |

Every difference read as the second run's (the PowerPC version runs first on the same state, interrupts off; memory outside the declared ranges is not put back):
- poll counts only: fn_800651C0, fn_80066EC0, FUN_8006a6a0, fn_8006A730, isLoadedSceneSnd
- the MSR the PowerPC run sees with EE cleared (1032 vs 9032): execute__6dAudioFv r5, fn_8006A6E0 r4 (left by its callee fn_8019B9C0)
- state the first run changed outside the ranges: fn_80066890 (takes the next free slot: r3 one higher; its range is now the 32 slots, A(0)+0x248), fn_8006CC00 dBaseActor_c::calcSpeed f2 (speed fields; range now 248 bytes), fn_8008F380 (clears +16; range now 24), fn_8006A010 (clears a global table of 4 sound objects: r3 0), pauseMove / pauseOffMove r4 (pause flags), setNextScene r3 / cr, updateBgmInfo ctr (a virtual callee's path)
- dActorState thunks fn_800675D0, 80067690, 800676B0, 800676D0: one-line tail dispatchers to the actor's state functions; f3 / f5 / r4 / cr come from the actor's state code running twice (the actor is not in their range)
The rerun with the wider ranges (final binary) was not done yet: see open items.

**Self-test** (`RT_GM_SELFTEST=actorcore`, hooked on dBaseActor_c::calcSpeed 0x8006CC00): 59 leaf functions x 300 rounds ran on s_stock_quicksave; the totals are in the report at exit (the run was a register-verify run; recheck the per-function totals in the next run's report).

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into default.

## CHANGELOG entry (draft)

### Stage 6: the actor core (dol-actor-core)
The actor core of the main program (DOL 0x800613B0-0x8006CF40, 0x8008DED0-0x8008F920) is native: daLightBase_c, daRotObjsBase_c, daSpinChildBase_c, the rest of dActor_c / dStageActor_c, dActorGroupIdMng_c, dActorMng_c, dActorState_c / dActorMultiState_c, dHeapAllocator_c, dAttention_c, dAudio, dBase_c / dBaseActor_c, dCdFile_c / dCd_c, dCyuukan_c, dDvd / dDvdLoader_c and d_dylink: 311 functions in gm_actor_core.c, structured, named from the symbol map and NSMBW-Decomp. Strict A/B identical on quicksave / 1-1 / no input / goal.

## DECOMP.md row (draft)

| the actor core (STOCK.md stage 6: daLightBase_c, daRotObjsBase_c, daSpinChildBase_c, dActor_c / dStageActor_c rest, dActorGroupIdMng_c, dActorMng_c, dActorState_c, dHeapAllocator_c, dAttention_c, dAudio, dBase_c / dBaseActor_c rest, dCd_c rest, dCyuukan_c, dDvd, d_dylink) | `gm_actor_core.c` | **311 on** (0x800613B0-0x8006CF40, 0x8008DED0-0x8008F920, recompiled-only ones) | 2026-12-15: strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input, goal; reach 130/311; register verify: second-run artifacts only (polls, MSR EE, state outside ranges); self-test 59 x 300 |

## Open items (where it stopped)

1. Register verify on the final binary (wider ranges) not rerun; expected to remove the fn_80066890 / calcSpeed / fn_8008F380 entries. Command: `RT_GM_VERIFY=@<the 224 list> RT_GM_VERIFY_REGS=1` on the four inputs (+ `RT_GM_SELFTEST=actorcore` on quicksave), and read the self-test totals.
2. d_no_input and goal A/B on the final binary were cut short by the pause (13.7k / 13.6k fields, 0 different); rerun full length.
3. Reach: daLightBase_c / daRotObjsBase_c / daSpinChildBase_c need RT_WARP. Dark zones (zone visibility byte 0x2x in the course data): 08-04 (all areas, RT_WARP=7,3,0,0), 03-20 (2,19,0,0), 05-21 (4,20,0,0), 02-05 area 2, 06-06 area 2. Rotating platforms: try the towers (xx-22: RT_WARP=w,21,0,0). Not run yet.
4. Before pushing: merge the latest main_working, rebuild, rerun the strict A/B; expect conflicts in the wired caller files if other rows landed (redo the regex).
5. Not pushed.
