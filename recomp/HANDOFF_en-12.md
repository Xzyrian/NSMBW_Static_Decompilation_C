# HANDOFF: stage 6, en-12 (d_enemiesNP, profiles built at 0x80A5B0A0-0x80A674B0: EN_LIFT_BURANKO .. EN_MET)

Branch `stage6/en-12`, from `main_working` d9802fe (still the latest when pushed; en-15, en-14 and
en-13 are on their own branches, not merged - each adds its file after `gm_en_16` in the build
lists, as this one does: one-line merges). One new file, `runtime/gm_en_12.c` (382 functions,
register-exact, structured).

## Extents

Each unit starts at its profile's build and runs to the next unit's build. The first starts at
EN_LIFT_BURANKO's build 0x80A5B0A0, after en-11's last unit (EN_LARGE_KURIBO); the last ends at
0x80A69C5F, where en-13's EN_MIDDLE_KURIBO begins (0x80A69C60). One group of profiles shares a
unit: EN_MAX_UE_LEFT, _RIGHT, EN_MAX_UE2_LEFT, _RIGHT - four builds in a row (0x50 bytes apart),
identical but for their addresses: 1,320 bytes, dEn_c's constructor, vtable 0x80AFB6B0. One class,
named daEnMaxUe_c here (the transliteration called it "the plain dEn_c class with vtable
0x80AFB6B0").

| unit (linked) | profile (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x80A5B0A0-0x80A5B61F | EN_LIFT_BURANKO (485) | daEnLiftBuranko_c (0x80AF8EB8) | 1,472 | - | 8 |
| 0x80A5B620-0x80A5C70F | EN_LIFT_HAMMERBROS (114) | daEnLiftHammerBros_c (0x80AF9178) | 2,136 | JumpSt, Jump, JumpEd (virtual PTMFs, below) | 34 |
| 0x80A5C710-0x80A5CF3F | EN_LIFT_REMOCON_TRPLN (466) | daEnLiftRemoconTrpln_c (0x80AF9660) | 1,352 | - | 9 |
| 0x80A5CF40-0x80A5E19F | EN_LIFT_ROTATION_HALF (481) | daEnLiftRotHalf_c (0x80AF9768) | 1,672 | CreateWait, Move | 53 |
| 0x80A5E1A0-0x80A5F1CF | LIFT_ZEN_TOGE (444) | daEnLiftZenToge_c (0x80AF9FE8) | 1,712 | Still, MoveNormal | 42 |
| 0x80A5F1D0-0x80A5FCDF | EN_LINE_BIRIKYU (142) | daEnLineBirikyu_c (0x80AFA458) | 2,088 | Appear | 13 |
| 0x80A5FCE0-0x80A5FDFF | EN_MADOPU (371) | daEnMadopu_c (0x80AFA788) | 1,320 | - | 7 |
| 0x80A5FE00-0x80A6042F | EN_MAME_KURIBO (53) | daEnMameKuribo_c (0x80AFAA18) | 2,144 | - | 10 |
| 0x80A60430-0x80A6333F | EN_MANHOLE_CHOROPU (349) | daEnManholeChoropu_c (0x80AFADD8) | 1,808 | Hide, AppearLittle, Search, AppearFull, Attack, Disappear, DieFumi, DieFall, EatIn, Ice (the last four virtual too) | 64 |
| 0x80A63340-0x80A63C9F | EN_MARUTA (501) | daEnMaruta_c (0x80AFB400) | 1,512 | - | 15 |
| 0x80A63CA0-0x80A6414F | EN_MAX_UE_LEFT / _RIGHT / EN_MAX_UE2_LEFT / _RIGHT (236-239) | daEnMaxUe_c (0x80AFB6B0) | 1,320 | - | 8 |
| 0x80A64150-0x80A674AF | EN_MECHA_KOOPA (135) | daEnMechaKoopa_c (0x80AFBA08) | 1,536 | Walk, Turn, Sleep, Slide, Kick, Recover, DieFall; Carry (virtual) | 60 |
| 0x80A674B0-0x80A69C5F | EN_MET (56) | daEnMet_c (0x80AFBF88; a daEnShell_c) | 2,176 | Walk, Upmet_Walk, Turn, Upmet_Turn; Slide, Wakeup, WakeupTurn, WakeupReverse (virtual) | 59 |

- 382 functions = every recompiled function in 0x80A5B0A0-0x80A69C5F except the StateID template
  copies there (`gm_state_ids.c`, shared). The row's "~382".
- Profiles: d_profileNP's table (index = id), names from dProf_getName's table (0x80320840).
  Class names from the StateID strings the static inits register; the stateless ones made from
  their profiles. NSMBW-Decomp has no source for these units.
- EN_LIFT_HAMMERBROS's states are virtual: its PTMFs (0x80AF94CC) are {0, vtable slot, 0x60}
  (JumpSt 0x2A0 / 0x29C / 0x298, Jump 0x2AC / 0x2A8 / 0x2A4, JumpEd 0x2B8 / 0x2B4 / 0x2B0, per
  state finalize, execute, initialize as elsewhere), so the naming script left the slots vfXXX;
  named by hand from them. The class has no create / execute / draw of its own (its base's).
- daEnMet_c's daEnShell_c slots (vf298 .. vf2C4: the shell's virtual states) stay vfXXX, as
  en-13's Koopa's.
- Courses (sprite data): EN_MAX_UE_LEFT / _RIGHT in 1-5, 2-1, 4-21, 5-4, 5-5, 5-24, 6-2 (area 4),
  7-1 (area 2), 8-2, 9-3; EN_LIFT_REMOCON_TRPLN in 2-6 (area 2) and 9-8; LIFT_ZEN_TOGE in 5-22;
  EN_MARUTA in 5-3; EN_MECHA_KOOPA in 4-38, 6-38, 8-38; EN_MANHOLE_CHOROPU in 6-38; EN_MET in 6-3
  (area 2) and 8-1. No course places EN_LIFT_BURANKO, EN_LIFT_HAMMERBROS, EN_LIFT_ROTATION_HALF,
  EN_LINE_BIRIKYU, EN_MADOPU, EN_MAME_KURIBO or the EN_MAX_UE2 pair (spawned: below).

## Functions moved

- From `runtime/gm_en_enemies.c` (the module's transliteration): 23 functions - seven static
  inits, ten superID getters and the six of daEnMaxUe_c's it had (two builds, create, execute,
  draw, dtor). Their bodies (with their comments) and E() lines deleted (2,301 lines), and their
  23 lines in hle_funcs.txt's d_enemiesNP section. Each body was referenced only by its own E()
  line (grep). The transliteration's comments are kept in the new functions' comments.
- The other 359 were recompiled only.

## Shared-file changes

- `runtime/hle_funcs.txt`: the 23 lines removed from the d_enemiesNP section; a new section at the
  end (382 names, `# track B (stage 6): en-12 ...`).
- `build.py` RUNTIME and `build_linux_clang.sh`: `gm_en_12` after `gm_en_16`, before
  `rt_plat_win` / `rt_plat_linux`.
- `runtime/gm_en_enemies.c`: the 23 functions removed.
- `runtime/gm_prologue.c`: regenerated (`tools/gm_prologues.py`).
- `tools/gm_prologues.py` RANGES: no change (0x809A2000-0x80ACE000 covers the row).

## How it was made

As en-13: the recompiled bodies converted by my script (not committed) and restructured (32 skip
flags in 20 functions, no gotos, none of them inside a loop), named by a second script. Nothing
needed writing by hand this time; the check for en-13's never-cleared skip flag shape finds
nothing here.

## Directed tests (inert without their variables)

- `RT_TEST_EN12="<frame>:<profile>:<param hex>:<dx>:<dy>[:<arc>][;...]"`: creates actors beside
  player 1 (dStageActor_c::create), an archive queued first when given. It runs from
  daEnMaxUe_c's execute wrapper (fn_3_C1300), so in 1-5: `RT_WARP=0,4,0,0` (two EN_MAX_UE actors
  from the start). Used (all created):
  - `4200:238:0:-160:0;4250:239:0:200:0;4300:371:0:-200:0;4350:114:0:96:32:bros;4400:142:0:-96:32:bilikyu;4450:485:0:128:48:lift_buranko;4500:481:0:160:32:test_lift`
  - `4200:135:0:-96:0:mecha_koopa;4250:56:0:128:0:met;4300:238:0:0:0:manhole;4350:349:0:-128:0:choropoo;4400:501:0:160:32:lift_maruta;4450:444:0:-160:64:lift_zen_toge;4500:466:0:200:16:lift_trampoline;4550:142:0:96:32:bilikyu`
    (the EN_MAX_UE2 entry only queues `manhole` for the Monty Mole after it)
  - `4200:53:0:96:0:kuribo`
  - The mini Goomba with `kuriboMini` instead crashes on its first anim bind (a call to 0 from
    0x8016A1C8, its animations not in that archive) - the same in both builds (the A/B over the
    4,787 fields up to it is identical). It takes its models from `kuribo`.
- `RT_GM_SELFTEST=en12` runs from the same hook (scratch 0x2000 bytes: the classes are up to
  0x880). daEnMaxUe_c's execute is left out of the self-test (the hook's wrapper). Leave
  fn_3_C1300 out of an `orig:` list when either is set.

## Verification

Common environment (README), a fresh copy of the user's nand/ per run, the build from
`build_linux_clang.sh`'s compiler and flags.

Strict A/B (a native run vs `RT_GM_VERIFY=orig:<all 382>`; the .hash files over the shorter
length):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (490 s) | 24,400 | 0 |
| s_stock_1-1 (430 s) | 22,327 | 0 |
| d_no_input (300 s) | 19,334 | 0 |
| 1-5 (EN_MAX_UE) | 10,659 | 0 |
| 2-6 area 2 (remote-control trampoline lifts) | 11,335 | 0 |
| 9-8 (the same) | 10,936 | 0 |
| 5-22 (all-spikes lifts) | 11,197 | 0 |
| 6-38 (Monty Moles under manholes, Mecha-Koopas) | 10,356 | 0 |
| 5-3 (rolling logs) | 10,234 | 0 |
| 4-38 (Mecha-Koopas) | 10,190 | 0 |
| 6-3 area 2 (Buzzy Beetles) | 10,091 | 0 |
| 8-1 (the same) | 10,192 | 0 |
| 8-38 (Mecha-Koopas) | 11,124 | 0 |
| 1-5, RT_TEST_EN12 (first spawn list) | 9,947 | 0 |
| 1-5, RT_TEST_EN12 (second spawn list) | 11,005 | 0 |
| 1-5, RT_TEST_EN12 (the mini Goomba, `kuribo`) | 11,238 | 0 |
| 1-5, RT_TEST_EN12 (the mini Goomba, `kuriboMini`: both crash) | 4,787 | 0 |

Reach (`RT_GM_VERIFY=count` over the course runs, the spawn runs and the register runs): 204
functions; with the self-test, 236 of 382. Not reached: the spawned lifts' helper classes
(daEnLiftRotHalf_c's and daEnLiftZenToge_c's c<n> vtables: their destructors and the callbacks the
moving parts call), the Hammer Bro lift's states (the Hammer Bro does not jump alone), the
line Amp's Appear (it needs a line), most of the Monty Mole's states past Hide / AppearLittle /
Search (it did not reach the player), the Mecha-Koopa's Sleep / Slide / Kick / Recover and its
hit callbacks, the Buzzy Beetle's upside-down (Upmet_) states and the shell's virtual states, the
ice and death paths.

Register verify (`RT_GM_VERIFY=<list> RT_GM_VERIFY_REGS=1`; the list is the 382 minus builds,
creates, destructors, static inits, doDeletes, heap / model / effect creation (the dHeapAllocator
helpers at 0x8016A2F0-0x8016A5D0, mEf / dEf createEffect, dIceMng createIce, levelEffect cleanup,
the ActivePhysics and dBg_ctr list functions), every function that reaches one by a direct call,
daEnMaxUe_c's execute (the hook) and the executes whose states reach one (the Monty Mole's, the
Mecha-Koopa's, the Buzzy Beetle's, daEnLiftRotHalf_c's, the line Amp's) - 267):

| run | functions verified | calls | differences |
|---|---|---|---|
| 1-5, the first spawn list | 25 | 61 | 4 |
| 1-5 | 11 | 1,540 | 0 |
| 2-6 area 2 | 10 | 10 | 0 |
| 5-22 | 24 | 34,834 | 2,456 |
| 6-38 | 18 | 980 | 241 |
| 5-3 | 10 | 10 | 0 |
| 4-38 | 18 | 1,742 | 509 |
| 6-3 area 2 | 10 | 10 | 0 |
| 8-1 | 19 | 1,647 | 201 |

56 functions verified, 40,834 calls. The differences are in 9 functions, all second-run
artifacts: CR left by m3d's draw-list entry (lzt_draw, mck_draw, met_draw) and by the anim binds
(mck_f44E0), the states moving the model / animations twice (mck_executeState_Walk and
met_executeState_Walk: memory at + 0x5B8 / 0x5B9 and the poll counts), rndInt (lhb_vf2F4: + 0x6E0
from a second random number), and the state manager's calls (lrh_changeState, lrh_fDCE0: tail
calls into the state machine, run twice). The strict A/B is identical on every course above.

Self-test (`RT_GM_SELFTEST=en12`, 1-5): 65 functions x 300 rounds, 19,500 calls, 0 different.

## CHANGELOG entry (draft)

- **Stage 6: en-12 - thirteen more d_enemiesNP units decompiled (382 functions, 16 profiles).**
  `runtime/gm_en_12.c`: daEnLiftBuranko_c, daEnLiftHammerBros_c, daEnLiftRemoconTrpln_c,
  daEnLiftRotHalf_c, daEnLiftZenToge_c, daEnLineBirikyu_c, daEnMadopu_c, daEnMameKuribo_c,
  daEnManholeChoropu_c, daEnMaruta_c, daEnMaxUe_c (the four EN_MAX_UE profiles), daEnMechaKoopa_c,
  daEnMet_c. 23 functions moved out of gm_en_enemies.c, the rest were recompiled only.
  Register-exact, structured (no gotos). Directed test `RT_TEST_EN12` (spawns from 1-5's
  EN_MAX_UE actors), self-test en12. Verified: strict A/B identical on s_stock_quicksave,
  s_stock_1-1, d_no_input and fourteen course / spawn runs; register verify 56 functions
  (second-run artifacts only); self-test 19,500 calls, 0 different. HANDOFF_en-12.md.

## docs/DECOMP.md row (draft)

| en-12: daEnLiftBuranko_c .. daEnMet_c, 16 profiles (d_enemiesNP 0x80A5B0A0-0x80A69C5F) | gm_en_12.c | 382 | track B, register-exact, structured; strict A/B (stock inputs + 1-5 / 2-6 / 9-8 / 5-22 / 6-38 / 5-3 / 4-38 / 6-3 / 8-1 / 8-38 and spawns), regs, self-test en12; RT_TEST_EN12 |

## Open items

- 146 functions not reached (above); the lift helpers' callbacks and the Hammer Bro lift need
  their course setups (none of the stock courses places them).
- Helpers without a transliteration name are by address (`<unit>_fXXXX`); class-own virtuals past
  dEn_c's are vfXXX, a unit's further vtables `c<n>_vfXX`.
- EN_MADOPU (daEnMadopu_c, 1,320 bytes, no states) deletes itself in its create (a stub left in
  the game); daEnMaxUe_c does its work in its create (execute and draw return 1). What the
  EN_MAX_UE profiles set is not settled here.
- `RT_TEST_EN12` duplicates the other rows' spawn hooks: once one is shared, the spawn part can go.
- The conversion and naming scripts are not committed (as the earlier rows').
