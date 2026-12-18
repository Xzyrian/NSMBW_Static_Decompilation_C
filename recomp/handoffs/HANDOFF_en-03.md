# HANDOFF: stage 6, en-03 (the enemies EN_BLOCK .. EN_BOUNCE_BALL)

Branch `stage6/en-03`, from `stage6/en-02` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x809BEDC0-0x809CFFAF** (from EN_BLOCK's build to EN_BOYON's, the next row's first), 13 units, all in the new
**runtime/gm_en_03.c** (382 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x809BEDC0-0x809C07AF | EN_BLOCK (59) | daEnBlock_c (0x80ADB11C) | 2,088 | 1 | 30 |
| 0x809C07B0-0x809C21EF | EN_BLOCK_HATENA_ANGLE (532), EN_BLOCK_RENGA_ANGLE (533) | daEnBlockAngle_c (0x80ADB498) | 1,840 | 4 | 32 |
| 0x809C21F0-0x809C2E0F | EN_BLOCK_CLOUD (559) | daEnBlockCloud_c (0x80ADB924) | 1,968 | 2 | 20 |
| 0x809C2E10-0x809C407F | EN_BLOCK_HATENA_PLAYER (563), EN_BLOCK_RENGA_PLAYER (564) | daEnBlockHatenaPlayer_c (0x80ADBD34) | 1,800 | 2 | 25 |
| 0x809C4080-0x809C4DEF | EN_BLOCK_SOROBAN (520) | daEnBlockSoroban_c (0x80ADC158) | 1,944 | 1 | 20 |
| 0x809C4DF0-0x809C5FDF | EN_BLOCK_STAFFROLL (521) | daEnBlockStaffRoll_c (0x80ADC694) | 2,056 | 2 | 26 |
| 0x809C5FE0-0x809C6D1F | EN_BLSWICH (77), EN_BLPSWICH (78), EN_BLQSWICH (79) | daEnBlockSwich_c (0x80ADCA7C) | 1,792 | 2 | 21 |
| 0x809C6D20-0x809C7D7F | EN_BLOCK_HATENA_WATER (519) | daEnBlockWater_c (0x80ADCE34) | 1,824 | 2 | 23 |
| 0x809C7D80-0x809C8C0F | EN_BLUE_COIN (407) | daEnBlueCoin_c (0x80ADD21C) | 2,368 | 2 | 16 |
| 0x809C8C10-0x809C8D6F | EN_BLUR (603) | daEnBlur_c (0x80ADD8E0) | 1,344 | - | 6 |
| 0x809C8D70-0x809CDEAF | EN_BOMHEI (133) | daEnBomhei_c (0x80ADDBD8) | 1,888 | 14 | 88 |
| 0x809CDEB0-0x809CE70F | EN_BOOMERANGBROS (111) | daEnBoomerangbros_c (0x80ADE2E4) | 2,136 | - | 29 |
| 0x809CE710-0x809CFFAF | EN_BOUNCE_BALL (562) | daEnBounceBall_c (0x80ADE650) | 1,800 | 1 | 46 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnBlur_c, daEnBoomerangbros_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 50 from gm_en_enemies.c; 332 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 50 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-03, ... d_enemiesNP, linked 0x809BEDC0-0x809CFFAF", with the 382 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_03.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_03.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:59:0:64:32;4810:564:0:96:32;4820:521:0:128:32;4830:79:0:160:32;4840:603:0:192:32`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 382>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 13,904 | 0 |
| s_stock_1-1 (300 s) | 8,148 | 0 |
| d_no_input (300 s) | 17,615 | 0 |
| the goal recipe (420 s) | 22,533 | 0 |
| course 02-20 (`RT_TEST_POS=4800,2432,-656`) (200 s) | 11,063 | 0 |
| course 03-24, entrance 6 (`RT_TEST_POS=4800,4784,-272`) (200 s) | 11,532 | 0 |
| course 06-05, entrance 3 (200 s) | 11,861 | 0 |
| course 07-04 (200 s) | 14,442 | 0 |
| course 04-05 (200 s) | 12,738 | 0 |
| course 01-06, entrance 5 (`RT_TEST_POS=4800,4448,-416`) (200 s) | 12,161 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 382>` on the four stock inputs and the course / spawn runs):
**147 of the 382** run - daEnBlock_c 20 / 30, daEnBlockAngle_c 16 / 32, daEnBlockCloud_c 11 / 20, daEnBlockHatenaPlayer_c 17 / 25, daEnBlockSoroban_c 15 / 20, daEnBlockStaffRoll_c 5 / 26, daEnBlockSwich_c 10 / 21, daEnBlockWater_c 15 / 23, daEnBlueCoin_c 9 / 16, daEnBlur_c 0 / 6, daEnBomhei_c 26 / 88, daEnBoomerangbros_c 0 / 29, daEnBounceBall_c 3 / 46; with the self-test, **219**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=1 19 0 0 RT_TEST_POS=4800 2432 -656 | 10 | 20 | 1 |
| RT_WARP=2 23 0 6 RT_TEST_POS=4800 4784 -272 | 13 | 61 | 5 |
| RT_WARP=5 4 0 3 | 6 | 12 | 1 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- eb3_c8f80: the Bob-omb's angle (+0x102): every path ends in a state change (vtable + 212), and the state it enters (InIceLump) sets its angles with dGameCom::rndInt, from the seed the first run already stepped
- eb3_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- eb3_execute: a float of the object's (+0x5B8, a timer the walk steps) that the first run already moved
- eb3_executeState_Walk: the float at +0x5B8, as eb3_execute
- eb3_initializeState_InIceLump: the angles it sets with dGameCom::rndInt (+0x100 ..), from the seed the first run already stepped
- ebha_create: the word at +0x538, inside the dHeapAllocator at +1320 (createFrmHeap with size -1, all that is left): the two runs make their frame heaps from a game heap in different states (the first run's heap is still held), so what the allocator keeps differs (a pointer in one run, null in the other)
- ebhw_create: the word at +0x538, inside the dHeapAllocator at +1320 (createFrmHeap with size -1, all that is left): the two runs make their frame heaps from a game heap in different states (the first run's heap is still held), so what the allocator keeps differs (a pointer in one run, null in the other), as ebha_create
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en03`, s_stock_quicksave): 99 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **29,700 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_BLOCK .. EN_BOUNCE_BALL (en-03)
daEnBlock_c, daEnBlockAngle_c, daEnBlockCloud_c, daEnBlockHatenaPlayer_c, daEnBlockSoroban_c, daEnBlockStaffRoll_c, daEnBlockSwich_c, daEnBlockWater_c, daEnBlueCoin_c, daEnBlur_c, daEnBomhei_c, daEnBoomerangbros_c and daEnBounceBall_c (d_enemiesNP, 0x809BEDC0-0x809CFFAF) are native: 382 functions in gm_en_03.c, structured, their states named from the StateIDs; 50 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 6 course runs.

## DECOMP.md row (draft)

| en-03 | gm_en_03.c: EN_BLOCK .. EN_BOUNCE_BALL, 17 profiles in 13 units (382 functions) | strict A/B identical (4 inputs + 6 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en03 |

## Open items

1. Unreached (163 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBlock_c 9, daEnBlockAngle_c 9, daEnBlockCloud_c 4, daEnBlockHatenaPlayer_c 7, daEnBlockSoroban_c 3, daEnBlockStaffRoll_c 14, daEnBlockSwich_c 5, daEnBlockWater_c 5, daEnBlueCoin_c 5, daEnBlur_c 3, daEnBomhei_c 53, daEnBoomerangbros_c 16, daEnBounceBall_c 30.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
