# HANDOFF: stage 6, obj-07 (the stage objects JR_CLOWN_FOR_JR_C_DEMO .. KAZAN_ROCK)

Branch `stage6/obj-07`, from `stage6/obj-06` with main_working a510baf merged in: merge the earlier obj rows first, or this one brings them.

## Extents

d_basesNP, linked **0x8080EC50-0x8081FDBF** (from JR_CLOWN_FOR_JR_C_DEMO's build to KERONPA_FIRE's, the next row's first), 13 units, all in the new
**runtime/gm_obj_07.c** (372 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x8080EC50-0x8080F91F | JR_CLOWN_FOR_JR_C_DEMO (311) | daJrClownForJrCDemo_c (0x8095F970) | 3,560 | 1 | 15 |
| 0x8080F920-0x8081376F | JR_CLOWN_FOR_PLAYER (299) | daJrClownForPlayer_c (0x00000000) | 4,048 | 5 | 64 |
| 0x80813770-0x80815BEF | JR_FIRE (308) | daJrFire_c (0x809605E8) | 1,848 | 2 | 54 |
| 0x80815BF0-0x80815C1F | JR_FLOOR_FIRE_MGR (310) | daJrFloorFireMgr_c (0x80960B98) | 1,520 | - | 1 |
| 0x80815C20-0x80816D5F | JR_FLOOR_FIRE (309) | daJrFloorFire_c (0x80960918) | 1,936 | 3 | 29 |
| 0x80816D60-0x80818D0F | KAMECK_FOR_AIRSHIP_DEMO (312) | daKameckForAirshipDemo_c (0x80961058) | 2,144 | 4 | 36 |
| 0x80818D10-0x8081B7BF | KAMECK_FOR_CASTLE_DEMO (30) | daKameckForCastleDemo_c (0x80961680) | 2,408 | 3 | 49 |
| 0x8081B7C0-0x8081C83F | KAMECK_MAGIC (212) | daKameckMagic_c (0x80961CF8) | 1,760 | 2 | 25 |
| 0x8081C840-0x8081CF4F | AC_KANBAN_ARROW (363) | daKanbanArrow_c (0x80961F90) | 1,136 | 1 | 11 |
| 0x8081CF50-0x8081D8FF | KATAMUKIYUKA (430) | daKatamukiyuka_c (0x80962168) | 1,176 | 2 | 21 |
| 0x8081D900-0x8081DA1F | KAWANAGARE (41) | daKawanagare_c (0x80962314) | 920 | - | 7 |
| 0x8081DA20-0x8081EB8F | KAZAN_MGR (345) | daKazanMgr_c (0x809623F8) | 1,008 | 7 | 34 |
| 0x8081EB90-0x8081FDBF | KAZAN_ROCK (346) | daKazanRock_c (0x80962778) | 1,152 | 2 | 26 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daJrFloorFireMgr_c, daKawanagare_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 96 from gm_bs_bases.c; 276 were recompiled only.

## Shared-file changes

- runtime/gm_bs_bases.c: the 96 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  obj-07, ... d_basesNP, linked 0x8080EC50-0x8081FDBF", with the 372 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_obj_07.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_obj_07.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As obj-01 .. obj-03 (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these objects (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 372>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 24,103 | 0 |
| s_stock_1-1 (300 s) | 15,137 | 0 |
| d_no_input (300 s) | 16,282 | 0 |
| the goal recipe (420 s) | 19,747 | 0 |
| course 08-01 (200 s) | 9,332 | 0 |
| course 08-38, entrance 2 (200 s) | 9,858 | 0 |
| course 06-24 (`RT_TEST_POS=4800,848,-528`) (200 s) | 10,008 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 372>` on the four stock inputs and the course / spawn runs):
**147 of the 372** run - daJrClownForJrCDemo_c 13 / 15, daJrClownForPlayer_c 23 / 64, daJrFire_c 7 / 54, daJrFloorFireMgr_c 2 / 2, daJrFloorFire_c 7 / 28, daKameckForAirshipDemo_c 20 / 36, daKameckForCastleDemo_c 6 / 49, daKameckMagic_c 3 / 25, daKanbanArrow_c 10 / 11, daKatamukiyuka_c 16 / 21, daKawanagare_c 0 / 7, daKazanMgr_c 18 / 34, daKazanRock_c 22 / 26; with the self-test, **210**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=7 0 0 0 | 40 | 8,433 | 8 |
| RT_WARP=7 37 0 2 | 33 | 160 | 4 |
| RT_WARP=5 23 0 0 RT_TEST_POS=4800 848 -528 | 28 | 10,462 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- jcfjcd_ed30: the collider's list link (+0x15A, in the ActivePhysics at +328) that ActivePhysics_AddToList sets from a global count the first run already stepped
- jcfjcd_f0b0: a float of the object's (+0x5B4) the first run already moved
- kam_1db70: r3, the rock it creates with dStageActor_c::create: the second run creates another, at another address
- kam_execute: the random count at +0x3E4 (dGameCom::rndInt, whose seed the first run already stepped) and the poll counts of its loop
- kam_executeState_UsualMake: poll counts, as kam_execute
- kam_executeState_UsualWait: the random count at +0x3E4, as kam_execute
- kam_initializeState_UsualMake: the random count at +0x3E4 it sets with dGameCom::rndInt, whose seed the first run already stepped
- kat_execute: f3, a volatile register the callees leave (nothing reads it after the return)
- kfad_179f0: the float at +0x5B4, as kfad_execute
- kfad_execute: a float of the object's (+0x5B4) the first run already moved
- kr_1f3d0: poll counts, as kr_execute
- kr_execute: r5, a volatile register the callees leave, and poll counts: the rocks' speeds the first run already moved
- kr_initializeState_Fall: the direction at +0x45C..+0x461, taken from a table by a global index (the class's BSS + 168) that each call steps and the first run already stepped
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=obj07`, s_stock_quicksave): 111 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **33,300 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the stage objects JR_CLOWN_FOR_JR_C_DEMO .. KAZAN_ROCK (obj-07)
daJrClownForJrCDemo_c, daJrClownForPlayer_c, daJrFire_c, daJrFloorFireMgr_c, daJrFloorFire_c, daKameckForAirshipDemo_c, daKameckForCastleDemo_c, daKameckMagic_c, daKanbanArrow_c, daKatamukiyuka_c, daKawanagare_c, daKazanMgr_c and daKazanRock_c (d_basesNP, 0x8080EC50-0x8081FDBF) are native: 372 functions in gm_obj_07.c, structured, their states named from the StateIDs; 96 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 3 course runs.

## DECOMP.md row (draft)

| obj-07 | gm_obj_07.c: JR_CLOWN_FOR_JR_C_DEMO .. KAZAN_ROCK, 13 profiles in 13 units (372 functions) | strict A/B identical (4 inputs + 3 course / RT_TEST_SPAWN runs), register verify, count reach, self-test obj07 |

## Open items

1. Unreached (162 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daJrClownForJrCDemo_c 1, daJrClownForPlayer_c 34, daJrFire_c 32, daJrFloorFire_c 14, daKameckForAirshipDemo_c 11, daKameckForCastleDemo_c 36, daKameckMagic_c 22, daKatamukiyuka_c 2, daKawanagare_c 3, daKazanMgr_c 6, daKazanRock_c 1.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
