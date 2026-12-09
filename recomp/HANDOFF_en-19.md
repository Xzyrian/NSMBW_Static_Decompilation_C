# HANDOFF: stage 6, en-19 (the turning fences, the wooden / iron boxes, the arrow sign and the zoom zone: d_enemiesNP's last units, profiles built at 0x80AC9F70-0x80ACCEB0)

Branch `stage6/en-19`, from `main_working` 9d0d6e0 (still the latest when pushed). One new file,
`runtime/gm_en_19.c` (66 functions, register-exact, structured).

## Extents

The row's units run to the end of d_enemiesNP's .text (linked 0x80ACD1F8). Each unit starts at its
profile's build; the one before (EN_WHITE_BLOCK, en-18) ends at 0x80AC9F6F with its StateID template
copies (0x80AC9E50-0x80AC9F40, gm_state_ids.c).

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80AC9F70-0x80ACB7FF | EN_WIRE_TURN (168), EN_BIG_WIRE_TURN (169) | daEnWrturn_c (0x80B103C8) | 2,256 | Wait, Move | 27 (+ 5 template copies) |
| 0x80ACB800-0x80ACCAAF | EN_WOODBOX (539) | daEnWoodBox_c (0x80B1087C; a daEnBlockMain_c) | 1,864 | Wait | 25 (+ 5 template copies) |
| 0x80ACCAB0-0x80ACCEAF | EN_YAJIRUSHI (188) | daEnYajirushi_c (0x80B10C08) | 1,360 | - | 9 |
| 0x80ACCEB0-0x80ACD1F7 | EN_ZOOM (240) | daEnZoom_c (0x80B10E98) | 1,328 | - | 5 |

- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840); the
  profile records are at 0x80B10380 / 0x80B1038C / 0x80B10718 / 0x80B10BE0 / 0x80B10E88.
- Class names: daEnWrturn_c and daEnWoodBox_c from the StateID strings their static inits
  register; daEnYajirushi_c and daEnZoom_c made from the profiles (no string names them).
  NSMBW-Decomp has no source for these units (reference used for the base classes' vtable slots and
  dBaseActor_c's fields only).
- States: from the sFStateID_c PTMF tables (0x80B10660, 0x80B10B68); sStateID_c's layout puts
  initialize at + 12, execute + 24, finalize + 36, so the data order is finalize, execute,
  initialize.
- The 10 StateID template copies in the range (0x80ACB680-0x80ACB7D0, 0x80ACC930-0x80ACCA80) stay
  in gm_state_ids.c (shared). 66 = the row's "~66".
- Not placed by any course: EN_YAJIRUSHI (no sprite maps to profile 188 and no code creates it).
  EN_WIRE_TURN / EN_BIG_WIRE_TURN: 4-castle (04-24, area 1). EN_WOODBOX: 4-tower (04-22), the
  airships 04-38 / 06-38 / 08-38, and AC_WAKI_WOODBOX's spawner (0x808BC064 calls wb_spawn). EN_ZOOM:
  2-5 only (its code acts only in 2-5's first area, and differently with more than one player).

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): the two static inits,
  `wrturn_static_init_cb4c0` (fn_3_1286F0) and `woodbox_static_init_cc7c0` (fn_3_1299F0) - their
  bodies and E() lines deleted, and their two lines in hle_funcs.txt's d_enemiesNP section.
  Nothing else in runtime/ called them or owned the range (grep).
- The other 64 were recompiled only.
- Callers elsewhere: AC_WAKI_WOODBOX (obj-18's row, d_basesNP 0x808BC064) calls wb_spawn
  (fn_3_129920): its recompiled code now calls `hle_fn_3_129920`; a native of it must too.

## Shared-file changes

- `runtime/hle_funcs.txt`: the two static-init lines removed from the d_enemiesNP section; a new
  section at the end (66 names, `# track B (stage 6): en-19 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_19` before `rt_plat_win` / `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the two static inits removed (204 lines).
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`, the new functions' prologues).
- `tools/gm_prologues.py` RANGES: no change (d_enemiesNP's 0x809A2000-0x80ACE000 covers the row).

## How it was made

The recompiled bodies (out/recomp_*.c) were converted by a script of my own (not committed): the
prologue / epilogue dropped for I2_FN / GM_FN + GM_NV_KEEP (savegpr functions end with
`R(11) = sp + K`, K as the epilogue's own addi - 32 in wr_releaseActors, which also saves f31),
calls as BL, the stack locals through `sp`, and the branches restructured: nested ifs, if / else,
`for (;;)` loops with GM_LOOP() on every taken back-edge, two loops entered at their tests
(`test; if (!c) break; GM_LOOP(); body`), one skip flag (zm_create's chain of course checks). No
gotos. Then the addresses named (a register's lis / addi pair tracked through the straight-line code:
`R(n) + k` with R(n) known becomes the address's define; objects such as the StateIDs as `NAME + k`),
dBaseActor_c's fields as AC_* and fBase_c's as FB_*. The classes' own fields stay numeric, each
function's comment says what its fields are where that is known.

A bug the strict A/B caught (and fixed in the script before any of the numbers below): in the two
savegpr static inits the script took body stores and loads of r20-r31 to / from the stack (the
PTMFs copied by value) for prologue saves / epilogue restores and dropped them - every field
differed from field 11 (two words of the StateIDs, memdiff). Now a save is an NV register not yet
written, outside savegpr functions, and a restore only reloads that register's own slot.

## Directed tests (inert without their variables)

- `RT_TEST_EN19="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 once the game has shown <frame> frames (dStageActor_c::create), queueing an Object
  archive first when given (`arrow` for EN_YAJIRUSHI, `box_wood` / `box_iron` for the boxes). It runs
  from the turning fence's execute wrapper, so in 4-castle: `RT_WARP=3,23,0,0
  RT_TEST_POS=4100,1530,-340` (player 1 at the first small fence; the fences are at x 1528 / 2480 /
  3800). Used: `4300:188:0:32:0:arrow;4300:240:0:64:0;4400:539:0:48:32:box_wood;4400:539:100:96:32:box_iron;4500:539:10000100:-48:64:box_iron`.
- `RT_TEST_EN19_TURN=<frames>`: every <frames> frames each fence whose execute runs is asked to
  turn (+ 2234 = 1, the side + 2232 alternating) - StateID_Move, the tiles, the caught actors' moves
  without an input that climbs and punches. With `RT_TEST_POS=4100,2490,-330` the big fence too.
- Both hook fn_3_127520 (wr_execute): leave it out of an `orig:` list.
- (obj-01's RT_TEST_SPAWN, not merged when this branch was made, does the spawning more generally;
  RT_TEST_EN19's spawn part can go once both are in - see open items.)

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags.

Strict A/B: a native run vs the same binary with `RT_GM_VERIFY=orig:<all 66>` (`orig:<all but
fn_3_127520>` for the hook runs), the .hash files over the shorter length:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 19,244 | 0 |
| s_stock_1-1 (430 s) | 12,446 | 0 |
| d_no_input (300 s) | 18,648 | 0 |
| 4-castle at the first fence (x_mixed, RT_TEST_POS=4100,1530,-340) | 9,661 | 0 |
| 4-castle, RT_TEST_EN19 (arrow, zoom, three boxes) + RT_TEST_EN19_TURN=90 | 11,797 | 0 |
| 4-castle at the big fence, RT_TEST_EN19_TURN=120 | 11,701 | 0 |
| 4-tower (the boxes, x_mixed) | 9,696 | 0 |
| 4-airship (04-38, x_mixed) | 6,555 | 0 |
| 2-5 at the zoom zone (RT_TEST_POS=4100,1800,-700) | 5,483 | 0 |

The goal recipe is not needed: none of these units runs at a course clear or a scene change (the
static inits run at boot, in every input above).

Reach (RT_GM_VERIFY=count over those runs): 58 of the 66 functions. Not reached by any input or
hook: wr_catchPlayer (a player caught on a fence when it turns - x_mixed's player punches the
fence, the forced turns find no player on it; a crafted climb-and-punch input did not get there),
wr_hitCallback_HipAttk, wb_noop_cbf00 / wb_noop_cbf94 (nothing refers to them),
wb_finalizeState_Wait, wb_physBelow_a (a player under a falling wooden box), wb_spawn
(AC_WAKI_WOODBOX's; no course reached here places one), ya_draw (the spawned arrow is deleted by
its zone check after its first execute) - hitCallback_HipAttk, the two empty functions and
wb_finalizeState_Wait are in the self-test.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 66 minus the builds,
creates, destructors, static inits, model creation, doDeletes, draws and wb_spawn - 40, and minus
fn_3_127520 for the hook run):

| run | functions verified | calls | differences |
|---|---|---|---|
| 4-castle, the hooks (spawns + turns every 90 frames) | 31 | 5,480 | 24 |
| 4-tower | 8 | 17,035 | 11 |
| 2-5 at the zoom zone | 2 | 882 | 0 |

All 35 differences are second-run artifacts: poll counts (wb_land, wb_executeState_Wait,
wb_result, wr_checkTurn, wr_initializeState_Move, wb_physBelow_b: the sound / effect calls inside
run twice) and r3 0x14 apart in wb_land and wr_initializeState_Move (both start a sound last: the
second run's sound handle is the pool's next 20-byte slot). No memory or other register differs.

Self-test (`RT_GM_SELFTEST=en19`, 4-castle - it runs from the fence's execute): 11 functions x 300
rounds, 3,300 calls, 0 different (the empty functions, the states' small initializes / finalizes,
the constant virtuals, wb_physAbove_b). executeState_Wait is not in it: it is a tail call to
wr_checkTurn.

## CHANGELOG entry (draft)

- **Stage 6: en-19 - d_enemiesNP's last units decompiled (66 functions).** `runtime/gm_en_19.c`:
  daEnWrturn_c (EN_WIRE_TURN / EN_BIG_WIRE_TURN, the castles' turning fences: the collision
  callback that takes a player's punch, the Wait / Move states, the caught players' and actors'
  moves, the big fence's background tiles), daEnWoodBox_c (EN_WOODBOX, the wooden and iron boxes:
  their physics callbacks, the fall and its quake, the break), daEnYajirushi_c (EN_YAJIRUSHI, the
  arrow sign - no course places it) and daEnZoom_c (EN_ZOOM, 2-5's zoom zone). The two static
  inits moved out of gm_en_enemies.c, the rest were recompiled only. Register-exact, structured (no
  gotos), names from the StateIDs, the profiles and the vtable slots, the rest by use. Directed
  tests `RT_TEST_EN19` (spawns beside player 1, archives queued) and `RT_TEST_EN19_TURN` (the
  fences turn on their own), both from 4-castle. Verified: strict A/B identical on
  s_stock_quicksave, s_stock_1-1, d_no_input and six course runs (4-castle with and without the
  hooks, the big fence, 4-tower, 4-airship, 2-5); register verify 40 functions, only second-run
  artifacts (polls, sound handles); self-test en19 3,300 calls, 0 different. HANDOFF_en-19.md.

## docs/DECOMP.md row (draft)

| en-19: daEnWrturn_c, daEnWoodBox_c, daEnYajirushi_c, daEnZoom_c (d_enemiesNP 0x80AC9F70-0x80ACD1F7) | gm_en_19.c | 66 | track B, register-exact, structured; strict A/B (stock inputs + 4-castle / 4-tower / 4-airship / 2-5), regs, self-test en19; RT_TEST_EN19 / RT_TEST_EN19_TURN |

## Open items

- Not reached: wr_catchPlayer, wr_hitCallback_HipAttk, wb_physBelow_a, wb_spawn, ya_draw, and the
  two unreferenced empty functions (above). wr_catchPlayer needs player 1 climbing a fence when it
  turns (an input that climbs and punches, or RT_TEST_EN19_TURN with a climbing player). wb_spawn needs AC_WAKI_WOODBOX (obj-18) or a hook; ya_draw
  an arrow spawned where its zone check keeps it.
- Names marked "probably" / "(by use)" are readings of the calls and fields: the turning fence's
  player / actor bookkeeping (+ 1700 .. 2248), the box's result (wb_result) and landing (wb_land),
  the zoom zone's params. The classes' own fields stay numeric.
- daEnZoom_c is only active in 2-5's first area: it was verified there with one player (the
  multi-player branch, which counts the players inside the zone, is not reached).
- RT_TEST_EN19's spawn part duplicates obj-01's RT_TEST_SPAWN (unmerged when this was made): once
  both are in, the spawn part can be dropped for RT_TEST_SPAWN, keeping RT_TEST_EN19_TURN. Its hook
  lives in the fence's execute, so it only works in a course with a fence (4-castle).
- The conversion script is not committed (as the earlier rows').
