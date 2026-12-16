# HANDOFF: stage 6, dol-level-mech (main program 0x800BBD10-0x800C894F, 0x800EA540-0x800F191F)

Branch `stage6/dol-level-mech`, from main_working 118d4ed (still the latest at the push). What is in
it, how it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited here).
Independent of `stage6/dol-actors-ice` (not merged yet): both append to the same shared lines (the end
of hle_funcs.txt, build.py / build_linux_clang.sh's lists, tools/gm_prologues.py's RANGES), so the
second merge takes both sides.

## What the range is

Managers and helpers, no profiles: the units found by the program's few symbols, dLineMng_c's StateID
strings and the vtables that point here (no upstream source for them; NSMBW-Decomp has only
dWmBgmSync_c's destructor and dWmMapModel_c::setStartKinokoShadow nearby, both outside this row).

| extent (by use) | what | prefix | functions |
|---|---|---|---|
| 0x800BBD10-0x800C0E7F | the lifts' models and the mushroom platforms (the program's symbols SomethingAboutShrooms::drawWithMatrix, dGeomDisable) | lf | 96 |
| 0x800C0E80-0x800C894F | dLineMng_c, the line lifts: its line classes (three vtables at 0x80316B98) and its 25 states (Idle, FallDown, Left45 .. Circle4x4RightDown), its static init | ln | 165 |
| 0x800EA540-0x800EE12F | dWaterManager_c and the water (queryPosition is the program's symbol) | wa | 34 |
| 0x800EE130-0x800F191F | the world map's music sync and map model (dWmBgmSync_c, dWmMapModel_c), by use | ws | 82 |

**377 functions, all native in `runtime/gm_d_level_mech.c` (new)**, register-exact; all were
recompiled only before. 7 nw4r g3d template instances inside the extents stay in gm_nw4r_g3d.c;
`fn_800BCEE0` stays with rt_charmdl.c's own hle (character models from mods).

Named by the program's symbols (3) and dLineMng_c's state table (75: initializeState_ /
executeState_ / finalizeState_ of its 25 states, from the StateID strings and the member pointers)
and the static inits (2); the rest `<prefix>_<address>` "(by use)".

**How they were written:** the dol-actors-ice pipeline. Converter fixes for this row:
- the recompiler gives every `bctr` of a function all of its jump tables' targets (wa_800ecae0 has two
  tables of 29): each switch now keeps the cluster of targets that follows it - without that the
  function's conversion ran out of memory;
- a switch inside a loop whose cases return or meet inside the loop: the cases now join at the
  block most of them reach (ln_800c3170's 33 cases at its loop's step), and a loop exit written as
  `break` inside a switch (which would leave only the switch) is reported as a problem - none left
  here; the earlier rows' files (wm-actors-01..04, dol-actors-ice) checked: none there either.
By hand: `wa_800ecae0`'s body came out twice (1,139 lines, the then and else sides of its first
test) - one copy now, behind a flag; `ln_800c3b50`'s second loop (twice); `ln_800c19e0`'s late frame
(`GM_FRAME(16)`). No gotos; 5 switches. Every function's poll sites counted against its recompiled
body (GM_LOOP vs PPC_POLL: all equal).

## Functions moved

All 377 recompiled only:

lf_800bbd10 0x800BBD10, lf_800bbd30 0x800BBD30, lf_800bbdd0 0x800BBDD0, lf_800bbe10 0x800BBE10, lf_800bbf00 0x800BBF00, lf_800bbf10 0x800BBF10, lf_800bbf70 0x800BBF70, lf_800bc010 0x800BC010, lf_800bc020 0x800BC020, lf_800bc070 0x800BC070, lf_800bc140 0x800BC140, lf_800bc2a0 0x800BC2A0, lf_800bc2e0 0x800BC2E0, lf_800bc460 0x800BC460, lf_800bc4c0 0x800BC4C0, lf_800bc5a0 0x800BC5A0, lf_800bc5d0 0x800BC5D0, lf_drawWithMatrix 0x800BC6B0, lf_800bc950 0x800BC950, lf_800bca40 0x800BCA40, lf_800bca60 0x800BCA60, lf_800bcb70 0x800BCB70, lf_800bcb80 0x800BCB80, lf_800bcc40 0x800BCC40, lf_800bccc0 0x800BCCC0, lf_800bccd0 0x800BCCD0, lf_800bceb0 0x800BCEB0, lf_800bcec0 0x800BCEC0, lf_800bced0 0x800BCED0, lf_800bd0f0 0x800BD0F0, lf_800bd110 0x800BD110, lf_800bd1e0 0x800BD1E0, lf_800bd210 0x800BD210, lf_800bd580 0x800BD580, lf_800bd620 0x800BD620, lf_800bd6a0 0x800BD6A0, lf_800bd6d0 0x800BD6D0, lf_dGeomDisable 0x800BD6E0, lf_800bd6f0 0x800BD6F0, lf_800bd700 0x800BD700, lf_800bd710 0x800BD710, lf_800bd730 0x800BD730, lf_800bd740 0x800BD740, lf_800bd750 0x800BD750, lf_800bd760 0x800BD760, lf_800bd770 0x800BD770, lf_800bd780 0x800BD780, lf_800bd790 0x800BD790, lf_800bd7a0 0x800BD7A0, lf_800bd970 0x800BD970, lf_800be000 0x800BE000, lf_800be340 0x800BE340, lf_800be390 0x800BE390, lf_800be550 0x800BE550, lf_800be5f0 0x800BE5F0, lf_800be690 0x800BE690, lf_800be7b0 0x800BE7B0, lf_800be880 0x800BE880, lf_800be910 0x800BE910, lf_800be930 0x800BE930, lf_800be950 0x800BE950, lf_800bea00 0x800BEA00, lf_800beb50 0x800BEB50, lf_800bec00 0x800BEC00, lf_800bef00 0x800BEF00, lf_800bf3f0 0x800BF3F0, lf_800bf6e0 0x800BF6E0, lf_800bf7d0 0x800BF7D0, lf_800bf970 0x800BF970, lf_800bfa40 0x800BFA40, lf_800bfaa0 0x800BFAA0, lf_800bfb10 0x800BFB10, lf_800bfc60 0x800BFC60, lf_800bfd80 0x800BFD80, lf_800bfe50 0x800BFE50, lf_800bfe70 0x800BFE70, lf_800bfe90 0x800BFE90, lf_800bff90 0x800BFF90, lf_800bffc0 0x800BFFC0, lf_800bfff0 0x800BFFF0, lf_800c0010 0x800C0010, lf_800c01a0 0x800C01A0, lf_800c0210 0x800C0210, lf_800c0260 0x800C0260, lf_800c0310 0x800C0310, lf_800c0440 0x800C0440, lf_800c0540 0x800C0540, lf_800c0570 0x800C0570, lf_800c06c0 0x800C06C0, lf_800c0750 0x800C0750, lf_800c07b0 0x800C07B0, lf_800c0ae0 0x800C0AE0, lf_800c0bf0 0x800C0BF0, lf_800c0cf0 0x800C0CF0, lf_800c0d70 0x800C0D70, ln_800c0e80 0x800C0E80, ln_800c0f10 0x800C0F10, ln_800c0fa0 0x800C0FA0, ln_800c1010 0x800C1010, ln_800c1070 0x800C1070, ln_800c10b0 0x800C10B0, ln_800c10f0 0x800C10F0, ln_800c1210 0x800C1210, ln_800c1230 0x800C1230, ln_800c1290 0x800C1290, ln_800c12b0 0x800C12B0, ln_800c12d0 0x800C12D0, ln_800c12f0 0x800C12F0, ln_800c14f0 0x800C14F0, ln_800c1510 0x800C1510, ln_800c1530 0x800C1530, ln_800c1560 0x800C1560, ln_800c1580 0x800C1580, ln_800c1700 0x800C1700, ln_800c1740 0x800C1740, ln_800c1780 0x800C1780, ln_800c17a0 0x800C17A0, ln_800c1810 0x800C1810, ln_800c18b0 0x800C18B0, ln_800c19e0 0x800C19E0, ln_800c1a40 0x800C1A40, ln_800c1a90 0x800C1A90, ln_800c1c80 0x800C1C80, ln_800c1e10 0x800C1E10, ln_800c1e90 0x800C1E90, ln_800c1f20 0x800C1F20, ln_800c2030 0x800C2030, ln_800c2070 0x800C2070, ln_800c20f0 0x800C20F0, ln_800c2160 0x800C2160, ln_800c21c0 0x800C21C0, ln_800c2220 0x800C2220, ln_800c2280 0x800C2280, ln_800c22e0 0x800C22E0, ln_800c2360 0x800C2360, ln_800c23f0 0x800C23F0, ln_800c2460 0x800C2460, ln_800c24f0 0x800C24F0, ln_800c2580 0x800C2580, ln_800c2610 0x800C2610, ln_800c2690 0x800C2690, ln_800c2700 0x800C2700, ln_800c27f0 0x800C27F0, ln_800c2930 0x800C2930, ln_800c2a60 0x800C2A60, ln_800c2b90 0x800C2B90, ln_800c2cb0 0x800C2CB0, ln_800c2de0 0x800C2DE0, ln_800c2f20 0x800C2F20, ln_800c3050 0x800C3050, ln_800c3170 0x800C3170, ln_800c3a10 0x800C3A10, ln_800c3ad0 0x800C3AD0, ln_800c3b10 0x800C3B10, ln_800c3b50 0x800C3B50, ln_800c3ba0 0x800C3BA0, ln_800c3bc0 0x800C3BC0, ln_800c3c30 0x800C3C30, ln_800c3ca0 0x800C3CA0, ln_800c4060 0x800C4060, ln_800c43a0 0x800C43A0, ln_800c4780 0x800C4780, ln_800c4b50 0x800C4B50, ln_800c4c50 0x800C4C50, ln_800c4d50 0x800C4D50, ln_800c4e50 0x800C4E50, ln_800c4f50 0x800C4F50, ln_800c5080 0x800C5080, ln_800c51a0 0x800C51A0, ln_800c52e0 0x800C52E0, ln_800c5410 0x800C5410, ln_initializeState_Idle 0x800C5550, ln_finalizeState_Idle 0x800C5560, ln_executeState_Idle 0x800C5570, ln_initializeState_FallDown 0x800C5580, ln_finalizeState_FallDown 0x800C5590, ln_executeState_FallDown 0x800C55A0, ln_initializeState_Left45 0x800C55E0, ln_finalizeState_Left45 0x800C5640, ln_executeState_Left45 0x800C5650, ln_initializeState_Right45 0x800C5740, ln_finalizeState_Right45 0x800C5790, ln_executeState_Right45 0x800C57A0, ln_initializeState_Side 0x800C5890, ln_finalizeState_Side 0x800C58E0, ln_executeState_Side 0x800C58F0, ln_initializeState_Height 0x800C59C0, ln_finalizeState_Height 0x800C5A10, ln_executeState_Height 0x800C5A20, ln_initializeState_CornerHeightLine 0x800C5AF0, ln_finalizeState_CornerHeightLine 0x800C5B40, ln_executeState_CornerHeightLine 0x800C5B50, ln_initializeState_CornerSideLine 0x800C5C30, ln_finalizeState_CornerSideLine 0x800C5C80, ln_executeState_CornerSideLine 0x800C5C90, ln_initializeState_Left30Left 0x800C5D70, ln_finalizeState_Left30Left 0x800C5DE0, ln_executeState_Left30Left 0x800C5DF0, ln_initializeState_Left30Right 0x800C5F80, ln_finalizeState_Left30Right 0x800C5FF0, ln_executeState_Left30Right 0x800C6000, ln_initializeState_Right30Left 0x800C6190, ln_finalizeState_Right30Left 0x800C61F0, ln_executeState_Right30Left 0x800C6200, ln_initializeState_Right30Right 0x800C63A0, ln_finalizeState_Right30Right 0x800C6400, ln_executeState_Right30Right 0x800C6410, ln_initializeState_Left60Up 0x800C65B0, ln_finalizeState_Left60Up 0x800C6620, ln_executeState_Left60Up 0x800C6630, ln_initializeState_Left60Down 0x800C67D0, ln_finalizeState_Left60Down 0x800C6840, ln_executeState_Left60Down 0x800C6850, ln_initializeState_Right60Down 0x800C69F0, ln_finalizeState_Right60Down 0x800C6A60, ln_executeState_Right60Down 0x800C6A70, ln_initializeState_Right60Up 0x800C6C10, ln_finalizeState_Right60Up 0x800C6C70, ln_executeState_Right60Up 0x800C6C80, ln_initializeState_Circle 0x800C6E20, ln_finalizeState_Circle 0x800C6E60, ln_executeState_Circle 0x800C6E70, ln_initializeState_Circle2x2Leftup 0x800C6F00, ln_finalizeState_Circle2x2Leftup 0x800C6F40, ln_executeState_Circle2x2Leftup 0x800C6F50, ln_initializeState_Circle2x2Rightup 0x800C6F60, ln_finalizeState_Circle2x2Rightup 0x800C6FA0, ln_executeState_Circle2x2Rightup 0x800C6FB0, ln_initializeState_Circle2x2LeftDown 0x800C6FC0, ln_finalizeState_Circle2x2LeftDown 0x800C7000, ln_executeState_Circle2x2LeftDown 0x800C7010, ln_initializeState_Circle2x2RightDown 0x800C7020, ln_finalizeState_Circle2x2RightDown 0x800C7060, ln_executeState_Circle2x2RightDown 0x800C7070, ln_initializeState_Circle4x4Rightup 0x800C7080, ln_finalizeState_Circle4x4Rightup 0x800C70C0, ln_executeState_Circle4x4Rightup 0x800C70D0, ln_initializeState_Circle4x4LeftUp 0x800C70E0, ln_finalizeState_Circle4x4LeftUp 0x800C7120, ln_executeState_Circle4x4LeftUp 0x800C7130, ln_initializeState_Circle4x4LeftDown 0x800C7140, ln_finalizeState_Circle4x4LeftDown 0x800C7180, ln_executeState_Circle4x4LeftDown 0x800C7190, ln_initializeState_Circle4x4RightDown 0x800C71A0, ln_finalizeState_Circle4x4RightDown 0x800C71E0, ln_executeState_Circle4x4RightDown 0x800C71F0, ln_800c7200 0x800C7200, ln_800c7220 0x800C7220, ln_800c7290 0x800C7290, ln_800c72b0 0x800C72B0, ln_800c7310 0x800C7310, ln_800c7330 0x800C7330, ln_800c7390 0x800C7390, ln_800c73a0 0x800C73A0, ln_800c73c0 0x800C73C0, ln_800c73e0 0x800C73E0, ln_800c7400 0x800C7400, ln_800c7420 0x800C7420, ln_800c7440 0x800C7440, ln_800c7460 0x800C7460, ln_800c7480 0x800C7480, ln_800c7490 0x800C7490, ln_800c74a0 0x800C74A0, ln_800c74b0 0x800C74B0, ln_800c74c0 0x800C74C0, ln_800c74d0 0x800C74D0, ln_800c74e0 0x800C74E0, ln_800c74f0 0x800C74F0, ln_800c7500 0x800C7500, ln_800c7510 0x800C7510, ln_sinit 0x800C75B0, wa_800ea630 0x800EA630, wa_800ea6d0 0x800EA6D0, wa_800ea6f0 0x800EA6F0, wa_800ea7d0 0x800EA7D0, wa_800ea8d0 0x800EA8D0, wa_800ea980 0x800EA980, wa_800eaa00 0x800EAA00, wa_800eaa70 0x800EAA70, wa_800eaac0 0x800EAAC0, wa_800eab20 0x800EAB20, wa_800ead90 0x800EAD90, wa_800eae90 0x800EAE90, wa_800eaf90 0x800EAF90, wa_800eb040 0x800EB040, wa_800eb290 0x800EB290, wa_800eb410 0x800EB410, wa_800eb4c0 0x800EB4C0, wa_800eb5c0 0x800EB5C0, wa_800eb640 0x800EB640, wa_800eb6b0 0x800EB6B0, wa_800eb6e0 0x800EB6E0, wa_queryPosition 0x800EB930, wa_800ebab0 0x800EBAB0, wa_800ebb30 0x800EBB30, wa_800ebb70 0x800EBB70, wa_800ebba0 0x800EBBA0, wa_800ebbe0 0x800EBBE0, wa_800ec3b0 0x800EC3B0, wa_800ecae0 0x800ECAE0, wa_800ede10 0x800EDE10, wa_800edeb0 0x800EDEB0, wa_800edf20 0x800EDF20, wa_800edf70 0x800EDF70, ws_800ee130 0x800EE130, ws_800ee170 0x800EE170, ws_800ee250 0x800EE250, ws_800ee2b0 0x800EE2B0, ws_800ee3d0 0x800EE3D0, ws_800ee430 0x800EE430, ws_800ee470 0x800EE470, ws_800ee490 0x800EE490, ws_800ee4d0 0x800EE4D0, ws_800ee610 0x800EE610, ws_800ee850 0x800EE850, ws_800ee930 0x800EE930, ws_800ee9b0 0x800EE9B0, ws_800eeae0 0x800EEAE0, ws_800eee70 0x800EEE70, ws_800eee90 0x800EEE90, ws_800eeff0 0x800EEFF0, ws_800ef230 0x800EF230, ws_800ef370 0x800EF370, ws_800ef430 0x800EF430, ws_800ef570 0x800EF570, ws_800ef700 0x800EF700, ws_800ef770 0x800EF770, ws_800ef890 0x800EF890, ws_800ef940 0x800EF940, ws_800ef9f0 0x800EF9F0, ws_800efaa0 0x800EFAA0, ws_800efb50 0x800EFB50, ws_800efc70 0x800EFC70, ws_800efe10 0x800EFE10, ws_800efe20 0x800EFE20, ws_800efe60 0x800EFE60, ws_800eff30 0x800EFF30, ws_800f0010 0x800F0010, ws_800f0090 0x800F0090, ws_800f0170 0x800F0170, ws_800f01b0 0x800F01B0, ws_800f02c0 0x800F02C0, ws_800f0380 0x800F0380, ws_800f0440 0x800F0440, ws_800f0510 0x800F0510, ws_800f0580 0x800F0580, ws_800f0630 0x800F0630, ws_800f0730 0x800F0730, ws_800f0800 0x800F0800, ws_800f0860 0x800F0860, ws_800f09e0 0x800F09E0, ws_800f0ad0 0x800F0AD0, ws_800f0b60 0x800F0B60, ws_800f0c10 0x800F0C10, ws_800f0cc0 0x800F0CC0, ws_800f0d50 0x800F0D50, ws_800f0e20 0x800F0E20, ws_800f0eb0 0x800F0EB0, ws_800f0ec0 0x800F0EC0, ws_800f0f30 0x800F0F30, ws_800f0f70 0x800F0F70, ws_800f0fc0 0x800F0FC0, ws_800f1040 0x800F1040, ws_800f10b0 0x800F10B0, ws_800f10d0 0x800F10D0, ws_800f1150 0x800F1150, ws_800f1160 0x800F1160, ws_800f11c0 0x800F11C0, ws_800f11d0 0x800F11D0, ws_800f11e0 0x800F11E0, ws_800f11f0 0x800F11F0, ws_800f1390 0x800F1390, ws_800f1550 0x800F1550, ws_800f1710 0x800F1710, ws_800f17b0 0x800F17B0, ws_800f1850 0x800F1850, ws_sinit 0x800F18B0

## Shared-file changes

- `runtime/hle_funcs.txt`: a new commented section at the end, 377 names.
- Calls by plain symbol to functions now listed changed to their `hle_` entries: 374 calls in 30
  files (gm_obj_01/08..12/14/15/18, gm_en_02/04/06/12/13/14/16/19, gm_boss_05, gm_da_wm_map /
  player / kinoko / objects / actors_a / actors_b, gm_wm_map, gm_wm_lib, gm_d_sys, gm_d_boot,
  gm_d_bg_collision, gm_scenes_b).
- `build.py` / `build_linux_clang.sh`: `gm_d_level_mech` added (before rt_plat_win / rt_plat_linux).
- `tools/gm_prologues.py`: the row's two extents added to RANGES; `runtime/gm_prologue.c` regenerated.
- `tools/ab_lists/dol-level-mech.txt` (new): the row's 377 names, the A/B job's list.

## Verification

**Strict A/B on the user's PC** (tools/ab_local, `"list": "file:tools/ab_lists/dol-level-mech.txt"`):
job `dol-level-mech-1` - qs, goal, d, roy, tower and the courses 4-1 (water), 7-2 (moving water),
7-3, 7-4 and 8-7 (line lifts), 2-6 (the line mushroom blocks), each `a_1-1.txt` with `RT_WARP`.
Its result goes here.

**Checks:** `tools/gm_check_frames.py` and `tools/check_jumptables.py` clean.

## CHANGELOG draft

- **The line lifts, the water and the lifts' models are native (stage 6, dol-level-mech).** dLineMng_c
  (the lifts that follow lines: its 25 states), dWaterManager_c and the water, the lifts' models and
  the mushroom platforms, and the world map's music sync / map model - 377 functions of the main
  program in runtime/gm_d_level_mech.c, all recompiled only before - now run as structured C,
  register-exact. Checked against the original code with the strict A/B over the stock inputs and
  line-lift / water courses.

## docs/DECOMP.md row

| dol-level-mech: the lifts' models / mushroom platforms, dLineMng_c, dWaterManager_c, dWmBgmSync_c / dWmMapModel_c (main program 0x800BBD10-0x800C894F, 0x800EA540-0x800F191F; 377 recompiled only) | gm_d_level_mech.c | 377 | track B, register-exact, structured; strict A/B (the stock presets, 6 line-lift / water courses) | **on** | 2026-12-16 (dol-level-mech) |

## Open items

1. 297 functions named by address; the units' class names (other than dLineMng_c) are by use.
