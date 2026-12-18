# HANDOFF: stage 6, wm-rel-objects (d_basesNP 0x808E3710-0x808E876F)

Branch `stage6/wm-rel-objects`, from main_working 6aefd7f (still the latest at the push). What is
in it, how it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited
here).

## What the range is

Seven units, one class each, found by the profile list (d_profileNP) and dProf_getName's names:

| unit (linked) | profile | class (named after it) | size | vtable |
|---|---|---|---|---|
| 0x808E3710-0x808E3DAC | WM_NOTE (662) | daWmNote_c, the note block | 456 | 0x80984A58 |
| 0x808E3DB0-0x808E444C | WM_PEACH (676) | daWmPeach_c, Peach | 604 | 0x80984B48 |
| 0x808E4450-0x808E4E0C | WM_PEACH_CASTLE (628) | daWmPeachCastle_c, Peach's castle | 700 | 0x80984D50 |
| 0x808E4E10-0x808E6AFC | WM_SANDPILLAR (680) | daWmSandPillar_c, the sand pillar | 1,288 | 0x80984F18 |
| 0x808E6B00-0x808E6F5C | WM_SINKSHIP (631) | daWmSinkShip_c, the sinking ship | 432 | 0x80985470 |
| 0x808E6F60-0x808E776C | WM_SMALLCLOUD (674) | daWmSmallCloud_c, the small cloud | 508 | 0x809855D8 |
| 0x808E7770-0x808E876C | WM_START (633) | daWmStart_c, the start point | 516 | 0x80985748 |

154 functions in the range; **149 native in gm_da_wm_objects.c (new)**, register-exact. The other
5 (0x808E6220, 0x808E6250, 0x808E6280 - the sand pillar's state IDs' vtable functions -,
0x808E6A10, 0x808E6A70) are gm_state_ids.c's and stay there. Each unit ends with its static init
and 28-byte static destroy.

No upstream source: the class names are made from the profiles. Named by the vtables (build,
create, doDelete, execute, draw, the destructor's slot, GetActorType, finalUpdate,
processCutsceneCommand, the classes' own virtuals at + 0x64 ..), the sand pillar's table of state
functions at 0x80985130 (9 states; by use the order there is finalize / execute / initialize: the
first of each three is empty, the third sets the state up) and the units' static inits / destroys -
97 of 149; the rest `<class>_<module offset>` "(by use)".

**How they were written:** the same pipeline as wm-map-sub (convert; the stack check finds only
early restores and the sand pillar's static init copying its table through r27 / r28 on the stack -
real locals, kept; structure: no gotos left after the script, none by hand; name). **No
PowerPC-branch gotos.**

## Functions moved

17 from gm_bs_bases.c (body, E() line, hle_funcs.txt line), 132 recompiled only (`*`):

nb_build 0x808E3710*, nb_175f90 0x808E3740*, nb_dtor 0x808E3790*, nb_create 0x808E3830*, nb_execute 0x808E3870*, nb_draw 0x808E38F0*, nb_doDelete 0x808E3930*, nb_176190 0x808E3940*, nb_176240 0x808E39F0*, nb_176270 0x808E3A20*, nb_processCutsceneCommand 0x808E3AD0*, nb_sinit 0x808E3D00, nb_destroy 0x808E3D90*, pc_build 0x808E3DB0*, pc_176630 0x808E3DE0*, pc_dtor 0x808E3E60*, pc_create 0x808E3F10*, pc_execute 0x808E3F90*, pc_draw 0x808E4040*, pc_doDelete 0x808E4070*, pc_1768d0 0x808E4080*, pc_176a30 0x808E41E0*, pc_176ae0 0x808E4290*, pc_176af0 0x808E42A0*, pc_176b00 0x808E42B0*, pc_processCutsceneCommand 0x808E42C0*, pc_176b60 0x808E4310*, pc_sinit 0x808E43A0, pc_destroy 0x808E4430*, pk_build 0x808E4450*, pk_176cd0 0x808E4480*, pk_dtor 0x808E4530*, pk_create 0x808E45F0*, pk_execute 0x808E4660*, pk_draw 0x808E4710*, pk_176f90 0x808E4740*, pk_177010 0x808E47C0*, pk_doDelete 0x808E47D0*, pk_177030 0x808E47E0*, pk_177180 0x808E4930*, pk_processCutsceneCommand 0x808E49E0*, pk_1773b0 0x808E4B60*, pk_177430 0x808E4BE0*, pk_1774c0 0x808E4C70*, pk_177550 0x808E4D00*, pk_sinit 0x808E4D60, pk_destroy 0x808E4DF0*, sd_build 0x808E4E10*, sd_177690 0x808E4E40*, sd_1777f0 0x808E4FA0*, sd_177830 0x808E4FE0*, sd_177870 0x808E5020*, sd_vf80 0x808E5080*, sd_dtor 0x808E50F0*, sd_create 0x808E5230*, sd_execute 0x808E52C0*, sd_vf88 0x808E53A0*, sd_177c00 0x808E53B0*, sd_finalUpdate 0x808E5460*, sd_draw 0x808E5470*, sd_177cf0 0x808E54A0*, sd_177e40 0x808E55F0*, sd_st0_init 0x808E5640*, sd_st0_exec 0x808E5670*, sd_vf90 0x808E5770*, sd_st0_fini 0x808E5780*, sd_st1_init 0x808E5790*, sd_st1_exec 0x808E5840*, sd_1780c4 0x808E5874*, sd_st1_fini 0x808E5880*, sd_st6_init 0x808E5890*, sd_st6_exec 0x808E5930*, sd_st6_fini 0x808E5940*, sd_st2_init 0x808E5950*, sd_st2_exec 0x808E59B0*, sd_st2_fini 0x808E5B30*, sd_st3_init 0x808E5B40*, sd_st3_exec 0x808E5B90*, sd_st3_fini 0x808E5CC0*, sd_st4_init 0x808E5CD0*, sd_st4_exec 0x808E5D30*, sd_1785a8 0x808E5D58*, sd_st4_fini 0x808E5D60*, sd_st7_init 0x808E5D70*, sd_st7_exec 0x808E5DE0*, sd_st7_fini 0x808E5DF0*, sd_st5_init 0x808E5E00*, sd_st5_exec 0x808E5E70*, sd_st5_fini 0x808E5F00*, sd_st8_init 0x808E5F10*, sd_st8_exec 0x808E5FB0*, sd_st8_fini 0x808E5FD0*, sd_processCutsceneCommand 0x808E5FE0*, sd_178880 0x808E6030*, sd_178930 0x808E60E0*, sd_178990 0x808E6140*, sd_1789a0 0x808E6150*, sd_1789c0 0x808E6170*, sd_1789e0 0x808E6190*, sd_vf84 0x808E61B0*, sd_vf8C 0x808E61C0*, sd_vf94 0x808E61D0*, sd_vf98 0x808E61E0*, sd_vf9C 0x808E61F0*, sd_178a50 0x808E6200*, sd_178a60 0x808E6210*, sd_sinit 0x808E62B0, sd_destroy 0x808E69F0*, sk_build 0x808E6B00*, sk_179380 0x808E6B30*, sk_dtor 0x808E6B90*, sk_create 0x808E6C30*, sk_execute 0x808E6C90*, sk_draw 0x808E6D10*, sk_doDelete 0x808E6D40*, sk_1795a0 0x808E6D50*, sk_179650 0x808E6E00*, sk_sinit 0x808E6EB0, sk_destroy 0x808E6F40*, sc_build 0x808E6F60*, sc_1797e0 0x808E6F90*, sc_dtor 0x808E7010*, sc_create 0x808E7100*, sc_execute 0x808E7200*, sc_draw 0x808E72F0*, sc_doDelete 0x808E7320*, sc_179b80 0x808E7330*, sc_179d20 0x808E74D0*, sc_179dd0 0x808E7580*, sc_179e70 0x808E7620*, sc_179e80 0x808E7630*, sc_processCutsceneCommand 0x808E7640*, sc_179ee0 0x808E7690*, sc_sinit 0x808E76C0, sc_destroy 0x808E7750*, ss_build 0x808E7770, ss_179ff0 0x808E77A0, ss_dtor 0x808E7840, ss_create 0x808E78F0, ss_17a390 0x808E7B40*, ss_17a730 0x808E7EE0*, ss_execute 0x808E7FF0, ss_draw 0x808E8080, ss_doDelete 0x808E80B0, ss_17a910 0x808E80C0, ss_17aa60 0x808E8210, ss_processCutsceneCommand 0x808E82C0, ss_sinit 0x808E86C0, ss_destroy 0x808E8750*

## Shared-file changes

- `runtime/gm_bs_bases.c`: the 17 functions' static bodies and E() lines removed.
- `runtime/hle_funcs.txt`: their names removed from gm_bs_bases.c's section; a new commented
  section at the end, 149 names (gm_state_ids.c's five keep their lines).
- `build.py` / `build_linux_clang.sh`: `gm_da_wm_objects` added.
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run; the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 149>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (640 s) | 36,307 | 0 |
| s_stock_1-1 (300 s) | 16,449 | 0 |
| d_no_input (300 s) | 17,761 | 0 |
| the goal recipe (420 s) | 21,734 | 0 |

**Register verify** (`RT_GM_VERIFY=<103> RT_GM_VERIFY_REGS=1`, s_stock_quicksave; left out the
builds, constructors, destructors, creates, static inits / destroys and what deletes): 15 of the
103 reached - **Peach's castle and the start point**, the only two of these objects on World 1's map
- 256,435 calls; 7 functions clean, 8 with differences, all of the double run:
- Peach's castle's execute (every call): a float of its first animation (+ 0x218) and poll counts -
  execute plays the three animations (+ 488, a virtual each) and the first run already advanced
  them;
- the castle's and the start point's draws / their helpers (every call): CR0 / CR1 left by the model
  draw and the shadow, whose draw entries the first run registered (wm-connect's DrawShadow);
- poll counts of the castle's / the start point's helpers that take the map (0x808E47E0,
  0x808E4930, 0x808E4B60, 0x808E80C0): their callees' (the models', the map's) state again.
The strict A/B is identical on all four inputs.

**Self-test** (`RT_GM_SELFTEST=wmobjs RT_GM_VERIFY_REGS=1`, s_stock_1-1, once from the start
point's execute): 30 functions x 300 rounds over a scratch object (the note block's position tests,
the flag clears, the sand pillar's height test and first state's set-up, the pointer clear, the
doDeletes, the empty state functions): **9,600 verified calls, 0 different**.

**Reached by no input:** the note block, Peach, the sand pillar, the sinking ship and the small
cloud are on later worlds' maps (none on World 1): beyond the self-test's functions they have the
structuring's checks only (a save with later worlds open - the wm-coverage row - would reach them).

## CHANGELOG entry (draft)

### Stage 6: the world map's objects (wm-rel-objects)
**The world map's objects are the game's own code** (149 functions of d_basesNP
0x808E3710-0x808E876F, gm_da_wm_objects.c): the note block, Peach, Peach's castle, the sand pillar
(with its nine states), the sinking ship, the small cloud and the start point. Register-exact and
structured by the same scripts as the other world-map REL classes; 17 functions moved out of
gm_bs_bases.c.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 149>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (36,307 / 16,449 / 17,761 / 21,734
fields); register verify over Peach's castle and the start point (the double run's animation /
draw-entry / poll differences only); self-test wmobjs 9,600 calls, 0 different.

**Open:** the objects of World 2+ maps are reached by no input.

## docs/DECOMP.md table row (draft)

| the world map's objects: note block, Peach, Peach's castle, sand pillar, sinking ship, small cloud, start point | gm_da_wm_objects.c | 149 | d_basesNP 0x808E3710-0x808E876F | stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-test wmobjs; structured |

## Open items

1. The objects not on World 1's map (note block, Peach, sand pillar, sinking ship, small cloud) -
   with the rest of the World 2+ code in the wm-coverage row.
2. Names: 52 functions `<class>_<module offset>`; the sand pillar's state order (finalize /
   execute / initialize) is by use - the state IDs' constructors in gm_state_ids.c would confirm it.
