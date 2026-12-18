# HANDOFF: stage 6, dol-boot (dScBoot_c, dReset / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c and the units around them)

Branch `stage6/dol-boot`, from main_working c52123d (still the latest main_working when this was pushed: the merge
before delivery was a no-op).

## Extents

All in the new **runtime/gm_d_boot.c** (308 functions, register-exact, structured):

| extent | what | functions | reached (4 inputs + no-save boot + self-test) |
|---|---|---|---|
| 0x800F1920-0x800F2370 | m3d::anmChr_c's unit (by use: the animated-model helpers the world map's actors call) | 24 | 19 |
| 0x800F2370-0x800F2710 | the unit after it (no names; by use: model / animation helpers, two of them called by daWmMap_c) | 9 | 6 |
| 0x800F2710-0x800F2AF0 | dWmActor_c (rest): setSoftLight_Map, GetActorType, the unit's static init | 3 | 2 |
| 0x80106DD0-0x801073B0 | dRomFontMgr_c (the ROM font loader: its thread and vtable 0x80321BD8) | 16 | 3 |
| 0x801073B0-0x80107EC0 | dDvdErr_c (the disc error screen: create, execute, draw, its message table) | 14 | 12 |
| 0x80107EC0-0x80108F10 | dReset::Manage_c (soft reset / power off: its state functions are the member pointers at 0x802F4A40) | 56 | 35 |
| 0x80108F10-0x8010AF40 | dHbm::Manage_c (the HOME Menu's driver: Load, Calculate, DrawMenu, DrawIcon and the HBM callbacks) | 50 | 46 |
| 0x801573B0 | dfukidashiInfo_c's unit static init (its state IDs; the rest of the unit is gm_fukidashi.c's) | 1 | 1 |
| 0x8015B930-0x8015F130 | dScBoot_c (BOOT) and its unit: the 24 states, the fBase_c virtuals, the state manager's template copies, the static init | 135 | 114 |
| | **total** | **308** | **238** |

The functions in the ranges that were already native stay where they are: dWmActor_c's 15 older natives
(gm_d_wm.c), fn_800F2AD0 / fn_80106DD0 (gm_wm_connect.c's), the 12 of gm_fukidashi.c, and the 5 generated
state-ID template copies (gm_state_ids.c).

Names: the mangled names the recompiler has (dReset::Manage_c's, dHbm::Manage_c's, dDvdErr_c's,
dRomFontMgr_c's createInstance); dScBoot_c's state functions from its state-ID table (0x803282E0: per state the
finalize, execute and initialize member pointers in that order, the names from the strings at 0x80328658:
`boot_initializeState_ResetWait` ...); its fBase_c virtuals from its vtable 0x80328180 (`boot_onCreate`,
`boot_onExecute`, `boot_beforeExecute`, `boot_onDraw`, `boot_willBeDeleted`, `boot_dtor`, ...); dRomFontMgr_c's
virtuals by slot (`rfm_vf08` ..), dReset's state functions by their index in the member-pointer table
(`reset_ptmf00` ..); the rest by address (`hbm_09b20`, ...), each with a comment of what it calls. Addresses are
#defines named from config/symbols.txt (mangled names folded to `CLASS_MEMBER`), the rest `D_<addr>` (data,
by use), `FN_<addr>` (code addresses used as data: destructors passed to __register_global_object, callbacks),
`F_<value>` / `D_<value>` for the float / double constants (a second constant of the same value gets
`__<low address>`), `D_I2F_U` / `D_I2F_S` for the int-to-double conversion constants. Field offsets stay numbers.

**Functions moved:** 88 from gm_pf_family.c (87 of dScBoot_c's unit and dfukidashiInfo_c's static init
fn_801573B0); 220 were recompiled only.

## How it was made

A script of my own (not committed, as the earlier rows'): the recompiled bodies (out/recomp_*.c) with the
prologue / epilogue folded into `I2_FN` (the saved registers' stores and reloads dropped only where they match
the prologue scan's slots, as tools/gm_prologues.py replays them; the epilogue's `lwz r0` kept as
`R(0) = i2_epi_.lr` only where r0 is read before it is written again - nowhere here), calls as `BL(ra, callee)`
with the callee the recompiled code calls (its `hle_` entry when listed), indirect calls as `BL_CTR(ra)`, tail
calls as the call + return. Then a structurer: the basic blocks and their dominators / post-dominators; each
conditional branch becomes an if / else whose two sides run to the branch's immediate post-dominator; natural
loops become `for (;;)` with `continue` / `break` (simplified to `while (cond)` where the loop's test is first
and to `if (!cond) break;` where it is last); a region reached from two branches is written out in each (no
gotos, no flags needed in this row). `PPC_POLL` stays on its edge as `GM_LOOP()`. Then the cosmetics: compares
right before their branch (or separated only by statements that don't touch their registers) folded into
`CMPS` / `CMPU`, loads and stores as `gm_u32` / `gm_set_u32` ..., floats as `LFS` / `STFS` / `FS` / `FMR` /
`LFD` / `STFD`, lis + addi pairs folded into the named address (the lis kept, as gm_wm_se.c does), the
remaining `cr_cmp` / `CR_BIT` kept where two branches test one compare or other statements sit between.
The one jump table (dDvdErr_c's language switch, fn_80107C90) is a `switch (ctx->ctr)` with `break;` on every
case and rt_fatal on the default. Frames without an LR save (dfukidashiInfo_c's static init) use `GM_FRAME`
with the saves / reloads written out.

## Shared-file changes

- runtime/gm_pf_family.c: the 88 moved functions' static bodies and E() lines deleted (pure deletions).
- runtime/gm_d_wm.c: two unlisted `GM_HLE` stubs deleted (fn_800F2A10 setSoftLight_Map, fn_800F2A50
  GetActorType): they were not in hle_funcs.txt (dead: the callers called the recompiled code) and would now
  collide with this file's entries.
- runtime/hle_funcs.txt: the 88 names removed from the "player family in the DOL" (gm_pf_family.c) section; a
  section at the end, "track B (stage 6): dol-boot ...", with the 308 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_d_boot added.
- tools/gm_prologues.py RANGES: (0x800F1920, 0x800F2AF0) and (0x80106DD0, 0x8010AF40) added (0x8015xxxx was
  covered by the player family's range).
- runtime/gm_prologue.c: regenerated.
- Callers by plain symbol switched to their `hle_` entries (wire step): gm_d_bg.c (fn_8010A9B0, 8010AA30,
  8010AA40, 8010AA60, 8010AA70, 8010AA80, 8010AA90), gm_da_wm_map.c (fn_800F2390, 800F2470),
  gm_da_wm_actors_a/b/c.c and gm_da_wm_objects.c (fn_800F2A10), gm_file_select.c (dReset::Manage_c's
  GetInstance, ActiveSaveWindow, IsFaderBlank; dHbm::Manage_c's GetInstance), gm_menu_result.c,
  gm_scenes_a.c, gm_scenes_b.c (dReset::Manage_c's GetInstance / ActiveSaveWindow, dHbm::Manage_c's GetInstance).

## Verification

The user's orig/ + extracted disc, the common environment (tools/ab_inputs/README.md), a fresh copy of the
pristine nand/ per run, each run in its own root; the committed build's compiler and flags (zig cc,
build_linux_clang.sh's), 4 runs at most in parallel on a 4-core machine.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:@<all 308>`, the final build:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 30,307 | 0 |
| s_stock_1-1 (420 s) | 26,222 | 0 |
| d_no_input (420 s) | 25,663 | 0 |
| the goal recipe (s_stock_1-1 to 88 s, `90:004:200000`, a jump every 0.8 s from 92 s, `RT_TEST_POS=5500,4600,-480`; 420 s) | 23,299 | 0 |
| hm_home_pause (the HOME Menu opened, dHbm::Manage_c; 300 s) | 20,536 | 0 |

No isolated (noise) differences either.

No "GM_FN: no prologue" and no fatal error in any run. The first A/B of the first build (before the cosmetic
pass: identical code paths, the same 308) was identical too on all five (24,182 / 21,232 / 23,625 / 20,882 /
17,885 fields).

**A boot with no save file** (nand/'s wiimj2d.sav, nsmbw-save*.json and banner.bin removed from the run's copy;
s_stock_1-1, 200 s): the boot goes through NandSpaceCheck, CreateFile, NewSaveFileDisp, ButtonInputWait,
WindowExitWait and GoToErrorFadeIn - 13 functions no other input reaches. Native vs orig: **14,896 fields, 0
different.**

**Reach** (`RT_GM_VERIFY=count:@<all 308>`): s_stock_quicksave 210, hm_home_pause 200, the goal recipe 188,
d_no_input 163; with the no-save boot and the self-test **238 of 308**.

**Register verify** (`RT_GM_VERIFY=@<177: the reached ones without the constructors, destructors, creates,
static inits, the allocating functions and the boot's thread waits> RT_GM_VERIFY_REGS=1`, s_stock_quicksave
480 s / hm_home_pause 300 s / d_no_input 420 s, up to 57,148 fields): 136 functions reached, 52,166 calls on
quicksave. Every difference is the second run's (the PowerPC version runs first on the same state, with
interrupts held off; memory outside the ranges is not put back):
- execute__9dDvdErr_cFv (every call), Calculate__Q26dReset8Manage_cFv (1 of 321): r5 = 0x9032 vs 0x1032 - the
  MSR that OSDisableInterrupts / OSRestoreInterrupts leave in r5: the verifier runs the PowerPC version with
  interrupts held off (EE clear), the native with them on. Calculate's one call (PowerPC r5 = 6): its state
  machine stepped on in the first run.
- fn_8015B960 (a tail call to 0x800067A0, the DVD drive check): poll counts only (0 vs 121).
- dScBoot_c's boot sequence, run once per boot: fn_8015C5A0 (onExecute) and fn_8015C610 (the state manager's
  execute through its vtable) - poll counts, CR and XER[CA] residue of the state functions they call, which take
  another path in the second run (the first already changed state); fn_8015DCD0 (the state manager's change
  state: r4 one less - the state number it counts, already advanced), fn_8015CED0 / fn_8015D710 (r3: the state
  the first run already left); fn_8015B970 .. fn_8015BFD0, fn_8015BEA0 / fn_8015BEE0 (the boot's resource and
  archive loads, waiting on the loader thread: poll counts only).
Left out of the list (their second run cannot match): the constructors / creates (fn_80106E60, 80107410,
80107920, 80107F20, the createInstance / CreateInstance, fn_8015B930 - fBase_c's allocation), fn_801079E0
(dDvdErr_c's message table: allocates with __nwa, snprintf), fn_80107C90 (r5: the MSR as above, on a
constructor), fn_80108BE0 / fn_80108BF0 (they set the OS reset / power callbacks and return the old one, which the
first run already replaced: r3 = 0x80108C00 vs 0), the boot's thread waits (fn_8015BD10, 8015BDD0, 8015BE20,
8015BE60, fn_8015C560 beforeExecute: run twice they wait twice and the boot stalls at field 5), the static
inits, two draws (DrawIcon__Q24dHbm8Manage_cFv, dDvdErr_c::draw) and Load__Q24dHbm8Manage_cFv. These are covered by
the strict A/B, which runs the boot in every input (a divergence there would show from field 1).

**Self-test** (`RT_GM_SELFTEST=dolboot`, run once at dScBoot_c::onCreate, with RT_GM_VERIFY_REGS=1): the 57
leaves that touch only their object (no calls, no globals, no floats) x 300 rounds over a random object at
0x80380000 (0x2000 bytes, put back): **17,100 calls, 0 different.**

`python3 tools/gm_check_frames.py`: clean; `python3 tools/check_jumptables.py`: 0 cases running into default.

## CHANGELOG entry (draft)

### Stage 6: dScBoot_c, dReset / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c (dol-boot)
The boot scene dScBoot_c (BOOT: the strap screen, the controller information, the save file checks, creation
and error windows - its 24 states, fBase_c virtuals, state manager copies and static init), dReset::Manage_c
(soft reset / power off), dDvdErr_c (the disc error screen), dRomFontMgr_c (the ROM font loader),
dHbm::Manage_c (the HOME Menu's driver), m3d::anmChr_c's unit and the unit after it (by use), dWmActor_c's rest
and dfukidashiInfo_c's static init (DOL 0x800F1920-0x800F2AF0, 0x80106DD0-0x8010AF40, 0x801573B0,
0x8015B930-0x8015F130) are native: 308 functions in gm_d_boot.c, structured (no gotos), register-exact; the 88 of
gm_pf_family.c moved there and 220 more. Strict A/B identical on quicksave / 1-1 / no input / goal / HOME menu
and on a boot with no save file.

## DECOMP.md row (draft)

| dol-boot | gm_d_boot.c: dScBoot_c (BOOT), dReset::Manage_c / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c, m3d::anmChr_c's unit (by use), dWmActor_c (rest), dfukidashiInfo_c's static init; DOL 0x800F1920-0x800F2AF0, 0x80106DD0-0x8010AF40, 0x801573B0, 0x8015B930-0x8015F130 (308 functions) | strict A/B identical (5 inputs + no-save boot), register verify, count reach 238/308, self-test dolboot |

## Open items

1. Unreached (70): the soft reset (dScBoot_c's ResetFadeOut / ResetFadeIn states, dReset::Manage_c's reset /
   power-off state functions reset_ptmf01 .. 11 and their helpers 0x80108070 .. 0x80108E80), the disc and NAND
   error paths (dScBoot_c's GoToErrorFadeOut, ErrorWindowOnStageWait; dDvdErr_c fn_80107860 / 801079B0),
   most of dRomFontMgr_c (its loader thread's virtuals: the port loads the ROM font itself), four of
   dHbm::Manage_c's, the state manager's template copies dScBoot_c doesn't call on these paths (fn_8015C220 ..
   fn_8015C300, 8015DC10 .. 8015DD30), and a few anmChr helpers. A directed hook that presses Reset (a soft
   reset: dReset::Manage_c's state machine and the boot's reset states) and one that raises a disc / NAND error
   would reach most; they are covered by the A/B only where an input reaches them, i.e. not yet.
2. Names: most functions are named by address; dReset::Manage_c's state functions by their table index (the
   member-pointer table at 0x802F4A40 has no state names in the DOL); the unit at 0x800F2370 and the vtable
   0x8031BC14 are "by use". Field offsets stay numbers.
3. The register-verify list leaves out the constructors, allocating functions and the boot's thread waits
   (above); they are covered by the strict A/B only.
4. The no-save boot recipe (delete the save files from the run's nand copy) is not in tools/ab_inputs/README.md -
   left to the coordinator if it should be.
