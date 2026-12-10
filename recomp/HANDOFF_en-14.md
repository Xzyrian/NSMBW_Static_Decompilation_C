# HANDOFF: stage 6, en-14 (d_enemiesNP, profiles built at 0x80A7AB80-0x80A888A0: EN_OBJ_POL_TORIDE .. EN_TOGEPUKU)

Branch `stage6/en-14`, from `main_working` d9802fe (still the latest when pushed; en-15 is on its
own branch, not merged - the build lists here add `gm_en_14` after `gm_en_16`, en-15's add
`gm_en_15` there: a one-line merge). One new file, `runtime/gm_en_14.c` (413 functions,
register-exact, structured).

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The first starts at
EN_OBJ_POL_TORIDE's build 0x80A7AB80, after en-13's last unit (EN_OBJ_POL_NEEDLE_UD, built at
0x80A79680); the last ends at 0x80A8D5EF, where en-15's EN_PUKUPUKU_PARENT begins. Two groups of
profiles share a unit: EN_PATAMET + EN_BIG_PATAMET (one class, daEnPataMet_c) and EN_PUKUPUKU +
EN_MIDDLE_PUKU + EN_PUKUCOIN + EN_TOGEPUKU (one class, daEnPuku_c): their builds come one after
another with nothing between, and all store the class's vtable. EN_OBJ_POL_TORIDE (3 functions)
and EN_PAIR_OBJ_CHILD_TORIDE (3) are small units of their own (build, one virtual, destructor:
the rest of their classes is their bases').

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A7AB80-0x80A7AD8F | EN_OBJ_POL_TORIDE (437) | daEnObjPolToride_c (0x80B0042C) | 19,504 | - | 3 |
| 0x80A7AD90-0x80A7BCEF | EN_ROTATION_BLOCK (529) | daEnObjRotationBlock_c (0x80B006CC; a daEnBlockMain_c) | 1,808 | Wait, SearchID, MoveEnd | 25 |
| 0x80A7BCF0-0x80A7CFFF | EN_ONEWAY_GATE (222) | daEnOnewayGate_c (0x80B00B20; a 2-slot vtable 0x80B00AF8) | 1,600 | OpenWait, Open, CloseWait, Close | 28 |
| 0x80A7D000-0x80A7E22F | EN_PAIR_OBJ_CHILD (449) | daEnPairObjChild_c (0x80B00F20) | 19,360 | Searchparent, Move, Vanish | 42 |
| 0x80A7E230-0x80A7E32F | EN_PAIR_OBJ_CHILD_TORIDE (451) | daEnPairObjChildToride_c (0x80B012E0) | 19,360 | - | 3 |
| 0x80A7E330-0x80A7EDCF | EN_PAIR_OBJ_PARENT (448) | daEnPairObjParent_c (0x80B01588) | 1,448 | Still, MoveNormal, MoveForever, Vanish | 18 |
| 0x80A7EDD0-0x80A7FF3F | EN_PARA_BOMHEI (134) | daEnParaBomhei_c (0x80B01AE8) | 2,112 | Fall, LandOn, ParaEnd | 26 |
| 0x80A7FF40-0x80A817CF | EN_PATABLOCK (223) | daEnPataBlock_c (0x80B01F00; a daEnBlockMain_c) | 2,200 | Still, Fly_Normal, Fly_UpDown, Fly_8Loop | 35 |
| 0x80A817D0-0x80A82AAF | EN_PATA_KURIBO (52) | daEnPataKuribo_c (0x80B023A0) | 2,280 | Pata_Walk, Pata_Turn | 21 |
| 0x80A82AB0-0x80A8428F | EN_PATAMET (540), EN_BIG_PATAMET (541) | daEnPataMet_c (0x80B02828) | 2,104 | Move | 31 |
| 0x80A84290-0x80A8621F | EN_PATAPATA (55) | daEnPata_c (0x80B02BB4) | 2,736 | PataJ, PataJTurn, UDfly, LRfly | 43 |
| 0x80A86220-0x80A8865F | EN_POLTER (338) | daEnPolter_c (0x80B03148) | 1,736 | Wait, WaitTime, SearchMove, UpMove, UpSwing, UpWait, BlockUpWait, StandAngleReset | 44 |
| 0x80A88660-0x80A8D5EF | EN_PUKUPUKU (159), EN_MIDDLE_PUKU (161), EN_PUKUCOIN (162), EN_TOGEPUKU (160) | daEnPuku_c (0x80B036C0) | 3,784 | Swim, LrSwim, LrTurnSwim, SrcSwim, LrSrcSwim, HellSrcSwim, HellSrcReturn, ReverseSrcSwim, WaterWait, WaterMove, EscapeSwim; DieFall, DieOther, EatOut, Ice (virtual) | 94 |

- 413 functions = every recompiled function in 0x80A7AB80-0x80A8D5EF except the StateID template
  copies there (`gm_state_ids.c`, shared). The row's "~413".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
  Class names from the StateID strings the static inits register; the stateless ones made from
  their profiles. NSMBW-Decomp has no source for these units.
- EN_PAIR_OBJ_CHILD's states named by hand: the PTMF scan also took a collision callback table
  at 0x80B00EFC for a fourth triple; the three states' PTMFs are at 0x80B011B8.
- Courses (sprite data): EN_PUKUPUKU in 1-4, 4-2, 4-4, 6-6, 8-4 and more, EN_TOGEPUKU in 4-1,
  4-4; EN_PATAPATA in 1-5, 1-6, 2-1, 2-5, 3-5 and many more; EN_PATA_KURIBO in 7-5, 8-2;
  EN_PATAMET / EN_BIG_PATAMET in 7-6; EN_PATABLOCK in 5-21, 6-5, 9-8; EN_PARA_BOMHEI in 8-5;
  EN_POLTER in 3-21, 4-21, 7-21; EN_OBJ_POL_TORIDE in 1-22, 6-22; EN_PAIR_OBJ_PARENT in 1-20,
  5-22, 7-22, 7-24, 8-22. No course places EN_ROTATION_BLOCK, EN_ONEWAY_GATE, EN_PAIR_OBJ_CHILD
  or EN_PAIR_OBJ_CHILD_TORIDE, EN_MIDDLE_PUKU or EN_PUKUCOIN.

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 67 functions - eleven static
  inits, four superID getters, five builds and 47 others; by unit 26 of the cheep cheep's, 22 of the
  Paratroopa's, 11 of the Para-Beetle's, one each of the other eight's. Their bodies
  (with their comments) and E() lines deleted, and their 67 lines in hle_funcs.txt's d_enemiesNP
  section. Each body was referenced only by its own E() line (grep). The transliteration's
  comments are kept in the new functions' comments, its names where it had them.
- The other 346 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 67 lines removed from the d_enemiesNP section; a new section at the
  end (413 names, `# track B (stage 6): en-14 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_14` after `gm_en_16`, before
  `rt_plat_win` / `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the 67 functions removed (5,712 lines).
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-15: the recompiled bodies converted by my script (not committed) and restructured (71 skip
flags, no gotos), named by a second script. No converter change was needed in this row.

## Directed tests (inert without their variables)

- `RT_TEST_EN14="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from the cheep
  cheep's execute wrapper (fn_3_E6210), so in 1-4: `RT_WARP=0,3,0,0` (cheep cheeps from the
  start). Used: `4200:55:0:96:0:wing;4250:52:0:-96:0:kuribo;4300:134:0:64:64:bombhei;4350:223:0:-64:48:block_pata;4400:540:0:128:32:met_pata;4450:541:0:-128:32:met_pataBig;4500:338:0:160:0:poltergeist;4550:160:0:-160:0:pukupuku_toge`
  (all eight created), `4200:529:0:96:0;4400:222:0:128:0:ben`, and `4200:448:0:-96:0` and
  `4200:449:0:64:0` in runs of their own.
  - Created alone, EN_OBJ_POL_TORIDE (437) stops the game (frames stop advancing): it needs its
    tower. EN_PAIR_OBJ_PARENT and _CHILD created in the same run do the same (they pair up with
    no rail); each alone runs. EN_ONEWAY_GATE without its archive `ben` crashes on its first draw.
    All of these behave identically in both builds.
- `RT_GM_SELFTEST=en14` runs from the same hook (the scratch is 0x5000 bytes: two classes are
  0x4C30). Leave fn_3_E6210 out of an `orig:` list when either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags. The cloud machine restarted twice during the runs;
the runs after the first restart ran slower (fewer fields in the same seconds) - every run
covers the course well past its warp (frame ~4100).

Strict A/B (a native run vs `RT_GM_VERIFY=orig:<all 413>`; the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 36,533 | 0 |
| s_stock_1-1 (430 s) | 30,849 | 0 |
| d_no_input (300 s) | 23,974 | 0 |
| 1-4, RT_TEST_EN14 (the eight spawns) | 12,997 | 0 |
| 1-4, the rotation block and the one-way gate spawned | 8,514 | 0 |
| 1-4, EN_PAIR_OBJ_PARENT spawned / EN_PAIR_OBJ_CHILD spawned | 8,406 / 8,280 | 0 |
| 1-4 (cheep cheeps) | 7,111 | 0 |
| 3-5 (Paratroopas) | 8,455 | 0 |
| 1-22 (the tower's poles) | 8,530 | 0 |
| 1-20 area 3 (pair object parents) | 8,809 | 0 |
| 3-21 (the Polter) | 8,247 | 0 |
| 4-1 area 2 (spiny cheep cheeps) | 8,200 | 0 |
| 8-5 (parachuting Bob-ombs) | 7,936 | 0 |
| 7-6 at the Para-Beetles (RT_TEST_POS=4100,1450,-400) | 7,974 | 0 |
| 7-5 at the Paragoomba (RT_TEST_POS=4100,1550,-600) | 8,222 | 0 |
| 6-5 area 2 at the winged blocks (RT_TEST_POS=4100,2400,-440) | 8,838 | 0 |

(A first spawn run with the four of the second list and both pair objects together stopped at
field 4,787 in both builds - the pair objects above.)

Reach (`RT_GM_VERIFY=count` over the course runs, the spawn runs and the register runs): 209
functions; with the self-test, 291 of 413. Not reached: most of the cheep cheep's (the Hell /
Reverse / Water / Escape swims, the deaths and Ice, the hit callbacks, EN_MIDDLE_PUKU's and
EN_PUKUCOIN's builds), the Paratroopa's flying states (UDfly, LRfly, PataJTurn) and hit paths, the
Polter's block lifting (UpMove .. SearchMove), the winged block's loops and its daEnBlockMain_c
moves, the rotation block's moves, the pair objects' Vanish / MoveForever, the parachute Bob-omb's
landing.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 413 minus builds,
creates, destructors, static inits, doDeletes, heap / model creation, the ActivePhysics list
functions and the Para-Beetle's level-effect path (pm_riderCheck, pm_executeState_Move,
pm_execute) - 339):

| run | functions verified | calls | differences |
|---|---|---|---|
| 1-4, the eight spawns | 67 | 9,410 | 3,141 |
| 1-4, the rotation block and the gate | 17 | 45 | 11 |
| 3-5 | 4 | 4 | 0 |
| 3-21 | 12 | 3,174 | 877 |
| 4-1 area 2 | 31 | 32,887 | 3,383 |
| 8-5 | 4 | 4 | 0 |
| 7-6 | 10 | 61,445 | 255 |

90 functions verified, 106,969 calls. The differences are in 29 functions, all second-run
artifacts: CR left by m3d's draw-list entry (the draws) and by callees (owg_fC0A0), poll counts,
the states moving the actor twice (memory at + 0x5B4 and the state machines' fields),
rndInt's next value (pku_initializeState_Pata_Walk's r7), a model calculated twice (pku_vf2A4's
f1), an indirect state call's result (pku_vf2C4's r3), the player's flags (pm_f3810's r3 after
daPlBase_c::setFlag). The strict A/B is identical on every course above.

Self-test (`RT_GM_SELFTEST=en14`, 1-4): 117 functions x 300 rounds, 35,100 calls, 0 different.

## CHANGELOG entry (draft)

- **Stage 6: en-14 - thirteen more d_enemiesNP units decompiled (413 functions, 17 profiles).**
  `runtime/gm_en_14.c`: daEnObjPolToride_c, daEnObjRotationBlock_c, daEnOnewayGate_c, the pair
  objects (daEnPairObjChild_c, daEnPairObjChildToride_c, daEnPairObjParent_c), daEnParaBomhei_c,
  daEnPataBlock_c, daEnPataKuribo_c (Paragoomba), daEnPataMet_c (EN_PATAMET / EN_BIG_PATAMET),
  daEnPata_c (Paratroopa), daEnPolter_c and daEnPuku_c (EN_PUKUPUKU, EN_MIDDLE_PUKU, EN_PUKUCOIN,
  EN_TOGEPUKU). 67 functions moved out of gm_en_enemies.c, the rest were recompiled only.
  Register-exact, structured (no gotos). Directed test `RT_TEST_EN14` (spawns from 1-4's cheep
  cheeps), self-test en14. Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1,
  d_no_input and fifteen course / spawn runs; register verify 90 functions (second-run artifacts
  only); self-test 35,100 calls, 0 different. HANDOFF_en-14.md.

## docs/DECOMP.md row (draft)

| en-14: daEnObjPolToride_c .. daEnPuku_c, 17 profiles (d_enemiesNP 0x80A7AB80-0x80A8D5EF) | gm_en_14.c | 413 | track B, register-exact, structured; strict A/B (stock inputs + 1-4 / 3-5 / 1-22 / 1-20 / 3-21 / 4-1 / 8-5 / 7-6 / 7-5 / 6-5 and spawns), regs, self-test en14; RT_TEST_EN14 |

## Open items

- 122 functions not reached (above): the cheep cheep's special swims and deaths, the Polter's
  block lifting, the flying states, the hit paths.
- Helpers without a transliteration name are by address (`<unit>_fXXXX`); class-own virtuals past
  dEn_c's are vfXXX.
- `RT_TEST_EN14` duplicates the other rows' spawn hooks: once one is shared, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
