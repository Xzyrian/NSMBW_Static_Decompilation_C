# HANDOFF: stage 6, wm-actors-03 (d_basesNP 0x808EF8E0-0x808FCB5F)

Branch `stage6/wm-actors-03`, from main_working 8608447 (still the latest at the push). What is
in it, how it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited
here).

## What the range is

Nineteen units, one class each, found by the profile list (d_profileNP) and dProf_getName's names:

| unit (linked) | profile | class (named after it) | size | vtable | functions |
|---|---|---|---|---|---|
| 0x808EF8E0-0x808F017C | WM_SWITCH (632) | daWmSwitch_c, the switch | 536 | 0x80985CF0 | 12 |
| 0x808F0180-0x808F174C | WM_TERESA (688) | daWmTeresa_c, the Boo | 1,108 | 0x80985F98 | 30 |
| 0x808F1750-0x808F1F1C | WM_TOGEZO (686) | daWmTogezo_c, the Spiny | 552 | 0x809860B0 | 17 |
| 0x808F1F20-0x808F2E8C | WM_TORIDE (640) | daWmToride_c, the fortress | 728 | 0x809861E8 | 18 |
| 0x808F2E90-0x808F32EC | WM_TOWER (627) | daWmTower_c, the tower | 432 | 0x80986370 | 11 |
| 0x808F32F0-0x808F3B9C | WM_TREASURESHIP (663) | daWmTreasureShip_c, the treasure ship | 460 | 0x80986448 | 18 |
| 0x808F3BA0-0x808F4FEC | WM_YOGANPILLAR (681) | daWmYoganPillar_c, the lava pillar | 1,304 | 0x80986560 | 39 |
| 0x808F4FF0-0x808F79DC | WM_BOSS_BASE (645) | daWmBossBase_c, the Koopalings' base | 1,088 | 0x80986984 | 54 |
| 0x808F79E0-0x808F7BFC | WM_BOSS_IGGY (649) | daWmBossIggy_c, Iggy | 1,092 | 0x80986B64 | 8 |
| 0x808F7C00-0x808F8BEC | WM_BOSS_KAMECK (653) | daWmBossKameck_c, Kamek | 1,640 | 0x80986DE0 | 25 |
| 0x808F8BF0-0x808F8E0C | WM_BOSS_LARRY (646) | daWmBossLarry_c, Larry | 1,092 | 0x80986F74 | 8 |
| 0x808F8E10-0x808F902C | WM_BOSS_LEMMY (650) | daWmBossLemmy_c, Lemmy | 1,092 | 0x809870F4 | 8 |
| 0x808F9030-0x808F924C | WM_BOSS_LUDWIG (652) | daWmBossLudwig_c, Ludwig | 1,092 | 0x80987274 | 8 |
| 0x808F9250-0x808F946C | WM_BOSS_MORTON (651) | daWmBossMorton_c, Morton | 1,092 | 0x809873EC | 8 |
| 0x808F9470-0x808F969C | WM_BOSS_ROY (647) | daWmBossRoy_c, Roy | 1,092 | 0x80987560 | 9 |
| 0x808F96A0-0x808F98BC | WM_BOSS_WENDY (648) | daWmBossWendy_c, Wendy | 1,092 | 0x809876DC | 8 |
| 0x808F98C0-0x808FA8EC | WM_BROS (658) | daWmBros_c, the Hammer Bro. | 1,972 | 0x80987930 | 37 |
| 0x808FA8F0-0x808FAF4C | WM_CS_W3_PALM (668) | daWmCsW3Palm_c, World 3's cutscene palm tree | 504 | 0x80987AA8 | 12 |
| 0x808FAF50-0x808FCB5C | WM_DIRECTOR (664) | daWmDirector_c, the map director | 468 | 0x80987EC8 | 34 |

**364 functions, all native in `runtime/gm_da_wm_actors_b.c` (new)**, register-exact. Five more
functions inside the lava pillar's unit (0x808F4C30 .. 0x808F4F60: fn_2_187480 / 1874B0 / 1874E0
/ 187750 / 1877B0, nw4r g3d template instances) were already native in gm_nw4r_g3d.c and stay
there. The eight Koopalings / Kamek derive from daWmBossBase_c (their builds construct the base
and set their own vtables); each unit ends with its static init and 28-byte static destroy.

No upstream source: the class names are made from the profiles. Named by the vtables (build,
constructor, create, execute, draw, doDelete, the destructor's slot, finalUpdate,
processCutsceneCommand, the classes' own virtuals `vfXX`), the state tables (pointers to members
in .rodata) and the units' static inits / destroys - 224 of 364; the rest
`<prefix>_<module offset>` "(by use)" (prefixes sw, te, tg, to, tw, ts, yp, bo, ig, km, la, le,
lu, mo, ro, we, br, pa, di).

**How they were written:** the wm-actors-01 / 02 pipeline (converted from the recompiled bodies,
the branches structured from the control-flow graph, then the tidy passes: redundant tail returns
and empty branches, the converter's duplicated joins merged - 4 -, De Morgan on the negated chains
- 86 conditions). Hand-written: the boss base's distance check in bo_188b90 (a tripled 14-line
block merged into one condition), the director's file-list loop in di_18edc0 (falls through to
the shared tail), the Hammer Bro.'s table walk br_18ce80 (its counted loop had lost its poll -
see below). **No gotos.** Every function's poll sites counted against its recompiled body
(GM_LOOP vs PPC_POLL: all 364 equal).

Two fixes found on the way, both caught before the A/B numbers below:
- The converter dropped the poll of a polled back-edge when it folded that edge's condition into
  a chain (br_18ce80; the same cause as wm-actors-02's sh_16e540). Fixed in the converter (a
  polled edge is no longer merged) and the function rewritten.
- My first hand merge of bo_188b90 let the scale step run when +0x3CC != 1: s_stock_1-1's A/B
  diverged at field 5,446 for good; bisected with `orig:` subsets to that one function and fixed.

## Functions moved

71 from gm_bs_bases.c (body, E() line, hle_funcs.txt line), 293 recompiled only (`*`):

sw_build 0x808EF8E0*, sw_ctor 0x808EF910*, sw_dtor 0x808EF9C0*, sw_create 0x808EFA80*, sw_execute 0x808EFB70*, sw_draw 0x808EFD00*, sw_doDelete 0x808EFD30*, sw_182590 0x808EFD40*, sw_1827a0 0x808EFF50*, sw_processCutsceneCommand 0x808F0000*, sw_sinit 0x808F00D0, sw_destroy 0x808F0160*, te_build 0x808F0180*, te_ctor 0x808F01B0*, te_182ae0 0x808F0290*, te_dtor 0x808F02D0*, te_create 0x808F03F0*, te_execute 0x808F04D0*, te_draw 0x808F0560*, te_doDelete 0x808F05E0*, te_182e40 0x808F05F0*, te_183190 0x808F0940*, te_1831e0 0x808F0990*, te_1832e0 0x808F0A90*, te_183400 0x808F0BB0*, te_state0 0x808F0BC0*, te_183420 0x808F0BD0*, te_state1 0x808F0C10*, te_183470 0x808F0C20*, te_state2 0x808F0C40*, te_processCutsceneCommand 0x808F0C60*, te_1835d0 0x808F0D80*, te_1836d0 0x808F0E80*, te_183770 0x808F0F20*, te_1837c0 0x808F0F70*, te_183810 0x808F0FC0*, te_183870 0x808F1020*, te_1838b0 0x808F1060*, te_183bb0 0x808F1360*, te_183bc0 0x808F1370*, te_sinit 0x808F1660, te_destroy 0x808F1730*, tg_build 0x808F1750*, tg_ctor 0x808F1780*, tg_dtor 0x808F1800*, tg_create 0x808F18B0*, tg_execute 0x808F1920*, tg_draw 0x808F19B0*, tg_doDelete 0x808F19E0*, tg_184240 0x808F19F0*, tg_1842f0 0x808F1AA0*, tg_1843b0 0x808F1B60*, tg_184400 0x808F1BB0*, tg_state0 0x808F1BC0*, tg_processCutsceneCommand 0x808F1BD0*, tg_184530 0x808F1CE0*, tg_184620 0x808F1DD0*, tg_sinit 0x808F1E70, tg_destroy 0x808F1F00*, to_build 0x808F1F20, to_ctor 0x808F1F50, to_dtor 0x808F2000, to_create 0x808F20C0, to_execute 0x808F21F0, to_draw 0x808F22C0, to_doDelete 0x808F22F0, to_184b50 0x808F2300, to_184d30 0x808F24E0, to_184de0 0x808F2590, to_185000 0x808F27B0, to_processCutsceneCommand 0x808F27C0, to_185460 0x808F2C10*, to_1854e0 0x808F2C90*, to_185520 0x808F2CD0*, to_1855c0 0x808F2D70, to_sinit 0x808F2DE0, to_destroy 0x808F2E70*, tw_build 0x808F2E90*, tw_ctor 0x808F2EC0*, tw_dtor 0x808F2F20*, tw_create 0x808F2FC0*, tw_execute 0x808F3020*, tw_draw 0x808F30A0*, tw_doDelete 0x808F30D0*, tw_185930 0x808F30E0*, tw_1859e0 0x808F3190*, tw_sinit 0x808F3240, tw_destroy 0x808F32D0*, ts_build 0x808F32F0*, ts_ctor 0x808F3320*, ts_dtor 0x808F3370*, ts_create 0x808F3410*, ts_execute 0x808F3450*, ts_draw 0x808F34E0*, ts_doDelete 0x808F3520*, ts_185d80 0x808F3530*, ts_185e30 0x808F35E0*, ts_processCutsceneCommand 0x808F3690*, ts_186050 0x808F3800*, ts_186060 0x808F3810*, ts_186170 0x808F3920*, ts_186210 0x808F39C0*, ts_186240 0x808F39F0*, ts_186260 0x808F3A10*, ts_sinit 0x808F3AF0, ts_destroy 0x808F3B80*, yp_build 0x808F3BA0, yp_ctor 0x808F3BD0, yp_186580 0x808F3D30*, yp_1865c0 0x808F3D70*, yp_186600 0x808F3DB0*, yp_186660 0x808F3E10*, yp_dtor 0x808F3E80, yp_create 0x808F4010, yp_execute 0x808F4180, yp_186ad0 0x808F4280, yp_186ae0 0x808F4290, yp_finalUpdate 0x808F4340*, yp_draw 0x808F4350, yp_186bd0 0x808F4380, yp_186cf0 0x808F44A0, yp_186d80 0x808F4530, yp_187170 0x808F4920*, yp_187180 0x808F4930, yp_1871b0 0x808F4960, yp_1871ec 0x808F499C*, yp_1871f0 0x808F49A0, yp_187200 0x808F49B0, yp_187210 0x808F49C0, yp_187280 0x808F4A30, yp_processCutsceneCommand 0x808F4AA0, yp_187340 0x808F4AF0, yp_1873a0 0x808F4B50, yp_1873b0 0x808F4B60, yp_1873d0 0x808F4B80, yp_1873f0 0x808F4BA0, yp_187410 0x808F4BC0*, yp_187420 0x808F4BD0*, yp_187430 0x808F4BE0*, yp_187440 0x808F4BF0*, yp_187450 0x808F4C00*, yp_187460 0x808F4C10*, yp_187470 0x808F4C20*, yp_sinit 0x808F4CC0, yp_destroy 0x808F4EE0*, bo_build 0x808F4FF0*, bo_ctor 0x808F5020*, bo_187980 0x808F5130*, bo_dtor 0x808F5170*, bo_create 0x808F5260*, bo_vf94 0x808F54D0*, bo_vf78 0x808F54E0*, bo_vfAC 0x808F54F0*, bo_vf90 0x808F5500*, bo_vf88 0x808F5510*, bo_vfA8 0x808F5520*, bo_execute 0x808F5530*, bo_vfB0 0x808F5650*, bo_draw 0x808F5660*, bo_vf70 0x808F56C0*, bo_doDelete 0x808F56D0*, bo_187f70 0x808F5720*, bo_vf7C 0x808F5960*, bo_1881c0 0x808F5970*, bo_vf74 0x808F5990*, bo_1882c0 0x808F5A70*, bo_state0 0x808F5A90*, bo_1883b0 0x808F5B60*, bo_state1 0x808F5B70*, bo_188410 0x808F5BC0*, bo_state2 0x808F5C10*, bo_vfA0 0x808F5C60*, bo_vfA4 0x808F5CF0*, bo_processCutsceneCommand 0x808F5D70*, bo_vf8C 0x808F6160*, bo_1889c0 0x808F6170*, bo_188a30 0x808F61E0*, bo_188b90 0x808F6340*, bo_188eb0 0x808F6660*, bo_vf84 0x808F6BB0*, bo_189410 0x808F6BC0*, bo_189670 0x808F6E20*, bo_189870 0x808F7020*, bo_189940 0x808F70F0*, bo_189960 0x808F7110*, bo_1899f0 0x808F71A0*, bo_189a60 0x808F7210*, bo_189b40 0x808F72F0*, bo_189c70 0x808F7420*, bo_189d40 0x808F74F0*, bo_189db0 0x808F7560*, bo_vf80 0x808F7710*, bo_vf98 0x808F7720*, bo_vf9C 0x808F77D0*, bo_18a04c 0x808F77FC*, bo_18a050 0x808F7800*, bo_18a150 0x808F7900*, bo_sinit 0x808F7910, bo_destroy 0x808F79C0*, ig_build 0x808F79E0*, ig_18a280 0x808F7A30*, ig_vf94 0x808F7A60*, ig_vf84 0x808F7A80*, ig_vf90 0x808F7A90*, ig_dtor 0x808F7AA0*, ig_sinit 0x808F7B00, ig_destroy 0x808F7BE0*, km_build 0x808F7C00*, km_dtor 0x808F7CC0*, km_18a620 0x808F7DD0*, km_vf94 0x808F7E00*, km_vfA8 0x808F7E20*, km_vf7C 0x808F7F80*, km_vf80 0x808F8200*, km_vf74 0x808F8270*, km_vf78 0x808F8410*, km_vf98 0x808F8510*, km_vf9C 0x808F8520*, km_vfA0 0x808F8580*, km_vfA4 0x808F85A0*, km_vf70 0x808F85B0*, km_processCutsceneCommand 0x808F85E0*, km_18b000 0x808F87B0*, km_18b0b0 0x808F8860*, km_18b210 0x808F89C0*, km_vfB0 0x808F8A70*, km_vfAC 0x808F8AB0*, km_vf8C 0x808F8AC0*, km_vf88 0x808F8AD0*, km_vf90 0x808F8AE0*, km_sinit 0x808F8AF0, km_destroy 0x808F8BD0*, la_build 0x808F8BF0*, la_18b490 0x808F8C40*, la_vf94 0x808F8C70*, la_vf84 0x808F8C90*, la_vf90 0x808F8CA0*, la_dtor 0x808F8CB0*, la_sinit 0x808F8D10, la_destroy 0x808F8DF0*, le_build 0x808F8E10*, le_18b6b0 0x808F8E60*, le_vf94 0x808F8E90*, le_vf84 0x808F8EB0*, le_vf90 0x808F8EC0*, le_dtor 0x808F8ED0*, le_sinit 0x808F8F30, le_destroy 0x808F9010*, lu_build 0x808F9030*, lu_18b8d0 0x808F9080*, lu_vf94 0x808F90B0*, lu_vf84 0x808F90D0*, lu_vf90 0x808F90E0*, lu_dtor 0x808F90F0*, lu_sinit 0x808F9150, lu_destroy 0x808F9230*, mo_build 0x808F9250*, mo_18baf0 0x808F92A0*, mo_vf94 0x808F92D0*, mo_vf84 0x808F92F0*, mo_vf90 0x808F9300*, mo_dtor 0x808F9310*, mo_sinit 0x808F9370, mo_destroy 0x808F9450*, ro_build 0x808F9470*, ro_18bd10 0x808F94C0*, ro_vf94 0x808F94F0*, ro_vf80 0x808F9510*, ro_vf84 0x808F9520*, ro_vf90 0x808F9530*, ro_dtor 0x808F9540*, ro_sinit 0x808F95A0, ro_destroy 0x808F9680*, we_build 0x808F96A0*, we_18bf40 0x808F96F0*, we_vf94 0x808F9720*, we_vf84 0x808F9740*, we_vf90 0x808F9750*, we_dtor 0x808F9760*, we_sinit 0x808F97C0, we_destroy 0x808F98A0*, br_build 0x808F98C0*, br_ctor 0x808F98F0*, br_dtor 0x808F99B0*, br_create 0x808F9A50*, br_draw 0x808F9AD0*, br_doDelete 0x808F9B20*, br_18c3e0 0x808F9B90*, br_vfC8 0x808F9D40*, br_18c5b0 0x808F9D60*, br_vf7C 0x808F9DC0*, br_vf80 0x808F9E20*, br_processCutsceneCommand 0x808F9E80*, br_vfC0 0x808F9ED0*, br_vfC4 0x808F9F70*, br_vf78 0x808FA010*, br_vf8C 0x808FA020*, br_vf90 0x808FA0A0*, br_vf84 0x808FA0B0*, br_vf88 0x808FA100*, br_vfA0 0x808FA380*, br_vfA4 0x808FA3A0*, br_vfB0 0x808FA420*, br_vfB4 0x808FA430*, br_vfB8 0x808FA440*, br_vfCC 0x808FA450*, br_vfD4 0x808FA460*, br_vfD8 0x808FA500*, br_vfE0 0x808FA5E0*, br_vfF0 0x808FA5F0*, br_18ce80 0x808FA630*, br_18cf00 0x808FA6B0*, br_18cf80 0x808FA730*, br_18cfc0 0x808FA770*, br_vfE8 0x808FA820*, br_vfEC 0x808FA830*, br_sinit 0x808FA840, br_destroy 0x808FA8D0*, pa_build 0x808FA8F0*, pa_ctor 0x808FA920*, pa_dtor 0x808FA9A0*, pa_create 0x808FAA80*, pa_execute 0x808FAB40*, pa_draw 0x808FABB0*, pa_doDelete 0x808FABE0*, pa_18d440 0x808FABF0*, pa_18d5f0 0x808FADA0*, pa_18d6a0 0x808FAE50*, pa_sinit 0x808FAEA0, pa_destroy 0x808FAF30*, di_build 0x808FAF50, di_ctor 0x808FAF80, di_dtor 0x808FAFD0, di_create 0x808FB070, di_execute 0x808FB0B0, di_draw 0x808FB150, di_doDelete 0x808FB200, di_18da60 0x808FB210, di_processCutsceneCommand 0x808FB300, di_18e560 0x808FBD10, di_18e570 0x808FBD20, di_18e590 0x808FBD40, di_18e5b0 0x808FBD60, di_18e6a0 0x808FBE50*, di_18e6c0 0x808FBE70*, di_18e7b0 0x808FBF60*, di_18e7e0 0x808FBF90*, di_18e7f0 0x808FBFA0, di_18e830 0x808FBFE0*, di_18e880 0x808FC030*, di_18ea20 0x808FC1D0*, di_18eba0 0x808FC350*, di_18ebf0 0x808FC3A0*, di_18ecd0 0x808FC480*, di_18edc0 0x808FC570*, di_18ef40 0x808FC6F0, di_18efc0 0x808FC770, di_18f080 0x808FC830*, di_18f0b0 0x808FC860*, di_18f0d0 0x808FC880*, di_18f1b0 0x808FC960*, di_18f230 0x808FC9E0*, di_sinit 0x808FCAB0, di_destroy 0x808FCB40*

## Shared-file changes

- `runtime/gm_bs_bases.c`: the 71 functions' static bodies and E() lines removed.
- `runtime/hle_funcs.txt`: their names removed from gm_bs_bases.c's section; a new commented
  section at the end, 364 names.
- Calls by plain symbol to functions now listed changed to their `hle_` entries:
  `gm_da_wm_actors_a.c` (2), `gm_da_wm_kinoko.c` (2), `gm_da_wm_map.c` (1).
- `runtime/gm_da_wm_kinoko.c`: RT_TEST_WMACTOR's `<arc>` may be `<dir>/<name>` (the world map's
  own archives are in WorldMap/: `WorldMap/cobHatenaSwitch`); the slots grew to fit. Inert without
  the variable.
- `build.py` / `build_linux_clang.sh`: `gm_da_wm_actors_b` added (before rt_plat_win / rt_plat_linux).
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py (8,869 entries).

## Directed test (RT_TEST_WMACTOR, wm-actors-02's hook)

The switch, the lava pillar, the Boo, the Spiny, Kamek and Larry are created on World 1's map
(s_stock_1-1), their archives loaded first:

    RT_TEST_WMACTOR=2500:632:0:100:0:WorldMap/cobHatenaSwitch;2700:681:0:0:-150:WorldMap/cobfirepillar;2900:688:0:100:100:teresa;3100:686:0:-100:-150:togezo;3300:653:0:150:0:kameck;3500:646:0:-150:0

WM_TOWER and WM_TREASURESHIP have no archive on the disc (no cobTower / cobTreasureShip in
WorldMap/ or Object/): no map makes them - only the self-test reaches their small functions. The
Hammer Bro. (WM_BROS, archive `bros`) never gets created by the hook (its archive load never
reports done); the maps of Worlds 1-8 create it.

## Verification

The user's orig/ + disc, the common environment, a fresh pristine nand/ per run; the committed
build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 364>`:

| input | fields compared | different |
|---|---|---|
| s_stock_1-1 (700 s) | 40,095 | 0 |
| s_stock_quicksave (750 s) | 46,283 | 0 |
| d_no_input (300 s) | 23,457 | 0 |
| the goal recipe (600 s) | 32,608 | 0 |
| s_stock_1-1 + RT_TEST_WMACTOR (420 s) | 27,273 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=3 RT_TEST_PROGRESS=3` (300 s) | 20,007 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=8 RT_TEST_PROGRESS=8` (300 s) | 19,705 | 0 |

**Coverage** (`RT_GM_VERIFY=count:<364>`, s_stock_1-1 on Worlds 1-8, 200 s each): 83 / 102 / 112 /
108 / 97 / 81 / 100 / 103; with RT_TEST_WMACTOR **208 of 364**, with the self-test 247. Not
reached: the tower and the treasure ship (no archive), most destructors / static destroys, the
cutscene code (the Koopalings' and Kamek's cutscene states, the director's long cutscene command
2,576 bytes - partly reached).

**Register verify** (`RT_GM_VERIFY_REGS=1`, 247 functions: left out the builds, constructors,
destructors, creates, static inits / destroys and the model / animation / archive setups):
- s_stock_1-1 (700 s, the self-test in the same run): 115 reached, 1,426,267 calls; 96 clean;
- World 3 (300 s): 73 reached, 1,264,899 calls; 55 clean;
- World 8 and RT_TEST_WMACTOR (243 functions: also without the lava pillar's execute / its two
  animation helpers yp_187210 / yp_187280 and the Boo's execute, whose double run frees what the
  second run calls - the run stops with a call to 0 in m3d; the strict A/B with both is identical):
  63 reached, 1,015,865 calls, 44 clean; 101 reached, 2,048,474 calls, 67 clean.

All differences are the double run (the PowerPC version runs first; the native one sees what it
left): the animations the members point to outside the object (the Koopalings' and Kamek's
executes and helpers bo_189b40 / bo_189db0 / bo_vf74 / km_vf74, the lava pillar's thunks yp_186ad0
/ yp_1873d0 and helpers, the Boo's helpers te_1831e0 / te_1835d0 - f2 / f4 from the animation
frame), the draws' CR (the draw entries the first run registered: the director, the fortress, the
lava pillar, the bosses, the Boo, the Hammer Bro.), the cutscene manager's state the first run
advanced (the director's cutscene command / execute, one call each), poll counts of the functions
around them, and a one-time set-up (bo_189960, the Koopalings' 18b490-style name set-ups, two
calls each).

**Self-test** (`RT_GM_SELFTEST=wmactorsb RT_GM_VERIFY_REGS=1`, once from the fortress's execute on
World 1): 78 functions x 300 rounds over a scratch object (the classes' small virtuals - the
Koopalings' resource names and tables -, the flag / state setters, the empty states, the
doDeletes, the treasure ship's position copy and parameter nibble, the Hammer Bro.'s table walk,
the director's mode setters); with the game's own calls of the same functions **50,602 verified
calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the world map's fortresses, Koopalings, Hammer Bros. and director (wm-actors-03)
**Nineteen world-map actor classes are the game's own code** (364 functions of d_basesNP
0x808EF8E0-0x808FCB5F, gm_da_wm_actors_b.c): WM_SWITCH, WM_TERESA, WM_TOGEZO, WM_TORIDE, WM_TOWER,
WM_TREASURESHIP, WM_YOGANPILLAR, WM_BOSS_BASE and the eight WM_BOSS_* (Iggy, Kamek, Larry, Lemmy,
Ludwig, Morton, Roy, Wendy), WM_BROS, WM_CS_W3_PALM and WM_DIRECTOR. Register-exact and
structured (no gotos); 71 functions moved out of gm_bs_bases.c. RT_TEST_WMACTOR loads archives
from other directories (`WorldMap/cobX`). The script converter no longer drops a poll when it
merges a polled edge into a condition.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 364>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, the goal recipe, RT_TEST_WMACTOR and Worlds 3 / 8
identical (40,095 / 46,283 / 23,457 / 32,608 / 27,273 / 20,007 / 19,705 fields); register verify
over 5.8 million calls (the double run's animation / draw-entry / cutscene differences only);
self-test wmactorsb 78 functions, 50,602 calls, 0 different.

**Open:** WM_TOWER / WM_TREASURESHIP have no archive (unused); the cutscene code.

## docs/DECOMP.md table row (draft)

| the world map's actors WM_SWITCH .. WM_DIRECTOR (fortress, tower, Boo, Spiny, lava pillar, Koopalings, Kamek, Hammer Bro., W3 palm, director) | gm_da_wm_actors_b.c | 364 | d_basesNP 0x808EF8E0-0x808FCB5F | stage 6: strict A/B identical (1-1, quicksave, no input, goal, RT_TEST_WMACTOR, Worlds 3 / 8); register verify; self-test wmactorsb; structured |

## Open items

1. WM_TOWER and WM_TREASURESHIP: no archive on the disc - reached only by the self-test.
2. The cutscene code (the Koopalings' / Kamek's states, the director's cutscene commands) runs
   only in cutscenes no input drives.
3. The Hammer Bro. through RT_TEST_WMACTOR: its archive load never reports done (the maps create
   it).
4. tools/ab_inputs/README.md could list RT_TEST_WMACTOR's `<dir>/<name>` form (docs, left to the
   coordinator).
5. Names: 140 functions `<prefix>_<module offset>` "(by use)".
