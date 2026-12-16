# HANDOFF: stage 6, dol-actors-ice (main program 0x800B8440-0x800B904F, 0x8010F860-0x8011A40F, 0x8011B500-0x801232AF, 0x80124C00-0x8012650F)

Branch `stage6/dol-actors-ice`, from main_working 118d4ed (still the latest at the push). What is in
it, how it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited here).

## What the range is

The ice and a few stage actors of the main program: one manager and seven classes, found by the
profile list (d_profileNP) and dProf_getName's names; the classes' names are NSMBW-Decomp's where it
has them (reference only, nothing copied) or made from the profiles.

| extent | class | profile | size | vtable | functions |
|---|---|---|---|---|---|
| 0x800B8440-0x800B904F | dIceMng_c / freezeMgr_c, an enemy's freeze manager (the program's own symbols) | - | - | - | 18 |
| 0x8010F860-0x8011016F | daEnEatCoin_c, the eat-coin | EN_EATCOIN (315) | 1,464 | 0x80322FA8 | 13 |
| 0x80110170-0x80114ABF | daEnHatenaBalloon_c, the ? balloon | EN_HATENA_BALLOON (221) | 2,208 | 0x80323368 | 76 |
| 0x80114AC0-0x80115C1F | daEnemyIce_c, the ice around a frozen enemy | ENEMY_ICE (414) | 1,720 | 0x80323890 | 33 |
| 0x80115C20-0x8011A40F | daFarBg_c, the far background | FAR_BG (595) | 1,824 | 0x80323B40 | 52 |
| 0x8011B500-0x801232AF | daIce_c, the ice block (frozen enemies: carry, throw, float, sink, melt) | ICE_ACTOR (411) | 3,696 | 0x80323FD8 | 146 |
| 0x80124C00-0x80124D6F | dLastActor_c, the last actor of every scene | LASTACTOR (749) | 112 | 0x803249E0 | 6 |
| 0x80124D70-0x8012650F | daMask_c, the light mask (dCircleLightMask_c) | MASK (604) | 1,296 | 0x80324A3C | 29 |

**373 functions, all native in `runtime/gm_d_actors_ice.c` (new)**, register-exact; all were
recompiled only before. 23 nw4r g3d template instances inside the extents stay in gm_nw4r_g3d.c.

Named by the program's symbols (dIceMng_c / freezeMgr_c: `im_createIce`, `im_manageProc` ...), the
vtables (build, create, execute, draw, doDelete, finalUpdate, the destructor's slot, the classes'
own virtuals `vfXX`) and daEnemyIce_c's state table (Freeze / Revival / Melt / Break, from its
StateID strings) - 62 of 373; the rest `<prefix>_<address>` "(by use)" (prefixes im, ec, hb, ei,
fb, ic, la, mk). daIce_c's and the balloon's states are not matched to their functions (their
member-pointer tables are copied by the static inits from places the script didn't pair up): open item.

**How they were written:** the wm-actors pipeline, extended for the main program's naming (plain
`fn_` calls, symbols called with their `_ADDR` suffix), converted from the recompiled bodies, the
branches structured from the control-flow graph, then the tidy passes (duplicated joins merged,
De Morgan on the negated chains - 172 conditions). **No gotos**; 2 switches (the jump tables).
Converter changes for this row (daIce_c's and FAR_BG's big loops): a loop with several exits now
breaks to its nearest common post-dominator (one follow, `break`), and a branch inside a loop that
meets before the loop's exit joins there - FAR_BG's 0x801194A0 had come out with its tail five
times. The conversion runs one function per process (the recursion of daIce_c's 3.9 KB
0x801221F0 ran out of memory in one process). By hand: `mk_801260f0` (one tail repeated four
times, now behind a flag) and `ic_8011dcf0` (a repeated tail), `im_CheckIceTimer_lte_Value`'s late
frame (`GM_FRAME(32)`: its stwu is the fourth instruction). Every function's poll sites counted
against its recompiled body (GM_LOOP vs PPC_POLL: all equal).

## Functions moved

All 373 recompiled only:

im_ctor 0x800B8440, im_dtor 0x800B84E0, im_initialize 0x800B8550, im_doSomethingCool2 0x800B8620, im_setSomething 0x800B86F0, im_createIce 0x800B8700, im_removeIce 0x800B8850, im_SetIceTimer_pt1 0x800B88D0, im_SetIceTimer_pt2 0x800B8930, im_CheckIceTimer_lte_Value 0x800B89B0, im_checkInstantBreak 0x800B8A20, im_doSomethingCool4 0x800B8AB0, im_doSomethingCool5 0x800B8B30, im_breakEffect 0x800B8BB0, im_DoMeltNormal 0x800B8C30, im_doSomethingCool7 0x800B8CF0, im_manageProc 0x800B8EE0, im_800b8fa0 0x800B8FA0, ec_build 0x8010F860, ec_create 0x8010F8D0, ec_execute 0x8010F950, ec_draw 0x8010F980, ec_doDelete 0x8010FA70, ec_vf90 0x8010FA80, ec_vf1E4 0x8010FB20, ec_vf1EC 0x8010FB30, ec_vf1E8 0x8010FB40, ec_8010fb50 0x8010FB50, ec_dtor 0x8010FC10, ec_sinit 0x8010FC90, ec_8010fe80 0x8010FE80, hb_build 0x80110170, hb_create 0x801102D0, hb_execute 0x801105E0, hb_vf30 0x801107D0, hb_draw 0x801108D0, hb_doDelete 0x80110B00, hb_80110b10 0x80110B10, hb_80110b60 0x80110B60, hb_80110ca0 0x80110CA0, hb_vfF8 0x80110DE0, hb_vfFC 0x80110EC0, hb_vfF4 0x80110FA0, hb_vf130 0x801111B0, hb_vf138 0x80111290, hb_vf128 0x801112A0, hb_vf134 0x801112D0, hb_vf100 0x801112E0, hb_vf108 0x80111310, hb_vf10C 0x80111340, hb_vf12C 0x80111370, hb_vf104 0x80111540, hb_vf114 0x80111570, hb_vf118 0x80111580, hb_vf11C 0x80111660, hb_vf154 0x80111780, hb_vf64 0x80111790, hb_801117a0 0x801117A0, hb_80111850 0x80111850, hb_80111c70 0x80111C70, hb_80111d80 0x80111D80, hb_80111e50 0x80111E50, hb_80111f00 0x80111F00, hb_80111f90 0x80111F90, hb_80111fd0 0x80111FD0, hb_80112080 0x80112080, hb_80112120 0x80112120, hb_801121b0 0x801121B0, hb_80112440 0x80112440, hb_80112480 0x80112480, hb_801126a0 0x801126A0, hb_80112810 0x80112810, hb_801129c0 0x801129C0, hb_80112b30 0x80112B30, hb_80112c10 0x80112C10, hb_80112db0 0x80112DB0, hb_80112e80 0x80112E80, hb_80112f50 0x80112F50, hb_80113260 0x80113260, hb_801132c0 0x801132C0, hb_80113320 0x80113320, hb_801133b0 0x801133B0, hb_80113470 0x80113470, hb_80113490 0x80113490, hb_80113500 0x80113500, hb_80113600 0x80113600, hb_80113790 0x80113790, hb_80113940 0x80113940, hb_80113950 0x80113950, hb_80113ab0 0x80113AB0, hb_80113ad0 0x80113AD0, hb_80113ae0 0x80113AE0, hb_80113c80 0x80113C80, hb_80113cb0 0x80113CB0, hb_80113cc0 0x80113CC0, hb_80113d90 0x80113D90, hb_80113e30 0x80113E30, hb_80113e40 0x80113E40, hb_80113f80 0x80113F80, hb_80113f90 0x80113F90, hb_80113fa0 0x80113FA0, hb_80114000 0x80114000, hb_80114020 0x80114020, hb_80114050 0x80114050, hb_vf150 0x80114330, hb_dtor 0x80114340, hb_80114440 0x80114440, ei_build 0x80114AC0, ei_create 0x80114BA0, ei_80114c40 0x80114C40, ei_execute 0x80114D70, ei_vf28 0x80114DD0, ei_draw 0x80114E20, ei_vf38 0x80114E50, ei_doDelete 0x80114E60, ei_80114ed0 0x80114ED0, ei_80114fc0 0x80114FC0, ei_80115030 0x80115030, ei_801150a0 0x801150A0, ei_80115100 0x80115100, ei_801151e0 0x801151E0, ei_801151f0 0x801151F0, ei_80115200 0x80115200, ei_80115210 0x80115210, ei_80115220 0x80115220, ei_initializeState_Freeze 0x80115230, ei_finalizeState_Freeze 0x80115240, ei_executeState_Freeze 0x80115250, ei_initializeState_Revival 0x801152A0, ei_finalizeState_Revival 0x801152E0, ei_executeState_Revival 0x801152F0, ei_initializeState_Melt 0x80115300, ei_finalizeState_Melt 0x80115350, ei_executeState_Melt 0x80115360, ei_initializeState_Break 0x801153E0, ei_finalizeState_Break 0x80115420, ei_executeState_Break 0x80115430, ei_dtor 0x80115440, ei_sinit 0x80115510, ei_80115a90 0x80115A90, fb_build 0x80115C20, fb_80115cd0 0x80115CD0, fb_create 0x80115D10, fb_execute 0x80115DC0, fb_draw 0x80115E20, fb_doDelete 0x80115EC0, fb_80116050 0x80116050, fb_80116110 0x80116110, fb_80116340 0x80116340, fb_80116430 0x80116430, fb_80116930 0x80116930, fb_80116a30 0x80116A30, fb_80116a70 0x80116A70, fb_80116ac0 0x80116AC0, fb_80116b10 0x80116B10, fb_80116bb0 0x80116BB0, fb_80116c00 0x80116C00, fb_80116d20 0x80116D20, fb_80116ef0 0x80116EF0, fb_801170b0 0x801170B0, fb_80117260 0x80117260, fb_80117410 0x80117410, fb_801175d0 0x801175D0, fb_801177b0 0x801177B0, fb_80117a10 0x80117A10, fb_80117ac0 0x80117AC0, fb_80117c00 0x80117C00, fb_80117c10 0x80117C10, fb_80117c50 0x80117C50, fb_80117dc0 0x80117DC0, fb_801183b0 0x801183B0, fb_80118450 0x80118450, fb_80118760 0x80118760, fb_80118860 0x80118860, fb_801189e0 0x801189E0, fb_80118a20 0x80118A20, fb_80118d80 0x80118D80, fb_80118da0 0x80118DA0, fb_80118dc0 0x80118DC0, fb_80119060 0x80119060, fb_80119140 0x80119140, fb_80119180 0x80119180, fb_801191e0 0x801191E0, fb_80119230 0x80119230, fb_80119240 0x80119240, fb_801194a0 0x801194A0, fb_80119c50 0x80119C50, fb_8011a100 0x8011A100, fb_8011a1a0 0x8011A1A0, fb_8011a1e0 0x8011A1E0, fb_dtor 0x8011A2E0, fb_8011a380 0x8011A380, ic_build 0x8011B500, ic_create 0x8011B770, ic_8011b9f0 0x8011B9F0, ic_vf24 0x8011BB30, ic_execute 0x8011BC30, ic_draw 0x8011BD70, ic_vf38 0x8011BDA0, ic_doDelete 0x8011BE40, ic_8011be70 0x8011BE70, ic_vf68 0x8011BFB0, ic_vfE0 0x8011C020, ic_8011c040 0x8011C040, ic_8011c100 0x8011C100, ic_8011c190 0x8011C190, ic_8011c2b0 0x8011C2B0, ic_8011c310 0x8011C310, ic_8011c630 0x8011C630, ic_8011c6e0 0x8011C6E0, ic_8011c750 0x8011C750, ic_8011c8b0 0x8011C8B0, ic_8011ca90 0x8011CA90, ic_finalUpdate 0x8011CC80, ic_8011ceb0 0x8011CEB0, ic_8011d050 0x8011D050, ic_8011d100 0x8011D100, ic_8011d1e0 0x8011D1E0, ic_8011d2b0 0x8011D2B0, ic_8011d380 0x8011D380, ic_8011d450 0x8011D450, ic_8011d590 0x8011D590, ic_8011d6e0 0x8011D6E0, ic_8011d720 0x8011D720, ic_8011d7e0 0x8011D7E0, ic_8011d8c0 0x8011D8C0, ic_8011d930 0x8011D930, ic_8011d950 0x8011D950, ic_8011d980 0x8011D980, ic_8011da30 0x8011DA30, ic_8011dab0 0x8011DAB0, ic_8011dbb0 0x8011DBB0, ic_8011dce0 0x8011DCE0, ic_8011dcf0 0x8011DCF0, ic_8011de40 0x8011DE40, ic_8011de50 0x8011DE50, ic_8011df00 0x8011DF00, ic_8011df90 0x8011DF90, ic_8011e020 0x8011E020, ic_8011e1a0 0x8011E1A0, ic_8011e420 0x8011E420, ic_8011e680 0x8011E680, ic_8011e6a0 0x8011E6A0, ic_8011e6c0 0x8011E6C0, ic_8011e720 0x8011E720, ic_8011ea00 0x8011EA00, ic_vf64 0x8011EAB0, ic_8011eb00 0x8011EB00, ic_8011ebb0 0x8011EBB0, ic_8011ec10 0x8011EC10, ic_8011ed10 0x8011ED10, ic_8011eda0 0x8011EDA0, ic_8011ee80 0x8011EE80, ic_8011eef0 0x8011EEF0, ic_8011efe0 0x8011EFE0, ic_8011f130 0x8011F130, ic_8011f1d0 0x8011F1D0, ic_8011f2e0 0x8011F2E0, ic_8011f3f0 0x8011F3F0, ic_8011f430 0x8011F430, ic_8011f520 0x8011F520, ic_8011f5a0 0x8011F5A0, ic_8011f5b0 0x8011F5B0, ic_8011f5d0 0x8011F5D0, ic_8011f630 0x8011F630, ic_8011f6d0 0x8011F6D0, ic_8011f700 0x8011F700, ic_8011f870 0x8011F870, ic_8011f8b0 0x8011F8B0, ic_8011f8d0 0x8011F8D0, ic_8011fbe0 0x8011FBE0, ic_8011fbf0 0x8011FBF0, ic_8011fc00 0x8011FC00, ic_8011fca0 0x8011FCA0, ic_8011fce0 0x8011FCE0, ic_8011fcf0 0x8011FCF0, ic_8011fe90 0x8011FE90, ic_8011fec0 0x8011FEC0, ic_8011fed0 0x8011FED0, ic_80120080 0x80120080, ic_801200b0 0x801200B0, ic_801200c0 0x801200C0, ic_801202a0 0x801202A0, ic_80120300 0x80120300, ic_80120310 0x80120310, ic_801204e0 0x801204E0, ic_80120510 0x80120510, ic_80120520 0x80120520, ic_80120720 0x80120720, ic_80120770 0x80120770, ic_80120780 0x80120780, ic_80120910 0x80120910, ic_80120940 0x80120940, ic_80120950 0x80120950, ic_80120ac0 0x80120AC0, ic_80120b20 0x80120B20, ic_80120b40 0x80120B40, ic_80120c70 0x80120C70, ic_80120cf0 0x80120CF0, ic_80120d30 0x80120D30, ic_80120fd0 0x80120FD0, ic_80121060 0x80121060, ic_80121090 0x80121090, ic_801211e0 0x801211E0, ic_80121270 0x80121270, ic_80121280 0x80121280, ic_80121390 0x80121390, ic_80121440 0x80121440, ic_801214a0 0x801214A0, ic_80121700 0x80121700, ic_80121760 0x80121760, ic_801217c0 0x801217C0, ic_80121990 0x80121990, ic_80121ac0 0x80121AC0, ic_80121b00 0x80121B00, ic_80121d50 0x80121D50, ic_80121d90 0x80121D90, ic_80121da0 0x80121DA0, ic_vf78 0x80121DB0, ic_vf74 0x80121DC0, ic_dtor 0x80121DF0, ic_80121f80 0x80121F80, ic_80121fa0 0x80121FA0, ic_80121fb0 0x80121FB0, ic_80121fe0 0x80121FE0, ic_80122000 0x80122000, ic_80122030 0x80122030, ic_80122050 0x80122050, ic_80122080 0x80122080, ic_801220a0 0x801220A0, ic_801220d0 0x801220D0, ic_801220f0 0x801220F0, ic_80122120 0x80122120, ic_80122140 0x80122140, ic_80122150 0x80122150, ic_801221a0 0x801221A0, ic_801221d0 0x801221D0, ic_801221f0 0x801221F0, la_build 0x80124C00, la_create 0x80124C50, la_doDelete 0x80124C60, la_execute 0x80124C70, la_draw 0x80124D00, la_dtor 0x80124D10, mk_build 0x80124D70, mk_create 0x80124E80, mk_execute 0x80124F80, mk_draw 0x80125000, mk_doDelete 0x801250C0, mk_801250d0 0x801250D0, mk_80125140 0x80125140, mk_80125210 0x80125210, mk_80125240 0x80125240, mk_80125270 0x80125270, mk_801252a0 0x801252A0, mk_801252d0 0x801252D0, mk_80125450 0x80125450, mk_80125670 0x80125670, mk_80125830 0x80125830, mk_80125a30 0x80125A30, mk_80125a90 0x80125A90, mk_80125b80 0x80125B80, mk_80125cc0 0x80125CC0, mk_80125d20 0x80125D20, mk_80125d90 0x80125D90, mk_80125f10 0x80125F10, mk_80125f70 0x80125F70, mk_80125fa0 0x80125FA0, mk_80125ff0 0x80125FF0, mk_801260e0 0x801260E0, mk_801260f0 0x801260F0, mk_80126310 0x80126310, mk_dtor 0x80126490

## Shared-file changes

- `runtime/hle_funcs.txt`: a new commented section at the end, 373 names.
- Calls by plain symbol to functions now listed changed to their `hle_` entries (96 calls in 25
  files): `createIce__9dIceMng_cFP8dIceInfoi_800B8700`, `setSomething__11freezeMgr_cFUiUiUi_800B86F0`,
  `manageProc__9dIceMng_cFv_800B8EE0`, `breakEffect__9dIceMng_cFv_800B8BB0` in gm_en_01..18.c,
  gm_en_base_1.c, gm_d_enemy_core.c, gm_obj_05.c, gm_obj_13.c; `fn_8011EBB0` (gm_obj_02.c),
  `fn_8011F3F0` (gm_obj_10.c), `fn_8011EB00` (gm_en_17.c), `fn_8011EE80` (gm_obj_09.c).
- `build.py` / `build_linux_clang.sh`: `gm_d_actors_ice` added (before rt_plat_win / rt_plat_linux).
- `tools/gm_prologues.py`: the row's four extents added to RANGES (without them GM_FN found no
  prologue for these addresses and the title's demo crashed with "call to 00000000");
  `runtime/gm_prologue.c` regenerated (18,169 entries).
- `tools/ab_lists/dol-actors-ice.txt` (new): the row's 373 names, the A/B job's list.
- A local build note: objects left in out/objclang from files that no longer exist
  (gm_pf_family.o, gm_bs_bases.o, gm_bg_scroll.o) made the link fail with duplicate symbols;
  deleting them fixed it.

## Directed tests (existing hooks)

- Ice: `RT_TEST_POWERUP=6` (dol-yoshi's hook) with the goal recipe's input and the 1 button every
  0.4 s from 92 s (iceballs at 1-1's Goombas: frozen enemies, ice blocks, their melting); also with
  `RT_WARP=2,0,0,0` (3-1) and `RT_WARP=3,0,0,0` (4-1).
- Spawns (obj-01's RT_TEST_SPAWN) in the goal recipe's course: no course places the ? balloon
  (sprite 171) or the mask (sprite 184), so

      RT_TEST_SPAWN=6500:221:0:64:32:hatena_balloon;6700:221:0:-64:32:balloon;6900:411:0:48:0:ice;7100:414:0:-48:0:ice;7300:315:0:32:16:coin;7500:604:0:0:0:Mask

  (with `RT_TEST_POS=3000,4600,-480`).

## Verification

The user's orig/ + disc, the common environment, a fresh pristine nand/ per run; the committed build.

**Strict A/B, local** - native vs `RT_GM_VERIFY=orig:<all 373>`:

| input | fields compared | different |
|---|---|---|
| the goal recipe + RT_TEST_POWERUP=6 + iceballs (580 s) | 23,459 | 0 |
| the goal recipe + the six spawns above (580 s) | 24,499 | 0 |

**Strict A/B on the user's PC** (tools/ab_local, `"list": "file:tools/ab_lists/dol-actors-ice.txt"`;
`ice` / `ice31`: the goal recipe's input with the 1 button every 0.4 s from 92.2 s and
`RT_TEST_POWERUP=6`, ice31 with `RT_WARP=2,0,0,0`; `spawn`: the goal preset with the six spawns above):

    A/B job dol-actors-ice-1 - IDENTICAL
    stage6/dol-actors-ice at f0351af46062, windows, 20.7 min
      qs       native  32000 fields | vs PowerPC (373 natives): 32000 fields, 0 differ
      goal     native  12000 fields | vs PowerPC (373 natives): 12000 fields, 0 differ
      d        native  20000 fields | vs PowerPC (373 natives): 20000 fields, 0 differ
      roy      native  12000 fields | vs PowerPC (373 natives): 12000 fields, 0 differ
      tower    native   9000 fields | vs PowerPC (373 natives): 9000 fields, 0 differ
      ice      native  20000 fields | vs PowerPC (373 natives): 20000 fields, 0 differ
      ice31    native  18000 fields | vs PowerPC (373 natives): 18000 fields, 0 differ
      spawn    native  20000 fields | vs PowerPC (373 natives): 20000 fields, 0 differ

**Coverage** (`RT_GM_VERIFY=count:<373>`): s_stock_quicksave 65, the goal recipe 76, ice in 1-1 141,
the spawns 132, ice in 3-1 68, ice in 4-1 140; **190 of 373 together**, 226 with the self-test.
By class: dIceMng_c 13 / 18, EN_EATCOIN 7 / 13, the ? balloon 16 / 76, ENEMY_ICE 15 / 33, FAR_BG
41 / 52, daIce_c 57 / 146, LASTACTOR 6 / 6, MASK 19 / 29 (before the self-test).

**Register verify** (`RT_GM_VERIFY_REGS=1`, 141 functions reached by the runs above; 49 left out:
the builds, constructors, destructors, creates, doDeletes, static inits, and what creates, deletes,
allocates, registers or releases):
- ice in 1-1: 122 reached, 590,198 calls, 109 clean; the run stops at field 6,469 with "call to
  00000000" (the double run of dLastActor_c's execute and the ice's creation - the same input in
  count mode and in the strict A/B runs to its end);
- the spawns: 89 reached, 1,211,984 calls, 75 clean.

The differences are the double run (the PowerPC version runs first; the native one sees what it
left), all in functions the strict A/B above runs identical: FAR_BG's scroll / position updates
(fb_80118a20's ps1, fb_80116050's CR, fb_801183b0's f8, fb_80118860's r4, fb_80119c50's and
fb_execute's poll counts, fb_80116110's byte at + 0x658), LASTACTOR's execute (r8), the draws' CR
(the draw entries the first run registered: ec_draw, ic_draw, ei_draw), counters stepped twice
(daIce_c's byte at + 0x87 / + 0x6AF: ic_801221a0, ic_80122150, ic_80122140, ic_8011c040), the
manager's initialize (its loop's polls), the balloon's state checks after its execute (hb_execute's
+ 0x5F4, hb_80113790's r3) and daIce_c's execute (+ 0x158).

**Self-test** `RT_GM_SELFTEST=actorsice` (57 functions x 300 rounds on a random scratch object - the
empty and constant virtuals, the doDeletes, the empty states, setSomething; run once from
dLastActor_c's execute, inert without the variable): 17,100 calls, 0 different.

**Checks:** `tools/gm_check_frames.py` and `tools/check_jumptables.py` clean.

## CHANGELOG draft

- **The ice and some stage actors are native (stage 6, dol-actors-ice).** The enemies' freeze manager
  (dIceMng_c / freezeMgr_c), the ice around a frozen enemy (ENEMY_ICE), the ice block it leaves
  (daIce_c: carried, thrown, floating, sinking, melting), the ? balloon, the eat-coin, the
  far background, the light mask and the scene's last actor - 373 functions of the main program in
  runtime/gm_d_actors_ice.c, all recompiled only before - now run as structured C, register-exact.
  Checked against the original code: strict A/B identical over the stock inputs, the goal, Roy's
  castle, the tower, iceballs at 1-1's enemies (RT_TEST_POWERUP=6) and the six actors spawned in a
  course; register verify, self-test `actorsice`.

## docs/DECOMP.md row

| dol-actors-ice: dIceMng_c / freezeMgr_c, daEnEatCoin_c, daEnHatenaBalloon_c, daEnemyIce_c, daFarBg_c, daIce_c, dLastActor_c, daMask_c (main program 0x800B8440-0x800B904F, 0x8010F860-0x8011A40F, 0x8011B500-0x801232AF, 0x80124C00-0x8012650F; 373 recompiled only) | gm_d_actors_ice.c | 373 | track B, register-exact, structured; strict A/B identical (ice power-up, spawns, the stock presets), register verify, count reach 190 / 226 with the self-test, self-test actorsice | **on** | 2026-12-16 (dol-actors-ice) |

## Open items

1. Not reached by a game run (183): most of the ? balloon (its flight, escape, hip-attack and search
   states: no course places it), daIce_c's water / lava / poison states, throwing and its pieces,
   the eat-coin's eat-out, the mask's other shapes, the destructors and static inits not run. They
   have the strict A/B only where a run reaches them.
2. daIce_c's (19) and the balloon's (6) states are not named; 311 functions named by address.
3. Worth knowing: in the register verify the ice run stops at field 6,469 (double run, see above);
   dol-yoshi's open item 2 (its Ice "moves" run's crash in m3d::mdl_c::calcWorld) was not reproduced
   by these runs.
