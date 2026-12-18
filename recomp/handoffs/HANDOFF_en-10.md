# HANDOFF: stage 6, en-10 (d_enemiesNP, profiles built at 0x80A38A40-0x80A45FF0: EN_JUMPDAI .. EN_KERONPA)

Branch `stage6/en-10`, from `main_working` 8608447 (still the latest when pushed). One new file,
`runtime/gm_en_10.c` (352 functions, register-exact, structured).

en-11 (`stage6/en-11`, pushed, not merged) is the next row up. The two touch the same lines of the
build lists (`gm_en_11` and `gm_en_10` each after `gm_en_12`), a one-line merge. One call here
goes into en-11's range: the note under "How it was made".

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The first starts at
EN_JUMPDAI's build 0x80A38A40, after en-09's last unit; the last ends at 0x80A48F7F, where en-11's
EN_KILLER begins (0x80A48F80). One pair of profiles shares a unit: EN_KARON and EN_BIGKARON, their
builds 0x140 bytes apart and identical but for their addresses - one class, which registers its
states as daEnKanon_c (2,176 bytes, vtable 0x80AF55F8; the profile tells the two apart).

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A38A40-0x80A3AF2F | EN_JUMPDAI (497) | daEnJumpdai_c (0x80AF3F54) | 1,648 | Move, CarryUp, CarryUpThrow, EatOut (virtual too) | 41 |
| 0x80A3AF30-0x80A3D4DF | EN_JUMPPUKU (191) | daEnJumpPuku_c (0x80AF4400) | 1,544 | Swim, JumpWait, JumpReary, Jump, HitSpinDown, HitSpin, DieOther, EatOut (the last three virtual too) | 45 |
| 0x80A3D4E0-0x80A3E73F | EN_KAITEN_HOUDAI (494) | daEnKaitenHoudai_c (0x80AF49F0) | 3,216 | - (its own PTMF dispatch, below) | 19 |
| 0x80A3E740-0x80A4066F | EN_KANIBO (286) | daEnKanibo_c (0x80AF4D60) | 1,632 | Wait, RockUp, Jump, BackMove, DieFumi, DieFall (the last two virtual too) | 44 |
| 0x80A40670-0x80A4114F | EN_KANITAMA (287) | daEnKanitama_c (0x80AF5260) | 1,456 | - | 28 |
| 0x80A41150-0x80A44C8F | EN_KARON / EN_BIGKARON (163, 164) | daEnKanon_c (0x80AF55F8) | 2,176 | Walk, Turn, FumiStop, Damage, Wait, GetUp, SpinDie, DieOther, DieFall (the last two virtual too) | 81 |
| 0x80A44C90-0x80A45FEF | EN_KARON_HEAD (165) | daEnKanonHead_c (0x80AF5BD0) | 1,504 | DeadWait, Dead, Vibration, Search, SearchEnd | 28 |
| 0x80A45FF0-0x80A48F7F | EN_KERONPA (224) | daEnKeronpa_c (0x80AF60A0) | 2,648 | Move, AttackSt, AttackMd, AttackMdBoyon, Attack, Explode, DieFumi, DieFall, DieBigFall (the last three virtual too) | 66 |

- 352 functions = every recompiled function in 0x80A38A40-0x80A48F7F except the StateID template
  copies there (`gm_state_ids.c`, shared). The row's "~352".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
  Class names from the StateID strings the static inits register (the Dry Bones and their head:
  daEnKanon_c, daEnKanonHead_c); the stateless ones made from their profiles. NSMBW-Decomp has no
  source for these units.
- The virtual states' PTMFs ({0, vtable slot, 0x60}) here are all dEn_c's (DieFall, DieFumi,
  EatOut, HitSpin ..), named through their superID getters, as before.
- daEnKaitenHoudai_c (its archive `killer_rot_houdai`: the rotating Bill Blaster) registers no
  StateIDs: its 7 PTMFs feed its own `__ptmf_scall` dispatch (kth_fDE90, kth_fDF60), so its
  helpers keep their by-use names.
- Courses (sprite data):
  - EN_JUMPDAI: 23 places (3-33, 3-34, 3-35 from the start; 2-20, 5-22, 6-6 ..);
  - EN_KAITEN_HOUDAI: 6-1 (from x = 2768) and 6-33 (from x = 224);
  - EN_KANIBO: 4-3 (x = 640, 832 ..);
  - EN_KARON: 76 places (1-22, 1-24 ..);
  - EN_BIGKARON: 7-24 (x = 2880);
  - EN_KERONPA: 8-3 (x = 6464).

  No course places EN_JUMPPUKU, EN_KANITAMA (the crab's rock) or EN_KARON_HEAD:
  spawned, below.

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 17 functions - six static inits
  and eleven superID getters. Their bodies (with their comments) and E() lines deleted (2,176
  lines), and their 17 lines in hle_funcs.txt's d_enemiesNP section. Each body was referenced only
  by its own E() line (grep). The transliteration's comments are kept in the new functions'
  comments.
- The other 335 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 17 lines removed from the d_enemiesNP section; a new section at the
  end (352 names, `# track B (stage 6): en-10 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_10` after `gm_en_12` (the en rows together,
  before `gm_da_wm_kinoko` and the platform file).
- `runtime/gm_en_enemies.c`: the 17 functions removed.
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-11: the recompiled bodies converted by my script (not committed) and restructured (24 skip
flags, no gotos), named by a second script. Two functions set a skip flag near a loop; read by
hand: both set theirs before their loops, never inside. None has en-13's never-cleared shape.

One call crosses into en-11's range: the rotating Bill Blaster's callback (0x80A3E0A0,
kth_callback_E0A0) calls fn_3_AA270 (0x80A4D040, a Bullet Bill helper). en-11 lists it in
hle_funcs.txt and main_working does not, so its plain symbol exists only before en-11's merge and
its hle_ entry only after (the merge commit's "link fixes"). The call is written as
`{ ctx->lr = 0x80A3E434u; ppc_call_indirect(ctx, base, 0x80A4D040u); }`: the function table finds
whichever the build has. Like the `bl`, it leaves CTR alone, so it stays register-exact. It builds
and runs either way, so it needs no change at either merge. Every other `hle_` name gm_en_10.c uses
is in this branch's hle_funcs.txt, and no plain-symbol call names a listed function (checked).

## Directed tests (inert without their variables)

- `RT_TEST_EN10="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from
  daEnJumpdai_c's execute wrapper (fn_3_95F60), so in 3-35: `RT_WARP=2,34,0,0` (four trampolines
  from the start). Used:
  - `4150:191:0:160:32:pukupuku` (EN_JUMPPUKU), `4150:224:0:200:0:keronpa` (EN_KERONPA),
    `4150:494:0:-200:32:killer_rot_houdai` (EN_KAITEN_HOUDAI), one per run - created, the runs to
    the end.
  - `4150:286:0:-160:0:kanibo;4155:287:0:128:64` (the crab, then its rock alone) and
    `4150:163:0:-128:0:karon;4155:164:0:160:0;4160:165:0:96:32` (the two Dry Bones and
    EN_KARON_HEAD; the head's and the small Dry Bones' creates returned 0) crash in both builds at
    the same field (4,952 and 4,785: a call to 0 from 0x8016A1C8, after m3d's anim bind found no
    function), the A/B identical up to it. Both are covered by their courses (4-3, 1-22, 1-24).
- `RT_GM_SELFTEST=en10` runs from the same hook (scratch 0x2000 bytes: the classes are up to
  0xC90). daEnJumpdai_c's execute is left out of the self-test (the hook's wrapper). Leave
  fn_3_95F60 out of an `orig:` list when either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags; the lists by file (`RT_GM_VERIFY=orig:@<file>`).

Strict A/B (a native run vs `RT_GM_VERIFY=orig:@<all 352>`; the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 22,527 | 0 |
| s_stock_1-1 (430 s) | 20,210 | 0 |
| d_no_input (300 s) | 15,537 | 0 |
| 3-35 (trampolines) | 8,635 | 0 |
| 3-34 (trampolines) | 8,021 | 0 |
| 6-33 (rotating Bill Blasters) | 7,679 | 0 |
| 6-1, RT_TEST_POS=4100,2600,-560 (moved to the rotating blasters) | 7,831 | 0 |
| 4-3 (the crabs and their rocks) | 7,769 | 0 |
| 1-22 (Dry Bones) | 7,641 | 0 |
| 1-24 (Dry Bones) | 7,392 | 0 |
| 7-24, RT_TEST_POS=4100,2700,-520 (moved to the big Dry Bones) | 6,584 | 0 |
| 8-3, RT_TEST_POS=4100,6300,-260 (moved to EN_KERONPA) | 6,970 | 0 |
| 3-35, RT_TEST_EN10 (EN_JUMPPUKU) | 8,124 | 0 |
| 3-35, RT_TEST_EN10 (EN_KERONPA) | 8,012 | 0 |
| 3-35, RT_TEST_EN10 (EN_KAITEN_HOUDAI) | 8,751 | 0 |
| 3-35, RT_TEST_EN10 (the crab and its rock: both crash) | 4,952 | 0 |
| 3-35, RT_TEST_EN10 (the Dry Bones and the head: both crash) | 4,785 | 0 |

Reach (`RT_GM_VERIFY=count` over the course runs, the spawn runs and the register runs): 144
functions; with the self-test, 195 of 352. Not reached:
- the trampoline being carried and thrown (CarryUp, CarryUpThrow) and eaten;
- the jumping Cheep Cheep's jumps (JumpWait, JumpReary, Jump: it was spawned on land) and its hit
  callbacks;
- the crab's death states and the rock's hit callbacks (the spawned rock crashes);
- the Dry Bones' FumiStop / Damage / Wait / GetUp (stomped and recovering) and their hit
  callbacks;
- EN_KARON_HEAD past its build (its create returned 0 when spawned);
- EN_KERONPA's death states (its attack and explode states ran);
- the ice and death paths.

Register verify (`RT_GM_VERIFY=@<list> RT_GM_VERIFY_REGS=1`). The list is the 352 minus the same
classes as en-11:
- builds, creates, destructors, static inits and doDeletes;
- heap, model, effect and ice creation;
- the ActivePhysics and dBg_ctr list functions;
- the level effects' players (the call through the effect's vtable at +160);
- every function that reaches one of those by a direct call;
- daEnJumpdai_c's execute (the hook);
- the executes whose states reach one of those (the crab's, the rock's, the Dry Bones', the
  head's, EN_KERONPA's, the jumping Cheep Cheep's).

That leaves 245.

| run | functions verified | calls | differences |
|---|---|---|---|
| 3-35 | 23 | 644,534 | 13,086 |
| 3-34 | 23 | 51,397 | 586 |
| 6-33 | 20 | 4,961 | 555 |
| 6-1, moved | 11 | 11 | 0 |
| 4-3 | 33 | 4,253 | 1,072 |
| 1-22 | 28 | 62,265 | 1,293 |
| 1-24 | 11 | 11 | 0 |
| 7-24, moved | 25 | 20,237 | 55 |
| 8-3, moved | 11 | 11 | 0 |
| spawns: EN_JUMPPUKU | 26 | 700,631 | 14,570 |
| spawns: the crab and its rock (to 4,952) | 32 | 19,378 | 334 |
| spawns: the Dry Bones and the head (to 4,785) | 24 | 165 | 0 |
| spawns: EN_KERONPA | 28 | 50,586 | 1,501 |
| spawns: EN_KAITEN_HOUDAI | 32 | 765,951 | 14,403 |

83 functions verified, 2,324,391 calls. The differences are in 21 functions, all second-run
artifacts:
- CR left by m3d's draw-list entry (jd_draw, jp_draw, knb_draw, knt_draw, kr_draw, krp_draw);
- poll counts (kth_fDF60, kth_callback_E0A0, kr_f1930, kr_f1D60);
- animations advanced twice: the rotating blaster's frame (kth_fDFF0 sets it, kth_execute calls
  it: + 0x774 / 0x775); the crab's states, which advance its animation through an indirect call
  first (+ 0x5F8 / 0x5F9: knb_executeState_Wait, _RockUp, _Jump, _BackMove, _DieFumi);
- floats left by callees running on state the first run moved: the crab's matrix calculation
  (knb_fEDB0: f3 / f7) and its indirect tail call (knb_vf5C), the Dry Bones' model node callback
  (kr_f2950: f2);
- a flag the first run had already set (jp_executeState_Swim + 0x5B6, its first call after the
  spawn).

The strict A/B is identical on every course and spawn run above.

Self-test (`RT_GM_SELFTEST=en10`, 3-35): 66 functions x 300 rounds, 19,800 calls, 0 different.

## CHANGELOG entry (draft)

- **Stage 6: en-10 - eight more d_enemiesNP units decompiled (352 functions, 9 profiles).**
  `runtime/gm_en_10.c`: daEnJumpdai_c, daEnJumpPuku_c, daEnKaitenHoudai_c, daEnKanibo_c,
  daEnKanitama_c, daEnKanon_c (EN_KARON / EN_BIGKARON), daEnKanonHead_c, daEnKeronpa_c. 17
  functions moved out of gm_en_enemies.c, the rest were recompiled only. Register-exact,
  structured (no gotos). One call into en-11's range goes by address, so either merge order
  builds. Directed test `RT_TEST_EN10` (spawns from 3-35's trampolines), self-test en10.
  Verified: strict A/B identical on s_stock_quicksave, s_stock_1-1, d_no_input and fourteen
  course / spawn runs; register verify 83 functions (second-run artifacts only); self-test
  19,800 calls, 0 different. HANDOFF_en-10.md.

## docs/DECOMP.md row (draft)

| en-10: daEnJumpdai_c .. daEnKeronpa_c, 9 profiles (d_enemiesNP 0x80A38A40-0x80A48F7F) | gm_en_10.c | 352 | track B, register-exact, structured; strict A/B (stock inputs + 3-35 / 3-34 / 6-33 / 6-1 / 4-3 / 1-22 / 1-24 / 7-24 / 8-3 and spawns), regs, self-test en10; RT_TEST_EN10 |

## Open items

- 157 functions not reached (above): the carried trampoline, the jumping Cheep Cheep in water,
  and the Dry Bones being stomped need their course setups.
- Helpers without a transliteration name are by address (`<unit>_fXXXX`); class-own virtuals past
  dEn_c's are vfXXX.
- The by-address call into en-11 (above) can become `BL(0x80A3E434u, hle_fn_3_AA270)` once both
  rows are merged, if a plain `bl` form is preferred; as it is, it works either way.
- `RT_TEST_EN10` duplicates the other rows' spawn hooks: once one is shared, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
