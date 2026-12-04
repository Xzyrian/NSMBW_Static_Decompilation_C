# HANDOFF: stage 6, wm-map-sub (d_basesNP: daWmMap_c, daWmSubPlayer_c and their units)

Branch `stage6/wm-map-sub`, **stacked on `stage6/wm-player`** (itself on `stage6/wm-dol-actors`;
merge those first - this branch also switches gm_da_wm_player.c's calls into the shared player
code to their `hle_` entries). main_working was still 73d8458 at the push. What is in it, how it
was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited here). The row
in ASSIGNMENTS.md was open; the user asked for more decompiling.

## What the range is

The row named daWmMap_c (~0x808E2260) and daWmSubPlayer_c / NodeTrail_c (~0x808EB230). Their units,
by the module's .ctors entries (each unit's static init, then its 28-byte static destroy):

| unit (linked) | classes (profile) | functions | file |
|---|---|---|---|
| 0x808DE630-0x808E370C (static init 0x808E3660, destroy 0x808E36F0) | daWmManta_c (WM_MANTA, 552 bytes, vtable 0x80984630; 0x808DE630-0x808DEB8F) and **daWmMap_c** (WM_MAP, 0x6C510 bytes, vtable 0x80984938; 0x808DEB90-) | 87 (15 + 72) | gm_da_wm_map.c (new) |
| 0x808E8770-0x808EF8DC (static init 0x808EF830, destroy 0x808EF8C0) | daWmStop_c (WM_STOP, 352 bytes, vtable 0x809857E8; 0x808E8770-0x808E8AAF), **daWmSubPlayer_c** (WM_SUBPLAYER, 792 bytes, vtable 0x80985BA8; 0x808E8AB0-0x808EB7DF) and the players' shared code after it (0x808EB7E0-: the walk along the route's nodes and its ring buffer - the row's NodeTrail_c -, GetActorType of both players' vtables, the model data's tests) | 117 | gm_da_wm_subplayer.c (new) |

**204 functions**, all native and register-exact. The classes were told apart by the profiles
(dProf_getName's table at 0x80320840 and the profile list of d_profileNP: WM_MANTA, WM_MAP, WM_STOP,
WM_SUBPLAYER point at their build functions) and the vtables. daWmSubPlayer_c has daWmPlayer_c's
own virtual slots (+ 0x88 .. + 0x9C from its vtable's start: its own three, the DOL's demo start /
step and course-type test, gm_wm_path.c), and the shared GetActorType (0x808EF680) is in both
players' vtables. The units between them (0x808E3710-0x808E876F: WM_NOTE, WM_PEACH, WM_PEACH_CASTLE,
WM_SANDPILLAR, WM_START ...) are not in the row and not here.

No upstream source: named by the profiles, the vtables (build, constructor, destructor, create,
execute, draw, doDelete, processCutsceneCommand, GetActorType, the own virtuals), daWmMap_c's
table of three member functions (0x809849A8), and by use where clear (52 of 204 named; the rest
`<class>_<module offset>` "(by use)").

**How they were written:** the same pipeline as wm-player (convert, check the stack accesses -
here two real locals, fn_2_1812D0's r30 / r31 stored to sp + 80 / 84 for a call by address, kept;
the rest early restores -, structure, name). The structuring script grew one rule (a jump out of
several nested loops / switches: a flag, a break per level and `if (flag) break;` after each), and
**a bug in it was found and fixed here**: inlining a short tail after a label also ran inside
nested blocks, where the tail does not end the function, and added a `return` - it turned
daWmMap_c's 0x808E1400 (the courses' clear marks over all maps) into an early return; the strict
A/B showed it at field 1,547 (the world map's load) and a bisection found the function. Re-running
the fixed script over wm-dol-actors' and wm-player's bodies changes nothing they ship (the only
differences are functions written by hand there, or an equivalent flag form). **No PowerPC-branch
gotos remain.**

## Functions moved

**gm_da_wm_map.c** (87; 42 from gm_bs_bases.c, 45 recompiled only): ma_build 0x808DE630*, ma_170eb0 0x808DE660*, ma_dtor 0x808DE6E0*, ma_create 0x808DE790*, ma_execute 0x808DE800*, ma_draw 0x808DE890*, ma_doDelete 0x808DE8C0*, ma_171120 0x808DE8D0*, ma_1711d0 0x808DE980*, ma_171290 0x808DEA40*, ma_1712b0 0x808DEA60*, ma_1712c0 0x808DEA70*, ma_processCutsceneCommand 0x808DEA80*, ma_1712e8 0x808DEA98*, ma_1712f0 0x808DEAA0, ma_1713d0 0x808DEB80, mp_build 0x808DEB90, mp_ctor 0x808DEBD0, mp_1714d0 0x808DEC80, mp_1715d0 0x808DED80, mp_171620 0x808DEDD0*, mp_mf2 0x808DEE30*, mp_1716c0 0x808DEE70, mp_1716e0 0x808DEE90, mp_171740 0x808DEEF0, mp_mf1 0x808DEF00, mp_mf0 0x808DEF40, mp_dtor 0x808DEFB0, mp_create 0x808DF0A0, mp_execute 0x808DF3B0, mp_draw 0x808DF430, mp_doDelete 0x808DF480, mp_clear13176 0x808DF490, mp_171cf0 0x808DF4A0, mp_set13176 0x808DF4B0, mp_171d10 0x808DF4C0, mp_172060 0x808DF810*, mp_172160 0x808DF910, mp_1721e0 0x808DF990, mp_172250 0x808DFA00, mp_1726b0 0x808DFE60*, mp_1729b0 0x808E0160*, mp_172ab0 0x808E0260*, mp_172c10 0x808E03C0*, mp_172c60 0x808E0410*, mp_clearTable 0x808E0420*, mp_172d40 0x808E04F0*, mp_172d90 0x808E0540*, mp_172fc0 0x808E0770*, mp_173000 0x808E07B0*, mp_173080 0x808E0830*, mp_1730c0 0x808E0870*, mp_1730e0 0x808E0890*, mp_1730f0 0x808E08A0*, mp_173920 0x808E10D0*, mp_173940 0x808E10F0*, mp_1739b0 0x808E1160, mp_173a90 0x808E1240*, mp_173b80 0x808E1330*, mp_173c50 0x808E1400, mp_173dd0 0x808E1580, mp_173f70 0x808E1720, mp_173fb0 0x808E1760*, mp_174630 0x808E1DE0, mp_174760 0x808E1F10, mp_174940 0x808E20F0, mp_174ab0 0x808E2260*, mp_174be0 0x808E2390*, mp_174cd0 0x808E2480, mp_174e80 0x808E2630, mp_174f10 0x808E26C0, mp_174f60 0x808E2710, mp_174fe0 0x808E2790, mp_175030 0x808E27E0, mp_175070 0x808E2820*, mp_1753b0 0x808E2B60*, mp_175420 0x808E2BD0*, mp_175540 0x808E2CF0*, mp_175610 0x808E2DC0, mp_1756e0 0x808E2E90, mp_175740 0x808E2EF0*, mp_1757b0 0x808E2F60, mp_1759c0 0x808E3170, mp_175a90 0x808E3240, mp_175be0 0x808E3390*, mp_sinit 0x808E3660, mp_destroy 0x808E36F0*

**gm_da_wm_subplayer.c** (117; 15 from gm_bs_bases.c, 102 recompiled only): st_build 0x808E8770*, st_17aff0 0x808E87A0*, st_dtor 0x808E87F0*, st_create 0x808E8870*, st_execute 0x808E88D0*, st_draw 0x808E8900*, st_doDelete 0x808E8930*, st_17b190 0x808E8940*, st_17b240 0x808E89F0*, st_GetActorType 0x808E8AA0*, sp_build 0x808E8AB0, sp_processCutsceneCommand 0x808E8AE0*, sp_17c320 0x808E9AD0*, sp_17c550 0x808E9D00*, sp_vf88 0x808EA0A0*, sp_vf8C 0x808EA340*, sp_17cc60 0x808EA410*, sp_17cd00 0x808EA4B0*, sp_17cdb0 0x808EA560*, sp_17ce40 0x808EA5F0*, sp_17cec0 0x808EA670*, sp_17d050 0x808EA800*, sp_17d110 0x808EA8C0*, sp_17d220 0x808EA9D0*, sp_17d460 0x808EAC10*, sp_17d540 0x808EACF0*, sp_17d550 0x808EAD00*, sp_17d560 0x808EAD10*, sp_17d690 0x808EAE40*, sp_vf98 0x808EAFD0*, sp_17d840 0x808EAFF0, sp_17d8c0 0x808EB070*, sp_17d940 0x808EB0F0*, sp_dtor 0x808EB170, sp_create 0x808EB230*, sp_execute 0x808EB310, sp_draw 0x808EB6C0*, sp_doDelete 0x808EB730, pb_17e030 0x808EB7E0*, pb_17e130 0x808EB8E0, pb_17e2f0 0x808EBAA0, pb_17e450 0x808EBC00, pb_17e4c0 0x808EBC70*, pb_17e560 0x808EBD10, pb_17e5b0 0x808EBD60*, pb_17e640 0x808EBDF0*, pb_17e790 0x808EBF40*, pb_17e8b0 0x808EC060*, pb_17e910 0x808EC0C0*, pb_17ecc0 0x808EC470*, pb_17ed80 0x808EC530*, pb_17efa0 0x808EC750*, pb_17f070 0x808EC820*, pb_17f150 0x808EC900*, pb_17f200 0x808EC9B0*, pb_17f2a0 0x808ECA50*, pb_setState10 0x808ECA70*, pb_17f2e0 0x808ECA90*, pb_17f380 0x808ECB30*, pb_17f490 0x808ECC40*, pb_17f550 0x808ECD00*, pb_17f6c0 0x808ECE70*, pb_17f710 0x808ECEC0*, pb_17f7f0 0x808ECFA0*, pb_17f8f0 0x808ED0A0*, pb_17fa00 0x808ED1B0*, pb_17fa40 0x808ED1F0*, pb_setState12 0x808ED3E0*, pb_17fc50 0x808ED400*, pb_17fc60 0x808ED410*, pb_17fcb0 0x808ED460*, pb_17fef0 0x808ED6A0*, pb_180070 0x808ED820*, pb_1803f0 0x808EDBA0*, pb_1804a0 0x808EDC50*, pb_180590 0x808EDD40*, pb_1806c0 0x808EDE70*, pb_180920 0x808EE0D0*, pb_180970 0x808EE120*, pb_firstOn 0x808EE210*, pb_180a90 0x808EE240, pb_180ab0 0x808EE260, pb_180be0 0x808EE390*, pb_180d00 0x808EE4B0*, pb_180e30 0x808EE5E0, pb_180e80 0x808EE630*, pb_181090 0x808EE840*, pb_1810a0 0x808EE850*, pb_1810b0 0x808EE860*, pb_1811b0 0x808EE960*, pb_1811c0 0x808EE970*, pb_181210 0x808EE9C0*, pb_181260 0x808EEA10*, pb_1812d0 0x808EEA80*, pb_181590 0x808EED40*, pb_181760 0x808EEF10*, pb_1817d0 0x808EEF80*, pb_181830 0x808EEFE0*, pb_181890 0x808EF040*, pb_isProc5 0x808EF1D0*, pb_181a40 0x808EF1F0*, pb_isWorld 0x808EF2C0*, pb_isStar 0x808EF2E0*, pb_181b60 0x808EF310*, pb_181b70 0x808EF320*, pb_181b90 0x808EF340*, pb_181bf0 0x808EF3A0*, pb_181c90 0x808EF440*, pb_GetActorType 0x808EF680, nt_push 0x808EF690*, nt_pop 0x808EF6E0*, pb_newArray 0x808EF740*, pb_newArrayHeap 0x808EF790*, pb_182060 0x808EF810, pb_182070 0x808EF820*, sp_sinit 0x808EF830, sp_destroy 0x808EF8C0*

(`*`: recompiled only - not in gm_bs_bases.c, now listed.)

## Shared-file changes

- `runtime/gm_bs_bases.c`: the 57 functions' static bodies and E() lines removed.
- `runtime/hle_funcs.txt`: the 57 names removed from gm_bs_bases.c's section; a new commented
  section at the end, 204 names.
- `runtime/gm_da_wm_player.c` (wm-player's): its calls by plain (address-suffixed) symbol to the
  newly listed shared player functions (0x808EF2C0, 0x808EF320, 0x808ECA50, 0x808EBC70, ...) ->
  their `hle_` entries.
- `runtime/gm_wm_actors.h`: the declaration of gm_da_wm_subplayer.c's self-test.
- `build.py` / `build_linux_clang.sh`: `gm_da_wm_map`, `gm_da_wm_subplayer` added.
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run; the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 204>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (640 s) | 26,091 | 0 |
| s_stock_1-1 (300 s) | 12,665 | 0 |
| d_no_input (300 s) | 14,374 | 0 |
| the goal recipe (420 s) | 18,534 | 0 |

**Register verify** (`RT_GM_VERIFY=<173> RT_GM_VERIFY_REGS=1`, s_stock_quicksave; left out the
build functions, the constructors (daWmManta_c 0x808DE660, daWmStop_c 0x808E87A0, daWmSubPlayer_c
0x808EAFF0 and the member objects' constructors / destructors 0x808DEC80 - 0x808DEF40,
0x808EB070, 0x808EB0F0), the destructors, daWmMap_c::create and daWmSubPlayer_c::create,
daWmSubPlayer_c::doDelete, the model allocation 0x808EB7E0, the two operator new[]s, the static
inits / destroys - a first run with the constructors in hung the world map's load: constructing
an actor twice registers it twice): 54 of the 173 reached, **502,239 calls; 44 functions clean (461,636
calls)**, 10 with differences, all of the double run:
- **r6 / r3 after the shared walk code** (0x808EB8E0, 0x808EBAA0, 0x808EBC00, 0x808EBD10): random
  values - they call the game's random float (fn_800B2F10, the RNG at r13 - 22332), which the
  PowerPC run has already advanced; the leftover RNG state in r6 differs;
- **daWmMap_c::draw's r4** (0x10 vs 0x0E on every call): left by the map model's draw
  (fn_800F2470 / fn_800EFE10), which registers draw entries the first run already added;
- **daWmMap_c::execute** (every call: a flag byte + 0x2A9 = 0x40 in the second run): set by the
  map model's update / the current member function (`__ptmf_scall`) when it finds its animation
  already advanced by the first run;
- **poll counts** of the map's long node / model walks (0x808DFE60, 0x808E1760, 0x808E1DE0,
  0x808E1F10, and 0x808EBAA0 of the shared code): differences of a few dozen to a few hundred out of 2,000-17,000
  in both directions - the other threads' polls during the long calls (the same as wm-player's).
The strict A/B (no double run) is identical on all four inputs.
Reached: daWmMap_c's load / update and 16 of the shared functions (daWmPlayer_c uses them);
**not reached** (119): daWmSubPlayer_c / daWmStop_c (no other players and no stop point on World
1's single-player map), most of daWmManta_c (not on World 1), 58 of the shared walking functions
(the sub players' and the paths World 1 doesn't take), 23 of daWmMap_c's.

**Self-tests** (`RT_GM_SELFTEST=wmmap2,wmsub RT_GM_VERIFY_REGS=1`, s_stock_1-1, run once from
daWmMap_c::execute's first call): wmmap2 10 functions x 300 (the setters, the table clear, the
map's flag tests, the empty ones, over a scratch object), wmsub 17 x 300 (the ring buffer's push /
pop, the players' list walk, the state setters, the pair test, the model data's world / star tests
through a scratch model data, GetActorType, the empty ones): 27 functions, **8,100 verified calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: daWmMap_c and daWmSubPlayer_c (wm-map-sub)
**The world map actor and the other players are the game's own code** (204 functions of
d_basesNP: daWmMap_c with daWmManta_c in its unit, gm_da_wm_map.c; daWmSubPlayer_c with daWmStop_c
and the players' shared walking code, gm_da_wm_subplayer.c). Register-exact and structured, by
the same scripts as wm-player; 57 functions moved out of gm_bs_bases.c. A bug in the structuring
script (a tail inlined into a nested block with a `return`) was found by the strict A/B and fixed;
the earlier branches' code is unaffected.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 204>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (26,091 / 12,665 / 14,374 / 18,534
fields); register verify 54 functions reached, 502,239 calls (44 clean; the rest RNG / draw-entry / poll double-run differences); self-tests wmmap2 / wmsub 27 functions, 8,100 calls, 0 different.

**Open:** names (most "by use"); the code World 1 with one player doesn't run (the sub players).

## docs/DECOMP.md table row (draft)

| daWmMap_c, daWmManta_c (REL), daWmSubPlayer_c, daWmStop_c, the map players' shared code | gm_da_wm_map.c, gm_da_wm_subplayer.c | 204 | d_basesNP 0x808DE630-0x808E370C, 0x808E8770-0x808EF8DC | stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-tests wmmap2 / wmsub; structured |

## Open items

1. **Names**: 152 of the 204 keep `<class>_<module offset>` "(by use)".
2. 119 of the verified list are reached by no input: daWmSubPlayer_c and daWmStop_c need
   other players / a stop point (a 2-4 player world map: the inputs are single-player), daWmManta_c
   another world's map. The self-tests cover the pure ones; the rest has the structuring's checks
   only. A multi-player input (more remotes in the A/B inputs) would reach the sub players.
3. The units between 0x808E3710 and 0x808E876F (WM_NOTE, WM_PEACH, WM_PEACH_CASTLE, WM_SANDPILLAR,
   WM_START, ...) are the next world-map REL classes; not assigned yet.
