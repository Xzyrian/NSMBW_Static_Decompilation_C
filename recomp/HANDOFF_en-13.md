# HANDOFF: stage 6, en-13 (d_enemiesNP, profiles built at 0x80A69C60-0x80A79680: EN_MIDDLE_KURIBO .. EN_OBJ_POL_NEEDLE_UD)

Branch `stage6/en-13`, from `main_working` d9802fe (still the latest when pushed; en-14 and en-15
are on their own branches, not merged - each adds its file after `gm_en_16` in the build lists:
one-line merges). One new file, `runtime/gm_en_13.c` (396 functions, register-exact,
structured).

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The first starts at
EN_MIDDLE_KURIBO's build 0x80A69C60, after en-12's last unit (EN_MET, built at 0x80A674B0); the
last ends at 0x80A7AB7F, where en-14's EN_OBJ_POL_TORIDE begins. Two groups of profiles share a
unit:
- EN_OBJ_HATENA_BLOCK, _HATENAB_, _RENGA_, _CLEAR_, EN_HATENA_BLOCK_LINE, EN_RENGA_BLOCK_LINE:
  six builds in a row, all storing daEnObjBlock_c's vtable (0x80AFE7D0) - one class.
- EN_OBJ_POL_NEEDLE_L, R, LR, U, D, UD: six builds in a row, each storing its own class's vtable
  (L 0x80B00174, R 0x80AFFEC8, LR 0x80AFFC1C, U 0x80AFF970, D 0x80AFF6C4, UD 0x80AFF418), all six
  built on daEnOP_c (EN_OBJ_POL, vtable 0x80AFEF30). Their functions: L's class unprefixed
  (`opn_`), the others `opn_r_`, `opn_lr_`, `opn_u_`, `opn_d_`, `opn_ud_` where their vtables
  differ.

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A69C60-0x80A6ACAF | EN_MIDDLE_KURIBO (290) | daEnMiddleKuribo_c (0x80AFC5A8) | 1,904 | Born | 20 |
| 0x80A6ACB0-0x80A6D7FF | EN_MISTMAN (326) | daEnMistMan_c (0x80AFCA68) | 3,040 | Wait, Mist_St, Mist, Mist_Ed, FumiDmg, Vanish, IceBreak | 57 |
| 0x80A6D800-0x80A7067F | EN_MOUSE (136) | daEnMouse_c (0x80AFD000) | 1,496 | Walk, Turn, PanicRun, PanicTurn, Slave; DieFall, DieFumi (virtual) | 51 |
| 0x80A70680-0x80A7121F | EN_NET_NOKONOKO_LR (170) | daEnNetNokoLR_c (0x80AFD4E8) | 1,544 | Move, Turn | 16 |
| 0x80A71220-0x80A724DF | EN_NET_NOKONOKO_UD (171) | daEnNetNokoUD_c (0x80AFD8A0) | 1,536 | Move, Turn_St, Turn_Ed; NetMove (virtual) | 22 |
| 0x80A724E0-0x80A756FF | EN_NOKONOKO (54) | daEnNoko_c (0x80AFDDEC) | 2,584 | BlockAppear, Walk, Turn, WindTurn, SpitOut_Ready, BgmDance, BgmDanceEd; Wakeup, WakeupTurn (virtual) | 78 |
| 0x80A75700-0x80A75B7F | EN_OBAKEDOOR (230) | daEnObakedoor_c (0x80AFE4B8) | 1,504 | - | 13 |
| 0x80A75B80-0x80A77C1F | the six object blocks (512-515, 517, 518) | daEnObjBlock_c (0x80AFE7D0; a daEnBlockMain_c) | 2,144 | Wait, HitWait, SerchRailID, SerchObjPolID | 38 |
| 0x80A77C20-0x80A7905F | EN_OBJ_POL (436) | daEnOP_c (0x80AFEF30) | 19,504 | Still, Vanish, MoveNormal | 44 |
| 0x80A79060-0x80A7AB7F | the six needles (438-443) | six classes on daEnOP_c (above) | 19,680-20,040 | - | 57 |

- 396 functions = every recompiled function in 0x80A69C60-0x80A7AB7F except the StateID template
  copies there (`gm_state_ids.c`, shared). The row's "~396".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
  Class names from the StateID strings the static inits register (with the game's spellings:
  SerchRailID, daEnOP_c); the stateless ones made from their profiles. NSMBW-Decomp has no source
  for these units.
- States: the naming script now drops the states that have a superID getter in the unit
  case-insensitively (the transliteration's getters spell them `Netmove`, `Wakeupturn`), and drops
  a PTMF-like triple that is not next to the state table (EN_OBJ_POL: a collision callback table
  at 0x80AFEF0C).
- Courses (sprite data): EN_NOKONOKO in 1-1 and most World 1-7 courses; EN_MIDDLE_KURIBO in 1-34
  (and from a split big Goomba); EN_MISTMAN in 7-5; EN_MOUSE in 4-21; EN_NET_NOKONOKO_LR / _UD in
  4-24; EN_OBAKEDOOR in the ghost houses (3-20, 3-21, 4-21, 5-21); the object blocks in many
  (EN_OBJ_HATENA_BLOCK in 1-3, 1-4, 1-20, 2-1 ..., the lines in 1-5, 7-3, the renga in 2-5, 2-6,
  the clear block in 1-24, 2-3, 3-4, 5-4). No course places EN_OBJ_POL or the needles (the tower
  variant EN_OBJ_POL_TORIDE, en-14, is what the towers use).

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 94 functions - eight static
  inits, five superID getters, four builds and 77 others; by unit 52 of the Koopa's, 20 of the
  object block's, 13 of the ghost house door's, 3 of the mouse's, 2 of the climbing Koopa UD's,
  one each of the middle Goomba's, the mist man's, the climbing Koopa LR's and daEnOP_c's. Their
  bodies (with their comments) and E() lines deleted, and their 94 lines in hle_funcs.txt's
  d_enemiesNP section. Each body was referenced only by its own E() line (grep). The
  transliteration's comments are kept in the new functions' comments, its names where it had
  them (nk_turnFrom, nk_landEffect, ob_spawnItem, ob_checkItem10, ...).
- The other 302 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 94 lines removed from the d_enemiesNP section; a new section at the
  end (396 names, `# track B (stage 6): en-13 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_13` after `gm_en_16`, before
  `rt_plat_win` / `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the 94 functions removed (5,851 lines).
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-14: the recompiled bodies converted by my script (not committed) and restructured (51 skip
flags, no gotos), named by a second script. Two things new in this row:
- the converter now takes `addic rX, r1, N` (an address on the stack with its carry: the Koopa's
  head node callback) as `sp + N`;
- ms_fDE10 (the mouse's chain walk: two loops, both entered at the inner one's test, the outer
  back-edge going from after the inner loop to that test) is written by hand - the converter's
  structure for it set a skip flag before the loops that never cleared, so they never ran. The
  check for that shape (a skip flag set unconditionally right before its guarded block) finds
  nothing else here or in en-14 .. en-19 / profile. Strict A/B in 4-21 area 2 reaches it.

## Directed tests (inert without their variables)

- `RT_TEST_EN13="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from the Koopa's
  execute wrapper (fn_3_CFE50), so in 1-20: `RT_WARP=0,19,0,0` (Koopas from the start). Used:
  `4200:290:0:96:0:kuriboBig;4250:326:0:-96:32:huhu;4300:136:0:64:0:mouse;4350:230:0:-64:0:obj_door_obake;4400:512:0:128:48;4450:170:0:-128:0:nokonokoB;4500:171:0:160:0:nokonokoB`
  (all seven created).
  - EN_OBJ_POL (436) created alone stops the game (frames stop advancing), as en-14's tower
    variant: it needs its course. The middle Goomba needs `kuriboBig` and the climbing Koopas
    `nokonokoB` (with `kuribo` / `nokonokoA` they crash on their first draw). The same in both
    builds.
- `RT_GM_SELFTEST=en13` runs from the same hook (scratch 0x5000 bytes: the needles' classes are up
  to 0x4E48). Leave fn_3_CFE50 out of an `orig:` list when either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags.

Strict A/B (a native run vs `RT_GM_VERIFY=orig:<all 396>`; the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 30,822 | 0 |
| s_stock_1-1 (430 s; Koopas, ? blocks) | 25,691 | 0 |
| d_no_input (300 s) | 19,938 | 0 |
| 1-20, RT_TEST_EN13 (the seven spawns) | 9,094 | 0 |
| 1-20 (Koopas, a ? block) | 10,827 | 0 |
| 7-5 at the mist men (RT_TEST_POS=4100,780,-620) | 10,029 | 0 |
| 4-21 (ghost house doors) / area 2 (mice) | 10,220 / 10,306 | 0 |
| 4-24 at the climbing Koopas (RT_TEST_POS=4100,1100,-336) | 10,128 | 0 |
| 1-34 (middle Goombas) | 11,171 | 0 |
| 1-5 area 2 (block lines) | 10,258 | 0 |
| 2-6 at the brick blocks (RT_TEST_POS=4100,2300,-600) | 9,996 | 0 |
| 5-4 (clear blocks) | 10,614 | 0 |

Reach (`RT_GM_VERIFY=count` over the course runs, the spawn runs and the register runs): 163
functions; with the self-test, 227 of 396. Not reached: EN_OBJ_POL's movement and all of the
needles' (no course places them; created alone they stop the game), the Koopa's BlockAppear /
WindTurn / BgmDance states (from a block, the wind, the music's dance beats), most of the mist
man's states, the mouse's panic and deaths, the object block's item spawning and rail search, the
hit / ice paths.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 396 minus builds,
creates, destructors, static inits, doDeletes, heap / model creation, the ActivePhysics list
functions, the level effects' players, every function that reaches one by a direct call and the
executes whose states do (the mist man's Mist / Wait / IceBreak / Vanish paths, the Koopa's
nk_f2F20 / nk_vf2F8 and both executes) - 303):

| run | functions verified | calls | differences |
|---|---|---|---|
| 1-20, the seven spawns | 95 | 70,175 | 6,484 |
| 1-20 | 36 | 64,183 | 5,675 |
| 7-5 | 14 | 1,801 | 233 |
| 4-21 | 13 | 110 | 2 |
| 4-24 | 17 | 81 | 5 |
| 1-34 | 10 | 20,791 | 4 |
| 1-5 area 2 | 23 | 8,727 | 729 |

102 functions verified, 165,868 calls. The differences are in 22 functions, all second-run
artifacts: CR left by m3d's draw-list entry (the draws) and by a callee (mkr_vf2CC's from
fn_800342F0), poll counts, the states moving the actor twice (memory at + 0x5B4 and the state
machines' fields), the Koopa's head node callback's f1 (it turns the matrix in r5 in place, outside
its declared range: the second run turns it again). The strict A/B is identical on every course
above.

Self-test (`RT_GM_SELFTEST=en13`, 1-20): 91 functions x 300 rounds, 27,300 calls, 0 different.

## CHANGELOG entry (draft)

- **Stage 6: en-13 - ten more d_enemiesNP units decompiled (396 functions, 20 profiles).**
  `runtime/gm_en_13.c`: daEnMiddleKuribo_c, daEnMistMan_c, daEnMouse_c, daEnNetNokoLR_c /
  daEnNetNokoUD_c (the climbing Koopas), daEnNoko_c (the Koopa Troopa), daEnObakedoor_c,
  daEnObjBlock_c (the six object block profiles), daEnOP_c and the six needle classes built on it.
  94 functions moved out of gm_en_enemies.c, the rest were recompiled only. Register-exact,
  structured (no gotos; one function written by hand). Directed test `RT_TEST_EN13` (spawns from
  1-20's Koopas), self-test en13. Verified: strict A/B identical on s_stock_quicksave,
  s_stock_1-1, d_no_input and eleven course / spawn runs; register verify 102 functions
  (second-run artifacts only); self-test 27,300 calls, 0 different. HANDOFF_en-13.md.

## docs/DECOMP.md row (draft)

| en-13: daEnMiddleKuribo_c .. the EN_OBJ_POL needles, 20 profiles (d_enemiesNP 0x80A69C60-0x80A7AB7F) | gm_en_13.c | 396 | track B, register-exact, structured; strict A/B (stock inputs + 1-20 / 7-5 / 4-21 / 4-24 / 1-34 / 1-5 / 2-6 / 5-4 and spawns), regs, self-test en13; RT_TEST_EN13 |

## Open items

- 169 functions not reached (above); EN_OBJ_POL and its needles need a course that places them
  (none does) or a hook that gives them their data.
- Helpers without a transliteration name are by address (`<unit>_fXXXX`); class-own virtuals past
  dEn_c's are vfXXX.
- nk_headNodeCallback's verify range is the object (r3); its writes go to the matrix in r5 (like
  en-18's wpk_headNodeCallback, whose range was changed to the matrix) - harmless for the A/B,
  noisy for the register verify.
- `RT_TEST_EN13` duplicates the other rows' spawn hooks: once one is shared, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
