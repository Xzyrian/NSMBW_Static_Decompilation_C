# HANDOFF: stage 6, wm-actors-01 (d_basesNP 0x808C8400-0x808D78CF)

Branch `stage6/wm-actors-01`, from main_working d9802fe (still the latest at the push). What is
in it, how it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited
here). Independent of `stage6/wm-actors-02` (the next block, 0x808D78D0-); both edit the same
shared lines (gm_bs_bases.c, the end of hle_funcs.txt, build.py / build_linux_clang.sh's lists),
so the second merge takes both sides.

## What the range is

Eighteen units, one class each, found by the profile list (d_profileNP) and dProf_getName's names:

| unit (linked) | profile | class (named after it) | size | vtable | functions |
|---|---|---|---|---|---|
| 0x808C8400-0x808C8D0C | WM_ANTLION (654) | daWmAntlion_c, the antlion | 1,968 | 0x80981AA0 | 37 |
| 0x808C8D10-0x808C997C | WM_ANTLION_MNG (625) | daWmAntlionMng_c, the antlions' manager | 432 | 0x80981BF8 | 22 |
| 0x808C9980-0x808CA1EC | WM_BOARD (677) | daWmBoard_c, the board | 496 | 0x80981CF8 | 15 |
| 0x808CA1F0-0x808CBF5C | WM_BUBBLE (678) | daWmBubble_c, the bubble | 2,200 | 0x809820D0 | 32 |
| 0x808CBF60-0x808CC43C | WM_CANNON (643) | daWmCannon_c, the cannon | 436 | 0x809821E8 | 13 |
| 0x808CC440-0x808CD35C | WM_CASTLE (626) | daWmCastle_c, the castle | 696 | 0x80982338 | 20 |
| 0x808CD360-0x808CDC1C | WM_CLOUD (673) | daWmCloud_c, the cloud | 604 | 0x80982588 | 17 |
| 0x808CDC20-0x808CF0BC | WM_COURSE (638) | daWmCourse_c, the course | 596 | 0x80982730 | 23 |
| 0x808CF0C0-0x808CFA2C | WM_DANCE_PAKKUN (683) | daWmDancePakkun_c, the dancing Piranha Plant | 736 | 0x809828D8 | 16 |
| 0x808CFA30-0x808CFCFC | WM_DOKAN (642) | daWmDokan_c, the pipe | 432 | 0x80982A38 | 10 |
| 0x808CFD00-0x808D0D9C | WM_DOKANROUTE (684) | daWmDokanRoute_c, the pipe route | 620 | 0x80982BF0 | 21 |
| 0x808D0DA0-0x808D19AC | WM_GHOST (641) | daWmGhost_c, the ghost house | 984 | 0x80982E08 | 13 |
| 0x808D19B0-0x808D1BAC | WM_GRID (665) | daWmGrid_c, the grid | 356 | 0x80982F50 | 10 |
| 0x808D1BB0-0x808D33EC | WM_HANACHAN (685) | daWmHanachan_c, Wiggler | 3,840 | 0x809830D8 | 32 |
| 0x808D33F0-0x808D489C | WM_ISLAND (666) | daWmIsland_c, the island | 724 | 0x80983248 | 21 |
| 0x808D48A0-0x808D50BC | WM_ITEM (667) | daWmItem_c, the item | 528 | 0x80983448 | 12 |
| 0x808D50C0-0x808D5E5C | WM_KILLER (629) | daWmKiller_c, the Bullet Bill | 572 | 0x80983570 | 23 |
| 0x808D5E60-0x808D78CC | WM_KILLERBULLET (630) | daWmKillerBullet_c, the Bullet Bill bullet | 520 | 0x80983850 | 37 |

**374 functions, all native in `runtime/gm_da_wm_actors_a.c` (new)**, register-exact. Each unit
but the island's and the item's ends with its static init and its 28-byte static destroy.

No upstream source: the class names are made from the profiles. Named by the vtables (build,
constructor, create, execute, draw, doDelete, the destructor's slot, processCutsceneCommand, the
classes' own virtuals `vfXX` - the antlion has 27), the state tables (pointers to members in
.rodata) and the units' static inits / destroys - 221 of 374; the rest `<prefix>_<module offset>`
"(by use)" (prefixes al, am, bd, bb, cn, cs, cl, co, dp, dk, dr, gh, gr, hc, is, it, ki, kl).

**How they were written:** the wm-actors-02 pipeline (converted from the recompiled bodies: the
prologues' saves / epilogues' restores to I2_FN / GM_FN + GM_NV_KEEP, savegpr's r11 as
`R(11) = sp + frame`, calls as BL, GM_LOOP on the back-edges; the branches structured from the
control-flow graph), then three passes: the redundant tail returns and empty branches dropped
(byte-identical compiled code), the converter's duplicated joins merged
(`if (a) X else { s; if (b) X }` -> `if (a || (s, b)) X`: four functions), and the negated
condition chains simplified by De Morgan (`!(a || b)` -> `!a && !b`, the compares flipped - the
same evaluation order; 99 conditions; the compiled code identical but for one function's register
allocation). The Bullet Bill search loop ki_168560 restructured by hand. **No gotos.** Every
function's poll sites counted against its recompiled body (GM_LOOP vs PPC_POLL: all 374 equal).
Two functions keep a short duplicated tail the compiler shared (gh_163b00's animation reset, 12
statements; hc_state3's, 1-5 statements).

## Functions moved

81 from gm_bs_bases.c (body, E() line, hle_funcs.txt line), 293 recompiled only (`*`):

al_build 0x808C8400*, al_ctor 0x808C8430*, al_dtor 0x808C84F0*, al_create 0x808C8580*, al_execute 0x808C85F0*, al_draw 0x808C8690*, al_doDelete 0x808C86C0*, al_15af20 0x808C86D0*, al_vfC8 0x808C8890*, al_processCutsceneCommand 0x808C8940*, al_vf70 0x808C8A90*, al_vfF4 0x808C8AA0*, al_vfF0 0x808C8AC0*, al_vfEC 0x808C8AD0*, al_vfE8 0x808C8AE0*, al_vfE4 0x808C8AF0*, al_vfE0 0x808C8B00*, al_vfDC 0x808C8B10*, al_vfD4 0x808C8B20*, al_vfCC 0x808C8B30*, al_vfC4 0x808C8B40*, al_vfC0 0x808C8B50*, al_vfB8 0x808C8B60*, al_vfB4 0x808C8B70*, al_vfB0 0x808C8B80*, al_vfAC 0x808C8B90*, al_vfA8 0x808C8BC0*, al_vfA4 0x808C8BE0*, al_vfA0 0x808C8BF0*, al_vf9C 0x808C8C00*, al_vf98 0x808C8C10*, al_vf7C 0x808C8C20*, al_vf78 0x808C8C30*, al_vf58 0x808C8C40*, al_vf74 0x808C8C50*, al_sinit 0x808C8C60, al_destroy 0x808C8CF0*, am_build 0x808C8D10*, am_ctor 0x808C8D40*, am_dtor 0x808C8D90*, am_create 0x808C8E20*, am_execute 0x808C8EA0*, am_draw 0x808C8F20*, am_doDelete 0x808C8F30*, am_15b790 0x808C8F40*, am_state0 0x808C8F50*, am_15b7b0 0x808C8F60*, am_state1 0x808C8F70*, am_processCutsceneCommand 0x808C8FB0*, am_15ba40 0x808C91F0*, am_15bc00 0x808C93B0*, am_15bd70 0x808C9520*, am_15be50 0x808C9600*, am_15bef0 0x808C96A0*, am_15bf50 0x808C9700*, am_15c0a0 0x808C9850*, am_vf58 0x808C98C0, am_sinit 0x808C98D0, am_destroy 0x808C9960*, bd_build 0x808C9980*, bd_ctor 0x808C99B0*, bd_dtor 0x808C9A40*, bd_create 0x808C9B20*, bd_execute 0x808C9BE0*, bd_draw 0x808C9D40*, bd_doDelete 0x808C9D70*, bd_15c5d0 0x808C9D80*, bd_15c810 0x808C9FC0*, bd_15c8c0 0x808CA070*, bd_15c920 0x808CA0D0*, bd_state0 0x808CA0E0*, bd_processCutsceneCommand 0x808CA0F0*, bd_sinit 0x808CA140, bd_destroy 0x808CA1D0*, bb_build 0x808CA1F0, bb_ctor 0x808CA220, bb_15cb50 0x808CA300*, bb_15cb90 0x808CA340, bb_15cc00 0x808CA3B0, bb_dtor 0x808CA420, bb_15cd90 0x808CA540, bb_create 0x808CA580, bb_15ced0 0x808CA680, bb_execute 0x808CA770, bb_draw 0x808CA8D0, bb_doDelete 0x808CA980, bb_15d1e0 0x808CA990, bb_15d4a0 0x808CAC50, bb_15d8e0 0x808CB090, bb_state0 0x808CB0A0, bb_15d900 0x808CB0B0*, bb_15d910 0x808CB0C0*, bb_state2 0x808CB180*, bb_15db20 0x808CB2D0, bb_state1 0x808CB3F0, bb_15ddd0 0x808CB580*, bb_state3 0x808CB5F0*, bb_15de50 0x808CB600, bb_15def0 0x808CB6A0, bb_15e050 0x808CB800, bb_15e130 0x808CB8E0, bb_processCutsceneCommand 0x808CB9A0, bb_15e310 0x808CBAC0, bb_15e410 0x808CBBC0, bb_sinit 0x808CBC70, bb_destroy 0x808CBF40*, cn_build 0x808CBF60*, cn_ctor 0x808CBF90*, cn_dtor 0x808CBFF0*, cn_create 0x808CC090*, cn_execute 0x808CC0D0*, cn_draw 0x808CC160*, cn_doDelete 0x808CC190*, cn_15e9f0 0x808CC1A0*, cn_15ea20 0x808CC1D0*, cn_15ead0 0x808CC280*, cn_processCutsceneCommand 0x808CC330*, cn_sinit 0x808CC390, cn_destroy 0x808CC420*, cs_build 0x808CC440*, cs_ctor 0x808CC470*, cs_dtor 0x808CC500*, cs_create 0x808CC5B0*, cs_execute 0x808CC620*, cs_draw 0x808CC6D0*, cs_doDelete 0x808CC700*, cs_15ef60 0x808CC710*, cs_15f0a0 0x808CC850*, cs_15f150 0x808CC900*, cs_15f450 0x808CCC00*, cs_state0 0x808CCC10*, cs_processCutsceneCommand 0x808CCC20*, cs_15f860 0x808CD010*, cs_15f8c0 0x808CD070*, cs_15f920 0x808CD0D0*, cs_15fa10 0x808CD1C0*, cs_15fa70 0x808CD220*, cs_sinit 0x808CD260, cs_destroy 0x808CD340*, cl_build 0x808CD360*, cl_ctor 0x808CD390*, cl_dtor 0x808CD410*, cl_create 0x808CD500*, cl_execute 0x808CD5D0*, cl_draw 0x808CD6C0*, cl_doDelete 0x808CD6F0*, cl_15ff50 0x808CD700*, cl_160080 0x808CD830*, cl_160130 0x808CD8E0*, cl_1601b0 0x808CD960*, cl_state0 0x808CD970*, cl_processCutsceneCommand 0x808CD980*, cl_160220 0x808CD9D0*, cl_1602b0 0x808CDA60*, cl_sinit 0x808CDB70, cl_destroy 0x808CDC00*, co_build 0x808CDC20, co_ctor 0x808CDC50, co_dtor 0x808CDCE0, co_create 0x808CDD90, co_execute 0x808CE110, co_draw 0x808CE1E0, co_doDelete 0x808CE210, co_160a70 0x808CE220, co_160e20 0x808CE5D0, co_160ed0 0x808CE680, co_processCutsceneCommand 0x808CE6D0, co_161140 0x808CE8F0, co_1611f0 0x808CE9A0*, co_161360 0x808CEB10*, co_1613f0 0x808CEBA0, co_161550 0x808CED00*, co_161560 0x808CED10*, co_1615c0 0x808CED70, co_161760 0x808CEF10, co_161810 0x808CEFC0*, co_vf74 0x808CEFF0*, co_sinit 0x808CF010, co_destroy 0x808CF0A0*, dp_build 0x808CF0C0*, dp_ctor 0x808CF0F0*, dp_dtor 0x808CF1D0*, dp_create 0x808CF2B0*, dp_execute 0x808CF3A0*, dp_draw 0x808CF4C0*, dp_doDelete 0x808CF4F0*, dp_161d90 0x808CF540*, dp_161ee0 0x808CF690*, dp_161ef0 0x808CF6A0*, dp_162090 0x808CF840*, dp_162120 0x808CF8D0*, dp_state0 0x808CF8E0*, dp_162180 0x808CF930*, dp_sinit 0x808CF940, dp_destroy 0x808CFA10*, dk_build 0x808CFA30*, dk_ctor 0x808CFA60*, dk_dtor 0x808CFAC0*, dk_create 0x808CFB60*, dk_execute 0x808CFB90*, dk_draw 0x808CFC10*, dk_doDelete 0x808CFC20*, dk_processCutsceneCommand 0x808CFC30*, dk_sinit 0x808CFC50, dk_destroy 0x808CFCE0*, dr_build 0x808CFD00*, dr_ctor 0x808CFD30*, dr_dtor 0x808CFDD0*, dr_create 0x808CFEA0*, dr_execute 0x808CFF20*, dr_draw 0x808CFFC0*, dr_doDelete 0x808CFFF0*, dr_162850 0x808D0000*, dr_162a00 0x808D01B0*, dr_162a10 0x808D01C0*, dr_162ad0 0x808D0280*, dr_162b20 0x808D02D0*, dr_state0 0x808D02E0*, dr_processCutsceneCommand 0x808D02F0*, dr_162bc0 0x808D0370*, dr_162d80 0x808D0530*, dr_162ec0 0x808D0670*, dr_162fa0 0x808D0750*, dr_163170 0x808D0920*, dr_sinit 0x808D0C30, dr_destroy 0x808D0D80*, gh_build 0x808D0DA0*, gh_ctor 0x808D0DD0*, gh_dtor 0x808D0E90*, gh_create 0x808D0F80*, gh_execute 0x808D0FF0*, gh_draw 0x808D1080*, gh_doDelete 0x808D10B0*, gh_163910 0x808D10C0*, gh_163a50 0x808D1200*, gh_163b00 0x808D12B0*, gh_processCutsceneCommand 0x808D14E0*, gh_sinit 0x808D1900, gh_destroy 0x808D1990*, gr_build 0x808D19B0*, gr_ctor 0x808D19E0*, gr_dtor 0x808D1A30*, gr_create 0x808D1AB0*, gr_execute 0x808D1AC0*, gr_draw 0x808D1AD0*, gr_doDelete 0x808D1AE0*, gr_vf58 0x808D1AF0, gr_sinit 0x808D1B00, gr_destroy 0x808D1B90*, hc_build 0x808D1BB0*, hc_ctor 0x808D1BE0*, hc_164560 0x808D1D10*, hc_164570 0x808D1D20*, hc_dtor 0x808D1D60*, hc_create 0x808D1E80*, hc_execute 0x808D1EF0*, hc_draw 0x808D1FA0*, hc_doDelete 0x808D2030*, hc_164890 0x808D2040*, hc_164ae0 0x808D2290*, hc_164b60 0x808D2310*, hc_164ce0 0x808D2490*, hc_164de0 0x808D2590*, hc_state0 0x808D2630*, hc_165060 0x808D2810*, hc_state1 0x808D2820*, hc_1650e0 0x808D2890*, hc_state2 0x808D28A0*, hc_165170 0x808D2920*, hc_state3 0x808D2930*, hc_165590 0x808D2D40*, hc_165650 0x808D2E00*, hc_1656d0 0x808D2E80*, hc_165740 0x808D2EF0*, hc_1657b0 0x808D2F60*, hc_165840 0x808D2FF0*, hc_165860 0x808D3010*, hc_165970 0x808D3120*, hc_165a80 0x808D3230*, hc_sinit 0x808D32A0, hc_destroy 0x808D33D0*, is_build 0x808D33F0, is_ctor 0x808D3420, is_dtor 0x808D3520, is_create 0x808D35D0, is_execute 0x808D3750, is_vf50 0x808D3870, is_doDelete 0x808D38D0, is_166130 0x808D38E0, is_166220 0x808D39D0, is_166310 0x808D3AC0, is_166480 0x808D3C30, is_1666a0 0x808D3E50*, is_166790 0x808D3F40*, is_166890 0x808D4040, is_166950 0x808D4100, is_166a10 0x808D41C0*, is_166a50 0x808D4200*, is_166ac0 0x808D4270*, is_166c00 0x808D43B0*, is_166cd0 0x808D4480*, is_166e00 0x808D45B0*, it_build 0x808D48A0, it_ctor 0x808D48D0, it_dtor 0x808D4990, it_create 0x808D4A20, it_execute 0x808D4AD0, it_vf50 0x808D4B40, it_vf54 0x808D4BB0, it_doDelete 0x808D4C20, it_167480 0x808D4C30, it_167720 0x808D4ED0, it_1677a0 0x808D4F50*, it_1678c0 0x808D5070, ki_build 0x808D50C0*, ki_ctor 0x808D50F0*, ki_dtor 0x808D5170*, ki_create 0x808D5220*, ki_execute 0x808D5290*, ki_draw 0x808D53C0*, ki_167c40 0x808D53F0*, ki_doDelete 0x808D54A0*, ki_167d00 0x808D54B0*, ki_167ef0 0x808D56A0*, ki_167f80 0x808D5730*, ki_processCutsceneCommand 0x808D57E0*, ki_1680c0 0x808D5870*, ki_168190 0x808D5940*, ki_168230 0x808D59E0*, ki_168280 0x808D5A30*, ki_1682a0 0x808D5A50*, ki_1682c0 0x808D5A70*, ki_168350 0x808D5B00*, ki_168470 0x808D5C20*, ki_168560 0x808D5D10*, ki_sinit 0x808D5DB0, ki_destroy 0x808D5E40*, kl_build 0x808D5E60*, kl_ctor 0x808D5E90*, kl_dtor 0x808D5EF0*, kl_create 0x808D5FE0*, kl_168960 0x808D6110*, kl_execute 0x808D6230*, kl_draw 0x808D6380*, kl_doDelete 0x808D63F0*, kl_168c50 0x808D6400*, kl_168d20 0x808D64D0*, kl_168e30 0x808D65E0*, kl_state0 0x808D6630*, kl_168ed0 0x808D6680*, kl_state4 0x808D6690*, kl_168f20 0x808D66D0*, kl_state1 0x808D6770*, kl_169050 0x808D6800*, kl_state3 0x808D6870*, kl_169170 0x808D6920*, kl_state2 0x808D6A00*, kl_169390 0x808D6B40*, kl_169400 0x808D6BB0*, kl_169470 0x808D6C20*, kl_1694d0 0x808D6C80*, kl_1694e0 0x808D6C90*, kl_169500 0x808D6CB0*, kl_169520 0x808D6CD0*, kl_1695b0 0x808D6D60*, kl_169780 0x808D6F30*, kl_1698b0 0x808D7060*, kl_169b50 0x808D7300*, kl_processCutsceneCommand 0x808D7340*, kl_169d70 0x808D7520*, kl_169de0 0x808D7590*, kl_169ed0 0x808D7680*, kl_sinit 0x808D7720, kl_destroy 0x808D78B0*

## Shared-file changes

- `runtime/gm_bs_bases.c`: the 81 functions' static bodies and E() lines removed.
- `runtime/hle_funcs.txt`: their names removed from gm_bs_bases.c's section; a new commented
  section at the end, 374 names.
- Calls by plain symbol to functions now listed changed to their `hle_` entries:
  `gm_da_wm_map.c` (fn_2_1611F0), `gm_scenes_b.c` (fn_2_166E00 x3), `gm_da_wm_player.c`
  (fn_2_15BEF0, fn_2_15C0A0), `gm_menu_select_stock.c` (fn_2_1677A0 x2).
- `build.py` / `build_linux_clang.sh`: `gm_da_wm_actors_a` added (before rt_plat_win / rt_plat_linux).
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py (7,835 entries).

## Verification

The user's orig/ + disc, the common environment, a fresh pristine nand/ per run; the committed
build (the self-test table lost two entries after these A/B runs - inert without RT_GM_SELFTEST).

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 374>`:

| input | fields compared | different |
|---|---|---|
| s_stock_1-1 (700 s) | 38,045 | 0 |
| s_stock_quicksave (750 s) | 37,900 | 0 |
| d_no_input (300 s) | 18,303 | 0 |
| the goal recipe (600 s) | 24,205 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=6 RT_TEST_PROGRESS=6` (300 s) | 14,579 | 0 |
| s_stock_1-1, `RT_TEST_WORLD=5 RT_TEST_PROGRESS=5` (300 s) | 16,099 | 0 |

**Coverage** (`RT_GM_VERIFY=count:<374>`, s_stock_1-1 on worlds 1-8 with RT_TEST_WORLD /
RT_TEST_PROGRESS, 200 s each): 76 / 84 / 71 / 85 / 105 / 146 / 89 / 72, **225 of 374 together**;
the self-test adds the small virtuals. Not reached: the antlion and its manager, the board
(created by no map the inputs open), most destructors / static destroys, and the cutscene code.

**Register verify** (`RT_GM_VERIFY=<244> RT_GM_VERIFY_REGS=1`; left out the builds, constructors,
destructors, creates, static inits / destroys and the functions that allocate or create - the
model / animation setups, the island's texture-pattern setups is_166130 / is_166220 / is_166310,
the castle's actor creation cs_15f150):
- s_stock_1-1 (700 s, the self-test in the same run): 101 reached, 2,446,443 calls; 95 clean;
- World 5 (300 s): 56 reached, 2,213,550 calls; 46 clean;
- World 6 (300 s, the 248 list): 91 reached, 2,812,466 calls; 66 clean.

All differences are the double run (the PowerPC version runs first; the native one sees what it
left): the animations / models the members point to outside the object (the item's execute and
vf50 - the animation's end flag and frame, + 0x1B4 -, the course's execute's f1 frame, the
dancing Piranha Plant's state and helpers, Wiggler's execute / helpers, the Bullet Bill bullet's
states), the draws' CR (the draw entries the first run registered: the course, cannon, Bullet
Bill, pipe route, dancing Piranha Plant), the actor-list searches' results (ki_1682c0, dp_state0's
r3), poll counts of the functions around them, and the item's one-time static set-up it_1678c0
(a flag the first run set). The strict A/B is identical on every input.

**Self-test** (`RT_GM_SELFTEST=wmactorsa RT_GM_VERIFY_REGS=1`, once from the castle's execute on
World 1): 75 functions x 300 rounds over a scratch object (the small virtuals, the flag / state
setters, the empty states, the doDeletes, the position copies, the course's mode step, the pipe's
and the cannon's cutscene commands, the Bullet Bill bullet's angle step); with the game's own calls
of the same functions **119,465 verified calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the world map's courses, castles, pipes and map enemies (wm-actors-01)
**Eighteen world-map actor classes are the game's own code** (374 functions of d_basesNP
0x808C8400-0x808D78CF, gm_da_wm_actors_a.c): WM_ANTLION / _MNG, WM_BOARD, WM_BUBBLE, WM_CANNON,
WM_CASTLE, WM_CLOUD, WM_COURSE, WM_DANCE_PAKKUN, WM_DOKAN, WM_DOKANROUTE, WM_GHOST, WM_GRID,
WM_HANACHAN, WM_ISLAND, WM_ITEM, WM_KILLER and WM_KILLERBULLET. Register-exact and structured (no
gotos); 81 functions moved out of gm_bs_bases.c.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 374>`; register-exact verify):
s_stock_1-1, s_stock_quicksave, d_no_input, the goal recipe and Worlds 5 / 6 identical (38,045 /
37,900 / 18,303 / 24,205 / 16,099 / 14,579 fields); register verify over 2.4 / 2.2 / 2.8 million
calls (the double run's animation / draw-entry / list differences only); self-test wmactorsa 75
functions, 119,465 calls, 0 different.

**Open:** the antlion, its manager and the board are reached by no input; the cutscene code.

## docs/DECOMP.md table row (draft)

| the world map's actors WM_ANTLION .. WM_KILLERBULLET (courses, castle, pipes, ghost house, Wiggler, Bullet Bills, ...) | gm_da_wm_actors_a.c | 374 | d_basesNP 0x808C8400-0x808D78CF | stage 6: strict A/B identical (1-1, quicksave, no input, goal, Worlds 5 / 6); register verify; self-test wmactorsa; structured |

## Open items

1. The antlion (WM_ANTLION / _MNG) and the board (WM_BOARD): no map the inputs open creates them -
   wm-actors-02's RT_TEST_WMACTOR (once merged) can create them on a map.
2. The cutscene code (the castle's, the ghost house's, the course's processCutsceneCommand
   branches) runs only in cutscenes no input drives.
3. Names: 153 functions `<prefix>_<module offset>` "(by use)".
