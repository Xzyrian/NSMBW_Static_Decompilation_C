# HANDOFF fix/jumptable-fallthrough - the power-up panel game's crash on the Bowser Jr. tile

**Result: a real bug in seven stage-6 natives.** Each structured jump table's last case runs into
`default: ppc_call_indirect(ctx, base, ctx->ctr)` instead of on to the code after the table. In
the panel game (W1 Toad house, `daMiniGameWireMesh_c`) the last case is the Bowser Jr. tile, so
revealing it crashed the game every time. Fix: `break;` in each of the seven cases, plus
`tools/check_jumptables.py` so the pattern can't come back unseen.

## The crash reports

Two of the user's logs (0.1.102 = main_working 1d2da74 with the local VERSION bump), both in a
Toad house (`startGame: world 1 level 27`), the panel game:

    *** FATAL: call to 808693D0 (fn_2_FBBA0+0x80) which is not a known function start; lr=80869370
    cpu: ... msr 00009032 lr 80869370 (fn_2_FBBA0) r1 8043FAC8 r3 00000008 ...

The user noticed it happens whenever a Bowser Jr. tile is revealed.

## 1. Where: fn_2_FBBA0 = gm_obj_12.c `mgwm_69350`

`GM_HLE_VOID(fn_2_FBBA0, ...) { mgwm_69350(GM_PASS); }` (0x80869350, daMiniGameWireMesh_c). It
asks fn_2_FC180 (returned at lr 0x80869370) for the panel's kind, 0..8 (`r3 00000008` in both
logs), and jumps through the table at 0x809703C0 to set r31 = kind + 1, the anmTexPat frame of
the panel's picture. Kind 8 - the ninth and last entry - is the Bowser Jr. tile.

The original (out/recomp_059.c, the recompiled body):

    L_808693C8:  r31 = 8;  goto L_808693D4;
    L_808693D0:  r31 = 9;                     <- the last case: no branch, it runs on into
    L_808693D4:  r3 = r31 ^ 0x80000000; ...      the code after the table

The native:

    case 0x808693C8u: { NV_R(31, 8); break; }
    case 0x808693D0u: { NV_R(31, 9); }        <- no break
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;

so for kind 8 it fell into `default:` and tried to call 0x808693D0 - its own case label - which
the runtime refuses ("not a known function start").

## 2. Root cause and the other six

The script that structured the stage-6 bodies wrote `break;` only where the PowerPC case ended in
a branch (`b join`). The last case of a table needs none - it falls through to the join - so it
got no `break;`, and C sends it into `default:`. (The committed tools/gm_conv.py keeps the goto
form and isn't involved; the structuring scripts were the workers' own.)

Every `switch (ctx->ctr)` in runtime/gm_*.c (40) was checked. Seven ran into `default:`; for each,
the original recompiled body (out/recomp_*.c) shows the last case running straight into the
label right after the table, which is where the native's code after the `switch` starts:

| file:line | function | class | last case | what happened when it was taken |
|---|---|---|---|---|
| gm_obj_12.c:11500 | mgwm_69350 (0x80869350, fn_2_FBBA0) | daMiniGameWireMesh_c | 0x808693D0 | FATAL - the crash above (Bowser Jr. tile) |
| gm_obj_12.c:11578 | mgwm_69450 (0x80869450, fn_2_FBCA0) | daMiniGameWireMesh_c | 0x808694D0 | FATAL (the same pattern for kinds 9..17 -> frames 10..18; which panels use it not checked) |
| gm_obj_12.c:11656 | mgwm_effect_9540 (0x80869540) | daMiniGameWireMesh_c | 0x808695E0 | FATAL (an effect chosen by kind; the last kind not identified) |
| gm_obj_17.c:9868 | wkf_b7060 (0x808B7060) | daWakiKokoopaFire_c | 0x808B7238 | FATAL |
| gm_scenes_b.c:8504 | wc_2c180 (0x8092C180) | dWorldCamera_c | 0x8092C20C | FATAL |
| gm_da_wm_subplayer.c:1877 | sp_cutMove (0x808E9D00) | daWmSubPlayer_c | 0x808E9FE4 | FATAL |
| gm_en_04.c:16189 | ec5_create (0x809E0B80) | daEnCoin_c | 0x809E1668 | the case ends in a virtual call (ctr = its target), so `default:` calls the same function a second time - no crash, a doubled call |

The A/B inputs never reach any of these last cases, which is how they got through; RT_GM_VERIFY
=orig of the functions would have hidden them too.

Introduced by: obj-12 629f546 (merged a5de874), obj-17 fa8bd5a (a5de874), scenes-b 2fabdac,
daWmSubPlayer_c cc16e02, en-04 4f1226a (merged 1d2da74).

## 3. The fix

- The seven `break;` lines (one each, at the end of the last case body), so the native runs on
  into the code after the table exactly as the original does. Register-exact: nothing else
  changes.
- `tools/check_jumptables.py`: lists any `switch (ctx->ctr)` case that runs into `default:`; exit
  1 if one does. On main_working it reports these 7; with the fix, 0. Worth running before
  merging a stage-6 branch.

## 4. Recipe

Not automated here (no build / run in this session): in a W1 Toad house panel game, reveal a
Bowser Jr. tile. Before: the FATAL above, every time. After: the tile shows and the game goes
on. A directed A/B (RT_WARP into the Toad house and a forced panel kind 8) would be the natural
regression test; not written.

## 5. Verification

- The structural check: tools/check_jumptables.py 7 -> 0.
- Each of the seven compared against its original recompiled body (out/recomp_059.c, 060, 065,
  068, 072, 077): the last case's last instruction is followed directly by the join label.
- Windows compile of the five changed files (`python3 -m ziglang cc -target x86_64-windows-gnu
  -std=gnu11 -O2 -fno-stack-protector -march=x86_64_v3 -ffp-contract=off -Iruntime -Iout -c`,
  headers from the user's 1d2da74 build): all clean.
- Not run: the strict A/B and the game itself. A `break;` only changes paths that previously
  ended in the FATAL (or the doubled call), so the standard inputs - which never take those
  paths - should stay identical; worth the usual A/B before merging, and one panel game with a
  Bowser Jr. tile on the user's machine.

## CHANGELOG entry draft

    ## 2026-12-13 - Claude: fix/jumptable-fallthrough - the panel game's Bowser Jr. tile crash; seven jump tables

    **Revealing a Bowser Jr. tile in a Toad house's power-up panel game crashed the game** ("call to
    808693D0 which is not a known function start"). The stage-6 structuring left the last case of
    a jump table without a break, so it ran into `default:`, which calls the case's own address;
    in the original the last case runs on into the code after the table. Seven natives had it:
    daMiniGameWireMesh_c (3), daWakiKokoopaFire_c, dWorldCamera_c, daWmSubPlayer_c (all FATAL when
    taken) and daEnCoin_c::create (a doubled virtual call). Each gets its break;
    tools/check_jumptables.py finds the pattern (7 -> 0). **Verified**: each against its
    recompiled original; the Windows compile of the five files clean. HANDOFF_fix-jumptable-fallthrough.md.
