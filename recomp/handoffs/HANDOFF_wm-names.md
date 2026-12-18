# HANDOFF: stage 6, wm-names (a naming pass over the world map's REL players and map)

Branch `stage6/wm-names`, from main_working 6aefd7f (still the latest at the push).
**Names and comments only: the three objects' code is byte-identical to main_working's** (the
.text and .rodata sections and the relocations of gm_da_wm_map.o, gm_da_wm_player.o and
gm_da_wm_subplayer.o compared after building both). No hle_funcs.txt / build change, no function
moved; the exported names (`fn_2_...`, hle_funcs.txt) are untouched - only the static ones.

## What changed

| file | functions renamed | "probably" | fields named (uses) |
|---|---|---|---|
| gm_da_wm_map.c (daWmMap_c, daWmManta_c) | 70 | 16 | 21 (205) |
| gm_da_wm_player.c (daWmPlayer_c) | 104 | 62 | 40 (664) |
| gm_da_wm_subplayer.c (daWmSubPlayer_c, daWmStop_c, the players' shared code) | 87 | 27 | 28 (531) |

**Functions.** Every placeholder (`mp_1726b0`, `wp_19a810`, `pb_17e2f0`, `ma_170eb0`, the `mp_mf0..2`
table entries ...) has a name and its comment says what it does. Names from NSMBW-Decomp where it has
one (daWmMap_c::GetCurrentWorld; dWmConnect_c / dCsvData_c / dWmMapModel_c for the members), the
rest by use: the constructors and destructors of the members (dWmMapModel_c, dCsvData_c,
dWmConnect_c and its points), the modes and procs by their tables (daWmMap_c's two modes,
daWmManta_c's state, daWmSubPlayer_c's procs 0 - 12 from the table at 0x8093CC98 + 192, daWmPlayer_c's
pad directions), the point / link queries (mp_neighbourIndex, mp_linkAction, mp_isLinkOpen ...), the
actors created from the map's nodes (the object table at 0x8093CA50, the decorations at 0x8093CAA8),
the route opening after a clear, the sub players' follow (the trail, the gaps, the procs).
A comment that starts **"probably"** is a reading of the function's calls, data and fields, not of
every branch (105 of the 261) - a later reader should trust those less; the rest were read.

**Fields.** The main this-fields as #defines, a block at the top of each file:
dBaseActor_c / dWmDemoActor_c's as gm_wm_demo_actor.c names them (AC_POS, AC_SCALE, AC_ANG_Y,
AC_SPEED_F, DA_CUT_END ...), daWmMap_c's (MP_MODE, MP_WORLD, MP_CUR_IDX - NSMBW-Decomp's currIdx -,
MP_MAP_COUNT, the opening's name lists MP_OPEN_A / B / C with NL_COUNT / NL_CUR), the players' list
(PL_ON, PL_NEXT, PL_PREV, PL_WALKING), daWmPlayer_c's (WP_PROC, WP_POINT, WP_NEXT_POINT, WP_DIR,
WP_PAD, WP_MODE, WP_WALK_KIND, WP_MDL_MNG ...) and daWmSubPlayer_c's (SP_PROC, SP_POINT,
SP_NEXT_POINT, SP_LAST_POINT, SP_WALK_KIND, SP_TRAIL ...). They were put in by a script that only
replaces `R(k) + offset` in a method where R(k) certainly holds `this` (R(3) before its first change,
or a callee-saved register set once from it), so a field of another object never gets the name;
fields not certain stay numeric. The file headers say how the names were made.

## Verification

The objects compared as above (byte-identical code). Strict A/B anyway - native vs
`RT_GM_VERIFY=orig:<all 845 world-map natives>`, the common environment, a fresh nand/ per run:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (300 s) | 18,630 | 0 |
| s_stock_1-1 (300 s) | 17,305 | 0 |
| d_no_input (300 s) | 19,415 | 0 |
| the goal recipe (420 s) | 23,824 | 0 |

## CHANGELOG entry (draft)

### Stage 6: the world map's REL players and map named (wm-names)
The 261 placeholder-named functions of gm_da_wm_map.c, gm_da_wm_player.c and gm_da_wm_subplayer.c
have names and comments (by use, NSMBW-Decomp's where it has one; "probably" where only the calls
were read), and their main fields are named #defines. Code unchanged (the objects are byte-identical).

## DECOMP.md row (draft)

| wm-names | gm_da_wm_map.c, gm_da_wm_player.c, gm_da_wm_subplayer.c: 261 functions and the main fields named | names only, object code identical; strict A/B identical |

## Open items

1. The 105 "probably" names: a reading of each body would confirm or correct them (daWmPlayer_c's
   cutscene helpers and walk logic are the least read).
2. daWmMap_c's members that are offsets from `0x60000` / `0x70000` (dWmConnect_c at + 0x5C7F4, the
   clip nodes at + 0x6C450 ..) and the map's fields reached through `daWmMap_c::m_instance` from the
   player code stay numeric - the script names only fields reached through `this`.
3. gm_da_wm_player.c's and gm_da_wm_subplayer.c's other numeric fields (+ 668, + 704, + 736, + 756
   ...) need a reading of their writers.
