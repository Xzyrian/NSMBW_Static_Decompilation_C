# HANDOFF: stage 6, en-04 (the enemies EN_BOYON .. EN_COIN)

Branch `stage6/en-04`, from `stage6/en-03` with main_working 82017b4 merged in: merge the earlier en rows first, or this one brings them.

## Extents

d_enemiesNP, linked **0x809CFFB0-0x809E4E5F** (from EN_BOYON's build to EN_COIN_ANGLE's, the next row's first), 14 units, all in the new
**runtime/gm_en_04.c** (392 functions):

| unit (linked) | profiles (id) | class (vtable) | size | states | functions |
|---|---|---|---|---|---|
| 0x809CFFB0-0x809D00CF | EN_BOYON (119) | daEnBoyon_c (0x80ADEA50) | 1,320 | - | 7 |
| 0x809D00D0-0x809D048F | EN_BKBLOCK (71) | daEnBkblock_c (0x80ADECDC) | 1,736 | - | 8 |
| 0x809D0490-0x809D270F | EN_BUBBLE (80) | daEnBubble_c (0x80ADF068) | 2,944 | 3 | 42 |
| 0x809D2710-0x809D3B7F | EN_BUBBLE_CONTROL (365) | daEnBubbleControl_c (0x80ADF518) | 26,960 | - | 17 |
| 0x809D3B80-0x809D465F | EN_CANNON_BULLET (347) | daEnCannonBullet_c (0x80ADF828) | 1,464 | 1 | 16 |
| 0x809D4660-0x809D4BBF | EN_CASTLEDOOR (232) | daEnCastledoor_c (0x80ADFB68) | 1,504 | - | 16 |
| 0x809D4BC0-0x809D5BEF | EN_CHIKUWA_BLOCK (468) | daEnChikuwa_c (0x80ADFE60) | 1,728 | 3 | 22 |
| 0x809D5BF0-0x809D771F | EN_CHOCHIN_ANKOH (325) | daEnChochinAnkoh_c (0x80AE0238) | 1,760 | 4 | 38 |
| 0x809D7720-0x809D8BAF | EN_CHOROBON (144) | daEnChorobon_c (0x80AE0678) | 1,728 | 3 | 35 |
| 0x809D8BB0-0x809DBD2F | EN_CHOROPU (348) | daEnChoropu_c (0x80AE0B1C) | 2,176 | 10 | 58 |
| 0x809DBD30-0x809DCABF | EN_CLIFF_CHIKUWA_BLOCK (469) | daEnCliffChikuwa_c (0x80AE1108) | 1,584 | 3 | 19 |
| 0x809DCAC0-0x809DF89F | EN_CLOUD (328) | daEnCloud_c (0x80AE1558) | 39,520 | - | 16 |
| 0x809DF8A0-0x809E09FF | EN_CLOUDLT (396) | daEnCloudlt_c (0x80AE1888) | 7,216 | - | 12 |
| 0x809E0A00-0x809E4E5F | EN_COIN (401) | daEnCoin_c (0x80AE1BB4) | 2,760 | 16 | 86 |

Names: the classes' from the StateID names their static inits register, or made from their profiles where the unit registers none (daEnBoyon_c, daEnBkblock_c, daEnBubbleControl_c, daEnCastledoor_c, daEnCloud_c, daEnCloudlt_c); the virtuals by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's by NSMBW-Decomp's d_enemy.hpp). No upstream source for these classes. The functions left "(by use)" carry a comment of their calls and fields ("not read further"); helpers whose calls say what they are are named so ("probably" in the comment). **Left where they are:** the StateID template copies (gm_state_ids.c's generated entries).

**Functions moved:** 62 from gm_en_enemies.c; 330 were recompiled only.

## Shared-file changes

- runtime/gm_en_enemies.c: the 62 bodies and `E()` lines removed.
- runtime/hle_funcs.txt: their old lines removed; a section at the end, "track B (stage 6):
  en-04, ... d_enemiesNP, linked 0x809CFFB0-0x809E4E5F", with the 392 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux):
  gm_en_04.
- runtime/gm_prologue.c: regenerated (tools/gm_prologues.py) - the new entries.

Other runtime files: calls by plain symbol to functions this row lists now use their `hle_` entries (wire step; see the diff). The self-test lives in gm_en_04.c; the course runs use obj-01's `RT_TEST_SPAWN`.

## How it was made

As the obj rows (the same scripts): converted, the frame locals kept (the dropped-access check), restructured (no gotos; loops the restructurer left entered at their test made structured by a script, and the rest by hand where noted), the vtables from the builds' inlined constructors, dBaseActor_c's fields named (AC_*), named. The scripts check that no #define is defined twice and that no macro is redefined.

## Directed tests

No new hook. The course runs (x_mixed.txt, 200 s) warp into the courses that place these profiles (`RT_WARP`, `RT_TEST_POS` where the object is far from the entrance; the courses come from an index of every course's sprites mapped through the sprite table); obj-01's `RT_TEST_SPAWN` creates in 1-1 the ones no course places (`4800:119:0:64:32;4810:71:0:96:32;4820:347:0:128:32:houdai_ball;4830:468:0:160:32:obj_chikuwa_block`).

## Verification

The user's orig/ + disc, the common environment, a fresh nand/ per run, the committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:<all 392>`:

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (480 s) | 26,636 | 0 |
| s_stock_1-1 (300 s) | 16,634 | 0 |
| d_no_input (300 s) | 21,260 | 0 |
| the goal recipe (420 s) | 22,756 | 0 |
| 1-1, `RT_TEST_SPAWN` (`4800:119:0:64:32;4810:71:0:96:32;4820:347:0:128:32:houdai_ball;4830:468:0:160:32:obj_chikuwa_block`) (200 s) | 12,049 | 0 |
| course 06-04 (`RT_TEST_POS=4800,1696,-688`) (200 s) | 11,322 | 0 |
| course 02-24 (200 s) | 6,860 | 0 |
| course 08-04, area 2 (200 s) | 5,883 | 0 |
| course 01-24, entrance 1 (200 s) | 11,027 | 0 |
| course 07-03 (`RT_TEST_POS=4800,832,-568`) (200 s) | 11,460 | 0 |
| course 02-04, entrance 9 (200 s) | 12,823 | 0 |

All course runs: x_mixed.txt, 200 s.

**Reach** (`RT_GM_VERIFY=count:<all 392>` on the four stock inputs and the course / spawn runs):
**195 of the 392** run - daEnBoyon_c 5 / 7, daEnBkblock_c 7 / 8, daEnBubble_c 25 / 42, daEnBubbleControl_c 10 / 17, daEnCannonBullet_c 12 / 16, daEnCastledoor_c 15 / 16, daEnChikuwa_c 14 / 22, daEnChochinAnkoh_c 21 / 38, daEnChorobon_c 17 / 35, daEnChoropu_c 39 / 58, daEnCliffChikuwa_c 1 / 19, daEnCloud_c 8 / 16, daEnCloudlt_c 8 / 12, daEnCoin_c 13 / 86; with the self-test, **260**.

**Register verify** (`RT_GM_VERIFY=<the reached ones without the builds, constructors,
destructors, creates, model set-ups, static inits, doDeletes, the state machines' templates and
the draws> RT_GM_VERIFY_REGS=1`):

| run | functions reached | calls | with differences |
|---|---|---|---|
| RT_WARP=0 0 0 0 "RT_TEST_SPAWN=4800 119 0 64 32;4810 71 0 96 32;4820 347 0 128 32 houdai_ball;4830 468 0 160 32 obj_chikuwa_block" | 19 | 4,205 | 1 |
| RT_WARP=5 3 0 0 RT_TEST_POS=4800 1696 -688 | 18 | 2,075 | 4 |
| RT_WARP=1 23 0 0 | 22 | 113 | 7 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same state: loops over the actor lists and timers the first run already stepped, the registers its callees leave, the objects' counters, animation frames and collider links it already moved):
- ec2_calcModel_8ef0: poll counts only: its callees run by their hle_ entries in the native version (native loops, not counted)
- ec2_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- ec2_doDelete: poll counts: what it frees the first run already freed, and its callees run by their hle_ entries
- ec2_dtor: poll counts, as ec2_doDelete
- ec4_draw: cr0 only (a volatile field), left by its callees
- enb_create: poll counts only, the native (second) run a few loop iterations more: it walks the actor and collider lists the first run already added to
- enb_d1650: a byte of the bubble's (+0x771) it sets with dGameCom::rndInt, from the seed the first run already stepped
- enb_d1740: f1, a volatile register: the frame of the animation at +1860 (its vtable's + 20), which the first run already stepped
- enb_d1ac0: the random drift at +0x6C4, as enb_execute
- enb_execute: a float of the bubble's (+0x6C4) that its random drift (enb_d1ac0: the LCG step 0x19660D / 0x3C6EF35F it passes on) sets from the seed the first run already stepped
- enb_executeState_UpMove: the random drift at +0x6C4, as enb_execute
- enb_mvtF2E8_C: r3, a volatile register: the conversion word (0x80000000 | n) of an animation frame the first run already stepped
The strict A/B of the same runs is identical.

**Self-test** (`RT_GM_SELFTEST=en04`, x_mixed, `RT_WARP=0,0,0,0`): 95 functions x 300 rounds over a scratch
object whose words are small numbers or pointers into the scratch - the low 128 KB compared and
put back too: **28,500 calls, 0 different**.

## CHANGELOG entry (draft)

### Stage 6: the enemies EN_BOYON .. EN_COIN (en-04)
daEnBoyon_c, daEnBkblock_c, daEnBubble_c, daEnBubbleControl_c, daEnCannonBullet_c, daEnCastledoor_c, daEnChikuwa_c, daEnChochinAnkoh_c, daEnChorobon_c, daEnChoropu_c, daEnCliffChikuwa_c, daEnCloud_c, daEnCloudlt_c and daEnCoin_c (d_enemiesNP, 0x809CFFB0-0x809E4E5F) are native: 392 functions in gm_en_04.c, structured, their states named from the StateIDs; 62 moved out of the transliteration. Strict A/B identical on quicksave / 1-1 / no input / goal and 7 course runs.

## DECOMP.md row (draft)

| en-04 | gm_en_04.c: EN_BOYON .. EN_COIN, 14 profiles in 14 units (392 functions) | strict A/B identical (4 inputs + 7 course / RT_TEST_SPAWN runs), register verify, count reach, self-test en04 |

## Open items

1. Unreached (132 with the self-test): mostly the classes' later states and their helpers that need a player's action or a fight won (a recorded input), and the deleting destructors; by class: daEnBubble_c 12, daEnBubbleControl_c 4, daEnCannonBullet_c 3, daEnCastledoor_c 1, daEnChikuwa_c 3, daEnChochinAnkoh_c 10, daEnChorobon_c 14, daEnChoropu_c 17, daEnCliffChikuwa_c 12, daEnCloud_c 7, daEnCloudlt_c 4, daEnCoin_c 45.
2. Class-specific fields beyond dBaseActor_c's and the state machines stay numeric.
3. ab_inputs/README.md could list the course runs (docs, left to the coordinator).
