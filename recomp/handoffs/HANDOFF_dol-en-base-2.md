# HANDOFF: stage 6, dol-en-base-2 (the enemy base classes 2/3: main program 0x800281C0-0x80035320)

Branch `stage6/dol-en-base-2`, from `main_working` 118d4ed (the latest at the time of pushing). One
new file, `runtime/gm_en_base_2.c`.

**STATUS:** done. Strict A/B on the user's PC (job dol-en-base-2-1): identical on all seven runs.

## Extent

`runtime/gm_en_base_2.c`: 366 functions, register-exact, structured (no gotos), all recompiled only
before. Reach: "runs" = called in the count runs (quicksave, no input, the two spawn runs below);
"self-test" = in RT_GM_SELFTEST=enbase2.

| range | class | functions | runs | self-test | either |
|---|---|---|---|---|---|
| 0x800281C0-0x8002A73F | daEnDfpakkun_c (the pipe fire piranha plants' base) | 53 | 24 | 18 | 36 |
| 0x8002A740-0x8002BCBF | daEnDoor_c (the doors' base) | 52 | 15 | 25 | 34 |
| 0x8002BCC0-0x8002C78F | daEnDpakkun_c (the pipe piranha plants) | 20 | 8 | 7 | 13 |
| 0x8002C790-0x8002EBAF | daEnDpakkunBase_c | 60 | 26 | 29 | 44 |
| 0x8002EBB0-0x80030E2F | daEnJimenPakkunBase_c (the ground piranha plants' base) | 58 | 18 | 22 | 34 |
| 0x80030E30-0x80032E2F | daEnKuriboBase_c (the Goombas' base) | 58 | 28 | 20 | 40 |
| 0x80032E30-0x8003531F | daEnLkuriboBase_c (the large Goombas' base) | 65 | 25 | 24 | 38 |
| all | | 366 | 144 | 145 | 239 |

Left recompiled (open items): the 45 StateID template copies in the range (gm_state_ids.c's kind;
dol_scope.py counts them as "template"); the three sStateStateMgr_c / sStateMgr_c
<dActorMultiState_c ...> methods (getMainStateID 0x80029580, getStateID 0x80029590, refreshState
0x80034700: mangled names that are no C identifier for hle_funcs.txt, as dol-en-base-1's three);
three weak copies whose names the RELs' symbol maps also have (m3d::banm_c::play 0x8002A1F0,
m3d::anmChrBlend_c::getType 0x8002A200, m3d::anmChr_c::getType 0x8002A210: listing one by name
would replace the REL copies too, and the link fails on duplicate orig_ symbols).

**Functions moved:** none (all 366 were recompiled only; none was in a transliteration file).

## Names

The symbol map's (config/symbols.txt) where it has them (FindRotationController,
daPlBase_c::getStarCount); the rest by address (`eb2_<5 hex>` statics, `fn_<address>` entries) with a
comment of what each calls. Section headers: the classes by their extents (HANDOFF_dol-scope.md).
Data addresses are #defines from the symbol map, vtables by their functions' class, strings by their
text, the rest D_<address>; float constants as F_<value> / D_<value>. Field offsets stay numbers.
(The virtuals are not yet named slot by slot against NSMBW-Decomp's headers as dol-en-base-1 did:
an open item.)

## How it was made

Converted from the recompiled bodies by the conversion scripts the dol-lib / dol-sound / lib-egg
rows used (prologue / epilogue folded into I2_FN / GM_FN + NV_R, the control flow structured: if /
else, for (;;) with GM_LOOP() on every back-edge, do { } while (0) merge blocks), calls to the
row's own functions through their `hle_` entries. One function by hand: **0x8002DE80** makes its
48-byte frame after two loads (gm_check_frames.py's late frame) - written with GM_FRAME(48) first
(the two loads read .rodata, not the stack, so the order is the same) and r31 saved / restored by
hand at sp + 44 as the PowerPC code does.

## Shared-file changes

- `runtime/hle_funcs.txt`: a new section at the end (366 names).
- `build.py` RUNTIME / `build_linux_clang.sh`: `gm_en_base_2` after `gm_en_base_1`.
- `tools/gm_prologues.py` RANGES: (0x800281C0, 0x80035320); `runtime/gm_prologue.c` regenerated.
- Calls by plain symbol to the now-listed functions switched to `hle_` entries (BL targets only):
  gm_en_05 (20), gm_en_09 (9), gm_en_11 (6), gm_en_13 (4), gm_en_14 (3).
- `tools/ab_local/lists/dol-en-base-2.txt`: this row's 366 names (the A/B job's `file:` list).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, build_linux_clang (zig cc).

**Strict A/B in this session** (native vs `RT_GM_VERIFY=orig:@tools/ab_local/lists/dol-en-base-2.txt`,
300 s each):

| input | fields compared | different |
|---|---|---|
| spawn A (s_stock_to_course, RT_WARP=0,0,0,0, RT_TEST_SPAWN = Goombas, Paragoomba, Mini / Big / Middle Goomba, the ground and pipe piranha plants, two doors) | 14,888 | 0 |
| spawn B (the same input; the other pipe fire piranha plants, the tower / castle / switch doors, second variants) | 12,307 | 0 |

spawn A: `RT_TEST_SPAWN=5390:51:0:160:0:kuribo;5400:52:0:200:32:kuribo;5410:53:0:240:0:kuriboMini;5420:291:0:280:0:kuriboBig;5430:290:0:320:0:kuriboBig;5440:99:0:360:0:pakkun;5450:101:0:400:0:pakkun;5460:100:0:440:0:pakkun;5470:102:0:480:0:pakkun;5480:91:0:520:0:pakkun;5490:92:0:560:64:pakkun;5500:93:0:600:0:pakkun;5510:94:0:640:0:pakkun;5520:95:0:680:0:pakkun;5530:228:0:-64:0:obj_door;5540:230:0:-128:0:obj_door_obake`

spawn B: `RT_TEST_SPAWN=5390:96:0:160:96:pakkun;5400:97:0:200:0:pakkun;5410:98:0:240:0:pakkun;5420:231:0:-64:0:obj_door_torideboss;5430:232:0:-160:0:obj_door_shiroboss;5440:229:0:-240:0:obj_door;5450:51:1:280:0:kuribo;5460:52:1:320:48:kuribo;5470:291:1:360:0:kuriboBig;5480:99:1:400:0:pakkun;5490:91:1:440:0:pakkun`

(Profiles: EN_KURIBO 51, EN_PATA_KURIBO 52, EN_MAME_KURIBO 53, EN_MIDDLE_KURIBO 290, EN_LARGE_KURIBO
291, EN_JIMEN_PAKKUN 99, EN_JIMEN_BIG_PAKKUN 100, EN_JIMEN_FPAKKUN 101, EN_JIMEN_BIG_FPAKKUN 102,
EN_UP / DOWN / RIGHT / LEFT_DOKAN_PAKKUN 91-94, ..._FPAKKUN 95-98, EN_DOOR 228, EN_SWITCHDOOR 229,
EN_OBAKEDOOR 230, EN_TORIDEDOOR 231, EN_CASTLEDOOR 232.)

**Strict A/B on the user's PC** (`list: file:tools/ab_local/lists/dol-en-base-2.txt`; spawnA /
spawnB = the two spawn runs above, 12,000 fields each):

```
A/B job dol-en-base-2-1 - IDENTICAL
stage6/dol-en-base-2 at 8faed9613284, windows, 31.8 min
  qs       native  32000 fields | vs PowerPC (366 natives): 32000 fields, 0 differ
  goal     native  12000 fields | vs PowerPC (366 natives): 12000 fields, 0 differ
  d        native  20000 fields | vs PowerPC (366 natives): 20000 fields, 0 differ
  roy      native  12000 fields | vs PowerPC (366 natives): 12000 fields, 0 differ
  tower    native   9000 fields | vs PowerPC (366 natives): 9000 fields, 0 differ
  spawnA   native  12000 fields | vs PowerPC (366 natives): 12000 fields, 0 differ
  spawnB   native  12000 fields | vs PowerPC (366 natives): 12000 fields, 0 differ
```

- Reach (`RT_GM_VERIFY=count:`): quicksave 57, no input 55, spawn A 125, spawn B adds some: 144 of 366
  in all, 0 different.
- Self-test `RT_GM_SELFTEST=enbase2` (from fn_8002A220, called on every frame of a course): 145 leaf
  functions x 300 rounds, 0 different.
- Register verify (`RT_GM_VERIFY=@<308> RT_GM_VERIFY_REGS=1`, quicksave and both spawn runs; the 58
  left out: constructors, destructors, the static initialisers, the creates / heaps / model and
  animation binds, Delete callers, the effect / score / coin creators): differences only in
  second-run artifacts -
  - poll counts: fn_80031210, fn_80031370, fn_8002AE50, fn_8002CBD0, fn_8002D0C0, fn_8002CE30 (one);
  - state already advanced by the first run (the states' executes: the second run starts from the
    position / timer / animation frame the first left): fn_8002CE30 (f1, a position one step
    further), fn_80031470 (f3), fn_800295A0 (f1 / r3: the animation frame), fn_80029990 / fn_8002D050
    (cr from the state the first run set), fn_800298A0 / fn_80029A20 / fn_80029C20 (memory: they
    change state through the vtable - the first run's changeState is already done);
  - fn_8002E5C0 (r3 / r4 bit 31): its callee fn_80241AA0 (g3d, a joint's rotation set) ORs 0x80000000
    into a dirty flag, which the second run's read sees already set;
  - fn_800320C0 (r7): left by its callee, an animation bind (an allocation) - a register verify
    artifact of the call chain.
  The strict A/B of the same inputs is identical (above).
- `python3 tools/gm_check_frames.py` and `python3 tools/check_jumptables.py`: nothing listed.

## CHANGELOG entry (draft)

- **Stage 6: dol-en-base-2 - the enemy base classes in the main program (2/3) native (366
  functions).** `runtime/gm_en_base_2.c`: 0x800281C0-0x8003531F - daEnDfpakkun_c (the pipe fire
  piranha plants), daEnDoor_c (the doors: normal, ghost house, tower, castle, switch),
  daEnDpakkun_c / daEnDpakkunBase_c (the pipe piranha plants), daEnJimenPakkunBase_c (the ground
  piranha plants), daEnKuriboBase_c (the Goombas) and daEnLkuriboBase_c (the large Goombas). All
  recompiled only before. Register-exact, structured (no gotos); named from the symbol map and by
  address. Verified: strict A/B identical on two spawn runs (Goombas of every size, the ground and
  pipe piranha plants, the doors) and job dol-en-base-2-1 on the user's PC; register verify, only
  second-run artifacts; self-test enbase2 145 x 300, 0 different. HANDOFF_dol-en-base-2.md.

## docs/DECOMP.md row (draft)

| dol-en-base-2: daEnDfpakkun_c, daEnDoor_c, daEnDpakkun_c / daEnDpakkunBase_c, daEnJimenPakkunBase_c, daEnKuriboBase_c, daEnLkuriboBase_c (main program 0x800281C0-0x8003531F, 366 recompiled only) | gm_en_base_2.c | 366 | track B, register-exact, structured; strict A/B (two spawn runs; job dol-en-base-2-1: qs, goal, d, roy, tower, spawns), regs, self-test enbase2 | **on** | 2026-12-16 (dol-en-base-2) |

## Open items

- 127 functions are reached neither by the runs nor by the self-test (239 of 366 are): the doors'
  opening / entering states (a player has to walk into one), the piranha plants' fireball and
  hit / death paths, the Goombas' rarer states (stacked, carried, the split of the large ones).
  They need a play that hits / enters them, or a directed hook.
- Name the virtuals slot by slot from the vtables (NSMBW-Decomp's headers, reference only), as
  dol-en-base-1 did.
- Left recompiled: the three sStateStateMgr_c / sStateMgr_c methods and the three weak copies
  (above); listing the weak copies needs recomp.py to list by address.
- The conversion scripts are not committed (as the earlier rows').
