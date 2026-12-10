# HANDOFF: stage 6, wm-actors-02 (d_basesNP 0x808D78D0-0x808DE62F)

Branch `stage6/wm-actors-02`, from main_working d9802fe (still the latest at the push). What is in
it, how it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited
here).

## What the range is

Eight units, one class each, found by the profile list (d_profileNP) and dProf_getName's names:

| unit (linked) | profile | class (named after it) | size | vtable | functions |
|---|---|---|---|---|---|
| 0x808D78D0-0x808D886C | WM_KINOBALLOON (679) | daWmKinoBalloon_c, the Toad balloon | 520 | 0x80983930 | 26 |
| 0x808D8870-0x808D8A4C | WM_KINOKO_1UP (636) | daWmKinoko1up_c, the 1-up Toad house | 660 | 0x80983AA8 | 9 |
| 0x808D8A50-0x808D951C | WM_KINOKO_BASE (634) | daWmKinokoBase_c, the Toad houses' base | 656 | 0x80983BC8 | 17 |
| 0x808D9520-0x808D96EC | WM_KINOKO_RED (635) | daWmKinokoRed_c, the red (item) Toad house | 656 | 0x80983D70 | 9 |
| 0x808D96F0-0x808D98CC | WM_KINOKO_STAR (637) | daWmKinokoStar_c, the star Toad house | 660 | 0x80983E78 | 9 |
| 0x808D98D0-0x808DAA0C | WM_KINOPIO (682) | daWmKinopio_c, Toad | 444 | 0x80983FF8 | 19 |
| 0x808DAA10-0x808DBCBC | WM_KOOPAJR (675) | daWmKoopaJr_c, Bowser Jr. | 864 | 0x80984198 | 20 |
| 0x808DBCC0-0x808DE62C | WM_KOOPASHIP (644) | daWmKoopaShip_c, the airship | 1,220 | 0x80984568 | 38 |

**147 functions, all native in `runtime/gm_da_wm_kinoko.c` (new)**, register-exact. The 1-up,
red and star houses derive from daWmKinokoBase_c (their vtables share its create / execute / draw
/ processCutsceneCommand). Each unit ends with its static init (132 bytes; the airship's 268) and
its 28-byte static destroy. Before the range: WM_KILLERBULLET's unit (wm-actors-01); after it:
WM_MANTA's (0x808DE630, wm-map-sub, done).

No upstream source: the class names are made from the profiles. Named by the vtables (build,
constructor, create, execute, draw, doDelete, the destructor's slot, processCutsceneCommand, the
classes' own virtuals `vfXX`), the state tables (pointers to members in .rodata: the balloon's
three, Toad's one, Bowser Jr.'s two) and the units' static inits / destroys - 64 of 147; the rest
`<prefix>_<module offset>` "(by use)" (prefixes kb, k1, kn, kr, ks, kp, kj, sh).

**How they were written:** converted from the recompiled bodies by a script (the prologues' saves
and the epilogues' restores left to I2_FN / GM_FN + GM_NV_KEEP; the savegpr functions' r11 as
`R(11) = sp + frame`; the calls as BL; GM_LOOP on the back-edges), the branches structured from the
control-flow graph (dominators / post-dominators: if / else, natural loops with break / continue,
the compiler's condition chains as `||` / `&&` with their compares inside, the jump tables as
switch). A second pass dropped the redundant tail returns and the empty branches they left (the
compiled code before and after it is byte-identical). **No gotos.** One fix found by the goal
recipe's A/B: in sh_16e540 (the airship search loop) the script had folded the polled back-edge into
a condition chain and dropped its poll (one field's hash differed as the map reloaded; bisected to
it with `orig:` subsets); written by hand now, and every function's poll sites counted against its
recompiled body (GM_LOOP vs PPC_POLL: all 147 equal).

## Functions moved

37 from gm_bs_bases.c (body, E() line, hle_funcs.txt line), 110 recompiled only (`*`):

kb_build 0x808D78D0, kb_ctor 0x808D7900, kb_dtor 0x808D7980, kb_create 0x808D7A30, kb_execute 0x808D7AC0, kb_draw 0x808D7BC0*, kb_16a440 0x808D7BF0, kb_16a580 0x808D7D30, kb_16a630 0x808D7DE0, kb_16a770 0x808D7F20, kb_state0 0x808D7F30, kb_16a790 0x808D7F40*, kb_state1 0x808D8020*, kb_16a920 0x808D80D0*, kb_state2 0x808D8140*, kb_processCutsceneCommand 0x808D81C0, kb_16ad00 0x808D84B0*, kb_16ad60 0x808D8510, kb_16adc0 0x808D8570*, kb_16ae40 0x808D85F0*, kb_16aec0 0x808D8670*, kb_16af20 0x808D86D0*, kb_16af70 0x808D8720, kb_16af80 0x808D8730*, kb_sinit 0x808D87C0, kb_destroy 0x808D8850*, k1_build 0x808D8870*, k1_ctor 0x808D88A0*, k1_dtor 0x808D88F0*, k1_vf7C 0x808D8950*, k1_vf78 0x808D8960*, k1_vf80 0x808D8970*, k1_vf84 0x808D8990*, k1_sinit 0x808D89A0, k1_destroy 0x808D8A30*, kn_build 0x808D8A50*, kn_ctor 0x808D8A80*, kn_dtor 0x808D8B30*, kn_create 0x808D8BF0*, kn_execute 0x808D8C60*, kn_vf7C 0x808D8D50*, kn_draw 0x808D8D60*, kn_doDelete 0x808D8D90*, kn_16b5f0 0x808D8DA0*, kn_vf80 0x808D9030*, kn_16b890 0x808D9040*, kn_16b940 0x808D90F0*, kn_processCutsceneCommand 0x808D9100*, kn_vf84 0x808D9450*, kn_vf78 0x808D9460*, kn_sinit 0x808D9470, kn_destroy 0x808D9500*, kr_build 0x808D9520*, kr_ctor 0x808D9550*, kr_dtor 0x808D9590*, kr_vf7C 0x808D95F0*, kr_vf78 0x808D9600*, kr_vf80 0x808D9610*, kr_vf84 0x808D9630*, kr_sinit 0x808D9640, kr_destroy 0x808D96D0*, ks_build 0x808D96F0*, ks_ctor 0x808D9720*, ks_dtor 0x808D9770*, ks_vf7C 0x808D97D0*, ks_vf78 0x808D97E0*, ks_vf80 0x808D97F0*, ks_vf84 0x808D9810*, ks_sinit 0x808D9820, ks_destroy 0x808D98B0*, kp_build 0x808D98D0*, kp_ctor 0x808D9900*, kp_dtor 0x808D9940*, kp_create 0x808D99F0*, kp_execute 0x808D9A70*, kp_draw 0x808D9B20*, kp_doDelete 0x808D9B60*, kp_16c3c0 0x808D9B70*, kp_16c460 0x808D9C10*, kp_16c500 0x808D9CB0*, kp_16c590 0x808D9D40*, kp_state0 0x808D9D50*, kp_processCutsceneCommand 0x808D9D60*, kp_16c7e0 0x808D9F90*, kp_16d020 0x808DA7D0*, kp_16d0d0 0x808DA880*, kp_16d160 0x808DA910*, kp_sinit 0x808DA960, kp_destroy 0x808DA9F0*, kj_build 0x808DAA10*, kj_ctor 0x808DAA40*, kj_dtor 0x808DAAC0*, kj_create 0x808DAB70*, kj_execute 0x808DABE0*, kj_draw 0x808DACB0*, kj_doDelete 0x808DAD00*, kj_16d560 0x808DAD10*, kj_16d6d0 0x808DAE80*, kj_16d780 0x808DAF30*, kj_16d790 0x808DAF40*, kj_state0 0x808DAF60*, kj_16d7c0 0x808DAF70*, kj_state1 0x808DAFB0*, kj_processCutsceneCommand 0x808DAFF0*, kj_16d8f0 0x808DB0A0*, kj_16d910 0x808DB0C0*, kj_16e370 0x808DBB20*, kj_sinit 0x808DBC10, kj_destroy 0x808DBCA0*, sh_build 0x808DBCC0, sh_16e540 0x808DBCF0, sh_ctor 0x808DBD50, sh_dtor 0x808DBDF0, sh_create 0x808DBEF0, sh_execute 0x808DC130, sh_draw 0x808DC290*, sh_doDelete 0x808DC2E0, sh_16ebd0 0x808DC380, sh_16ed40 0x808DC4F0, sh_processCutsceneCommand 0x808DC610*, sh_16f850 0x808DD000, sh_16f9e0 0x808DD190*, sh_16fa80 0x808DD230*, sh_16fb40 0x808DD2F0, sh_16fc80 0x808DD430, sh_16fd20 0x808DD4D0*, sh_16fd50 0x808DD500*, sh_16fdd0 0x808DD580*, sh_16fdf0 0x808DD5A0*, sh_16fe60 0x808DD610, sh_16ffd0 0x808DD780*, sh_1700a0 0x808DD850, sh_170180 0x808DD930*, sh_170500 0x808DDCB0*, sh_170560 0x808DDD10*, sh_170590 0x808DDD40*, sh_170710 0x808DDEC0*, sh_170720 0x808DDED0*, sh_170850 0x808DE000*, sh_1708d0 0x808DE080*, sh_170980 0x808DE130*, sh_170a00 0x808DE1B0*, sh_170ac0 0x808DE270, sh_170b30 0x808DE2E0, sh_170c70 0x808DE420*, sh_sinit 0x808DE500, sh_destroy 0x808DE610*

## Shared-file changes

- `runtime/gm_bs_bases.c`: the 37 functions' static bodies and E() lines removed.
- `runtime/hle_funcs.txt`: their names removed from gm_bs_bases.c's section; a new commented
  section at the end, 147 names.
- `runtime/gm_da_wm_player.c` (6 calls) and `runtime/gm_scenes_b.c` (1 call): calls by plain
  symbol to functions now listed (`fn_2_16ADC0_808D8570`, `fn_2_16AE40_808D85F0`,
  `fn_2_16AF80_808D8730` x2, `fn_2_170980_808DE130` x2, `fn_2_170A00_808DE1B0`) changed to their
  `hle_` entries. (gm_scenes_b.c line 3691's comment still names `fn_2_170A00_808DE1B0`; left.)
- `build.py` / `build_linux_clang.sh`: `gm_da_wm_kinoko` added (before rt_plat_win / rt_plat_linux).
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py (7,638 -> 7,709 entries; RANGES
  already covered d_basesNP).
- A local build note: an object left from the removed gm_wmc_worldmap.c in out/objclang made the
  link fail with duplicate symbols; deleting the stale .o fixed it (nothing to commit).

## Directed test: RT_TEST_WMACTOR (in gm_da_wm_kinoko.c, inert without the variable)

`RT_TEST_WMACTOR=<frame>:<profile>:<param hex>[:dx:dz[:arc]][;...]`: once the game has shown
`<frame>` frames, the world-map actor of that profile is created at the first Toad house's
position plus (dx, 0, dz), the house its parent, through dBaseActor_c::construct (0x8006CBA0, as
the castle creates Bowser Jr. / the airship and the map player creates Toad); `<arc>` an Object
archive queued first (QueueArcLoad, as RT_TEST_SPAWN) and waited for. It runs from
daWmKinokoBase_c::execute's hle entry (fn_2_16B4B0): **leave fn_2_16B4B0 out of an `orig:` list**
when using it. Toad (WM_KINOPIO) and Bowser Jr. (WM_KOOPAJR) are made only by cutscenes no input
reaches (Toad on the first clear of course (0, 2); Bowser Jr. by the castle's clear). The recipe
used, s_stock_1-1 on World 1:

    RT_TEST_WMACTOR="2500:675:0:200:0:koopaJr;2900:682:0:0:200;3100:644:2:-200:0:KoopaShip"

(Without its archive Bowser Jr.'s model setup finds no model and the run stops in m3d - the game's
behaviour too. The airship with parameter 2 on World 2's map, without KoopaShip queued, also
stops there; on World 1 with the archive it runs.)

## Verification

The user's orig/ + disc, the common environment, a fresh pristine nand/ per run; the committed
build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 147>` (the directed one: `orig:<146>`, all but
fn_2_16B4B0), with the build after the sh_16e540 fix:

| input | fields compared | different |
|---|---|---|
| s_stock_1-1 (700 s) | 38,800 | 0 |
| s_stock_quicksave (750 s) | 40,888 | 0 |
| d_no_input (300 s) | 19,904 | 0 |
| s_stock_1-1 + RT_TEST_WMACTOR (420 s) | 21,980 | 0 |
| the goal recipe (600 s; player 1 back on the map, then the next course) | 28,876 | 0 |

(Before the fix the goal recipe differed at one field, 7,685, as the map reloaded - see above; the
other four were already identical.)

**Coverage** (`RT_GM_VERIFY=count:<147>`): World 1's map (s_stock_1-1) 61, worlds 2-8
(`RT_TEST_WORLD=n RT_TEST_PROGRESS=n`) 37-60 each; with RT_TEST_WMACTOR and the quicksave **108 of
147 reached** (all of the Toad houses' and the balloon's per-frame code, the airship's, Toad's and
Bowser Jr.'s create / execute / setup). Not reached: the destructors and static destroys (counted
runs end on the map; the A/B runs above leave it), the balloon's later states and draw, Toad's
cutscene commands (2,100-byte kp_16c7e0), Bowser Jr.'s cutscene states (2,656-byte kj_16d910) and
the airship's cutscene helpers - these run only inside the cutscenes (the castle clear, the Toad
rescue) that no input or hook drives.

**Register verify** (`RT_GM_VERIFY=<97> RT_GM_VERIFY_REGS=1`; left out the builds, constructors,
destructors, creates, static inits / destroys and the model / heap setups kb_16a440, kn_16b5f0,
kp_16c3c0, kj_16d560, sh_16fb40):
- s_stock_1-1 (700 s): 41 reached, 50,478 calls; 30 clean, 11 with differences;
- s_stock_1-1 + RT_TEST_WMACTOR (420 s, fn_2_16B4B0 left out; the self-test in the same run): 74
  reached, 69,628 calls; 59 clean, 15 with differences.

All differences are the double run: CR0 / CR1 left by the model draws whose draw entries the first
run registered (the houses', the airship's draws, 0x808D8D60 / 0x808DC2D0); poll counts of the
functions that search the actor list, bind / play animations, or calc Toad's player model
(sh_1700a0, sh_16ebd0, kp_16c460, kp_execute, kp_16c500); the airship's execute's byte
at + 0x408 / + 0x409 and the balloon's execute's at + 0x1E4 / + 0x1E5 (state the first run's
animation / model calc already advanced); the airship's position byte (+ 0xAD) from its curve
helper sh_16ffd0 and its cutscene command (the path the first run advanced); poll counts of the
airship's per-frame model step sh_16ed40 (193 / 437 one call, 361 / 196 another: either run can be
the longer - the animation state the other left); r3 of sh_170ac0 /
sh_170a00 / sh_processCutsceneCommand (the sound handle dWmSeManager_c::playSound returns - the
first run took one). The strict A/B is identical on every input.

**Self-test** (`RT_GM_SELFTEST=wmkinoko RT_GM_VERIFY_REGS=1`, once from the Toad houses'
execute): 31 functions x 300 rounds over a scratch object (the flag / pointer clears, Bowser Jr.'s
position reset and table pick, the airship's timers and parameter float, the balloon's second
state, the classes' small virtuals and doDeletes): 9,300 test calls; with the game's own calls of
the same 31 functions in that run **17,541 verified calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the world map's Toad houses, Toad, Bowser Jr. and the airship (wm-actors-02)
**The world map's Toad houses, the Toad balloon, Toad, Bowser Jr. and the airship are the game's
own code** (147 functions of d_basesNP 0x808D78D0-0x808DE62F, gm_da_wm_kinoko.c): the profiles
WM_KINOBALLOON, WM_KINOKO_1UP / _BASE / _RED / _STAR, WM_KINOPIO, WM_KOOPAJR and WM_KOOPASHIP.
Register-exact and structured (no gotos); 37 functions moved out of gm_bs_bases.c. New directed
test `RT_TEST_WMACTOR` (creates a world-map actor on the map, its archive loaded first).

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 147>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, RT_TEST_WMACTOR and the goal recipe identical (38,800
/ 40,888 / 19,904 / 21,980 / 28,876 fields); register verify over 74 entries (the double
run's draw-entry / animation / sound-handle differences only); self-test wmkinoko 31 functions, 17,541
calls, 0 different.

**Open:** the cutscene code (Toad's and Bowser Jr.'s cutscene commands, the airship's) is reached
by no input.

## docs/DECOMP.md table row (draft)

| the world map's Toad houses (1-up, red, star, base), Toad balloon, Toad, Bowser Jr., airship | gm_da_wm_kinoko.c | 147 | d_basesNP 0x808D78D0-0x808DE62F | stage 6: strict A/B identical (1-1, quicksave, no input, RT_TEST_WMACTOR, goal); register verify; self-test wmkinoko; structured |

## Open items

1. The cutscene code: Toad's (kp_processCutsceneCommand, kp_16c7e0 ..), Bowser Jr.'s
   (kj_processCutsceneCommand, kj_16d910, kj_16e370, state1) and the airship's
   (sh_170590 .. sh_170c70) run only in the castle-clear / Toad-rescue cutscenes - a hook that
   starts dCsSeqMng_c's cutscene (or a save just before a castle) would reach them.
2. Names: 83 functions `<prefix>_<module offset>` "(by use)".
3. ab_inputs/README.md could list RT_TEST_WMACTOR (docs, left to the coordinator).
