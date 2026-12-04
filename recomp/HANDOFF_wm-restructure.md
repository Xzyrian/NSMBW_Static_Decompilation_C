# HANDOFF: stage 6, wm-restructure (the gotos in agent 1's world-map natives)

Branch `stage6/wm-restructure`, from main_working 6aefd7f (still the latest at the push).
**Code moves only - no function is added, moved or renamed, no hle_funcs.txt / build change.**

## What changed

The world-map natives written by agent 1 (wm-connect / wm-connect-2) that still had
PowerPC-branch gotos now have none:

| file | functions | how |
|---|---|---|
| gm_wm_curve.c (the curve, 0x80105FD0-0x80106DEC) | cu_ctor, cu_seg_dtor, cu_dtor, cu_calc, cu_getPosAtDist, cu_getDistToPoint (all 6 that had gotos; 43 gotos) | the structuring script used for wm-player / wm-map-sub / wm-rel-objects, run over the named bodies |
| gm_wm_connect.c (dWmConnect_c's part 1, 0x800F2AF0-0x800F32E0, and the rest of the file) | cn_readPoints, cn_create, cn_linkRoutes, cn_GetIndexFromName, cn_linkPoints, cn_setLinkActions, cn_GetCourseNoFromName, cn_GetLink (8; 49 gotos) | the same script |
| gm_wm_enemy.c | en_doWalk (`goto arrived`) | by hand: the turn and the walk as an if / else |
| gm_wm_csvdata.c | cv_read_open (`goto count`, 3) | by hand: the count of names read into a helper, `cv_open_count`, called where the gotos were |

The script (structure each body, then fold a compare into its `if` as `CMPS(...) == 0` etc.)
works only on bodies with one statement per line and no named labels; the two hand-written
functions were done by hand. The result: loops (`for (;;)` with `break` / `continue`, the back-edge
polls `GM_LOOP()` where the PowerPC code branches back), if / else, and two guard flags
(`skip_N`) in gm_wm_connect.c where a jump leaves an inner if into code after it. The float
compares stay as `cr_fcmp` + `CR_SETBIT` (these files don't include gm_wm_actors.h's helpers).
The two file headers that said the branches stay gotos now say they were restructured.

A fix to the script made on wm-map-sub (a short tail must only be inlined at the function's own
level, not inside a loop) is in the version used here; a rule was added for this pass: a flag set
only at the end of an `if` and tested by the next `if (!flag)` becomes `if / else`.

Other world-map files still have a handful of named gotos, not in this row: gm_wm_lib.c (2),
gm_wm_effect.c (1) and gm_wm_se.c (1, `goto found` out of a search loop) - written by hand, each a
small edit.

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run; the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 157 of the four files>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (640 s) | 34,515 | 0 |
| s_stock_1-1 (300 s) | 18,504 | 0 |
| d_no_input (300 s) | 18,522 | 0 |
| the goal recipe (420 s) | 23,377 | 0 |

**Register verify** (`RT_GM_VERIFY=<133> RT_GM_VERIFY_REGS=1`, s_stock_quicksave - wm-connect-2's
list, the four files' part): 79 of the 133 reached, **6,013,291 calls**; the differences are the ones wm-connect
documented, in the same functions: dWmEnemy_c's per-frame code (0x800F8820, 0x800F77A0: poll counts
of the model calc / execute) and its walk / its helper (0x800F7DA0 en_doWalk, 0x800F8230: a byte one
higher - the walk sound's handle, which the first run's playSound already took). The rest - among
them all 14 restructured functions that the input reaches - match on every call.

**Self-tests** (`RT_GM_SELFTEST=wmconnect,wmcsv,wmcurve,wmenemy,wmenpath RT_GM_VERIFY_REGS=1`,
s_stock_1-1): 5 self-tests (wmconnect 8 x 300, wmenpath 8 x 300, wmcsv 29 x 200, wmenemy 31 x 300,
wmcurve 9 x 300), **1,973,522 verified calls**; 28 different, all the one wm-connect-2 documented: the
curve's getPos (0x80106620) on random scratch data leaves a NaN in f3 whose sign bit differs (x86's
default NaN is negative) - no memory or other register differs.

## CHANGELOG entry (draft)

### Stage 6: the last gotos out of the world-map natives (wm-restructure)
gm_wm_curve.c, gm_wm_connect.c (dWmConnect_c's construction and lookups), gm_wm_enemy.c's walk and
gm_wm_csvdata.c's name lists have no PowerPC-branch gotos any more: 14 functions restructured by the
script the REL classes used, two by hand. Code only; verified the same way (strict A/B on
quicksave / 1-1 / no input / goal identical, register verify, the five self-tests).

## Open items

1. gm_wm_lib.c (2), gm_wm_effect.c (1) and gm_wm_se.c (1) still have a named goto each (not this row).
