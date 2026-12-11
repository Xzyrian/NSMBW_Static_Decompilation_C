# HANDOFF: stage 6, obj-12 (the stage objects MANHOLE .. MINI_GAME_WIRE_MESH_MGR_OBJ)

Branch `stage6/obj-12`, from `stage6/obj-11` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8085CD30-0x8086C8FF** (from MANHOLE's build to MIST_INTERMITTENT's, the next row's first), 16 units, all in the new
**runtime/gm_obj_12.c** (376 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8085CD30-0x8085D57F | MANHOLE (375) | daManhole_c (0x8096C198) | 1,112 | 2 | 19 |
| 0x8085D580-0x8085F33F | MANTA (527) | daManta_c (0x8096C420) | 2,408 | 4 | 33 |
| 0x8085F340-0x8085FA1F | MANTA_MGR (525) | daMantaMgr_c (0x8096C75C) | 1,184 | - | 14 |
| 0x8085FA20-0x808604DF | MANTA_MGR2 (526) | daMantaMgr2_c (0x8096C840) | 2,016 | 2 | 20 |
| 0x808604E0-0x80861BDF | MD_ACTOR (394) | daMdActor_c (0x8096E8A0) | 0 | - | 10 |
| 0x80861BE0-0x808628AF | MEGA_HAMMER (117) | daMegaHammer_c (0x8096E950) | 1,056 | 2 | 20 |
| 0x808628B0-0x808628DF | MIDDLE_BG_FOR_CASTLE_LUDWIG (392) | daMiddleBgForCastleLudwig_c (0x8096EECC) | 1,896 | - | 1 |
| 0x808628E0-0x808638CF | BOTTOM_BG_FOR_CASTLE_LUDWIG (393) | daMiddleBGForCastleLudwig_c (0x8096EC28) | 1,896 | 1 | 24 |
| 0x808638D0-0x80864A8F | MINI_GAME_BALLOON (351) | daMiniGameBalloon_c (0x8096F2E8) | 2,136 | 3 | 35 |
| 0x80864A90-0x808660FF | MINI_GAME_BALLOON_STICK (352) | daMiniGameBalloonStick_c (0x8096F730) | 1,816 | 4 | 32 |
| 0x80866100-0x8086612F | MINI_GAME_GUN_BATTERY_MGR (355) | daMiniGameGunBatteryMgr_c (0x8096FBC0) | 920 | - | 1 |
| 0x80866130-0x808672BF | MINI_GAME_GUN_BATTERY_MGR_OBJ (356) | daMiniGameGunBatteryMgrObj_c (0x8096FC98) | 244 | 3 | 43 |
| 0x808672C0-0x808681BF | MINI_GAME_KINOPIO (362) | daMiniGameKinopio_c (0x8096FFE8) | 1,608 | 2 | 19 |
| 0x808681C0-0x8086A04F | MINI_GAME_WIRE_MESH (354) | daMiniGameWireMesh_c (0x80970508) | 2,312 | 5 | 40 |
| 0x8086A050-0x8086A07F | MINI_GAME_WIRE_MESH_MGR (357) | daMiniGameWireMeshMgr_c (0x809709C0) | 920 | - | 1 |
| 0x8086A080-0x8086C8FF | MINI_GAME_WIRE_MESH_MGR_OBJ (358) | daMiniGameWireMeshMgrObj_c (0x80970A98) | 1,800 | 5 | 64 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daMantaMgr_c, daMdActor_c, daMiddleBgForCastleLudwig_c, daMiniGameGunBatteryMgr_c, daMiniGameWireMeshMgr_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 23 from gm_bs_bases.c; 353 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 23 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-12, ... d_basesNP, linked 0x8085CD30-0x8086C8FF", with the 376 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_12.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_12.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:375:0:64:32;4810:526:0:96:32;4820:394:0:128:32;4830:117:0:160:32;4840:392:0:192:32;4850:393:0:224:32:W7_shiroboss_bg_M;4860:351:0:256:32;4870:356:0:288:32;4880:358:0:320:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 376>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 25,446 | 0 |
| s_stock_1-1 (300 s) | 17,025 | 0 |
| d_no_input (300 s) | 17,451 | 0 |
| the goal recipe (420 s) | 22,148 | 0 |
| course 01-26, area 2 (`RT_TEST_POS=4800,496,-288`) (200 s) | 10,773 | 0 |
| course 01-27, area 2 (200 s) | 11,218 | 0 |
| course 01-26, entrance 1 (200 s) | 11,971 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 376>` on the four stock inputs and the course / spawn runs):
**163 of the 376** run - daManhole_c 7 / 19, daManta_c 2 / 33, daMantaMgr_c 0 / 14, daMantaMgr2_c 1 / 20, daMdActor_c 9 / 10, daMegaHammer_c 1 / 20, daMiddleBgForCastleLudwig_c 0 / 2, daMiddleBGForCastleLudwig_c 2 / 23, daMiniGameBalloon_c 20 / 35, daMiniGameBalloonStick_c 26 / 32, daMiniGameGunBatteryMgr_c 2 / 2, daMiniGameGunBatteryMgrObj_c 29 / 42, daMiniGameKinopio_c 14 / 19, daMiniGameWireMesh_c 15 / 40, daMiniGameWireMeshMgr_c 2 / 2, daMiniGameWireMeshMgrObj_c 33 / 63; with the self-test, **223**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=0 25 1 0 RT_TEST_POS=4800 496 -288 | 29 | 1,544,820 | 5 |
| RT_WARP=0 26 1 0 | 21 | 733,060 | 2 |
| RT_WARP=0 25 0 1 | 13 | 546,505 | 7 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- mgb_execute: the animation's frame in the member at +1408 (+0x5F0), which the first run already stepped
- mgb_executeState_ShowRuleWait: the member animation's frame (+0x5F0), as mgb_execute
- mgbs_656e0: r3, the unique ID of the balloon it creates (dStageActor_c::create): the second run creates another, the next ID
- mggbmo_executeState_ShowRule: poll counts only: the native version calls its callees by their hle_ entries (native loops, not counted)
- mggbmo_initializeState_ShowRule: r4, a volatile register its callee (demoControlAllPlayers, by its hle_ entry) leaves
- mgk_676c0: poll counts: loops over the animation state the first run already moved
- mgk_execute: the animation's frame (+0x600, the member at +1548), which the first run already stepped
- mgk_executeState_Ready: the animation's frame (+0x600), as mgk_execute
- mgk_executeState_Wait: the animation's frame (+0x600), as mgk_execute
- mgk_finalUpdate: poll counts, as mgk_676c0
- mgk_initializeState_Ready: f0, a volatile register its callees leave
- mgk_mvt0268_C: f0, a volatile register its callees (matrix helpers) leave
- mgwm_executeState_ShowRuleWait: r4, a volatile register its callees leave
- mgwmmo_initializeState_Ready: r4, a volatile register its callee (demoControlAllPlayers, by its hle_ entry) leaves
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj12`, d_no_input): 97 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **29,100 calls, 1 different**, explained: mggbmo_66660 (0x80866660) takes an index in r4 and sets a flag byte at this + 112 + index * 12 (counting the flags it sets at + 228). The self-test's signature for it guessed a pointer ("P"), so one round passed 0x80381FF0: the flag lands at 0x82D97FB0, outside the scratch and the low 128 KB the self-test puts back. The PowerPC version (first) set it and counted; the native then found it set and returned, so the count at + 0xE4 is one lower (+ 0xE7: 94, PowerPC 95). The other 299 rounds, with the same function, are identical.

## CHANGELOG entry (draft)

### Stage 6: the stage objects MANHOLE .. MINI_GAME_WIRE_MESH_MGR_OBJ (obj-12)
daManhole_c, daManta_c, daMantaMgr_c, daMantaMgr2_c, daMdActor_c, daMegaHammer_c, daMiddleBgForCastleLudwig_c, daMiddleBGForCastleLudwig_c, daMiniGameBalloon_c, daMiniGameBalloonStick_c, daMiniGameGunBatteryMgr_c, daMiniGameGunBatteryMgrObj_c, daMiniGameKinopio_c, daMiniGameWireMesh_c, daMiniGameWireMeshMgr_c and daMiniGameWireMeshMgrObj_c (d_basesNP, 0x8085CD30-0x8086C8FF) are native: 376 functions in gm_obj_12.c, structured, their states named from the StateIDs; 23 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

## DECOMP.md row (draft)

| obj-12 | gm_obj_12.c: MANHOLE .. MINI_GAME_WIRE_MESH_MGR_OBJ, 16 profiles in 16 units (376 functions) | strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj12 |

## Open items

1. Unreached (153 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daManhole_c 7, daManta_c 25, daMantaMgr_c 11, daMantaMgr2_c 12, daMegaHammer_c 16, daMiddleBgForCastleLudwig_c 2, daMiddleBGForCastleLudwig_c 18, daMiniGameBalloon_c 1, daMiniGameBalloonStick_c 4, daMiniGameGunBatteryMgrObj_c 11, daMiniGameKinopio_c 4, daMiniGameWireMesh_c 17, daMiniGameWireMeshMgrObj_c 25.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
