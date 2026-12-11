# HANDOFF: stage 6, en-11 (d_enemiesNP, profiles built at 0x80A48F80-0x80A5A610: EN_KILLER .. EN_LARGE_KURIBO)

Branch `stage6/en-11`, from `main_working` 8608447 (en-12 .. en-15 merged; still the latest when
pushed). One new file, `runtime/gm_en_11.c` (360 functions, register-exact, structured).

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The first starts at
EN_KILLER's build 0x80A48F80, after en-10's last unit (EN_KERONPA); the last ends at 0x80A5B09F,
where en-12's EN_LIFT_BURANKO begins (0x80A5B0A0). Two groups of profiles share a unit, their
builds in a row and identical but for their addresses:

- EN_KILLER, EN_SEARCH_KILLER, EN_MAGNUM_KILLER, EN_SEARCH_MAGNUM_KILLER (0x140 bytes apart): one
  class, daEnKiller_c (2,592 bytes, vtable 0x80AF6760), the profile telling the four apart.
- EN_MAGNUM_KILLER_HOUDAI, EN_KILLER_HOUDAI, EN_KILLER_HOUDAI_SLIDE (0x1B0 bytes apart): one class,
  which registers its states as daEnKild_c (3,656 bytes, vtable 0x80AF6DF8).

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A48F80-0x80A4DEEF | EN_KILLER / EN_SEARCH_KILLER / EN_MAGNUM_KILLER / EN_SEARCH_MAGNUM_KILLER (127-130) | daEnKiller_c (0x80AF6760) | 2,592 | Move, MagMove, SearchMove, SearchMagMove, DieFall, DieFumi, DieOther, DieGoal, DieBigFall, EatOut (the last six virtual too) | 97 |
| 0x80A4DEF0-0x80A5109F | EN_MAGNUM_KILLER_HOUDAI / EN_KILLER_HOUDAI / EN_KILLER_HOUDAI_SLIDE (471, 470, 556) | daEnKild_c (0x80AF6DF8) | 3,656 | Wait, Slide, Fall | 37 |
| 0x80A510A0-0x80A529EF | EN_KING_KILLER (378) | daEnKingKiller_c (0x80AF71F8) | 6,168 | Wait, Move | 28 |
| 0x80A529F0-0x80A530EF | EN_KOOPADOOR (233) | daEnKoopadoor_c (0x80AF75A4) | 1,592 | - | 14 |
| 0x80A530F0-0x80A55F5F | EN_KOPONE (288) | daEnKopone_c (0x80AF79A8) | 2,472 | Swim, Turn, Attack_wait, Attack_swim, AttackRevivalWait, Die | 56 |
| 0x80A55F60-0x80A57E1F | EN_KURIBO (51) | daEnKuribo_c (0x80AF7E28) | 2,168 | Down, Born_Split1, Born_Split2, BlockAppear, EatOut_Ready, Dokan_Down, Auto_Walk | 46 |
| 0x80A57E20-0x80A598AF | EN_LANDBARREL (342) | daEnLandBarrel_c (0x80AF8388) | 1,400 | Air_1st, Air, Move, Break | 43 |
| 0x80A598B0-0x80A5A60F | EN_LARGE_BARNAR (156) | daEnLargeBarnar_c (0x80AF8790) | 3,048 | Wait, Fire (virtual PTMFs, below) | 20 |
| 0x80A5A610-0x80A5B09F | EN_LARGE_KURIBO (291) | daEnLargeKuribo_c (0x80AF8B78) | 1,904 | - | 19 |

- 360 functions = every recompiled function in 0x80A48F80-0x80A5B09F except the StateID template
  copies there (`gm_state_ids.c`, shared). The row's "~360".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
  Class names from the StateID strings the static inits register; the stateless ones made from
  their profiles. NSMBW-Decomp has no source for these units.
- EN_LARGE_BARNAR's two states are virtual: their PTMFs (0x80AF8A3C) are {0, vtable slot, 0x60}
  (Wait 0x288 / 0x284 / 0x280, Fire 0x294 / 0x290 / 0x28C, per state finalize, execute,
  initialize as elsewhere), so the naming script left the slots vfXXX; named by hand from them,
  as en-12's Hammer Bro lift.
- daEnKoopadoor_c has no create or draw of its own (its base's); its vf280 .. vf2B0 stay vfXXX.
  daEnKuribo_c and daEnLargeKuribo_c have no execute of their own either: the Goomba base's
  virtuals (vf2B0 .. vf2EC) stay vfXXX, as en-12's mini Goomba's.
- Courses (sprite data): EN_KILLER_HOUDAI in 3-2 (from x = 408) and 9-3; EN_KILLER_HOUDAI_SLIDE in
  7-2, 7-4, 7-22; EN_MAGNUM_KILLER_HOUDAI in 7-4, 7-22; EN_KING_KILLER in 9-8; EN_KOOPADOOR in 8-24
  (area 3); EN_KOPONE in 4-24 (areas 3, 4) and 5-21 (area 2); EN_KURIBO in 86 places; EN_LARGE_KURIBO
  in 1-35. No course places the four Bullet Bills (the blasters fire them), EN_LANDBARREL or
  EN_LARGE_BARNAR.

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 35 functions - seven static
  inits, eight superID getters and twenty of daEnKuribo_c's (build, doDelete, dtor, its Auto_Walk
  and Dokan_Down states, eleven of its virtuals). Their bodies (with their comments) and E() lines
  deleted (2,703 lines), and their 35 lines in hle_funcs.txt's d_enemiesNP section. Each body was
  referenced only by its own E() line (grep). The transliteration's comments are kept in the new
  functions' comments.
- The other 325 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 35 lines removed from the d_enemiesNP section; a new section at the
  end (360 names, `# track B (stage 6): en-11 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_11` after `gm_en_12` (the en rows together,
  before `gm_da_wm_kinoko` and the platform file).
- `runtime/gm_en_enemies.c`: the 35 functions removed.
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).
- No plain-symbol call in gm_en_11.c names a function any row registers (checked against the whole
  hle_funcs.txt, after the merge's link fixes).

## How it was made

As en-12: the recompiled bodies converted by my script (not committed) and restructured (92 skip
flags, no gotos), named by a second script. Three functions set a skip flag near a loop; read by
hand: two set theirs only outside their loops (case chains), and the third (kl_fB150, the Bullet
Bills' collision walk) sets and clears both of its flags inside the loop body correctly (every
path leaves by `break` - the function's end - or reaches the clear before the next pass). None has
en-13's never-cleared shape.

Two fixes to the naming config on the way (no code change): the merge of the Bullet Bills' four
units renamed `SMKL_` to `SKL_` (`MKL_` is in `SMKL_`), and merging in that order shrank the unit's
end; the define names corrected (`KL_VTABLE`, `KL_STR_*`, `KL_PTMF`). The object file is
byte-identical before and after (cmp), so every run below covers the final source.

## Directed tests (inert without their variables)

- `RT_TEST_EN11="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from
  daEnKild_c's execute wrapper (fn_3_ABC20), so in 3-2: `RT_WARP=2,1,0,0` (the first blaster at
  x = 408 runs from the start until the player has moved on, about frame 4,250 with x_mixed).
  Used:
  - `4200:233:0:160:0:boss_koopa_door;4250:288:0:-128:0:fishbone;4300:51:0:96:0:kuribo` - all
    created, the run to the end.
  - `4150:342:0:96:32:lift_taru` (the landing barrel) and `4150:378:0:300:64:killer_king` (a King
    Bill), one per run - created, the runs to the end.
  - Six more lists crashed, at the same field (4,785) in both builds, the A/B identical up to it.
    Three had EN_LARGE_BARNAR created alone: its create does not return (nothing after it runs)
    until the crash. The other three had Bullet Bills created alone (EN_KILLER, EN_SEARCH_KILLER
    or both), without the blaster that fires them, and `killer_mag` queued
    (EN_MAGNUM_KILLER never created): a call to 0 from m3d's anim bind, then from 0x8016A1C8.
    Which of those two causes that crash was not separated.
  - `killer` is resident in 3-2: queuing it again leaves the entry waiting.
  - Spawn lists here should keep to frames 4,150 .. ~4,250 (the blaster stops running once the
    player has passed it) and leave these out.
- `RT_GM_SELFTEST=en11` runs from the same hook (scratch 0x3000 bytes: the classes are up to
  0x1818). daEnKild_c's execute is left out of the self-test (the hook's wrapper). Leave
  fn_3_ABC20 out of an `orig:` list when either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags. The lists by file (`RT_GM_VERIFY=orig:@<file>`, the
merge's new form).

Strict A/B (a native run vs `RT_GM_VERIFY=orig:@<all 360>`; the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 18,518 | 0 |
| s_stock_1-1 (430 s) | 24,403 | 0 |
| d_no_input (300 s) | 17,849 | 0 |
| 3-2 (Bill Blasters, their Bullet Bills) | 9,764 | 0 |
| 9-3 (Bill Blasters) | 10,189 | 0 |
| 7-2 (sliding blasters) | 9,771 | 0 |
| 7-4 (sliding and Banzai blasters) | 11,043 | 0 |
| 7-4, RT_TEST_POS=4100,1700,-480 (moved to the sliding blasters) | 9,938 | 0 |
| 7-22 (the same) | 10,406 | 0 |
| 7-22, RT_TEST_POS=4100,1100,-1100 | 10,171 | 0 |
| 9-8 (King Bills) | 10,536 | 0 |
| 9-8, RT_TEST_POS=4100,5100,-600 | 10,617 | 0 |
| 8-24 area 3 (the Koopa door) | 9,895 | 0 |
| 4-24 area 3 (Fish Bones) | 10,262 | 0 |
| 5-21 area 2 (Fish Bones) | 10,499 | 0 |
| 1-2 (Goombas) | 10,020 | 0 |
| 1-35 (large Goombas) | 10,619 | 0 |
| 3-2, RT_TEST_EN11 (the Koopa door, a Fish Bone, a Goomba) | 10,325 | 0 |
| 3-2, RT_TEST_EN11 (the landing barrel) | 10,073 | 0 |
| 3-2, RT_TEST_EN11 (a King Bill) | 10,172 | 0 |
| 3-2, RT_TEST_EN11 (the six lists that crash in both builds, above) | 4,785 each | 0 |

Reach (`RT_GM_VERIFY=count` over the course runs, the spawn runs and the register runs): 194
functions; with the self-test, 228 of 360. Not reached:
- the magnum and search Bullet Bills' states (MagMove, SearchMove, SearchMagMove) and the Bullet
  Bills' hit callbacks;
- the Banzai blaster's Fall;
- the Koopa door's opening (vf280 .. vf2AC);
- most of daEnLargeBarnar_c (only its build-time parts: it cannot be spawned alone);
- the Goomba's Down / Born_Split / BlockAppear / EatOut_Ready / Dokan_Down states (pipes, blocks
  and the large Goomba's split);
- the large Goomba's own virtuals;
- the ice, fire, star and death paths.

Register verify (`RT_GM_VERIFY=@<list> RT_GM_VERIFY_REGS=1`). The list is the 360 minus:
- builds, creates, destructors, static inits and doDeletes;
- heap, model, effect and ice creation (the dHeapAllocator helpers at 0x8016A2F0-0x8016A5D0, mEf /
  dEf createEffect, dIceMng createIce, levelEffect cleanup, dEffectBreakMgr spawnTile);
- the ActivePhysics and dBg_ctr list functions;
- the level effects' players (the call through the effect's vtable at +160: kl_vf8C, kl_fBAD0,
  kk_executeState_Move, lbn_executeState_Wait);
- every function that reaches one of those by a direct call;
- daEnKild_c's execute (the hook);
- the executes whose states reach one of those (the Bullet Bills', the King Bill's, the Fish
  Bone's, the landing barrel's, the Koopa door's, the Burner's).

That leaves 242. A first 9-3 run with the level effects' players still listed crashed on its second
run of one (a call to 0 from 0x8016C798, the effect code); 3-2, 7-2 and 7-4 ran with that first
list (247) before the change.

| run | functions verified | calls | differences |
|---|---|---|---|
| 3-2 (first list) | 37 | 2,009 | 579 |
| 9-3 | 26 | 1,205 | 447 |
| 7-2 (first list) | 8 | 8 | 0 |
| 7-4 (first list) / moved | 8 / 8 | 8 / 8 | 0 / 0 |
| 7-22 / moved | 8 / 37 | 8 / 74,891 | 0 / 5,652 |
| 9-8 / moved | 8 / 8 | 8 / 8 | 0 / 0 |
| 8-24 area 3 | 11 | 11 | 0 |
| 4-24 area 3 | 8 | 8 | 0 |
| 5-21 area 2 | 31 | 25,487 | 3,409 |
| 1-2 | 18 | 4,311 | 1,222 |
| 1-35 | 21 | 11,486 | 516 |
| spawns: Koopa door, Fish Bone, Goomba | 46 | 3,131 | 605 |
| spawns: landing barrel | 51 | 4,463 | 944 |
| spawns: King Bill | 40 | 1,961 | 237 |
| spawns: the six lists that crash (to 4,785) | 10-14 | 78 | 4 |

114 functions verified, 129,089 calls. The differences are in 23 functions, all second-run
artifacts:
- CR left by m3d's draw-list entry (kl_draw, kpn_draw, lbr_draw, lkb_vf2CC);
- poll counts (the hit checks, kl_fBAD0, kpn_f4510, the landing barrel's states);
- models and animations advanced twice: the blasters' model updates (kh_fF040, kh_fF2F0: r3 from
  the model's callee), the indirect tail calls on the model at + 1348 (kb_vf2C4, kpn_f4AD0, kb_vf5C,
  kk_executeState_Wait: r3 / f1 / f2), the Goomba's animation counters (kb_vf2DC + 0x5B4 / 0x5B5,
  kb_vf2C8 + 0x5EC), the Fish Bone's (+ 0x734: kpn_executeState_Attack_wait);
- positions moved twice (kpn_executeState_Die: f1);
- the blasters' collision counter (kh_callback_03B0: + 0xA3C / 0xA3D, incremented per call).

The strict A/B is identical on every course and spawn run above.

Self-test (`RT_GM_SELFTEST=en11`, 3-2): 61 functions x 300 rounds, 18,300 calls, 0 different.

## CHANGELOG entry (draft)

- **Stage 6: en-11 - nine more d_enemiesNP units decompiled (360 functions, 14 profiles).**
  `runtime/gm_en_11.c`: daEnKiller_c (the four Bullet Bill profiles), daEnKild_c (the three Bill
  Blaster profiles), daEnKingKiller_c, daEnKoopadoor_c, daEnKopone_c, daEnKuribo_c,
  daEnLandBarrel_c, daEnLargeBarnar_c, daEnLargeKuribo_c. 35 functions moved out of
  gm_en_enemies.c, the rest were recompiled only. Register-exact, structured (no gotos).
  Directed test `RT_TEST_EN11` (spawns from 3-2's first Bill Blaster), self-test en11. Verified:
  strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input and twenty-three course / spawn
  runs; register verify 114 functions (second-run artifacts only); self-test 18,300 calls,
  0 different. HANDOFF_en-11.md.

## docs/DECOMP.md row (draft)

| en-11: daEnKiller_c .. daEnLargeKuribo_c, 14 profiles (d_enemiesNP 0x80A48F80-0x80A5B09F) | gm_en_11.c | 360 | track B, register-exact, structured; strict A/B (stock inputs + 3-2 / 9-3 / 7-2 / 7-4 / 7-22 / 9-8 / 8-24 / 4-24 / 5-21 / 1-2 / 1-35 and spawns), regs, self-test en11; RT_TEST_EN11 |

## Open items

- 132 functions not reached (above). The magnum and search Bullet Bills, the Burner and the Koopa
  door's opening need their course setups: none of the stock courses places them near a start,
  and they cannot be spawned alone (above).
- Helpers without a transliteration name are by address (`<unit>_fXXXX`); class-own virtuals past
  dEn_c's are vfXXX (the Goomba base's slots and the Koopa door's included).
- `RT_TEST_EN11` duplicates the other rows' spawn hooks: once one is shared, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
