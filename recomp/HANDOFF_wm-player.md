# HANDOFF: stage 6, wm-player (d_basesNP, linked 0x809027D0-0x8090CE20)

Branch `stage6/wm-player`, **stacked on `stage6/wm-dol-actors`** (merge that first: these functions
call daWmPlayer_c's / daWmMap_c's DOL functions by the `hle_` names it lists). main_working was
still 73d8458 at the push. What is in it, how it was checked, what to merge into CHANGELOG / TODO /
DECOMP.md / STOCK.md (not edited here). The row in ASSIGNMENTS.md was open; the user asked for more
decompiling and this one follows wm-dol-actors' daWmPlayer_c DOL functions.

## What the range is

| range (linked) | class | functions | file |
|---|---|---|---|
| d_basesNP 0x809027D0-0x8090CE1C (module offsets 0x195020-0x19F66C; not sliced upstream) | daWmPlayer_c, the world map's player (a dWmDemoActor_c) | 154 | gm_da_wm_player.c (new) |

**154 functions**, all native and register-exact. The class: vtable 0x80989408 (create, doDelete,
execute, draw, the destructor, processCutsceneCommand, the cut-end trio from dWmDemoActor_c, five
of its own at + 0x70 .. + 0x80), a proc table of 12 member-function pointers at 0x8093D760 (the
current one at + 636 runs every frame through `__ptmf_scall`), the players as a list from
ms_instance (+ 388 the next; on + 292, walking + 396), each with its model manager (dPyMdlMng_c at
+ 460), its point / next point (+ 556 / + 560) and walk state (+ 552); processCutsceneCommand's
two halves (the command's first frame, then the frames after) are two large switches over the
cutscene commands (0x809099C0, 1,303 lines of PowerPC-shaped code; 0x8090AA50, 955).

No upstream source (the header has only checkWalkPlayers / isPlayerStarMode / setEnemyDieByStar,
the DOL ones): named by the vtable (create, execute, draw, doDelete, the destructor,
processCutsceneCommand, wp_vf70 ..), the proc table (proc_0 .. proc_11), and by use where the body
says what it is (the walk states, the angle / target angle, the animation kind, the model
manager's position, the flags' tests, dInfo_c's mode tests ...). **Most of the 154 keep an
address-derived name (`wp_<module offset>`) with "(by use)"** - see the open items.

**How they were written:** converted by the same script as wm-dol-actors (with the stack check:
the only r14-r31 stack accesses it would have dropped here are early restores the scheduler moved
up - kept, harmless), then structured by the second script, which grew four rules for this class:
a forward goto out of nested ifs becomes a flag that guards the rest of each enclosing block
(`skip_N`); a back-edge to a label just before a loop becomes `continue`; a label with back-edges
from further on wraps the stretch in a loop; **the jump tables become C switches** over the case
address the PowerPC code puts in CTR (`switch (ctx->ctr) { case 0x8090AA94u: ...}`, the range check
before the table folded in as the switch's value when it jumps into a case), with the gotos to the
join as `break`. One function (0x80907190, a walk from point to point with a jump out of an inner
loop) by hand. **No PowerPC-branch gotos remain.** Absolute addresses (the DOL's instances, the
module's floats by value, the vtable / proc table) are named #defines; the module's own data and
bss without a known meaning are `D_<address>` (by use).

## Functions moved

**82 from gm_bs_bases.c** (the module's transliteration: body, E() line, hle_funcs.txt line) and
72 recompiled only (`*`), all now in gm_da_wm_player.c:

wp_ctor 0x809027D0*, wp_dtor 0x809028A0*, wp_create 0x80902970*, wp_execute 0x809029F0, wp_draw 0x80902AD0, wp_doDelete 0x80902B40, wp_1953a0 0x80902B50*, wp_195430 0x80902BE0*, wp_1954b0 0x80902C60*, wp_195500 0x80902CB0*, wp_195690 0x80902E40*, wp_195730 0x80902EE0*, wp_195800 0x80902FB0*, wp_195900 0x809030B0, wp_195980 0x80903130, wp_195b20 0x809032D0, wp_195be0 0x80903390*, wp_195ec0 0x80903670*, wp_196060 0x80903810, wp_196190 0x80903940*, wp_196730 0x80903EE0*, wp_1968f0 0x809040A0, proc_0 0x80904130*, wp_196bd0 0x80904380*, wp_196ca0 0x80904450*, wp_calcAngle 0x80904730, proc_1 0x809047B0, wp_nop3 0x80904810*, wp_197070 0x80904820*, proc_6 0x80904930, wp_nop4 0x80904968*, wp_walkAnmKind 0x80904970, wp_197210 0x809049C0*, wp_197360 0x80904B10, wp_1974c0 0x80904C70, wp_1975e0 0x80904D90, wp_1976f0 0x80904EA0, proc_2 0x80904FF0, wp_197c10 0x809053C0, wp_197fd0 0x80905780, wp_setWalkState5 0x80905930*, proc_5 0x80905940*, wp_setWalkState3 0x809059A0*, proc_3 0x809059C0*, wp_setWalkState10 0x80905A00*, proc_10 0x80905A10*, wp_setWalkState11 0x80905AA0*, proc_11 0x80905AB0*, wp_setWalkState4 0x80905B80*, proc_4 0x80905B90*, wp_1983f0 0x80905BA0*, proc_7 0x80905C50*, wp_198590 0x80905D40*, proc_8 0x80905E00*, wp_1986c0 0x80905E70*, proc_9 0x80905FF0*, wp_1989f0 0x809061A0, wp_198b10 0x809062C0, wp_turnToTarget 0x80906350, wp_setTargetAngle 0x809063A0, wp_198c20 0x809063D0, wp_198d00 0x809064B0, wp_198df0 0x809065A0, wp_1990e0 0x80906890, wp_199220 0x809069D0, wp_199480 0x80906C30, wp_1994a0 0x80906C50, wp_1994c0 0x80906C70, wp_199630 0x80906DE0, wp_199740 0x80906EF0, wp_setAnm 0x80906FF0*, wp_nop5 0x8090705C*, wp_1998b0 0x80907060*, wp_199930 0x809070E0*, wp_1999e0 0x80907190, wp_199b00 0x809072B0*, wp_199b70 0x80907320, wp_199bf0 0x809073A0, wp_199c50 0x80907400, wp_199c70 0x80907420, wp_199d90 0x80907540, wp_199df0 0x809075A0*, wp_199f20 0x809076D0, wp_mdlPos 0x809079A0, wp_mdlPos2 0x809079C0, wp_19a230 0x809079E0, wp_19a2c0 0x80907A70, wp_19a390 0x80907B40, wp_19a4b0 0x80907C60, wp_19a570 0x80907D20*, wp_19a630 0x80907DE0, wp_19a6b0 0x80907E60, wp_19a750 0x80907F00, wp_19a810 0x80907FC0, wp_19ab40 0x809082F0, wp_19ace0 0x80908490, wp_flagKind 0x809085F0, wp_19ae90 0x80908640, wp_19af40 0x809086F0, wp_flagTest 0x80908750, wp_19aff0 0x809087A0, wp_19b000 0x809087B0*, wp_19b040 0x809087F0, wp_19b0a0 0x80908850, wp_19b0b0 0x80908860, wp_isInfoMode3 0x809088D0, wp_19b140 0x809088F0, wp_19b1e0 0x80908990*, wp_19b2d0 0x80908A80*, wp_19b490 0x80908C40*, wp_19b540 0x80908CF0, wp_isInfoMode2 0x80908D90, wp_19b600 0x80908DB0*, wp_19b6a0 0x80908E50, wp_19b8e0 0x80909090, wp_19b9a0 0x80909150, wp_19ba40 0x809091F0, wp_19baf0 0x809092A0*, wp_19bbc0 0x80909370*, wp_19bc20 0x809093D0*, wp_keepPlayerMode 0x809093E0*, wp_19bcd0 0x80909480*, wp_19bd60 0x80909510, wp_19bde0 0x80909590, wp_19c030 0x809097E0*, wp_19c110 0x809098C0*, wp_processCutsceneCommand 0x80909950, cs_begin 0x809099C0, cs_execute 0x8090AA50, wp_19df10 0x8090B6C0*, wp_19e0c0 0x8090B870*, wp_19e1f0 0x8090B9A0*, wp_19e3c0 0x8090BB70*, wp_19e430 0x8090BBE0*, wp_19e560 0x8090BD10*, wp_vf70 0x8090BE40, wp_vf74 0x8090C170, wp_19eb20 0x8090C2D0*, wp_19ec00 0x8090C3B0*, wp_19ecb0 0x8090C460*, wp_19ed50 0x8090C500, wp_nop1 0x8090C590*, wp_true 0x8090C5A0*, wp_19ee00 0x8090C5B0*, wp_19ef20 0x8090C6D0*, wp_vf80 0x8090C8D0, wp_vf78 0x8090C8F0, wp_vf7C 0x8090C950, wp_reached 0x8090C9B0, wp_19f270 0x8090CA20, wp_19f390 0x8090CB40*, wp_nop2 0x8090CB84*, wp_19f3e0 0x8090CB90*, wp_19f4d0 0x8090CC80

(`*`: recompiled only - not in gm_bs_bases.c, now listed.)

## Shared-file changes

- `runtime/gm_bs_bases.c`: the 82 functions' static bodies and E() lines removed (no other file
  calls them by symbol; one GM_CALLV by address in gm_bs_bases.c, 0x809027C0 -> 0x809027D0, goes
  through the table and needs nothing).
- `runtime/hle_funcs.txt`: the 82 names removed from gm_bs_bases.c's section; a new commented
  section at the end, 154 names ("daWmPlayer_c, the world map's player").
- `build.py` / `build_linux_clang.sh`: `gm_da_wm_player` added (before rt_plat_win / rt_plat_linux).
- `runtime/gm_prologue.c`: regenerated by tools/gm_prologues.py (112 entries for the newly listed
  functions; d_basesNP is already in RANGES).

## Verification

The user's orig/ + disc, the common environment of tools/ab_inputs/README.md, each run in its own
root with a fresh nand/; the final numbers from the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 154>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (640 s) | 30,771 | 0 |
| s_stock_1-1 (300 s) | 14,663 | 0 |
| d_no_input (300 s) | 15,722 | 0 |
| the goal recipe (420 s) | 18,374 | 0 |

(Before the naming pass: 1-1 13,312 and quicksave 19,218 fields, 0 different.)

**Register verify** (`RT_GM_VERIFY=<149> RT_GM_VERIFY_REGS=1`, s_stock_quicksave; left out the
constructor, the destructor, create and the two creation helpers that allocate - 0x80902B50 the
models, 0x80903390 a `new`): 91 of the 149 reached, **2,247,111 calls; 74 functions clean (1,676,961 calls)**, 17 with differences (89,872 of their calls), all of the kinds below.

What differs is the per-frame top of the class and what it drives - execute, draw, the model
update (0x809032D0: dPyMdlMng_c::calc / play), the procs and their helpers, the cutscene command
halves - and all of it is the double run: the verify runs each function twice, and these call
code that keeps state outside the object (the model manager's animations and its model on the
heap, dCsSeqMng_c's cutscene, the effect / sound managers, the shadow's draw entry):
- **poll counts** (most of them): the second run finds the animation already advanced / the
  cutscene already started and loops differently - and a constant 758 / 800 extra in a few
  PowerPC runs, also seen in wm-dol-actors' fn_800FDD60, which comes from the other threads'
  polls while the call waits;
- **draw's CR** (CR0 / CR1, 84000888 vs 22000888): left by dWmDemoActor_c::DrawShadow
  (0x800F6920), whose draw entry the first run already registered (wm-connect's known artifact);
- **r3 / r4 / f4 at the return** of proc_0, 0x809040A0, 0x80904D90, execute, the cutscene command's
  frames: values the nested calls leave (the model manager pointer, a cutscene step one further,
  a blend weight) - the path through the nested state differs, the native code is the same;
- **a byte of the object (+ 0x1AF) one higher** after 0x80904930 / 0x80904D90: a step counter the
  nested model / cutscene code bumps when it sees its own state changed by the first run.
The strict A/B (no double run) is identical on all four inputs, and the functions without such
callees verify clean (74 functions, 1.68 million calls, 0 different).

**Self-test** (`RT_GM_SELFTEST=wmplayer2 RT_GM_VERIFY_REGS=1`, s_stock_1-1; run once from
execute's first call): 25 functions x 300 rounds over a scratch daWmPlayer_c (the walk-state
setters, the angle / target angle, the walk animation kind, the flags' tests, dInfo_c's mode
tests, the model manager's position through a scratch second object, the static per-player
table, the arrival in the walk's direction, the empty ones): 26 functions with the nested ac_reached, **8,700 verified calls, 0 different**.

**Reached by no input:** 58 of the 149 (0x80902EE0, 0x80903670, 0x809049C0, 0x80904B10, 0x80904C70, the procs 3, 4, 5, 7 - 11 and their helpers 0x809059A0 - 0x80906C30, 0x80906EF0 - 0x809073A0, the cutscene commands' helpers 0x8090B6C0 - 0x8090CC80, ...) - mostly the cutscene commands
World 1's map never plays (the castle / airship / cannon / pipe sequences, the star use on an
enemy, the next world), the procs for those, and the lose / game-over paths. They have the
structuring's checks and nothing else.

## CHANGELOG entry (draft)

### Stage 6: daWmPlayer_c (wm-player)
**The world map's player is the game's own code** (154 functions, d_basesNP linked
0x809027D0-0x8090CE1C, gm_da_wm_player.c; its DOL functions came with wm-dol-actors): create /
execute / draw, the 12 procs, the walk along the points, the cutscene commands (two switches over
them), the players' list. Register-exact and structured: converted from the recompiled bodies,
restructured by script - the jump tables as C switches, forward jumps out of nested code as
guard flags -, one function by hand; 82 functions moved out of gm_bs_bases.c.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 154>`; register-exact verify):
s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (30,771 / 14,663 / 15,722 / 18,374
fields); register verify 91 functions reached, 2.25 million calls (74 clean), the differences all the double run of the per-frame code
(animations, cutscenes, the shadow); self-test wmplayer2 25 entries, 8,700 calls, 0 different.

**Open:** names - most functions are named by address ("by use"); the cutscene commands World 1
doesn't play are reached by no input.

## docs/DECOMP.md table row (draft)

| daWmPlayer_c (REL part; the DOL part with wm-dol-actors) | gm_da_wm_player.c | 154 | d_basesNP 0x809027D0-0x8090CE1C | stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify (double-run artifacts only); self-test wmplayer2; structured |

## Open items

1. **Names.** About 110 functions keep `wp_<module offset>` with "(by use)", and many fields stay
   numeric (an automatic field naming put the actor's position names on other objects' offsets,
   so it was taken out). The structure is there to name them by: the procs, the cutscene commands'
   switch cases (each `case` is one command), the walk states (+ 552), the flags (+ 600).
2. The cutscene commands and procs World 1 doesn't play (58 functions) are reached by no input;
   a save with more worlds open (or a recorded play) would reach them. No directed test was added:
   the sequences need the map's state (an airship, a cannon, a castle cleared), not one call.
3. The register verify's double-run differences (above) could be told apart from real ones only by
   verifying the per-frame functions with their callees' state saved too; not done.
