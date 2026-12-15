# HANDOFF: stage6/dol-scope - the main program's remaining game code

This survey covers 0x80004000-0x801A0000 in main.dol. It writes no code: what it delivers are the
proposed rows below. Everything here is printed by `tools/dol_scope.py` from the tree and `out/`,
so it can be rerun after any row lands (see "Reproducing").

## The survey

# 0x80004000-0x801A0000: 10404 functions, 1615380 bytes
| region | range | in scope | native | older | translit | template | hooked | recompiled | functions | bytes |
|---|---|---|---|---|---|---|---|---|---|---|
| init | 0x80004000-0x8000677F | no | 0 | 0 | 0 | 0 | 0 | 11 | 11 | 1720 |
| game | 0x80006780-0x8015F12F | yes | 921 | 660 | 952 | 544 | 42 | 5817 | 8936 | 1356560 |
| eadlib | 0x8015F130-0x801713FF | yes | 0 | 375 | 2 | 0 | 8 | 267 | 652 | 70384 |
| hbm | 0x80171400-0x8019494F | no | 0 | 0 | 0 | 0 | 0 | 540 | 540 | 141488 |
| snd | 0x80194950-0x8019F0AF | yes | 0 | 0 | 0 | 0 | 2 | 240 | 242 | 41372 |
| sdk | 0x8019F0B0-0x8019FFFF | no | 0 | 0 | 0 | 0 | 6 | 17 | 23 | 3856 |
| all | | | 921 | 1035 | 954 | 544 | 58 | 6892 | 10404 | 1615380 |

in scope: 9830 functions; to do (translit + recompiled): 7278 (1168168 bytes); hooked: 52; older natives: 1035

The statuses are read from `runtime/hle_funcs.txt`. A function's section header decides it; one
header is a run of consecutive comment lines, and a `# (` sub-block inherits the header above it.

- **native**: a stage-6 native (header says "(stage 6)").
- **older**: an earlier track-B native (instance 1, gm_d_player.c, gm_d_player_base.c, gm_bg.c,
  gm_m3d.c, gm_f_base.c ...). As ASSIGNMENTS says, these stay where they are. 527 of the 1,035
  are in files that call themselves register-exact (gm_d_player.c, gm_d_player_base.c,
  gm_d_enemy.c, gm_d_wipe.c, gm_d_scene.c ...). The other 508 are in files that don't claim it
  (gm_m3d_anm.c 73, gm_m3d.c 67, gm_d_actor.c 42, gm_d_enemy_death.c 42, gm_d_base.c 40,
  gm_f_base.c 33, gm_m3d_scene.c 28, gm_m_allocator.c 26, gm_m_2d.c 25, gm_s_state.c 20,
  gm_d_cc.c 19, gm_m_heap.c 19, gm_bg.c 16, gm_c_lib.c 16 ...). Making those exact is a later,
  separate item, not part of these rows.
- **translit**: a statement-for-statement conversion that a row redoes as a register-exact
  native: gm_d_player_conv.c, gm_bg_scroll.c and gm_pf_family.c.
- **template**: the generated state-ID template copies (gm_state_ids.c, one implementation in
  gm_state_ids_impl.h). They are done; they are not counted as work.
- **hooked**: replaced by the port's own code (rt_*.c, track A). A native for one goes under
  the hook: the hook keeps calling the original, and the row only replaces the original.
- **recompiled**: recompiled only.

"To do" means translit + recompiled. The prompt's estimate checks out exactly: **6,892** functions
are recompiled only and **954** are transliterated (952 in the game, 2 in EAD's library).

## The scope decision

The range splits into regions. The boundaries come from NSMBW-Decomp's slices, ported to this
build with tools/versions-nsmbw.txt, and were checked against the call graph.

| region | range (this build) | in scope | why |
|---|---|---|---|
| init | 0x80004000-0x80006780 | no | the runtime's start-up (__start, __init_* ...): replaced at the boundary like the SDK |
| game | 0x80006780-0x8015F130 | **yes** | the game itself (dol/bases, d_*) |
| eadlib | 0x8015F130-0x80171400 | **yes** | EAD's own libraries (sLib, cLib, the f* framework, m2d/m3d/mDvd/mEf/mPad/mVideo ...): game-specific code that the game calls everywhere; 375 are already native ("older") |
| hbm | 0x80171400-0x80194950 | no | Nintendo's HOME Button Menu library (homebuttonMiniLib). Its entry points are called only by dHbm::Manage_c, and the port replaces the HOME menu. dHbm::Manage_c itself is game code and is in `dol-boot` |
| snd | 0x80194950-0x8019F0B0 | **yes** | the game's own sound layer (SndAudioMgr, SndObjct*, Snd2DCalc), called from dAudio; it sits on nw4r snd (stage 7) |
| sdk | 0x8019F0B0-0x801A0000 | no | the start of the Wii SDK (AI, ARC ...): replaced at the boundary (STOCK.md stage 7) |

Inside scope: **9,830 functions, 7,278 to do (1,168,168 bytes)**, plus 52 hooked. The
libraries above 0x801A0000 are already ASSIGNMENTS' "The libraries" rows (stage 7).

## How the units were found (and how far to trust the labels)

A unit means one source file's worth of functions. They are cut at:
- NSMBW-Decomp's slices;
- the static initialisers listed in .ctors (0x802ED9E0: a unit ends after its __sinit);
- the profile build functions (the start of each actor's unit);
- the region starts.
A segment made only of state-ID template copies merges into the unit before it. That gives
249 units.

The labels come from several sources:
- the StateID strings;
- the vtables in .data (581 found);
- the mangled names in decomp_syms_P1;
- the profile names (`PROFILE:` in the output).

"(by use)" marks a label inferred from callers and data. NSMBW-Decomp was used as a reference
for names and boundaries only: nothing was copied (it has no license).

Callers are direct `bl` calls between functions. Calls through vtables or pointers are not
counted, so "in: none" doesn't mean unused (an actor's methods are called through its vtable).

## The reach of each input

Reach is measured by a coverage build. Two things count calls:
- `PPC_ENTER` counts every recompiled function per address;
- a linker `--wrap=hle_*` wrapper counts every call into a native.
The second is needed because the older GM_HLE natives bypass gm_verify, so
`RT_GM_VERIFY=count` alone misses them.

The four runs were:
- `qs`: s_stock_quicksave;
- `1-1`: s_stock_1-1;
- `noin`: d_no_input. This is the title screen's attract demos, and it reaches the most
  player code.
- `goal`: s_stock_1-1's events to 88 s, then `90:004:200000`, then a jump `t:100:500` every
  0.8 s from 92 s, with `RT_TEST_POS=5500,4600,-480`. It reaches the goal pole, clears 1-1 and
  starts 1-2.

"any" is the union. The numbers count functions *still to do* that ran at least once.

## Existing rows (not proposed again)

| row | range | to do | reach (any) |
|---|---|---|---|
| `dol-player-base` | 0x800460D0-0x8005B3A0 (daPlBase_c) | 345 = 134 gm_d_player_conv + 211 recompiled | 105 |
| `dol-player` | 0x80126510-0x8014A6F0 (dAcPy_c) | 437 = 224 gm_d_player_conv + 213 recompiled | 179 |
| `dol-bg` | 0x80076800-0x80084000 (dBg_c / dBg_ctr_c) | 212 = 157 gm_bg_scroll + 13 gm_d_player_conv + 42 recompiled | 183 |

All three match ASSIGNMENTS' counts. ASSIGNMENTS gives dol-bg 213; the one-function difference
is the next point.

A note on dol-bg's range: as functions it runs from fn_80076BB0 (a 4-byte stub) to fn_80083FC0,
which ends at 0x80084683. That last function lies across the 0x80084000 bound, and this survey
counts it in dol-bg. fn_800768D0 starts inside 0x80076800 but is dBc_c's (its unit runs from
0x8006CF40), so `dol-bg-collision` takes it. The rest of the dBg_ctr_c / dBgParameter_c unit
after 0x80084690 also goes to `dol-bg-collision`: 108 functions to do, 91 reached.

## The proposed rows (ready to paste into ASSIGNMENTS.md "The main program (DOL)")

In the suggested order:

| Name / branch | Range / classes | Functions to do | Status |
|---|---|---|---|
| `stage6/dol-player-parts` | the player's parts: dPyMdlMng_c / dPyMdlBase_c / dMarioMdl_c (the models), dPc_c, dPyEffectMng_c, dPosGoAndComeExeFrm_c (dPlayerOrchestra_c), dPropelParts_c / dQuake_c, StageActorLight, dPlayerInput_c (d_ac_py_key), the HIO tables, daPyMng_c (rest), PLAYER_ICE: 0x8005D7C0-0x800613B0, 0x800CA060-0x800CD1A0, 0x800D0910-0x800D90C0, 0x8014A6F0-0x8014B2C0 - 164 from gm_pf_family.c + 213 recompiled only | ~377 | open |
| `stage6/dol-course-flow` | the course flow: dStageTimer_c (the course timer) and dFlagMgr_c, dScoreMng_c, dGoalManager_c (GOAL_MANAGER), dGameCom, Pausewindow_c (PAUSEWINDOW), dScene_c / dNext_c (rest), dInfo_c (rest), dReplayPlay_c: 0x800B2C30-0x800B58C0, 0x800BAAC0-0x800BBD10, 0x800CFBF0-0x800D0610, 0x800DD770-0x800DE940, 0x800E19B0-0x800E45F0, 0x8010AF40-0x8010C020, 0x8015A340-0x8015B930 - 10 from gm_pf_family.c + 302 recompiled only | ~312 | open |
| `stage6/dol-bg-collision` | collision and the rest of the background: dBc_c / collisionMgr_c (the actors against the background), StandOnTopCollider, dCc_c (rest), dRail_c (rest); after dol-bg's range: the rest of the dBg_ctr_c / dBgParameter_c unit, m3d::capture_c and the background renderers, the stage camera's unit (EGG::LookAtCamera, by use), BG_GM: 0x8006CF40-0x80076BB0, 0x80043430-0x80044940, 0x8008C200-0x8008DED0, 0x800D90C0-0x800D9760, 0x80084690-0x8008C200, 0x801546C0-0x80156EA0 - 9 from gm_pf_family.c + 294 recompiled only | ~303 | open |
| `stage6/dol-yoshi` | daYoshi_c (YOSHI), the player's fireballs and iceballs (daFireBall_Base_c, PL_FIREBALL, ICEBALL): 0x80040920-0x80041860, 0x8011A410-0x8011B500, 0x801232B0-0x80124C00, 0x8014B2C0-0x801546C0 - 153 from gm_pf_family.c + 185 recompiled only | ~338 | open |
| `stage6/dol-actor-core` | the actor core: daLightBase_c, daRotObjsBase_c, daSpinChildBase_c; dActor_c / dStageActor_c (rest), dActorGroupIdMng_c, dActorMng_c, dActorState_c / dActorMultiState_c, dAudio / dHeapAllocator_c / dAttention_c, dBase_c / dBaseActor_c (rest); dCourse_c (rest), dDvd / dDvdLoader_c, dDylink (rest): 0x800613B0-0x8006CF40, 0x8008DED0-0x8008F920 - 311 recompiled only | ~311 | open |
| `stage6/dol-enemy-core` | dEn_c (rest: d_enemy, the death, the states), dEnBoss_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c, dEnBoyoMng_c: 0x80094E80-0x8009ACA0, 0x8009E670-0x800A2870, 0x800A70B0-0x800A8710 - 270 recompiled only | ~270 | open |
| `stage6/dol-sys` | the systems: dRemoconMng_c (the Wii Remotes' connection and extensions), dFader_c / dFontMng_c, dGameKey_c / dGraph_c, LytBase_c (rest), dMaskMng, dMdActor, dMessage_c (rest), the save block, dPad, dRes_c / dResMng_c (rest), dSaveMng_c (rest), dSys_c (rest), TagProcessor_c, the frame counter: 0x800B03E0-0x800B14E0, 0x800B58C0-0x800B8440, 0x800C8950-0x800CA060, 0x800CD1A0-0x800CEC10, 0x800D0610-0x800D0910, 0x800D9760-0x800DD770, 0x800DE940-0x800E19B0, 0x800E45F0-0x800E8300 - 411 recompiled only | ~411 | open |
| `stage6/dol-lib` | EAD's libraries (what is not native yet): sLib, cLib, the framework (fBase_c ...), m2d, m3d, mAllocator_c, mDvd, mEf (the effects), mMtx, mPad, mVideo, mVec ...: 0x8015F130-0x80171400 - 2 from gm_pf_family.c + 267 recompiled only | ~269 | open |
| `stage6/dol-sound` | the game's sound: SndAudioMgr, SndSceneMgr, SndObjctPly / SndObjctEmy / SndObjctCmn*, NMSndObjectBase, Snd2DCalc: 0x80194950-0x8019F0B0 - 240 recompiled only | ~240 | open |
| `stage6/dol-en-base-1` | the enemy base classes in the DOL (1/3): daBossDemo_c, daBullet_c, the giant skewer base (by use), daEnBlockMain_c, daEnBrosBase_c, daEnCarry_c, the balloon-coin base (by use): 0x8001CBB0-0x800281C0 - 376 recompiled only | ~376 | open |
| `stage6/dol-en-base-2` | the enemy base classes (2/3): daEnDfpakkun_c, daEnDoor_c, daEnDpakkun_c / daEnDpakkunBase_c, daEnJimenPakkunBase_c, daEnKuriboBase_c, daEnLkuriboBase_c: 0x800281C0-0x80035320 - 372 recompiled only | ~372 | open |
| `stage6/dol-en-base-3` | the enemy and object base classes (3/3): daEnNetNoko_c, daEnObjCoinBlock_c, daEnShell_c, daEnSuperBigPile_c, daEnTogezoBase_c, daLiftDownOnBase_c, daNetEnemy_c, the pipe base (by use): 0x80035320-0x80040920, 0x80041860-0x80043430, 0x80044940-0x800460D0 - 369 recompiled only | ~369 | open |
| `stage6/dol-enemy-boss-effects` | dEnBossKoopaJrBase_c, dEnJrClownBase_c; the effects: dEf, dEffectBreakMgr_c, dEffActorMng_c, EffectManager_c, BGGMEffectRenderer: 0x8009ACA0-0x8009E670, 0x800A2870-0x800A70B0, 0x8008F920-0x80094E80 - 347 recompiled only | ~347 | open |
| `stage6/dol-actors-ice` | the DOL's actors: daIce_c (ICE_ACTOR), daEnemyIce_c (ENEMY_ICE), freezeMgr_c / dIceMng_c, daEnEatCoin_c, daEnHatenaBalloon_c, FAR_BG, LASTACTOR, MASK (dCircleLightMask_c): 0x800B8440-0x800B9050, 0x8010F860-0x8011A410, 0x8011B500-0x801232B0, 0x80124C00-0x80126510 - 373 recompiled only | ~373 | open |
| `stage6/dol-level-mech` | the courses' mechanisms: dLineMng_c (the line lifts and the lift-up-down), the mushroom-platform unit at 0x800BBD10 (by use), dWaterManager_c: 0x800BBD10-0x800C8950, 0x800EA540-0x800F1920 - 377 recompiled only | ~377 | open |
| `stage6/dol-koopalings` | dEnTorideKokoopa_c (the tower Koopalings' base) and the other units of 0x800A8710-0x800B03DF (by use), dIggyWanKusari_c, dWanKusari_c (the chain chomps' chains): 0x800A8710-0x800B03E0, 0x800B9050-0x800BAAC0, 0x800E8300-0x800EA540 - 310 recompiled only | ~310 | open |
| `stage6/dol-layout-1` | the DOL's 2D: d2d (rest), the m3d proc unit at 0x8000D740 (by use), dCourseSelectGuide_c, TileRenderer, dSmallScore_c (rest): 0x80006780-0x80015D60 - 300 recompiled only | ~300 | open |
| `stage6/dol-layout-2` | the warnings: dWarningBattery_c / ErrorInfo_c / Nunchuk_c / Other_c / YoKo_c and dWarningManager_c (WARNING_MANAGER), the wipes (rest), dSmallScoreManager_c (rest), WII_STRAP, CURSOR: 0x80015D60-0x8001CBB0, 0x8010C020-0x8010F860 - 319 recompiled only | ~319 | open |
| `stage6/dol-boot` | dScBoot_c (BOOT), dReset::Manage_c / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c (the HOME Menu's driver), m3d::anmChr_c's unit at 0x800F1920 (by use), dWmActor_c (rest), dfukidashiManager_c (rest): 0x800F1920-0x800F2AF0, 0x80106DD0-0x8010AF40, 0x80156EA0-0x801576E0, 0x8015B930-0x8015F130 - 88 from gm_pf_family.c + 220 recompiled only | ~308 | open |

Also, for the existing `stage6/leftovers` row: dScStage_c::getLoopPosX (an older native, not
to do) and setNextScene (hooked by rt_lyt.c / rt_gamesetup.c), plus dWmLib's two 4-byte stubs
fn_800FA61C / fn_800FA620. These are left in units that are otherwise finished.

## Order and reasons

1. **dol-player-parts**: the player's models (dPyMdlMng_c / dMarioMdl_c), the input
   (dPlayerInput_c), the effects, the propeller and quake, and the HIO tables. The two player
   rows call into it more than into anything else (dAcPy_c 219 calls, daPlBase_c 90), so it
   finishes the player alongside them. Reach 197/377.
2. **dol-course-flow**: the course timer (dStageTimer_c, m_instance 0x8042A070, with
   dFlagMgr_c), the goal (dGoalManager_c), the score, the pause window, dGameCom, dInfo_c and the
   scene change. The user's features need these, and the `goal` input reaches them (161/312;
   the goal run adds about 40).
3. **dol-bg-collision**: the camera and background beyond dol-bg (the stage camera's unit,
   m3d capture and the BG renderers, BG_GM), plus collision: dBc_c / collisionMgr_c, which every
   actor uses against the background, and dCc_c / dRail_c. Reach 189/303.
4. **dol-yoshi**: Yoshi and the player's fireballs and iceballs. This finishes the player's
   power-ups and Yoshi. Reach is low (48/338), so it needs the directed hooks below.
5-9. **dol-actor-core, dol-enemy-core, dol-sys, dol-lib, dol-sound**: the bases everything
   calls. dol-lib is called by every row (170-243 calls from each); dol-actor-core is called by
   all the enemy and actor rows; dol-sys holds dRemoconMng_c, the fader, dGameKey_c, the save
   manager and dRes_c. Doing them early makes the later rows' A/B runs cleaner. They are
   reached well by ordinary runs, except dol-enemy-core (49/270: see the hooks).
10-16. **The enemy and actor bases, the effects, the level mechanisms and the Koopalings**:
   these are leaves (almost nothing calls in), so their order is free. They need courses with
   those enemies (RT_WARP).
17-19. **dol-layout-1, dol-layout-2, dol-boot**: the 2D, the warnings, the boot / reset / HOME
   Menu driver. They are leaves too and are reached by the menus; the warnings need their
   conditions (see the hooks).

## Directed hooks and recipes each row will need

The existing hooks are RT_TEST_POS, RT_TEST_SPAWN, RT_WARP, RT_TEST_YOSHI and RT_TEST_BUBBLE.

| row | reached by the 4 inputs | not reached; what to add |
|---|---|---|
| dol-player-parts | 197/377: dPlayerInput_c 32/44, the models 80/156, StageActorLight / dMarioMdl_c 50/85 | PLAYER_ICE (0/15) and the propeller (18/31) need the ice and propeller power-ups: **a new power-up hook** (or an RT_WARP course that has the item). dPosGoAndComeExeFrm_c / dPlayerOrchestra_c (3/29) is rarely run by these inputs (by use: the players' scripted moves in the course-clear and other scripted moments): a 2-player goal recipe, or a directed hook |
| dol-course-flow | 161/312; the timer and dGoalManager_c with `goal` | the pause window: a `+` press in a recipe. Timer-out / hurry-up: **RT_TEST_TIME** (set the timer low; new). dReplayPlay_c (by use: the hint movies / Super Guide) needs its own directed hook or a title-demo input |
| dol-bg-collision | 189/303 | slopes, ice, conveyors, half-blocks: RT_WARP / RT_TEST_POS onto those tiles in courses that have them |
| dol-yoshi | 48/338 | **RT_TEST_YOSHI** for daYoshi_c (1/221 without it); the fireball and iceball need the power-up hook above |
| dol-actor-core | 132/311 | daLightBase_c / daRotObjsBase_c / daSpinChildBase_c: RT_WARP to a dark course and a rotating-platform course |
| dol-enemy-core | 49/270 | dEnBoss_c, carry, combo, enemy death: RT_TEST_SPAWN of a few enemies next to the player, plus a stomp/fireball recipe; a boss course by RT_WARP |
| dol-sys | 214/411 | dRemoconMng_c's extension paths (Nunchuk connect/disconnect): a directed input; the save paths need a save in the recipe |
| dol-lib / dol-sound | 126/269 / 127/240 | reached constantly; the rest are rarer effects and sounds and come with the rows that use them |
| dol-en-base-1..3 | 96 / 65 / 66 | RT_WARP to the courses that hold each enemy (Bros, Piranha Plants, Goombas, Buzzy Beetles, net Koopas, coin blocks), or RT_TEST_SPAWN |
| dol-enemy-boss-effects | 69/347 | Bowser Jr. / Junior Clown Car: RT_WARP to a tower / castle boss; the effects come with them |
| dol-actors-ice | 202/373 | the ice actors need the ice power-up (the hook above); the hatena balloon and eat-coin need their courses |
| dol-level-mech | 142/377 | line lifts and water: RT_WARP (4-x water, line-lift courses) |
| dol-koopalings | 29/310 | the tower Koopaling fights and the chain chomp: RT_WARP to towers (x-Tower) |
| dol-layout-1 / -2 | 147/300 / 61/319 | the course select guide on the world map; the warnings (battery, Nunchuk, strap, error): **a directed hook** that raises each warning, since the PC never triggers them |
| dol-boot | 188/308 | dReset / dDvdErr_c error paths and the HOME Menu driver: a directed hook (open and close the HOME Menu, raise a disc error) |

## The port's hooks inside each row (a native goes under the hook, not in place of it)

- dol-player-parts: fn_8005E780, dPyMdlMng_c::draw / ~dPyMdlMng_c (rt_retro.c); fn_800D32F0,
  fn_800D6D10 (rt_charmdl.c); daPyMng_c::getPlayer / setPlayer / startMissBGM; StartAnimOrig
  (rt_menu.c).
- dol-yoshi: daYoshi_c fn_8014eb70 (rt_retro.c).
- dol-bg-collision: BgTexMng LoadAnimTile (rt_lyt.c); fn_80154F60 (rt_menu.c).
- dol-course-flow: dGameCom::GetAspectRatio and the two aspect helpers (rt_aspect.c);
  dInfo_c::startGame, DoSceneChange (rt_lyt.c / rt_bootscreen.c).
- dol-actor-core: dAudio::setMainBgmNo / setBgmMode (rt_lyt.c).
- dol-enemy-boss-effects: dEf::createPlayerEffect(_change) × 6 (rt_retro.c).
- dol-koopalings: mVideo::create (rt_aspect.c), whose code lies inside this row's range.
- dol-level-mech: fn_800BCEE0 (rt_charmdl.c).
- dol-sys: dGameKey_c::read (rt_menu.c).
- dol-lib: OSReport (rt_core.c); mEf::createEffect × 7 (rt_retro.c).
- dol-sound: SndAudioMgr::startSystemSe, fn_8019CC70 (rt_lyt.c ...).
- In the existing rows: dol-player-base has fn_80047430 (rt_retro.c) and fn_80055810 /
  fn_80055D00 (rt_menu.c) among its 5; dol-player has 7 in rt_retro.c, one of them
  dAcPy_vf3FC.

## Difficulty

The columns of `--rows` are: jump tables, floating-point functions, the biggest function. The
heaviest proposed rows by bytes are:
- dol-bg-collision (84 KB, 4 jump tables, one 4,328-byte function);
- dol-actors-ice (81 KB, daIce_c);
- dol-level-mech (78 KB, 6 jump tables, dLineMng_c);
- dol-layout-1 (one 6,204-byte function in dCourseSelectGuide_c);
- dol-koopalings (one 5,784-byte function).

The enemy bases are many small functions. dol-sound has 6 jump tables (the sound ID switches).
The rows' dependencies are in the `--rows` call lists: rows called a lot by others (dol-lib,
dol-actor-core, dol-enemy-core, dol-sys, dol-player-parts) are better done early, because
their callers' A/B runs then go through finished code.

## Rows, reach and dependencies (tool output)

```

# rows: name, functions to do, translit / recompiled, (hooked, older natives in its ranges), bytes, jump tables, fp functions, biggest function; reach
dol-player-base (exists)  345  134/211  (5,  55)   67812  jt2   fp135 max7620  [qs 54 1-1 54 noin 96 goal 62 any 105]
dol-player (exists)     437  224/213  (7, 152)  130224  jt3   fp290 max9864  [qs 87 1-1 87 noin 172 goal 83 any 179]
dol-bg (exists)         212  170/ 42  (0,  11)   53664  jt1   fp88  max3632  [qs 159 1-1 159 noin 180 goal 159 any 183]
dol-player-parts        377  164/213  (9,   0)   50600  jt0   fp115 max980   [qs 165 1-1 165 noin 184 goal 178 any 197]
dol-course-flow         312   10/302  (6,  24)   33936  jt1   fp58  max1652  [qs 98 1-1 96 noin 123 goal 121 any 161]
dol-bg-collision        303    9/294  (2,  25)   84004  jt4   fp138 max4328  [qs 167 1-1 167 noin 182 goal 171 any 189]
dol-yoshi               338  153/185  (1,   0)   47844  jt0   fp108 max3832  [qs 20 1-1 20 noin 48 goal 20 any 48]
dol-actor-core          311    0/311  (2, 131)   34976  jt0   fp54  max972   [qs 119 1-1 117 noin 122 goal 117 any 132]
dol-enemy-core          270    0/270  (0,  86)   29420  jt0   fp49  max1704  [qs 43 1-1 43 noin 48 goal 43 any 49]
dol-sys                 411    0/411  (1,  86)   50452  jt2   fp129 max1304  [qs 180 1-1 180 noin 183 goal 182 any 214]
dol-lib                 269    2/267  (8, 375)   28088  jt0   fp37  max1152  [qs 118 1-1 117 noin 121 goal 119 any 126]
dol-sound               240    0/240  (2,   0)   41176  jt6   fp59  max2052  [qs 117 1-1 116 noin 94 goal 119 any 127]
dol-en-base-1           376    0/376  (0,   0)   39204  jt0   fp95  max1704  [qs 61 1-1 61 noin 96 goal 59 any 96]
dol-en-base-2           372    0/372  (0,   0)   46052  jt0   fp116 max1348  [qs 61 1-1 61 noin 59 goal 59 any 65]
dol-en-base-3           369    0/369  (0,   0)   50212  jt0   fp135 max1840  [qs 40 1-1 40 noin 66 goal 56 any 66]
dol-enemy-boss-effects  347    0/347  (6,   0)   52472  jt1   fp134 max2316  [qs 53 1-1 53 noin 67 goal 52 any 69]
dol-actors-ice          373    0/373  (0,   0)   81052  jt2   fp191 max3904  [qs 76 1-1 76 noin 191 goal 79 any 202]
dol-level-mech          377    0/377  (1,   0)   78368  jt6   fp218 max4908  [qs 64 1-1 64 noin 98 goal 72 any 142]
dol-koopalings          310    0/310  (1,   0)   44740  jt0   fp131 max5784  [qs 29 1-1 29 noin 29 goal 29 any 29]
dol-layout-1            300    0/300  (0,  24)   58244  jt1   fp64  max6204  [qs 132 1-1 123 noin 74 goal 125 any 147]
dol-layout-2            319    0/319  (0,  50)   32236  jt1   fp13  max2168  [qs 59 1-1 59 noin 58 goal 61 any 61]
dol-boot                308   88/220  (0,  15)   33384  jt1   fp36  max4716  [qs 188 1-1 188 noin 163 goal 188 any 188]
leftovers                 2    0/  2  (1,   1)       8  jt0   fp0   max4     [qs 0 1-1 0 noin 0 goal 0 any 0]
all rows               7278

# rows: who calls in (calls from other rows / native code / regions), and the unfinished rows each calls
dol-player-base        in: dol-player 708, dol-yoshi 225, native 24, dol-actors-ice 16, dol-en-base-3 12, dol-bg-collision 8
                       out: dol-player-parts 79, dol-lib 18, dol-bg 5, dol-yoshi 1, dol-sys 1
dol-player             in: dol-yoshi 8, dol-enemy-core 7, dol-actors-ice 6, dol-player-parts 5, dol-en-base-3 3, dol-actor-core 3
                       out: dol-player-parts 224, dol-player-base 141, dol-lib 38, dol-bg 7, dol-yoshi 6
dol-bg                 in: dol-bg-collision 93, dol-actors-ice 42, dol-en-base-3 25, dol-actor-core 13, dol-yoshi 7, dol-player 5
                       out: dol-bg-collision 18, dol-layout-1 16, dol-boot 10, dol-player-parts 7, dol-lib 4, dol-actor-core 1
dol-player-parts       in: dol-player 219, dol-player-base 90, native 42, dol-yoshi 39, dol-bg-collision 37, dol-actors-ice 23
                       out: dol-sys 17, dol-course-flow 9, dol-lib 8, dol-bg 5, dol-layout-1 4, dol-enemy-core 4
dol-course-flow        in: native 20, dol-koopalings 14, dol-player-parts 10, dol-sys 9, dol-boot 8, dol-enemy-boss-effects 7
                       out: dol-actor-core 9, dol-layout-2 6, dol-sys 4, dol-bg 2, dol-player-base 1, dol-player-parts 1
dol-bg-collision       in: dol-koopalings 25, dol-en-base-2 25, dol-actors-ice 21, dol-sys 19, dol-en-base-3 15, dol-player-base 12
                       out: dol-bg 161, dol-sys 11, dol-layout-1 10, dol-player-parts 8, dol-lib 8, dol-boot 7
dol-yoshi              in: dol-player 7, dol-actor-core 2, dol-player-base 1, dol-player-parts 1, native 1
                       out: dol-player-base 67, dol-player-parts 36, dol-bg 7, dol-player 6, dol-lib 2, dol-enemy-core 2
dol-actor-core         in: dol-actors-ice 67, dol-en-base-3 60, dol-en-base-1 55, dol-enemy-core 54, dol-en-base-2 54, dol-course-flow 34
                       out: dol-sound 32, dol-bg 15, dol-lib 12, dol-en-base-3 3, dol-sys 3, dol-yoshi 2
dol-enemy-core         in: dol-en-base-3 81, dol-en-base-2 70, dol-koopalings 37, dol-en-base-1 35, dol-enemy-boss-effects 20, dol-actors-ice 8
                       out: dol-bg 4, dol-player-base 3, dol-actor-core 1, dol-player 1, dol-sys 1, dol-course-flow 1
dol-sys                in: dol-layout-2 199, native 104, dol-layout-1 85, dol-course-flow 54, dol-boot 30, dol-actors-ice 29
                       out: dol-layout-1 10, dol-course-flow 7, dol-lib 6, dol-bg-collision 6, dol-layout-2 4, dol-player-parts 4
dol-lib                in: dol-enemy-boss-effects 243, dol-actors-ice 197, dol-en-base-2 197, dol-level-mech 186, dol-koopalings 177, dol-sys 170
                       out: 
dol-sound              in: dol-actor-core 33, native 9, dol-player-parts 7, dol-layout-2 6, dol-course-flow 2, hbm 1
                       out: 
dol-en-base-1          in: dol-en-base-3 4
                       out: dol-actor-core 6, dol-bg 5, dol-enemy-core 4, dol-sys 2, dol-bg-collision 1, dol-enemy-boss-effects 1
dol-en-base-2          in: 
                       out: dol-player 2, dol-enemy-core 2, dol-lib 1, dol-sys 1, dol-en-base-3 1
dol-en-base-3          in: dol-actor-core 3, dol-en-base-2 1, dol-en-base-1 1
                       out: dol-bg 26, dol-enemy-core 6, dol-en-base-1 4, dol-lib 4, dol-course-flow 2, dol-bg-collision 1
dol-enemy-boss-effects in: dol-player 30, dol-player-base 15, dol-player-parts 4, dol-bg-collision 2, dol-sys 1, dol-en-base-1 1
                       out: dol-lib 56, dol-enemy-core 7, dol-layout-1 6, dol-course-flow 5, dol-bg 5, dol-sys 4
dol-actors-ice         in: 
                       out: dol-bg 48, dol-sys 30, dol-actor-core 16, dol-layout-1 4, dol-lib 3, dol-player-parts 3
dol-level-mech         in: native 11, dol-koopalings 9, dol-boot 6, dol-sys 3, dol-player-parts 1
                       out: dol-layout-1 21, dol-player-parts 16, dol-boot 15, dol-sys 9, dol-lib 7, dol-course-flow 5
dol-koopalings         in: dol-sys 1
                       out: dol-course-flow 15, dol-enemy-core 9, dol-level-mech 9, dol-sys 3, dol-bg-collision 1
dol-layout-1           in: dol-layout-2 31, dol-sys 16, dol-bg 14, dol-bg-collision 14, dol-enemy-boss-effects 13, dol-level-mech 13
                       out: dol-lib 1, dol-course-flow 1, dol-actor-core 1
dol-layout-2           in: dol-course-flow 9, dol-boot 5, dol-sys 4
                       out: dol-layout-1 21, dol-lib 4, dol-course-flow 2, dol-boot 1
dol-boot               in: dol-level-mech 13, dol-bg 9, dol-bg-collision 5, dol-course-flow 5, native 3, dol-layout-2 1
                       out: dol-actor-core 18, dol-sys 9, dol-lib 7, dol-level-mech 6, dol-layout-1 4, dol-layout-2 4
leftovers              in: dol-bg-collision 8, dol-actor-core 6, dol-player 6, dol-sys 6, dol-bg 4, dol-en-base-1 2
                       out: dol-bg 4, dol-sys 2, dol-course-flow 1
```

## The units of each row (tool output)

```
# the units of each row
dol-player-base (exists): daPlBase_c
    800460D0-8005B39F  345 left  d_a_player_base.cpp: daPlBase_c  [qs 54 1-1 54 noin 96 goal 62 any 105]
dol-player (exists): dAcPy_c
    80126510-8014427F  401 left  d_a_player.cpp: dAcPy_c  [qs 62 1-1 62 noin 146 goal 60 any 153]
    80144280-8014A25F   35 left  PLAYER: dAcPy_c  [qs 25 1-1 25 noin 26 goal 23 any 26]
    8014A260-8014A6EF    1 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
dol-bg (exists): dBg_c / dBg_ctr_c
    8006CF40-80076BBF    1 left  dBc_c, collisionMgr_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80076BC0-8007E17F   86 left  dBg_c, BgGmBase, dBgGm_c  [qs 66 1-1 66 noin 73 goal 65 any 74]
    8007E180-8007F6DF   17 left  Pa3_rail_white, Pa3_MG_house_ami_rail  [qs 9 1-1 9 noin 17 goal 9 any 17]
    8007F6E0-800872DF  108 left  dBg_ctr_c, Physics, dBgParameter_c  [qs 83 1-1 83 noin 89 goal 84 any 91]
dol-player-parts: the player's parts: dPyMdlMng_c / dPyMdlBase_c / dMarioMdl_c (the models), dPc_c, dPyEffectMng_c, dPosGoAndComeExeFrm_c (dPlayerOrchestra_c), dPropelParts_c / dQuake_c, StageActorLight, dPlayerInput_c (d_ac_py_key), the HIO tables, daPyMng_c (rest), PLAYER_ICE
    8005D7C0-8005DFCF   16 left  dAcPy_HIO_Speed_c, dPyMdlBase_HIO_c  [qs 13 1-1 13 noin 13 goal 12 any 13]
    8005DFD0-8005E99F   44 left  d_ac_py_key.cpp: dPlayerInput_c  [qs 25 1-1 25 noin 32 goal 25 any 32]
    8005E9A0-800613AF    1 left  daPyMng_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    800CA060-800CD19F   85 left  StageActorLight, dMarioMdl_c  [qs 36 1-1 36 noin 37 goal 48 any 50]
    800D0910-800D709F  156 left  dPyMdlMng_c, dPc_c, dPyMdlBase_c  [qs 73 1-1 73 noin 80 goal 76 any 80]
    800D70A0-800D7FBF   29 left  dPosGoAndComeExeFrm_c  [qs 2 1-1 2 noin 3 goal 2 any 3]
    800D7FC0-800D90BF   31 left  dPropelParts_c, dQuake_c  [qs 15 1-1 15 noin 18 goal 14 any 18]
    8014A6F0-8014B2BF   15 left  PLAYER_ICE: daPlyIce_c  [qs 0 1-1 0 noin 0 goal 0 any 0]
dol-course-flow: the course flow: dStageTimer_c (the course timer) and dFlagMgr_c, dScoreMng_c, dGoalManager_c (GOAL_MANAGER), dGameCom, Pausewindow_c (PAUSEWINDOW), dScene_c / dNext_c (rest), dInfo_c (rest), dReplayPlay_c
    800B2C30-800B58BF   97 left  dGameCom, dActor_c  [qs 43 1-1 41 noin 38 goal 45 any 54]
    800BAAC0-800BBD0F    8 left  dInfo_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    800CFBF0-800D02CF    3 left  d_next.cpp  [qs 2 1-1 2 noin 3 goal 2 any 3]
    800D02D0-800D060F    8 left  (no names)  [qs 5 1-1 5 noin 8 goal 5 any 8]
    800DD770-800DE93F   38 left  dReplayPlay_c  [qs 1 1-1 1 noin 24 goal 1 any 24]
    800E19B0-800E1F7F    1 left  d_scene.cpp: dScene_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    800E1F80-800E2ACF   11 left  dScoreMng_c, dAcPy_c  [qs 4 1-1 4 noin 6 goal 3 any 6]
    800E2AD0-800E37EF   27 left  (no names)  [qs 7 1-1 7 noin 7 goal 7 any 7]
    800E37F0-800E45EF   20 left  dFlagMgr_c  [qs 10 1-1 10 noin 11 goal 11 any 12]
    8010AF40-8010C01F   51 left  GOAL_MANAGER: dGoalManager_c  [qs 14 1-1 14 noin 14 goal 35 any 35]
    8015A340-8015B92F   48 left  PAUSEWINDOW: Pausewindow_c  [qs 10 1-1 10 noin 10 goal 10 any 10]
dol-bg-collision: collision and the rest of the background: dBc_c / collisionMgr_c (the actors against the background), StandOnTopCollider, dCc_c (rest), dRail_c (rest); after dol-bg's range: the rest of the dBg_ctr_c / dBgParameter_c unit, m3d::capture_c and the background renderers, the stage camera's unit (EGG::LookAtCamera, by use), BG_GM
    80043430-8004493F   21 left  StandOnTopCollider  [qs 1 1-1 1 noin 1 goal 1 any 1]
    8006CF40-80076BBF  117 left  dBc_c, collisionMgr_c  [qs 89 1-1 89 noin 104 goal 93 any 104]
    8007F6E0-800872DF   21 left  dBg_ctr_c, Physics, dBgParameter_c  [qs 13 1-1 13 noin 13 goal 13 any 14]
    800872E0-8008A00F   55 left  m3d::capture_c  [qs 28 1-1 28 noin 29 goal 28 any 30]
    8008A010-8008C1FF   50 left  polygon0, SLH_model  [qs 20 1-1 20 noin 16 goal 20 any 21]
    8008C200-8008DC7F   12 left  d_cc.cpp: ActivePhysics  [qs 1 1-1 1 noin 3 goal 1 any 3]
    8008DC80-8008DECF    6 left  (no names)  [qs 4 1-1 4 noin 4 goal 4 any 4]
    800D90C0-800D975F    7 left  d_rail.cpp  [qs 0 1-1 0 noin 0 goal 0 any 0]
    801546C0-80156E9F   14 left  BG_GM: dBase_c  [qs 11 1-1 11 noin 12 goal 11 any 12]
dol-yoshi: daYoshi_c (YOSHI), the player's fireballs and iceballs (daFireBall_Base_c, PL_FIREBALL, ICEBALL)
    80040920-8004185F   43 left  daFireBall_Base_c  [qs 5 1-1 5 noin 6 goal 5 any 6]
    8011A410-8011A46F    2 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    8011A470-8011B4FF   23 left  PL_FIREBALL: daFireBall_Player_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    801232B0-80124BFF   39 left  ICEBALL: daIceBall_c  [qs 1 1-1 1 noin 28 goal 1 any 28]
    8014B2C0-801542FF  220 left  YOSHI: daYoshi_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80154300-801546BF   11 left  (no names)  [qs 11 1-1 11 noin 11 goal 11 any 11]
dol-actor-core: the actor core: daLightBase_c, daRotObjsBase_c, daSpinChildBase_c; dActor_c / dStageActor_c (rest), dActorGroupIdMng_c, dActorMng_c, dActorState_c / dActorMultiState_c, dAudio / dHeapAllocator_c / dAttention_c, dBase_c / dBaseActor_c (rest); dCourse_c (rest), dDvd / dDvdLoader_c, dDylink (rest)
    800613B0-80061D4F   21 left  daLightBase_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    80061D50-80062B5F   28 left  daRotObjsBase_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    80062B60-80063DFF   33 left  daSpinChildBase_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80063E00-8006410F    2 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80064110-800660BF   28 left  d_actor.cpp: dStageActor_c, m3d::mdl_c  [qs 2 1-1 2 noin 5 goal 2 any 5]
    800660C0-8006637F    6 left  dActorGroupIdMng_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    80066380-80066FAF   23 left  dActorMng_c  [qs 12 1-1 12 noin 15 goal 12 any 17]
    80066FB0-8006803F   34 left  d_actor_state.cpp: dActorState_c, dActorMultiState_c  [qs 10 1-1 10 noin 12 goal 10 any 12]
    80068040-8006901F    4 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80069020-8006C08F   88 left  dAudio, dHeapAllocator_c, dAttention_c  [qs 53 1-1 53 noin 53 goal 53 any 56]
    8006C090-8006C41F    6 left  dAcPy_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    8006C420-8006C6CF    3 left  d_base.cpp: dBase_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    8006C6D0-8006CF3F    3 left  dActor_c  [qs 3 1-1 1 noin 0 goal 1 any 3]
    8008DFF0-8008ED6F    8 left  dCourse_c  [qs 7 1-1 7 noin 7 goal 7 any 7]
    8008ED70-8008F10F    8 left  (no names)  [qs 5 1-1 5 noin 3 goal 5 any 5]
    8008F110-8008F45F    4 left  dDvd::loader_c, dDvd, dDvdLoader_c  [qs 4 1-1 4 noin 4 goal 4 any 4]
    8008F460-8008F91F   12 left  d_dylink.cpp: d_profile  [qs 10 1-1 10 noin 10 goal 10 any 10]
dol-enemy-core: dEn_c (rest: d_enemy, the death, the states), dEnBoss_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c, dEnBoyoMng_c
    80094E80-8009834F   55 left  d_enemy.cpp: dEn_c  [qs 10 1-1 10 noin 14 goal 10 any 14]
    80098350-8009AC9F  122 left  dEnBoss_c  [qs 9 1-1 9 noin 8 goal 9 any 9]
    8009E670-8009EAEF    4 left  dEnBoyoMng_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    8009EAF0-8009F5EF   15 left  d_enemy_carry.cpp: dEnemyCarry_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    8009F5F0-8009F7BF    6 left  dEnCombo_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    8009F7C0-800A286F   40 left  d_enemy_death.cpp: dEn_c  [qs 9 1-1 9 noin 9 goal 9 any 9]
    800A70B0-800A7D9F   19 left  dEnemyMng_c  [qs 2 1-1 2 noin 4 goal 2 any 4]
    800A7DA0-800A870F    9 left  d_enemy_state.cpp: dEn_c  [qs 6 1-1 6 noin 6 goal 6 any 6]
dol-sys: the systems: dRemoconMng_c (the Wii Remotes' connection and extensions), dFader_c / dFontMng_c, dGameKey_c / dGraph_c, LytBase_c (rest), dMaskMng, dMdActor, dMessage_c (rest), the save block, dPad, dRes_c / dResMng_c (rest), dSaveMng_c (rest), dSys_c (rest), TagProcessor_c, the frame counter
    800B03E0-800B14DF   25 left  dFader_c, dFontMng_c  [qs 17 1-1 17 noin 18 goal 18 any 18]
    800B58C0-800B80DF   73 left  dGameKey_c, dGraph_c, dGameKeyCore_c  [qs 13 1-1 13 noin 13 goal 13 any 13]
    800B80E0-800B843F    7 left  (no names)  [qs 1 1-1 1 noin 6 goal 1 any 6]
    800C8950-800C9A5F    2 left  d_lytbase.cpp: m2d::EmbedLayout_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    800C9F10-800CA05F    4 left  (no names)  [qs 4 1-1 4 noin 4 goal 4 any 4]
    800CD1A0-800CD70F   19 left  dMaskMng  [qs 13 1-1 13 noin 13 goal 13 any 13]
    800CD710-800CDA6F   14 left  d_md_actor.cpp: fBase_c  [qs 1 1-1 1 noin 12 goal 1 any 12]
    800CDA70-800CDEBF    2 left  dMessage_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    800CDEC0-800CE6FF    2 left  SaveBlock  [qs 2 1-1 2 noin 1 goal 2 any 2]
    800CE700-800CE7FF    1 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    800CE800-800CEC0F   10 left  (no names)  [qs 5 1-1 5 noin 5 goal 5 any 7]
    800D0610-800D090F    3 left  dPad  [qs 3 1-1 3 noin 3 goal 3 any 3]
    800D9760-800DD76F  128 left  dRemoconMng_c::dConnect_c::dExtension_c, dRemoconMng_c::dConnect_c  [qs 67 1-1 67 noin 70 goal 68 any 80]
    800DE940-800DEF4F    1 left  d_res_info.cpp  [qs 0 1-1 0 noin 0 goal 0 any 0]
    800DEF50-800DF67F    2 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    800DF680-800DF85F    1 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    800DF860-800E19AF   14 left  dSaveMng_c, dsChrLib  [qs 9 1-1 9 noin 2 goal 9 any 11]
    800E45F0-800E536F   13 left  d_system.cpp: EGG::ConfigurationData  [qs 13 1-1 13 noin 13 goal 13 any 13]
    800E5370-800E53FF    8 left  (no names)  [qs 3 1-1 3 noin 3 goal 3 any 3]
    800E5400-800E77BF   46 left  TagProcessor_c  [qs 27 1-1 27 noin 18 goal 27 any 27]
    800E77C0-800E812F   30 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    800E8130-800E82FF    6 left  d_util_frame_counter.cpp  [qs 0 1-1 0 noin 0 goal 0 any 0]
dol-lib: EAD's libraries (what is not native yet): sLib, cLib, the framework (fBase_c ...), m2d, m3d, mAllocator_c, mDvd, mEf (the effects), mMtx, mPad, mVideo, mVec ...
    8015B930-8015F13F    1 left  BOOT: dScBoot_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    8015F140-8015F5FF    4 left  (no names)  [qs 1 1-1 1 noin 2 goal 1 any 2]
    8015F6D0-8015F7BF    3 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    8015F7C0-8015F99F    1 left  dStateBase_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    8015FE50-80160ACF   33 left  (no names)  [qs 13 1-1 13 noin 13 goal 13 any 13]
    80160AD0-80160F0F    1 left  cLib  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80161060-8016111F    2 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80161120-8016145F    2 left  (no names)  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80161740-8016191F    1 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80161920-80161ACF    3 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80161AD0-80162B3F    3 left  fBase_c  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80162CF0-80162FFF    1 left  fBase_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80163170-801644EF   13 left  m2d::ResAcc_c, m2d::FrameCtrl_c, m2d::Base_c  [qs 4 1-1 3 noin 3 goal 3 any 4]
    801644F0-801650CF    1 left  nw4r::g3d, m3d, m3d::proc_c  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80165820-8016641F    4 left  m3d::anmClrFv, m3d::anmClr_c, m3d::anmClrFf  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80166420-80166FFF    3 left  m3d::anmTexPat_c  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80167000-80167C3F    4 left  m3d::anmTexSrt_c  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80167C40-80167EBF    3 left  m3d::anmVis_c  [qs 0 1-1 0 noin 0 goal 3 any 3]
    80169220-8016955F    5 left  (no names)  [qs 2 1-1 2 noin 2 goal 2 any 2]
    8016A460-8016AB8F    3 left  mAllocator_c  [qs 0 1-1 0 noin 0 goal 0 any 0]
    8016AB90-8016AF4F    2 left  (no names)  [qs 1 1-1 1 noin 1 goal 1 any 1]
    8016AF50-8016C26F   58 left  mDvd_command_c, mDvd_callback_c, mDvd_mountMemArchive_c  [qs 48 1-1 48 noin 48 goal 48 any 48]
    8016C270-8016DA9F   46 left  mEf::levelEffect_c, mEf::effect_c, mEf  [qs 21 1-1 21 noin 25 goal 20 any 25]
    8016DC00-8016DDFF    1 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    8016E4B0-8016EB9F    2 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    8016EBA0-8016F1EF    3 left  mMtx  [qs 0 1-1 0 noin 0 goal 0 any 0]
    8016F1F0-8016F6CF   13 left  mPad  [qs 12 1-1 12 noin 11 goal 12 any 12]
    8016F6D0-8017097F   43 left  (no names)  [qs 8 1-1 8 noin 8 goal 8 any 8]
    80170980-80170C4F    2 left  m_vec.cpp  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80170C50-801713FF    8 left  (no names)  [qs 3 1-1 3 noin 3 goal 3 any 3]
dol-sound: the game's sound: SndAudioMgr, SndSceneMgr, SndObjctPly / SndObjctEmy / SndObjctCmn*, NMSndObjectBase, Snd2DCalc
    80194950-8019F0AF  240 left  SndObjctPly, SndObjctEmy, NMSndObjectBase  [qs 117 1-1 116 noin 94 goal 119 any 127]
dol-en-base-1: the enemy base classes in the DOL (1/3): daBossDemo_c, daBullet_c, the giant skewer base (by use), daEnBlockMain_c, daEnBrosBase_c, daEnCarry_c, the balloon-coin base (by use)
    8001CBB0-8001DA4F   50 left  daBossDemo_c  [qs 9 1-1 9 noin 10 goal 9 any 10]
    8001DA50-8001F6BF   64 left  daBullet_c  [qs 9 1-1 9 noin 9 goal 9 any 9]
    8001F6C0-800207FF   47 left  dEn_c  [qs 1 1-1 1 noin 2 goal 1 any 2]
    80020800-800238BF   92 left  daEnBlockMain_c  [qs 24 1-1 24 noin 44 goal 22 any 44]
    800238C0-800267EF   89 left  daEnBrosBase_c  [qs 11 1-1 11 noin 11 goal 11 any 11]
    800267F0-80026BAF    2 left  (no names)  [qs 2 1-1 2 noin 2 goal 2 any 2]
    80026BB0-800272EF    9 left  d_a_en_carry.cpp: daEnCarry_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    800272F0-800281BF   23 left  balloon_coin, balloon_coin_back  [qs 3 1-1 3 noin 16 goal 3 any 16]
dol-en-base-2: the enemy base classes (2/3): daEnDfpakkun_c, daEnDoor_c, daEnDpakkun_c / daEnDpakkunBase_c, daEnJimenPakkunBase_c, daEnKuriboBase_c, daEnLkuriboBase_c
    800281C0-8002A73F   58 left  daEnDfpakkun_c  [qs 6 1-1 6 noin 6 goal 6 any 6]
    8002A740-8002BCBF   52 left  daEnDoor_c  [qs 7 1-1 7 noin 7 goal 7 any 7]
    8002BCC0-8002C78F   20 left  daEnDpakkun_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    8002C790-8002EBAF   60 left  daEnDpakkunBase_c  [qs 11 1-1 11 noin 11 goal 11 any 11]
    8002EBB0-80030E2F   58 left  daEnJimenPakkunBase_c  [qs 4 1-1 4 noin 4 goal 4 any 4]
    80030E30-80032E2F   58 left  daEnKuriboBase_c  [qs 25 1-1 25 noin 23 goal 23 any 29]
    80032E30-8003531F   66 left  daEnLkuriboBase_c  [qs 7 1-1 7 noin 7 goal 7 any 7]
dol-en-base-3: the enemy and object base classes (3/3): daEnNetNoko_c, daEnObjCoinBlock_c, daEnShell_c, daEnSuperBigPile_c, daEnTogezoBase_c, daLiftDownOnBase_c, daNetEnemy_c, the pipe base (by use)
    80035320-8003656F   28 left  daEnNetNoko_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    80036570-80037E9F   36 left  daEnObjCoinBlock_c  [qs 7 1-1 7 noin 8 goal 7 any 8]
    80037EA0-8003C62F   87 left  d_a_en_shell.cpp: daEnShell_c  [qs 9 1-1 9 noin 34 goal 25 any 34]
    8003C630-8003C9EF    2 left  (no names)  [qs 2 1-1 2 noin 2 goal 2 any 2]
    8003C9F0-8003DBCF   47 left  daEnSuperBigPile_c  [qs 5 1-1 5 noin 5 goal 5 any 5]
    8003DBD0-8004053F   62 left  d_a_en_togezo_base.cpp: daEnTogezoBase_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80040540-8004091F    4 left  (no names)  [qs 4 1-1 4 noin 4 goal 4 any 4]
    80041860-8004342F   57 left  daLiftDownOnBase_c  [qs 7 1-1 7 noin 7 goal 7 any 7]
    80044940-80044E4F   13 left  daNetEnemy_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    80044E50-800460CF   33 left  obj_dokan_B, obj_dokan_A  [qs 0 1-1 0 noin 0 goal 0 any 0]
dol-enemy-boss-effects: dEnBossKoopaJrBase_c, dEnJrClownBase_c; the effects: dEf, dEffectBreakMgr_c, dEffActorMng_c, EffectManager_c, BGGMEffectRenderer
    8008F920-80092BFF   75 left  dEf, dEffectBreakMgr_c, dEffActorMng_c  [qs 7 1-1 7 noin 21 goal 7 any 21]
    80092C00-80094DDF   40 left  EffectManager_c, BGGMEffectRenderer  [qs 23 1-1 23 noin 23 goal 22 any 25]
    80094DE0-80094E7F    3 left  (no names)  [qs 0 1-1 0 noin 0 goal 0 any 0]
    8009ACA0-8009E66F  106 left  dEnBossKoopaJrBase_c  [qs 11 1-1 11 noin 11 goal 11 any 11]
    800A2870-800A70AF  123 left  dEnJrClownBase_c  [qs 12 1-1 12 noin 12 goal 12 any 12]
dol-actors-ice: the DOL's actors: daIce_c (ICE_ACTOR), daEnemyIce_c (ENEMY_ICE), freezeMgr_c / dIceMng_c, daEnEatCoin_c, daEnHatenaBalloon_c, FAR_BG, LASTACTOR, MASK (dCircleLightMask_c)
    800B8440-800B904F   18 left  freezeMgr_c, dIceMng_c  [qs 4 1-1 4 noin 13 goal 4 any 13]
    8010F860-8011016F   13 left  EN_EATCOIN: daEnEatCoin_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    80110170-80114ABF   76 left  EN_HATENA_BALLOON: daEnHatenaBalloon_c  [qs 1 1-1 1 noin 56 goal 1 any 56]
    80114AC0-80115C1F   33 left  ENEMY_ICE: daEnemyIce_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
    80115C20-8011A40F   52 left  FAR_BG: dStageActor_c, m3d::anmClr_c  [qs 41 1-1 41 noin 42 goal 41 any 42]
    8011B500-801232AF  146 left  ICE_ACTOR: daIce_c  [qs 1 1-1 1 noin 59 goal 1 any 59]
    80124C00-80124D6F    6 left  LASTACTOR: dBase_c  [qs 6 1-1 6 noin 6 goal 6 any 6]
    80124D70-8012650F   29 left  MASK: StageActorLight, dStageActor_c  [qs 19 1-1 19 noin 11 goal 22 any 22]
dol-level-mech: the courses' mechanisms: dLineMng_c (the line lifts and the lift-up-down), the mushroom-platform unit at 0x800BBD10 (by use), dWaterManager_c
    800BBD10-800BFE6F   75 left  SomethingAboutShrooms  [qs 19 1-1 19 noin 24 goal 19 any 25]
    800BFE70-800C894F  196 left  dLineMng_c  [qs 4 1-1 4 noin 57 goal 5 any 57]
    800EA540-800F191F  106 left  dWaterManager_c  [qs 41 1-1 41 noin 17 goal 48 any 60]
dol-koopalings: dEnTorideKokoopa_c (the tower Koopalings' base) and the other units of 0x800A8710-0x800B03DF (by use), dIggyWanKusari_c, dWanKusari_c (the chain chomps' chains)
    800A8710-800B03DF  235 left  dEnTorideKokoopa_c  [qs 26 1-1 26 noin 26 goal 26 any 26]
    800B9050-800BAABF   35 left  dIggyWanKusari_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    800E8300-800EA53F   40 left  dWanKusari_c  [qs 2 1-1 2 noin 2 goal 2 any 2]
dol-layout-1: the DOL's 2D: d2d (rest), the m3d proc unit at 0x8000D740 (by use), dCourseSelectGuide_c, TileRenderer, dSmallScore_c (rest)
    80006780-8000678F    1 left  (no names)  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80006790-8000750F   21 left  d_2d.cpp: m2d::EmbedLayoutBase_c  [qs 16 1-1 15 noin 15 goal 15 any 16]
    80007510-8000D73F   39 left  (no names)  [qs 9 1-1 9 noin 18 goal 9 any 20]
    8000D740-8000FBEF   42 left  m3d::proc_c  [qs 13 1-1 13 noin 5 goal 13 any 14]
    8000FBF0-800141DF  144 left  d_CourseSelectGuide.cpp: dCourseSelectGuide_c  [qs 55 1-1 51 noin 5 goal 51 any 55]
    800141E0-8001432F    2 left  dStateBase_c  [qs 0 1-1 0 noin 0 goal 0 any 0]
    80014330-80014F0F   34 left  TileRenderer, TileRenderer::List  [qs 27 1-1 23 noin 18 goal 23 any 27]
    80014F10-80015D5F   17 left  d_SmallScore.cpp: pointGet_02.brlyt  [qs 11 1-1 11 noin 12 goal 13 any 14]
dol-layout-2: the warnings: dWarningBattery_c / ErrorInfo_c / Nunchuk_c / Other_c / YoKo_c and dWarningManager_c (WARNING_MANAGER), the wipes (rest), dSmallScoreManager_c (rest), WII_STRAP, CURSOR
    80015D60-80016E7F   42 left  dWarningBattery_c  [qs 4 1-1 4 noin 4 goal 4 any 4]
    80016E80-80018BAF   58 left  dWarningErrorInfo_c  [qs 4 1-1 4 noin 4 goal 4 any 4]
    80018BB0-8001989F   39 left  dWarningNunchuk_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    800198A0-8001A5BF   39 left  dWarningOther_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    8001A5C0-8001B39F   39 left  dWarningYoKo_c  [qs 3 1-1 3 noin 3 goal 3 any 3]
    8001B3A0-8001BB8F    4 left  d_wipe_circle.cpp: wipeCircle_00.brlyt, wipeCircle/wipeCircle.arc  [qs 3 1-1 3 noin 3 goal 3 any 3]
    8001BB90-8001C16F    4 left  wipeDokan_02_inBlackDown.brlan, wipeDokan/wipeDokan.arc  [qs 2 1-1 2 noin 2 goal 2 any 2]
    8001C170-8001C68F    3 left  wipeKuppa/wipeKuppa.arc, wipeKuppa_05.brlyt  [qs 2 1-1 2 noin 2 goal 2 any 2]
    8001C690-8001CBAF    3 left  wipeMario/wipeMario.arc, wipeMario_02.brlyt  [qs 2 1-1 2 noin 2 goal 2 any 2]
    8010C9D0-8010D15F    8 left  SMALL_SCORE_MANAGER: dBase_c  [qs 4 1-1 4 noin 4 goal 6 any 6]
    8010D160-8010EF6F   62 left  WARNING_MANAGER: dWarningManager_c  [qs 19 1-1 19 noin 18 goal 19 any 19]
    8010EF70-8010F3EF    9 left  WII_STRAP: dBase_c  [qs 9 1-1 9 noin 9 goal 9 any 9]
    8010F3F0-8010F85F    9 left  CURSOR: m2d::Simple_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
dol-boot: dScBoot_c (BOOT), dReset::Manage_c / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c (the HOME Menu's driver), m3d::anmChr_c's unit at 0x800F1920 (by use), dWmActor_c (rest), dfukidashiManager_c (rest)
    800F1920-800F236F   24 left  m3d::anmChr_c  [qs 19 1-1 19 noin 1 goal 19 any 19]
    800F2370-800F270F    9 left  (no names)  [qs 6 1-1 6 noin 1 goal 6 any 6]
    800F2710-800F2AEF    3 left  d_wm_actor.cpp: fBase_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    80106DD0-80108F0F   86 left  dReset::Manage_c, dDvdErr_c, dRomFontMgr_c  [qs 39 1-1 39 noin 37 goal 39 any 39]
    80108F10-8010AF3F   50 left  dHbm::Manage_c  [qs 33 1-1 33 noin 33 goal 33 any 33]
    80156EA0-801576DF    1 left  FUKIDASHI_MANAGER: dBase_c  [qs 1 1-1 1 noin 1 goal 1 any 1]
    8015B930-8015F13F  135 left  BOOT: dScBoot_c  [qs 89 1-1 89 noin 89 goal 89 any 89]
leftovers: add to the existing stage6/leftovers row: dScStage_c's getLoopPosX (older) and setNextScene (hooked by rt_lyt.c: a native goes under the hook), dWmLib's two 4-byte stubs fn_800FA61C / fn_800FA620
    800F9270-800FD56F    2 left  dWmLib  [qs 0 1-1 0 noin 0 goal 0 any 0]
```

## Reproducing

- `python3 tools/dol_scope.py --summary --rows --detail --table [--units] [--reach NAME=cov.txt ...]`
  needs:
  - a built `out/` (recomp_table.c and the recompiled C);
  - `runtime/hle_funcs.txt`;
  - `orig/main.dol` and `linked/` (the game data, never committed);
  - `tools/decomp_slices/wiimj2d.json` and `tools/versions-nsmbw.txt` (or `--slices` pointing at another NSMBW-Decomp slices file).
  It warns if any function to do is in no row.
- The coverage build is `tools/coverage/build_cov.sh` (BUILD_TMP=...). It compiles out/recomp_*.c
  with `-include tools/coverage/cov.h` (PPC_ENTER counts per address). It also generates
  `--wrap=hle_*` wrappers (tools/coverage/wrap_gen.py) and links them with rt_cov.c, which dumps
  "ADDR COUNT" lines to `$RT_COVERAGE_OUT` every 5 s. Run it like the normal binary with
  `RT_GM_VERIFY=orig RT_COVERAGE_OUT=cov.txt` and an input; the run hash matches the normal
  build. Pass the dumps to `--reach`.
