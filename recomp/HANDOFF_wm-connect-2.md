# HANDOFF: stage 6, wm-connect-2 (DOL 0x800F2AD0-0x800F32F0 and 0x80105FD0-0x80106DF0)

Branch `stage6/wm-connect-2`, stacked on `stage6/wm-connect` (merge that first). What is in it, how
it was checked, what to merge into CHANGELOG / TODO / DECOMP.md / STOCK.md (not edited here).

## What the ranges are

| unit (USA) | class | functions | file |
|---|---|---|---|
| d_wm_actor.cpp's static destroy, 0x800F2AD0 | (dWmActor_c's unit) | 1 | gm_wm_connect.c |
| d_wm_connect.cpp, 0x800F2AF0-0x800F32E0 (the rest of the unit after wm-connect) | dWmConnect_c | 11 | gm_wm_connect.c |
| the unit after dWmSeManager_c, 0x80105FD0-0x80106DEC (its static init 0x80106D60 is the .ctors entry after dWmSeManager_c's; not sliced upstream) | a curve through control points, sampled by distance (by use) | 14 | gm_wm_curve.c (new) |

**26 functions**, all native and register-exact. With wm-connect: dWmConnect_c is whole in
gm_wm_connect.c (16 functions, 0x800F2AF0-0x800F345C). 0x80106DF0 is dRomFontMgr_c::createInstance
(not the world map): the region ends at 0x80106DEC.

- dWmConnect_c (0x3F08 bytes): 192 points of 84 bytes (from + 4: the name, position, six
  neighbours by direction - the axis along which two linked points differ, the others within 3 -,
  the six links' route actions, the course number, the index, whether the walk stops there) and
  the world (+ 16132). create(csv, model): the points cleared, read from the CSV data and the
  map model's nodes, their course numbers, linked by the sub-routes, the links' actions; the
  lookups by name (index, course number, neighbour k).
- The curve (24 bytes, no vtable; used by d_basesNP's world-map objects at 0x808DD... and the boss
  module at 0x80B6D...): num + 2 control points (the ends extrapolated when the start is zero),
  num + 1 segments of div samples (positions and the distances between them), each segment a
  cubic through four points (pow for t^2 / t^3, a tension parameter), sampled in proportion to
  its chord; a position at a distance, the distance to a point. No upstream name: named by use.

**How they were written:** the recompiled bodies were converted by a script (frames as `I2_FN`
with the prologues replayed, calls as `BL` with their return addresses, polls as `GM_LOOP`, the
float code instruction for instruction with both paired-single halves as the PowerPC sets them),
then named by hand (fields, constants, the callees' hle_ entries). The PowerPC branches stay
gotos - flagged here because the older stage-6 files are structured. The script took every
stack access of r14-r31 for prologue / epilogue; two were locals and got dropped: the curve's
calc reloads r22 from the stack (a float's integer) - found by the self-test (poll counts) -, and
dWmConnect_c's readPoints stores r29 to a local the node lookup reads by address - found by the
strict A/B (every field different from the world map's load at field 1,547; bisected to
fn_800F2BC0, memdiff showed the points' fields shifted). The per-call verify could not see it: the
native read the word the PowerPC run had just left at the same stack address. Both fixed; a
check over all 26 bodies (a store of r14-r31 is a save only while the register still holds the
caller's value) finds no other.

## Functions moved

- **8 from gm_wmc_worldmap.c**: fn_80105FD0, 80106190, 80106200, 80106280, 801062B0, 80106620,
  801068B0, 80106D60 (bodies, E() lines and hle_funcs.txt lines removed; no other runtime file
  called them).
- 18 were recompiled only: the 12 of part 1 and fn_80106B10, 6B40, 6C70, 6D10, 6D30, 6DD0.

## Shared files touched (on top of wm-connect)

- runtime/hle_funcs.txt: 8 names removed; the wm-connect section rewritten with the 26 new names
  (193 in all) and the new file in its heading.
- runtime/gm_wmc_worldmap.c: the 8 bodies and E() lines removed.
- build.py / build_linux_clang.sh: gm_wm_curve before rt_plat_win / rt_plat_linux.
- tools/gm_prologues.py: the range 0x800F2A60-0x800F32F0 added to RANGES (it was not covered - the
  part-1 natives ran without frames until it was: the self-test showed r11 off by the frame).
- runtime/gm_prologue.c: regenerated.
- runtime/gm_wm_csvdata.c (wm-connect's file): its self-test's scratch CSV now ends in quotes - an
  unclosed quoted list made the reader scan past the scratch and write past what the self-test
  restores (a test artifact seen once in 2,000 rounds; the code is unchanged).

## Verification

Same method as wm-connect: the user's orig/ + disc, the common environment of
tools/ab_inputs/README.md, each run in its own root with a fresh nand/.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 193 of wm-connect and wm-connect-2>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (640 s) | 39,325 | 0 |
| s_stock_1-1 | 19,502 | 0 |
| d_no_input | 13,511 | 0 |
| the goal recipe (1-1 cleared, the world map, 1-2) | 12,110 (the goal at frame 6,919) | 0 |

**Register verify** (`RT_GM_VERIFY=<163> RT_GM_VERIFY_REGS=1`, s_stock_quicksave): 98 of the 163 functions reached, **7,777,343 calls**. The 26 new ones: 0 differences -
dWmConnect_c's construction on every world-map load (readPoints 4 calls, pt_set 312, pt_clear
768, the link by direction 320, GetLink 17,391, ...) and the curve's setPoint (12), calc (4),
getPos (1,184), extrapolate (8) - the curve runs on the World 1 map. The only differences are
wm-connect's five second-run artifacts, unchanged (ModelCalc / execute poll counts, DrawShadow's
draw entry, csCommand / doWalk's sound / effect handles). Not reached by an input (self-tested):
the curve's getPoint, getPosAtDist, getDistToPoint, setStart / setEnd; not reached by the verify list (left
out, they allocate): the curve's constructor / destructors; d_wm_actor's static destroy runs only
at exit.
Left out (on top of wm-connect's 23): d_wm_actor's static destroy, the curve's constructor /
destructors / static init / destroy, dWmConnect_c::create (it calls the rest, each verified).

**Self-tests** (`RT_GM_SELFTEST=wmconnect,wmenpath,wmcsv,wmdemo,wmenemy,wmcurve
RT_GM_VERIFY_REGS=1`): wmconnect grows to 8 entries (the name lookups, the link by direction,
the point clear), wmcurve is new (9: the setters / getter, the extrapolation, the sampling, the
position in a segment and at a distance, the distance to a point, over a scratch curve with
random points) - 103 entries, 109 functions with the nested calls, **1,976,932 verified calls; 18
different, all one artifact**: getPos (0x80106620) called from getPosAtDist on random scratch
data leaves a NaN in f3 with the other sign bit (x86's default NaN is negative; the two compiled
copies propagate a commutative operation's operands in a different order). Memory and every other
register are identical; real curves never make a NaN there.

## CHANGELOG entry (draft)

## 2026-12-04 - Claude: stage 6 - dWmConnect_c whole, and the world map's curve after dWmSeManager_c (`gm_wm_connect.c`, `gm_wm_curve.c`)

DOL 0x800F2AD0-0x800F32F0 and 0x80105FD0-0x80106DEC, 26 functions native: dWmConnect_c's
construction (create from the CSV data and the map model: the 192 points, their neighbours by
direction, the links' route actions, the course numbers; the lookups by name) - with wm-connect,
the whole class in gm_wm_connect.c -, d_wm_actor.cpp's static destroy, and the unit after
dWmSeManager_c: a curve through control points sampled by distance (by use: a cubic per segment,
the end points extrapolated; used by the map objects of d_basesNP and the boss module). 8 moved
out of gm_wmc_worldmap.c. Written by converting the recompiled bodies with a script and naming
them; tools/gm_prologues.py covers 0x800F2A60-0x800F32F0 now.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<wm-connect's and these 193>`; register-exact
verify): s_stock_quicksave, s_stock_1-1, d_no_input and the goal recipe identical (39,325 / 19,502 / 13,511 / 12,110 fields);
self-tests 103 entries (wmcurve new), 1.98 million verified calls, 0 different but a NaN's sign in
a scratch register on random data.

**Open:** see below.

## docs/DECOMP.md table row (draft)

| dWmConnect_c (whole, with wm-connect), the world map's curve (by use) | gm_wm_connect.c, gm_wm_curve.c | 26 (+ 14 in wm-connect) | 0x800F2AD0-0x800F32F0, 0x80105FD0-0x80106DEC | stage 6: strict A/B identical (quicksave, 1-1, no input, goal); register verify; self-tests wmconnect / wmcurve |

## Open items

1. The curve's constructor / destructors and getPoint / getPosAtDist / getDistToPoint /
   setStart / setEnd are reached by no input (the World 1 map's objects use setPoint, calc,
   getPos and the extrapolation); the self-test covers the latter five, the constructors only the
   A/B (they allocate). A map with the airship or Bowser's castle path would reach them.
2. The 15 dWmEnemy_c functions no input reaches (wm-connect's open item 4): the optional directed
   test was not added. An `RT_WARP` to a World 2+ map with a live enemy is not cheap here: the
   world map shown comes from the save's current world, not from `RT_WARP` (which starts a
   course), and the modes need an enemy that walks after a course result (and a star / lose
   cutscene for the lose modes). A recorded play (tools/record_play.bat) through 1-tower to World 2
   and a clear there would reach mode_waitWalk / doWalk's turn and the chase; a save with World 2+
   unlocked plus the goal recipe on 2-1 is the cheapest route.
3. gm_wm_connect.c / gm_wm_curve.c keep the PowerPC branches as gotos (script-converted); if the
   coordinator wants them structured like gm_wm_se.c, that is a follow-up with the same tests.
