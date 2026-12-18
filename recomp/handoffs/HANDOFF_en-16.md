# HANDOFF: stage 6, en-16 (d_enemiesNP, profiles built at 0x80A9B6E0-0x80AA9810: EN_SAKASA_TOGEZO .. EN_STAR_COIN_VOLT)

Branch `stage6/en-16`, from `main_working` 9d0d6e0, with `main_working` e40c7d6 (profile, obj-01,
obj-02, en-17, en-18, en-19 merged) merged in before the push. One new file,
`runtime/gm_en_16.c` (364 functions, register-exact, structured).

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The first starts at
EN_SAKASA_TOGEZO's build 0x80A9B6E0, after en-15's last unit (EN_RULETBLOCK, built at
0x80A9A490); the last ends at 0x80AAB40F, where en-17's EN_SUPER_BIGPILE_LEFT begins. EN_STAR_COIN,
EN_STAR_COIN_LINE and EN_STAR_COIN_VOLT are one unit: their three builds come one after another,
and all three store daEnStarCoin_c's vtable (0x80B096B0). EN_SLIP_PENGUIN is a unit of its own
(build, create, execute, draw, deleteReady, doDelete, destructor; vtable 0x80B08680), though
EN_SLIP_PENGUIN2's code follows right after it.

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A9B6E0-0x80A9CBCF | EN_SAKASA_TOGEZO (58) | daEnSakasaTogezo_c (0x80B074DC) | 2,520 | Sakasa_Walk, Sakasa_Turn; Slide (virtual) | 26 |
| 0x80A9CBD0-0x80A9F66F | EN_SANBO (145) | daEnSanbo_c (0x80B07998) | 2,048 | Move, Damage, Vacume, CriticalDie, FreezeDie | 58 |
| 0x80A9F670-0x80AA1CAF | EN_SANBO_EL (147) | daEnSanboEl_c (0x80B07E18) | 1,560 | Move, DamageJump, DamageJump_Fin, Vacume, DamageFall, CriticalFall, FreezeFall; Ice (virtual) | 53 |
| 0x80AA1CB0-0x80AA234F | EN_SANBO_PARTS (146) | daEnSanboParts_c (0x80B08378) | 1,360 | Wait | 13 |
| 0x80AA2350-0x80AA246F | EN_SLIP_PENGUIN (196) | daEnSlipPenguin_c (0x80B08680) | 1,320 | - | 7 |
| 0x80AA2470-0x80AA681F | EN_SLIP_PENGUIN2 (198) | daEnSlipPenguin2_c (0x80B089C0; four 2-slot vtables 0x80B08C40-0x80B08C70) | 4,288 | Wait, Pipe, Slide, Damage, Slow, IceSlow, IceFast; DieFall, DieFumi (virtual) | 94 |
| 0x80AA6820-0x80AA972F | EN_SNAKEBLOCK (500) | daEnSnakeBlock_c (0x80B09178) | 11,072 | Wait, Move, Shake, Stop, Collapse1-3 | 60 |
| 0x80AA9730-0x80AAB40F | EN_STAR_COIN (61), EN_STAR_COIN_LINE (62), EN_STAR_COIN_VOLT (63) | daEnStarCoin_c (0x80B096B0) | 1,760 | SearchID, GetWait, DemoDown, WaitDown | 53 |

- 364 functions = every recompiled function in 0x80A9B6E0-0x80AAB40F except the StateID template
  copies there (`gm_state_ids.c`, shared). The row's "~364".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
  Class names from the StateID strings the static inits register; daEnSlipPenguin_c made from its
  profile. NSMBW-Decomp has no source for these units.
- EN_SAKASA_TOGEZO's Slide is a virtual state (its superID getter is here): the two PTMF triples
  are Sakasa_Walk and Sakasa_Turn - named by a new step in the naming script (the names minus
  the states with a superID getter in the unit).
- Courses (sprite data): EN_SANBO in 2-5 (it builds EN_SANBO_EL / EN_SANBO_PARTS);
  EN_SAKASA_TOGEZO in 2-33 .. 2-35 and 6-2 (area 4); EN_SLIP_PENGUIN2 in 3-1 (areas 1 and 2);
  EN_SNAKEBLOCK in 3-24 (layers 1 / 2 - not created by any run here); EN_STAR_COIN in almost every
  course (1-1 at x 3432 and 5896). No course places EN_SLIP_PENGUIN, EN_SANBO_EL, EN_SANBO_PARTS,
  EN_STAR_COIN_LINE or EN_STAR_COIN_VOLT.

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 25 functions - seven static
  inits, four superID getters, two of the ceiling spiny's virtuals, and 12 of the star coin's
  (build, create, execute, draw, doDelete, isCollected, modelSetup, try107560, the GetWait state's
  initialize / execute, isQuakeDamage, destructor). Their bodies (with their comments) and E()
  lines deleted, and their 25 lines in hle_funcs.txt's d_enemiesNP section. Each body was
  referenced only by its own E() line (grep). The transliteration's comments are kept in the new
  functions' comments, and its names where it had them.
- The other 339 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 25 lines removed from the d_enemiesNP section; a new section at the
  end (364 names, `# track B (stage 6): en-16 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_16` before `rt_plat_win` /
  `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the 25 functions removed (2,802 lines).
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-17: the recompiled bodies converted by my script (not committed) and restructured (no
gotos), named by a second script. One more fix to the converter in this row: statements after an
unconditional branch and before the next label (never reached - an alignment nop between a loop's
`b TEST` and the loop's top) are dropped. With the nop there, a loop entered at its test was not
recognised and became a skip flag set before it, so the loop never ran: sb_create (the Pokey's
segment mask loop) and the snake block's three Collapse initializes. Found by the strict A/B in
2-5 (bisected with `orig:` halves of the Pokey's 58 functions), fixed, and checked that no
function of en-17, en-18, en-19 or profile has a statement in that position (none). The
self-test's choice also leaves out tail calls by plain symbol now (stz_vf2A0 tail-calls
fn_8003B6F0: run on the scratch it jumped into it).

## Directed tests (inert without their variables)

- `RT_TEST_EN16="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from the Pokey's
  execute wrapper (fn_3_FA0A0), so in 2-5: `RT_WARP=1,4,0,0`. Used:
  `4200:58:0:96:0:togezo;4200:198:0:-96:0:penguin2;4250:147:0:64:0:sanbo;4250:146:0:-64:0:sanbo;4300:196:0:128:0;4350:63:0:48:48:star_coin;4400:62:0:-48:48:star_coin`
  (all seven created) and, in a run of its own, the ice snake block:
  `4200:500:2010011F:64:-16:block_snake_ice`.
- `RT_GM_SELFTEST=en16` runs from the same hook. Leave fn_3_FA0A0 out of an `orig:` list when
  either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags.

Strict A/B (a native run vs `RT_GM_VERIFY=orig:<all 364>`; the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 31,462 | 0 |
| s_stock_1-1 (430 s) | 23,348 | 0 |
| d_no_input (300 s) | 20,615 | 0 |
| 2-5, RT_TEST_EN16 (the seven spawns above) | 9,630 | 0 |
| 2-5, the ice snake block spawned | 15,622 | 0 |
| 2-5 (Pokeys) | 11,573 | 0 |
| 2-33 (ceiling spinies) | 9,726 | 0 |
| 6-2 area 4 (ceiling spinies) | 10,228 | 0 |
| 3-1 (Cooligans), areas 1 and 2 | 11,013 / 11,262 | 0 |
| 3-24 at x 1800 and x 7200 | 11,961 / 11,086 | 0 |
| 1-2 area 2 (a star coin) | 10,801 | 0 |

After merging e40c7d6 (the shared files taken from it, this row's changes made again on them:
the 25 functions out of gm_en_enemies.c and hle_funcs.txt, the section, the build lists,
gm_prologue.c regenerated), rebuilt and run again: 2-5 with the seven spawns 10,879 fields,
s_stock_1-1 27,359, 2-33 12,069 - 0 different.

The first 2-5 runs differed (from field 4784): the converter fix above. The rows after the fix
are those in the table; the stock inputs and 2-33 ran before it - the fix changed four functions
(the Pokey's create, the snake block's Collapse initializes), none of which those inputs reach.

Reach (`RT_GM_VERIFY=count` over the course runs, the spawn runs and the register runs): 170
functions; with the self-test, 224 of 364. Not reached: most of the Cooligan's (Pipe, IceSlow,
IceFast, DieFumi, its four small callback classes), the Pokey's damage / Vacume / CriticalDie /
FreezeDie and its segment helpers, the segment's falls and Ice, the snake block's movement (it
needs its rail and the player on it: created alone it only waits), the star coin's hit callbacks
and DemoDown / WaitDown.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 364 minus builds,
creates, destructors, static inits, doDeletes, heap / model creation, the ActivePhysics list
functions, the level effects' players and every function that reaches one by a direct call -
292):

| run | functions verified | calls | differences |
|---|---|---|---|
| 2-5, the seven spawns | 77 | 42,964 | 3,913 |
| 2-5, the ice snake block | 20 | 2,214 | 266 |
| 2-33 | 18 | 87,409 | 4,606 |
| 3-1 | 33 | 8,573 | 1,055 |
| 3-24 | 24 | 14,022 | 1,886 |
| 1-2 area 2 | 12 | 498 | 187 |
| 6-2 area 4 | 15 | 819 | 43 |

95 functions verified, 156,499 calls. The differences are in 20 functions, all second-run
artifacts (the PowerPC version runs first and changes state outside the declared ranges): CR left
by m3d's draw-list entry (every draw), poll counts (sounds, effects), the state machines' movement
made twice (memory at + 0x5B4 and the Cooligan's states), stz_vf5C's f1 (a tail call into
fn_8003DF50, which reads what the first run changed), sp2_f3C00's r5 (left by dBg_ctr_c::set,
which takes another path the second time: the collision is already registered). The strict A/B
is identical on every course above.

Self-test (`RT_GM_SELFTEST=en16`, 2-5): 78 functions x 300 rounds, 23,400 calls, 0 different
(the scratch is 0x3000 bytes now: the snake block is 0x2B40).

## CHANGELOG entry (draft)

- **Stage 6: en-16 - eight more d_enemiesNP units decompiled (364 functions, 10 profiles).**
  `runtime/gm_en_16.c`: daEnSakasaTogezo_c (the ceiling spiny), daEnSanbo_c / daEnSanboEl_c /
  daEnSanboParts_c (the Pokey and its segments), daEnSlipPenguin_c, daEnSlipPenguin2_c (Cooligan),
  daEnSnakeBlock_c and daEnStarCoin_c (EN_STAR_COIN, _LINE, _VOLT). 25 functions moved out of
  gm_en_enemies.c, the rest were recompiled only. Register-exact, structured (no gotos). Directed
  test `RT_TEST_EN16` (spawns from 2-5's Pokey), self-test en16. Verified: strict A/B identical on
  s_stock_quicksave, s_stock_1-1, d_no_input and eleven course / spawn runs; register verify 95
  functions (second-run artifacts only); self-test 23,400 calls, 0 different. HANDOFF_en-16.md.

## docs/DECOMP.md row (draft)

| en-16: daEnSakasaTogezo_c .. daEnStarCoin_c, 10 profiles (d_enemiesNP 0x80A9B6E0-0x80AAB40F) | gm_en_16.c | 364 | track B, register-exact, structured; strict A/B (stock inputs + 2-5 / 2-33 / 6-2 / 3-1 / 3-24 / 1-2 and spawns), regs, self-test en16; RT_TEST_EN16 |

## Open items

- 140 functions not reached (above). The snake block needs its course data (3-24's layers 1 / 2
  were not created by a run here); the death / ice / Yoshi paths need a player's attack.
- Helpers without a transliteration name are by address (`<unit>_fXXXX`); class-own virtuals past
  dEn_c's are vfXXX; the Cooligan's four small vtables are `sp2_c<n>_vf8 / vfC`.
- `RT_TEST_EN16` duplicates the spawn hooks of obj-01 / en-17 / en-18 / en-19 (all unmerged when
  this was made): once one is in, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
