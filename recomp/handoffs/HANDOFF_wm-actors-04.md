# HANDOFF: stage 6, wm-actors-04 (d_basesNP 0x808FCB60-0x8091579F)

Branch `stage6/wm-actors-04`, from main_working 8608447 (still the latest at the push). What is
in it, how it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited
here). Independent of `stage6/wm-actors-03` (not merged yet): both edit the same shared lines
(gm_bs_bases.c, the end of hle_funcs.txt, build.py / build_linux_clang.sh's lists, a call or two
in gm_da_wm_kinoko.c / gm_da_wm_actors_a.c), so the second merge takes both sides.

## What the range is

Seventeen units, one class each, found by the profile list (d_profileNP) and dProf_getName's
names; the row ends before MD_CAMERA's unit (0x809157A0, the leftovers row):

| unit (linked) | profile | class (named after it) | size | vtable | functions here |
|---|---|---|---|---|---|
| 0x808FCB60-0x808FDACC | WM_IBARA (624) | daWmIbara_c, the thorns (World 5) | 708 | 0x80988288 | 18 |
| 0x808FDAD0-0x808FE84C | WM_JUGEM (659) | daWmJugem_c, Lakitu | 2,052 | 0x80988440 | 27 |
| 0x808FE850-0x808FF4BC | WM_KOOPA_CASTLE (670) | daWmKoopaCastle_c, Bowser's castle | 648 | 0x80988600 | 17 |
| 0x808FF4C0-0x8090068C | WM_KURIBO (655) | daWmKuribo_c, the Goomba | 1,984 | 0x80988800 | 31 |
| 0x80900690-0x809013BC | WM_PAKKUN (657) | daWmPakkun_c, the Piranha Plant | 2,160 | 0x809889E0 | 31 |
| 0x809013C0-0x8090279C | WM_PAKKUNHEAD (672) | daWmPakkunHead_c, the Piranha Plant's head | 852 | 0x80988C68 | 24 |
| 0x809027A0-0x8090D22C | WM_PLAYER (660) | daWmPlayer_c, the players on the map (the rest of gm_da_wm_player.c) | 780 | 0x80989408 | 7 (+154 in gm_da_wm_player.c) |
| 0x8090D230-0x8090EA0C | WM_PUKU (656) | daWmPuku_c, the Cheep Cheep | 1,948 | 0x80989660 | 35 |
| 0x8090EA10-0x8090F38C | WM_SURRENDER (669) | daWmSurrender_c, the white flag | 608 | 0x80989808 | 15 |
| 0x8090F390-0x80910F0C | YOGAN_INTERMITTENT (322) | daYoganIntermittent_c, the intermittent lava | 2,704 | 0x80989960 | 35 (+5 in gm_nw4r_g3d.c) |
| 0x80910F10-0x809125EC | AC_YOSHI_EGG (330) | daYoshiEgg_c, Yoshi's egg | 1,552 | 0x80989DD0 | 37 (+5 in gm_nw4r_g3d.c) |
| 0x809125F0-0x80912C6C | YOSHI_FIRE (19) | daYoshiFire_c, Yoshi's fire | 1,280 | 0x8098A29C | 10 |
| 0x80912C70-0x809139EC | AC_ENDING_MAIN (38) | daEndingMain_c, the ending | 1,048 | 0x8098A4D0 | 28 (+5 in gm_nw4r_g3d.c) |
| 0x809139F0-0x80913BFC | ZOOM_PIPE (578) | daZoomPipe_c, the zoom pipe | 1,504 | 0x8098A764 | 3 |
| 0x80913C00-0x80913E5C | ZOOM_PIPE_DOWN (579) | daZoomPipeDown_c, the zoom pipe down | 1,504 | 0x8098A844 | 5 |
| 0x80913E60-0x8091468C | CAMERA (18) | dCamera_c, the stage camera (the profile CAMERA) | 900 | 0x8098A930 | 11 |
| 0x80914690-0x8091579C | WM_CS_SEQ_MNG (621) | daWmCsSeqMng_c, the world map's cutscene sequence manager | 468 | 0x8098A9F0 | 34 |

**368 functions, all native in `runtime/gm_da_wm_actors_c.c` (new)**, register-exact. WM_PLAYER's
other 154 functions were already native in gm_da_wm_player.c (this row takes the rest: the build,
four helpers, the static init / destroy); 15 nw4r g3d template instances inside the units stay in
gm_nw4r_g3d.c. daYoganIntermittent_c, daYoshiEgg_c and daEndingMain_c are the game's own names
(their StateID strings); the others are made from the profiles (no upstream source).

Named by the vtables (build, constructor, create, execute, draw, doDelete, the destructor's slot,
processCutsceneCommand, the classes' own virtuals `vfXX`), the state tables and the units' static
inits / destroys - 212 of 368; the rest `<prefix>_<module offset>` "(by use)" (prefixes ib, ju,
kc, ku, pk, ph, pl, pu, su, yi, ye, yf, em, zp, zd, ca, cq). One function has a decomp symbol:
`FUN_80915600__11dCsSeqMng_cFv` (0x80915610), here `cq_isCutPlaying` (GetCutName() != -1).

**How they were written:** the wm-actors-01..03 pipeline (converted from the recompiled bodies,
the branches structured from the control-flow graph, then the tidy passes: redundant tail returns
and empty branches, the converter's duplicated joins merged - 3 -, De Morgan on the negated chains
- 73 conditions). **No gotos.** Every function's poll sites counted against its recompiled body
(GM_LOOP vs PPC_POLL: all 368 equal). A converter fix: a function whose recompiled header is a
named symbol (`void FUN_..._80915610(...)`) was read as empty - the reader now takes any
recompiled function header; that one function written by hand.

## Functions moved

102 from gm_bs_bases.c (body, E() line, hle_funcs.txt line), 266 recompiled only (`*`):

ib_build 0x808FCB60*, ib_ctor 0x808FCB90*, ib_dtor 0x808FCC40*, ib_create 0x808FCD00*, ib_execute 0x808FCDD0*, ib_draw 0x808FCED0*, ib_doDelete 0x808FCF00*, ib_18f760 0x808FCF10*, ib_18f9b0 0x808FD160*, ib_processCutsceneCommand 0x808FD210*, ib_18fb60 0x808FD310*, ib_18fe10 0x808FD5C0*, ib_18ff90 0x808FD740*, ib_190040 0x808FD7F0*, ib_1900c0 0x808FD870*, ib_190160 0x808FD910*, ib_sinit 0x808FDA20, ib_destroy 0x808FDAB0*, ju_build 0x808FDAD0*, ju_ctor 0x808FDB00*, ju_dtor 0x808FDBC0*, ju_create 0x808FDCD0*, ju_draw 0x808FDDE0*, ju_doDelete 0x808FDE40*, ju_190720 0x808FDED0*, ju_vfC8 0x808FE090*, ju_190ac0 0x808FE270*, ju_vf7C 0x808FE2C0*, ju_vf80 0x808FE2D0*, ju_processCutsceneCommand 0x808FE2E0*, ju_vf78 0x808FE330*, ju_vf84 0x808FE340*, ju_vf88 0x808FE380*, ju_vf8C 0x808FE5E0*, ju_vf90 0x808FE640*, ju_vfA0 0x808FE650*, ju_vfA4 0x808FE680*, ju_vfB0 0x808FE6E0*, ju_vfB4 0x808FE6F0*, ju_vfB8 0x808FE700*, ju_vfF0 0x808FE710*, ju_vfE8 0x808FE780*, ju_vfE0 0x808FE790*, ju_sinit 0x808FE7A0, ju_destroy 0x808FE830*, kc_build 0x808FE850, kc_ctor 0x808FE880, kc_dtor 0x808FE910, kc_create 0x808FE9C0, kc_execute 0x808FEA30, kc_draw 0x808FEB20*, kc_doDelete 0x808FEB50, kc_1913b0 0x808FEB60, kc_1914f0 0x808FECA0, kc_1915a0 0x808FED50, kc_191790 0x808FEF40, kc_state0 0x808FEF50, kc_processCutsceneCommand 0x808FEF60, kc_191b40 0x808FF2F0*, kc_191bc0 0x808FF370, kc_sinit 0x808FF3B0, kc_destroy 0x808FF4A0*, ku_build 0x808FF4C0*, ku_ctor 0x808FF4F0*, ku_dtor 0x808FF5B0*, ku_create 0x808FF650*, ku_draw 0x808FF6E0*, ku_doDelete 0x808FF730*, ku_191ff0 0x808FF7A0*, ku_vfC8 0x808FF950*, ku_192200 0x808FF9B0*, ku_vf7C 0x808FFA80*, ku_vf80 0x808FFAF0*, ku_processCutsceneCommand 0x808FFB50*, ku_vf78 0x808FFBA0*, ku_vf84 0x808FFBB0*, ku_vf88 0x808FFC00*, ku_vf8C 0x808FFE80*, ku_vf90 0x808FFF00*, ku_vfCC 0x808FFF10*, ku_vfA0 0x808FFF20*, ku_vfA4 0x808FFFA0*, ku_vfB0 0x80900070*, ku_vfB4 0x80900080*, ku_vfB8 0x80900090*, ku_1928f0 0x809000A0*, ku_192900 0x809000B0*, ku_192dc0 0x80900570*, ku_vfF0 0x80900580*, ku_vfE8 0x809005C0*, ku_vfE0 0x809005D0*, ku_sinit 0x809005E0, ku_destroy 0x80900670*, pk_build 0x80900690*, pk_ctor 0x809006C0*, pk_192fb0 0x80900760*, pk_dtor 0x809007A0*, pk_create 0x80900830*, pk_draw 0x809008C0*, pk_doDelete 0x80900910*, pk_1931d0 0x80900980*, pk_vfC8 0x80900AE0*, pk_193350 0x80900B00*, pk_vf7C 0x80900BA0*, pk_vf80 0x80900C00*, pk_processCutsceneCommand 0x80900C60*, pk_vf78 0x80900CB0*, pk_vf84 0x80900CC0*, pk_vf88 0x80900D00*, pk_vf8C 0x80900F60*, pk_vf90 0x80901020*, pk_vfB0 0x80901030*, pk_vfB4 0x80901040*, pk_vfB8 0x80901050*, pk_1938b0 0x80901060*, pk_vfA0 0x80901070*, pk_vfA4 0x809010F0*, pk_193a00 0x809011B0*, pk_193aa0 0x80901250*, pk_vfF0 0x809012B0*, pk_vfE8 0x809012F0*, pk_vfE0 0x80901300*, pk_sinit 0x80901310, pk_destroy 0x809013A0*, ph_build 0x809013C0*, ph_ctor 0x809013F0*, ph_193d30 0x809014E0*, ph_dtor 0x80901520*, ph_create 0x80901630*, ph_execute 0x80901720*, ph_draw 0x809017E0*, ph_doDelete 0x80901810*, ph_194070 0x80901820*, ph_1942e0 0x80901A90*, ph_194360 0x80901B10*, ph_194420 0x80901BD0*, ph_194470 0x80901C20*, ph_state0 0x80901C30*, ph_processCutsceneCommand 0x80901C40*, ph_194510 0x80901CC0*, ph_1945b0 0x80901D60*, ph_194780 0x80901F30*, ph_194860 0x80902010*, ph_194ad0 0x80902280*, ph_194ae0 0x80902290*, ph_194df0 0x809025A0*, ph_sinit 0x80902670, ph_destroy 0x80902780*, pl_build 0x809027A0, pl_19f670 0x8090CE20*, pl_19f7e0 0x8090CF90*, pl_19f7f0 0x8090CFA0*, pl_19f8f0 0x8090D0A0*, pl_sinit 0x8090D180, pl_destroy 0x8090D210*, pu_build 0x8090D230*, pu_ctor 0x8090D260*, pu_dtor 0x8090D2E0*, pu_create 0x8090D370*, pu_draw 0x8090D3F0*, pu_doDelete 0x8090D440*, pu_19fd00 0x8090D4B0*, pu_vfC8 0x8090D5E0*, pu_19ff70 0x8090D720*, pu_vf7C 0x8090D950*, pu_vf80 0x8090DB00*, pu_processCutsceneCommand 0x8090DD40*, pu_vfAC 0x8090DDF0*, pu_vf78 0x8090DE20*, pu_vf84 0x8090DE30*, pu_vf88 0x8090DE70*, pu_vf8C 0x8090E0F0*, pu_vf90 0x8090E150*, pu_vf98 0x8090E160*, pu_vf9C 0x8090E170*, pu_1a0ab0 0x8090E260*, pu_1a0c10 0x8090E3C0*, pu_vfA0 0x8090E410*, pu_vfA4 0x8090E4B0*, pu_vfB0 0x8090E620*, pu_vfB4 0x8090E680*, pu_vfB8 0x8090E690*, pu_vfDC 0x8090E6A0*, pu_vfE4 0x8090E730*, pu_vfF0 0x8090E740*, pu_vfBC 0x8090E780*, pu_vfE8 0x8090E7E0*, pu_vfE0 0x8090E7F0*, pu_sinit 0x8090E800, pu_destroy 0x8090E9F0*, su_build 0x8090EA10*, su_ctor 0x8090EA40*, su_dtor 0x8090EAC0*, su_create 0x8090EB70*, su_execute 0x8090EBE0*, su_draw 0x8090EC60*, su_doDelete 0x8090EC90*, su_1a14f0 0x8090ECA0*, su_1a16d0 0x8090EE80*, su_1a1780 0x8090EF30*, su_processCutsceneCommand 0x8090EFC0*, su_1a1970 0x8090F120*, su_1a1a10 0x8090F1C0*, su_sinit 0x8090F2E0, su_destroy 0x8090F370*, yi_build 0x8090F390, yi_create 0x8090F520, yi_1a1ea0 0x8090F650, yi_execute 0x8090F740, yi_draw 0x8090F890, yi_vf38 0x8090F8C0, yi_doDelete 0x8090F8D0, yi_state0 0x8090F8E0*, yi_1a2200 0x8090F9B0, yi_1a22f0 0x8090FAA0, yi_1a2330 0x8090FAE0, yi_1a23c0 0x8090FB70, yi_1a2410 0x8090FBC0, yi_1a2470 0x8090FC20, yi_1a2480 0x8090FC30, yi_1a2510 0x8090FCC0*, yi_1a2570 0x8090FD20*, yi_1a2580 0x8090FD30*, yi_1a2610 0x8090FDC0, yi_1a26a0 0x8090FE50, yi_1a26b0 0x8090FE60, yi_1a2730 0x8090FEE0, yi_1a2780 0x8090FF30*, yi_1a2790 0x8090FF40, yi_1a2950 0x80910100, yi_1a2990 0x80910140, yi_1a29a0 0x80910150, yi_1a2b30 0x809102E0, yi_1a2b70 0x80910320*, yi_1a2b80 0x80910330, yi_1a2d80 0x80910530*, yi_1a2db0 0x80910560*, yi_1a2dc0 0x80910570*, yi_dtor 0x80910690, yi_1a3070 0x80910820, ye_build 0x80910F10, ye_create 0x80910FD0, ye_execute 0x809111F0, ye_draw 0x80911250, ye_doDelete 0x80911280, ye_1a3ae0 0x80911290, ye_1a3be0 0x80911390*, ye_1a3da0 0x80911550, ye_1a3e40 0x809115F0, ye_1a3e70 0x80911620*, ye_1a3ee0 0x80911690*, ye_1a3f50 0x80911700*, ye_1a4070 0x80911820*, ye_1a40d0 0x80911880*, ye_1a4110 0x809118C0*, ye_1a4160 0x80911910*, ye_1a4180 0x80911930*, ye_1a4190 0x80911940*, ye_1a4210 0x809119C0*, ye_1a4230 0x809119E0*, ye_1a4240 0x809119F0, ye_1a4330 0x80911AE0*, ye_1a4410 0x80911BC0, ye_1a4420 0x80911BD0, ye_1a4430 0x80911BE0*, ye_1a44f0 0x80911CA0*, ye_1a4500 0x80911CB0*, ye_1a4510 0x80911CC0*, ye_1a4550 0x80911D00*, ye_1a4560 0x80911D10*, ye_1a4620 0x80911DD0, ye_1a4670 0x80911E20*, ye_1a4680 0x80911E30, ye_vf150 0x80911F10, ye_vf64 0x80911F20*, ye_dtor 0x80911F30, ye_1a4810 0x80911FC0, yf_build 0x809125F0*, yf_create 0x809126B0*, yf_vf38 0x809127A0*, yf_doDelete 0x809127B0*, yf_execute 0x809127C0*, yf_state0 0x809128C0*, yf_vf8C 0x809129C0*, yf_1a52f0 0x80912AA0*, yf_draw 0x80912B90*, yf_dtor 0x80912BD0*, em_build 0x80912C70*, em_create 0x80912CD0*, em_execute 0x80912DE0*, em_draw 0x80912E40*, em_doDelete 0x80912E50*, em_1a56d0 0x80912E80*, em_1a5708 0x80912EB8*, em_1a5710 0x80912EC0*, em_1a57c0 0x80912F70*, em_1a58e0 0x80913090*, em_1a59c0 0x80913170*, em_1a59f0 0x809131A0*, em_1a5a00 0x809131B0*, em_1a5a80 0x80913230*, em_1a5a90 0x80913240*, em_1a5aa0 0x80913250*, em_1a5b30 0x809132E0*, em_1a5b40 0x809132F0*, em_1a5b50 0x80913300*, em_1a5b74 0x80913324*, em_1a5b80 0x80913330*, em_1a5b90 0x80913340*, em_1a5ba0 0x80913350*, em_1a5c20 0x809133D0*, em_1a5c30 0x809133E0*, em_1a5c40 0x809133F0*, em_dtor 0x80913400*, em_1a5cc0 0x80913470, zp_build 0x809139F0*, zp_create 0x80913AC0*, zp_dtor 0x80913B30*, zd_build 0x80913C00*, zd_create 0x80913CD0*, zd_dtor 0x80913D40*, zd_1a6660 0x80913E10, zd_1a6670 0x80913E20*, ca_build 0x80913E60, ca_ctor 0x80913E90, ca_create 0x80913FD0, ca_doDelete 0x809140D0, ca_execute 0x80914100, ca_draw 0x80914150, ca_1a6a00 0x809141B0, ca_1a6ac0 0x80914270, ca_1a6d70 0x80914520, ca_dtor 0x809145E0, ca_1a6e90 0x80914640, cq_build 0x80914690, cq_ctor 0x809146C0, cq_dtor 0x80914710, cq_create 0x80914790, cq_doDelete 0x80914800, cq_1a70a0 0x80914850, cq_execute 0x80914860, cq_draw 0x809148A0, cq_1a7100 0x809148B0, cq_1a7430 0x80914BE0, cq_state0 0x80914BF0, cq_1a7740 0x80914EF0, cq_state1 0x80914F10, cq_1a7794 0x80914F44*, cq_1a77a0 0x80914F50, cq_state2 0x80914F60, cq_1a78f0 0x809150A0*, cq_state3 0x809150B0*, cq_state4 0x80915110*, cq_state5 0x80915120*, cq_1a7b20 0x809152D0*, cq_1a7bd0 0x80915380, cq_state6 0x809153C0, cq_1a7c50 0x80915400, cq_1a7cd0 0x80915480, cq_1a7d40 0x809154F0, cq_1a7d90 0x80915540, cq_1a7df0 0x809155A0, cq_isCutPlaying 0x80915610*, cq_1a7e90 0x80915640*, cq_1a7ef0 0x809156A0, cq_1a7f80 0x80915730*, cq_1a7fa0 0x80915750, cq_1a7fb0 0x80915760*

## Shared-file changes

- `runtime/gm_bs_bases.c`: the 102 functions' static bodies and E() lines removed.
- `runtime/hle_funcs.txt`: their names removed from gm_bs_bases.c's section; a new commented
  section at the end, 368 names.
- Calls by plain symbol to functions now listed changed to their `hle_` entries:
  `gm_da_wm_player.c` (9 + 2), `gm_da_wm_kinoko.c` (2 + 4), `gm_da_wm_actors_a.c` (9),
  `gm_da_wm_objects.c` (3) - the `+` counts are `FUN_80915600__11dCsSeqMng_cFv_80915610` ->
  `hle_FUN_80915600__11dCsSeqMng_cFv`.
- `build.py` / `build_linux_clang.sh`: `gm_da_wm_actors_c` added (before rt_plat_win / rt_plat_linux).
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py (8,874 entries).
- A local build note: an object left from another branch's file (gm_da_wm_actors_b.o) in
  out/objclang made the link fail with duplicate symbols; deleting the stale .o fixed it.

## Directed test (RT_TEST_SPAWN, obj-01's hook)

The stage actors are created in the goal recipe's course (1-1 after the map, frame 6,229 on):

    RT_TEST_SPAWN=6500:330:0:48:0:I_yoshi_egg;6700:578:0:-64:0;6900:579:0:96:0;7100:19:0:32:16;7300:322:0:-96:0:firepillar

(Yoshi's egg, the two zoom pipes, Yoshi's fire, the intermittent lava; the lava's archive is
Object/firepillar). Note: s_stock_1-1 itself stays on the map (it never starts 1-1 in this
build); the goal recipe enters the course.

## Verification

The user's orig/ + disc, the common environment, a fresh pristine nand/ per run; the committed
build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 368>`:

| input | fields compared | different |
|---|---|---|
| s_stock_1-1 (700 s) | 54,978 | 0 |
| s_stock_quicksave (750 s planned; cut short by an environment restart, past the input's end) | 38,859 | 0 |
| d_no_input (300 s) | 19,753 | 0 |
| the goal recipe (600 s) | 26,697 | 0 |
| the goal recipe + RT_TEST_SPAWN (420 s) | 19,753 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=5 RT_TEST_PROGRESS=5` (300 s) | 16,209 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=8 RT_TEST_PROGRESS=8` (300 s) | 15,361 | 0 |

**Coverage** (`RT_GM_VERIFY=count:<368>`): Worlds 1-8 (200 s each) 61 / 49 / 49 / 62 / 75 / 49 /
75 / 60, s_stock_1-1 61, the goal recipe 70, RT_TEST_SPAWN 114; **190 of 368 together**, 242
with the self-test. Not reached: the ending (daEndingMain_c: only the staff roll), the white flag
(WM_SURRENDER: its archive is WorldMap/cobSurrender - wm-actors-03's RT_TEST_WMACTOR
`<dir>/<name>` form can create it once merged), most destructors / static destroys, the cutscene
code (the map enemies' cutscene virtuals, the cutscene manager's later states).

**Register verify** (`RT_GM_VERIFY_REGS=1`, 272 functions: left out the builds, constructors,
destructors, creates, static inits / destroys and the model / animation / archive setups):
- the goal recipe (600 s, the self-test in the same run): 102 reached, 707,257 calls; 98 clean;
- the goal recipe + RT_TEST_SPAWN (420 s): 29 reached, 443,381 calls; 25 clean;
- World 5 (300 s): 39 reached, 976,503 calls; 31 clean;
- World 7 (300 s): 39 reached, 4,084,641 calls; 31 clean.

All differences are the double run (the PowerPC version runs first; the native one sees what it
left): poll counts of the map enemies' walk steps (the vfC8 virtuals of the Goomba / Piranha Plant
/ Lakitu, ku_192200), the Piranha Plant head's animation frame (ph_1942e0's f1, one more each
run) and its neighbours, the draws' CR (the draw entries the first run registered: the thorns,
the Piranha Plant, its head), the cutscene manager's queue (cq_state6's r3 from its two helpers,
cq_1a7100's polls, once per run), and Lakitu's byte at + 0x734 (its animation).

**Self-test** (`RT_GM_SELFTEST=wmactorsc RT_GM_VERIFY_REGS=1`, once from the cutscene manager's
execute): 80 functions x 300 rounds over a scratch object (the small virtuals and their constants,
the flag / state setters, the empty states, the doDeletes, the intermittent lava's timer and
parameter set-ups and float steps, Yoshi's egg's scale, the ending's timers, the cutscene
manager's flags and its "any cut queued?" check); with the game's own calls of the same functions
**72,532 verified calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the world map's enemies and the stage actors after them (wm-actors-04)
**Seventeen classes are the game's own code** (368 functions of d_basesNP 0x808FCB60-0x8091579F,
gm_da_wm_actors_c.c): the world map's WM_IBARA, WM_JUGEM, WM_KOOPA_CASTLE, WM_KURIBO, WM_PAKKUN,
WM_PAKKUNHEAD, WM_PUKU, WM_SURRENDER and WM_CS_SEQ_MNG, WM_PLAYER's remaining functions, and the
stage's YOGAN_INTERMITTENT, AC_YOSHI_EGG, YOSHI_FIRE, AC_ENDING_MAIN, ZOOM_PIPE / _DOWN and CAMERA.
Register-exact and structured (no gotos); 102 functions moved out of gm_bs_bases.c. With
wm-actors-01..04 every world-map actor unit of d_basesNP is native.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 368>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, the goal recipe, RT_TEST_SPAWN and Worlds 5 / 8
identical (54,978 / 38,859 / 19,753 / 26,697 / 19,753 / 16,209 / 15,361 fields); register verify
over 6.2 million calls (the double run's animation / draw-entry / cutscene-queue differences
only); self-test wmactorsc 80 functions, 72,532 calls, 0 different.

**Open:** the ending and the white flag are not reached by an input; the cutscene code.

## docs/DECOMP.md table row (draft)

| the world map's enemies, Bowser's castle, the thorns, the cutscene manager, and the stage's intermittent lava, Yoshi's egg / fire, ending, zoom pipes, camera (WM_IBARA .. WM_CS_SEQ_MNG) | gm_da_wm_actors_c.c | 368 | d_basesNP 0x808FCB60-0x8091579F | stage 6: strict A/B identical (1-1, quicksave, no input, goal, RT_TEST_SPAWN, Worlds 5 / 8); register verify; self-test wmactorsc; structured |

## Open items

1. daEndingMain_c (the staff roll) and WM_SURRENDER: no input reaches them (WM_SURRENDER: with
   wm-actors-03 merged, `RT_TEST_WMACTOR=<f>:669:0:0:0:WorldMap/cobSurrender`).
2. The cutscene code (the map enemies' / Bowser's castle's cutscene commands, the cutscene
   manager's later states).
3. tools/ab_inputs/README.md: s_stock_1-1 stays on the map in this build (it does not start 1-1);
   the goal recipe enters the course - worth a line (docs, left to the coordinator).
4. Names: 156 functions `<prefix>_<module offset>` "(by use)".
