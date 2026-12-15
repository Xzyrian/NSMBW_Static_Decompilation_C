/* gm_en_17.c - d_enemiesNP's units linked 0x80AAB410-0x80ABBD4F: the profiles built there -
 * daEnSuperBigPileLeft_c / daEnSuperBigPileRight_c (EN_SUPER_BIGPILE_LEFT / _RIGHT: the giant
 * skewers, daEnBlockMain_c's), daEnSwitchdoor_c (EN_SWITCHDOOR),
 * daEnSyncroBarnar_c (EN_SYNCRO_BARNAR: the fire burners that fire in step), daEnTarzanrope_c
 * (EN_TARZANROPE), daEnTeresa_c (EN_TERESA and EN_BIG_TERESA: the Boo, one class), daEnTestman_c
 * (EN_TESTMAN: a test actor on Larry's model), daEnTobiPuku_c (EN_TOBIPUKU: the jumping cheep
 * cheep), daEnTogeMet_c (EN_TOGEMET: the spike top), daEnTogeTekkyu_c (EN_TOGETEKKYU: the spiked
 * ball), daEnTogezo_c (EN_TOGEZO: the spiny), daEnToridedoor_c (EN_TORIDEDOOR: the tower boss's
 * door), daEnTrplnWall_c (EN_TRPLN_WALL), daEnUnizoo_c (EN_UNIZOO, and EN_UNIRA's class derived
 * from it: the sea urchins) and daEnDokanWakidashi_c (DOKAN_WAKIDASHI: the pipe that spawns
 * enemies): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_en-17.md). Functions that were in gm_en_enemies.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; daEnBlockMain_c's from its vtable's symbols for the classes that inherit from
 * it; past those, vfXXX); the states from the sFStateID_c PTMFs; the superID getters of the
 * virtual states (sFStateVirtualID_c) by what they return; the helpers by gm_en_enemies.c's names
 * where it had them, else by address (<unit>_fXXXX) with their calls in the comment. Assigned by a
 * script over the module's data (HANDOFF_en-17.md); not here: the StateID template copies
 * (gm_state_ids.c). NSMBW-Decomp has no source for these units.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos: loops, if / else, a skip flag where a branch leaves a nested block), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define SPL_SIZE            1704        /* daEnSuperBigPileLeft_c */
#define SPR_SIZE            1704        /* daEnSuperBigPileRight_c */
#define SD_SIZE             1504        /* daEnSwitchdoor_c */
#define SYB_SIZE            3080        /* daEnSyncroBarnar_c */
#define TR_SIZE             1320        /* daEnTarzanrope_c */
#define TER_SIZE            2536        /* daEnTeresa_c */
#define TM_SIZE             1472        /* daEnTestman_c */
#define TP_SIZE             1816        /* daEnTobiPuku_c */
#define TGM_SIZE            2040        /* daEnTogeMet_c */
#define TT_SIZE             1688        /* daEnTogeTekkyu_c */
#define TZ_SIZE             2528        /* daEnTogezo_c */
#define TD_SIZE             1504        /* daEnToridedoor_c */
#define TW_SIZE             1600        /* daEnTrplnWall_c */
#define UZ_SIZE             1648        /* daEnUnizoo_c */
#define DW_SIZE             960         /* daEnDokanWakidashi_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define SPL_SID_BASE        0x80B1B6D0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SPL_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define SPR_SID_BASE        0x80B1B750u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SPR_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define SYB_SID_BASE        0x80B1B7D0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SYB_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define TER_SID_BASE        0x80B1B890u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define TER_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define TM_SID_BASE         0x80B1B950u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define TM_SID_LEN          0x90        /* (their extent, from the addresses the body uses) */
#define TP_SID_BASE         0x80B1B9D0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define TP_SID_LEN          0x50        /* (their extent, from the addresses the body uses) */
#define TGM_SID_BASE        0x80B1BA10u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define TGM_SID_LEN         0x1B0       /* (their extent, from the addresses the body uses) */
#define TT_SID_BASE         0x80B1BCC0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define TT_SID_LEN          0x110       /* (their extent, from the addresses the body uses) */
#define TZ_SID_BASE         0x80B1BDC0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define TZ_SID_LEN          0x50        /* (their extent, from the addresses the body uses) */
#define UZ_SID_BASE         0x80B1BE00u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define UZ_SID_LEN          0x190       /* (their extent, from the addresses the body uses) */
/* the fields (fBase_c's, dBaseActor_c's; the classes' own stay numeric - HANDOFF open item) */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z */
#define AC_SCALE_X          220         /* dBaseActor_c: mVec3_c mScale */
#define AC_SCALE_Y          224         /* dBaseActor_c: mScale.y */
#define AC_SCALE_Z          228         /* dBaseActor_c: mScale.z */
#define AC_SPEED_X          232         /* dBaseActor_c: mVec3_c mSpeed */
#define AC_SPEED_Y          236         /* dBaseActor_c: mSpeed.y */
#define AC_SPEED_Z          240         /* dBaseActor_c: mSpeed.z */
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z */
/* the addresses the bodies use (the units' data, the main program's) */
#define DW_RO_5040          0x80AD5040u /* 16f (rodata, by use) */
#define DW_RO_5050          0x80AD5050u /* -16f (rodata, by use) */
#define DW_RO_5060          0x80AD5060u /* -2500f (rodata, by use) */
#define DW_RO_5068          0x80AD5068u /* 16f (rodata, by use) */
#define DW_RO_5078          0x80AD5078u /* -16f (rodata, by use) */
#define DW_RO_5088          0x80AD5088u /* 0x00710071 (rodata, by use) */
#define DW_RO_5098          0x80AD5098u /* u32 0 (rodata, by use) */
#define DW_RO_50C8          0x80AD50C8u /* 16f (rodata, by use) */
#define DW_RO_50CC          0x80AD50CCu /* -16f (rodata, by use) */
#define DW_RO_50D0          0x80AD50D0u /* u32 0 (rodata, by use) */
#define DW_RO_50D4          0x80AD50D4u /* 8f (rodata, by use) */
#define DW_RO_50D8          0x80AD50D8u /* 28f (rodata, by use) */
#define DW_RO_50DC          0x80AD50DCu /* 32f (rodata, by use) */
#define DW_RO_50E0          0x80AD50E0u /* -32f (rodata, by use) */
#define DW_RO_50E4          0x80AD50E4u /* -15f (rodata, by use) */
#define DW_RO_50E8          0x80AD50E8u /* 24f (rodata, by use) */
#define DW_RO_50EC          0x80AD50ECu /* -24f (rodata, by use) */
#define DW_RO_50F0          0x80AD50F0u /* -25f (rodata, by use) */
#define DW_RO_50F4          0x80AD50F4u /* 25f (rodata, by use) */
#define DW_RO_50F8          0x80AD50F8u /* 0.5f (rodata, by use) */
#define DW_VTABLE           0x80B0D31Cu /* daEnDokanWakidashi_c's vtable */
#define D_802EE7A0          0x802EE7A0u /* (by use) */
#define D_802EE7A4          0x802EE7A4u /* (by use) */
#define D_802EE7A8          0x802EE7A8u /* (by use) */
#define D_802EE7B0          0x802EE7B0u /* (by use) */
#define D_802EE7B4          0x802EE7B4u /* (by use) */
#define D_802EE7B8          0x802EE7B8u /* (by use) */
#define D_802EE7BC          0x802EE7BCu /* (by use) */
#define D_802EE7C0          0x802EE7C0u /* (by use) */
#define D_802EE7C4          0x802EE7C4u /* (by use) */
#define D_802EE7C8          0x802EE7C8u /* (by use) */
#define D_802EE7CC          0x802EE7CCu /* (by use) */
#define D_802EE7E0          0x802EE7E0u /* (by use) */
#define D_802EE7E4          0x802EE7E4u /* (by use) */
#define D_802EE7E8          0x802EE7E8u /* (by use) */
#define D_802EE7F0          0x802EE7F0u /* (by use) */
#define D_802EE7F4          0x802EE7F4u /* (by use) */
#define D_802EE7F8          0x802EE7F8u /* (by use) */
#define D_802EE7FC          0x802EE7FCu /* (by use) */
#define D_802EE800          0x802EE800u /* (by use) */
#define D_802EE804          0x802EE804u /* (by use) */
#define D_802EE808          0x802EE808u /* (by use) */
#define D_802EE80C          0x802EE80Cu /* (by use) */
#define D_802EE810          0x802EE810u /* (by use) */
#define D_802EE814          0x802EE814u /* (by use) */
#define D_802EE818          0x802EE818u /* (by use) */
#define D_802EE81C          0x802EE81Cu /* (by use) */
#define D_802EE820          0x802EE820u /* (by use) */
#define D_802EE821          0x802EE821u /* (by use) */
#define D_802EE824          0x802EE824u /* (by use) */
#define D_802EE828          0x802EE828u /* (by use) */
#define D_802EE82C          0x802EE82Cu /* (by use) */
#define D_802EE830          0x802EE830u /* (by use) */
#define D_802FD328          0x802FD328u /* __ptmf_null (by use) */
#define D_802FD32C          0x802FD32Cu /* (by use) */
#define D_802FD330          0x802FD330u /* (by use) */
#define D_80303658          0x80303658u /* (by use) */
#define D_80305F10          0x80305F10u /* (by use) */
#define D_803063F8          0x803063F8u /* (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_80329578          0x80329578u /* __vt__Q23m3d11anmTexSrt_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_8032989C          0x8032989Cu /* __vt__Q23mEf16levelOneEffect_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80353090          0x80353090u /* (by use) */
#define D_803539E4          0x803539E4u /* (by use) */
#define D_80353BA4          0x80353BA4u /* (by use) */
#define D_80353BE4          0x80353BE4u /* (by use) */
#define D_80353C24          0x80353C24u /* (by use) */
#define D_80353C64          0x80353C64u /* (by use) */
#define D_80353CA8          0x80353CA8u /* (by use) */
#define D_80353CE8          0x80353CE8u /* (by use) */
#define D_80353DA8          0x80353DA8u /* (by use) */
#define D_80357BB4          0x80357BB4u /* StateID_DieFumi__5dEn_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_803759B8          0x803759B8u /* (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429CA8          0x80429CA8u /* mActPlayerInfo__9daPyMng_c (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D19          0x80429D19u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D24          0x80429D24u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429D40          0x80429D40u /* m_instance__11dActorMng_c (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429F10          0x80429F10u /* m_instance__11dEnemyMng_c (by use) */
#define D_80429FB0          0x80429FB0u /* (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A078          0x8042A078u /* m_instance__16dSwitchFlagMng_c (by use) */
#define D_8042B6B0          0x8042B6B0u /* (by use) */
#define D_8042BB08          0x8042BB08u /* (by use) */
#define D_8042BB0C          0x8042BB0Cu /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_8042C1B8          0x8042C1B8u /* (by use) */
#define D_8042C1BC          0x8042C1BCu /* (by use) */
#define D_8042C1C0          0x8042C1C0u /* (by use) */
#define D_8042C298          0x8042C298u /* smc_BOYON_TIME__12dEnBoyoMng_c (by use) */
#define D_8042C29C          0x8042C29Cu /* smc_DELTA_SCALE__12dEnBoyoMng_c (by use) */
#define D_8042C2D0          0x8042C2D0u /* (by use) */
#define D_8042C2D4          0x8042C2D4u /* (by use) */
#define D_8042C2D8          0x8042C2D8u /* (by use) */
#define D_8042C2DC          0x8042C2DCu /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_809D2910          0x809D2910u /* (by use) */
#define D_80AABF30          0x80AABF30u /* (by use) */
#define D_80AACD90          0x80AACD90u /* (by use) */
#define D_80AAE130          0x80AAE130u /* (by use) */
#define D_80AAE190          0x80AAE190u /* (by use) */
#define D_80AB0FF0          0x80AB0FF0u /* (by use) */
#define D_80AB1A50          0x80AB1A50u /* (by use) */
#define D_80AB28D0          0x80AB28D0u /* (by use) */
#define D_80AB58A0          0x80AB58A0u /* (by use) */
#define D_80AB5900          0x80AB5900u /* (by use) */
#define D_80AB7240          0x80AB7240u /* (by use) */
#define D_80AB7E90          0x80AB7E90u /* (by use) */
#define D_80AB87B0          0x80AB87B0u /* (by use) */
#define D_80ABB260          0x80ABB260u /* (by use) */
#define D_80ABB2C0          0x80ABB2C0u /* (by use) */
#define SD_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define SD_RO_49E0          0x80AD49E0u /* u32 0 (rodata, by use) */
#define SD_RO_49E4          0x80AD49E4u /* 24f (rodata, by use) */
#define SD_VTABLE           0x80B0A28Cu /* daEnSwitchdoor_c's vtable */
#define SPL_BSS_B6D8        0x80B1B6D8u /* (bss, by use) */
#define SPL_BSS_B6E4        0x80B1B6E4u /* (bss, by use) */
#define SPL_BSS_B6F0        0x80B1B6F0u /* (bss, by use) */
#define SPL_BSS_B6F4        0x80B1B6F4u /* (bss, by use) */
#define SPL_BSS_B6F8        0x80B1B6F8u /* (bss, by use) */
#define SPL_BSS_B6FC        0x80B1B6FCu /* (bss, by use) */
#define SPL_BSS_B700        0x80B1B700u /* (bss, by use) */
#define SPL_BSS_B704        0x80B1B704u /* (bss, by use) */
#define SPL_BSS_B708        0x80B1B708u /* (bss, by use) */
#define SPL_BSS_B70C        0x80B1B70Cu /* (bss, by use) */
#define SPL_BSS_B710        0x80B1B710u /* (bss, by use) */
#define SPL_BSS_B714        0x80B1B714u /* (bss, by use) */
#define SPL_BSS_B718        0x80B1B718u /* (bss, by use) */
#define SPL_BSS_B724        0x80B1B724u /* (bss, by use) */
#define SPL_BSS_B730        0x80B1B730u /* (bss, by use) */
#define SPL_BSS_B734        0x80B1B734u /* (bss, by use) */
#define SPL_BSS_B738        0x80B1B738u /* (bss, by use) */
#define SPL_BSS_B73C        0x80B1B73Cu /* (bss, by use) */
#define SPL_BSS_B740        0x80B1B740u /* (bss, by use) */
#define SPL_BSS_B744        0x80B1B744u /* (bss, by use) */
#define SPL_BSS_B748        0x80B1B748u /* (bss, by use) */
#define SPL_BSS_B74C        0x80B1B74Cu /* (bss, by use) */
#define SPL_BSS_B750        0x80B1B750u /* (bss, by use) */
#define SPL_BSS_B754        0x80B1B754u /* (bss, by use) */
#define SPL_DATA_9D80       0x80B09D80u /* (data, by use) */
#define SPL_DATA_9D84       0x80B09D84u /* (data, by use) */
#define SPL_DATA_9D88       0x80B09D88u /* (data, by use) */
#define SPL_DATA_9D8C       0x80B09D8Cu /* (data, by use) */
#define SPL_DATA_9D90       0x80B09D90u /* (data, by use) */
#define SPL_DATA_9D94       0x80B09D94u /* (data, by use) */
#define SPL_DATA_9D98       0x80B09D98u /* (data, by use) */
#define SPL_DATA_9D9C       0x80B09D9Cu /* (data, by use) */
#define SPL_DATA_9DA0       0x80B09DA0u /* (data, by use) */
#define SPL_DATA_9DA4       0x80B09DA4u /* (data, by use) */
#define SPL_DATA_9DA8       0x80B09DA8u /* (data, by use) */
#define SPL_DATA_9DAC       0x80B09DACu /* (data, by use) */
#define SPL_DATA_9DB0       0x80B09DB0u /* (data, by use) */
#define SPL_DATA_9DB4       0x80B09DB4u /* (data, by use) */
#define SPL_DATA_9DB8       0x80B09DB8u /* (data, by use) */
#define SPL_DATA_9DBC       0x80B09DBCu /* (data, by use) */
#define SPL_DATA_9DC0       0x80B09DC0u /* (data, by use) */
#define SPL_DATA_9DC4       0x80B09DC4u /* (data, by use) */
#define SPL_DATA_9DC8       0x80B09DC8u /* "daEnSuperBigPileLeft_c::StateID_GoMove" (data, by use) */
#define SPL_DATA_9DF0       0x80B09DF0u /* "daEnSuperBigPileLeft_c::StateID_RetMove" (data, by use) */
#define SPL_DATA_9E18       0x80B09E18u /* (data, by use) */
#define SPL_PROFILE         0x80B09A88u /* the profile EN_SUPER_BIGPILE_LEFT (id 184, its build first) and the unit's data after it */
#define SPL_RO_48C0         0x80AD48C0u /* u32 0 (rodata, by use) */
#define SPL_RO_48E4         0x80AD48E4u /* 8f (rodata, by use) */
#define SPL_RO_490C         0x80AD490Cu /* 1f (rodata, by use) */
#define SPL_RO_4910         0x80AD4910u /* -1f (rodata, by use) */
#define SPL_RO_4914         0x80AD4914u /* 16f (rodata, by use) */
#define SPL_RO_4918         0x80AD4918u /* -16f (rodata, by use) */
#define SPL_RO_491C         0x80AD491Cu /* u32 0 (rodata, by use) */
#define SPL_RO_4920         0x80AD4920u /* "D*@" (rodata, by use) */
#define SPL_RO_4924         0x80AD4924u /* 664f (rodata, by use) */
#define SPL_RO_4928         0x80AD4928u /* 32f (rodata, by use) */
#define SPL_RO_492C         0x80AD492Cu /* 9f (rodata, by use) */
#define SPL_RO_4930         0x80AD4930u /* 48f (rodata, by use) */
#define SPL_RO_4934         0x80AD4934u /* 1280f (rodata, by use) */
#define SPL_RO_4938         0x80AD4938u /* 226f (rodata, by use) */
#define SPL_VTABLE          0x80B09A94u /* daEnSuperBigPileLeft_c's vtable */
#define SPR_BSS_B758        0x80B1B758u /* (bss, by use) */
#define SPR_BSS_B764        0x80B1B764u /* (bss, by use) */
#define SPR_BSS_B770        0x80B1B770u /* (bss, by use) */
#define SPR_BSS_B774        0x80B1B774u /* (bss, by use) */
#define SPR_BSS_B778        0x80B1B778u /* (bss, by use) */
#define SPR_BSS_B77C        0x80B1B77Cu /* (bss, by use) */
#define SPR_BSS_B780        0x80B1B780u /* (bss, by use) */
#define SPR_BSS_B784        0x80B1B784u /* (bss, by use) */
#define SPR_BSS_B788        0x80B1B788u /* (bss, by use) */
#define SPR_BSS_B78C        0x80B1B78Cu /* (bss, by use) */
#define SPR_BSS_B790        0x80B1B790u /* (bss, by use) */
#define SPR_BSS_B794        0x80B1B794u /* (bss, by use) */
#define SPR_BSS_B798        0x80B1B798u /* (bss, by use) */
#define SPR_BSS_B7A4        0x80B1B7A4u /* (bss, by use) */
#define SPR_BSS_B7B0        0x80B1B7B0u /* (bss, by use) */
#define SPR_BSS_B7B4        0x80B1B7B4u /* (bss, by use) */
#define SPR_BSS_B7B8        0x80B1B7B8u /* (bss, by use) */
#define SPR_BSS_B7BC        0x80B1B7BCu /* (bss, by use) */
#define SPR_BSS_B7C0        0x80B1B7C0u /* (bss, by use) */
#define SPR_BSS_B7C4        0x80B1B7C4u /* (bss, by use) */
#define SPR_BSS_B7C8        0x80B1B7C8u /* (bss, by use) */
#define SPR_BSS_B7CC        0x80B1B7CCu /* (bss, by use) */
#define SPR_BSS_B7D0        0x80B1B7D0u /* (bss, by use) */
#define SPR_BSS_B7D4        0x80B1B7D4u /* (bss, by use) */
#define SPR_DATA_A178       0x80B0A178u /* (data, by use) */
#define SPR_DATA_A17C       0x80B0A17Cu /* (data, by use) */
#define SPR_DATA_A180       0x80B0A180u /* (data, by use) */
#define SPR_DATA_A184       0x80B0A184u /* (data, by use) */
#define SPR_DATA_A188       0x80B0A188u /* (data, by use) */
#define SPR_DATA_A18C       0x80B0A18Cu /* (data, by use) */
#define SPR_DATA_A190       0x80B0A190u /* (data, by use) */
#define SPR_DATA_A194       0x80B0A194u /* (data, by use) */
#define SPR_DATA_A198       0x80B0A198u /* (data, by use) */
#define SPR_DATA_A19C       0x80B0A19Cu /* (data, by use) */
#define SPR_DATA_A1A0       0x80B0A1A0u /* (data, by use) */
#define SPR_DATA_A1A4       0x80B0A1A4u /* (data, by use) */
#define SPR_DATA_A1A8       0x80B0A1A8u /* (data, by use) */
#define SPR_DATA_A1AC       0x80B0A1ACu /* (data, by use) */
#define SPR_DATA_A1B0       0x80B0A1B0u /* (data, by use) */
#define SPR_DATA_A1B4       0x80B0A1B4u /* (data, by use) */
#define SPR_DATA_A1B8       0x80B0A1B8u /* (data, by use) */
#define SPR_DATA_A1BC       0x80B0A1BCu /* (data, by use) */
#define SPR_DATA_A1C0       0x80B0A1C0u /* "daEnSuperBigPileRight_c::StateID_GoMove" (data, by use) */
#define SPR_DATA_A1E8       0x80B0A1E8u /* "daEnSuperBigPileRight_c::StateID_RetMove" (data, by use) */
#define SPR_DATA_A214       0x80B0A214u /* (data, by use) */
#define SPR_PROFILE         0x80B09E80u /* the profile EN_SUPER_BIGPILE_RIGHT (id 183, its build first) and the unit's data after it */
#define SPR_RO_4950         0x80AD4950u /* u32 0 (rodata, by use) */
#define SPR_RO_4974         0x80AD4974u /* -8f (rodata, by use) */
#define SPR_RO_499C         0x80AD499Cu /* 16f (rodata, by use) */
#define SPR_RO_49A0         0x80AD49A0u /* -16f (rodata, by use) */
#define SPR_RO_49A4         0x80AD49A4u /* 1f (rodata, by use) */
#define SPR_RO_49A8         0x80AD49A8u /* -1f (rodata, by use) */
#define SPR_RO_49AC         0x80AD49ACu /* u32 0 (rodata, by use) */
#define SPR_RO_49B0         0x80AD49B0u /* -681f (rodata, by use) */
#define SPR_RO_49B4         0x80AD49B4u /* 664f (rodata, by use) */
#define SPR_RO_49B8         0x80AD49B8u /* 32f (rodata, by use) */
#define SPR_RO_49BC         0x80AD49BCu /* -9f (rodata, by use) */
#define SPR_RO_49C0         0x80AD49C0u /* 48f (rodata, by use) */
#define SPR_RO_49C4         0x80AD49C4u /* 1280f (rodata, by use) */
#define SPR_RO_49C8         0x80AD49C8u /* 226f (rodata, by use) */
#define SPR_VTABLE          0x80B09E8Cu /* daEnSuperBigPileRight_c's vtable */
#define SYB_BSS_1888        0x80B11888u /* (bss, by use) */
#define SYB_BSS_18B4        0x80B118B4u /* (bss, by use) */
#define SYB_BSS_18F4        0x80B118F4u /* (bss, by use) */
#define SYB_BSS_B7D8        0x80B1B7D8u /* (bss, by use) */
#define SYB_BSS_B7E8        0x80B1B7E8u /* (bss, by use) */
#define SYB_BSS_B7F4        0x80B1B7F4u /* (bss, by use) */
#define SYB_BSS_B7F8        0x80B1B7F8u /* (bss, by use) */
#define SYB_BSS_B7FC        0x80B1B7FCu /* (bss, by use) */
#define SYB_BSS_B800        0x80B1B800u /* (bss, by use) */
#define SYB_BSS_B804        0x80B1B804u /* (bss, by use) */
#define SYB_BSS_B808        0x80B1B808u /* (bss, by use) */
#define SYB_BSS_B80C        0x80B1B80Cu /* (bss, by use) */
#define SYB_BSS_B810        0x80B1B810u /* (bss, by use) */
#define SYB_BSS_B814        0x80B1B814u /* (bss, by use) */
#define SYB_BSS_B818        0x80B1B818u /* (bss, by use) */
#define SYB_BSS_B824        0x80B1B824u /* (bss, by use) */
#define SYB_BSS_B830        0x80B1B830u /* (bss, by use) */
#define SYB_BSS_B834        0x80B1B834u /* (bss, by use) */
#define SYB_BSS_B838        0x80B1B838u /* (bss, by use) */
#define SYB_BSS_B83C        0x80B1B83Cu /* (bss, by use) */
#define SYB_BSS_B840        0x80B1B840u /* (bss, by use) */
#define SYB_BSS_B844        0x80B1B844u /* (bss, by use) */
#define SYB_BSS_B848        0x80B1B848u /* (bss, by use) */
#define SYB_BSS_B84C        0x80B1B84Cu /* (bss, by use) */
#define SYB_BSS_B850        0x80B1B850u /* (bss, by use) */
#define SYB_BSS_B854        0x80B1B854u /* (bss, by use) */
#define SYB_BSS_B858        0x80B1B858u /* (bss, by use) */
#define SYB_BSS_B864        0x80B1B864u /* (bss, by use) */
#define SYB_BSS_B870        0x80B1B870u /* (bss, by use) */
#define SYB_BSS_B874        0x80B1B874u /* (bss, by use) */
#define SYB_BSS_B878        0x80B1B878u /* (bss, by use) */
#define SYB_BSS_B87C        0x80B1B87Cu /* (bss, by use) */
#define SYB_BSS_B880        0x80B1B880u /* (bss, by use) */
#define SYB_BSS_B884        0x80B1B884u /* (bss, by use) */
#define SYB_BSS_B888        0x80B1B888u /* (bss, by use) */
#define SYB_BSS_B88C        0x80B1B88Cu /* (bss, by use) */
#define SYB_BSS_B890        0x80B1B890u /* (bss, by use) */
#define SYB_BSS_B894        0x80B1B894u /* (bss, by use) */
#define SYB_DATA_6C3C       0x80AD6C3Cu /* (data, by use) */
#define SYB_DATA_A564       0x80B0A564u /* "Wm_en_firebrnsign" (data, by use) */
#define SYB_DATA_A578       0x80B0A578u /* "Wm_en_firebrnsignind" (data, by use) */
#define SYB_DATA_A860       0x80B0A860u /* (data, by use) */
#define SYB_DATA_A864       0x80B0A864u /* (data, by use) */
#define SYB_DATA_A868       0x80B0A868u /* (data, by use) */
#define SYB_DATA_A86C       0x80B0A86Cu /* (data, by use) */
#define SYB_DATA_A870       0x80B0A870u /* (data, by use) */
#define SYB_DATA_A874       0x80B0A874u /* (data, by use) */
#define SYB_DATA_A878       0x80B0A878u /* (data, by use) */
#define SYB_DATA_A87C       0x80B0A87Cu /* (data, by use) */
#define SYB_DATA_A880       0x80B0A880u /* (data, by use) */
#define SYB_DATA_A884       0x80B0A884u /* (data, by use) */
#define SYB_DATA_A888       0x80B0A888u /* (data, by use) */
#define SYB_DATA_A88C       0x80B0A88Cu /* (data, by use) */
#define SYB_DATA_A890       0x80B0A890u /* (data, by use) */
#define SYB_DATA_A894       0x80B0A894u /* (data, by use) */
#define SYB_DATA_A898       0x80B0A898u /* (data, by use) */
#define SYB_DATA_A89C       0x80B0A89Cu /* (data, by use) */
#define SYB_DATA_A8A0       0x80B0A8A0u /* (data, by use) */
#define SYB_DATA_A8A4       0x80B0A8A4u /* (data, by use) */
#define SYB_DATA_A8A8       0x80B0A8A8u /* "daEnSyncroBarnar_c::StateID_Syncro" (data, by use) */
#define SYB_DATA_A8CC       0x80B0A8CCu /* "daEnSyncroBarnar_c::StateID_Wait" (data, by use) */
#define SYB_DATA_A8F0       0x80B0A8F0u /* "daEnSyncroBarnar_c::StateID_Fire" (data, by use) */
#define SYB_DATA_A914       0x80B0A914u /* (data, by use) */
#define SYB_DATA_A948       0x80B0A948u /* (data, by use) */
#define SYB_PROFILE         0x80B0A540u /* the profile EN_SYNCRO_BARNAR (id 154, its build first) and the unit's data after it */
#define SYB_PTMF            0x80B0A83Cu /* StateID_Syncro's functions as PTMFs (finalize, execute, initialize, 12 bytes each) */
#define SYB_RO_49E8         0x80AD49E8u /* 54f (rodata, by use) */
#define SYB_RO_49F8         0x80AD49F8u /* u32 0 (rodata, by use) */
#define SYB_RO_4A08         0x80AD4A08u /* 46f (rodata, by use) */
#define SYB_RO_4A18         0x80AD4A18u /* 5f (rodata, by use) */
#define SYB_RO_4A28         0x80AD4A28u /* 128f (rodata, by use) */
#define SYB_RO_4A30         0x80AD4A30u /* u32 0 (rodata, by use) */
#define SYB_RO_4A60         0x80AD4A60u /* 0.8f (rodata, by use) */
#define SYB_RO_4A64         0x80AD4A64u /* 48f (rodata, by use) */
#define SYB_RO_4A68         0x80AD4A68u /* 0.5f (rodata, by use) */
#define SYB_RO_4A6C         0x80AD4A6Cu /* 8f (rodata, by use) */
#define SYB_RO_4A70         0x80AD4A70u /* 5f (rodata, by use) */
#define SYB_RO_4A74         0x80AD4A74u /* 16f (rodata, by use) */
#define SYB_RO_4A78         0x80AD4A78u /* 10f (rodata, by use) */
#define SYB_RO_4A80         0x80AD4A80u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define SYB_RO_4A88         0x80AD4A88u /* 1f (rodata, by use) */
#define SYB_RO_4A8C         0x80AD4A8Cu /* u32 0 (rodata, by use) */
#define SYB_RO_4A90         0x80AD4A90u /* 5500f (rodata, by use) */
#define SYB_VTABLE          0x80B0A590u /* daEnSyncroBarnar_c's vtable */
#define TD_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define TD_DATA_C55C        0x80B0C55Cu /* "g3d/obj_door_torideboss.brres" (data, by use) */
#define TD_DATA_C57C        0x80B0C57Cu /* "obj_door_torideboss" (data, by use) */
#define TD_RO_4E98          0x80AD4E98u /* u32 0 (rodata, by use) */
#define TD_RO_4EBC          0x80AD4EBCu /* u32 0 (rodata, by use) */
#define TD_RO_4EC0          0x80AD4EC0u /* 128f (rodata, by use) */
#define TD_RO_4EC4          0x80AD4EC4u /* 1f (rodata, by use) */
#define TD_VTABLE           0x80B0C590u /* daEnToridedoor_c's vtable */
#define TER_BSS_B898        0x80B1B898u /* (bss, by use) */
#define TER_BSS_B8A8        0x80B1B8A8u /* (bss, by use) */
#define TER_BSS_B8B4        0x80B1B8B4u /* (bss, by use) */
#define TER_BSS_B8B8        0x80B1B8B8u /* (bss, by use) */
#define TER_BSS_B8BC        0x80B1B8BCu /* (bss, by use) */
#define TER_BSS_B8C0        0x80B1B8C0u /* (bss, by use) */
#define TER_BSS_B8C4        0x80B1B8C4u /* (bss, by use) */
#define TER_BSS_B8C8        0x80B1B8C8u /* (bss, by use) */
#define TER_BSS_B8CC        0x80B1B8CCu /* (bss, by use) */
#define TER_BSS_B8D0        0x80B1B8D0u /* (bss, by use) */
#define TER_BSS_B8D4        0x80B1B8D4u /* (bss, by use) */
#define TER_BSS_B8D8        0x80B1B8D8u /* (bss, by use) */
#define TER_BSS_B8E8        0x80B1B8E8u /* (bss, by use) */
#define TER_BSS_B8F4        0x80B1B8F4u /* (bss, by use) */
#define TER_BSS_B8F8        0x80B1B8F8u /* (bss, by use) */
#define TER_BSS_B8FC        0x80B1B8FCu /* (bss, by use) */
#define TER_BSS_B900        0x80B1B900u /* (bss, by use) */
#define TER_BSS_B904        0x80B1B904u /* (bss, by use) */
#define TER_BSS_B908        0x80B1B908u /* (bss, by use) */
#define TER_BSS_B90C        0x80B1B90Cu /* (bss, by use) */
#define TER_BSS_B910        0x80B1B910u /* (bss, by use) */
#define TER_BSS_B914        0x80B1B914u /* (bss, by use) */
#define TER_BSS_B918        0x80B1B918u /* (bss, by use) */
#define TER_BSS_B928        0x80B1B928u /* (bss, by use) */
#define TER_BSS_B934        0x80B1B934u /* (bss, by use) */
#define TER_BSS_B938        0x80B1B938u /* (bss, by use) */
#define TER_BSS_B93C        0x80B1B93Cu /* (bss, by use) */
#define TER_BSS_B940        0x80B1B940u /* (bss, by use) */
#define TER_BSS_B944        0x80B1B944u /* (bss, by use) */
#define TER_BSS_B948        0x80B1B948u /* (bss, by use) */
#define TER_BSS_B94C        0x80B1B94Cu /* (bss, by use) */
#define TER_BSS_B950        0x80B1B950u /* (bss, by use) */
#define TER_BSS_B954        0x80B1B954u /* (bss, by use) */
#define TER_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define TER_DATA_8198       0x80AD8198u /* (data, by use) */
#define TER_DATA_AC28       0x80B0AC28u /* "Wm_en_teresavanish" (data, by use) */
#define TER_DATA_AC3C       0x80B0AC3Cu /* "g3d/teresa.brres" (data, by use) */
#define TER_DATA_AC50       0x80B0AC50u /* "teresa" (data, by use) */
#define TER_DATA_AC58       0x80B0AC58u /* "teresaA" (data, by use) */
#define TER_DATA_AC60       0x80B0AC60u /* "wait" (data, by use) */
#define TER_DATA_AC68       0x80B0AC68u /* "shay_teresaA" (data, by use) */
#define TER_DATA_AC78       0x80B0AC78u /* "teresaB" (data, by use) */
#define TER_DATA_AC80       0x80B0AC80u /* "shay_teresaB" (data, by use) */
#define TER_DATA_AC90       0x80B0AC90u /* "fog" (data, by use) */
#define TER_DATA_ACB0       0x80B0ACB0u /* (data, by use) */
#define TER_DATA_ACE0       0x80B0ACE0u /* (data, by use) */
#define TER_DATA_ACE8       0x80B0ACE8u /* "Wm_en_spindamage" (data, by use) */
#define TER_DATA_ACFC       0x80B0ACFCu /* "Wm_en_killervanish" (data, by use) */
#define TER_DATA_AD10       0x80B0AD10u /* "Wm_en_teresatail" (data, by use) */
#define TER_DATA_B09C       0x80B0B09Cu /* (data, by use) */
#define TER_PROFILE         0x80B0AC10u /* the profile EN_TERESA (id 176, its build first) and the unit's data after it */
#define TER_PTMF            0x80B0AFD8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define TER_RO_4A98         0x80AD4A98u /* 0xFFFFFFFF (rodata, by use) */
#define TER_RO_4AB4         0x80AD4AB4u /* 1f (rodata, by use) */
#define TER_RO_4AC0         0x80AD4AC0u /* 0x2000E000 (rodata, by use) */
#define TER_RO_4AC4         0x80AD4AC4u /* 0x0400FC00 (rodata, by use) */
#define TER_RO_4AC8         0x80AD4AC8u /* u32 0 (rodata, by use) */
#define TER_RO_4AEC         0x80AD4AECu /* u32 0 (rodata, by use) */
#define TER_RO_4B10         0x80AD4B10u /* 4.65f (rodata, by use) */
#define TER_RO_4B14         0x80AD4B14u /* u32 0 (rodata, by use) */
#define TER_RO_4B18         0x80AD4B18u /* 8f (rodata, by use) */
#define TER_RO_4B1C         0x80AD4B1Cu /* 48f (rodata, by use) */
#define TER_RO_4B20         0x80AD4B20u /* 11f (rodata, by use) */
#define TER_RO_4B24         0x80AD4B24u /* 32f (rodata, by use) */
#define TER_RO_4B28         0x80AD4B28u /* 0.5f (rodata, by use) */
#define TER_RO_4B2C         0x80AD4B2Cu /* 2.7f (rodata, by use) */
#define TER_RO_4B30         0x80AD4B30u /* 0.00390625f (rodata, by use) */
#define TER_RO_4B34         0x80AD4B34u /* 3f (rodata, by use) */
#define TER_RO_4B38         0x80AD4B38u /* 24f (rodata, by use) */
#define TER_RO_4B3C         0x80AD4B3Cu /* 1f (rodata, by use) */
#define TER_RO_4B40         0x80AD4B40u /* u32 0 (rodata, by use) */
#define TER_RO_4B48         0x80AD4B48u /* u32 0 (rodata, by use) */
#define TER_RO_4B68         0x80AD4B68u /* "Nnk(" (rodata, by use) */
#define TER_RO_4B70         0x80AD4B70u /* 0.625f (rodata, by use) */
#define TER_RO_4B80         0x80AD4B80u /* 0.625f (rodata, by use) */
#define TER_RO_4B90         0x80AD4B90u /* 0.0078125f (rodata, by use) */
#define TER_RO_4BA0         0x80AD4BA0u /* 0.0078125f (rodata, by use) */
#define TER_RO_4BB0         0x80AD4BB0u /* 4f (rodata, by use) */
#define TER_STR_MOVE        0x80B0B044u /* "daEnTeresa_c::StateID_Move" */
#define TER_STR_RECOVER     0x80B0B07Cu /* "daEnTeresa_c::StateID_Recover" */
#define TER_STR_STOP        0x80B0B060u /* "daEnTeresa_c::StateID_Stop" */
#define TER_VTABLE          0x80B0AD28u /* daEnTeresa_c's vtable */
#define TGM_BSS_BA18        0x80B1BA18u /* (bss, by use) */
#define TGM_BSS_BA1C        0x80B1BA1Cu /* (bss, by use) */
#define TGM_BSS_BA20        0x80B1BA20u /* (bss, by use) */
#define TGM_BSS_BA24        0x80B1BA24u /* (bss, by use) */
#define TGM_BSS_BA28        0x80B1BA28u /* (bss, by use) */
#define TGM_BSS_BA2C        0x80B1BA2Cu /* (bss, by use) */
#define TGM_BSS_BA30        0x80B1BA30u /* (bss, by use) */
#define TGM_BSS_BA34        0x80B1BA34u /* (bss, by use) */
#define TGM_BSS_BA38        0x80B1BA38u /* (bss, by use) */
#define TGM_BSS_BA48        0x80B1BA48u /* (bss, by use) */
#define TGM_BSS_BA54        0x80B1BA54u /* (bss, by use) */
#define TGM_BSS_BA58        0x80B1BA58u /* (bss, by use) */
#define TGM_BSS_BA5C        0x80B1BA5Cu /* (bss, by use) */
#define TGM_BSS_BA60        0x80B1BA60u /* (bss, by use) */
#define TGM_BSS_BA64        0x80B1BA64u /* (bss, by use) */
#define TGM_BSS_BA68        0x80B1BA68u /* (bss, by use) */
#define TGM_BSS_BA6C        0x80B1BA6Cu /* (bss, by use) */
#define TGM_BSS_BA70        0x80B1BA70u /* (bss, by use) */
#define TGM_BSS_BA74        0x80B1BA74u /* (bss, by use) */
#define TGM_BSS_BA78        0x80B1BA78u /* (bss, by use) */
#define TGM_BSS_BA88        0x80B1BA88u /* (bss, by use) */
#define TGM_BSS_BA94        0x80B1BA94u /* (bss, by use) */
#define TGM_BSS_BA98        0x80B1BA98u /* (bss, by use) */
#define TGM_BSS_BA9C        0x80B1BA9Cu /* (bss, by use) */
#define TGM_BSS_BAA0        0x80B1BAA0u /* (bss, by use) */
#define TGM_BSS_BAA4        0x80B1BAA4u /* (bss, by use) */
#define TGM_BSS_BAA8        0x80B1BAA8u /* (bss, by use) */
#define TGM_BSS_BAAC        0x80B1BAACu /* (bss, by use) */
#define TGM_BSS_BAB0        0x80B1BAB0u /* (bss, by use) */
#define TGM_BSS_BAB4        0x80B1BAB4u /* (bss, by use) */
#define TGM_BSS_BAB8        0x80B1BAB8u /* (bss, by use) */
#define TGM_BSS_BAC8        0x80B1BAC8u /* (bss, by use) */
#define TGM_BSS_BAD4        0x80B1BAD4u /* (bss, by use) */
#define TGM_BSS_BAD8        0x80B1BAD8u /* (bss, by use) */
#define TGM_BSS_BADC        0x80B1BADCu /* (bss, by use) */
#define TGM_BSS_BAE0        0x80B1BAE0u /* (bss, by use) */
#define TGM_BSS_BAE4        0x80B1BAE4u /* (bss, by use) */
#define TGM_BSS_BAE8        0x80B1BAE8u /* (bss, by use) */
#define TGM_BSS_BAEC        0x80B1BAECu /* (bss, by use) */
#define TGM_BSS_BAF0        0x80B1BAF0u /* (bss, by use) */
#define TGM_BSS_BAF4        0x80B1BAF4u /* (bss, by use) */
#define TGM_BSS_BAF8        0x80B1BAF8u /* (bss, by use) */
#define TGM_BSS_BB08        0x80B1BB08u /* (bss, by use) */
#define TGM_BSS_BB14        0x80B1BB14u /* (bss, by use) */
#define TGM_BSS_BB18        0x80B1BB18u /* (bss, by use) */
#define TGM_BSS_BB1C        0x80B1BB1Cu /* (bss, by use) */
#define TGM_BSS_BB20        0x80B1BB20u /* (bss, by use) */
#define TGM_BSS_BB24        0x80B1BB24u /* (bss, by use) */
#define TGM_BSS_BB28        0x80B1BB28u /* (bss, by use) */
#define TGM_BSS_BB2C        0x80B1BB2Cu /* (bss, by use) */
#define TGM_BSS_BB30        0x80B1BB30u /* (bss, by use) */
#define TGM_BSS_BB34        0x80B1BB34u /* (bss, by use) */
#define TGM_BSS_BB38        0x80B1BB38u /* (bss, by use) */
#define TGM_BSS_BB44        0x80B1BB44u /* (bss, by use) */
#define TGM_BSS_BB50        0x80B1BB50u /* (bss, by use) */
#define TGM_BSS_BB54        0x80B1BB54u /* (bss, by use) */
#define TGM_BSS_BB58        0x80B1BB58u /* (bss, by use) */
#define TGM_BSS_BB5C        0x80B1BB5Cu /* (bss, by use) */
#define TGM_BSS_BB60        0x80B1BB60u /* (bss, by use) */
#define TGM_BSS_BB64        0x80B1BB64u /* (bss, by use) */
#define TGM_BSS_BB68        0x80B1BB68u /* (bss, by use) */
#define TGM_BSS_BB6C        0x80B1BB6Cu /* (bss, by use) */
#define TGM_BSS_BB70        0x80B1BB70u /* (bss, by use) */
#define TGM_BSS_BB74        0x80B1BB74u /* (bss, by use) */
#define TGM_BSS_BB78        0x80B1BB78u /* (bss, by use) */
#define TGM_BSS_BB84        0x80B1BB84u /* (bss, by use) */
#define TGM_BSS_BB90        0x80B1BB90u /* (bss, by use) */
#define TGM_BSS_BB94        0x80B1BB94u /* (bss, by use) */
#define TGM_BSS_BB98        0x80B1BB98u /* (bss, by use) */
#define TGM_BSS_BB9C        0x80B1BB9Cu /* (bss, by use) */
#define TGM_BSS_BBA0        0x80B1BBA0u /* (bss, by use) */
#define TGM_BSS_BBA4        0x80B1BBA4u /* (bss, by use) */
#define TGM_BSS_BBA8        0x80B1BBA8u /* (bss, by use) */
#define TGM_BSS_BBAC        0x80B1BBACu /* (bss, by use) */
#define TGM_BSS_BBB0        0x80B1BBB0u /* (bss, by use) */
#define TGM_BSS_BBB4        0x80B1BBB4u /* (bss, by use) */
#define TGM_BSS_BBB8        0x80B1BBB8u /* (bss, by use) */
#define TGM_BSS_BBC0        0x80B1BBC0u /* (bss, by use) */
#define TGM_BSS_BBC4        0x80B1BBC4u /* (bss, by use) */
#define TGM_BSS_BBC8        0x80B1BBC8u /* (bss, by use) */
#define TGM_BSS_BBCC        0x80B1BBCCu /* (bss, by use) */
#define TGM_BSS_BBD0        0x80B1BBD0u /* (bss, by use) */
#define TGM_BSS_BBD4        0x80B1BBD4u /* (bss, by use) */
#define TGM_BSS_BBD8        0x80B1BBD8u /* (bss, by use) */
#define TGM_BSS_BBDC        0x80B1BBDCu /* (bss, by use) */
#define TGM_BSS_BBE0        0x80B1BBE0u /* (bss, by use) */
#define TGM_BSS_BBE8        0x80B1BBE8u /* (bss, by use) */
#define TGM_BSS_BBEC        0x80B1BBECu /* (bss, by use) */
#define TGM_BSS_BBF0        0x80B1BBF0u /* (bss, by use) */
#define TGM_BSS_BBF4        0x80B1BBF4u /* (bss, by use) */
#define TGM_BSS_BBF8        0x80B1BBF8u /* (bss, by use) */
#define TGM_BSS_BBFC        0x80B1BBFCu /* (bss, by use) */
#define TGM_BSS_BC00        0x80B1BC00u /* (bss, by use) */
#define TGM_BSS_BC04        0x80B1BC04u /* (bss, by use) */
#define TGM_BSS_BC08        0x80B1BC08u /* (bss, by use) */
#define TGM_BSS_BC10        0x80B1BC10u /* (bss, by use) */
#define TGM_BSS_BC14        0x80B1BC14u /* (bss, by use) */
#define TGM_BSS_BC18        0x80B1BC18u /* (bss, by use) */
#define TGM_BSS_BC1C        0x80B1BC1Cu /* (bss, by use) */
#define TGM_BSS_BC20        0x80B1BC20u /* (bss, by use) */
#define TGM_BSS_BC24        0x80B1BC24u /* (bss, by use) */
#define TGM_BSS_BC28        0x80B1BC28u /* (bss, by use) */
#define TGM_BSS_BC2C        0x80B1BC2Cu /* (bss, by use) */
#define TGM_BSS_BC30        0x80B1BC30u /* (bss, by use) */
#define TGM_BSS_BC38        0x80B1BC38u /* (bss, by use) */
#define TGM_BSS_BC3C        0x80B1BC3Cu /* (bss, by use) */
#define TGM_BSS_BC40        0x80B1BC40u /* (bss, by use) */
#define TGM_BSS_BC44        0x80B1BC44u /* (bss, by use) */
#define TGM_BSS_BC48        0x80B1BC48u /* (bss, by use) */
#define TGM_BSS_BC4C        0x80B1BC4Cu /* (bss, by use) */
#define TGM_BSS_BC50        0x80B1BC50u /* (bss, by use) */
#define TGM_BSS_BC54        0x80B1BC54u /* (bss, by use) */
#define TGM_BSS_BC58        0x80B1BC58u /* (bss, by use) */
#define TGM_BSS_BC5C        0x80B1BC5Cu /* (bss, by use) */
#define TGM_BSS_BC60        0x80B1BC60u /* (bss, by use) */
#define TGM_BSS_BC64        0x80B1BC64u /* (bss, by use) */
#define TGM_BSS_BC68        0x80B1BC68u /* (bss, by use) */
#define TGM_BSS_BC6C        0x80B1BC6Cu /* (bss, by use) */
#define TGM_BSS_BC70        0x80B1BC70u /* (bss, by use) */
#define TGM_BSS_BC74        0x80B1BC74u /* (bss, by use) */
#define TGM_BSS_BC78        0x80B1BC78u /* (bss, by use) */
#define TGM_BSS_BC80        0x80B1BC80u /* (bss, by use) */
#define TGM_BSS_BC84        0x80B1BC84u /* (bss, by use) */
#define TGM_BSS_BC88        0x80B1BC88u /* (bss, by use) */
#define TGM_BSS_BC8C        0x80B1BC8Cu /* (bss, by use) */
#define TGM_BSS_BC90        0x80B1BC90u /* (bss, by use) */
#define TGM_BSS_BC94        0x80B1BC94u /* (bss, by use) */
#define TGM_BSS_BC98        0x80B1BC98u /* (bss, by use) */
#define TGM_BSS_BC9C        0x80B1BC9Cu /* (bss, by use) */
#define TGM_BSS_BCA0        0x80B1BCA0u /* (bss, by use) */
#define TGM_BSS_BCA8        0x80B1BCA8u /* (bss, by use) */
#define TGM_BSS_BCAC        0x80B1BCACu /* (bss, by use) */
#define TGM_BSS_BCB0        0x80B1BCB0u /* (bss, by use) */
#define TGM_BSS_BCB4        0x80B1BCB4u /* (bss, by use) */
#define TGM_BSS_BCB8        0x80B1BCB8u /* (bss, by use) */
#define TGM_BSS_BCBC        0x80B1BCBCu /* (bss, by use) */
#define TGM_BSS_BCC0        0x80B1BCC0u /* (bss, by use) */
#define TGM_BSS_BCC4        0x80B1BCC4u /* (bss, by use) */
#define TGM_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define TGM_DATA_B89C       0x80B0B89Cu /* "g3d/met_toge.brres" (data, by use) */
#define TGM_DATA_B8B0       0x80B0B8B0u /* "met_toge" (data, by use) */
#define TGM_DATA_B8BC       0x80B0B8BCu /* "walk" (data, by use) */
#define TGM_DATA_B8C4       0x80B0B8C4u /* "met_toge_shell" (data, by use) */
#define TGM_DATA_BC00       0x80B0BC00u /* (data, by use) */
#define TGM_DATA_BC04       0x80B0BC04u /* (data, by use) */
#define TGM_DATA_BC08       0x80B0BC08u /* (data, by use) */
#define TGM_DATA_BC0C       0x80B0BC0Cu /* (data, by use) */
#define TGM_DATA_BC10       0x80B0BC10u /* (data, by use) */
#define TGM_DATA_BC14       0x80B0BC14u /* (data, by use) */
#define TGM_DATA_BC18       0x80B0BC18u /* (data, by use) */
#define TGM_DATA_BC1C       0x80B0BC1Cu /* (data, by use) */
#define TGM_DATA_BC20       0x80B0BC20u /* (data, by use) */
#define TGM_DATA_BC24       0x80B0BC24u /* (data, by use) */
#define TGM_DATA_BC28       0x80B0BC28u /* (data, by use) */
#define TGM_DATA_BC2C       0x80B0BC2Cu /* (data, by use) */
#define TGM_DATA_BC30       0x80B0BC30u /* (data, by use) */
#define TGM_DATA_BC34       0x80B0BC34u /* (data, by use) */
#define TGM_DATA_BC38       0x80B0BC38u /* (data, by use) */
#define TGM_DATA_BC3C       0x80B0BC3Cu /* (data, by use) */
#define TGM_DATA_BC40       0x80B0BC40u /* (data, by use) */
#define TGM_DATA_BC44       0x80B0BC44u /* (data, by use) */
#define TGM_DATA_BCFC       0x80B0BCFCu /* (data, by use) */
#define TGM_DATA_BD30       0x80B0BD30u /* (data, by use) */
#define TGM_PROFILE         0x80B0B890u /* the profile EN_TOGEMET (id 87, its build first) and the unit's data after it */
#define TGM_PTMF            0x80B0BB70u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define TGM_RO_4CA8         0x80AD4CA8u /* 0.25f (rodata, by use) */
#define TGM_RO_4CAC         0x80AD4CACu /* u32 0 (rodata, by use) */
#define TGM_RO_4CD0         0x80AD4CD0u /* 2.01172f (rodata, by use) */
#define TGM_RO_4CD8         0x80AD4CD8u /* u32 0 (rodata, by use) */
#define TGM_RO_4CE4         0x80AD4CE4u /* 1f (rodata, by use) */
#define TGM_RO_4CE8         0x80AD4CE8u /* u32 0 (rodata, by use) */
#define TGM_RO_4CEC         0x80AD4CECu /* 16f (rodata, by use) */
#define TGM_RO_4CF0         0x80AD4CF0u /* 3f (rodata, by use) */
#define TGM_RO_4CF4         0x80AD4CF4u /* 8f (rodata, by use) */
#define TGM_RO_4CF8         0x80AD4CF8u /* -8f (rodata, by use) */
#define TGM_RO_4CFC         0x80AD4CFCu /* 24f (rodata, by use) */
#define TGM_RO_4D00         0x80AD4D00u /* 0.0625f (rodata, by use) */
#define TGM_RO_4D08         0x80AD4D08u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define TGM_RO_4D10         0x80AD4D10u /* -16f (rodata, by use) */
#define TGM_RO_4D14         0x80AD4D14u /* 0.00390625f (rodata, by use) */
#define TGM_RO_4D18         0x80AD4D18u /* 0.03125f (rodata, by use) */
#define TGM_RO_4D20         0x80AD4D20u /* 0xFFFFFFFF (rodata, by use) */
#define TGM_RO_4D28         0x80AD4D28u /* 10f (rodata, by use) */
#define TGM_RO_4D2C         0x80AD4D2Cu /* 11f (rodata, by use) */
#define TGM_RO_4D30         0x80AD4D30u /* 1.15f (rodata, by use) */
#define TGM_RO_4D34         0x80AD4D34u /* -10f (rodata, by use) */
#define TGM_RO_4D38         0x80AD4D38u /* 18f (rodata, by use) */
#define TGM_RO_4D3C         0x80AD4D3Cu /* -2f (rodata, by use) */
#define TGM_RO_4D40         0x80AD4D40u /* 0.5f (rodata, by use) */
#define TGM_RO_4D44         0x80AD4D44u /* 32f (rodata, by use) */
#define TGM_RO_4D48         0x80AD4D48u /* 5500f (rodata, by use) */
#define TGM_RO_4D4C         0x80AD4D4Cu /* 2f (rodata, by use) */
#define TGM_RO_4D50         0x80AD4D50u /* u32 0 (rodata, by use) */
#define TGM_RO_4D58         0x80AD4D58u /* 0.525f (rodata, by use) */
#define TGM_RO_4D5C         0x80AD4D5Cu /* 0.25f (rodata, by use) */
#define TGM_RO_4D60         0x80AD4D60u /* -384f (rodata, by use) */
#define TGM_RO_4D64         0x80AD4D64u /* 4500f (rodata, by use) */
#define TGM_RO_4D68         0x80AD4D68u /* 0x0100FF00 (rodata, by use) */
#define TGM_RO_4D6C         0x80AD4D6Cu /* -3f (rodata, by use) */
#define TGM_RO_4D70         0x80AD4D70u /* -0.1875f (rodata, by use) */
#define TGM_RO_4D74         0x80AD4D74u /* 0x0100FF00 (rodata, by use) */
#define TGM_RO_4D78         0x80AD4D78u /* -0.25f (rodata, by use) */
#define TGM_STR_DIEBREAK    0x80B0BCA0u /* "daEnTogeMet_c::StateID_DieBreak" */
#define TGM_STR_DIEFALL     0x80B0BCDCu /* "daEnTogeMet_c::StateID_DieFall" */
#define TGM_STR_ICE         0x80B0BCC0u /* "daEnTogeMet_c::StateID_Ice" */
#define TGM_STR_TURN        0x80B0BC64u /* "daEnTogeMet_c::StateID_Turn" */
#define TGM_STR_WALK        0x80B0BC48u /* "daEnTogeMet_c::StateID_Walk" */
#define TGM_STR_WINDTURN    0x80B0BC80u /* "daEnTogeMet_c::StateID_WindTurn" */
#define TGM_VTABLE          0x80B0B8D8u /* daEnTogeMet_c's vtable */
#define TM_BSS_B958         0x80B1B958u /* (bss, by use) */
#define TM_BSS_B968         0x80B1B968u /* (bss, by use) */
#define TM_BSS_B974         0x80B1B974u /* (bss, by use) */
#define TM_BSS_B978         0x80B1B978u /* (bss, by use) */
#define TM_BSS_B97C         0x80B1B97Cu /* (bss, by use) */
#define TM_BSS_B980         0x80B1B980u /* (bss, by use) */
#define TM_BSS_B984         0x80B1B984u /* (bss, by use) */
#define TM_BSS_B988         0x80B1B988u /* (bss, by use) */
#define TM_BSS_B98C         0x80B1B98Cu /* (bss, by use) */
#define TM_BSS_B990         0x80B1B990u /* (bss, by use) */
#define TM_BSS_B994         0x80B1B994u /* (bss, by use) */
#define TM_BSS_B998         0x80B1B998u /* (bss, by use) */
#define TM_BSS_B9A8         0x80B1B9A8u /* (bss, by use) */
#define TM_BSS_B9B4         0x80B1B9B4u /* (bss, by use) */
#define TM_BSS_B9B8         0x80B1B9B8u /* (bss, by use) */
#define TM_BSS_B9BC         0x80B1B9BCu /* (bss, by use) */
#define TM_BSS_B9C0         0x80B1B9C0u /* (bss, by use) */
#define TM_BSS_B9C4         0x80B1B9C4u /* (bss, by use) */
#define TM_BSS_B9C8         0x80B1B9C8u /* (bss, by use) */
#define TM_BSS_B9CC         0x80B1B9CCu /* (bss, by use) */
#define TM_BSS_B9D0         0x80B1B9D0u /* (bss, by use) */
#define TM_BSS_B9D4         0x80B1B9D4u /* (bss, by use) */
#define TM_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define TM_DATA_B0E0        0x80B0B0E0u /* "g3d/larry.brres" (data, by use) */
#define TM_DATA_B0F0        0x80B0B0F0u /* "larry" (data, by use) */
#define TM_DATA_B0F8        0x80B0B0F8u /* "wait" (data, by use) */
#define TM_DATA_B100        0x80B0B100u /* "demo_battleA" (data, by use) */
#define TM_DATA_B110        0x80B0B110u /* "demo_battleA_wait" (data, by use) */
#define TM_DATA_B448        0x80B0B448u /* (data, by use) */
#define TM_PROFILE          0x80B0B0D0u /* the profile EN_TESTMAN (id 327, its build first) and the unit's data after it */
#define TM_PTMF             0x80B0B3C0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define TM_RO_4BC8          0x80AD4BC8u /* u32 0 (rodata, by use) */
#define TM_RO_4BD4          0x80AD4BD4u /* u32 0 (rodata, by use) */
#define TM_RO_4BE0          0x80AD4BE0u /* u32 0 (rodata, by use) */
#define TM_RO_4BEC          0x80AD4BECu /* u32 0 (rodata, by use) */
#define TM_RO_4C10          0x80AD4C10u /* 1f (rodata, by use) */
#define TM_RO_4C14          0x80AD4C14u /* u32 0 (rodata, by use) */
#define TM_RO_4C18          0x80AD4C18u /* 16f (rodata, by use) */
#define TM_RO_4C1C          0x80AD4C1Cu /* -16f (rodata, by use) */
#define TM_RO_4C20          0x80AD4C20u /* 7f (rodata, by use) */
#define TM_STR_READY        0x80B0B428u /* "daEnTestman_c::StateID_Ready" */
#define TM_STR_READYST      0x80B0B408u /* "daEnTestman_c::StateID_ReadySt" */
#define TM_VTABLE           0x80B0B128u /* daEnTestman_c's vtable */
#define TP_BSS_B9D8         0x80B1B9D8u /* (bss, by use) */
#define TP_BSS_B9E8         0x80B1B9E8u /* (bss, by use) */
#define TP_BSS_B9F4         0x80B1B9F4u /* (bss, by use) */
#define TP_BSS_B9F8         0x80B1B9F8u /* (bss, by use) */
#define TP_BSS_B9FC         0x80B1B9FCu /* (bss, by use) */
#define TP_BSS_BA00         0x80B1BA00u /* (bss, by use) */
#define TP_BSS_BA04         0x80B1BA04u /* (bss, by use) */
#define TP_BSS_BA08         0x80B1BA08u /* (bss, by use) */
#define TP_BSS_BA0C         0x80B1BA0Cu /* (bss, by use) */
#define TP_BSS_BA10         0x80B1BA10u /* (bss, by use) */
#define TP_BSS_BA14         0x80B1BA14u /* (bss, by use) */
#define TP_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define TP_DATA_B48C        0x80B0B48Cu /* "g3d/pukupuku.brres" (data, by use) */
#define TP_DATA_B4A0        0x80B0B4A0u /* "pukupuku" (data, by use) */
#define TP_DATA_B4AC        0x80B0B4ACu /* "fly" (data, by use) */
#define TP_DATA_B4B0        0x80B0B4B0u /* "Wm_en_waterwave_in" (data, by use) */
#define TP_DATA_B85C        0x80B0B85Cu /* (data, by use) */
#define TP_DATA_EFF0        0x80AEEFF0u /* (data, by use) */
#define TP_PROFILE          0x80B0B480u /* the profile EN_TOBIPUKU (id 388, its build first) and the unit's data after it */
#define TP_PTMF             0x80B0B818u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define TP_RO_4C28          0x80AD4C28u /* 0xFFFFFFFF (rodata, by use) */
#define TP_RO_4C3C          0x80AD4C3Cu /* u32 0 (rodata, by use) */
#define TP_RO_4C60          0x80AD4C60u /* u32 0 (rodata, by use) */
#define TP_RO_4C64          0x80AD4C64u /* 32f (rodata, by use) */
#define TP_RO_4C68          0x80AD4C68u /* 10.4f (rodata, by use) */
#define TP_RO_4C6C          0x80AD4C6Cu /* 1.2f (rodata, by use) */
#define TP_RO_4C70          0x80AD4C70u /* 30f (rodata, by use) */
#define TP_RO_4C74          0x80AD4C74u /* 1f (rodata, by use) */
#define TP_RO_4C78          0x80AD4C78u /* 1f (rodata, by use) */
#define TP_RO_4C84          0x80AD4C84u /* 4.5f (rodata, by use) */
#define TP_RO_4C88          0x80AD4C88u /* -0.0625f (rodata, by use) */
#define TP_RO_4C8C          0x80AD4C8Cu /* -1.5f (rodata, by use) */
#define TP_RO_4C90          0x80AD4C90u /* -4f (rodata, by use) */
#define TP_RO_4C94          0x80AD4C94u /* 12f (rodata, by use) */
#define TP_RO_4C98          0x80AD4C98u /* 4f (rodata, by use) */
#define TP_RO_4C9C          0x80AD4C9Cu /* 6016f (rodata, by use) */
#define TP_STR_JUMP         0x80B0B83Cu /* "daEnTobiPuku_c::StateID_Jump" */
#define TP_VTABLE           0x80B0B4C8u /* daEnTobiPuku_c's vtable */
#define TR_VTABLE           0x80B0A990u /* daEnTarzanrope_c's vtable */
#define TT_BSS_BCC8         0x80B1BCC8u /* (bss, by use) */
#define TT_BSS_BCD8         0x80B1BCD8u /* (bss, by use) */
#define TT_BSS_BCE4         0x80B1BCE4u /* (bss, by use) */
#define TT_BSS_BCE8         0x80B1BCE8u /* (bss, by use) */
#define TT_BSS_BCEC         0x80B1BCECu /* (bss, by use) */
#define TT_BSS_BCF0         0x80B1BCF0u /* (bss, by use) */
#define TT_BSS_BCF4         0x80B1BCF4u /* (bss, by use) */
#define TT_BSS_BCF8         0x80B1BCF8u /* (bss, by use) */
#define TT_BSS_BCFC         0x80B1BCFCu /* (bss, by use) */
#define TT_BSS_BD00         0x80B1BD00u /* (bss, by use) */
#define TT_BSS_BD04         0x80B1BD04u /* (bss, by use) */
#define TT_BSS_BD08         0x80B1BD08u /* (bss, by use) */
#define TT_BSS_BD18         0x80B1BD18u /* (bss, by use) */
#define TT_BSS_BD24         0x80B1BD24u /* (bss, by use) */
#define TT_BSS_BD28         0x80B1BD28u /* (bss, by use) */
#define TT_BSS_BD2C         0x80B1BD2Cu /* (bss, by use) */
#define TT_BSS_BD30         0x80B1BD30u /* (bss, by use) */
#define TT_BSS_BD34         0x80B1BD34u /* (bss, by use) */
#define TT_BSS_BD38         0x80B1BD38u /* (bss, by use) */
#define TT_BSS_BD3C         0x80B1BD3Cu /* (bss, by use) */
#define TT_BSS_BD40         0x80B1BD40u /* (bss, by use) */
#define TT_BSS_BD44         0x80B1BD44u /* (bss, by use) */
#define TT_BSS_BD48         0x80B1BD48u /* (bss, by use) */
#define TT_BSS_BD58         0x80B1BD58u /* (bss, by use) */
#define TT_BSS_BD64         0x80B1BD64u /* (bss, by use) */
#define TT_BSS_BD68         0x80B1BD68u /* (bss, by use) */
#define TT_BSS_BD6C         0x80B1BD6Cu /* (bss, by use) */
#define TT_BSS_BD70         0x80B1BD70u /* (bss, by use) */
#define TT_BSS_BD74         0x80B1BD74u /* (bss, by use) */
#define TT_BSS_BD78         0x80B1BD78u /* (bss, by use) */
#define TT_BSS_BD7C         0x80B1BD7Cu /* (bss, by use) */
#define TT_BSS_BD80         0x80B1BD80u /* (bss, by use) */
#define TT_BSS_BD84         0x80B1BD84u /* (bss, by use) */
#define TT_BSS_BD88         0x80B1BD88u /* (bss, by use) */
#define TT_BSS_BD98         0x80B1BD98u /* (bss, by use) */
#define TT_BSS_BDA4         0x80B1BDA4u /* (bss, by use) */
#define TT_BSS_BDA8         0x80B1BDA8u /* (bss, by use) */
#define TT_BSS_BDAC         0x80B1BDACu /* (bss, by use) */
#define TT_BSS_BDB0         0x80B1BDB0u /* (bss, by use) */
#define TT_BSS_BDB4         0x80B1BDB4u /* (bss, by use) */
#define TT_BSS_BDB8         0x80B1BDB8u /* (bss, by use) */
#define TT_BSS_BDBC         0x80B1BDBCu /* (bss, by use) */
#define TT_BSS_BDC0         0x80B1BDC0u /* (bss, by use) */
#define TT_BSS_BDC4         0x80B1BDC4u /* (bss, by use) */
#define TT_DATA_BD74        0x80B0BD74u /* "g3d/iron_ball.brres" (data, by use) */
#define TT_DATA_BD88        0x80B0BD88u /* "iron_ball" (data, by use) */
#define TT_DATA_BD94        0x80B0BD94u /* "Wm_en_iron" (data, by use) */
#define TT_DATA_BDA0        0x80B0BDA0u /* "Wm_en_sndlandsmk_s" (data, by use) */
#define TT_DATA_BDB4        0x80B0BDB4u /* "Wm_en_landsmoke_s" (data, by use) */
#define TT_DATA_C15C        0x80B0C15Cu /* (data, by use) */
#define TT_PROFILE          0x80B0BD68u /* the profile EN_TOGETEKKYU (id 89, its build first) and the unit's data after it */
#define TT_PTMF             0x80B0C048u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define TT_RO_4D80          0x80AD4D80u /* 0x01804101 (rodata, by use) */
#define TT_RO_4D90          0x80AD4D90u /* u32 1 (rodata, by use) */
#define TT_RO_4DA0          0x80AD4DA0u /* 0x01804101 (rodata, by use) */
#define TT_RO_4DB0          0x80AD4DB0u /* u32 0 (rodata, by use) */
#define TT_RO_4DD8          0x80AD4DD8u /* u32 0 (rodata, by use) */
#define TT_RO_4DF8          0x80AD4DF8u /* 1f (rodata, by use) */
#define TT_RO_4DFC          0x80AD4DFCu /* 256f (rodata, by use) */
#define TT_RO_4E00          0x80AD4E00u /* u32 0 (rodata, by use) */
#define TT_RO_4E04          0x80AD4E04u /* 16f (rodata, by use) */
#define TT_RO_4E08          0x80AD4E08u /* 32f (rodata, by use) */
#define TT_RO_4E0C          0x80AD4E0Cu /* 432f (rodata, by use) */
#define TT_RO_4E10          0x80AD4E10u /* u32 0 (rodata, by use) */
#define TT_RO_4E14          0x80AD4E14u /* u32 0 (rodata, by use) */
#define TT_RO_4E18          0x80AD4E18u /* u32 0 (rodata, by use) */
#define TT_RO_4E1C          0x80AD4E1Cu /* u32 0 (rodata, by use) */
#define TT_RO_4E20          0x80AD4E20u /* 0x80357BF4 (rodata, by use) */
#define TT_RO_4E24          0x80AD4E24u /* 0xFFFFFFFF (rodata, by use) */
#define TT_RO_4E28          0x80AD4E28u /* 0xFFFFFFFF (rodata, by use) */
#define TT_RO_4E2C          0x80AD4E2Cu /* 0x00FF0000 (rodata, by use) */
#define TT_RO_4E30          0x80AD4E30u /* 12f (rodata, by use) */
#define TT_RO_4E34          0x80AD4E34u /* 5500f (rodata, by use) */
#define TT_RO_4E38          0x80AD4E38u /* 0.5f (rodata, by use) */
#define TT_RO_4E40          0x80AD4E40u /* 0.00390625f (rodata, by use) */
#define TT_RO_4E54          0x80AD4E54u /* 14f (rodata, by use) */
#define TT_RO_4E58          0x80AD4E58u /* 1.5f (rodata, by use) */
#define TT_RO_4E5C          0x80AD4E5Cu /* 10f (rodata, by use) */
#define TT_RO_4E60          0x80AD4E60u /* 0.5f (rodata, by use) */
#define TT_RO_4E64          0x80AD4E64u /* 3072f (rodata, by use) */
#define TT_RO_4E68          0x80AD4E68u /* -0.5f (rodata, by use) */
#define TT_RO_4E6C          0x80AD4E6Cu /* 2f (rodata, by use) */
#define TT_RO_4E70          0x80AD4E70u /* -4f (rodata, by use) */
#define TT_RO_4E74          0x80AD4E74u /* 0.1875f (rodata, by use) */
#define TT_STR_INICELUMP    0x80B0C138u /* "daEnTogeTekkyu_c::StateID_InIceLump" */
#define TT_STR_MOVE         0x80B0C0F8u /* "daEnTogeTekkyu_c::StateID_Move" */
#define TT_STR_WAIT         0x80B0C0D8u /* "daEnTogeTekkyu_c::StateID_Wait" */
#define TT_STR_WAKI         0x80B0C118u /* "daEnTogeTekkyu_c::StateID_Waki" */
#define TT_VTABLE           0x80B0BDC8u /* daEnTogeTekkyu_c's vtable */
#define TW_DATA_C854        0x80B0C854u /* "g3d/test_lift.brres" (data, by use) */
#define TW_DATA_C868        0x80B0C868u /* "test_lift" (data, by use) */
#define TW_RO_4EC8          0x80AD4EC8u /* 4f (rodata, by use) */
#define TW_RO_4ECC          0x80AD4ECCu /* 8f (rodata, by use) */
#define TW_RO_4ED0          0x80AD4ED0u /* 4f (rodata, by use) */
#define TW_RO_4ED4          0x80AD4ED4u /* -0.001f (rodata, by use) */
#define TW_RO_4EE0          0x80AD4EE0u /* 0.5f (rodata, by use) */
#define TW_RO_4EE4          0x80AD4EE4u /* 0.03125f (rodata, by use) */
#define TW_RO_4EE8          0x80AD4EE8u /* 1f (rodata, by use) */
#define TW_RO_4EEC          0x80AD4EECu /* 8f (rodata, by use) */
#define TW_RO_4EF0          0x80AD4EF0u /* 128f (rodata, by use) */
#define TW_RO_4EF8          0x80AD4EF8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define TW_RO_4F00          0x80AD4F00u /* 2f (rodata, by use) */
#define TW_RO_4F04          0x80AD4F04u /* u32 0 (rodata, by use) */
#define TW_RO_4F08          0x80AD4F08u /* 12f (rodata, by use) */
#define TW_RO_4F0C          0x80AD4F0Cu /* -0.001f (rodata, by use) */
#define TW_VTABLE           0x80B0C878u /* daEnTrplnWall_c's vtable */
#define TZ_BSS_BDC8         0x80B1BDC8u /* (bss, by use) */
#define TZ_BSS_BDD8         0x80B1BDD8u /* (bss, by use) */
#define TZ_BSS_BDE4         0x80B1BDE4u /* (bss, by use) */
#define TZ_BSS_BDE8         0x80B1BDE8u /* (bss, by use) */
#define TZ_BSS_BDEC         0x80B1BDECu /* (bss, by use) */
#define TZ_BSS_BDF0         0x80B1BDF0u /* (bss, by use) */
#define TZ_BSS_BDF4         0x80B1BDF4u /* (bss, by use) */
#define TZ_BSS_BDF8         0x80B1BDF8u /* (bss, by use) */
#define TZ_BSS_BDFC         0x80B1BDFCu /* (bss, by use) */
#define TZ_BSS_BE00         0x80B1BE00u /* (bss, by use) */
#define TZ_BSS_BE04         0x80B1BE04u /* (bss, by use) */
#define TZ_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define TZ_DATA_C508        0x80B0C508u /* (data, by use) */
#define TZ_PROFILE          0x80B0C190u /* the profile EN_TOGEZO (id 57, its build first) and the unit's data after it */
#define TZ_PTMF             0x80B0C4C0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define TZ_RO_4E88          0x80AD4E88u /* u32 0 (rodata, by use) */
#define TZ_RO_4E8C          0x80AD4E8Cu /* 6f (rodata, by use) */
#define TZ_RO_4E90          0x80AD4E90u /* 1940f (rodata, by use) */
#define TZ_RO_4E94          0x80AD4E94u /* -4f (rodata, by use) */
#define TZ_STR_HOLD_JUGEM   0x80B0C4E4u /* "daEnTogezo_c::StateID_Hold_Jugem" */
#define TZ_VTABLE           0x80B0C19Cu /* daEnTogezo_c's vtable */
#define UZ_BSS_BE08         0x80B1BE08u /* (bss, by use) */
#define UZ_BSS_BE18         0x80B1BE18u /* (bss, by use) */
#define UZ_BSS_BE24         0x80B1BE24u /* (bss, by use) */
#define UZ_BSS_BE28         0x80B1BE28u /* (bss, by use) */
#define UZ_BSS_BE2C         0x80B1BE2Cu /* (bss, by use) */
#define UZ_BSS_BE30         0x80B1BE30u /* (bss, by use) */
#define UZ_BSS_BE34         0x80B1BE34u /* (bss, by use) */
#define UZ_BSS_BE38         0x80B1BE38u /* (bss, by use) */
#define UZ_BSS_BE3C         0x80B1BE3Cu /* (bss, by use) */
#define UZ_BSS_BE40         0x80B1BE40u /* (bss, by use) */
#define UZ_BSS_BE44         0x80B1BE44u /* (bss, by use) */
#define UZ_BSS_BE48         0x80B1BE48u /* (bss, by use) */
#define UZ_BSS_BE58         0x80B1BE58u /* (bss, by use) */
#define UZ_BSS_BE64         0x80B1BE64u /* (bss, by use) */
#define UZ_BSS_BE68         0x80B1BE68u /* (bss, by use) */
#define UZ_BSS_BE6C         0x80B1BE6Cu /* (bss, by use) */
#define UZ_BSS_BE70         0x80B1BE70u /* (bss, by use) */
#define UZ_BSS_BE74         0x80B1BE74u /* (bss, by use) */
#define UZ_BSS_BE78         0x80B1BE78u /* (bss, by use) */
#define UZ_BSS_BE7C         0x80B1BE7Cu /* (bss, by use) */
#define UZ_BSS_BE80         0x80B1BE80u /* (bss, by use) */
#define UZ_BSS_BE84         0x80B1BE84u /* (bss, by use) */
#define UZ_BSS_BE88         0x80B1BE88u /* (bss, by use) */
#define UZ_BSS_BE98         0x80B1BE98u /* (bss, by use) */
#define UZ_BSS_BEA4         0x80B1BEA4u /* (bss, by use) */
#define UZ_BSS_BEA8         0x80B1BEA8u /* (bss, by use) */
#define UZ_BSS_BEAC         0x80B1BEACu /* (bss, by use) */
#define UZ_BSS_BEB0         0x80B1BEB0u /* (bss, by use) */
#define UZ_BSS_BEB4         0x80B1BEB4u /* (bss, by use) */
#define UZ_BSS_BEB8         0x80B1BEB8u /* (bss, by use) */
#define UZ_BSS_BEBC         0x80B1BEBCu /* (bss, by use) */
#define UZ_BSS_BEC0         0x80B1BEC0u /* (bss, by use) */
#define UZ_BSS_BEC4         0x80B1BEC4u /* (bss, by use) */
#define UZ_BSS_BEC8         0x80B1BEC8u /* (bss, by use) */
#define UZ_BSS_BED8         0x80B1BED8u /* (bss, by use) */
#define UZ_BSS_BEE4         0x80B1BEE4u /* (bss, by use) */
#define UZ_BSS_BEE8         0x80B1BEE8u /* (bss, by use) */
#define UZ_BSS_BEEC         0x80B1BEECu /* (bss, by use) */
#define UZ_BSS_BEF0         0x80B1BEF0u /* (bss, by use) */
#define UZ_BSS_BEF4         0x80B1BEF4u /* (bss, by use) */
#define UZ_BSS_BEF8         0x80B1BEF8u /* (bss, by use) */
#define UZ_BSS_BEFC         0x80B1BEFCu /* (bss, by use) */
#define UZ_BSS_BF00         0x80B1BF00u /* (bss, by use) */
#define UZ_BSS_BF04         0x80B1BF04u /* (bss, by use) */
#define UZ_BSS_BF08         0x80B1BF08u /* (bss, by use) */
#define UZ_BSS_BF14         0x80B1BF14u /* (bss, by use) */
#define UZ_BSS_BF20         0x80B1BF20u /* (bss, by use) */
#define UZ_BSS_BF24         0x80B1BF24u /* (bss, by use) */
#define UZ_BSS_BF28         0x80B1BF28u /* (bss, by use) */
#define UZ_BSS_BF2C         0x80B1BF2Cu /* (bss, by use) */
#define UZ_BSS_BF30         0x80B1BF30u /* (bss, by use) */
#define UZ_BSS_BF34         0x80B1BF34u /* (bss, by use) */
#define UZ_BSS_BF38         0x80B1BF38u /* (bss, by use) */
#define UZ_BSS_BF3C         0x80B1BF3Cu /* (bss, by use) */
#define UZ_BSS_BF40         0x80B1BF40u /* (bss, by use) */
#define UZ_BSS_BF44         0x80B1BF44u /* (bss, by use) */
#define UZ_BSS_BF48         0x80B1BF48u /* (bss, by use) */
#define UZ_BSS_BF54         0x80B1BF54u /* (bss, by use) */
#define UZ_BSS_BF60         0x80B1BF60u /* (bss, by use) */
#define UZ_BSS_BF64         0x80B1BF64u /* (bss, by use) */
#define UZ_BSS_BF68         0x80B1BF68u /* (bss, by use) */
#define UZ_BSS_BF6C         0x80B1BF6Cu /* (bss, by use) */
#define UZ_BSS_BF70         0x80B1BF70u /* (bss, by use) */
#define UZ_BSS_BF74         0x80B1BF74u /* (bss, by use) */
#define UZ_BSS_BF78         0x80B1BF78u /* (bss, by use) */
#define UZ_BSS_BF7C         0x80B1BF7Cu /* (bss, by use) */
#define UZ_BSS_BF80         0x80B1BF80u /* (bss, by use) */
#define UZ_BSS_BF84         0x80B1BF84u /* (bss, by use) */
#define UZ_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define UZ_DATA_CB10        0x80B0CB10u /* (data, by use) */
#define UZ_DATA_CB14        0x80B0CB14u /* (data, by use) */
#define UZ_DATA_CB20        0x80B0CB20u /* (data, by use) */
#define UZ_DATA_CB24        0x80B0CB24u /* (data, by use) */
#define UZ_DATA_CB28        0x80B0CB28u /* (data, by use) */
#define UZ_DATA_CB2C        0x80B0CB2Cu /* (data, by use) */
#define UZ_DATA_CB30        0x80B0CB30u /* (data, by use) */
#define UZ_DATA_CB34        0x80B0CB34u /* (data, by use) */
#define UZ_DATA_CB38        0x80B0CB38u /* (data, by use) */
#define UZ_DATA_CB3C        0x80B0CB3Cu /* (data, by use) */
#define UZ_DATA_CB40        0x80B0CB40u /* (data, by use) */
#define UZ_DATA_CB44        0x80B0CB44u /* (data, by use) */
#define UZ_DATA_CB46        0x80B0CB46u /* (data, by use) */
#define UZ_DATA_CB48        0x80B0CB48u /* (data, by use) */
#define UZ_DATA_CB4A        0x80B0CB4Au /* (data, by use) */
#define UZ_DATA_CB4C        0x80B0CB4Cu /* "eye" (data, by use) */
#define UZ_DATA_CB50        0x80B0CB50u /* "mouth" (data, by use) */
#define UZ_DATA_CB70        0x80B0CB70u /* (data, by use) */
#define UZ_DATA_CBA0        0x80B0CBA0u /* (data, by use) */
#define UZ_DATA_CBA8        0x80B0CBA8u /* (data, by use) */
#define UZ_DATA_CBB8        0x80B0CBB8u /* (data, by use) */
#define UZ_DATA_CBC0        0x80B0CBC0u /* (data, by use) */
#define UZ_DATA_D0C8        0x80B0D0C8u /* (data, by use) */
#define UZ_DATA_D1A0        0x80B0D1A0u /* (data, by use) */
#define UZ_DATA_D1A4        0x80B0D1A4u /* (data, by use) */
#define UZ_DATA_D1A8        0x80B0D1A8u /* (data, by use) */
#define UZ_DATA_D1AC        0x80B0D1ACu /* (data, by use) */
#define UZ_DATA_D1B0        0x80B0D1B0u /* (data, by use) */
#define UZ_DATA_D1B4        0x80B0D1B4u /* (data, by use) */
#define UZ_DATA_D1B8        0x80B0D1B8u /* (data, by use) */
#define UZ_DATA_D1BC        0x80B0D1BCu /* (data, by use) */
#define UZ_DATA_D1C0        0x80B0D1C0u /* (data, by use) */
#define UZ_DATA_D1C4        0x80B0D1C4u /* (data, by use) */
#define UZ_DATA_D1C8        0x80B0D1C8u /* (data, by use) */
#define UZ_DATA_D1CC        0x80B0D1CCu /* (data, by use) */
#define UZ_DATA_D1D0        0x80B0D1D0u /* (data, by use) */
#define UZ_DATA_D1D4        0x80B0D1D4u /* (data, by use) */
#define UZ_DATA_D1D8        0x80B0D1D8u /* (data, by use) */
#define UZ_DATA_D1DC        0x80B0D1DCu /* (data, by use) */
#define UZ_DATA_D1E0        0x80B0D1E0u /* (data, by use) */
#define UZ_DATA_D1E4        0x80B0D1E4u /* (data, by use) */
#define UZ_DATA_D2A4        0x80B0D2A4u /* (data, by use) */
#define UZ_DATA_D2D8        0x80B0D2D8u /* (data, by use) */
#define UZ_PROFILE          0x80B0CAF8u /* the profile EN_UNIZOO (id 284, its build first) and the unit's data after it */
#define UZ_PTMF             0x80B0D110u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define UZ_RO_4F10          0x80AD4F10u /* 0xFFFFFFFF (rodata, by use) */
#define UZ_RO_4F60          0x80AD4F60u /* u32 0 (rodata, by use) */
#define UZ_RO_4F64          0x80AD4F64u /* u32 0 (rodata, by use) */
#define UZ_RO_4F68          0x80AD4F68u /* 32f (rodata, by use) */
#define UZ_RO_4F6C          0x80AD4F6Cu /* 16f (rodata, by use) */
#define UZ_RO_4F70          0x80AD4F70u /* u32 0 (rodata, by use) */
#define UZ_RO_4F94          0x80AD4F94u /* 1f (rodata, by use) */
#define UZ_RO_4F98          0x80AD4F98u /* 16f (rodata, by use) */
#define UZ_RO_4F9C          0x80AD4F9Cu /* 80f (rodata, by use) */
#define UZ_RO_4FA0          0x80AD4FA0u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define UZ_RO_4FA8          0x80AD4FA8u /* 3f (rodata, by use) */
#define UZ_RO_4FAC          0x80AD4FACu /* 0.5f (rodata, by use) */
#define UZ_RO_4FB0          0x80AD4FB0u /* 22f (rodata, by use) */
#define UZ_RO_4FB4          0x80AD4FB4u /* 2.2f (rodata, by use) */
#define UZ_RO_4FB8          0x80AD4FB8u /* 2.5f (rodata, by use) */
#define UZ_RO_4FBC          0x80AD4FBCu /* u32 0 (rodata, by use) */
#define UZ_RO_4FC0          0x80AD4FC0u /* 0.25f (rodata, by use) */
#define UZ_RO_4FC8          0x80AD4FC8u /* u32 35 (rodata, by use) */
#define UZ_RO_4FD0          0x80AD4FD0u /* 0.00390625f (rodata, by use) */
#define UZ_RO_4FD4          0x80AD4FD4u /* 4f (rodata, by use) */
#define UZ_RO_4FD8          0x80AD4FD8u /* 910.222f (rodata, by use) */
#define UZ_RO_4FDC          0x80AD4FDCu /* 48f (rodata, by use) */
#define UZ_RO_4FE0          0x80AD4FE0u /* 0.025f (rodata, by use) */
#define UZ_RO_4FE4          0x80AD4FE4u /* 0.05f (rodata, by use) */
#define UZ_RO_4FE8          0x80AD4FE8u /* 1.5f (rodata, by use) */
#define UZ_RO_4FEC          0x80AD4FECu /* 0.0625f (rodata, by use) */
#define UZ_RO_4FF0          0x80AD4FF0u /* 0.125f (rodata, by use) */
#define UZ_RO_4FF4          0x80AD4FF4u /* 10f (rodata, by use) */
#define UZ_RO_4FF8          0x80AD4FF8u /* 2f (rodata, by use) */
#define UZ_RO_4FFC          0x80AD4FFCu /* u32 0 (rodata, by use) */
#define UZ_RO_5008          0x80AD5008u /* -0.08f (rodata, by use) */
#define UZ_RO_500C          0x80AD500Cu /* -0.8f (rodata, by use) */
#define UZ_RO_5010          0x80AD5010u /* 63f (rodata, by use) */
#define UZ_RO_5014          0x80AD5014u /* 70f (rodata, by use) */
#define UZ_RO_5018          0x80AD5018u /* 66f (rodata, by use) */
#define UZ_RO_501C          0x80AD501Cu /* 0.1f (rodata, by use) */
#define UZ_RO_5020          0x80AD5020u /* 0.39f (rodata, by use) */
#define UZ_RO_5024          0x80AD5024u /* 0.78f (rodata, by use) */
#define UZ_RO_5028          0x80AD5028u /* 1.17f (rodata, by use) */
#define UZ_RO_502C          0x80AD502Cu /* 1.56f (rodata, by use) */
#define UZ_RO_5034          0x80AD5034u /* 0.3f (rodata, by use) */
#define UZ_RO_5038          0x80AD5038u /* 0x0100FF00 (rodata, by use) */
#define UZ_STR_DIEFALL      0x80B0D268u /* "daEnUnizoo_c::StateID_DieFall" */
#define UZ_STR_ICE          0x80B0D288u /* "daEnUnizoo_c::StateID_Ice" */
#define UZ_STR_ICEBREAKFALL 0x80B0D244u /* "daEnUnizoo_c::StateID_IceBreakFall" */
#define UZ_STR_LRMOVE       0x80B0D224u /* "daEnUnizoo_c::StateID_Lrmove" */
#define UZ_STR_UDMOVE       0x80B0D204u /* "daEnUnizoo_c::StateID_Udmove" */
#define UZ_STR_WAIT         0x80B0D1E8u /* "daEnUnizoo_c::StateID_Wait" */
#define UZ_VTABLE           0x80B0CE48u /* daEnUnizoo_c's vtable */
#define UZ_VTABLE0          0x80B0CBC8u /* (a class of the unit's, by its vtable) */

/* ================================================================== daEnSuperBigPileLeft_c (spl, linked 0x80AAB410-0x80AAC28F) */

/* 0x80AAB410: the profile's build (EN_SUPER_BIGPILE_LEFT): new daEnSuperBigPileLeft_c, its constructor inlined */
static void spl_build(GM_CTX) {
    I2_FN(0x80AAB410u);
    R(3) = 1704;
    BL(0x80AAB430u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAB440u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(29) + 1316;
        R(4) = D_80305F10;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80AAB454u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80AAB464u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x80AAB484u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x80AAB4ACu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1520;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x80AAB4C4u, hle___ct__13ActivePhysicsFv);
        R(3) = SPL_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(3));
    }
    R(3) = R(29);
}

/* 0x80AAB4F0: vf2C4 (vtable + 0x2C4) (past dEn_c's slots: the class's own) */
static void spl_vf2C4(GM_CTX) {
    I2_FN(0x80AAB4F0u);
    R(0) = -16384;
    NV_R(31, SPL_RO_48C0);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = SPL_RO_48C0;
    gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
    R(3) = R(3) + 328;
    BL(0x80AAB528u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80AAB530u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1520;
    R(5) = SPL_RO_48E4;
    BL(0x80AAB540u, hle_ActivePhysics_InitWithStruct);
    LFS(3, SPL_RO_490C);
    R(0) = 2;
    LFS(2, SPL_RO_4910);
    R(3) = R(30) + 1520;
    LFS(1, SPL_RO_4914);
    LFS(0, SPL_RO_4918);
    gm_set_u8(R(30) + 1678, R(0));
    STFS(R(30) + 1584, 3);
    STFS(R(30) + 1588, 2);
    STFS(R(30) + 1592, 1);
    STFS(R(30) + 1596, 0);
    BL(0x80AAB570u, hle_ActivePhysics_AddToList);
    LFS(1, SPL_RO_490C);
    R(3) = R(30) + 1416;
    R(4) = 0;
    BL(0x80AAB580u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x80AAB5A0: vf2B0 (vtable + 0x2B0) (past dEn_c's slots: the class's own) */
static void spl_vf2B0(GM_CTX) {
    I2_FN(0x80AAB5A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80AAB5B8u, fn_800B30C0);
    LFS(4, R(31) + 1508);
    R(3) = 0x80AD0000u;
    LFS(3, R(31) + AC_POS_Z);
    LFS(2, R(31) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(4));
    LFS(0, R(31) + AC_POS_X);
    LFS(6, R(31) + 1516);
    LFS(5, R(31) + 1512);
    STFS(sp + 20, 0);
    LFS(7, SPL_RO_491C);
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
    STFS(sp + 8, 4);
    STFS(sp + 12, 5);
    STFS(sp + 16, 6);
    if (CR_BIT(ctx, 1)) {
        FS(7, F(4) - F(1));
    } else {
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            FS(7, F(0) - F(1));
        }
    }
    FU(1) = FU(7);
}

/* 0x80AAB630: (by use) calls fn_800B30C0, getDispCenterY, cvtSndObjctPos, YetAnotherSoundPlayer; 1 virtual / pointer call */
static void spl_fB630(GM_CTX) {
    I2_FN(0x80AAB630u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80AAB64Cu, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAB654u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(30);
    LFS(0, R(30) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAB674u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(D_80429D60));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(30, gm_u32(sp + 36));
    BL(0x80AAB694u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(6) = (uint32_t)(int16_t)R(30);
    R(4) = 745;
    R(7) = 0;
    BL(0x80AAB6ACu, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80AAB6D0: (by use) calls fn_800B30C0, getDispCenterY, cvtSndObjctPos, fn_801995A0; 1 virtual / pointer call */
static void spl_fB6D0(GM_CTX) {
    I2_FN(0x80AAB6D0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80AAB6F0u, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAB6F8u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(29);
    LFS(0, R(29) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAB718u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(5) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(29, gm_u32(sp + 36));
    NV_R(30, gm_u32(D_80429D60));
    BL(0x80AAB73Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(7) = (uint32_t)(int16_t)R(29);
    R(4) = 746;
    R(8) = 0;
    BL(0x80AAB758u, fn_801995A0);
}

/* 0x80AAB780: vf2D8 (vtable + 0x2D8) (past dEn_c's slots: the class's own) */
static void spl_vf2D8(GM_CTX) {
    I2_FN(0x80AAB780u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80AAB79Cu, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAB7A4u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(30);
    LFS(0, R(30) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAB7C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = FU(1) & ~0x8000000000000000ull;
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(D_80429D60));
    R(3) = sp + 8;
    R(4) = sp + 16;
    F(0) = frsp(F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 36));
    BL(0x80AAB7ECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(6) = (uint32_t)(int16_t)R(30);
    R(4) = 747;
    R(7) = 0;
    BL(0x80AAB804u, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80AAB820: (by use) calls fn_800B30C0, getDispCenterY, cvtSndObjctPos, fn_801995A0; 1 virtual / pointer call */
static void spl_fB820(GM_CTX) {
    I2_FN(0x80AAB820u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80AAB840u, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAB848u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(29);
    LFS(0, R(29) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAB868u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(5) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(29, gm_u32(sp + 36));
    NV_R(30, gm_u32(D_80429D60));
    BL(0x80AAB88Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(7) = (uint32_t)(int16_t)R(29);
    R(4) = 748;
    R(8) = 0;
    BL(0x80AAB8A8u, fn_801995A0);
}

/* 0x80AAB8D0: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) */
static void spl_vf2DC(GM_CTX) {
    I2_FN(0x80AAB8D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80AAB8ECu, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAB8F4u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(30);
    LFS(0, R(30) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAB914u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(D_80429D60));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(30, gm_u32(sp + 36));
    BL(0x80AAB934u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(6) = (uint32_t)(int16_t)R(30);
    R(4) = 749;
    R(7) = 0;
    BL(0x80AAB94Cu, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80AAB970: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void spl_vf2CC(GM_CTX) {
    R(4) = SPL_RO_48C0;
    LFS(4, SPL_RO_4920);
    LFS(3, SPL_RO_491C);
    LFS(2, SPL_RO_4924);
    LFS(1, SPL_RO_4928);
    LFS(0, SPL_RO_492C);
    STFS(R(3) + 356, 4);
    STFS(R(3) + 360, 3);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 1);
    STFS(R(3) + 1548, 0);
}

/* 0x80AAB9B0: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void spl_vf28C(GM_CTX) {
    I2_FN(0x80AAB9B0u);
    NV_R(31, R(3));
    BL(0x80AAB9C8u, hle_fn_3_108860);
    R(3) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, SPL_RO_491C);
    STFS(R(31) + 268, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80AAB9F0: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void spl_vf294(GM_CTX) {
}

/* 0x80AABA00: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void spl_vf290(GM_CTX) {
    I2_FN(0x80AABA00u);
    int skip_80AABA98 = 0;
    int skip_80AABAB0 = 0;
    NV_R(31, SPL_RO_48C0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80AABA98 = 1;
        if (!skip_80AABA98) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80AABAB0 = 1;
            if (!skip_80AABAB0) {
                return;
            }
        }
    }
    if (!skip_80AABA98 && !skip_80AABAB0) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 692);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AABA50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(3, R(30) + AC_POS_X);
        LFS(2, R(30) + 268);
        LFS(1, R(30) + 1508);
        LFS(0, SPL_RO_4930);
        FS(2, F(3) - F(2));
        FS(1, F(1) - F(0));
        STFS(R(30) + AC_POS_X, 2);
        cr_fcmp(ctx, 0, F(2), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        LFS(0, SPL_RO_491C);
        R(3) = 60;
        R(0) = 2;
        gm_set_u16(R(30) + 1280, R(3));
        STFS(R(30) + 268, 0);
        STFS(R(30) + AC_POS_X, 1);
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    if (!skip_80AABAB0) {
        R(0) = gm_u16(R(3) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 3;
        gm_set_u32(R(3) + 864, R(0));
        return;
    }
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AABAC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_POS_X);
    R(3) = R(30);
    LFS(0, R(30) + 268);
    FS(0, F(1) - F(0));
    STFS(R(30) + AC_POS_X, 0);
    BL(0x80AABAD8u, hle_fn_3_108900);
    LFS(1, R(30) + 1508);
    LFS(0, SPL_RO_4934);
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1688);
        R(4) = 0x80350000u;
        STFS(R(30) + AC_POS_X, 0);
        R(3) = R(30);
        R(4) = D_80353C24;
        gm_set_u16(R(30) + 1280, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AABB1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AABB40: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void spl_vf2A4(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, SPL_RO_491C);
    STFS(R(3) + 268, 0);
}

/* 0x80AABB50: vf2AC (vtable + 0x2AC) (past dEn_c's slots: the class's own) */
static void spl_vf2AC(GM_CTX) {
}

/* 0x80AABB60: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void spl_vf2A8(GM_CTX) {
    I2_FN(0x80AABB60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AABB84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + AC_POS_X);
    R(3) = R(31);
    LFS(0, R(31) + 268);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_X, 0);
    BL(0x80AABB9Cu, hle_fn_3_108A50);
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(31) + 1508);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1692);
        R(4) = 0x80350000u;
        STFS(R(31) + AC_POS_X, 0);
        R(3) = R(31);
        R(4) = D_80353BA4;
        gm_set_u16(R(31) + 1280, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AABBD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AABBF0: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) */
static void spl_vf2E4(GM_CTX) {
    R(3) = 160;
}

/* 0x80AABC00: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void spl_vf2D0(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(0, R(4) + AC_POS_X);
    LFS(1, SPL_RO_4938);
    LFS(3, R(4) + AC_POS_Z);
    LFS(2, R(4) + AC_POS_Y);
    FS(0, F(1) + F(0));
    STFS(R(3) + 4, 2);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 8, 3);
}

/* 0x80AABC30: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) */
static void spl_vf2C8(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 184);
    FS(0, F(1) - F(0));
    FU(1) = FU(0) ^ 0x8000000000000000ull;
}

/* 0x80AABC50: dtor (vtable + 0x48) */
static void spl_dtor(GM_CTX) {
    I2_FN(0x80AABC50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1520;
            BL(0x80AABC84u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x80AABC90u, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x80AABC9Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80AABCA8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80AABCB4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80AABCC0u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AABCD0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AABCF0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, superbigpileleft_static_init_abcf0: static initialiser of daEnSuperBigPileLeft_c: GoMove 0x80B1B6E4 (base from fn_3_1091D0) and RetMove 0x80B1B724 (base from fn_3_1091C0) as sFStateVirtualID_c (vtable 0x80B09E18), functions from 0x80B09D8C, named (0x80B09DC8, 0x80B09DF0) and registered for destruction with 0x80AABF30) */
static void spl_staticInit(GM_CTX) {
    I2_FN(0x80AABCF0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, SPL_PROFILE);
    R(5) = SPL_DATA_9D80;
    R(11) = gm_u32(SPL_DATA_9D80);
    R(4) = SPL_DATA_9D8C;
    R(3) = SPL_DATA_9D98;
    R(10) = gm_u32(SPL_DATA_9D84);
    NV_R(28, SPL_BSS_B6D8);
    R(9) = gm_u32(SPL_DATA_9D88);
    NV_R(27, SPL_DATA_9DC8);
    R(8) = gm_u32(SPL_DATA_9D8C);
    R(7) = gm_u32(SPL_DATA_9D90);
    R(6) = gm_u32(SPL_DATA_9D94);
    R(5) = gm_u32(SPL_DATA_9D98);
    R(4) = gm_u32(SPL_DATA_9D9C);
    R(0) = gm_u32(SPL_DATA_9DA0);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AABD70u, hle_fn_3_1091D0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SPL_BSS_B6E4;
    BL(0x80AABD80u, hle___ct__12dStateBase_cFPCc);
    R(3) = SPL_BSS_B6E4;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, SPL_DATA_9E18);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80AB0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80AABF30;
    R(8) = gm_u32(sp + 64);
    R(5) = SPL_BSS_B6D8;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SPL_BSS_B6F0, R(27));
    gm_set_u32(SPL_BSS_B6F4, R(12));
    gm_set_u32(SPL_BSS_B6F8, R(11));
    gm_set_u32(SPL_BSS_B6FC, R(10));
    gm_set_u32(SPL_BSS_B700, R(9));
    gm_set_u32(SPL_BSS_B704, R(8));
    gm_set_u32(SPL_BSS_B708, R(7));
    gm_set_u32(SPL_BSS_B70C, R(6));
    gm_set_u32(SPL_BSS_B710, R(0));
    gm_set_u32(SPL_BSS_B6E4, R(30));
    gm_set_u32(SPL_BSS_B714, R(26));
    BL(0x80AABDECu, __register_global_object_809A2E40);
    R(5) = SPL_DATA_9DA4;
    R(4) = SPL_DATA_9DB0;
    R(3) = SPL_DATA_9DBC;
    R(11) = gm_u32(SPL_DATA_9DA4);
    R(10) = gm_u32(SPL_DATA_9DA8);
    NV_R(27, SPL_DATA_9DF0);
    R(9) = gm_u32(SPL_DATA_9DAC);
    R(8) = gm_u32(SPL_DATA_9DB0);
    R(7) = gm_u32(SPL_DATA_9DB4);
    R(6) = gm_u32(SPL_DATA_9DB8);
    R(5) = gm_u32(SPL_DATA_9DBC);
    R(4) = gm_u32(SPL_DATA_9DC0);
    R(0) = gm_u32(SPL_DATA_9DC4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AABE48u, hle_fn_3_1091C0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = SPL_BSS_B724;
    BL(0x80AABE58u, hle___ct__12dStateBase_cFPCc);
    R(3) = SPL_BSS_B724;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80AABF30;
    R(11) = gm_u32(sp + 40);
    R(5) = SPL_BSS_B718;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SPL_BSS_B730, R(27));
    gm_set_u32(SPL_BSS_B734, R(12));
    gm_set_u32(SPL_BSS_B738, R(11));
    gm_set_u32(SPL_BSS_B73C, R(10));
    gm_set_u32(SPL_BSS_B740, R(9));
    gm_set_u32(SPL_BSS_B744, R(8));
    gm_set_u32(SPL_BSS_B748, R(7));
    gm_set_u32(SPL_BSS_B74C, R(6));
    gm_set_u32(SPL_BSS_B750, R(0));
    gm_set_u32(SPL_BSS_B724, R(30));
    gm_set_u32(SPL_BSS_B754, R(29));
    BL(0x80AABEB8u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80AABF90: a state's base StateID (sFStateVirtualID_c: returns lbl_80353C64, 0x80353C64) - (gm_en_enemies.c, superbigpileleft_base_state_retmove_abf90: returns the DOL state 0x80353C64, the base of daEnSuperBigPileLeft_c::StateID_RetMove) */
static void spl_superID_RetMove(GM_CTX) {
    R(3) = D_80353C64;
}

/* 0x80AABFA0: a state's base StateID (sFStateVirtualID_c: returns lbl_80353BE4, 0x80353BE4) - (gm_en_enemies.c, superbigpileleft_base_state_gomove_abfa0: returns the DOL state 0x80353BE4, the base of daEnSuperBigPileLeft_c::StateID_GoMove) */
static void spl_superID_GoMove(GM_CTX) {
    R(3) = D_80353BE4;
}

/* ================================================================== daEnSuperBigPileRight_c (spr, linked 0x80AAC290-0x80AAD0EF) */

/* 0x80AAC290: the profile's build (EN_SUPER_BIGPILE_RIGHT): new daEnSuperBigPileRight_c, its constructor inlined */
static void spr_build(GM_CTX) {
    I2_FN(0x80AAC290u);
    R(3) = 1704;
    BL(0x80AAC2B0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAC2C0u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(29) + 1316;
        R(4) = D_80305F10;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80AAC2D4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80AAC2E4u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1412, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1428;
        gm_set_u32(R(29) + 1416, R(31));
        gm_set_u32(R(29) + 1420, R(30));
        gm_set_u32(R(29) + 1424, R(30));
        BL(0x80AAC304u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1416, R(3));
        R(3) = R(29) + 1476;
        gm_set_u32(R(29) + 1456, R(30));
        gm_set_u32(R(29) + 1460, R(30));
        gm_set_u32(R(29) + 1464, R(31));
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(30));
        BL(0x80AAC32Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1464, R(3));
        R(3) = R(29) + 1520;
        gm_set_u32(R(29) + 1504, R(30));
        BL(0x80AAC344u, hle___ct__13ActivePhysicsFv);
        R(3) = SPR_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(3));
    }
    R(3) = R(29);
}

/* 0x80AAC370: vf2C4 (vtable + 0x2C4) (past dEn_c's slots: the class's own) */
static void spr_vf2C4(GM_CTX) {
    I2_FN(0x80AAC370u);
    R(0) = 16384;
    NV_R(31, SPR_RO_4950);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = SPR_RO_4950;
    gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
    R(3) = R(3) + 328;
    BL(0x80AAC3A8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80AAC3B0u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1520;
    R(5) = SPR_RO_4974;
    BL(0x80AAC3C0u, hle_ActivePhysics_InitWithStruct);
    LFS(3, SPR_RO_499C);
    R(0) = 2;
    LFS(2, SPR_RO_49A0);
    R(3) = R(30) + 1520;
    LFS(1, SPR_RO_49A4);
    LFS(0, SPR_RO_49A8);
    gm_set_u8(R(30) + 1678, R(0));
    STFS(R(30) + 1584, 3);
    STFS(R(30) + 1588, 2);
    STFS(R(30) + 1592, 1);
    STFS(R(30) + 1596, 0);
    BL(0x80AAC3F0u, hle_ActivePhysics_AddToList);
    LFS(1, SPR_RO_49A4);
    R(3) = R(30) + 1416;
    R(4) = 0;
    BL(0x80AAC400u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x80AAC420: vf2B0 (vtable + 0x2B0) (past dEn_c's slots: the class's own) */
static void spr_vf2B0(GM_CTX) {
    I2_FN(0x80AAC420u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80AAC438u, fn_800B30C0);
    LFS(0, R(31) + AC_POS_X);
    R(3) = 0x80AD0000u;
    LFS(3, R(31) + AC_POS_Z);
    LFS(2, R(31) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(6, R(31) + 1516);
    LFS(5, R(31) + 1512);
    LFS(4, R(31) + 1508);
    STFS(sp + 20, 0);
    LFS(7, SPR_RO_49AC);
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
    STFS(sp + 8, 4);
    STFS(sp + 12, 5);
    STFS(sp + 16, 6);
    if (CR_BIT(ctx, 1)) {
        FS(7, F(0) - F(1));
    } else {
        cr_fcmp(ctx, 0, F(1), F(4));
        if (CR_BIT(ctx, 0)) {
            FS(7, F(4) - F(1));
        }
    }
    FU(1) = FU(7);
}

/* 0x80AAC4B0: (by use) calls fn_800B30C0, getDispCenterY, cvtSndObjctPos, YetAnotherSoundPlayer; 1 virtual / pointer call */
static void spr_fC4B0(GM_CTX) {
    I2_FN(0x80AAC4B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80AAC4CCu, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAC4D4u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(30);
    LFS(0, R(30) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAC4F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(D_80429D60));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(30, gm_u32(sp + 36));
    BL(0x80AAC514u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(6) = (uint32_t)(int16_t)R(30);
    R(4) = 745;
    R(7) = 0;
    BL(0x80AAC52Cu, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80AAC550: (by use) calls fn_800B30C0, getDispCenterY, cvtSndObjctPos, fn_801995A0; 1 virtual / pointer call */
static void spr_fC550(GM_CTX) {
    I2_FN(0x80AAC550u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80AAC570u, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAC578u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(29);
    LFS(0, R(29) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAC598u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(5) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(29, gm_u32(sp + 36));
    NV_R(30, gm_u32(D_80429D60));
    BL(0x80AAC5BCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(7) = (uint32_t)(int16_t)R(29);
    R(4) = 746;
    R(8) = 0;
    BL(0x80AAC5D8u, fn_801995A0);
}

/* 0x80AAC600: vf2D8 (vtable + 0x2D8) (past dEn_c's slots: the class's own) */
static void spr_vf2D8(GM_CTX) {
    I2_FN(0x80AAC600u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80AAC61Cu, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAC624u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(30);
    LFS(0, R(30) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAC644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = FU(1) & ~0x8000000000000000ull;
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(D_80429D60));
    R(3) = sp + 8;
    R(4) = sp + 16;
    F(0) = frsp(F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    NV_R(30, gm_u32(sp + 36));
    BL(0x80AAC66Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(6) = (uint32_t)(int16_t)R(30);
    R(4) = 747;
    R(7) = 0;
    BL(0x80AAC684u, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80AAC6A0: (by use) calls fn_800B30C0, getDispCenterY, cvtSndObjctPos, fn_801995A0; 1 virtual / pointer call */
static void spr_fC6A0(GM_CTX) {
    I2_FN(0x80AAC6A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80AAC6C0u, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAC6C8u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(29);
    LFS(0, R(29) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAC6E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(5) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(29, gm_u32(sp + 36));
    NV_R(30, gm_u32(D_80429D60));
    BL(0x80AAC70Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(7) = (uint32_t)(int16_t)R(29);
    R(4) = 748;
    R(8) = 0;
    BL(0x80AAC728u, fn_801995A0);
}

/* 0x80AAC750: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) */
static void spr_vf2DC(GM_CTX) {
    I2_FN(0x80AAC750u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80AAC76Cu, fn_800B30C0);
    STFS(sp + 16, 1);
    BL(0x80AAC774u, getDispCenterY__8dGameComFv_800B30E0);
    STFS(sp + 20, 1);
    R(3) = R(30);
    LFS(0, R(30) + AC_POS_Z);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAC794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(D_80429D60));
    R(3) = sp + 8;
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(4) = sp + 16;
    NV_R(30, gm_u32(sp + 36));
    BL(0x80AAC7B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(6) = (uint32_t)(int16_t)R(30);
    R(4) = 749;
    R(7) = 0;
    BL(0x80AAC7CCu, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80AAC7F0: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void spr_vf2CC(GM_CTX) {
    R(4) = SPR_RO_4950;
    LFS(4, SPR_RO_49B0);
    LFS(3, SPR_RO_49AC);
    LFS(2, SPR_RO_49B4);
    LFS(1, SPR_RO_49B8);
    LFS(0, SPR_RO_49BC);
    STFS(R(3) + 356, 4);
    STFS(R(3) + 360, 3);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 1);
    STFS(R(3) + 1548, 0);
}

/* 0x80AAC830: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void spr_vf28C(GM_CTX) {
    I2_FN(0x80AAC830u);
    NV_R(31, R(3));
    BL(0x80AAC848u, hle_fn_3_1096E0);
    R(3) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, SPR_RO_49AC);
    STFS(R(31) + 268, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80AAC870: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void spr_vf294(GM_CTX) {
}

/* 0x80AAC880: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void spr_vf290(GM_CTX) {
    I2_FN(0x80AAC880u);
    int skip_80AAC918 = 0;
    int skip_80AAC930 = 0;
    NV_R(31, SPR_RO_4950);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80AAC918 = 1;
        if (!skip_80AAC918) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80AAC930 = 1;
            if (!skip_80AAC930) {
                return;
            }
        }
    }
    if (!skip_80AAC918 && !skip_80AAC930) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 692);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAC8D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(3, R(30) + AC_POS_X);
        LFS(2, R(30) + 268);
        LFS(1, SPR_RO_49C0);
        LFS(0, R(30) + 1508);
        FS(2, F(3) + F(2));
        FS(1, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 2);
        cr_fcmp(ctx, 0, F(2), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        LFS(0, SPR_RO_49AC);
        R(3) = 60;
        R(0) = 2;
        gm_set_u16(R(30) + 1280, R(3));
        STFS(R(30) + 268, 0);
        STFS(R(30) + AC_POS_X, 1);
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    if (!skip_80AAC930) {
        R(0) = gm_u16(R(3) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 3;
        gm_set_u32(R(3) + 864, R(0));
        return;
    }
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAC940u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_POS_X);
    R(3) = R(30);
    LFS(0, R(30) + 268);
    FS(0, F(1) + F(0));
    STFS(R(30) + AC_POS_X, 0);
    BL(0x80AAC958u, hle_fn_3_109780);
    LFS(1, SPR_RO_49C4);
    LFS(0, R(30) + 1508);
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1688);
        R(4) = 0x80350000u;
        STFS(R(30) + AC_POS_X, 0);
        R(3) = R(30);
        R(4) = D_80353C24;
        gm_set_u16(R(30) + 1280, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAC99Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AAC9C0: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void spr_vf2A4(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, SPR_RO_49AC);
    STFS(R(3) + 268, 0);
}

/* 0x80AAC9D0: vf2AC (vtable + 0x2AC) (past dEn_c's slots: the class's own) */
static void spr_vf2AC(GM_CTX) {
}

/* 0x80AAC9E0: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void spr_vf2A8(GM_CTX) {
    I2_FN(0x80AAC9E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AACA04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + AC_POS_X);
    R(3) = R(31);
    LFS(0, R(31) + 268);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_POS_X, 0);
    BL(0x80AACA1Cu, hle_fn_3_1098D0);
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(31) + 1508);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1692);
        R(4) = 0x80350000u;
        STFS(R(31) + AC_POS_X, 0);
        R(3) = R(31);
        R(4) = D_80353BA4;
        gm_set_u16(R(31) + 1280, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AACA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AACA70: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void spr_vf2D0(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, R(4) + AC_POS_X);
    LFS(0, SPR_RO_49C8);
    LFS(3, R(4) + AC_POS_Z);
    LFS(2, R(4) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(R(3) + 4, 2);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 8, 3);
}

/* 0x80AACAA0: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) */
static void spr_vf2C8(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 184);
    FS(1, F(1) - F(0));
}

/* 0x80AACAB0: dtor (vtable + 0x48) */
static void spr_dtor(GM_CTX) {
    I2_FN(0x80AACAB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1520;
            BL(0x80AACAE4u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1464;
            R(4) = -1;
            BL(0x80AACAF0u, hle___dt__Q23m3d11anmTexPat_cFv);
            R(3) = R(30) + 1416;
            R(4) = -1;
            BL(0x80AACAFCu, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80AACB08u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80AACB14u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80AACB20u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AACB30u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AACB50: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, superbigpileright_static_init_acb50: static initialiser of daEnSuperBigPileRight_c: GoMove 0x80B1B764 (base from fn_3_10A030) and RetMove 0x80B1B7A4 (base from fn_3_10A020) as sFStateVirtualID_c (vtable 0x80B0A214), functions from 0x80B0A184, named (0x80B0A1C0, 0x80B0A1E8) and registered for destruction with 0x80AACD90) */
static void spr_staticInit(GM_CTX) {
    I2_FN(0x80AACB50u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, SPR_PROFILE);
    R(5) = SPR_DATA_A178;
    R(11) = gm_u32(SPR_DATA_A178);
    R(4) = SPR_DATA_A184;
    R(3) = SPR_DATA_A190;
    R(10) = gm_u32(SPR_DATA_A17C);
    NV_R(28, SPR_BSS_B758);
    R(9) = gm_u32(SPR_DATA_A180);
    NV_R(27, SPR_DATA_A1C0);
    R(8) = gm_u32(SPR_DATA_A184);
    R(7) = gm_u32(SPR_DATA_A188);
    R(6) = gm_u32(SPR_DATA_A18C);
    R(5) = gm_u32(SPR_DATA_A190);
    R(4) = gm_u32(SPR_DATA_A194);
    R(0) = gm_u32(SPR_DATA_A198);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AACBD0u, hle_fn_3_10A030);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SPR_BSS_B764;
    BL(0x80AACBE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SPR_BSS_B764;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, SPR_DATA_A214);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80AB0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80AACD90;
    R(8) = gm_u32(sp + 64);
    R(5) = SPR_BSS_B758;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SPR_BSS_B770, R(27));
    gm_set_u32(SPR_BSS_B774, R(12));
    gm_set_u32(SPR_BSS_B778, R(11));
    gm_set_u32(SPR_BSS_B77C, R(10));
    gm_set_u32(SPR_BSS_B780, R(9));
    gm_set_u32(SPR_BSS_B784, R(8));
    gm_set_u32(SPR_BSS_B788, R(7));
    gm_set_u32(SPR_BSS_B78C, R(6));
    gm_set_u32(SPR_BSS_B790, R(0));
    gm_set_u32(SPR_BSS_B764, R(30));
    gm_set_u32(SPR_BSS_B794, R(26));
    BL(0x80AACC4Cu, __register_global_object_809A2E40);
    R(5) = SPR_DATA_A19C;
    R(4) = SPR_DATA_A1A8;
    R(3) = SPR_DATA_A1B4;
    R(11) = gm_u32(SPR_DATA_A19C);
    R(10) = gm_u32(SPR_DATA_A1A0);
    NV_R(27, SPR_DATA_A1E8);
    R(9) = gm_u32(SPR_DATA_A1A4);
    R(8) = gm_u32(SPR_DATA_A1A8);
    R(7) = gm_u32(SPR_DATA_A1AC);
    R(6) = gm_u32(SPR_DATA_A1B0);
    R(5) = gm_u32(SPR_DATA_A1B4);
    R(4) = gm_u32(SPR_DATA_A1B8);
    R(0) = gm_u32(SPR_DATA_A1BC);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AACCA8u, hle_fn_3_10A020);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = SPR_BSS_B7A4;
    BL(0x80AACCB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SPR_BSS_B7A4;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80AACD90;
    R(11) = gm_u32(sp + 40);
    R(5) = SPR_BSS_B798;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SPR_BSS_B7B0, R(27));
    gm_set_u32(SPR_BSS_B7B4, R(12));
    gm_set_u32(SPR_BSS_B7B8, R(11));
    gm_set_u32(SPR_BSS_B7BC, R(10));
    gm_set_u32(SPR_BSS_B7C0, R(9));
    gm_set_u32(SPR_BSS_B7C4, R(8));
    gm_set_u32(SPR_BSS_B7C8, R(7));
    gm_set_u32(SPR_BSS_B7CC, R(6));
    gm_set_u32(SPR_BSS_B7D0, R(0));
    gm_set_u32(SPR_BSS_B7A4, R(30));
    gm_set_u32(SPR_BSS_B7D4, R(29));
    BL(0x80AACD18u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80AACDF0: a state's base StateID (sFStateVirtualID_c: returns lbl_80353C64, 0x80353C64) - (gm_en_enemies.c, superbigpileright_base_state_retmove_acdf0: returns the DOL state 0x80353C64, the base of daEnSuperBigPileRight_c::StateID_RetMove) */
static void spr_superID_RetMove(GM_CTX) {
    R(3) = D_80353C64;
}

/* 0x80AACE00: a state's base StateID (sFStateVirtualID_c: returns lbl_80353BE4, 0x80353BE4) - (gm_en_enemies.c, superbigpileright_base_state_gomove_ace00: returns the DOL state 0x80353BE4, the base of daEnSuperBigPileRight_c::StateID_GoMove) */
static void spr_superID_GoMove(GM_CTX) {
    R(3) = D_80353BE4;
}

/* ================================================================== daEnSwitchdoor_c (sd, linked 0x80AAD0F0-0x80AAD37F) */

/* 0x80AAD0F0: the profile's build (EN_SWITCHDOOR): new daEnSwitchdoor_c, its constructor inlined */
static void sd_build(GM_CTX) {
    I2_FN(0x80AAD0F0u);
    R(3) = 1504;
    BL(0x80AAD110u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAD120u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80303658;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AAD134u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80AAD144u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80AAD150u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80B10000u;
        R(4) = SD_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = SD_VTABLE;
        gm_set_u32(R(30) + 1488, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        gm_set_u32(R(30) + 1500, R(31));
    }
    R(3) = R(30);
}

/* 0x80AAD190: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void sd_vf294(GM_CTX) {
    I2_FN(0x80AAD190u);
    int skip_80AAD1FC = 0;
    R(6) = 0x80430000u;
    R(4) = D_80429D18;
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429D19);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80430000u;
        R(4) = gm_u16(D_80429D18);
        R(6) = gm_u32(D_8042A078);
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
        R(5) = gm_u32(R(6) + 0);
        R(6) = gm_u32(R(6) + 4);
        R(0) = R(5) &R(0);
        R(4) = R(6) &R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 1500, R(0));
            skip_80AAD1FC = 1;
        }
    }
    if (!skip_80AAD1FC) {
        R(0) = 1;
        gm_set_u32(R(3) + 1500, R(0));
        R(3) = R(3) + 328;
        BL(0x80AAD1FCu, hle_ActivePhysics_AddToList);
    }
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(1, SD_RO_49E0);
    LFS(0, SD_RO_49E4);
    STFS(R(31) + 800, 1);
    STFS(R(31) + 804, 0);
}

/* 0x80AAD230: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void sd_vf298(GM_CTX) {
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(3) + 856);
    R(4) = gm_u32(D_8042A078);
    R(6) = gm_u32(R(3) + 860);
    R(0) = gm_u32(R(4) + 0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1500);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) return;
        R(0) = 1;
        gm_set_u32(R(3) + 1500, R(0));
        R(3) = R(3) + 328;
        hle_ActivePhysics_AddToList(ctx, base); return;
    }
    R(0) = gm_u32(R(3) + 1500);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) return;
    R(0) = 0;
    gm_set_u32(R(3) + 1500, R(0));
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80AAD290: (by use) no calls */
static void sd_fD290(GM_CTX) {
}

/* 0x80AAD2A0: preDraw (vtable + 0x30) */
static void sd_preDraw(GM_CTX) {
    I2_FN(0x80AAD2A0u);
    NV_R(31, R(3));
    BL(0x80AAD2B8u, hle_beforeDraw__5dEn_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(31) + 1500);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
}

/* 0x80AAD2F0: dtor (vtable + 0x48) */
static void sd_dtor(GM_CTX) {
    I2_FN(0x80AAD2F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80AAD32Cu, hle___dt__Q23m3d6fanm_cFv);
                }
                R(3) = R(30) + 1348;
                R(4) = -1;
                BL(0x80AAD338u, hle___dt__Q23m3d5mdl_cFv);
                R(3) = R(30) + 1316;
                R(4) = -1;
                BL(0x80AAD344u, __dt__16dHeapAllocator_cFv_80069060);
                R(3) = R(30);
                R(4) = 0;
                BL(0x80AAD350u, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AAD360u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnSyncroBarnar_c (syb, linked 0x80AAD380-0x80AAE4EF) */

/* 0x80AAD380: the profile's build (EN_SYNCRO_BARNAR): new daEnSyncroBarnar_c, its constructor inlined */
static void syb_build(GM_CTX) {
    I2_FN(0x80AAD380u);
    gptr sp = gm_frame_sp;
    R(3) = 3080;
    BL(0x80AAD39Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAD3ACu, hle___ct__5dEn_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(28) + 1316;
        R(4) = SYB_DATA_6C3C;
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80AAD3C0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        BL(0x80AAD3D0u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1412, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(28) + 1428;
        gm_set_u32(R(28) + 1416, R(30));
        gm_set_u32(R(28) + 1420, R(29));
        gm_set_u32(R(28) + 1424, R(29));
        BL(0x80AAD3F0u, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x80330000u);
        R(3) = R(28) + 1460;
        NV_R(31, D_80329578);
        gm_set_u32(R(28) + 1416, R(31));
        gm_set_u32(R(28) + 1456, R(29));
        BL(0x80AAD408u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1524, R(29));
        R(3) = R(28) + 1540;
        gm_set_u32(R(28) + 1528, R(30));
        gm_set_u32(R(28) + 1532, R(29));
        gm_set_u32(R(28) + 1536, R(29));
        BL(0x80AAD420u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1528, R(31));
        R(3) = R(28) + 1580;
        gm_set_u32(R(28) + 1568, R(29));
        BL(0x80AAD430u, hle___ct__9dBg_ctr_cFv);
        NV_R(27, R(28) + 1860);
        R(3) = R(27);
        BL(0x80AAD43Cu, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(30, R(28) + 2156);
        NV_R(31, D_80329958);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(30);
        gm_set_u32(R(27) + 276, R(29));
        gm_set_u32(R(27) + 280, R(29));
        gm_set_u8(R(27) + 284, R(29));
        gm_set_u8(R(27) + 285, R(29));
        gm_set_u32(R(27) + 288, R(29));
        gm_set_u32(R(27) + 292, R(29));
        BL(0x80AAD46Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(30) + 0, R(31));
        R(4) = 0x80B10000u;
        NV_R(27, R(28) + 2488);
        gm_set_u32(R(30) + 276, R(29));
        R(4) = SYB_VTABLE;
        R(3) = R(27);
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, R(29));
        gm_set_u8(R(30) + 285, R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        gm_set_u32(R(28) + 2484, R(29));
        BL(0x80AAD4A4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(30, R(28) + 2784);
        R(3) = R(30);
        gm_set_u32(R(27) + 276, R(29));
        gm_set_u32(R(27) + 280, R(29));
        gm_set_u8(R(27) + 284, R(29));
        gm_set_u8(R(27) + 285, R(29));
        gm_set_u32(R(27) + 288, R(29));
        gm_set_u32(R(27) + 292, R(29));
        BL(0x80AAD4CCu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(30) + 0, R(31));
        gm_set_u32(R(30) + 276, R(29));
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, R(29));
        gm_set_u8(R(30) + 285, R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
    }
    R(3) = R(28);
    R(11) = sp + 32;
}

/* 0x80AAD510: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void syb_vf29C(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    LFS(1, SYB_RO_4A28);
    R(5) = 0x80430000u;
    LFS(0, D_8042BB08);
    FS(0, F(1) + F(0));
    LFS(2, D_8042BB0C);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 2);
    STFS(R(3) + 828, 2);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
}

/* 0x80AAD560: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void syb_vf298(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = SYB_RO_49E8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = SYB_RO_49F8;
    R(6) = SYB_RO_49E8;
    R(5) = SYB_RO_4A18;
    R(4) = SYB_RO_4A08;
    LFS(1, R(7) + R(0));
    LFS(0, R(6) + R(0));
    LFS(3, R(5) + R(0));
    LFS(2, R(4) + R(0));
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 3);
}

/* 0x80AAD5B0: (by use) calls __ptmf_scall */
static void syb_fD5B0(GM_CTX) {
    I2_FN(0x80AAD5B0u);
    R(4) = SYB_RO_4A30;
    R(0) = gm_u8(R(3) + 840);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x80AAD5D4u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
}

/* 0x80AAD5F0: (by use) referenced from 0x80AD4A38 (a callback); no calls */
static void syb_callback_D5F0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SCALE_X);
    R(4) = SYB_RO_49E8;
    LFS(2, SYB_RO_4A64);
    LFS(0, SYB_RO_4A70);
    FS(4, F(2) * F(1));
    LFS(3, SYB_RO_4A60);
    LFS(2, SYB_RO_4A68);
    STFS(R(3) + 368, 0);
    FS(3, F(3) * F(4));
    LFS(1, SYB_RO_4A6C);
    FS(0, F(2) * F(3));
    STFS(R(3) + 364, 0);
    FS(0, F(1) + F(0));
    STFS(R(3) + 356, 0);
}

/* 0x80AAD630: (by use) referenced from 0x80AD4A44 (a callback); no calls */
static void syb_callback_D630(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SCALE_X);
    R(4) = SYB_RO_49E8;
    LFS(2, SYB_RO_4A64);
    LFS(0, SYB_RO_4A70);
    FS(4, F(2) * F(1));
    LFS(3, SYB_RO_4A60);
    LFS(2, SYB_RO_4A68);
    STFS(R(3) + 368, 0);
    FS(3, F(3) * F(4));
    LFS(1, SYB_RO_4A6C);
    FS(0, F(2) * F(3));
    STFS(R(3) + 364, 0);
    FS(0, F(1) + F(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 356, 0);
}

/* 0x80AAD680: (by use) referenced from 0x80AD4A50 (a callback); no calls */
static void syb_callback_D680(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SCALE_X);
    R(4) = SYB_RO_49E8;
    LFS(2, SYB_RO_4A64);
    LFS(0, SYB_RO_4A70);
    FS(4, F(2) * F(1));
    LFS(3, SYB_RO_4A60);
    LFS(2, SYB_RO_4A68);
    STFS(R(3) + 364, 0);
    FS(3, F(3) * F(4));
    LFS(1, SYB_RO_4A6C);
    FS(0, F(2) * F(3));
    STFS(R(3) + 368, 0);
    FS(0, F(1) + F(0));
    STFS(R(3) + 360, 0);
}

/* 0x80AAD6C0: (by use) referenced from 0x80AD4A5C (a callback); no calls */
static void syb_callback_D6C0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SCALE_X);
    R(4) = SYB_RO_49E8;
    LFS(2, SYB_RO_4A64);
    LFS(0, SYB_RO_4A70);
    FS(4, F(2) * F(1));
    LFS(3, SYB_RO_4A60);
    LFS(2, SYB_RO_4A68);
    STFS(R(3) + 364, 0);
    FS(3, F(3) * F(4));
    LFS(1, SYB_RO_4A6C);
    FS(0, F(2) * F(3));
    STFS(R(3) + 368, 0);
    FS(0, F(1) + F(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 360, 0);
}

/* 0x80AAD710: preExecute (vtable + 0x24) */
static void syb_preExecute(GM_CTX) {
    I2_FN(0x80AAD710u);
    int skip_80AAD854 = 0;
    int skip_80AAD8B0 = 0;
    int skip_R0000 = 0;
    int skip_R0001 = 0;
    NV_R(30, R(3));
    BL(0x80AAD72Cu, beforeExecute__5dEn_cFv_80095240);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 2484);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_R0001 = 1;
        if (!skip_R0001) {
            BL(0x80AAD754u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_R0000 = 1;
            if (!skip_R0000) {
                R(0) = gm_u32(R(30) + 4);
                R(4) = R(30) + 2472;
                R(5) = R(30) + 2476;
                R(6) = rotl32(R(0), 24) & 0x1u;
                BL(0x80AAD778u, hle_fn_2_4B7E0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 2476);
                    R(3) = R(30) + 916;
                    gm_set_u16(R(30) + 2452, R(0));
                    R(12) = gm_u32(R(30) + 916);
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AAD7B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    NV_R(31, 0x80B20000u);
                    R(4) = SYB_BSS_B864;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AAD7C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) skip_80AAD8B0 = 1;
                    if (!skip_80AAD8B0) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(4) = SYB_BSS_B864;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80AAD7F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80AAD8B0 = 1;
                    }
                }
                if (!skip_80AAD8B0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u16(R(30) + 2452, R(0));
                        R(3) = R(30) + 916;
                        R(12) = gm_u32(R(30) + 916);
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80AAD810u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        NV_R(31, 0x80B20000u);
                        R(4) = SYB_BSS_B864;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80AAD828u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = (uint32_t)-(int32_t)R(3);
                        R(0) = R(0) | R(3);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) skip_80AAD8B0 = 1;
                        if (!skip_80AAD8B0) {
                            R(12) = gm_u32(R(30) + FB_VTABLE);
                            R(3) = R(30);
                            R(4) = SYB_BSS_B864;
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80AAD850u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_80AAD8B0 = 1;
                        }
                    }
                    if (!skip_80AAD8B0) {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                        if (CR_BIT(ctx, 2)) skip_80AAD854 = 1;
                        if (!skip_80AAD854) {
                            skip_80AAD8B0 = 1;
                        }
                    }
                }
            }
        }
    }
    if (!skip_80AAD854 && !skip_80AAD8B0 && !skip_R0000 && !skip_R0001) {
        R(3) = 0;
        return;
    }
    if (!skip_80AAD854 && !skip_80AAD8B0 && !skip_R0000) {
        R(3) = 1;
        return;
    }
    if (!skip_80AAD854 && !skip_80AAD8B0) {
        R(3) = 1;
        return;
    }
    if (!skip_80AAD8B0) {
        R(0) = gm_u32(R(30) + 2476);
        R(3) = R(30) + 916;
        gm_set_u16(R(30) + 2452, R(0));
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAD870u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x80B20000u);
        R(4) = SYB_BSS_B824;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAD888u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = SYB_BSS_B824;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AAD8B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 1;
}

/* 0x80AAD8D0: (by use) no calls */
static void syb_fD8D0(GM_CTX) {
    GM_FN(0x80AAD8D0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = SYB_RO_49E8;
    R(0) = 0x43300000u;
    R(4) = gm_u32(R(4) + 924);
    gm_set_u32(sp + 8, R(0));
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = SYB_RO_4A80; FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    LFS(2, SYB_RO_4A74);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(1, SYB_RO_4A64);
    FS(3, F(0) - F(3));
    LFS(0, SYB_RO_4A78);
    FS(2, F(2) * F(3));
    STFS(R(3) + 2460, 2);
    FS(1, F(2) / F(1));
    STFS(R(3) + 2464, 1);
    FS(0, F(1) / F(0));
    STFS(R(3) + 2468, 0);
}

/* 0x80AAD930: (by use) calls search; 1 call to the row's own */
static void syb_fD930(GM_CTX) {
    I2_FN(0x80AAD930u);
    int skip_80AAD974 = 0;
    int skip_80AAD980 = 0;
    NV_R(31, R(3));
    R(3) = 153;
    BL(0x80AAD94Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(31) + 2456);
        R(0) = gm_u32(R(3) + 920);
        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
        if (!CR_BIT(ctx, 2)) skip_80AAD974 = 1;
        if (!skip_80AAD974) {
            skip_80AAD980 = 1;
        }
    }
    if (!skip_80AAD974 && !skip_80AAD980) {
        R(3) = 0;
        return;
    }
    if (!skip_80AAD980) {
        R(3) = R(31);
        BL(0x80AAD97Cu, hle_fn_3_10AB60);
        R(4) = R(3);
    }
    R(3) = R(4);
}

/* 0x80AAD9A0: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void syb_vf28C(GM_CTX) {
    I2_FN(0x80AAD9A0u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1528;
    BL(0x80AAD9C4u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1460;
    LFS(1, SYB_RO_4A88);
    R(4) = R(31) + 1528;
    BL(0x80AAD9D8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 328;
    BL(0x80AAD9E0u, hle_ActivePhysics_AddToList);
}

/* 0x80AADA00: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void syb_vf294(GM_CTX) {
    hle_fn_3_7C50(ctx, base); return;
}

/* 0x80AADA10: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void syb_vf290(GM_CTX) {
    I2_FN(0x80AADA10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1528;
    { ctx->lr = 0x80AADA38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u16(R(31) + 2452);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 2472);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(3) = 0x80AD0000u;
        R(0) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = SYB_RO_4A80; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(0));
        LFS(1, R(31) + 2468);
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        LFS(0, R(31) + 2464);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        STFS(R(31) + AC_SCALE_X, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SCALE_X, 0);
        }
    } else {
        R(4) = gm_u32(R(31) + 2472);
        R(0) = 0x43300000u;
        R(5) = 0x80AD0000u;
        gm_set_u32(sp + 8, R(0));
        R(4) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = SYB_RO_4A80; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(4));
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + 2468);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        LFS(1, R(31) + 2464);
        FS(3, F(0) - F(3));
        LFS(0, SYB_RO_4A8C);
        FS(2, F(2) * F(3));
        FS(1, F(1) - F(2));
        STFS(R(31) + AC_SCALE_X, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SCALE_X, 0);
        }
    }
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SCALE_X);
    LFS(0, SYB_RO_4A88);
    STFS(R(31) + AC_SCALE_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_SCALE_Y, 0);
    }
    R(3) = R(31);
    BL(0x80AADAF8u, hle_fn_3_10A7E0);
}

/* 0x80AADB10: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void syb_vf280(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, SYB_RO_4A8C);
    STFS(R(3) + AC_SCALE_X, 0);
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80AADB30: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void syb_vf288(GM_CTX) {
}

/* 0x80AADB40: vf284 (vtable + 0x284) (past dEn_c's slots: the class's own) */
static void syb_vf284(GM_CTX) {
    I2_FN(0x80AADB40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 2452);
    cr_cmp_u(ctx, 0, R(0), 0x28u);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 840);
        R(7) = 0x80B10000u;
        R(4) = 0x80B10000u;
        LFS(2, R(3) + AC_POS_X);
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(7) = SYB_BSS_1888;
        LFS(0, R(7) + R(0));
        R(6) = R(7) + R(0);
        LFS(1, R(6) + 4);
        R(5) = 0x80AD0000u;
        FS(2, F(2) + F(0));
        LFS(0, SYB_RO_4A90);
        R(4) = SYB_DATA_A564;
        R(6) = sp + 8;
        STFS(sp + 8, 2);
        R(5) = 0;
        LFS(2, R(3) + AC_POS_Y);
        R(7) = 0;
        R(8) = 0;
        FS(1, F(2) + F(1));
        STFS(sp + 16, 0);
        STFS(sp + 12, 1);
        { uint32_t ea_ = R(3) + 2488; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AADBC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 2784);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 2784;
        R(6) = sp + 8;
        R(12) = gm_u32(R(12) + 160);
        R(4) = SYB_DATA_A578;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AADBF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AADC10: initializeState_Syncro (daEnSyncroBarnar_c::StateID_Syncro) */
static void syb_initializeState_Syncro(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 28) & 0xFu;
    gm_set_u32(R(3) + 2456, R(0));
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80AADC30: finalizeState_Syncro (daEnSyncroBarnar_c::StateID_Syncro) */
static void syb_finalizeState_Syncro(GM_CTX) {
}

/* 0x80AADC40: executeState_Syncro (daEnSyncroBarnar_c::StateID_Syncro) */
static void syb_executeState_Syncro(GM_CTX) {
    I2_FN(0x80AADC40u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80AADC5Cu, hle_fn_3_10AB60);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        R(3) = R(31);
        gm_set_u32(R(31) + 2484, R(0));
        BL(0x80AADC78u, hle_fn_3_10AB00);
    }
}

/* 0x80AADC90: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void syb_vf2A4(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = SYB_BSS_B7E8;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AADCB0: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void syb_vf2A0(GM_CTX) {
    I2_FN(0x80AADCB0u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AADCCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SYB_BSS_B864;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AADCE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80AADD00: dtor (vtable + 0x48) */
static void syb_dtor(GM_CTX) {
    I2_FN(0x80AADD00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0xAE0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80AADD44u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80AADD58u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x9B8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80AADD74u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80AADD88u, hle___dt__Q23EGG6EffectFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(29); R(31) = a_ + 0x86Cu; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80AADDACu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80AADDC0u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(29); R(31) = a_ + 0x744u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80AADDDCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80AADDF0u, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1580;
            R(4) = -1;
            BL(0x80AADDFCu, hle___dt__9dBg_ctr_cFv);
            R(3) = R(29) + 1528;
            R(4) = -1;
            BL(0x80AADE08u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(29) + 1460;
            R(4) = -1;
            BL(0x80AADE14u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1416;
            R(4) = -1;
            BL(0x80AADE20u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80AADE2Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80AADE38u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80AADE44u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80AADE54u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80AADE80: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, syncrobarnar_static_init_ade80: static initialiser of daEnSyncroBarnar_c: Syncro 0x80B1B7E8 as an sFStateID_c (vtable 0x80B0A948), then Wait 0x80B1B824 and Fire 0x80B1B864 as sFStateVirtualID_c (vtable 0x80B0A914) whose bases are daEnBarnar_c's Wait and Fire (fn_3_10B430, fn_3_10B420), each named (0x80B0A8A8..) and registered for destruction) */
static void syb_staticInit(GM_CTX) {
    I2_FN(0x80AADE80u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, SYB_PROFILE);
    R(3) = SYB_PTMF;
    NV_R(26, gm_u32(SYB_PTMF));
    R(6) = SYB_PTMF + 12;
    R(5) = SYB_PTMF + 24;
    R(12) = gm_u32(SYB_PTMF + 4);
    NV_R(28, SYB_BSS_B7D8);
    R(11) = gm_u32(SYB_PTMF + 8);
    R(4) = SYB_DATA_A8A8;
    R(10) = gm_u32(SYB_PTMF + 12);
    R(3) = SYB_BSS_B7E8;
    R(9) = gm_u32(SYB_PTMF + 16);
    R(8) = gm_u32(SYB_PTMF + 20);
    R(7) = gm_u32(SYB_PTMF + 24);
    R(6) = gm_u32(SYB_PTMF + 28);
    R(0) = gm_u32(SYB_PTMF + 32);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AADF04u, hle___ct__12dStateBase_cFPCc);
    NV_R(27, 0x80B10000u);
    R(3) = SYB_BSS_B7E8;
    NV_R(26, gm_u32(sp + 104));
    NV_R(27, SYB_DATA_A948);
    R(12) = gm_u32(sp + 108);
    R(4) = 0x80AB0000u;
    R(11) = gm_u32(sp + 112);
    R(4) = D_80AAE130;
    R(10) = gm_u32(sp + 92);
    R(5) = SYB_BSS_B7D8;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SYB_BSS_B7E8, R(27));
    gm_set_u32(SYB_BSS_B7F4, R(26));
    gm_set_u32(SYB_BSS_B7F8, R(12));
    gm_set_u32(SYB_BSS_B7FC, R(11));
    gm_set_u32(SYB_BSS_B800, R(10));
    gm_set_u32(SYB_BSS_B804, R(9));
    gm_set_u32(SYB_BSS_B808, R(8));
    gm_set_u32(SYB_BSS_B80C, R(7));
    gm_set_u32(SYB_BSS_B810, R(6));
    gm_set_u32(SYB_BSS_B814, R(0));
    BL(0x80AADF6Cu, __register_global_object_809A2E40);
    R(5) = SYB_DATA_A860;
    R(4) = SYB_DATA_A86C;
    R(3) = SYB_DATA_A878;
    R(11) = gm_u32(SYB_DATA_A860);
    R(10) = gm_u32(SYB_DATA_A864);
    NV_R(27, SYB_DATA_A8CC);
    R(9) = gm_u32(SYB_DATA_A868);
    R(8) = gm_u32(SYB_DATA_A86C);
    R(7) = gm_u32(SYB_DATA_A870);
    R(6) = gm_u32(SYB_DATA_A874);
    R(5) = gm_u32(SYB_DATA_A878);
    R(4) = gm_u32(SYB_DATA_A87C);
    R(0) = gm_u32(SYB_DATA_A880);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AADFC8u, hle_fn_3_10B430);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SYB_BSS_B824;
    BL(0x80AADFD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SYB_BSS_B824;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, SYB_DATA_A914);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80AB0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80AAE190;
    R(8) = gm_u32(sp + 64);
    R(5) = SYB_BSS_B818;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SYB_BSS_B830, R(27));
    gm_set_u32(SYB_BSS_B834, R(12));
    gm_set_u32(SYB_BSS_B838, R(11));
    gm_set_u32(SYB_BSS_B83C, R(10));
    gm_set_u32(SYB_BSS_B840, R(9));
    gm_set_u32(SYB_BSS_B844, R(8));
    gm_set_u32(SYB_BSS_B848, R(7));
    gm_set_u32(SYB_BSS_B84C, R(6));
    gm_set_u32(SYB_BSS_B850, R(0));
    gm_set_u32(SYB_BSS_B824, R(30));
    gm_set_u32(SYB_BSS_B854, R(26));
    BL(0x80AAE044u, __register_global_object_809A2E40);
    R(5) = SYB_DATA_A884;
    R(4) = SYB_DATA_A890;
    R(3) = SYB_DATA_A89C;
    R(11) = gm_u32(SYB_DATA_A884);
    R(10) = gm_u32(SYB_DATA_A888);
    NV_R(27, SYB_DATA_A8F0);
    R(9) = gm_u32(SYB_DATA_A88C);
    R(8) = gm_u32(SYB_DATA_A890);
    R(7) = gm_u32(SYB_DATA_A894);
    R(6) = gm_u32(SYB_DATA_A898);
    R(5) = gm_u32(SYB_DATA_A89C);
    R(4) = gm_u32(SYB_DATA_A8A0);
    R(0) = gm_u32(SYB_DATA_A8A4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AAE0A0u, hle_fn_3_10B420);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = SYB_BSS_B864;
    BL(0x80AAE0B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SYB_BSS_B864;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80AAE190;
    R(11) = gm_u32(sp + 40);
    R(5) = SYB_BSS_B858;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SYB_BSS_B870, R(27));
    gm_set_u32(SYB_BSS_B874, R(12));
    gm_set_u32(SYB_BSS_B878, R(11));
    gm_set_u32(SYB_BSS_B87C, R(10));
    gm_set_u32(SYB_BSS_B880, R(9));
    gm_set_u32(SYB_BSS_B884, R(8));
    gm_set_u32(SYB_BSS_B888, R(7));
    gm_set_u32(SYB_BSS_B88C, R(6));
    gm_set_u32(SYB_BSS_B890, R(0));
    gm_set_u32(SYB_BSS_B864, R(30));
    gm_set_u32(SYB_BSS_B894, R(29));
    BL(0x80AAE110u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x80AAE1F0: a state's base StateID (sFStateVirtualID_c: returns 0x80B118F4, 0x80B118F4) - (gm_en_enemies.c, syncrobarnar_base_state_fire_ae1f0: returns daEnBarnar_c's StateID_Fire 0x80B118F4, the base of daEnSyncroBarnar_c::StateID_Fire) */
static void syb_superID_Fire(GM_CTX) {
    R(3) = SYB_BSS_18F4;
}

/* 0x80AAE200: a state's base StateID (sFStateVirtualID_c: returns 0x80B118B4, 0x80B118B4) - (gm_en_enemies.c, syncrobarnar_base_state_wait_ae200: returns daEnBarnar_c's StateID_Wait 0x80B118B4, the base of daEnSyncroBarnar_c::StateID_Wait) */
static void syb_superID_Wait(GM_CTX) {
    R(3) = SYB_BSS_18B4;
}

/* ================================================================== daEnTarzanrope_c (tr, linked 0x80AAE4F0-0x80AAE5AF) */

/* 0x80AAE4F0: the profile's build (EN_TARZANROPE): new daEnTarzanrope_c, its constructor inlined */
static void tr_build(GM_CTX) {
    I2_FN(0x80AAE4F0u);
    R(3) = 1320;
    BL(0x80AAE508u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAE518u, hle___ct__5dEn_cFv);
        R(3) = TR_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80AAE540: create (vtable + 0x8) */
static void tr_create(GM_CTX) {
    R(3) = 2;
}

/* 0x80AAE550: dtor (vtable + 0x48) */
static void tr_dtor(GM_CTX) {
    I2_FN(0x80AAE550u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80AAE57Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AAE58Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnTeresa_c (ter, linked 0x80AAE5B0-0x80AB116F) */

/* 0x80AAE5B0: the profile's build (EN_TERESA): new daEnTeresa_c, its constructor inlined - (gm_en_enemies.c, teresa_build_ae5b0: build function of daEnTeresa_c (profile 0x80B0AC10): allocates 2536 bytes, dEn_c's constructor, the vtable 0x80B0AD28, heap allocator +1320, three models +1352 / +1416 / +1480, three anims +1544 / +1600 / +1656, three animation objects with allocators at +1712 / +1756 / +1800, two more anims +1852 / +1908, the level effect +1964 and an ActivePhysics +2260; returns the object or 0) */
static void ter_build(GM_CTX) {
    I2_FN(0x80AAE5B0u);
    gptr sp = gm_frame_sp;
    R(3) = 2536;
    BL(0x80AAE5CCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAE5DCu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(28) + 1320;
        R(4) = TER_VTABLE;
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80AAE5F0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1348, R(29));
        R(3) = R(28) + 1352;
        BL(0x80AAE600u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1416;
        BL(0x80AAE608u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1480;
        BL(0x80AAE610u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(28) + 1544);
        R(3) = R(27);
        BL(0x80AAE61Cu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, 0x80AD0000u);
        NV_R(31, R(28) + 1600);
        NV_R(30, TER_DATA_5DC0);
        gm_set_u32(R(27) + 0, R(30));
        R(3) = R(31);
        BL(0x80AAE634u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(28) + 1656);
        gm_set_u32(R(31) + 0, R(30));
        R(3) = R(27);
        BL(0x80AAE644u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(27) + 0, R(30));
        NV_R(30, D_803295D8);
        R(3) = R(28) + 1728;
        gm_set_u32(R(28) + 1712, R(29));
        gm_set_u32(R(28) + 1716, R(30));
        gm_set_u32(R(28) + 1720, R(29));
        gm_set_u32(R(28) + 1724, R(29));
        BL(0x80AAE668u, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x80330000u);
        R(3) = R(28) + 1772;
        NV_R(31, D_80329548);
        gm_set_u32(R(28) + 1716, R(31));
        gm_set_u32(R(28) + 1756, R(29));
        gm_set_u32(R(28) + 1760, R(30));
        gm_set_u32(R(28) + 1764, R(29));
        gm_set_u32(R(28) + 1768, R(29));
        BL(0x80AAE68Cu, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1760, R(31));
        R(3) = R(28) + 1820;
        gm_set_u32(R(28) + 1800, R(29));
        gm_set_u32(R(28) + 1804, R(29));
        gm_set_u32(R(28) + 1808, R(30));
        gm_set_u32(R(28) + 1812, R(29));
        gm_set_u32(R(28) + 1816, R(29));
        BL(0x80AAE6ACu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(30, R(28) + 1852);
        R(3) = D_80329578;
        gm_set_u32(R(28) + 1808, R(3));
        R(3) = R(30);
        gm_set_u32(R(28) + 1848, R(29));
        BL(0x80AAE6C8u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(31, 0x80AE0000u);
        NV_R(27, R(28) + 1908);
        NV_R(31, TER_DATA_8198);
        gm_set_u32(R(30) + 0, R(31));
        R(3) = R(27);
        BL(0x80AAE6E0u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, R(28) + 1964);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(30);
        BL(0x80AAE6F0u, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329958;
        gm_set_u32(R(30) + 0, R(3));
        R(3) = R(28) + 2260;
        gm_set_u32(R(30) + 276, R(29));
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, R(29));
        gm_set_u8(R(30) + 285, R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
        BL(0x80AAE71Cu, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(28);
    R(11) = sp + 32;
}

/* 0x80AAE740: the profile's build (EN_BIG_TERESA): new daEnTeresa_c, its constructor inlined */
static void ter_buildBig(GM_CTX) {
    I2_FN(0x80AAE740u);
    gptr sp = gm_frame_sp;
    R(3) = 2536;
    BL(0x80AAE75Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAE76Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(28) + 1320;
        R(4) = TER_VTABLE;
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80AAE780u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1348, R(29));
        R(3) = R(28) + 1352;
        BL(0x80AAE790u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1416;
        BL(0x80AAE798u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1480;
        BL(0x80AAE7A0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(28) + 1544);
        R(3) = R(27);
        BL(0x80AAE7ACu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, 0x80AD0000u);
        NV_R(31, R(28) + 1600);
        NV_R(30, TER_DATA_5DC0);
        gm_set_u32(R(27) + 0, R(30));
        R(3) = R(31);
        BL(0x80AAE7C4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(28) + 1656);
        gm_set_u32(R(31) + 0, R(30));
        R(3) = R(27);
        BL(0x80AAE7D4u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(27) + 0, R(30));
        NV_R(30, D_803295D8);
        R(3) = R(28) + 1728;
        gm_set_u32(R(28) + 1712, R(29));
        gm_set_u32(R(28) + 1716, R(30));
        gm_set_u32(R(28) + 1720, R(29));
        gm_set_u32(R(28) + 1724, R(29));
        BL(0x80AAE7F8u, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x80330000u);
        R(3) = R(28) + 1772;
        NV_R(31, D_80329548);
        gm_set_u32(R(28) + 1716, R(31));
        gm_set_u32(R(28) + 1756, R(29));
        gm_set_u32(R(28) + 1760, R(30));
        gm_set_u32(R(28) + 1764, R(29));
        gm_set_u32(R(28) + 1768, R(29));
        BL(0x80AAE81Cu, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1760, R(31));
        R(3) = R(28) + 1820;
        gm_set_u32(R(28) + 1800, R(29));
        gm_set_u32(R(28) + 1804, R(29));
        gm_set_u32(R(28) + 1808, R(30));
        gm_set_u32(R(28) + 1812, R(29));
        gm_set_u32(R(28) + 1816, R(29));
        BL(0x80AAE83Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(30, R(28) + 1852);
        R(3) = D_80329578;
        gm_set_u32(R(28) + 1808, R(3));
        R(3) = R(30);
        gm_set_u32(R(28) + 1848, R(29));
        BL(0x80AAE858u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(31, 0x80AE0000u);
        NV_R(27, R(28) + 1908);
        NV_R(31, TER_DATA_8198);
        gm_set_u32(R(30) + 0, R(31));
        R(3) = R(27);
        BL(0x80AAE870u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, R(28) + 1964);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(30);
        BL(0x80AAE880u, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329958;
        gm_set_u32(R(30) + 0, R(3));
        R(3) = R(28) + 2260;
        gm_set_u32(R(30) + 276, R(29));
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, R(29));
        gm_set_u8(R(30) + 285, R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
        BL(0x80AAE8ACu, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(28);
    R(11) = sp + 32;
}

/* 0x80AAE8D0: create (vtable + 0x8) - (gm_en_enemies.c, teresa_create_ae8d0: daEnTeresa_c create: profile 0xB0 is type +2512 = 0, others type 1 with pos.z from fn_800A76E0; the model setup fn_3_10C810; +2516 = settings bits 0-3 capped at 1, +2520 = bits 4-7; the collider +328 (0x80AD4AC8), direction toward the furthest player, scales and sizes per type (type 0 takes a number from the u16 +316 of the object 0x80429F10 points to, counting it modulo 8), rot.y from 0x8042C1A4, the second collider +2260 (0x80AD4AEC) sized from +2424.., the home +2452.., counters +2480 / +2500 / +2530, flag 0x8 of +288; state Move 0x80B1B8A8; returns 1) */
static void ter_create(GM_CTX) {
    I2_FN(0x80AAE8D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, TER_RO_4A98);
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0xB0u);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 2512, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 2512, R(0));
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_80429F10);
        BL(0x80AAE91Cu, fn_800A76E0);
        STFS(R(30) + AC_POS_Z, 1);
    }
    R(3) = R(30);
    BL(0x80AAE928u, hle_fn_3_10C810);
    R(3) = gm_u32(R(30) + 4);
    R(0) = R(3) & 0xFu;
    R(3) = rotl32(R(3), 28) & 0xFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u32(R(30) + 2520, R(3));
    gm_set_u32(R(30) + 2516, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 1;
        gm_set_u32(R(30) + 2516, R(0));
    }
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = TER_RO_4AC8;
    BL(0x80AAE95Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80AAE968u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u32(R(30) + 2512);
    R(4) = 0;
    gm_set_u8(R(30) + 840, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u8(R(30) + 877, R(4));
    if (CR_BIT(ctx, 2)) {
        LFS(3, TER_RO_4B10);
        LFS(2, TER_RO_4B14);
        LFS(1, TER_RO_4B18);
        LFS(0, TER_RO_4B1C);
        STFS(R(30) + AC_SCALE_X, 3);
        STFS(R(30) + AC_SCALE_Y, 3);
        STFS(R(30) + AC_SCALE_Z, 3);
        STFS(R(30) + 208, 2);
        STFS(R(30) + 212, 1);
        STFS(R(30) + 216, 2);
        STFS(R(30) + 2424, 2);
        STFS(R(30) + 2428, 0);
    } else {
        R(4) = 0x80430000u;
        LFS(2, TER_RO_4AB4);
        R(3) = gm_u32(D_80429F10);
        LFS(1, TER_RO_4B14);
        R(0) = gm_u16(R(3) + 316);
        gm_set_u8(R(30) + 2534, R(0));
        LFS(0, TER_RO_4B18);
        R(4) = gm_u32(D_80429F10);
        R(3) = gm_u16(R(4) + 316);
        R(0) = R(3) + 1;
        R(0) = R(0) & 0x7u;
        gm_set_u16(R(4) + 316, R(0));
        STFS(R(30) + AC_SCALE_X, 2);
        STFS(R(30) + AC_SCALE_Y, 2);
        STFS(R(30) + AC_SCALE_Z, 2);
        STFS(R(30) + 208, 1);
        STFS(R(30) + 212, 0);
        STFS(R(30) + 216, 1);
        STFS(R(30) + 2424, 1);
        STFS(R(30) + 2428, 1);
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = 0x80430000u;
    LFS(2, TER_RO_4B20);
    R(4) = 1;
    LFS(1, R(30) + AC_SCALE_X);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(0, R(30) + AC_SCALE_Y);
    R(3) = D_8042C1A4;
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    FS(1, F(2) * F(1));
    FS(0, F(2) * F(0));
    gm_set_u8(R(30) + 486, R(4));
    R(3) = R(30) + 328;
    STFS(R(30) + 2432, 1);
    STFS(R(30) + 2436, 0);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    BL(0x80AAEA48u, hle_ActivePhysics_AddToList);
    LFS(3, R(30) + 2424);
    R(4) = R(30);
    LFS(2, R(30) + 2428);
    R(3) = R(30) + 2260;
    LFS(1, R(30) + 2432);
    R(5) = TER_RO_4AEC;
    LFS(0, R(30) + 2436);
    STFS(R(30) + 356, 3);
    STFS(R(30) + 360, 2);
    STFS(R(30) + 364, 1);
    STFS(R(30) + 368, 0);
    BL(0x80AAEA78u, hle_ActivePhysics_InitWithStruct);
    R(4) = 0x80430000u;
    R(3) = R(30) + 2260;
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 2420, R(0));
    BL(0x80AAEA8Cu, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 2520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        LFS(0, D_8042BB08);
        LFS(2, TER_RO_4B24);
        LFS(1, D_8042BB0C);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
        STFS(R(30) + 824, 2);
        STFS(R(30) + 828, 1);
        STFS(R(30) + 832, 0);
        STFS(R(30) + 836, 0);
    }
    R(0) = gm_u32(R(30) + 288);
    R(8) = 0;
    LFS(2, R(30) + AC_POS_X);
    R(7) = 2;
    LFS(1, R(30) + AC_POS_Y);
    R(0) = R(0) | 0x8u;
    LFS(0, R(30) + AC_POS_Z);
    R(6) = 4;
    R(5) = 1;
    STFS(R(30) + 2452, 2);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    STFS(R(30) + 2456, 1);
    R(4) = TER_BSS_B8A8;
    STFS(R(30) + 2460, 0);
    gm_set_u32(R(30) + 2484, R(8));
    gm_set_u16(R(30) + 2530, R(7));
    gm_set_u32(R(30) + 2500, R(6));
    gm_set_u32(R(30) + 2480, R(5));
    gm_set_u32(R(30) + 896, R(8));
    gm_set_u32(R(30) + 288, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAEB30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, TER_RO_4B14);
    R(3) = 1;
    STFS(R(30) + 800, 0);
    STFS(R(30) + 804, 0);
}

/* 0x80AAEB60: execute (vtable + 0x20) - (gm_en_enemies.c, teresa_execute_aeb60: daEnTeresa_c execute: counts +2496, +2530 and +2500 down, runs the state manager +916, the vfuncs of the model +1352 (+28) and the animation +1808 (+20), the matrices fn_3_10C450; type 0 resets the scale to a constant; the second collider's offset and size (+2424..+2436, copied to +356..+368) from the node point +2440 and the scale; fn_3_10D0C0; checkZoneBoundaries(0) when +2520 is set or outside Stop 0x80B1B8E8 and Recover 0x80B1B928; clears the collider +2260; returns 1) */
static void ter_execute(GM_CTX) {
    I2_FN(0x80AAEB60u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2496);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2496, R(0));
    }
    R(4) = gm_u16(R(3) + 2530);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 2530, R(0));
    }
    R(4) = gm_u32(R(3) + 2500);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2500, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAEBC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAEBD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1808);
    R(3) = R(31) + 1808;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAEBE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AAEBF0u, hle_fn_3_10C450);
    R(0) = gm_u32(R(31) + 2512);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, TER_RO_4AB4);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    }
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SCALE_X);
    LFS(3, TER_RO_4B20);
    R(3) = R(31);
    LFS(0, R(31) + AC_SCALE_Y);
    FS(4, F(3) * F(1));
    LFS(2, R(31) + 2440);
    FS(3, F(3) * F(0));
    LFS(0, R(31) + AC_POS_X);
    LFS(1, R(31) + 2444);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + AC_POS_Y);
    STFS(R(31) + 2432, 4);
    FS(0, F(1) - F(0));
    STFS(R(31) + 2436, 3);
    STFS(R(31) + 2424, 2);
    STFS(R(31) + 2428, 0);
    STFS(R(31) + 356, 2);
    STFS(R(31) + 360, 0);
    STFS(R(31) + 364, 4);
    STFS(R(31) + 368, 3);
    BL(0x80AAEC68u, hle_fn_3_10D0C0);
    R(0) = gm_u32(R(31) + 2520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80AAEC80u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAEC98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = TER_BSS_B8E8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAECB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AAECD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = TER_BSS_B928;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AAECECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80AAED08u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            }
        }
    }
    R(3) = R(31) + 2260;
    BL(0x80AAED10u, hle_clear__13ActivePhysicsFv);
    R(3) = 1;
}

/* 0x80AAED30: draw (vtable + 0x2C) - (gm_en_enemies.c, teresa_draw_aed30: daEnTeresa_c draw: the model +1416 vfunc +20, the model +1480 too when +2504 is set, and the model +1352 when the byte +911 is 0; returns 1) */
static void ter_draw(GM_CTX) {
    I2_FN(0x80AAED30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1416);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1416;
    { ctx->lr = 0x80AAED58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2504);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1480);
        R(3) = R(31) + 1480;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAED78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(31) + 911);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1352);
        R(3) = R(31) + 1352;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAED98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AAEDB0: doDelete (vtable + 0x14) - (gm_en_enemies.c, teresa_do_delete_aedb0: daEnTeresa_c doDelete: removes the collider +2260 from its list; returns 1) */
static void ter_doDelete(GM_CTX) {
    I2_FN(0x80AAEDB0u);
    R(3) = R(3) + 2260;
    BL(0x80AAEDC4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 1;
}

/* 0x80AAEDE0: (by use) referenced from 0x80AD4B0C (a callback); 1 call to the row's own */
static void ter_callback_EDE0(GM_CTX) {
    R(6) = gm_u32(R(4) + 4);
    R(7) = R(3);
    R(3) = gm_u32(R(3) + 4);
    R(5) = R(4);
    R(0) = gm_u8(R(6) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (!CR_BIT(ctx, 2)) return;
    R(4) = R(7);
    hle_fn_3_10C0B0(ctx, base); return;
}

/* 0x80AAEE04: (by use) no calls */
static void ter_fEE04(GM_CTX) {
}

/* 0x80AAEE10: Normal_VsPlHitCheck (vtable + 0xF8) - (gm_en_enemies.c, teresa_collide_actor_aee10: daEnTeresa_c slot +248, a collision with the actor of the collider r5 (its +4): unless that actor's vfunc +1008 answers, its vfunc +1012 with this and 0) */
static void ter_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80AAEE10u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAEE40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAEE64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AAEE80: (by use) no calls */
static void ter_fEE80(GM_CTX) {
    R(6) = gm_u32(R(4) + 4);
    R(3) = gm_u32(R(5) + 4);
    R(0) = gm_u16(R(6) + FB_PROF_NAME);
    R(3) = gm_u16(R(3) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0xB0u);
    if (!CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(3), 0xB0u);
    if (!CR_BIT(ctx, 2)) return;
    LFS(2, R(4) + 92);
    LFS(3, R(4) + 124);
    FU(1) = FU(2) & ~0x8000000000000000ull;
    FU(0) = FU(3) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80AD0000u;
        LFS(0, R(6) + AC_POS_X);
        LFS(1, TER_RO_4B28);
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(6) + AC_POS_X, 0);
        return;
    }
    R(3) = 0x80AD0000u;
    LFS(0, R(6) + AC_POS_Y);
    LFS(1, TER_RO_4B28);
    FS(1, F(1) * F(3));
    FS(0, F(0) + F(1));
    STFS(R(6) + AC_POS_Y, 0);
}

/* 0x80AAEF00: hitCallback_HipAttk (vtable + 0x118) */
static void ter_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80AAEF00u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAEF30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAEF5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80AAEF80: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void ter_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80AAEF80u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAEFB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAEFDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80AAF000: hitCallback_Star (vtable + 0x100) */
static void ter_hitCallback_Star(GM_CTX) {
    I2_FN(0x80AAF000u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    LFS(0, R(3) + 2472);
    LFS(1, R(3) + 2468);
    LFS(2, R(3) + 2464);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(2, R(3) + AC_SCALE_X);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    R(0) = gm_u32(R(3) + 2512);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, TER_RO_4B2C);
        STFS(sp + 24, 0);
        STFS(sp + 28, 0);
        STFS(sp + 32, 0);
    }
    R(3) = 0x80B10000u;
    R(5) = sp + 36;
    R(3) = TER_DATA_AC28;
    R(7) = sp + 24;
    R(4) = 0;
    R(6) = 0;
    BL(0x80AAF08Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(30, gm_u32(R(30) + 4));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAF0A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAF0BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (uint32_t)(int8_t)R(3);
    R(3) = R(30);
    R(5) = 0;
    BL(0x80AAF0CCu, hle_fn_80065B80);
    R(3) = R(30);
    BL(0x80AAF0D4u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(6) = 0x80430000u;
    R(7) = 0x80430000u;
    LFS(1, D_8042CC88);
    R(4) = 0x80430000u;
    R(5) = R(3);
    R(3) = gm_u32(D_8042A050);
    LFS(2, D_8042CC8C);
    R(4) = R(29);
    R(6) = R(31);
    BL(0x80AAF0FCu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = R(31);
        R(3) = gm_u32(D_80429FB0);
        BL(0x80AAF114u, hle_fn_800CEA20);
    }
    R(0) = gm_u32(R(29) + 2512);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(29) + 172;
        BL(0x80AAF134u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 485;
        R(6) = 0;
        BL(0x80AAF148u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(29) + 172;
        BL(0x80AAF160u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 486;
        R(6) = 0;
        BL(0x80AAF174u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = R(29);
    R(4) = 1;
    BL(0x80AAF180u, hle_Delete__13dStageActor_cFUc);
    R(3) = 1;
}

/* 0x80AAF1A0: hitCallback_Spin (vtable + 0x10C) */
static void ter_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80AAF1A0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAF1D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAF1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80AAF220: (gm_en_enemies.c, teresa_calc_matrices_af220: daEnTeresa_c: outside Stop 0x80B1B8E8 and Recover 0x80B1B928 advances the s16 +2524 by 1024; the matrix +124 from the position raised by a sine of +2524 and rotations Y, X, Z for the model +1416 (scale +220, calcWorld), whose nodes 3 and 0 give +2440.. and +2464..; the same matrix for the model +1480 when +2504 is set; the model +1352 placed unrotated at the point +2440 with z lowered by a constant (scaled by +228 for type 1)) */
static void ter_calcMatrices(GM_CTX) {
    I2_FN(0x80AAF220u);
    gptr sp = gm_frame_sp;
    NV_R(31, TER_RO_4A98);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 56, 2);
    STFS(sp + 60, 1);
    STFS(sp + 64, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 48, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 50, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(sp + 52, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAF280u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = TER_BSS_B8E8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAF298u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAF2BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = TER_BSS_B928;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAF2D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = (uint32_t)gm_s16(R(30) + 2524);
            R(0) = R(3) + 1024;
            gm_set_u16(R(30) + 2524, R(0));
        }
    }
    R(0) = (uint32_t)gm_s16(R(30) + 2524);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, TER_RO_4B30);
    FS(1, F(0) * F(1));
    BL(0x80AAF30Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, TER_RO_4B34);
    R(3) = sp + 56;
    LFS(0, sp + 60);
    R(4) = sp + 48;
    FS(1, F(2) * F(1));
    R(5) = 1;
    FS(0, F(0) + F(1));
    STFS(sp + 60, 0);
    BL(0x80AAF330u, hle_fn_80064AF0);
    LFS(3, sp + 64);
    R(3) = R(30) + 124;
    LFS(2, sp + 60);
    LFS(1, sp + 56);
    BL(0x80AAF344u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 50);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 44, R(0));
    R(4) = sp + 44;
    BL(0x80AAF358u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 48);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 40, R(0));
    R(4) = sp + 40;
    BL(0x80AAF36Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 52);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 36, R(0));
    R(4) = sp + 36;
    BL(0x80AAF380u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 124;
    BL(0x80AAF38Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 220;
    BL(0x80AAF398u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1416;
    R(4) = 0;
    BL(0x80AAF3A4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1416;
    BL(0x80AAF3ACu, hle_fn_80168400);
    R(3) = R(30) + 1416;
    R(5) = sp + 72;
    R(4) = 3;
    BL(0x80AAF3BCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 116);
    R(3) = R(30) + 1416;
    LFS(1, sp + 100);
    R(5) = sp + 72;
    LFS(0, sp + 84);
    R(4) = 0;
    STFS(R(30) + 2440, 0);
    STFS(R(30) + 2444, 1);
    STFS(R(30) + 2448, 2);
    BL(0x80AAF3E4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(0) = gm_u32(R(30) + 2504);
    LFS(2, sp + 116);
    LFS(1, sp + 100);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, sp + 84);
    STFS(R(30) + 2464, 0);
    STFS(R(30) + 2468, 1);
    STFS(R(30) + 2472, 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, sp + 64);
        R(3) = R(30) + 124;
        LFS(2, sp + 60);
        LFS(1, sp + 56);
        BL(0x80AAF41Cu, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(sp + 50);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 32, R(0));
        R(4) = sp + 32;
        BL(0x80AAF430u, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 48);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 28, R(0));
        R(4) = sp + 28;
        BL(0x80AAF444u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(sp + 52);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 24, R(0));
        R(4) = sp + 24;
        BL(0x80AAF458u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(30) + 1480;
        R(4) = R(30) + 124;
        BL(0x80AAF464u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 1480;
        R(4) = R(30) + 220;
        BL(0x80AAF470u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 1480;
        R(4) = 0;
        BL(0x80AAF47Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    }
    LFS(0, R(30) + 2440);
    STFS(sp + 56, 0);
    LFS(0, R(30) + 2444);
    STFS(sp + 60, 0);
    LFS(2, R(30) + 2448);
    STFS(sp + 64, 2);
    R(0) = gm_u32(R(30) + 2512);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(1, TER_RO_4B38);
        LFS(0, R(30) + AC_SCALE_Z);
        FS(0, F(1) * F(0));
        FS(0, F(2) - F(0));
        STFS(sp + 64, 0);
    } else {
        LFS(0, TER_RO_4B38);
        FS(0, F(2) - F(0));
        STFS(sp + 64, 0);
    }
    R(0) = 0;
    gm_set_u16(sp + 48, R(0));
    R(3) = sp + 56;
    R(4) = sp + 48;
    gm_set_u16(sp + 50, R(0));
    R(5) = 1;
    gm_set_u16(sp + 52, R(0));
    BL(0x80AAF4E4u, hle_fn_80064AF0);
    LFS(3, sp + 64);
    R(3) = R(30) + 124;
    LFS(2, sp + 60);
    LFS(1, sp + 56);
    BL(0x80AAF4F8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 50);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80AAF50Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 48);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AAF520u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 52);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AAF534u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 124;
    BL(0x80AAF540u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 220;
    BL(0x80AAF54Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1352;
    R(4) = 0;
    BL(0x80AAF558u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AAF570: (gm_en_enemies.c, teresa_turn_done_af570: daEnTeresa_c: when the u16 +2528 is set and fn_80097B30(this, 0x80AD4AC0, 0x80AD4AC4) answers, clears +2528 and returns 1; else 0) */
static void ter_turnDone(GM_CTX) {
    I2_FN(0x80AAF570u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 2528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        R(4) = TER_RO_4AC0;
        R(5) = TER_RO_4AC4;
        BL(0x80AAF5A4u, hle_fn_80097B30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u16(R(31) + 2528, R(0));
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80AAF5E0: (gm_en_enemies.c, teresa_model_setup_af5e0: daEnTeresa_c model setup: frame heap on +1320, "g3d/teresa.brres" as +1348; the model "teresaA" +1416 with the chr anim "wait" +1600, texture pattern +1716 and visibility anim +1852 "shay_teresaA"; the model "teresaB" +1480 with the chr anim +1656, texture pattern +1760 and visibility anim +1908 "shay_teresaB"; the model "fog" +1352 with its chr anim +1544 and texture SRT anim +1808; all at one rate; the heap adjusted) */
static void ter_modelSetup(GM_CTX) {
    I2_FN(0x80AAF5E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(28, 0x80B10000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(27, R(3));
    NV_R(28, TER_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1320;
    BL(0x80AAF61Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = TER_DATA_AC3C;
    R(3) = gm_u32(D_8042A038);
    R(4) = TER_DATA_AC50;
    R(3) = R(3) + 4;
    BL(0x80AAF634u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1348, R(3));
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC58;
    BL(0x80AAF644u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 80, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1416;
    R(4) = sp + 80;
    R(5) = R(27) + 1320;
    R(6) = 99;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AAF668u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1416;
    BL(0x80AAF670u, hle_sub_80064BD0);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC60;
    BL(0x80AAF67Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 72, R(3));
    NV_R(29, R(3));
    R(3) = R(27) + 1600;
    R(4) = sp + 76;
    gm_set_u32(sp + 76, R(31));
    R(5) = sp + 72;
    R(6) = R(27) + 1320;
    R(7) = 0;
    BL(0x80AAF6A0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 112, R(29));
    R(3) = R(27) + 1600;
    R(4) = R(27) + 1416;
    R(5) = sp + 112;
    R(6) = 0;
    BL(0x80AAF6B8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(29, 0x80AD0000u);
    R(3) = R(27) + 1416;
    LFS(1, TER_RO_4B3C);
    R(4) = R(27) + 1600;
    BL(0x80AAF6CCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1600;
    BL(0x80AAF6D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC68;
    BL(0x80AAF6E4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 64, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1716;
    R(4) = sp + 68;
    gm_set_u32(sp + 68, R(31));
    R(5) = sp + 64;
    R(6) = R(27) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80AAF70Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 108, R(30));
    R(3) = R(27) + 1716;
    R(4) = R(27) + 1416;
    R(5) = sp + 108;
    R(6) = 0;
    R(7) = 1;
    BL(0x80AAF728u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1416);
    R(3) = R(27) + 1416;
    R(4) = R(27) + 1716;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAF740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1716;
    R(4) = 0;
    BL(0x80AAF750u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 1716;
    R(4) = 0;
    BL(0x80AAF75Cu, fn_80166D10);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC68;
    BL(0x80AAF768u, hle_GetResAnmVis);
    gm_set_u32(sp + 56, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1852;
    R(4) = sp + 60;
    gm_set_u32(sp + 60, R(31));
    R(5) = sp + 56;
    R(6) = R(27) + 1320;
    R(7) = 0;
    BL(0x80AAF78Cu, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi_80167C40);
    gm_set_u32(sp + 104, R(30));
    R(3) = R(27) + 1852;
    R(4) = R(27) + 1416;
    R(5) = sp + 104;
    R(6) = 1;
    BL(0x80AAF7A4u, bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb_80167D60);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1416;
    R(4) = R(27) + 1852;
    BL(0x80AAF7B4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1852;
    BL(0x80AAF7C0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC78;
    BL(0x80AAF7CCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 52, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1480;
    R(4) = sp + 52;
    R(5) = R(27) + 1320;
    R(6) = 99;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AAF7F0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1480;
    BL(0x80AAF7F8u, hle_sub_80064BD0);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC80;
    BL(0x80AAF804u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1656;
    R(4) = sp + 48;
    gm_set_u32(sp + 48, R(31));
    R(5) = sp + 44;
    R(6) = R(27) + 1320;
    R(7) = 0;
    BL(0x80AAF828u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 100, R(30));
    R(3) = R(27) + 1656;
    R(4) = R(27) + 1480;
    R(5) = sp + 100;
    R(6) = 1;
    BL(0x80AAF840u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1480;
    R(4) = R(27) + 1656;
    BL(0x80AAF850u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1656;
    BL(0x80AAF85Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC80;
    BL(0x80AAF868u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1760;
    R(4) = sp + 40;
    gm_set_u32(sp + 40, R(31));
    R(5) = sp + 36;
    R(6) = R(27) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80AAF890u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 96, R(30));
    R(3) = R(27) + 1760;
    R(4) = R(27) + 1480;
    R(5) = sp + 96;
    R(6) = 0;
    R(7) = 1;
    BL(0x80AAF8ACu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1480);
    R(3) = R(27) + 1480;
    R(4) = R(27) + 1760;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAF8C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1760;
    R(4) = 0;
    BL(0x80AAF8D4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC80;
    BL(0x80AAF8E0u, hle_GetResAnmVis);
    gm_set_u32(sp + 28, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1908;
    R(4) = sp + 32;
    gm_set_u32(sp + 32, R(31));
    R(5) = sp + 28;
    R(6) = R(27) + 1320;
    R(7) = 0;
    BL(0x80AAF904u, setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi_80167C40);
    gm_set_u32(sp + 92, R(30));
    R(3) = R(27) + 1908;
    R(4) = R(27) + 1480;
    R(5) = sp + 92;
    R(6) = 1;
    BL(0x80AAF91Cu, bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb_80167D60);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1480;
    R(4) = R(27) + 1908;
    BL(0x80AAF92Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1908;
    BL(0x80AAF938u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC90;
    BL(0x80AAF944u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1352;
    R(4) = sp + 24;
    R(5) = R(27) + 1320;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AAF968u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1352;
    BL(0x80AAF970u, hle_sub_80064BD0);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC90;
    BL(0x80AAF97Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1544;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(27) + 1320;
    R(7) = 0;
    BL(0x80AAF9A0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 88, R(31));
    R(3) = R(27) + 1544;
    R(4) = R(27) + 1352;
    R(5) = sp + 88;
    R(6) = 0;
    BL(0x80AAF9B8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1352;
    R(4) = R(27) + 1544;
    BL(0x80AAF9C8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1544;
    BL(0x80AAF9D4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1348;
    R(4) = TER_DATA_AC90;
    BL(0x80AAF9E0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1808;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(27) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80AAFA08u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 84, R(31));
    R(3) = R(27) + 1808;
    R(4) = R(27) + 1352;
    R(5) = sp + 84;
    R(6) = 0;
    R(7) = 0;
    BL(0x80AAFA24u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1352;
    R(4) = R(27) + 1808;
    BL(0x80AAFA34u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(27) + 1320;
    BL(0x80AAFA3Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 144;
}

/* 0x80AAFA60: (gm_en_enemies.c, teresa_set_anim_afa60: daEnTeresa_c: the chr anim named 0x80B0ACB0[r4] bound to the model +1416 through +1600 with the mode 0x80AD4B40[r4], at the frame 0; for r4 = 1 also the texture pattern of that name on +1716, otherwise fn_80166D10 on it; the visibility anim +1852 to frame 0; +2484 = r4) */
static void ter_setAnim(GM_CTX) {
    I2_FN(0x80AAFA60u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B10000u);
    NV_R(30, 0x80AD0000u);
    NV_R(29, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(26, R(3));
    NV_R(31, TER_DATA_ACB0);
    NV_R(27, R(4));
    R(4) = gm_u32(R(31) + R(29));
    NV_R(30, TER_RO_4A98);
    R(3) = R(3) + 1348;
    BL(0x80AAFA9Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = TER_RO_4B40;
    gm_set_u32(sp + 12, R(3));
    NV_R(28, gm_u32(R(4) + R(29)));
    R(3) = R(26) + 1600;
    R(4) = R(26) + 1416;
    R(5) = sp + 12;
    R(6) = R(28);
    BL(0x80AAFABCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, TER_RO_4B3C);
    R(3) = R(26) + 1416;
    R(4) = R(26) + 1600;
    BL(0x80AAFACCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TER_RO_4B14);
    R(3) = R(26) + 1600;
    BL(0x80AAFAD8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 1);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + R(29));
        R(3) = R(26) + 1348;
        BL(0x80AAFAECu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(7) = R(28);
        R(3) = R(26) + 1716;
        R(4) = R(26) + 1416;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80AAFB08u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(26) + 1416);
        R(3) = R(26) + 1416;
        R(4) = R(26) + 1716;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAFB20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, TER_RO_4B3C);
        R(3) = R(26) + 1716;
        R(4) = 0;
        BL(0x80AAFB30u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, TER_RO_4B14);
        R(3) = R(26) + 1716;
        R(4) = 0;
        BL(0x80AAFB40u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, TER_RO_4B14);
        R(3) = R(26) + 1852;
        BL(0x80AAFB4Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    } else {
        LFS(1, TER_RO_4B14);
        R(3) = R(26) + 1852;
        BL(0x80AAFB5Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(3) = R(26) + 1716;
        R(4) = 0;
        BL(0x80AAFB68u, fn_80166D10);
    }
    gm_set_u32(R(26) + 2484, R(27));
    R(11) = sp + 48;
}

/* 0x80AAFB90: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; 1 virtual / pointer call */
static void ter_fFB90(GM_CTX) {
    I2_FN(0x80AAFB90u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80B10000u);
    NV_R(27, R(3));
    NV_R(29, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(28, R(4));
    NV_R(30, TER_DATA_ACE0);
    R(3) = R(3) + 1348;
    R(4) = gm_u32(R(30) + R(29));
    BL(0x80AAFBC4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(27) + 1656;
    R(4) = R(27) + 1480;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80AAFBDCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(27) + 1480;
    LFS(1, TER_RO_4B3C);
    R(4) = R(27) + 1656;
    BL(0x80AAFBF0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1656;
    BL(0x80AAFBFCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(30) + R(29));
    R(3) = R(27) + 1348;
    BL(0x80AAFC08u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1760;
    R(4) = R(27) + 1480;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 1;
    BL(0x80AAFC24u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1480);
    R(3) = R(27) + 1480;
    R(4) = R(27) + 1760;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAFC3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, TER_RO_4B3C);
    R(3) = R(27) + 1760;
    R(4) = 0;
    BL(0x80AAFC4Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(27) + 1696);
        R(3) = R(27) + 1656;
        BL(0x80AAFC60u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(27) + 1696);
        R(3) = R(27) + 1760;
        R(4) = 0;
        BL(0x80AAFC70u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        NV_R(31, 0x80AD0000u);
        R(3) = R(27) + 1656;
        LFS(1, TER_RO_4B14);
        BL(0x80AAFC84u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, TER_RO_4B14);
        R(3) = R(27) + 1760;
        R(4) = 0;
        BL(0x80AAFC94u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    gm_set_u32(R(27) + 2488, R(28));
    R(11) = sp + 48;
}

/* 0x80AAFCB0: (by use) 6 virtual / pointer calls - (gm_en_enemies.c, teresa_play_anims_afcb0: daEnTeresa_c: the update vfuncs of the model +1416 (+28), its texture pattern +1716 and visibility anim +1852 (+20), then of the model +1480, +1760 and +1908) */
static void ter_playAnims(GM_CTX) {
    I2_FN(0x80AAFCB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1416);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1416;
    { ctx->lr = 0x80AAFCD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1716);
    R(3) = R(31) + 1716;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAFCECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1852);
    R(3) = R(31) + 1852;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAFD00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1480);
    R(3) = R(31) + 1480;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAFD14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1760);
    R(3) = R(31) + 1760;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAFD28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1908);
    R(3) = R(31) + 1908;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AAFD3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AAFD50: (gm_en_enemies.c, teresa_anm_mode1_afd50: daEnTeresa_c: the play mode bytes +1652, +1708, +1904, +1960 and the entry byte 34 of the texture patterns +1716 and +1760 all set to 1) */
static void ter_anmMode1(GM_CTX) {
    I2_FN(0x80AAFD50u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, 1);
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1652, R(31));
    R(3) = R(3) + 1716;
    BL(0x80AAFD80u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    gm_set_u8(R(30) + 1904, R(31));
    R(3) = R(30) + 1760;
    R(4) = 1;
    R(5) = 0;
    gm_set_u8(R(30) + 1708, R(31));
    BL(0x80AAFD98u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    gm_set_u8(R(30) + 1960, R(31));
}

/* 0x80AAFDC0: (gm_en_enemies.c, teresa_anm_mode3_afdc0: daEnTeresa_c: the same bytes +1652, +1708, +1904, +1960 and texture-pattern entry bytes of +1716 and +1760 set to 3) */
static void ter_anmMode3(GM_CTX) {
    I2_FN(0x80AAFDC0u);
    R(4) = 3;
    R(5) = 0;
    NV_R(31, 3);
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1652, R(31));
    R(3) = R(3) + 1716;
    BL(0x80AAFDF0u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    gm_set_u8(R(30) + 1904, R(31));
    R(3) = R(30) + 1760;
    R(4) = 3;
    R(5) = 0;
    gm_set_u8(R(30) + 1708, R(31));
    BL(0x80AAFE08u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    gm_set_u8(R(30) + 1960, R(31));
}

/* 0x80AAFE30: (gm_en_enemies.c, teresa_anims_done_afe30: daEnTeresa_c: 1 when both chr anims +1600 and +1656 have ended, else 0) */
static void ter_animsDone(GM_CTX) {
    I2_FN(0x80AAFE30u);
    NV_R(31, R(3));
    R(3) = R(3) + 1600;
    BL(0x80AAFE4Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1656;
        BL(0x80AAFE5Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80AAFE90: (by use) 1 virtual / pointer call - (gm_en_enemies.c, teresa_effect_afe90: daEnTeresa_c: when +2480 is 0, plays the level effect +1964 (vfunc +160) "Wm_en_spindamage" at the point +2464 raised by a constant) */
static void ter_effect(GM_CTX) {
    I2_FN(0x80AAFE90u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 2480);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = 0x80AD0000u;
            R(4) = 0x80B10000u;
            LFS(0, TER_RO_4B38);
            R(4) = TER_DATA_ACE8;
            LFS(2, R(3) + 2468);
            R(6) = sp + 8;
            LFS(1, R(3) + 2472);
            R(5) = 0;
            LFS(3, R(3) + 2464);
            FS(0, F(2) + F(0));
            STFS(sp + 8, 3);
            R(7) = 0;
            R(8) = 0;
            STFS(sp + 16, 1);
            STFS(sp + 12, 0);
            { uint32_t ea_ = R(3) + 1964; R(12) = gm_u32(ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AAFEFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80AAFF10: killedByLevelClear (vtable + 0xB0) (dEn_c's slot: killedByLevelClear) */
static void ter_killedByLevelClear(GM_CTX) {
    I2_FN(0x80AAFF10u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(0) = gm_u32(R(3) + 2512);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80AAFF30u, killedByLevelClear__13dStageActor_cFv_80065660);
    } else {
        R(4) = 0x80AD0000u;
        R(3) = 0x80B10000u;
        LFS(0, TER_RO_4B28);
        R(3) = TER_DATA_ACFC;
        STFS(sp + 8, 0);
        R(5) = R(5) + 2440;
        R(7) = sp + 8;
        R(4) = 0;
        STFS(sp + 12, 0);
        R(6) = 0;
        STFS(sp + 16, 0);
        BL(0x80AAFF64u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80AAFF80: (by use) 1 call to the row's own - (gm_en_enemies.c, teresa_target_offset_aff80: daEnTeresa_c: with the player from fn_3_10D290 writes into r4 its x and its centre y (plus 0x80AD4B48[+2534] for type 0, less a constant for type 1) and returns in f1 that x minus this x; 0.0 without a player) */
static void ter_targetOffset(GM_CTX) {
    I2_FN(0x80AAFF80u);
    gptr sp = gm_frame_sp;
    int skip_80AB001C = 0;
    int skip_80AB002C = 0;
    NV_R(31, TER_RO_4A98);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80AAFFACu, hle_fn_3_10D290);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + AC_POS_Z);
        LFS(1, R(3) + AC_POS_Y);
        LFS(3, R(3) + 216);
        LFS(4, R(3) + 212);
        LFS(5, R(3) + 208);
        LFS(2, R(3) + AC_POS_X);
        STFS(R(30) + 0, 2);
        R(0) = gm_u32(R(29) + 2512);
        STFS(sp + 20, 2);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        STFS(sp + 8, 5);
        STFS(sp + 12, 4);
        STFS(sp + 16, 3);
        if (!CR_BIT(ctx, 2)) skip_80AB001C = 1;
        if (!skip_80AB001C) {
            R(0) = gm_u8(R(29) + 2534);
            FS(1, F(1) + F(4));
            R(3) = TER_RO_4B48;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            FS(0, F(1) + F(0));
            STFS(R(30) + 4, 0);
            skip_80AB002C = 1;
        }
    }
    if (!skip_80AB001C && !skip_80AB002C) {
        LFS(1, TER_RO_4B14);
        return;
    }
    if (!skip_80AB002C) {
        FS(1, F(1) + F(4));
        LFS(0, TER_RO_4B18);
        FS(0, F(1) - F(0));
        STFS(R(30) + 4, 0);
    }
    LFS(1, R(30) + 0);
    LFS(0, R(29) + AC_POS_X);
    FS(1, F(1) - F(0));
}

/* 0x80AB0060: (by use) calls getPlayer, CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void ter_f0060(GM_CTX) {
    I2_FN(0x80AB0060u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(30, TER_RO_4B68);
    NV_R(27, R(3));
    LFS(31, TER_RO_4B14);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x80AB00B0u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(28) & 0xFFu;
            R(4) = gm_u8(D_80429CA8);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(3) + AC_POS_X);
                R(0) = 0;
                LFS(0, R(3) + 208);
                R(5) = gm_u8(R(27) + 840);
                FS(1, F(1) + F(0));
                LFS(0, R(27) + AC_POS_X);
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                R(4) = gm_u8(R(3) + 840);
                FS(0, F(0) - F(1));
                if (!CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(0), F(31));
                    if (CR_BIT(ctx, 1)) {
                        R(0) = 1;
                    }
                } else {
                    cr_fcmp(ctx, 0, F(0), F(31));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = 1;
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 2512);
                    R(6) = 1;
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = R(4) ^R(5);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(6) = 0;
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                    if (!CR_BIT(ctx, 2)) {
                        FU(0) = FU(0) & ~0x8000000000000000ull;
                        F(0) = frsp(F(0));
                        cr_fcmp(ctx, 0, F(30), F(0));
                        if (CR_BIT(ctx, 1)) {
                            FU(30) = FU(0);
                            NV_R(29, R(3));
                        }
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = sp + 8;
        BL(0x80AB0178u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
        NV_R(29, R(3));
    }
    R(3) = R(29);
    R(11) = sp + 48;
}

/* 0x80AB01B0: (by use) calls getPlayer, testFlag */
static void ter_f01B0(GM_CTX) {
    I2_FN(0x80AB01B0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 2512);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        NV_R(28, 0);
        LFS(31, TER_RO_4B14);
        NV_R(30, 0x80430000u);
        NV_R(29, 1);
        for (;;) {
            R(3) = R(28);
            BL(0x80AB01F8u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(27, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(28) & 0xFFu;
                R(4) = gm_u8(D_80429CA8);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
                R(0) = R(4) &R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, R(3) + AC_POS_X);
                    NV_R(25, 0);
                    LFS(0, R(3) + 208);
                    R(0) = gm_u8(R(31) + 840);
                    FS(1, F(1) + F(0));
                    LFS(0, R(31) + AC_POS_X);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    NV_R(26, gm_u8(R(3) + 840));
                    FS(0, F(0) - F(1));
                    if (!CR_BIT(ctx, 2)) {
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 1)) {
                            NV_R(25, 1);
                        }
                    } else {
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 0)) {
                            NV_R(25, 1);
                        }
                    }
                    R(3) = R(27);
                    R(4) = 53;
                    BL(0x80AB0268u, hle_testFlag__10daPlBase_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(26, R(26) ^ 0x1u);
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(27);
                        R(4) = 51;
                        BL(0x80AB0288u, hle_testFlag__10daPlBase_cFi);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u8(R(31) + 840);
                            R(0) = R(26) & 0xFFu;
                            R(0) = R(3) ^R(0);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 0;
                                R(11) = sp + 48;
                                return;
                            }
                        }
                    }
                }
            }
            NV_R(28, R(28) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    } else {
        R(3) = 0x80AD0000u;
        NV_R(25, 1);
        LFS(31, TER_RO_4B14);
        NV_R(26, 0);
        NV_R(27, 0);
        NV_R(29, 0x80430000u);
        NV_R(30, 1);
        for (;;) {
            R(3) = R(27);
            BL(0x80AB02DCu, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(27) & 0xFFu;
                R(4) = gm_u8(D_80429CA8);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                R(0) = R(4) &R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, R(3) + AC_POS_X);
                    R(4) = 0;
                    LFS(0, R(3) + 208);
                    R(0) = gm_u8(R(31) + 840);
                    FS(1, F(1) + F(0));
                    LFS(0, R(31) + AC_POS_X);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    NV_R(28, gm_u8(R(3) + 840));
                    FS(0, F(0) - F(1));
                    if (!CR_BIT(ctx, 2)) {
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 1)) {
                            R(4) = 1;
                        }
                    } else {
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 0)) {
                            R(4) = 1;
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 53;
                        NV_R(26, R(26) + 1);
                        BL(0x80AB0350u, hle_testFlag__10daPlBase_cFi);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(28, R(28) ^ 0x1u);
                        }
                        R(3) = gm_u8(R(31) + 840);
                        R(0) = R(28) & 0xFFu;
                        R(0) = R(3) ^R(0);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            NV_R(25, 0);
                        }
                    }
                }
            }
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(0) = R(26) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(11) = sp + 48;
                return;
            }
        }
    }
    R(3) = 1;
    R(11) = sp + 48;
}

/* 0x80AB03C0: (gm_en_enemies.c, teresa_chase_b03c0: daEnTeresa_c chase step: dx from fn_3_10D1B0; returns 1 when fn_3_10D3E0 answers 0, and 0 at once while +2530 counts; otherwise turns (+2528 = 1, direction flipped) when the player is on the other side, and unless +1280 or a turn is pending accelerates speed.x +232 and speed.y +236 toward limits from the tables 0x80AD4B70.. indexed by +2516 and the side (speed.y 0 when nearly level), then tilts rot.x +256 toward the slope (fn_801611C0, clamped to 3640, SmoothRotation step 256); returns 0) */
static void ter_chase(GM_CTX) {
    I2_FN(0x80AB03C0u);
    gptr sp = gm_frame_sp;
    int skip_80AB04DC = 0;
    int skip_80AB04E0 = 0;
    int skip_80AB05B8 = 0;
    int skip_80AB05BC = 0;
    int skip_80AB05D8 = 0;
    R(4) = sp + 16;
    NV_R(31, TER_RO_4A98);
    NV_R(30, 0);
    NV_R(29, R(3));
    BL(0x80AB03F8u, hle_fn_3_10D1B0);
    FU(31) = FU(1);
    R(3) = R(29);
    BL(0x80AB0404u, hle_fn_3_10D3E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 2530);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        LFS(0, TER_RO_4B14);
        cr_fcmp(ctx, 0, F(31), F(0));
        R(0) = ctx->cr;
        R(3) = gm_u8(R(29) + 840);
        R(4) = rotl32(R(0), 1) & 0x1u;
        cr_cmp_u(ctx, 0, R(3), R(4));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(29) + 2528);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) ^ 0x1u;
                R(3) = 1;
                gm_set_u16(R(29) + 2528, R(3));
                gm_set_u8(R(29) + 840, R(0));
            }
        }
        R(0) = gm_u16(R(29) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(29) + 2528);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 2516);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                R(5) = 0;
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(0) = R(0) + R(4);
                R(0) = R(0) & 0xFFu;
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(0), 2) & 0x3FCu;
                    R(3) = TER_RO_4B70;
                    LFS(1, R(29) + AC_SPEED_X);
                    LFS(0, R(3) + R(0));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) skip_80AB04DC = 1;
                    if (!skip_80AB04DC) {
                        R(5) = 1;
                        skip_80AB04E0 = 1;
                    }
                }
                if (!skip_80AB04DC && !skip_80AB04E0) {
                    R(0) = rotl32(R(0), 2) & 0x3FCu;
                    R(3) = TER_RO_4B70;
                    LFS(1, R(29) + AC_SPEED_X);
                    LFS(0, R(3) + R(0));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (!CR_BIT(ctx, 2)) {
                        STFS(R(29) + AC_SPEED_X, 0);
                        skip_80AB04E0 = 1;
                    }
                    if (!skip_80AB04E0) {
                        R(5) = 1;
                        skip_80AB04E0 = 1;
                    }
                }
                if (!skip_80AB04E0) {
                    STFS(R(29) + AC_SPEED_X, 0);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = TER_RO_4B90;
                    LFS(1, R(29) + AC_SPEED_X);
                    LFS(0, R(3) + R(0));
                    FS(0, F(1) + F(0));
                    STFS(R(29) + AC_SPEED_X, 0);
                }
            }
        }
        LFS(2, TER_RO_4B18);
        LFS(0, R(29) + AC_POS_Y);
        LFS(1, sp + 20);
        FS(2, F(2) + F(0));
        LFS(0, TER_RO_4BB0);
        FS(2, F(1) - F(2));
        FU(1) = FU(2) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u16(R(29) + 1280);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) skip_80AB05D8 = 1;
            if (!skip_80AB05D8) {
                R(0) = gm_u16(R(29) + 2528);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) skip_80AB05D8 = 1;
                if (!skip_80AB05D8) {
                    LFS(0, TER_RO_4B14);
                    cr_fcmp(ctx, 0, F(2), F(0));
                    R(3) = ctx->cr;
                    R(0) = gm_u32(R(29) + 2516);
                    R(3) = rotl32(R(3), 1) & 0x1u;
                    CR0(ctx, R(3));
                    R(4) = 0;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(0) = R(0) + R(3);
                    R(0) = R(0) & 0xFFu;
                    if (CR_BIT(ctx, 2)) {
                        R(0) = rotl32(R(0), 2) & 0x3FCu;
                        R(3) = TER_RO_4B80;
                        LFS(1, R(29) + AC_SPEED_Y);
                        LFS(0, R(3) + R(0));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) skip_80AB05B8 = 1;
                        if (!skip_80AB05B8) {
                            R(4) = 1;
                            skip_80AB05BC = 1;
                        }
                    }
                    if (!skip_80AB05B8 && !skip_80AB05BC) {
                        R(0) = rotl32(R(0), 2) & 0x3FCu;
                        R(3) = TER_RO_4B80;
                        LFS(1, R(29) + AC_SPEED_Y);
                        LFS(0, R(3) + R(0));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 1)) {
                            STFS(R(29) + AC_SPEED_Y, 0);
                            skip_80AB05BC = 1;
                        }
                        if (!skip_80AB05BC) {
                            R(4) = 1;
                            skip_80AB05BC = 1;
                        }
                    }
                }
            }
        }
        if (!skip_80AB05B8 && !skip_80AB05BC && !skip_80AB05D8) {
            LFS(0, TER_RO_4B14);
            STFS(R(29) + AC_SPEED_Y, 0);
            skip_80AB05D8 = 1;
        }
        if (!skip_80AB05BC && !skip_80AB05D8) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
        if (!skip_80AB05D8) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = TER_RO_4BA0;
                LFS(1, R(29) + AC_SPEED_Y);
                LFS(0, R(3) + R(0));
                FS(0, F(1) + F(0));
                STFS(R(29) + AC_SPEED_Y, 0);
            }
        }
        R(0) = gm_u8(R(29) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            FU(2) = FU(2) ^ 0x8000000000000000ull;
            BL(0x80AB05F0u, hle_fn_801611C0);
            R(0) = R(3) + 16384;
            R(4) = (uint32_t)(int16_t)R(0);
        } else {
            FU(1) = FU(31);
            BL(0x80AB0604u, hle_fn_801611C0);
            R(0) = R(3) - 16384;
            R(4) = (uint32_t)(int16_t)R(0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), -3640);
        if (!CR_BIT(ctx, 1)) {
            R(4) = -3640;
        }
        R(0) = (uint32_t)(int16_t)R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3640);
        if (!CR_BIT(ctx, 0)) {
            R(4) = 3640;
        }
        R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_X);
        R(3) = sp + 8;
        gm_set_u16(sp + 8, R(0));
        R(4) = (uint32_t)(int16_t)R(4);
        R(5) = 256;
        BL(0x80AB0640u, hle_SmoothRotation__FPsss);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
        gm_set_u16(R(29) + AC_ANGLE_X, R(0));
    } else {
        NV_R(30, 1);
    }
    R(3) = R(30);
}

/* 0x80AB0680: (gm_en_enemies.c, teresa_move_update_b0680: daEnTeresa_c: with a player (fn_3_10D290) at a different x, runs the chase fn_3_10D5F0 and while it goes on plays the effect "Wm_en_teresatail" at +2440, moves by the speeds and plays sound 483 (SndObjctCmnEmy::startSound) when +2530 is 1; when the chase stops (or x is equal) speeds are zeroed, +1280 = 4, +2530 = 16 and the state becomes Stop 0x80B1B8E8; then the turn check fn_3_10C7A0) */
static void ter_moveUpdate(GM_CTX) {
    I2_FN(0x80AB0680u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    BL(0x80AB06A4u, hle_fn_3_10D290);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(3) + AC_POS_X);
        R(4) = 0x80AD0000u;
        LFS(0, R(29) + AC_POS_X);
        LFS(1, R(3) + AC_POS_Z);
        FS(4, F(3) - F(0));
        LFS(0, TER_RO_4B14);
        LFS(2, R(3) + AC_POS_Y);
        STFS(sp + 16, 3);
        cr_fcmp(ctx, 0, F(4), F(0));
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80AB06E4u, hle_fn_3_10D5F0);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, 1);
            } else {
                R(12) = gm_u32(R(29) + 1964);
                R(4) = 0x80B10000u;
                R(3) = R(29) + 1964;
                R(6) = R(29) + 2440;
                R(12) = gm_u32(R(12) + 160);
                R(4) = TER_DATA_AD10;
                R(5) = 0;
                R(7) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80AB0718u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(29);
                BL(0x80AB0720u, hle_UpdateObjectPosBasedOnSpeedValues_real);
                R(0) = gm_u16(R(29) + 2530);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(4) = 0x80430000u;
                    R(3) = sp + 8;
                    NV_R(31, gm_u32(D_80429D5C));
                    R(4) = R(29) + 172;
                    BL(0x80AB0740u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(31);
                    R(5) = sp + 8;
                    R(4) = 483;
                    R(6) = 0;
                    BL(0x80AB0754u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                }
            }
        } else {
            NV_R(30, 1);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            R(5) = 4;
            LFS(0, TER_RO_4B14);
            R(0) = 16;
            STFS(R(29) + AC_SPEED_X, 0);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            STFS(R(29) + AC_SPEED_Y, 0);
            R(4) = TER_BSS_B8E8;
            gm_set_u16(R(29) + 1280, R(5));
            gm_set_u16(R(29) + 2530, R(0));
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB07A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29);
        BL(0x80AB07B0u, hle_fn_3_10C7A0);
    }
}

/* 0x80AB07D0: initializeState_Move (daEnTeresa_c::StateID_Move) - (gm_en_enemies.c, teresa_state_move_init_b07d0: daEnTeresa_c StateID_Move initialise: +2528 cleared; the animation 0 (fn_3_10CC90) unless the byte +2535 is set; +2535 cleared) */
static void ter_initializeState_Move(GM_CTX) {
    I2_FN(0x80AB07D0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2535);
    gm_set_u16(R(3) + 2528, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80AB0800u, hle_fn_3_10CC90);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 2535, R(0));
}

/* 0x80AB0820: finalizeState_Move (daEnTeresa_c::StateID_Move) - (gm_en_enemies.c, teresa_state_move_final_b0820: daEnTeresa_c StateID_Move finalise: empty) */
static void ter_finalizeState_Move(GM_CTX) {
}

/* 0x80AB0830: executeState_Move (daEnTeresa_c::StateID_Move) - (gm_en_enemies.c, teresa_state_move_exec_b0830: daEnTeresa_c StateID_Move execute: fn_3_10D8B0, then the model +1416 vfunc +28) */
static void ter_executeState_Move(GM_CTX) {
    I2_FN(0x80AB0830u);
    NV_R(31, R(3));
    BL(0x80AB0848u, hle_fn_3_10D8B0);
    R(12) = gm_u32(R(31) + 1416);
    R(3) = R(31) + 1416;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB085Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AB0870: initializeState_Stop (daEnTeresa_c::StateID_Stop) - (gm_en_enemies.c, teresa_state_stop_init_b0870: daEnTeresa_c StateID_Stop initialise: unless the byte +2535 is set, the animation 1 (fn_3_10CC90) and, when +2500 is 0, sound 484 at the position; then the play modes 1 (fn_3_10CF80), +2535 = 0, +2504 = 1, the timer +2476 = 300, +2526 = 0) */
static void ter_initializeState_Stop(GM_CTX) {
    I2_FN(0x80AB0870u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2535);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 1;
        BL(0x80AB089Cu, hle_fn_3_10CC90);
        R(0) = gm_u32(R(30) + 2500);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(30) + 172;
            BL(0x80AB08BCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 484;
            R(6) = 0;
            BL(0x80AB08D0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
    R(3) = R(30);
    BL(0x80AB08D8u, hle_fn_3_10CF80);
    R(4) = 0;
    R(3) = 1;
    R(0) = 300;
    gm_set_u8(R(30) + 2535, R(4));
    gm_set_u32(R(30) + 2504, R(3));
    gm_set_u32(R(30) + 2476, R(0));
    gm_set_u16(R(30) + 2526, R(4));
}

/* 0x80AB0910: finalizeState_Stop (daEnTeresa_c::StateID_Stop) - (gm_en_enemies.c, teresa_state_stop_final_b0910: daEnTeresa_c StateID_Stop finalise: empty) */
static void ter_finalizeState_Stop(GM_CTX) {
}

/* 0x80AB0920: executeState_Stop (daEnTeresa_c::StateID_Stop) - (gm_en_enemies.c, teresa_state_stop_exec_b0920: daEnTeresa_c StateID_Stop execute: counts +2476 down; at 0 either starts the animation 1 of fn_3_10CDC0 at random (rndInt 2, +2526 = 1) or rearms 300, and once that animation ends (fn_3_10D060) goes back to fn_3_10CDC0 0 with 300; the turn check fn_3_10C7A0; when fn_3_10D3E0 answers, changes to Recover 0x80B1B928 (at once with fn_3_10CDC0 0 when +2488 is set, else once the animations end); plays the animations fn_3_10CEE0) */
static void ter_executeState_Stop(GM_CTX) {
    I2_FN(0x80AB0920u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2476);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2476, R(0));
    }
    R(0) = gm_u32(R(3) + 2476);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 2526);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 2;
            BL(0x80AB096Cu, rndInt__8dGameComFUl_800B2EE0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 300;
                gm_set_u32(R(30) + 2476, R(0));
            } else {
                R(3) = R(30);
                R(4) = 1;
                BL(0x80AB0980u, hle_fn_3_10CDC0);
                R(0) = 1;
                gm_set_u16(R(30) + 2526, R(0));
            }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80AB09A8u, hle_fn_3_10D060);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x80AB09BCu, hle_fn_3_10CDC0);
                    R(3) = 300;
                    R(0) = 0;
                    gm_set_u32(R(30) + 2476, R(3));
                    gm_set_u16(R(30) + 2526, R(0));
                }
            }
        }
    }
    R(3) = R(30);
    BL(0x80AB09D4u, hle_fn_3_10C7A0);
    R(3) = R(30);
    BL(0x80AB09DCu, hle_fn_3_10D3E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2488);
        NV_R(31, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80AB09FCu, hle_fn_3_10D060);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 1);
            }
        } else {
            R(3) = R(30);
            NV_R(31, 1);
            R(4) = 0;
            BL(0x80AB0A1Cu, hle_fn_3_10CDC0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = TER_BSS_B928;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB0A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    BL(0x80AB0A48u, hle_fn_3_10CEE0);
}

/* 0x80AB0A60: initializeState_Recover (daEnTeresa_c::StateID_Recover) - (gm_en_enemies.c, teresa_state_recover_init_b0a60: daEnTeresa_c StateID_Recover initialise: starts a turn (+2528 = 1, direction flipped) when the player is on the other side, the play modes 3 (fn_3_10CFF0), +2530 = 16) */
static void ter_initializeState_Recover(GM_CTX) {
    I2_FN(0x80AB0A60u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80AB0A7Cu, hle_fn_3_10D1B0);
    R(3) = 0x80AD0000u;
    R(4) = gm_u8(R(31) + 840);
    LFS(0, TER_RO_4B14);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(31) + 2528);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(4) ^ 0x1u;
            R(3) = 1;
            gm_set_u16(R(31) + 2528, R(3));
            gm_set_u8(R(31) + 840, R(0));
        }
    }
    R(3) = R(31);
    BL(0x80AB0AC0u, hle_fn_3_10CFF0);
    R(0) = 16;
    gm_set_u16(R(31) + 2530, R(0));
}

/* 0x80AB0AE0: finalizeState_Recover (daEnTeresa_c::StateID_Recover) - (gm_en_enemies.c, teresa_state_recover_final_b0ae0: daEnTeresa_c StateID_Recover finalise: empty) */
static void ter_finalizeState_Recover(GM_CTX) {
}

/* 0x80AB0AF0: executeState_Recover (daEnTeresa_c::StateID_Recover) - (gm_en_enemies.c, teresa_state_recover_exec_b0af0: daEnTeresa_c StateID_Recover execute: when fn_3_10D3E0 answers 0, +2535 = 1 and back to Stop 0x80B1B8E8; otherwise the turn check and, once not turning and the animations have ended, +2530 = 2, +2504 = 0 and Move 0x80B1B8A8; plays the animations fn_3_10CEE0) */
static void ter_executeState_Recover(GM_CTX) {
    I2_FN(0x80AB0AF0u);
    NV_R(31, R(3));
    BL(0x80AB0B08u, hle_fn_3_10D3E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(31) + 2535, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = TER_BSS_B8E8;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB0B34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x80AB0B40u, hle_fn_3_10C7A0);
        R(0) = gm_u16(R(31) + 2528);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AB0B54u, hle_fn_3_10D060);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 2;
                R(0) = 0;
                gm_set_u16(R(31) + 2530, R(3));
                R(4) = 0x80B20000u;
                R(3) = R(31);
                gm_set_u32(R(31) + 2504, R(0));
                R(4) = TER_BSS_B8A8;
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AB0B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = R(31);
        BL(0x80AB0B90u, hle_fn_3_10CEE0);
    }
}

/* 0x80AB0BB0: hitCallback_Ice (vtable + 0x134) */
static void ter_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80AB0BB0u);
    BL(0x80AB0BC0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80AB0BE0: hitCallback_Fire (vtable + 0x130) */
static void ter_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80AB0BE0u);
    BL(0x80AB0BF0u, fn_80097E50);
    R(3) = 1;
}

/* 0x80AB0C10: hitCallback_Shell (vtable + 0x12C) */
static void ter_hitCallback_Shell(GM_CTX) {
    R(3) = 0;
}

/* 0x80AB0C20: dtor (vtable + 0x48) - (gm_en_enemies.c, teresa_dtor_b0c20: daEnTeresa_c destructor: the ActivePhysics +2260, the level effect +1964 (cleaned up), the anims +1908 / +1852, the texture SRT +1808 and patterns +1760 / +1716, the anims +1656 / +1600 / +1544, the models +1480 / +1416 / +1352 and the heap allocator +1320, then dEn_c's destructor; freed when r4 > 0; returns this) */
static void ter_dtor(GM_CTX) {
    I2_FN(0x80AB0C20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2260;
        BL(0x80AB0C54u, hle___dt__13ActivePhysicsFv);
        { uint32_t a_ = R(29); R(31) = a_ + 0x7ACu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80AB0C70u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80AB0C84u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x774u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB0C94u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x73Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB0CA4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1808;
        R(4) = -1;
        BL(0x80AB0CB0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1760;
        R(4) = -1;
        BL(0x80AB0CBCu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + 1716;
        R(4) = -1;
        BL(0x80AB0CC8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x678u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB0CD8u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x640u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB0CE8u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x608u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB0CF8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1480;
        R(4) = -1;
        BL(0x80AB0D04u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1416;
        R(4) = -1;
        BL(0x80AB0D10u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1352;
        R(4) = -1;
        BL(0x80AB0D1Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1320;
        R(4) = -1;
        BL(0x80AB0D28u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80AB0D34u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80AB0D44u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80AB0D70: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, teresa_static_init_b0d70: static initialiser of daEnTeresa_c: its state objects Move 0x80B1B8A8, Stop 0x80B1B8E8, Recover 0x80B1B928 (vtable 0x80B0B09C, functions from 0x80B0AFD8), each named (0x80B0B044..) and registered for destruction with 0x80AB0FF0) */
static void ter_staticInit(GM_CTX) {
    I2_FN(0x80AB0D70u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, TER_PROFILE);
    R(3) = TER_PTMF;
    NV_R(27, gm_u32(TER_PTMF));
    R(6) = TER_PTMF + 12;
    R(5) = TER_PTMF + 24;
    R(12) = gm_u32(TER_PTMF + 4);
    NV_R(28, TER_BSS_B898);
    R(11) = gm_u32(TER_PTMF + 8);
    R(4) = TER_STR_MOVE;
    R(10) = gm_u32(TER_PTMF + 12);
    R(3) = TER_BSS_B8A8;
    R(9) = gm_u32(TER_PTMF + 16);
    R(8) = gm_u32(TER_PTMF + 20);
    R(7) = gm_u32(TER_PTMF + 24);
    R(6) = gm_u32(TER_PTMF + 28);
    R(0) = gm_u32(TER_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AB0DF4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = TER_BSS_B8A8;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, TER_DATA_B09C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80AB0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80AB0FF0;
    R(10) = gm_u32(sp + 92);
    R(5) = TER_BSS_B898;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(TER_BSS_B8A8, R(30));
    gm_set_u32(TER_BSS_B8B4, R(27));
    gm_set_u32(TER_BSS_B8B8, R(12));
    gm_set_u32(TER_BSS_B8BC, R(11));
    gm_set_u32(TER_BSS_B8C0, R(10));
    gm_set_u32(TER_BSS_B8C4, R(9));
    gm_set_u32(TER_BSS_B8C8, R(8));
    gm_set_u32(TER_BSS_B8CC, R(7));
    gm_set_u32(TER_BSS_B8D0, R(6));
    gm_set_u32(TER_BSS_B8D4, R(0));
    BL(0x80AB0E5Cu, __register_global_object_809A2E40);
    R(3) = TER_PTMF + 36;
    R(6) = TER_PTMF + 48;
    R(5) = TER_PTMF + 60;
    NV_R(27, gm_u32(TER_PTMF + 36));
    R(12) = gm_u32(TER_PTMF + 40);
    R(4) = TER_STR_STOP;
    R(11) = gm_u32(TER_PTMF + 44);
    R(3) = TER_BSS_B8E8;
    R(10) = gm_u32(TER_PTMF + 48);
    R(9) = gm_u32(TER_PTMF + 52);
    R(8) = gm_u32(TER_PTMF + 56);
    R(7) = gm_u32(TER_PTMF + 60);
    R(6) = gm_u32(TER_PTMF + 64);
    R(0) = gm_u32(TER_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AB0EBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = TER_BSS_B8E8;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80AB0FF0;
    R(11) = gm_u32(sp + 76);
    R(5) = TER_BSS_B8D8;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(TER_BSS_B8E8, R(30));
    gm_set_u32(TER_BSS_B8F4, R(27));
    gm_set_u32(TER_BSS_B8F8, R(12));
    gm_set_u32(TER_BSS_B8FC, R(11));
    gm_set_u32(TER_BSS_B900, R(10));
    gm_set_u32(TER_BSS_B904, R(9));
    gm_set_u32(TER_BSS_B908, R(8));
    gm_set_u32(TER_BSS_B90C, R(7));
    gm_set_u32(TER_BSS_B910, R(6));
    gm_set_u32(TER_BSS_B914, R(0));
    BL(0x80AB0F18u, __register_global_object_809A2E40);
    R(3) = TER_PTMF + 72;
    R(6) = TER_PTMF + 84;
    R(5) = TER_PTMF + 96;
    NV_R(27, gm_u32(TER_PTMF + 72));
    R(12) = gm_u32(TER_PTMF + 76);
    R(4) = TER_STR_RECOVER;
    R(11) = gm_u32(TER_PTMF + 80);
    R(3) = TER_BSS_B928;
    R(10) = gm_u32(TER_PTMF + 84);
    R(9) = gm_u32(TER_PTMF + 88);
    R(8) = gm_u32(TER_PTMF + 92);
    R(7) = gm_u32(TER_PTMF + 96);
    R(6) = gm_u32(TER_PTMF + 100);
    R(0) = gm_u32(TER_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AB0F78u, hle___ct__12dStateBase_cFPCc);
    R(3) = TER_BSS_B928;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AB0FF0;
    R(10) = gm_u32(sp + 20);
    R(5) = TER_BSS_B918;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(TER_BSS_B928, R(30));
    gm_set_u32(TER_BSS_B934, R(29));
    gm_set_u32(TER_BSS_B938, R(12));
    gm_set_u32(TER_BSS_B93C, R(11));
    gm_set_u32(TER_BSS_B940, R(10));
    gm_set_u32(TER_BSS_B944, R(9));
    gm_set_u32(TER_BSS_B948, R(8));
    gm_set_u32(TER_BSS_B94C, R(7));
    gm_set_u32(TER_BSS_B950, R(6));
    gm_set_u32(TER_BSS_B954, R(0));
    BL(0x80AB0FD4u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnTestman_c (tm, linked 0x80AB1170-0x80AB1BCF) */

/* 0x80AB1170: the profile's build (EN_TESTMAN): new daEnTestman_c, its constructor inlined */
static void tm_build(GM_CTX) {
    I2_FN(0x80AB1170u);
    R(3) = 1472;
    BL(0x80AB118Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB119Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = TM_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AB11B0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80AB11C0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x80AB11CCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = TM_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80AB1200: create (vtable + 0x8) */
static void tm_create(GM_CTX) {
    I2_FN(0x80AB1200u);
    NV_R(31, TM_RO_4BC8);
    NV_R(30, R(3));
    BL(0x80AB1224u, hle_fn_3_10E4F0);
    LFS(0, TM_RO_4C10);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(30) + 172;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80AB1240u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(30) + 840, R(3));
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(4) = R(30);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    R(3) = R(30) + 328;
    R(5) = TM_RO_4BEC;
    BL(0x80AB1268u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80AB1270u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = TM_RO_4BD4;
    R(6) = TM_RO_4BC8;
    R(7) = TM_RO_4BE0;
    BL(0x80AB1288u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = TM_BSS_B968;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB12A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AB12C0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void tm_f12C0(GM_CTX) {
    I2_FN(0x80AB12C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, TM_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AB1300u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = TM_DATA_B0E0;
    R(3) = gm_u32(D_8042A038);
    R(4) = TM_DATA_B0F0;
    R(3) = R(3) + 4;
    BL(0x80AB1318u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = TM_DATA_B0F0;
    BL(0x80AB1328u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB134Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80AB1354u, fn_80064C00);
    R(3) = R(29) + 1344;
    R(4) = TM_DATA_B0F8;
    BL(0x80AB1360u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80AB1380u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80AB1388u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AB13B0: execute (vtable + 0x20) */
static void tm_execute(GM_CTX) {
    I2_FN(0x80AB13B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AB13D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AB13E0u, hle_fn_3_10E690);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AB13ECu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AB1410: draw (vtable + 0x2C) */
static void tm_draw(GM_CTX) {
    I2_FN(0x80AB1410u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB142Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AB1440: deleteReady (vtable + 0x38) */
static void tm_deleteReady(GM_CTX) {
}

/* 0x80AB1450: doDelete (vtable + 0x14) */
static void tm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AB1460: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, applyRotationZ .. */
static void tm_f1460(GM_CTX) {
    I2_FN(0x80AB1460u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, TM_RO_4BC8);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x80AB14C0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80AB14D4u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AB14E8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, TM_RO_4C14);
    R(3) = sp + 88;
    LFS(2, TM_RO_4C18);
    FU(3) = FU(1);
    BL(0x80AB14FCu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80AB150Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AB1520u, hle_applyRotationX__4mMtxFPs);
    LFS(1, TM_RO_4C14);
    R(3) = sp + 40;
    LFS(2, TM_RO_4C1C);
    FU(3) = FU(1);
    BL(0x80AB1534u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80AB1544u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB1558u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80AB1564u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 220;
    BL(0x80AB1570u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80AB157Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AB15A0: initializeState_ReadySt (daEnTestman_c::StateID_ReadySt) */
static void tm_initializeState_ReadySt(GM_CTX) {
    I2_FN(0x80AB15A0u);
    gptr sp = gm_frame_sp;
    R(4) = TM_DATA_B100;
    NV_R(31, TM_RO_4BC8);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AB15D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80AB15E8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, TM_RO_4C14);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80AB15F8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TM_RO_4C10);
    R(3) = R(30) + 1412;
    BL(0x80AB1604u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, TM_RO_4C20);
    R(3) = R(30) + 1412;
    BL(0x80AB1610u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(0, TM_RO_4C14);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80AB1640: finalizeState_ReadySt (daEnTestman_c::StateID_ReadySt) */
static void tm_finalizeState_ReadySt(GM_CTX) {
}

/* 0x80AB1650: executeState_ReadySt (daEnTestman_c::StateID_ReadySt) */
static void tm_executeState_ReadySt(GM_CTX) {
    I2_FN(0x80AB1650u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AB1678u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AB1680u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AB1688u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80AB1690u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, TM_RO_4C14);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1412;
    BL(0x80AB16ACu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = TM_BSS_B9A8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB16D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB16F0: initializeState_Ready (daEnTestman_c::StateID_Ready) */
static void tm_initializeState_Ready(GM_CTX) {
    I2_FN(0x80AB16F0u);
    gptr sp = gm_frame_sp;
    R(4) = TM_DATA_B110;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AB1718u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80AB1730u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, TM_RO_4C14);
    R(4) = R(30) + 1412;
    BL(0x80AB1744u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1412;
    LFS(1, TM_RO_4C10);
    BL(0x80AB1754u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, TM_RO_4C14);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80AB1780: finalizeState_Ready (daEnTestman_c::StateID_Ready) */
static void tm_finalizeState_Ready(GM_CTX) {
}

/* 0x80AB1790: executeState_Ready (daEnTestman_c::StateID_Ready) */
static void tm_executeState_Ready(GM_CTX) {
    I2_FN(0x80AB1790u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AB17B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AB17C0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AB17C8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80AB17D0u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, TM_RO_4C14);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}

/* 0x80AB1800: dtor (vtable + 0x48) */
static void tm_dtor(GM_CTX) {
    I2_FN(0x80AB1800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB1834u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80AB1840u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AB184Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AB1858u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AB1868u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AB1890: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, testman_static_init_b1890: static initialiser of daEnTestman_c: its state objects ReadySt 0x80B1B968 and Ready 0x80B1B9A8 (vtable 0x80B0B448, functions from 0x80B0B3C0), named (0x80B0B408, 0x80B0B428) and registered for destruction with 0x80AB1A50) */
static void tm_staticInit(GM_CTX) {
    I2_FN(0x80AB1890u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, TM_PROFILE);
    R(3) = TM_PTMF;
    NV_R(27, gm_u32(TM_PTMF));
    R(6) = TM_PTMF + 12;
    R(5) = TM_PTMF + 24;
    R(12) = gm_u32(TM_PTMF + 4);
    NV_R(28, TM_BSS_B958);
    R(11) = gm_u32(TM_PTMF + 8);
    R(4) = TM_STR_READYST;
    R(10) = gm_u32(TM_PTMF + 12);
    R(3) = TM_BSS_B968;
    R(9) = gm_u32(TM_PTMF + 16);
    R(8) = gm_u32(TM_PTMF + 20);
    R(7) = gm_u32(TM_PTMF + 24);
    R(6) = gm_u32(TM_PTMF + 28);
    R(0) = gm_u32(TM_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AB1914u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = TM_BSS_B968;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, TM_DATA_B448);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80AB0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80AB1A50;
    R(10) = gm_u32(sp + 56);
    R(5) = TM_BSS_B958;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(TM_BSS_B968, R(30));
    gm_set_u32(TM_BSS_B974, R(27));
    gm_set_u32(TM_BSS_B978, R(12));
    gm_set_u32(TM_BSS_B97C, R(11));
    gm_set_u32(TM_BSS_B980, R(10));
    gm_set_u32(TM_BSS_B984, R(9));
    gm_set_u32(TM_BSS_B988, R(8));
    gm_set_u32(TM_BSS_B98C, R(7));
    gm_set_u32(TM_BSS_B990, R(6));
    gm_set_u32(TM_BSS_B994, R(0));
    BL(0x80AB197Cu, __register_global_object_809A2E40);
    R(3) = TM_PTMF + 36;
    R(6) = TM_PTMF + 48;
    R(5) = TM_PTMF + 60;
    NV_R(27, gm_u32(TM_PTMF + 36));
    R(12) = gm_u32(TM_PTMF + 40);
    R(4) = TM_STR_READY;
    R(11) = gm_u32(TM_PTMF + 44);
    R(3) = TM_BSS_B9A8;
    R(10) = gm_u32(TM_PTMF + 48);
    R(9) = gm_u32(TM_PTMF + 52);
    R(8) = gm_u32(TM_PTMF + 56);
    R(7) = gm_u32(TM_PTMF + 60);
    R(6) = gm_u32(TM_PTMF + 64);
    R(0) = gm_u32(TM_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AB19DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = TM_BSS_B9A8;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AB1A50;
    R(10) = gm_u32(sp + 20);
    R(5) = TM_BSS_B998;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(TM_BSS_B9A8, R(30));
    gm_set_u32(TM_BSS_B9B4, R(29));
    gm_set_u32(TM_BSS_B9B8, R(12));
    gm_set_u32(TM_BSS_B9BC, R(11));
    gm_set_u32(TM_BSS_B9C0, R(10));
    gm_set_u32(TM_BSS_B9C4, R(9));
    gm_set_u32(TM_BSS_B9C8, R(8));
    gm_set_u32(TM_BSS_B9CC, R(7));
    gm_set_u32(TM_BSS_B9D0, R(6));
    gm_set_u32(TM_BSS_B9D4, R(0));
    BL(0x80AB1A38u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnTobiPuku_c (tp, linked 0x80AB1BD0-0x80AB2A4F) */

/* 0x80AB1BD0: the profile's build (EN_TOBIPUKU): new daEnTobiPuku_c, its constructor inlined */
static void tp_build(GM_CTX) {
    I2_FN(0x80AB1BD0u);
    R(3) = 1816;
    BL(0x80AB1BF0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB1C00u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1316;
        R(4) = TP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AB1C14u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80AB1C24u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80AB1C30u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = TP_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80AB1C5Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 1540);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1512, R(31));
        BL(0x80AB1C78u, hle___ct__Q23EGG6EffectFv);
        R(3) = TP_DATA_EFF0;
        gm_set_u32(R(29) + 0, R(3));
    }
    R(3) = R(30);
}

/* 0x80AB1CB0: create (vtable + 0x8) */
static void tp_create(GM_CTX) {
    I2_FN(0x80AB1CB0u);
    NV_R(31, TP_RO_4C28);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 4) & 0xFu;
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
    BL(0x80AB1CE4u, hle_fn_3_10F4B0);
    R(0) = gm_u8(R(30) + 840);
    R(3) = 0x80430000u;
    LFS(1, TP_RO_4C60);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(0, TP_RO_4C64);
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(4) = R(30);
    STFS(R(30) + 800, 1);
    R(3) = R(30) + 328;
    R(5) = TP_RO_4C3C;
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    BL(0x80AB1D24u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80AB1D2Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = TP_BSS_B9E8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB1D48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AB1D70: execute (vtable + 0x20) */
static void tp_execute(GM_CTX) {
    I2_FN(0x80AB1D70u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AB1D98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1168);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB1DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AB1DC4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AB1DE0: draw (vtable + 0x2C) */
static void tp_draw(GM_CTX) {
    I2_FN(0x80AB1DE0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB1DFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AB1E10: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void tp_vf5C(GM_CTX) {
    hle_fn_3_10F3B0(ctx, base); return;
}

/* 0x80AB1E20: Normal_VsPlHitCheck (vtable + 0xF8) */
static void tp_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80AB1E20u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1524);
    NV_R(31, gm_u32(R(5) + 4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
        BL(0x80AB1E58u, hle_usedForDeterminingStatePress_or_playerCollision);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 1);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(29) + AC_SPEED_Y);
                R(6) = 0x80350000u;
                LFS(1, R(29) + AC_SPEED_X);
                R(3) = R(29);
                STFS(sp + 8, 1);
                R(4) = R(31);
                R(5) = sp + 8;
                R(6) = D_80357BB4;
                STFS(sp + 12, 0);
                R(7) = 1;
                BL(0x80AB1E94u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
            }
        }
    } else {
        NV_R(30, 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB1EC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB1EF0: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void tp_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80AB1EF0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1524);
    NV_R(31, gm_u32(R(5) + 4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
        BL(0x80AB1F28u, hle_usedForDeterminingStatePress_or_playerCollision);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            NV_R(30, 1);
        } else {
            R(3) = R(29);
            R(4) = R(31);
            BL(0x80AB1F3Cu, fn_800A0FB0);
        }
    } else {
        NV_R(30, 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(29);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB1F70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB1F90: hitCallback_HipAttk (vtable + 0x118) */
static void tp_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80AB1F90u);
    R(6) = R(3);
    R(0) = gm_u32(R(3) + 1524);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80AB1FB0u, collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150);
    } else {
        R(3) = gm_u32(R(5) + 4);
        R(4) = R(6);
        R(5) = 0;
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB1FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AB1FF0: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void tp_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80AB1FF0u);
    R(6) = R(3);
    R(0) = gm_u32(R(3) + 1524);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80AB2010u, collisionCat7_GroundPoundYoshi__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A02D0);
    } else {
        R(3) = gm_u32(R(5) + 4);
        R(4) = R(6);
        R(5) = 0;
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB2030u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AB2050: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void tp_CreateIceActors(GM_CTX) {
    I2_FN(0x80AB2050u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = TP_RO_4C28;
    LFS(1, TP_RO_4C6C);
    R(0) = 0;
    R(4) = sp + 44;
    LFS(0, TP_RO_4C68);
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 32, 3);
    FS(2, F(2) - F(0));
    LFS(0, TP_RO_4C60);
    gm_set_u32(sp + 48, R(0));
    gm_set_u32(sp + 52, R(0));
    gm_set_u32(sp + 56, R(0));
    gm_set_u32(sp + 60, R(0));
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 96, R(0));
    gm_set_u32(sp + 100, R(0));
    STFS(sp + 36, 2);
    STFS(sp + 40, 4);
    STFS(sp + 20, 1);
    STFS(sp + 24, 1);
    STFS(sp + 28, 1);
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 60, 1);
    STFS(sp + 64, 1);
    STFS(sp + 68, 1);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x80AB2130u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80AB214Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80AB2170: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void tp_vf230(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1412;
    LFS(1, TP_RO_4C70);
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base); return;
}

/* 0x80AB2180: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void tp_f2180(GM_CTX) {
    I2_FN(0x80AB2180u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 40;
    gm_set_u16(sp + 24, R(0));
    BL(0x80AB21D4u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80AB21E8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AB21FCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AB2210u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB2224u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AB2230u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80AB2254u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AB2260u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AB2280: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void tp_f2280(GM_CTX) {
    I2_FN(0x80AB2280u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, TP_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AB22C4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = TP_DATA_B48C;
    R(3) = gm_u32(D_8042A038);
    R(4) = TP_DATA_B4A0;
    R(3) = R(3) + 4;
    BL(0x80AB22DCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = TP_DATA_B4A0;
    BL(0x80AB22ECu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB2310u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80AB2318u, hle_sub_80064BD0);
    R(3) = R(28) + 1344;
    R(4) = TP_DATA_B4AC;
    BL(0x80AB2324u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80AB2348u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x80AB2360u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(28) + 1348;
    LFS(1, TP_RO_4C74);
    R(4) = R(28) + 1412;
    BL(0x80AB2374u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TP_RO_4C74);
    R(3) = R(28) + 1412;
    BL(0x80AB2380u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1344;
    R(4) = TP_DATA_B4A0;
    BL(0x80AB238Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80AB23B4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1468);
    R(3) = R(28) + 1472;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80AB23D4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB23ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80AD0000u);
    R(3) = R(28) + 1472;
    LFS(1, TP_RO_4C60);
    R(4) = 0;
    BL(0x80AB2400u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, TP_RO_4C60);
    R(3) = R(28) + 1472;
    R(4) = 0;
    BL(0x80AB2410u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1316;
    BL(0x80AB2418u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AB2440: initializeState_Jump (daEnTobiPuku_c::StateID_Jump) */
static void tp_initializeState_Jump(GM_CTX) {
    I2_FN(0x80AB2440u);
    NV_R(31, TP_RO_4C28);
    NV_R(30, R(3));
    R(3) = 3;
    BL(0x80AB2468u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u8(R(30) + 840);
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = TP_RO_4C78;
    LFS(0, R(3) + R(4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(30) + AC_SPEED_X, 0);
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
    LFS(1, TP_RO_4C60);
    R(0) = 1;
    LFS(3, TP_RO_4C84);
    LFS(2, TP_RO_4C88);
    LFS(0, TP_RO_4C8C);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + 276, 2);
    STFS(R(30) + 244, 1);
    STFS(R(30) + 248, 0);
    STFS(R(30) + 252, 1);
    gm_set_u32(R(30) + 1524, R(0));
}

/* 0x80AB24D0: finalizeState_Jump (daEnTobiPuku_c::StateID_Jump) */
static void tp_finalizeState_Jump(GM_CTX) {
}

/* 0x80AB24E0: executeState_Jump (daEnTobiPuku_c::StateID_Jump) */
static void tp_executeState_Jump(GM_CTX) {
    I2_FN(0x80AB24E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, TP_RO_4C28);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1520);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1520, R(0));
        R(4) = 0x80430000u;
        LFS(0, TP_RO_4C90);
        R(7) = gm_u32(D_80429DD0);
        R(4) = R(3) + 1528;
        R(5) = 0;
        R(6) = 0;
        R(7) = R(7) + 0x90000u;
        LFS(1, R(7) - 316);
        FS(0, F(0) + F(1));
        STFS(R(3) + 1532, 0);
        { uint32_t ea_ = R(3) + 1540; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + AC_POS_Y);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB2554u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x80AB255Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80AB2564u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 1516);
    NV_R(28, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        LFS(1, TP_RO_4C94);
        R(3) = gm_u32(D_80429DD0);
        LFS(0, R(30) + AC_POS_Y);
        R(3) = R(3) + 0x90000u;
        FS(0, F(1) + F(0));
        LFS(1, R(3) - 316);
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(30) + 1516, R(0));
            NV_R(28, 1);
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + AC_SPEED_Y);
            LFS(0, TP_RO_4C60);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = 0x80430000u;
                LFS(1, TP_RO_4C98);
                R(3) = gm_u32(D_80429DD0);
                LFS(0, R(30) + AC_POS_Y);
                R(3) = R(3) + 0x90000u;
                FS(0, F(1) + F(0));
                LFS(1, R(3) - 316);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 2;
                    gm_set_u32(R(30) + 1516, R(0));
                    NV_R(28, 2);
                }
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 80;
        gm_set_u32(R(30) + 1520, R(0));
        NV_R(29, 0x80430000u);
        R(4) = 0x80B10000u;
        R(5) = gm_u32(D_80429DD0);
        R(3) = R(30) + 1540;
        LFS(1, TP_RO_4C90);
        R(4) = TP_DATA_B4B0;
        R(5) = R(5) + 0x90000u;
        LFS(2, R(30) + AC_POS_X);
        LFS(3, R(5) - 316);
        R(6) = R(30) + 1528;
        LFS(0, TP_RO_4C9C);
        R(5) = 0;
        FS(1, F(1) + F(3));
        STFS(R(30) + 1528, 2);
        R(7) = 0;
        R(8) = 0;
        STFS(R(30) + 1532, 1);
        STFS(R(30) + 1536, 0);
        R(12) = gm_u32(R(30) + 1540);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB265Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(30) + 1524, R(0));
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(30) + 1528;
            BL(0x80AB2680u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 475;
            R(6) = 0;
            BL(0x80AB2694u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(3) = gm_u32(D_80429DD0);
            R(4) = 7;
            LFS(1, R(30) + 1528);
            LFS(2, R(30) + 1532);
            BL(0x80AB26A8u, hle_setWaterInWave__5dBg_cFffUc);
        } else {
            R(0) = 1;
            gm_set_u32(R(30) + 1524, R(0));
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(30) + 1528;
            BL(0x80AB26C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 476;
            R(6) = 0;
            BL(0x80AB26DCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(3) = gm_u32(D_80429DD0);
            R(4) = 6;
            LFS(1, R(30) + 1528);
            LFS(2, R(30) + 1532);
            BL(0x80AB26F0u, hle_setWaterInWave__5dBg_cFffUc);
        }
    }
}

/* 0x80AB2710: dtor (vtable + 0x48) */
static void tp_dtor(GM_CTX) {
    I2_FN(0x80AB2710u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x604u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80AB2748u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(30) + 1472;
        R(4) = -1;
        BL(0x80AB2754u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB2764u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80AB2770u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AB277Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AB2788u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AB2798u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AB27C0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, tobipuku_static_init_b27c0: static initialiser of daEnTobiPuku_c: its state object Jump 0x80B1B9E8 (vtable 0x80B0B85C, functions from 0x80B0B818, name 0x80B0B83C) registered for destruction with 0x80AB28D0) */
static void tp_staticInit(GM_CTX) {
    I2_FN(0x80AB27C0u);
    gptr sp = gm_frame_sp;
    R(7) = TP_PROFILE;
    R(3) = TP_PTMF;
    R(6) = TP_PTMF + 12;
    R(5) = TP_PTMF + 24;
    R(4) = TP_STR_JUMP;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(TP_PTMF));
    R(10) = gm_u32(TP_PTMF + 12);
    R(12) = gm_u32(TP_PTMF + 4);
    R(11) = gm_u32(TP_PTMF + 8);
    R(3) = TP_BSS_B9E8;
    R(9) = gm_u32(TP_PTMF + 16);
    R(8) = gm_u32(TP_PTMF + 20);
    R(7) = gm_u32(TP_PTMF + 24);
    R(6) = gm_u32(TP_PTMF + 28);
    R(0) = gm_u32(TP_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AB2844u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = TP_BSS_B9E8;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, TP_DATA_B85C);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AB0000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80AB28D0;
    R(9) = gm_u32(sp + 24);
    R(5) = TP_BSS_B9D8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(TP_BSS_B9E8, R(30));
    gm_set_u32(TP_BSS_B9F4, R(31));
    gm_set_u32(TP_BSS_B9F8, R(12));
    gm_set_u32(TP_BSS_B9FC, R(11));
    gm_set_u32(TP_BSS_BA00, R(10));
    gm_set_u32(TP_BSS_BA04, R(9));
    gm_set_u32(TP_BSS_BA08, R(8));
    gm_set_u32(TP_BSS_BA0C, R(7));
    gm_set_u32(TP_BSS_BA10, R(6));
    gm_set_u32(TP_BSS_BA14, R(0));
    BL(0x80AB28B0u, __register_global_object_809A2E40);
}

/* ================================================================== daEnTogeMet_c (tgm, linked 0x80AB2A50-0x80AB5C5F) */

/* 0x80AB2A50: the profile's build (EN_TOGEMET): new daEnTogeMet_c, its constructor inlined */
static void tgm_build(GM_CTX) {
    I2_FN(0x80AB2A50u);
    R(3) = 2040;
    BL(0x80AB2A70u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB2A80u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1316;
        R(4) = TGM_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AB2A94u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80AB2AA4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80AB2AB0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(30) + 1468;
        R(4) = TGM_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80AB2AC4u, hle_fn_8016A2F0);
        R(4) = 0x809D0000u;
        R(5) = 0x809A0000u;
        gm_set_u8(R(30) + 1482, R(31));
        R(3) = R(30) + 1516;
        R(4) = D_809D2910;
        R(5) = D_809A2F20;
        R(6) = 8;
        R(7) = 64;
        BL(0x80AB2AE8u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80AB2B10: create (vtable + 0x8) */
static void tgm_create(GM_CTX) {
    I2_FN(0x80AB2B10u);
    NV_R(31, TGM_RO_4CA8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(0) & 0x1u;
    R(0) = rotl32(R(0), 28) & 0x3u;
    gm_set_u8(R(3) + 1480, R(4));
    gm_set_u8(R(3) + 1481, R(0));
    BL(0x80AB2B48u, hle_fn_3_110A30);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AB2B58u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(3) = R(30);
        BL(0x80AB2B68u, hle_fn_3_10FE60);
        LFS(0, TGM_RO_4CE4);
        R(4) = R(30);
        STFS(R(30) + AC_SCALE_X, 0);
        R(3) = R(30) + 328;
        R(5) = TGM_RO_4CAC;
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
        BL(0x80AB2B88u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(30) + 328;
        BL(0x80AB2B90u, hle_ActivePhysics_AddToList);
        R(3) = R(30) + 1156;
        R(4) = 0;
        R(5) = 1;
        R(6) = 1;
        BL(0x80AB2BA4u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
        LFS(1, TGM_RO_4CE8);
        R(3) = R(30);
        LFS(0, TGM_RO_4CEC);
        STFS(R(30) + 800, 1);
        STFS(R(30) + 804, 1);
        STFS(R(30) + 792, 0);
        STFS(R(30) + 796, 0);
        BL(0x80AB2BC4u, hle_fn_3_110C60);
        R(6) = gm_u8(R(30) + 1480);
        R(3) = 0x80430000u;
        LFS(0, TGM_RO_4CE8);
        R(0) = 2;
        R(4) = rotl32(R(6), 1) & 0xFFFFFFFEu;
        R(3) = D_8042C1A4;
        R(5) = (uint32_t)gm_s16(R(3) + R(4));
        R(4) = 0x80B20000u;
        gm_set_u8(R(30) + 840, R(6));
        R(3) = R(30);
        R(4) = TGM_BSS_BA48;
        gm_set_u16(R(30) + AC_ANGLE_Y, R(5));
        STFS(R(30) + 2028, 0);
        gm_set_u8(R(30) + 877, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB2C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80AB2C30: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void tgm_f2C30(GM_CTX) {
    I2_FN(0x80AB2C30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, TGM_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AB2C70u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = TGM_DATA_B89C;
    R(3) = gm_u32(D_8042A038);
    R(4) = TGM_DATA_B8B0;
    R(3) = R(3) + 4;
    BL(0x80AB2C88u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = TGM_DATA_B8B0;
    BL(0x80AB2C98u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 20;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB2CBCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80AB2CC4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = TGM_DATA_B8BC;
    BL(0x80AB2CD0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80AB2CF0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = TGM_DATA_B8C4;
    BL(0x80AB2CFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1468;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB2D1Cu, hle_fn_8016A3A0);
    R(3) = R(29) + 1468;
    BL(0x80AB2D24u, hle_sub_80064BD0);
    R(3) = R(29) + 1316;
    BL(0x80AB2D2Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AB2D50: execute (vtable + 0x20) */
static void tgm_execute(GM_CTX) {
    I2_FN(0x80AB2D50u);
    NV_R(31, R(3));
    BL(0x80AB2D68u, hle_fn_3_111940);
    STFS(R(31) + 2028, 1);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB2D80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AB2D8Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AB2DB0: draw (vtable + 0x2C) */
static void tgm_draw(GM_CTX) {
    I2_FN(0x80AB2DB0u);
    R(0) = gm_u8(R(3) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB2DCCu, hle_fn_3_110030);
    } else {
        BL(0x80AB2DD4u, hle_fn_3_110020);
    }
    R(3) = 1;
}

/* 0x80AB2DF0: (by use) 1 virtual / pointer call */
static void tgm_f2DF0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AB2E00: (by use) 1 virtual / pointer call */
static void tgm_f2E00(GM_CTX) {
    { uint32_t ea_ = R(3) + 1468; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AB2E10: deleteReady (vtable + 0x38) */
static void tgm_deleteReady(GM_CTX) {
}

/* 0x80AB2E20: doDelete (vtable + 0x14) */
static void tgm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AB2E30: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void tgm_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80AB2E30u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(4) = R(31);
    BL(0x80AB2E54u, fn_80096D00);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(5) = 0x80AD0000u;
    LFS(1, TGM_RO_4CF0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1020);
    R(4) = 1;
    R(5) = 0;
    R(6) = 2;
    LFS(2, R(31) + AC_SPEED_X);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB2E80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    NV_R(31, 5);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB2E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = 1;
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(30) + R(0);
    gm_set_u16(R(4) + 1284, R(31));
}

/* 0x80AB2ED0: Normal_VsPlHitCheck (vtable + 0xF8) */
static void tgm_Normal_VsPlHitCheck(GM_CTX) {
    R(6) = gm_u32(R(5) + 4);
    LFS(0, R(4) + 80);
    R(0) = gm_u32(R(6) + 4240);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(0) & ~0x8000000000000000ull;
        R(6) = 0x80AD0000u;
        LFS(0, TGM_RO_4CE4);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) return;
        LFS(1, R(4) + 112);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) return;
    }
    hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics(ctx, base); return;
}

/* 0x80AB2F14: (by use) no calls */
static void tgm_f2F14(GM_CTX) {
}

/* 0x80AB2F20: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void tgm_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80AB2F20u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80AB2F4Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80AB2F64u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x80AB2F80: Normal_VsEnHitCheck (vtable + 0xF4) */
static void tgm_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80AB2F80u);
    int skip_80AB3088 = 0;
    int skip_80AB30A8 = 0;
    int skip_80AB30E4 = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u16(R(6) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x3Bu);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 300);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB2FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB2FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = TGM_BSS_BA88;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB2FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB300Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = TGM_BSS_BB44;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB3024u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 1481);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x3u);
                    if (!CR_BIT(ctx, 2)) skip_80AB30A8 = 1;
                }
                if (!skip_80AB30A8) {
                    R(3) = 0x80AD0000u;
                    LFS(1, R(30) + AC_SPEED_Y);
                    LFS(0, TGM_RO_4CE8);
                    LFS(2, R(31) + 124);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (CR_BIT(ctx, 1)) skip_80AB3088 = 1;
                    }
                    if (!skip_80AB3088) {
                        R(3) = 0x80AD0000u;
                        LFS(1, R(30) + AC_SPEED_Y);
                        LFS(0, TGM_RO_4CE8);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 1)) {
                            return;
                        }
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            return;
                        }
                    }
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(4) = 0x80B20000u;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = TGM_BSS_BA88;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AB30A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                R(3) = 0x80AD0000u;
                LFS(1, R(30) + AC_SPEED_X);
                LFS(0, TGM_RO_4CE8);
                LFS(2, R(31) + 92);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 1)) skip_80AB30E4 = 1;
                }
                if (!skip_80AB30E4) {
                    R(3) = 0x80AD0000u;
                    LFS(1, R(30) + AC_SPEED_X);
                    LFS(0, TGM_RO_4CE8);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        return;
                    }
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        return;
                    }
                }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = TGM_BSS_BA88;
                ctx->ctr = R(12);
                { ctx->lr = 0x80AB3100u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80AB3120: (by use) calls bottom, fn_8008C550, fn_8008C4D0, fn_8008C530, checkRectangleOverlap, search */
static void tgm_f3120(GM_CTX) {
    I2_FN(0x80AB3120u);
    gptr sp = gm_frame_sp;
    NV_R(31, TGM_RO_4CA8);
    NV_R(30, R(3));
    NV_R(29, R(4));
    LFS(30, R(3) + AC_POS_Z);
    R(3) = R(3) + 328;
    BL(0x80AB316Cu, hle_bottom__13ActivePhysicsFv);
    LFS(0, TGM_RO_4CE4);
    R(3) = R(30) + 328;
    FS(29, F(1) - F(0));
    BL(0x80AB317Cu, hle_fn_8008C550);
    LFS(0, TGM_RO_4CE4);
    R(3) = R(30) + 328;
    STFS(sp + 48, 29);
    FS(0, F(1) - F(0));
    STFS(sp + 52, 30);
    STFS(sp + 44, 0);
    LFS(30, R(30) + AC_POS_Z);
    BL(0x80AB319Cu, hle_fn_8008C4D0);
    LFS(0, TGM_RO_4CE4);
    R(3) = R(30) + 328;
    FS(29, F(0) + F(1));
    BL(0x80AB31ACu, hle_fn_8008C530);
    LFS(0, TGM_RO_4CE4);
    NV_R(30, 0);
    STFS(sp + 36, 29);
    FS(0, F(0) + F(1));
    LFS(31, TGM_RO_4CF4);
    STFS(sp + 40, 30);
    LFS(30, TGM_RO_4CEC);
    STFS(sp + 32, 0);
    LFS(29, TGM_RO_4CE8);
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(30);
        R(3) = 59;
        BL(0x80AB3268u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 11);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) { continue; }
        LFS(0, R(3) + AC_SPEED_Y);
        cr_fcmp(ctx, 0, F(29), F(0));
        if (CR_BIT(ctx, 2)) { continue; }
        LFS(0, R(3) + AC_POS_X);
        FU(1) = FU(29);
        LFS(3, R(3) + AC_POS_Z);
        R(4) = sp + 32;
        LFS(2, R(3) + AC_POS_Y);
        FS(0, F(0) - F(31));
        STFS(sp + 24, 2);
        R(5) = sp + 20;
        R(6) = sp + 8;
        STFS(sp + 20, 0);
        STFS(sp + 28, 3);
        LFS(2, R(3) + AC_POS_Y);
        LFS(0, R(3) + AC_POS_X);
        LFS(3, R(3) + AC_POS_Z);
        FS(2, F(30) + F(2));
        FS(0, F(31) + F(0));
        STFS(sp + 16, 3);
        R(3) = sp + 44;
        STFS(sp + 8, 0);
        STFS(sp + 12, 2);
        BL(0x80AB3240u, checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf_800B3100);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) { continue; }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(29) + 0, R(30));
        }
        R(3) = 1;
        return;
    }
    LFS(30, TGM_RO_4CF4);
    NV_R(30, 0);
    LFS(31, TGM_RO_4CEC);
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(30);
        R(3) = 71;
        BL(0x80AB330Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 11);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) { continue; }
        LFS(0, R(3) + AC_POS_X);
        R(4) = sp + 32;
        LFS(2, R(3) + AC_POS_Z);
        R(5) = sp + 20;
        LFS(1, R(3) + AC_POS_Y);
        FS(0, F(0) - F(30));
        STFS(sp + 24, 1);
        R(6) = sp + 8;
        LFS(1, TGM_RO_4CE8);
        STFS(sp + 20, 0);
        STFS(sp + 28, 2);
        LFS(2, R(3) + AC_POS_Y);
        LFS(0, R(3) + AC_POS_X);
        LFS(3, R(3) + AC_POS_Z);
        FS(2, F(31) + F(2));
        FS(0, F(30) + F(0));
        STFS(sp + 16, 3);
        R(3) = sp + 44;
        STFS(sp + 8, 0);
        STFS(sp + 12, 2);
        BL(0x80AB32E4u, checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf_800B3100);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) { continue; }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(29) + 0, R(30));
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80AB3350: (by use) 2 calls to the row's own */
static void tgm_f3350(GM_CTX) {
    R(0) = gm_u8(R(3) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        hle_fn_3_1106F0(ctx, base); return;
    }
    hle_fn_3_1105A0(ctx, base); return;
}

/* 0x80AB3370: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void tgm_f3370(GM_CTX) {
    I2_FN(0x80AB3370u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 28;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    STFS(sp + 56, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 28, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 30, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 48;
    gm_set_u16(sp + 32, R(0));
    BL(0x80AB33C8u, hle_fn_80064AF0);
    LFS(3, sp + 56);
    R(3) = R(31) + 124;
    LFS(2, sp + 52);
    LFS(1, sp + 48);
    BL(0x80AB33DCu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 30);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80AB33F0u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u8(R(31) + 840);
    NV_R(30, TGM_RO_4CD0);
    R(5) = (uint32_t)(int16_t)gm_u16(sp + 30);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + 124;
    R(0) = (uint32_t)gm_s16(R(30) + R(0));
    R(4) = sp + 20;
    R(0) = R(0) - R(5);
    gm_set_u16(sp + 20, R(0));
    BL(0x80AB341Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 28);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AB3430u, hle_applyRotationX__4mMtxFPs);
    R(5) = gm_u8(R(31) + 840);
    R(3) = R(31) + 124;
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 30);
    R(4) = sp + 12;
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(5) = (uint32_t)gm_s16(R(30) + R(5));
    R(0) = R(0) - R(5);
    gm_set_u16(sp + 12, R(0));
    BL(0x80AB3454u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 32);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB3468u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AB3474u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 36;
    LFS(0, R(31) + 1124);
    STFS(sp + 36, 0);
    STFS(sp + 40, 1);
    STFS(sp + 44, 2);
    BL(0x80AB3498u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AB34A4u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AB34C0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, PSMTXConcat, applyRotationZ .. */
static void tgm_f34C0(GM_CTX) {
    I2_FN(0x80AB34C0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 24;
    NV_R(31, TGM_RO_4CA8);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 24, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 26, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 44;
    gm_set_u16(sp + 28, R(0));
    BL(0x80AB3520u, hle_fn_80064AF0);
    LFS(3, sp + 52);
    R(3) = R(30) + 124;
    LFS(2, sp + 48);
    LFS(1, sp + 44);
    BL(0x80AB3534u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 26);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80AB3548u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AB355Cu, hle_applyRotationX__4mMtxFPs);
    LFS(1, TGM_RO_4CE8);
    R(3) = sp + 104;
    LFS(2, TGM_RO_4CF4);
    FU(3) = FU(1);
    BL(0x80AB3570u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80AB3580u, PSMTXConcat_801C0540);
    R(0) = (uint32_t)gm_s16(R(30) + 1484);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AB3594u, hle_applyRotationX__4mMtxFPs);
    LFS(1, TGM_RO_4CE8);
    R(3) = sp + 56;
    LFS(2, TGM_RO_4CF8);
    FU(3) = FU(1);
    BL(0x80AB35A8u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80AB35B8u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 28);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB35CCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1468;
    R(4) = R(30) + 124;
    BL(0x80AB35D8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1468;
    LFS(1, R(30) + 1128);
    R(4) = sp + 32;
    LFS(0, R(30) + 1124);
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    BL(0x80AB35FCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1468;
    R(4) = 0;
    BL(0x80AB3608u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AB3620: (by use) calls breakdownSE, UnKnownScoreSet; 2 virtual / pointer calls */
static void tgm_f3620(GM_CTX) {
    I2_FN(0x80AB3620u);
    gptr sp = gm_frame_sp;
    NV_R(31, TGM_RO_4CA8);
    NV_R(30, TGM_BSS_BA18);
    NV_R(29, R(3));
    R(0) = gm_u8(TGM_BSS_BBB8);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, TGM_RO_4CE8);
        R(3) = TGM_BSS_BBC0;
        LFS(1, TGM_RO_4CF4);
        R(0) = 1;
        LFS(0, TGM_RO_4CF8);
        STFS(TGM_BSS_BBC0, 2);
        STFS(TGM_BSS_BBC4, 1);
        STFS(TGM_BSS_BBC8, 0);
        STFS(TGM_BSS_BBCC, 2);
        STFS(TGM_BSS_BBD0, 2);
        STFS(TGM_BSS_BBD4, 0);
        STFS(TGM_BSS_BBD8, 1);
        STFS(TGM_BSS_BBDC, 2);
        gm_set_u8(TGM_BSS_BBB8, R(0));
    }
    NV_R(28, 0x80430000u);
    R(5) = R(29) + 172;
    R(3) = gm_u32(D_80429F10);
    R(4) = gm_u32(R(3) + 344);
    BL(0x80AB36A8u, breakdownSE__11dEnemyMng_cFiRC7mVec3_c_800A7C60);
    R(4) = gm_u32(D_80429F10);
    R(3) = gm_u32(R(4) + 344);
    R(0) = R(3) + 1;
    gm_set_u32(R(4) + 344, R(0));
    R(3) = gm_u32(D_80429F10);
    R(5) = gm_u32(R(3) + 344);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 8);
    if (CR_BIT(ctx, 1)) {
        R(5) = 8;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0x80430000u;
        LFS(1, TGM_RO_4CE8);
        R(3) = gm_u32(D_8042A050);
        R(4) = R(29);
        LFS(2, TGM_RO_4CFC);
        BL(0x80AB36ECu, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
    }
    LFS(4, R(29) + AC_POS_X);
    R(5) = 0x43300000u;
    LFS(0, TGM_RO_4D00);
    LFS(5, TGM_RO_4CE8);
    FS(0, F(4) * F(0));
    gm_set_u32(sp + 16, R(5));
    { uint32_t ea_ = TGM_RO_4D08; FU(3) = ld64(base, ea_); }
    LFS(1, TGM_RO_4CEC);
    FU(2) = fctiw_bits(F(0), 1);
    LFS(0, TGM_RO_4CF4);
    STFS(R(29) + 268, 5);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(2)); }
    R(0) = gm_u32(sp + 12);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(1, F(4) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = gm_u16(R(29) + AC_ANGLE_X);
    R(0) = rotl32(R(0), 3) & 0x1u;
    FU(1) = FU(5);
    R(4) = cntlzw(R(0));
    R(3) = R(3) + 0x10000u;
    R(0) = R(3) - 8193;
    R(0) = R(0) & 0xFFFFu;
    R(4) = rotl32(R(4), 27) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0xBFFEu);
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        gm_set_u32(sp + 16, R(5));
        R(3) = D_8042C1A0;
        LFS(1, TGM_RO_4CF0);
        R(0) = gm_u8(R(3) + R(4));
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(5, F(0) - F(3));
    }
    LFS(0, TGM_RO_4CE8);
    R(0) = 1;
    gm_set_u8(R(29) + 1483, R(4));
    R(3) = R(29);
    R(4) = TGM_BSS_BB08;
    STFS(R(29) + AC_SPEED_X, 5);
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 0);
    gm_set_u8(R(29) + 912, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB37C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB37DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AB3800: (by use) calls getUnitType */
static void tgm_f3800(GM_CTX) {
    I2_FN(0x80AB3800u);
    R(7) = 0x80AD0000u;
    R(6) = 0x80B20000u;
    R(7) = TGM_RO_4CA8;
    R(0) = gm_u8(TGM_BSS_BBE0);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(2, TGM_RO_4CE8);
        R(4) = TGM_BSS_BBE8;
        LFS(1, TGM_RO_4D10);
        LFS(0, TGM_RO_4CEC);
        R(0) = 1;
        STFS(TGM_BSS_BBE8, 2);
        STFS(TGM_BSS_BBEC, 1);
        STFS(TGM_BSS_BBF0, 0);
        STFS(TGM_BSS_BBF4, 2);
        STFS(TGM_BSS_BBF8, 2);
        STFS(TGM_BSS_BBFC, 0);
        STFS(TGM_BSS_BC00, 1);
        STFS(TGM_BSS_BC04, 2);
        gm_set_u8(TGM_BSS_BBE0, R(0));
    }
    R(0) = gm_u8(R(3) + 1481);
    R(5) = TGM_BSS_BBE8;
    LFS(3, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(2, R(3) + AC_POS_Y);
    R(4) = R(5) + R(0);
    LFS(1, R(5) + R(0));
    LFS(0, R(4) + 4);
    FS(1, F(3) + F(1));
    R(3) = gm_u8(R(3) + 911);
    FS(2, F(2) + F(0));
    BL(0x80AB3894u, hle_getUnitType__5dBc_cFffUc);
    R(0) = R(3) & 0x803Du;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80AB38C0: (by use) calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, getUnitType */
static void tgm_f38C0(GM_CTX) {
    I2_FN(0x80AB38C0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(30, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(0) = R(4) - 16384;
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, TGM_RO_4D14);
    FS(1, F(0) * F(1));
    BL(0x80AB3904u, hle_CosFIdx__Q24nw4r4mathFf);
    R(3) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
    R(4) = sp + 8;
    FU(31) = FU(1);
    R(0) = R(3) - 16384;
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, TGM_RO_4D14);
    FS(1, F(0) * F(1));
    BL(0x80AB3928u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = gm_u8(R(30) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(3, R(30) + AC_POS_X);
        LFS(2, TGM_RO_4CF4);
        LFS(0, R(30) + AC_POS_Y);
        FS(4, F(2) * F(31));
        FS(2, F(2) * F(1));
        FS(1, F(3) - F(4));
        FS(2, F(0) + F(2));
    } else {
        R(3) = 0x80AD0000u;
        LFS(3, R(30) + AC_POS_X);
        LFS(2, TGM_RO_4CF4);
        LFS(0, R(30) + AC_POS_Y);
        FS(4, F(2) * F(31));
        FS(2, F(2) * F(1));
        FS(1, F(3) + F(4));
        FS(2, F(0) + F(2));
    }
    R(3) = gm_u8(R(30) + 911);
    BL(0x80AB3980u, hle_getUnitType__5dBc_cFffUc);
    R(0) = R(3) & 0x803Du;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x80AB39C0: (by use) no calls */
static void tgm_f39C0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 1481);
        R(4) = TGM_BSS_BA18;
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        LFS(0, R(4) + R(0));
        R(4) = R(4) + R(0);
        STFS(R(3) + AC_SPEED_X, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + AC_SPEED_Y, 0);
        return;
    }
    R(0) = gm_u8(R(3) + 1481);
    R(4) = TGM_BSS_BA18;
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(0, R(4) + R(0));
    R(4) = R(4) + R(0);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_X, 0);
    LFS(0, R(4) + 4);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80AB3A30: (by use) no calls */
static void tgm_f3A30(GM_CTX) {
    R(6) = 0x80B20000u;
    R(7) = 0x80AD0000u;
    R(6) = TGM_BSS_BA18;
    R(0) = gm_u8(TGM_BSS_BC08);
    R(7) = TGM_RO_4CA8;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, TGM_RO_4CE8);
        R(4) = TGM_BSS_BC10;
        LFS(1, TGM_RO_4CF8);
        R(0) = 1;
        LFS(0, TGM_RO_4CF4);
        STFS(TGM_BSS_BC10, 2);
        STFS(TGM_BSS_BC14, 1);
        STFS(TGM_BSS_BC18, 0);
        STFS(TGM_BSS_BC1C, 2);
        STFS(TGM_BSS_BC20, 2);
        STFS(TGM_BSS_BC24, 0);
        STFS(TGM_BSS_BC28, 1);
        STFS(TGM_BSS_BC2C, 2);
        gm_set_u8(TGM_BSS_BC08, R(0));
    }
    R(0) = gm_u8(TGM_BSS_BC30);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, TGM_RO_4CF4);
        R(4) = TGM_BSS_BC38;
        LFS(1, TGM_RO_4CE8);
        R(0) = 1;
        LFS(0, TGM_RO_4CF8);
        STFS(TGM_BSS_BC38, 2);
        STFS(TGM_BSS_BC3C, 1);
        STFS(TGM_BSS_BC40, 1);
        STFS(TGM_BSS_BC44, 2);
        STFS(TGM_BSS_BC48, 0);
        STFS(TGM_BSS_BC4C, 1);
        STFS(TGM_BSS_BC50, 1);
        STFS(TGM_BSS_BC54, 0);
        STFS(TGM_BSS_BC58, 0);
        STFS(TGM_BSS_BC5C, 1);
        STFS(TGM_BSS_BC60, 1);
        STFS(TGM_BSS_BC64, 0);
        STFS(TGM_BSS_BC68, 2);
        STFS(TGM_BSS_BC6C, 1);
        STFS(TGM_BSS_BC70, 1);
        STFS(TGM_BSS_BC74, 2);
        gm_set_u8(TGM_BSS_BC30, R(0));
    }
    R(4) = gm_u8(R(3) + 1481);
    R(5) = TGM_BSS_BC10;
    R(0) = gm_u8(R(3) + 1480);
    R(6) = TGM_BSS_BC38;
    R(8) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    LFS(3, R(3) + AC_POS_X);
    R(4) = R(5) + R(8);
    R(9) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    LFS(0, R(5) + R(8));
    R(0) = R(6) + R(9);
    LFS(2, R(3) + AC_POS_Y);
    R(5) = R(8) + R(9);
    LFS(1, R(4) + 4);
    FS(4, F(3) + F(0));
    R(4) = R(0) + R(8);
    LFS(3, R(6) + R(5));
    FS(2, F(2) + F(1));
    LFS(1, R(4) + 4);
    LFS(0, TGM_RO_4D18);
    FS(4, F(4) + F(3));
    R(0) = 4;
    FS(3, F(3) * F(0));
    FS(2, F(2) + F(1));
    R(3) = R(3) + 1516;
    FS(0, F(1) * F(0));
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(3) + 0, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 4, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 8, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 12, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 16, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 20, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 24, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 28, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 32, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 36, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 40, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 44, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 48, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 52, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 56, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 60, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 64, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 68, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 72, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 76, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 80, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 84, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 88, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 92, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 96, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 100, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 104, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 108, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 112, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 116, 2);
        FS(2, F(2) - F(0));
        STFS(R(3) + 120, 4);
        FS(4, F(4) - F(3));
        STFS(R(3) + 124, 2);
        FS(2, F(2) - F(0));
        R(3) = R(3) + 128;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80AB3C60: (by use) calls fn_801611C0 */
static void tgm_f3C60(GM_CTX) {
    I2_FN(0x80AB3C60u);
    gptr sp = gm_frame_sp;
    R(5) = TGM_RO_4CD8;
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 1482);
    R(0) = gm_u8(R(3) + 840);
    R(6) = R(4) ^ 0x1u;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(5) + R(4));
    R(5) = gm_u32(R(5) + R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(4) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    R(4) = R(3) + R(4);
    R(3) = R(3) + R(0);
    LFS(2, R(4) + 1520);
    LFS(0, R(3) + 1520);
    LFS(1, R(4) + 1516);
    FS(3, F(2) - F(0));
    LFS(0, R(3) + 1516);
    FS(2, F(1) - F(0));
    STFS(sp + 12, 3);
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    STFS(sp + 8, 2);
    if (!CR_BIT(ctx, 2)) {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
    }
    BL(0x80AB3CE0u, hle_fn_801611C0);
    gm_set_u16(R(31) + AC_ANGLE_X, R(3));
}

/* 0x80AB3D00: (by use) calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf */
static void tgm_f3D00(GM_CTX) {
    I2_FN(0x80AB3D00u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(31, TGM_RO_4CA8);
    NV_R(30, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(0) = R(4) + 16384;
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, TGM_RO_4D14);
    FS(1, F(0) * F(1));
    BL(0x80AB3D48u, hle_CosFIdx__Q24nw4r4mathFf);
    R(3) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
    R(4) = sp + 8;
    FU(31) = FU(1);
    R(0) = R(3) + 16384;
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, TGM_RO_4D14);
    FS(1, F(0) * F(1));
    BL(0x80AB3D6Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = gm_u8(R(30) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(2, TGM_RO_4CF8);
        LFS(0, TGM_RO_4CF4);
        FS(2, F(2) * F(31));
        FS(0, F(0) * F(1));
        STFS(R(30) + 356, 2);
        STFS(R(30) + 360, 0);
    } else {
        LFS(0, TGM_RO_4CF4);
        FS(2, F(0) * F(31));
        FS(0, F(0) * F(1));
        STFS(R(30) + 356, 2);
        STFS(R(30) + 360, 0);
    }
}

/* 0x80AB3DD0: (by use) calls getUnitType (r3: the vector it writes; r4: the object) */
static void tgm_f3DD0(GM_CTX) {
    I2_FN(0x80AB3DD0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80B20000u);
    R(5) = 0x80AD0000u;
    NV_R(30, TGM_BSS_BA18);
    NV_R(26, R(3));
    R(0) = gm_u8(TGM_BSS_BC78);
    NV_R(27, R(4));
    R(5) = TGM_RO_4CA8;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, TGM_RO_4CE8);
        R(3) = TGM_BSS_BC80;
        LFS(1, TGM_RO_4CF8);
        R(0) = 1;
        LFS(0, TGM_RO_4CF4);
        STFS(TGM_BSS_BC80, 2);
        STFS(TGM_BSS_BC84, 1);
        STFS(TGM_BSS_BC88, 0);
        STFS(TGM_BSS_BC8C, 2);
        STFS(TGM_BSS_BC90, 2);
        STFS(TGM_BSS_BC94, 0);
        STFS(TGM_BSS_BC98, 1);
        STFS(TGM_BSS_BC9C, 2);
        gm_set_u8(TGM_BSS_BC78, R(0));
    }
    R(6) = gm_u8(R(4) + 1482);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 1480);
        R(3) = TGM_RO_4D20;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, gm_u32(R(3) + R(0)));
    } else {
        R(0) = gm_u8(R(4) + 1480);
        R(3) = TGM_RO_4D20;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(3) + R(0));
        NV_R(28, (uint32_t)-(int32_t)R(0));
    }
    R(0) = rotl32(R(6), 2) & 0x3FCu;
    R(3) = TGM_RO_4CD8;
    R(0) = gm_u32(R(3) + R(0));
    NV_R(25, TGM_BSS_BC80);
    NV_R(29, gm_u8(R(4) + 1481));
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(3, R(4) + AC_SPEED_X);
    NV_R(31, R(4) + R(0));
    LFS(2, R(4) + AC_SPEED_Y);
    LFS(1, R(31) + 1516);
    R(0) = rotl32(R(29), 3) & 0xFFFFFFF8u;
    LFS(0, R(31) + 1520);
    R(3) = R(25) + R(0);
    FS(31, F(3) + F(1));
    LFS(1, R(25) + R(0));
    FS(30, F(2) + F(0));
    LFS(0, R(3) + 4);
    R(3) = gm_u8(R(4) + 911);
    FS(1, F(31) + F(1));
    FS(2, F(30) + F(0));
    BL(0x80AB3ED8u, hle_getUnitType__5dBc_cFffUc);
    R(0) = R(3) & 0x803Du;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(27) + 1481);
        R(3) = gm_u8(R(27) + 911);
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(4) = R(25) + R(0);
        LFS(1, R(25) + R(0));
        LFS(0, R(4) + 4);
        FS(1, F(31) - F(1));
        FS(2, F(30) - F(0));
        BL(0x80AB3F04u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(3) & 0x3Du;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(27) + 1481);
            R(0) = R(0) - R(28);
            R(0) = R(0) & 0x3u;
            gm_set_u8(R(27) + 1481, R(0));
        }
    } else {
        R(0) = gm_u8(R(27) + 1481);
        R(0) = R(0) + R(28);
        R(0) = R(0) & 0x3u;
        gm_set_u8(R(27) + 1481, R(0));
    }
    R(4) = gm_u8(R(27) + 1481);
    cr_cmp_u(ctx, 0, R(4), R(29));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(27) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(4), 3) & 0x7F8u;
            R(3) = TGM_BSS_BA18;
            LFS(0, R(3) + R(0));
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            STFS(R(27) + AC_SPEED_X, 0);
            R(3) = R(3) + R(0);
            LFS(0, R(3) + 4);
            STFS(R(27) + AC_SPEED_Y, 0);
        } else {
            R(0) = rotl32(R(4), 3) & 0x7F8u;
            R(3) = TGM_BSS_BA18;
            LFS(0, R(3) + R(0));
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            R(3) = R(3) + R(0);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(27) + AC_SPEED_X, 0);
            LFS(0, R(3) + 4);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(27) + AC_SPEED_Y, 0);
        }
    }
    LFS(3, R(27) + AC_SPEED_Y);
    LFS(2, R(31) + 1520);
    LFS(1, R(27) + AC_SPEED_X);
    LFS(0, R(31) + 1516);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(26) + 4, 2);
    STFS(R(26) + 0, 0);
    R(11) = sp + 48;
}

/* 0x80AB3FE0: (by use) 2 calls to the row's own */
static void tgm_f3FE0(GM_CTX) {
    I2_FN(0x80AB3FE0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 1482);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        R(4) = sp + 16;
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
        BL(0x80AB4010u, hle_fn_3_111270);
    } else {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        R(4) = sp + 8;
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        BL(0x80AB402Cu, hle_fn_3_111390);
    }
}

/* 0x80AB4040: (by use) no calls */
static void tgm_f4040(GM_CTX) {
    R(0) = 7;
    R(5) = R(3) + 2012;
    R(6) = R(3) + 2020;
    ctx->ctr = R(0);
    for (;;) {
        LFS(0, R(5) + 0);
        STFS(R(6) + 0, 0);
        LFS(0, R(5) + 4);
        STFS(R(6) + 4, 0);
        LFS(0, R(5) - 8);
        STFS(R(6) - 8, 0);
        LFS(0, R(5) - 4);
        STFS(R(6) - 4, 0);
        LFS(0, R(5) - 16);
        STFS(R(6) - 16, 0);
        LFS(0, R(5) - 12);
        STFS(R(6) - 12, 0);
        LFS(0, R(5) - 24);
        STFS(R(6) - 24, 0);
        LFS(0, R(5) - 20);
        STFS(R(6) - 20, 0);
        LFS(0, R(5) - 32);
        STFS(R(6) - 32, 0);
        LFS(0, R(5) - 28);
        STFS(R(6) - 28, 0);
        LFS(0, R(5) - 40);
        STFS(R(6) - 40, 0);
        LFS(0, R(5) - 36);
        STFS(R(6) - 36, 0);
        LFS(0, R(5) - 48);
        STFS(R(6) - 48, 0);
        LFS(0, R(5) - 44);
        STFS(R(6) - 44, 0);
        LFS(0, R(5) - 56);
        STFS(R(6) - 56, 0);
        LFS(0, R(5) - 52);
        R(5) = R(5) - 64;
        STFS(R(6) - 52, 0);
        R(6) = R(6) - 64;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    LFS(0, R(5) + 0);
    STFS(R(6) + 0, 0);
    LFS(0, R(5) + 4);
    STFS(R(6) + 4, 0);
    LFS(0, R(5) - 8);
    STFS(R(6) - 8, 0);
    LFS(0, R(5) - 4);
    STFS(R(6) - 4, 0);
    LFS(0, R(5) - 16);
    STFS(R(6) - 16, 0);
    LFS(0, R(5) - 12);
    STFS(R(6) - 12, 0);
    LFS(0, R(5) - 24);
    STFS(R(6) - 24, 0);
    LFS(0, R(5) - 20);
    STFS(R(6) - 20, 0);
    LFS(0, R(5) - 32);
    STFS(R(6) - 32, 0);
    LFS(0, R(5) - 28);
    STFS(R(6) - 28, 0);
    LFS(0, R(5) - 40);
    STFS(R(6) - 40, 0);
    LFS(0, R(5) - 36);
    STFS(R(6) - 36, 0);
    LFS(0, R(5) - 48);
    STFS(R(6) - 48, 0);
    LFS(0, R(5) - 44);
    STFS(R(6) - 44, 0);
    LFS(0, R(4) + 0);
    STFS(R(3) + 1516, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 1520, 0);
}

/* 0x80AB4160: (by use) no calls */
static void tgm_f4160(GM_CTX) {
    R(0) = 7;
    R(5) = R(3) + 1524;
    R(6) = R(3) + 1516;
    ctx->ctr = R(0);
    for (;;) {
        LFS(0, R(5) + 0);
        STFS(R(6) + 0, 0);
        LFS(0, R(5) + 4);
        STFS(R(6) + 4, 0);
        LFS(0, R(5) + 8);
        STFS(R(6) + 8, 0);
        LFS(0, R(5) + 12);
        STFS(R(6) + 12, 0);
        LFS(0, R(5) + 16);
        STFS(R(6) + 16, 0);
        LFS(0, R(5) + 20);
        STFS(R(6) + 20, 0);
        LFS(0, R(5) + 24);
        STFS(R(6) + 24, 0);
        LFS(0, R(5) + 28);
        STFS(R(6) + 28, 0);
        LFS(0, R(5) + 32);
        STFS(R(6) + 32, 0);
        LFS(0, R(5) + 36);
        STFS(R(6) + 36, 0);
        LFS(0, R(5) + 40);
        STFS(R(6) + 40, 0);
        LFS(0, R(5) + 44);
        STFS(R(6) + 44, 0);
        LFS(0, R(5) + 48);
        STFS(R(6) + 48, 0);
        LFS(0, R(5) + 52);
        STFS(R(6) + 52, 0);
        LFS(0, R(5) + 56);
        STFS(R(6) + 56, 0);
        LFS(0, R(5) + 60);
        R(5) = R(5) + 64;
        STFS(R(6) + 60, 0);
        R(6) = R(6) + 64;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    LFS(0, R(5) + 0);
    STFS(R(6) + 0, 0);
    LFS(0, R(5) + 4);
    STFS(R(6) + 4, 0);
    LFS(0, R(5) + 8);
    STFS(R(6) + 8, 0);
    LFS(0, R(5) + 12);
    STFS(R(6) + 12, 0);
    LFS(0, R(5) + 16);
    STFS(R(6) + 16, 0);
    LFS(0, R(5) + 20);
    STFS(R(6) + 20, 0);
    LFS(0, R(5) + 24);
    STFS(R(6) + 24, 0);
    LFS(0, R(5) + 28);
    STFS(R(6) + 28, 0);
    LFS(0, R(5) + 32);
    STFS(R(6) + 32, 0);
    LFS(0, R(5) + 36);
    STFS(R(6) + 36, 0);
    LFS(0, R(5) + 40);
    STFS(R(6) + 40, 0);
    LFS(0, R(5) + 44);
    STFS(R(6) + 44, 0);
    LFS(0, R(5) + 48);
    STFS(R(6) + 48, 0);
    LFS(0, R(5) + 52);
    STFS(R(6) + 52, 0);
    LFS(0, R(4) + 0);
    STFS(R(3) + 2020, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 2024, 0);
}

/* 0x80AB4280: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void tgm_CreateIceActors(GM_CTX) {
    I2_FN(0x80AB4280u);
    gptr sp = gm_frame_sp;
    NV_R(30, TGM_RO_4CA8);
    NV_R(29, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = sp + 168;
    BL(0x80AB42B8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(29) + AC_ANGLE_Y);
    R(3) = sp + 168;
    gm_set_u16(sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80AB42CCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u8(R(29) + 840);
    NV_R(31, TGM_RO_4CD0);
    R(5) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
    R(3) = sp + 168;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = sp + 20;
    R(0) = (uint32_t)gm_s16(R(31) + R(0));
    R(0) = R(0) - R(5);
    gm_set_u16(sp + 20, R(0));
    BL(0x80AB42F4u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(29) + AC_ANGLE_X);
    R(3) = sp + 168;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AB4308u, hle_applyRotationX__4mMtxFPs);
    R(5) = gm_u8(R(29) + 840);
    R(3) = sp + 168;
    R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
    R(4) = sp + 12;
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(5) = (uint32_t)gm_s16(R(31) + R(5));
    R(0) = R(0) - R(5);
    gm_set_u16(sp + 12, R(0));
    BL(0x80AB432Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(29) + AC_ANGLE_Z);
    R(3) = sp + 168;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB4340u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, TGM_RO_4CE8);
    R(3) = sp + 56;
    LFS(2, TGM_RO_4D28);
    FU(3) = FU(1);
    BL(0x80AB4354u, PSMTXTrans_801C0BD0);
    R(3) = sp + 168;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80AB4364u, PSMTXConcat_801C0540);
    R(3) = sp + 168;
    R(4) = sp + 40;
    BL(0x80AB4370u, hle_fn_8016F130);
    LFS(2, sp + 44);
    R(0) = 0;
    LFS(0, TGM_RO_4D2C);
    R(3) = R(29) + 1156;
    gm_set_u32(sp + 108, R(0));
    R(4) = sp + 104;
    LFS(1, TGM_RO_4D30);
    FS(2, F(2) - F(0));
    gm_set_u32(sp + 112, R(0));
    R(5) = 1;
    LFS(4, sp + 40);
    gm_set_u32(sp + 120, R(0));
    LFS(3, sp + 48);
    gm_set_u32(sp + 116, R(0));
    LFS(0, TGM_RO_4CE8);
    gm_set_u32(sp + 124, R(0));
    gm_set_u32(sp + 128, R(0));
    gm_set_u32(sp + 132, R(0));
    gm_set_u32(sp + 136, R(0));
    gm_set_u32(sp + 140, R(0));
    gm_set_u32(sp + 144, R(0));
    gm_set_u32(sp + 148, R(0));
    gm_set_u32(sp + 152, R(0));
    gm_set_u32(sp + 156, R(0));
    gm_set_u32(sp + 160, R(0));
    STFS(sp + 44, 2);
    gm_set_u32(sp + 104, R(0));
    STFS(sp + 108, 4);
    STFS(sp + 112, 2);
    STFS(sp + 116, 3);
    STFS(sp + 28, 1);
    STFS(sp + 32, 1);
    STFS(sp + 36, 1);
    STFS(sp + 120, 1);
    STFS(sp + 124, 1);
    STFS(sp + 128, 1);
    STFS(sp + 132, 0);
    STFS(sp + 136, 0);
    STFS(sp + 140, 0);
    STFS(sp + 144, 0);
    STFS(sp + 148, 0);
    STFS(sp + 152, 0);
    STFS(sp + 156, 0);
    STFS(sp + 160, 0);
    BL(0x80AB4424u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(30, R(3));
    R(3) = sp + 104;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80AB4440u, __destroy_arr_802DCA98);
    R(3) = R(30);
}

/* 0x80AB4460: (by use) calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf */
static void tgm_f4460(GM_CTX) {
    I2_FN(0x80AB4460u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B20000u;
    NV_R(31, TGM_RO_4CA8);
    NV_R(29, R(3));
    R(0) = gm_u8(TGM_BSS_BCA0);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(3, TGM_RO_4D34);
        R(4) = TGM_BSS_BCA8;
        LFS(2, TGM_RO_4D38);
        LFS(1, TGM_RO_4D28);
        R(0) = 1;
        LFS(0, TGM_RO_4D3C);
        STFS(TGM_BSS_BCA8, 3);
        STFS(TGM_BSS_BCAC, 2);
        STFS(TGM_BSS_BCB0, 1);
        STFS(TGM_BSS_BCB4, 2);
        STFS(TGM_BSS_BCB8, 3);
        STFS(TGM_BSS_BCBC, 0);
        STFS(TGM_BSS_BCC0, 1);
        STFS(TGM_BSS_BCC4, 0);
        gm_set_u8(TGM_BSS_BCA0, R(0));
    }
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, (uint32_t)gm_s16(R(3) + AC_ANGLE_X));
    } else {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = (uint32_t)-(int32_t)R(0);
        NV_R(30, (uint32_t)(int16_t)R(0));
    }
    gm_set_u16(sp + 10, R(30));
    R(3) = sp + 10;
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, TGM_RO_4D14);
    FS(1, F(0) * F(1));
    BL(0x80AB4514u, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, TGM_RO_4D14);
    FS(1, F(0) * F(1));
    BL(0x80AB4530u, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x80B20000u;
    R(3) = TGM_BSS_BCA8;
    LFS(10, TGM_BSS_BCA8);
    LFS(9, TGM_BSS_BCB0);
    LFS(5, TGM_BSS_BCB4);
    FS(12, F(31) * F(10));
    FS(2, F(31) * F(9));
    LFS(3, TGM_BSS_BCAC);
    FS(0, F(1) * F(5));
    LFS(8, TGM_BSS_BCB8);
    FS(11, F(1) * F(10));
    FS(10, F(31) * F(3));
    FS(2, F(2) - F(0));
    LFS(7, TGM_BSS_BCBC);
    FS(0, F(1) * F(3));
    LFS(4, TGM_BSS_BCC0);
    STFS(sp + 24, 2);
    F(3) = frsp(F(2));
    FS(2, F(11) + F(10));
    LFS(6, TGM_BSS_BCC4);
    FS(11, F(1) * F(9));
    FS(9, F(31) * F(5));
    STFS(sp + 20, 2);
    FS(0, F(12) - F(0));
    FS(10, F(31) * F(8));
    FS(11, F(11) + F(9));
    STFS(sp + 16, 0);
    FS(5, F(1) * F(7));
    FS(9, F(1) * F(8));
    STFS(sp + 28, 11);
    FS(8, F(31) * F(7));
    FS(10, F(10) - F(5));
    FS(7, F(31) * F(4));
    FS(5, F(1) * F(6));
    STFS(sp + 32, 10);
    FS(4, F(1) * F(4));
    FS(1, F(31) * F(6));
    FS(8, F(9) + F(8));
    FS(5, F(7) - F(5));
    FS(1, F(4) + F(1));
    STFS(sp + 36, 8);
    FU(8) = FU(0);
    FU(4) = FU(2);
    STFS(sp + 40, 5);
    cr_fcmp(ctx, 0, F(0), F(3));
    STFS(sp + 44, 1);
    if (CR_BIT(ctx, 0)) {
        FU(8) = FU(3);
    }
    LFS(3, sp + 32);
    cr_fcmp(ctx, 0, F(8), F(3));
    if (CR_BIT(ctx, 0)) {
        FU(8) = FU(3);
    }
    LFS(3, sp + 40);
    cr_fcmp(ctx, 0, F(8), F(3));
    if (CR_BIT(ctx, 0)) {
        FU(8) = FU(3);
    }
    LFS(1, sp + 24);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(1);
    }
    LFS(1, sp + 32);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(1);
    }
    LFS(1, sp + 40);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(0) = FU(1);
    }
    LFS(1, sp + 28);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(1);
    }
    LFS(1, sp + 36);
    cr_fcmp(ctx, 0, F(4), F(1));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(1);
    }
    LFS(1, sp + 44);
    cr_fcmp(ctx, 0, F(4), F(1));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(1);
    }
    LFS(1, sp + 28);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(2) = FU(1);
    }
    LFS(1, sp + 36);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(2) = FU(1);
    }
    LFS(1, sp + 44);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        FU(2) = FU(1);
    }
    FS(7, F(8) + F(0));
    LFS(6, TGM_RO_4D40);
    FS(1, F(4) - F(2));
    LFS(5, R(29) + AC_POS_Y);
    FS(3, F(8) - F(0));
    LFS(4, R(29) + AC_POS_Z);
    FS(7, F(6) * F(7));
    LFS(6, R(29) + AC_POS_X);
    FS(2, F(5) + F(2));
    STFS(R(29) + 1496, 4);
    LFS(0, TGM_RO_4D44);
    FS(4, F(6) + F(7));
    STFS(R(29) + 1492, 2);
    STFS(R(29) + 1488, 4);
    STFS(R(29) + 1500, 3);
    STFS(R(29) + 1504, 1);
    STFS(R(29) + 1508, 0);
}

/* 0x80AB4710: (by use) calls search */
static void tgm_f4710(GM_CTX) {
    I2_FN(0x80AB4710u);
    R(3) = 121;
    R(4) = 0;
    BL(0x80AB4728u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(1, TGM_RO_4CE8);
    } else {
        LFS(1, R(3) + 916);
    }
}

/* 0x80AB4750: (by use) calls ScoreSet, fn_800954D0, cvtSndObjctPos, startSound; 1 call to the row's own; 2 virtual / pointer calls */
static void tgm_f4750(GM_CTX) {
    I2_FN(0x80AB4750u);
    gptr sp = gm_frame_sp;
    NV_R(31, TGM_RO_4CA8);
    NV_R(28, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(4) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = 0x80430000u;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(4) = 0x80430000u;
    R(0) = cntlzw(R(0));
    LFS(2, D_8042CC8C);
    R(3) = gm_u32(D_8042A050);
    R(4) = R(28);
    LFS(1, TGM_RO_4CFC);
    NV_R(29, rotl32(R(0), 27) & 0xFFu);
    R(5) = 1;
    R(6) = 0;
    BL(0x80AB47BCu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(3) = R(28);
    BL(0x80AB47C4u, hle_fn_3_111690);
    LFS(2, TGM_RO_4D40);
    R(3) = R(28);
    LFS(0, R(28) + 1504);
    R(4) = sp + 24;
    LFS(3, R(28) + 1488);
    FS(2, F(2) * F(0));
    LFS(1, R(28) + 1492);
    LFS(0, TGM_RO_4D48);
    STFS(sp + 16, 3);
    FS(1, F(1) + F(2));
    STFS(sp + 24, 3);
    STFS(sp + 20, 1);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80AB4800u, hle_fn_800954D0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(28) + 172;
    BL(0x80AB4814u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80AB4828u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(4) = 0x80430000u;
    R(3) = 0x43300000u;
    R(4) = D_8042C1A0;
    LFS(3, TGM_RO_4CF0);
    R(5) = gm_u8(R(4) + R(29));
    R(0) = 1;
    LFS(0, TGM_RO_4CE8);
    R(4) = 0x80B20000u;
    R(5) = (uint32_t)(int8_t)R(5);
    gm_set_u32(sp + 40, R(3));
    R(3) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = TGM_RO_4D08; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(3));
    R(3) = R(28);
    R(4) = TGM_BSS_BB08;
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    gm_set_u8(R(28) + 1483, R(29));
    FS(1, F(1) - F(2));
    STFS(R(28) + AC_SPEED_Y, 3);
    STFS(R(28) + AC_SPEED_X, 1);
    STFS(R(28) + AC_SPEED_Z, 0);
    gm_set_u8(R(28) + 912, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB4890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB48A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AB48D0: initializeState_Walk (daEnTogeMet_c::StateID_Walk) */
static void tgm_initializeState_Walk(GM_CTX) {
    I2_FN(0x80AB48D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AB48F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = TGM_BSS_BA88;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB4910u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB492Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = TGM_BSS_BAC8;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB4944u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80B10000u;
            R(3) = R(31) + 1344;
            R(4) = TGM_DATA_B8BC;
            BL(0x80AB495Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(31) + 1412;
            R(4) = R(31) + 1348;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80AB4974u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1348;
            LFS(1, TGM_RO_4D4C);
            R(4) = R(31) + 1412;
            BL(0x80AB4988u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1412;
            LFS(1, TGM_RO_4CE4);
            BL(0x80AB4998u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
    }
    R(3) = R(31);
    BL(0x80AB49A0u, hle_fn_3_110BF0);
}

/* 0x80AB49C0: finalizeState_Walk (daEnTogeMet_c::StateID_Walk) */
static void tgm_finalizeState_Walk(GM_CTX) {
}

/* 0x80AB49D0: executeState_Walk (daEnTogeMet_c::StateID_Walk) */
static void tgm_executeState_Walk(GM_CTX) {
    I2_FN(0x80AB49D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, TGM_RO_4CA8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AB4A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(30) + AC_POS_X);
    R(3) = R(30);
    LFS(1, R(30) + 1772);
    LFS(0, R(30) + 1776);
    STFS(R(30) + AC_POS_X, 1);
    STFS(R(30) + AC_POS_Y, 0);
    BL(0x80AB4A28u, hle_fn_3_110E90);
    R(3) = R(30);
    BL(0x80AB4A30u, hle_fn_3_110F30);
    LFS(2, R(30) + 2028);
    LFS(0, TGM_RO_4D58);
    FU(1) = FU(2) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(30) + AC_POS_X);
        LFS(0, TGM_RO_4CE8);
        FS(1, F(1) - F(31));
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = TGM_BSS_BAC8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB4A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB4A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(0) = 0;
        gm_set_u32(sp + 8, R(0));
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x80AB4AA8u, hle_fn_3_110350);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(sp + 8);
            R(3) = R(30);
            BL(0x80AB4ABCu, hle_fn_3_111980);
        } else {
            R(3) = R(30);
            BL(0x80AB4AC8u, hle_fn_3_110AF0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80AB4AD8u, hle_fn_3_110850);
            } else {
                R(4) = R(30);
                R(3) = sp + 16;
                BL(0x80AB4AE8u, hle_fn_3_111000);
                R(3) = R(30);
                R(4) = sp + 16;
                BL(0x80AB4AF4u, hle_fn_3_111210);
                R(0) = gm_u8(R(30) + 1482);
                R(5) = TGM_RO_4D50;
                R(3) = 1;
                R(4) = 0;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(5) + R(0));
                R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                R(5) = R(30) + R(0);
                LFS(1, R(5) + 1516);
                LFS(2, R(5) + 1520);
                BL(0x80AB4B20u, fn_80076630);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(4) = 0x80B20000u;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = TGM_BSS_BA88;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AB4B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x80AB4B70: initializeState_Turn (daEnTogeMet_c::StateID_Turn) */
static void tgm_initializeState_Turn(GM_CTX) {
}

/* 0x80AB4B80: finalizeState_Turn (daEnTogeMet_c::StateID_Turn) */
static void tgm_finalizeState_Turn(GM_CTX) {
    R(4) = gm_u8(R(3) + 1482);
    R(0) = gm_u8(R(3) + 840);
    R(4) = R(4) ^ 0x1u;
    gm_set_u8(R(3) + 1482, R(4));
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80AB4BA0: executeState_Turn (daEnTogeMet_c::StateID_Turn) */
static void tgm_executeState_Turn(GM_CTX) {
    I2_FN(0x80AB4BA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AB4BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(31) + 258;
    R(0) = R(0) ^ 0x1u;
    R(5) = 1024;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80AB4BECu, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = TGM_BSS_BA48;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB4C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB4C24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB4C40: initializeState_WindTurn (daEnTogeMet_c::StateID_WindTurn) */
static void tgm_initializeState_WindTurn(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80AB4C50: finalizeState_WindTurn (daEnTogeMet_c::StateID_WindTurn) */
static void tgm_finalizeState_WindTurn(GM_CTX) {
}

/* 0x80AB4C60: executeState_WindTurn (daEnTogeMet_c::StateID_WindTurn) */
static void tgm_executeState_WindTurn(GM_CTX) {
    I2_FN(0x80AB4C60u);
    int skip_80AB4CEC = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AB4C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80AB4CEC = 1;
        if (!skip_80AB4CEC) {
            return;
        }
    }
    if (!skip_80AB4CEC) {
        R(0) = gm_u8(R(31) + 840);
        R(4) = D_8042C1A4;
        R(3) = R(31) + 258;
        R(0) = R(0) ^ 0x1u;
        R(5) = 1024;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
        BL(0x80AB4CC4u, hle_SmoothRotation__FPsss);
        LFS(1, R(31) + 2028);
        R(3) = 0x80AD0000u;
        LFS(0, TGM_RO_4D5C);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(31) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 1024;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80AB4D0Cu, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = TGM_BSS_BA48;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB4D30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB4D44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB4D60: initializeState_Ice (vtable + 0x1FC) */
static void tgm_initializeState_Ice(GM_CTX) {
    I2_FN(0x80AB4D60u);
    NV_R(31, R(3));
    BL(0x80AB4D78u, hle_ice_Begin__5dEn_cFv);
    R(0) = 1;
    gm_set_u32(R(31) + 1512, R(0));
}

/* 0x80AB4DA0: finalizeState_Ice (vtable + 0x204) */
static void tgm_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x80AB4DB0: executeState_Ice (vtable + 0x200) */
static void tgm_executeState_Ice(GM_CTX) {
    I2_FN(0x80AB4DB0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1512);
    NV_R(27, R(3));
    NV_R(29, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB4DDCu, hle_fn_801625B0);
        NV_R(28, R(3));
        NV_R(30, 0x80370000u);
        NV_R(31, 0);
        for (;;) {                                  /* (entered at its test) */
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(0) = gm_u16(R(28) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0x19Bu);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                NV_R(29, R(28));
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AB4E10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = D_803759B8;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AB4E24u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    gm_set_u32(R(27) + 1512, R(31));
                }
            }
            R(3) = R(28);
            BL(0x80AB4E40u, hle_fn_801625D0);
            NV_R(28, R(3));
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(27) + 1512);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            BL(0x80AB4E68u, hle_fn_3_110AF0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(4) = 0x80AD0000u;
                R(5) = 0x80AD0000u;
                LFS(1, TGM_RO_4CE8);
                LFS(2, TGM_RO_4CFC);
                R(4) = R(27);
                R(3) = gm_u32(D_8042A050);
                R(5) = 1;
                BL(0x80AB4E94u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
                R(3) = 2;
                BL(0x80AB4E9Cu, rndInt__8dGameComFUl_800B2EE0);
                R(4) = R(3);
                R(3) = R(29);
                R(5) = -1;
                BL(0x80AB4EACu, fn_8011EB00);
            }
        }
    }
    R(3) = R(27);
    BL(0x80AB4EB4u, hle_ice_Execute__5dEn_cFv);
    R(11) = sp + 32;
}

/* 0x80AB4ED0: initializeState_DieFall (vtable + 0x178) */
static void tgm_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80AB4ED0u);
    NV_R(31, 0);
    NV_R(30, TGM_RO_4CA8);
    NV_R(29, R(3));
    gm_set_u8(R(3) + 1074, R(31));
    R(3) = R(3) + 328;
    BL(0x80AB4F04u, hle_removeFromList__13ActivePhysicsFv);
    R(5) = gm_u32(R(29) + 1064);
    LFS(1, TGM_RO_4CE8);
    R(0) = gm_u8(R(29) + 1072);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    LFS(0, R(29) + 1048);
    LFS(2, R(29) + 1044);
    LFS(3, R(29) + 1052);
    LFS(4, R(29) + 1056);
    R(6) = gm_u8(R(29) + 1073);
    gm_set_u32(R(29) + 628, R(31));
    R(6) = (uint32_t)(int8_t)R(6);
    gm_set_u8(R(29) + 1483, R(0));
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    STFS(R(29) + 244, 1);
    STFS(R(29) + 248, 3);
    STFS(R(29) + 252, 1);
    STFS(R(29) + 284, 1);
    STFS(R(29) + 276, 4);
    gm_set_u16(R(29) + 1484, R(31));
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_u(ctx, 0, R(6), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, D_8042CC88);
            R(3) = gm_u32(D_8042A050);
            R(4) = R(29);
            LFS(2, D_8042CC8C);
            BL(0x80AB4F84u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 50);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                LFS(2, TGM_RO_4CFC);
                R(3) = gm_u32(D_8042A050);
                R(4) = R(29);
                BL(0x80AB4FA4u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
        R(3) = R(29);
        R(4) = 17;
        R(5) = -1;
        BL(0x80AB4FB4u, fn_80065480);
    }
    R(0) = gm_u8(R(29) + 913);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(0, TGM_RO_4D60);
        STFS(R(29) + AC_POS_Z, 0);
    } else {
        LFS(0, TGM_RO_4D64);
        STFS(R(29) + AC_POS_Z, 0);
    }
}

/* 0x80AB4FF0: finalizeState_DieFall (vtable + 0x180) */
static void tgm_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80AB5000: executeState_DieFall (vtable + 0x17C) */
static void tgm_executeState_DieFall(GM_CTX) {
    I2_FN(0x80AB5000u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 840);
    R(0) = gm_u8(R(3) + 1113);
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(5) = (uint32_t)gm_s16(R(3) + 1484);
        R(0) = (uint32_t)gm_s16(D_8042C2DC);
        R(0) = R(5) + R(0);
        gm_set_u16(R(3) + 1484, R(0));
    } else {
        R(4) = 0x80430000u;
        R(0) = (uint32_t)gm_s16(R(3) + 1484);
        R(4) = (uint32_t)gm_s16(D_8042C2DC);
        R(0) = R(0) - R(4);
        gm_set_u16(R(3) + 1484, R(0));
    }
    R(0) = gm_u8(R(3) + 1113);
    R(4) = TGM_RO_4D68;
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = R(5) + R(0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    R(3) = R(31);
    BL(0x80AB5078u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AB5080u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, TGM_RO_4CE4);
    R(4) = R(31) + 172;
    BL(0x80AB5094u, hle_DoStuffAndMarkDead);
}

/* 0x80AB50B0: initializeState_DieBreak (daEnTogeMet_c::StateID_DieBreak) */
static void tgm_initializeState_DieBreak(GM_CTX) {
    I2_FN(0x80AB50B0u);
    NV_R(31, TGM_RO_4CA8);
    NV_R(30, R(3));
    R(3) = R(3) + 328;
    BL(0x80AB50D8u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = gm_u8(R(30) + 913);
    R(3) = 0;
    LFS(2, TGM_RO_4CE8);
    LFS(1, TGM_RO_4D6C);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, TGM_RO_4D70);
    gm_set_u32(R(30) + 628, R(3));
    STFS(R(30) + 244, 2);
    STFS(R(30) + 248, 1);
    STFS(R(30) + 252, 2);
    STFS(R(30) + 284, 2);
    STFS(R(30) + 276, 0);
    gm_set_u16(R(30) + 1484, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(0, TGM_RO_4D60);
        STFS(R(30) + AC_POS_Z, 0);
    } else {
        LFS(0, TGM_RO_4D64);
        STFS(R(30) + AC_POS_Z, 0);
    }
}

/* 0x80AB5140: finalizeState_DieBreak (daEnTogeMet_c::StateID_DieBreak) */
static void tgm_finalizeState_DieBreak(GM_CTX) {
}

/* 0x80AB5150: executeState_DieBreak (daEnTogeMet_c::StateID_DieBreak) */
static void tgm_executeState_DieBreak(GM_CTX) {
    I2_FN(0x80AB5150u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 840);
    R(0) = gm_u8(R(3) + 1113);
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(5) = (uint32_t)gm_s16(R(3) + 1484);
        R(0) = (uint32_t)gm_s16(D_8042C2DC);
        R(0) = R(5) + R(0);
        gm_set_u16(R(3) + 1484, R(0));
    } else {
        R(4) = 0x80430000u;
        R(0) = (uint32_t)gm_s16(R(3) + 1484);
        R(4) = (uint32_t)gm_s16(D_8042C2DC);
        R(0) = R(0) - R(4);
        gm_set_u16(R(3) + 1484, R(0));
    }
    R(3) = R(31);
    BL(0x80AB51A8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AB51B0u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 1113);
    R(3) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(5) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = TGM_RO_4D74;
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(31);
    LFS(1, TGM_RO_4CE4);
    R(4) = R(31) + 172;
    R(0) = R(5) + R(0);
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    BL(0x80AB51E4u, hle_DoStuffAndMarkDead);
}

/* 0x80AB5200: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void tgm_vf5C(GM_CTX) {
    hle_fn_3_110580(ctx, base); return;
}

/* 0x80AB5210: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void tgm_vf230(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1412;
    LFS(1, TGM_RO_4CE8);
    hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base); return;
}

/* 0x80AB5220: vf224 (vtable + 0x224) (dEn_c's slot: _vf224) */
static void tgm_vf224(GM_CTX) {
}

/* 0x80AB5230: vf25C (vtable + 0x25C) (dEn_c's slot: _vf25C) */
static void tgm_vf25C(GM_CTX) {
}

/* 0x80AB5240: isQuakeDamage (vtable + 0x150) */
static void tgm_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x80AB5250: hitCallback_Slip (vtable + 0x104) */
static void tgm_hitCallback_Slip(GM_CTX) {
    I2_FN(0x80AB5250u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x80AB5264u, fn_80097B90);
    R(3) = 1;
}

/* 0x80AB5280: hitCallback_Fire (vtable + 0x130) */
static void tgm_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80AB5280u);
    BL(0x80AB5290u, fn_80097E50);
    R(3) = 1;
}

/* 0x80AB52B0: hitCallback_Spin (vtable + 0x10C) */
static void tgm_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80AB52C0: hitCallback_HipAttk (vtable + 0x118) */
static void tgm_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80AB52D0: dtor (vtable + 0x48) */
static void tgm_dtor(GM_CTX) {
    I2_FN(0x80AB52D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x809A0000u;
        R(5) = 8;
        R(4) = D_809A2F20;
        R(6) = 64;
        R(3) = R(3) + 1516;
        BL(0x80AB530Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1468;
        R(4) = -1;
        BL(0x80AB5318u, hle_fn_8016A340);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB5328u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80AB5334u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AB5340u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AB534Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AB535Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AB5380: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, togemet_static_init_b5380: static initialiser of daEnTogeMet_c: the sFStateID_c states (vtable 0x80B0BD30, functions from 0x80B0BB70) Walk 0x80B1BA48, Turn 0x80B1BA88, WindTurn 0x80B1BAC8, DieBreak 0x80B1BB08, then the sFStateVirtualID_c Ice 0x80B1BB44 and DieFall 0x80B1BB84 (vtable 0x80B0BCFC, bases from fn_3_112BA0 / fn_3_112B90), each named (0x80B0BC48..) and registered for destruction) */
static void tgm_staticInit(GM_CTX) {
    I2_FN(0x80AB5380u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, TGM_PROFILE);
    R(3) = TGM_RO_4CA8;
    NV_R(28, TGM_BSS_BA18);
    R(7) = TGM_PTMF;
    R(6) = TGM_PTMF + 12;
    R(5) = TGM_PTMF + 24;
    LFS(2, TGM_RO_4D5C);
    NV_R(27, TGM_BSS_BA18);
    LFS(1, TGM_RO_4CE8);
    LFS(0, TGM_RO_4D78);
    R(4) = TGM_STR_WALK;
    NV_R(26, gm_u32(TGM_PTMF));
    R(3) = TGM_BSS_BA48;
    R(12) = gm_u32(TGM_PTMF + 4);
    R(11) = gm_u32(TGM_PTMF + 8);
    R(10) = gm_u32(TGM_PTMF + 12);
    R(9) = gm_u32(TGM_PTMF + 16);
    R(8) = gm_u32(TGM_PTMF + 20);
    R(7) = gm_u32(TGM_PTMF + 24);
    R(6) = gm_u32(TGM_PTMF + 28);
    R(0) = gm_u32(TGM_PTMF + 32);
    STFS(TGM_BSS_BA18, 2);
    STFS(TGM_BSS_BA1C, 1);
    STFS(TGM_BSS_BA20, 1);
    STFS(TGM_BSS_BA24, 2);
    STFS(TGM_BSS_BA28, 0);
    STFS(TGM_BSS_BA2C, 1);
    STFS(TGM_BSS_BA30, 1);
    STFS(TGM_BSS_BA34, 0);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80AB543Cu, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B10000u);
    R(3) = TGM_BSS_BA48;
    NV_R(26, gm_u32(sp + 212));
    NV_R(31, TGM_DATA_BD30);
    R(12) = gm_u32(sp + 216);
    NV_R(30, 0x80AB0000u);
    R(11) = gm_u32(sp + 220);
    R(4) = D_80AB58A0;
    R(10) = gm_u32(sp + 200);
    R(5) = TGM_BSS_BA38;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(TGM_BSS_BA48, R(31));
    gm_set_u32(TGM_BSS_BA54, R(26));
    gm_set_u32(TGM_BSS_BA58, R(12));
    gm_set_u32(TGM_BSS_BA5C, R(11));
    gm_set_u32(TGM_BSS_BA60, R(10));
    gm_set_u32(TGM_BSS_BA64, R(9));
    gm_set_u32(TGM_BSS_BA68, R(8));
    gm_set_u32(TGM_BSS_BA6C, R(7));
    gm_set_u32(TGM_BSS_BA70, R(6));
    gm_set_u32(TGM_BSS_BA74, R(0));
    BL(0x80AB54A4u, __register_global_object_809A2E40);
    R(3) = TGM_PTMF + 36;
    R(6) = TGM_PTMF + 48;
    R(5) = TGM_PTMF + 60;
    NV_R(26, gm_u32(TGM_PTMF + 36));
    R(12) = gm_u32(TGM_PTMF + 40);
    R(4) = TGM_STR_TURN;
    R(11) = gm_u32(TGM_PTMF + 44);
    R(3) = TGM_BSS_BA88;
    R(10) = gm_u32(TGM_PTMF + 48);
    R(9) = gm_u32(TGM_PTMF + 52);
    R(8) = gm_u32(TGM_PTMF + 56);
    R(7) = gm_u32(TGM_PTMF + 60);
    R(6) = gm_u32(TGM_PTMF + 64);
    R(0) = gm_u32(TGM_PTMF + 68);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80AB5504u, hle___ct__12dStateBase_cFPCc);
    R(3) = TGM_BSS_BA88;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80AB58A0;
    R(11) = gm_u32(sp + 184);
    R(5) = TGM_BSS_BA78;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(TGM_BSS_BA88, R(31));
    gm_set_u32(TGM_BSS_BA94, R(26));
    gm_set_u32(TGM_BSS_BA98, R(12));
    gm_set_u32(TGM_BSS_BA9C, R(11));
    gm_set_u32(TGM_BSS_BAA0, R(10));
    gm_set_u32(TGM_BSS_BAA4, R(9));
    gm_set_u32(TGM_BSS_BAA8, R(8));
    gm_set_u32(TGM_BSS_BAAC, R(7));
    gm_set_u32(TGM_BSS_BAB0, R(6));
    gm_set_u32(TGM_BSS_BAB4, R(0));
    BL(0x80AB5560u, __register_global_object_809A2E40);
    R(3) = TGM_PTMF + 72;
    R(6) = TGM_PTMF + 84;
    R(5) = TGM_PTMF + 96;
    NV_R(26, gm_u32(TGM_PTMF + 72));
    R(12) = gm_u32(TGM_PTMF + 76);
    R(4) = TGM_STR_WINDTURN;
    R(11) = gm_u32(TGM_PTMF + 80);
    R(3) = TGM_BSS_BAC8;
    R(10) = gm_u32(TGM_PTMF + 84);
    R(9) = gm_u32(TGM_PTMF + 88);
    R(8) = gm_u32(TGM_PTMF + 92);
    R(7) = gm_u32(TGM_PTMF + 96);
    R(6) = gm_u32(TGM_PTMF + 100);
    R(0) = gm_u32(TGM_PTMF + 104);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AB55C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = TGM_BSS_BAC8;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80AB58A0;
    R(11) = gm_u32(sp + 148);
    R(5) = TGM_BSS_BAB8;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(TGM_BSS_BAC8, R(31));
    gm_set_u32(TGM_BSS_BAD4, R(26));
    gm_set_u32(TGM_BSS_BAD8, R(12));
    gm_set_u32(TGM_BSS_BADC, R(11));
    gm_set_u32(TGM_BSS_BAE0, R(10));
    gm_set_u32(TGM_BSS_BAE4, R(9));
    gm_set_u32(TGM_BSS_BAE8, R(8));
    gm_set_u32(TGM_BSS_BAEC, R(7));
    gm_set_u32(TGM_BSS_BAF0, R(6));
    gm_set_u32(TGM_BSS_BAF4, R(0));
    BL(0x80AB561Cu, __register_global_object_809A2E40);
    R(3) = TGM_PTMF + 108;
    R(6) = TGM_PTMF + 120;
    R(5) = TGM_PTMF + 132;
    NV_R(26, gm_u32(TGM_PTMF + 108));
    R(12) = gm_u32(TGM_PTMF + 112);
    R(4) = TGM_STR_DIEBREAK;
    R(11) = gm_u32(TGM_PTMF + 116);
    R(3) = TGM_BSS_BB08;
    R(10) = gm_u32(TGM_PTMF + 120);
    R(9) = gm_u32(TGM_PTMF + 124);
    R(8) = gm_u32(TGM_PTMF + 128);
    R(7) = gm_u32(TGM_PTMF + 132);
    R(6) = gm_u32(TGM_PTMF + 136);
    R(0) = gm_u32(TGM_PTMF + 140);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AB567Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = TGM_BSS_BB08;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AB58A0;
    R(11) = gm_u32(sp + 112);
    R(5) = TGM_BSS_BAF8;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(TGM_BSS_BB08, R(31));
    gm_set_u32(TGM_BSS_BB14, R(26));
    gm_set_u32(TGM_BSS_BB18, R(12));
    gm_set_u32(TGM_BSS_BB1C, R(11));
    gm_set_u32(TGM_BSS_BB20, R(10));
    gm_set_u32(TGM_BSS_BB24, R(9));
    gm_set_u32(TGM_BSS_BB28, R(8));
    gm_set_u32(TGM_BSS_BB2C, R(7));
    gm_set_u32(TGM_BSS_BB30, R(6));
    gm_set_u32(TGM_BSS_BB34, R(0));
    BL(0x80AB56D8u, __register_global_object_809A2E40);
    R(5) = TGM_DATA_BC00;
    R(4) = TGM_DATA_BC0C;
    R(3) = TGM_DATA_BC18;
    R(11) = gm_u32(TGM_DATA_BC00);
    R(10) = gm_u32(TGM_DATA_BC04);
    NV_R(27, TGM_STR_ICE);
    R(9) = gm_u32(TGM_DATA_BC08);
    R(8) = gm_u32(TGM_DATA_BC0C);
    R(7) = gm_u32(TGM_DATA_BC10);
    R(6) = gm_u32(TGM_DATA_BC14);
    R(5) = gm_u32(TGM_DATA_BC18);
    R(4) = gm_u32(TGM_DATA_BC1C);
    R(0) = gm_u32(TGM_DATA_BC20);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AB5734u, hle_fn_3_112BA0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = TGM_BSS_BB44;
    BL(0x80AB5744u, hle___ct__12dStateBase_cFPCc);
    R(3) = TGM_BSS_BB44;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, TGM_DATA_BCFC);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80AB0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80AB5900;
    R(8) = gm_u32(sp + 64);
    R(5) = TGM_BSS_BB38;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(TGM_BSS_BB50, R(27));
    gm_set_u32(TGM_BSS_BB54, R(12));
    gm_set_u32(TGM_BSS_BB58, R(11));
    gm_set_u32(TGM_BSS_BB5C, R(10));
    gm_set_u32(TGM_BSS_BB60, R(9));
    gm_set_u32(TGM_BSS_BB64, R(8));
    gm_set_u32(TGM_BSS_BB68, R(7));
    gm_set_u32(TGM_BSS_BB6C, R(6));
    gm_set_u32(TGM_BSS_BB70, R(0));
    gm_set_u32(TGM_BSS_BB44, R(30));
    gm_set_u32(TGM_BSS_BB74, R(26));
    BL(0x80AB57B0u, __register_global_object_809A2E40);
    R(5) = TGM_DATA_BC24;
    R(4) = TGM_DATA_BC30;
    R(3) = TGM_DATA_BC3C;
    R(11) = gm_u32(TGM_DATA_BC24);
    R(10) = gm_u32(TGM_DATA_BC28);
    NV_R(27, TGM_STR_DIEFALL);
    R(9) = gm_u32(TGM_DATA_BC2C);
    R(8) = gm_u32(TGM_DATA_BC30);
    R(7) = gm_u32(TGM_DATA_BC34);
    R(6) = gm_u32(TGM_DATA_BC38);
    R(5) = gm_u32(TGM_DATA_BC3C);
    R(4) = gm_u32(TGM_DATA_BC40);
    R(0) = gm_u32(TGM_DATA_BC44);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AB580Cu, hle_fn_3_112B90);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = TGM_BSS_BB84;
    BL(0x80AB581Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = TGM_BSS_BB84;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80AB5900;
    R(11) = gm_u32(sp + 40);
    R(5) = TGM_BSS_BB78;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(TGM_BSS_BB90, R(27));
    gm_set_u32(TGM_BSS_BB94, R(12));
    gm_set_u32(TGM_BSS_BB98, R(11));
    gm_set_u32(TGM_BSS_BB9C, R(10));
    gm_set_u32(TGM_BSS_BBA0, R(9));
    gm_set_u32(TGM_BSS_BBA4, R(8));
    gm_set_u32(TGM_BSS_BBA8, R(7));
    gm_set_u32(TGM_BSS_BBAC, R(6));
    gm_set_u32(TGM_BSS_BBB0, R(0));
    gm_set_u32(TGM_BSS_BB84, R(30));
    gm_set_u32(TGM_BSS_BBB4, R(29));
    BL(0x80AB587Cu, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80AB5960: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, togemet_base_state_diefall_b5960: returns dEn_c::StateID_DieFall 0x80357BF4, the base of daEnTogeMet_c::StateID_DieFall) */
static void tgm_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80AB5970: a state's base StateID (sFStateVirtualID_c: returns lbl_80358004, 0x80358004) - (gm_en_enemies.c, togemet_base_state_ice_b5970: returns the state at 0x80358004 (dEn_c's ice state), the base of daEnTogeMet_c::StateID_Ice) */
static void tgm_superID_Ice(GM_CTX) {
    R(3) = D_80358004;
}

/* ================================================================== daEnTogeTekkyu_c (tt, linked 0x80AB5C60-0x80AB73BF) */

/* 0x80AB5C60: the profile's build (EN_TOGETEKKYU): new daEnTogeTekkyu_c, its constructor inlined */
static void tt_build(GM_CTX) {
    I2_FN(0x80AB5C60u);
    R(3) = 1688;
    BL(0x80AB5C80u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB5C90u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1316;
        R(4) = TT_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AB5CA4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80AB5CB4u, hle_fn_8016A2F0);
        NV_R(29, R(30) + 1372);
        R(0) = 1;
        gm_set_u8(R(30) + 1366, R(0));
        R(3) = R(29);
        BL(0x80AB5CC8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(29) + 276, R(31));
        R(4) = D_8032989C;
        R(3) = R(29);
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(4));
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB5D00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
}

/* 0x80AB5D20: create (vtable + 0x8) */
static void tt_create(GM_CTX) {
    I2_FN(0x80AB5D20u);
    gptr sp = gm_frame_sp;
    int skip_80AB5E44 = 0;
    int skip_80AB5E48 = 0;
    int skip_80AB5ECC = 0;
    int skip_80AB5EE4 = 0;
    NV_R(28, 0x80B20000u);
    NV_R(29, 0x80AD0000u);
    NV_R(27, R(3));
    NV_R(28, TT_BSS_BCC8);
    NV_R(29, TT_RO_4D80);
    BL(0x80AB5D4Cu, hle_fn_3_113210);
    R(3) = R(27);
    BL(0x80AB5D54u, hle_fn_3_113130);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27);
        BL(0x80AB5D74u, hle_fn_3_113280);
        R(3) = 0x80430000u;
        LFS(5, TT_RO_4DF8);
        LFS(0, D_8042BB08);
        R(4) = 0x80430000u;
        LFS(1, TT_RO_4DFC);
        NV_R(30, 0);
        LFS(4, D_8042BB0C);
        R(4) = R(27);
        FS(3, F(1) + F(0));
        LFS(0, TT_RO_4E08);
        LFS(2, TT_RO_4E00);
        R(3) = R(27) + 328;
        LFS(1, TT_RO_4E04);
        R(5) = TT_RO_4DB0;
        gm_set_u16(R(27) + AC_ANGLE_Y, R(30));
        STFS(R(27) + AC_SCALE_X, 5);
        STFS(R(27) + AC_SCALE_Y, 5);
        STFS(R(27) + AC_SCALE_Z, 5);
        STFS(sp + 8, 4);
        STFS(sp + 12, 4);
        STFS(sp + 16, 3);
        STFS(sp + 20, 3);
        STFS(R(27) + 800, 2);
        STFS(R(27) + 804, 1);
        STFS(R(27) + 792, 0);
        STFS(R(27) + 796, 0);
        STFS(R(27) + 824, 4);
        STFS(R(27) + 828, 4);
        STFS(R(27) + 832, 3);
        STFS(R(27) + 836, 3);
        BL(0x80AB5DF0u, hle_ActivePhysics_InitWithStruct);
        NV_R(31, 1);
        gm_set_u8(R(27) + 486, R(31));
        R(3) = R(27) + 328;
        BL(0x80AB5E00u, hle_ActivePhysics_AddToList);
        R(4) = R(27);
        R(3) = R(27) + 492;
        R(5) = TT_RO_4D90;
        R(6) = TT_RO_4D80;
        R(7) = TT_RO_4DA0;
        BL(0x80AB5E18u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(3) = R(27) + 492;
        BL(0x80AB5E20u, checkFootEnm__5dBc_cFv_80072BC0);
        R(3) = R(27) + 492;
        BL(0x80AB5E28u, isFoot__5dBc_cFv_80070CB0);
        gm_set_u32(R(27) + 1360, R(3));
        R(3) = R(27) + 492;
        BL(0x80AB5E34u, isFoot__5dBc_cFv_80070CB0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80AB5E44 = 1;
        if (!skip_80AB5E44) {
            gm_set_u8(R(27) + 1364, R(30));
            skip_80AB5E48 = 1;
        }
    }
    if (!skip_80AB5E44 && !skip_80AB5E48) {
        R(3) = R(27);
        BL(0x80AB5D64u, hle_Delete__7fBase_cFv);
        R(3) = 0;
        R(11) = sp + 48;
        return;
    }
    if (!skip_80AB5E48) {
        gm_set_u8(R(27) + 1364, R(31));
    }
    R(3) = gm_u32(R(27) + 4);
    R(0) = rotl32(R(3), 4) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(3), 3) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(3), 16) & 0xFu;
            CR0(ctx, R(0));
            LFS(0, TT_RO_4E0C);
            STFS(R(27) + AC_POS_Z, 0);
            gm_set_u8(R(27) + 1365, R(0));
            if (!CR_BIT(ctx, 2)) skip_80AB5ECC = 1;
            if (!skip_80AB5ECC) {
                R(12) = gm_u32(R(27) + FB_VTABLE);
                R(3) = R(27);
                R(4) = TT_BSS_BD18;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AB5EC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80AB5EE4 = 1;
            }
        }
        if (!skip_80AB5ECC && !skip_80AB5EE4) {
            R(12) = gm_u32(R(27) + FB_VTABLE);
            R(3) = R(27);
            R(4) = TT_BSS_BD98;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB5E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_80AB5EE4 = 1;
        }
    }
    if (!skip_80AB5ECC && !skip_80AB5EE4) {
        LFS(0, TT_RO_4E0C);
        R(3) = R(27);
        STFS(R(27) + AC_POS_Z, 0);
        R(4) = TT_BSS_BD58;
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB5E74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_80AB5EE4 = 1;
    }
    if (!skip_80AB5EE4) {
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(3) = R(27);
        R(4) = TT_BSS_BCD8;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB5EE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
    R(11) = sp + 48;
}

/* 0x80AB5F00: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void tt_f5F00(GM_CTX) {
    I2_FN(0x80AB5F00u);
    gptr sp = gm_frame_sp;
    R(4) = D_80429D18;
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429D19);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(5) = gm_u32(D_8042A078);
        R(3) = D_80429D20;
        R(0) = gm_u32(D_80429D20);
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(3) = gm_u32(D_80429D24);
        R(0) = R(4) &R(0);
        R(3) = R(5) &R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x80AB5F6Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(1, sp + 8);
        LFS(0, TT_RO_4E00);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(3) = ctx->cr;
        R(0) = gm_u8(R(31) + 840);
        R(3) = rotl32(R(3), 3) & 0x1u;
        R(3) = cntlzw(R(3));
        R(3) = rotl32(R(3), 27) & 0xFFu;
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80AB5FE0: (by use) calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 */
static void tt_f5FE0(GM_CTX) {
    I2_FN(0x80AB5FE0u);
    int skip_80AB6018 = 0;
    int skip_80AB6024 = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 28) & 0x3u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) skip_80AB6018 = 1;
        if (!skip_80AB6018) {
            skip_80AB6024 = 1;
        }
    }
    if (!skip_80AB6018 && !skip_80AB6024) {
        R(0) = 1;
        gm_set_u8(R(3) + 840, R(0));
        return;
    }
    if (!skip_80AB6024) {
        R(0) = 0;
        gm_set_u8(R(3) + 840, R(0));
        return;
    }
    R(4) = R(3) + 172;
    BL(0x80AB602Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, R(3));
}

/* 0x80AB6050: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void tt_f6050(GM_CTX) {
    I2_FN(0x80AB6050u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AB6084u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B10000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B10000u);
    R(5) = TT_DATA_BD74;
    R(4) = TT_DATA_BD88;
    R(3) = R(3) + 4;
    BL(0x80AB60A4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = TT_DATA_BD88;
    BL(0x80AB60B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB60D4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80AB60DCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80AB60E4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AB6100: execute (vtable + 0x20) */
static void tt_execute(GM_CTX) {
    I2_FN(0x80AB6100u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80AB6124u, hle_fn_3_1134F0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AB6134u, hle_fn_3_113530);
        }
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1368, R(0));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB6150u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, TT_RO_4DF8);
    R(4) = R(31) + 172;
    BL(0x80AB6164u, hle_DoStuffAndMarkDead);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AB6170u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AB6190: draw (vtable + 0x2C) */
static void tt_draw(GM_CTX) {
    I2_FN(0x80AB6190u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB61ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AB61C0: deleteReady (vtable + 0x38) */
static void tt_deleteReady(GM_CTX) {
}

/* 0x80AB61D0: doDelete (vtable + 0x14) */
static void tt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AB61E0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void tt_f61E0(GM_CTX) {
    I2_FN(0x80AB61E0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x80AB6234u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80AB6248u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AB625Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AB6270u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB6284u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AB6290u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80AB629Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AB62A8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AB62C0: (by use) no calls */
static void tt_f62C0(GM_CTX) {
    R(0) = gm_u8(R(3) + 842);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 628);
        R(0) = R(0) & 0x3C000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 628);
            R(0) = R(0) & 0x40000000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80AB6300: (by use) calls rndInt, fn_800954D0, cvtSndObjctPos, startSound; 1 virtual / pointer call */
static void tt_f6300(GM_CTX) {
    I2_FN(0x80AB6300u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = 2;
    NV_R(28, TT_RO_4D80);
    BL(0x80AB6330u, rndInt__8dGameComFUl_800B2EE0);
    LFS(1, TT_RO_4E30);
    NV_R(31, R(3) & 0x1u);
    LFS(0, R(30) + AC_POS_Y);
    R(3) = R(30);
    LFS(2, R(30) + AC_POS_X);
    R(4) = sp + 24;
    FS(1, F(1) + F(0));
    LFS(0, TT_RO_4E34);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80AB6368u, hle_fn_800954D0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(29, gm_u32(D_80429D5C));
    R(4) = R(30) + 172;
    BL(0x80AB637Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80AB6390u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB63A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = TT_RO_4E10;
    R(7) = 0x80430000u;
    R(0) = gm_u32(TT_RO_4E2C);
    R(6) = 0x80430000u;
    gm_set_u32(sp + 68, R(0));
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(10) = gm_u32(TT_RO_4E20);
    R(7) = D_8042C1B0;
    R(9) = gm_u32(TT_RO_4E24);
    R(3) = 1;
    R(8) = gm_u32(TT_RO_4E28);
    LFS(3, R(7) + R(0));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    R(0) = gm_u8(sp + 69);
    NV_R(28, gm_u32(TT_RO_4E10));
    NV_R(29, gm_u32(TT_RO_4E14));
    R(12) = gm_u32(TT_RO_4E18);
    R(11) = gm_u32(TT_RO_4E1C);
    gm_set_u32(sp + 40, R(28));
    gm_set_u32(sp + 44, R(29));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u8(R(30) + 1074, R(3));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(10));
    gm_set_u32(R(30) + 1064, R(9));
    gm_set_u32(R(30) + 1068, R(8));
    gm_set_u8(R(30) + 1072, R(31));
    gm_set_u8(R(30) + 1073, R(0));
    gm_set_u8(sp + 68, R(31));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    STFS(sp + 40, 3);
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
}

/* 0x80AB6480: (by use) calls cvtSndObjctPos, YetAnotherSoundPlayer; 1 call to the row's own */
static void tt_f6480(GM_CTX) {
    I2_FN(0x80AB6480u);
    gptr sp = gm_frame_sp;
    R(4) = TT_RO_4E38;
    NV_R(29, R(3));
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = gm_u32(R(3) + 4);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, R(3) + 244);
    R(0) = rotl32(R(0), 22) & 0x4u;
    LFS(1, R(4) + R(0));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    FS(1, F(2) * F(1));
    STFS(R(3) + 244, 0);
    STFS(R(3) + AC_SPEED_X, 1);
    BL(0x80AB64D0u, hle_fn_3_113920);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(D_80429D60));
    R(3) = sp + 8;
    R(4) = R(29) + 172;
    BL(0x80AB64E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(6) = (uint32_t)(int16_t)R(31);
    R(4) = 724;
    R(7) = 0;
    BL(0x80AB6500u, YetAnotherSoundPlayer_80198FC0);
}

/* 0x80AB6520: (by use) calls getSakaType, getSakaDir */
static void tt_f6520(GM_CTX) {
    I2_FN(0x80AB6520u);
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x80AB653Cu, getSakaType__5dBc_cFv_80070760);
    R(4) = 0x80AD0000u;
    R(0) = gm_u32(R(31) + 4);
    R(5) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = R(3) & 0xFFu;
    R(4) = TT_RO_4E40;
    R(3) = R(0) & 0x3u;
    CR0(ctx, R(3));
    LFS(0, R(4) + R(5));
    STFS(R(31) + 284, 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(0) = gm_u8(R(31) + 840);
        R(5) = rotl32(R(3), 3) & 0xFFFFFFF8u;
        R(4) = TT_RO_4DD8;
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = R(4) + R(5);
        LFS(0, R(3) + R(0));
        STFS(R(31) + 244, 0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 492;
            BL(0x80AB6594u, getSakaDir__5dBc_cFv_800707E0);
            R(4) = 0x80AD0000u;
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(4) = TT_RO_4DD8;
            R(3) = R(4) + R(0);
            LFS(0, R(3) + 24);
            STFS(R(31) + 244, 0);
        }
    }
}

/* 0x80AB65C0: (by use) 1 virtual / pointer call */
static void tt_f65C0(GM_CTX) {
    I2_FN(0x80AB65C0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(4) = 0x80B10000u;
    R(5) = 0x80AD0000u;
    LFS(0, TT_RO_4E54);
    R(4) = TT_DATA_BD94;
    LFS(1, R(3) + AC_POS_Y);
    R(6) = sp + 8;
    LFS(2, R(3) + AC_POS_X);
    R(7) = 0;
    FS(1, F(1) - F(0));
    LFS(0, TT_RO_4E34);
    STFS(sp + 8, 2);
    R(5) = 0;
    R(8) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1372; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB661Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AB6630: (by use) calls getFootAttr, createEffect */
static void tt_f6630(GM_CTX) {
    I2_FN(0x80AB6630u);
    gptr sp = gm_frame_sp;
    R(4) = TT_RO_4D80;
    LFS(1, TT_RO_4E54);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    R(3) = R(3) + 492;
    FS(2, F(2) - F(1));
    LFS(0, TT_RO_4E58);
    LFS(1, TT_RO_4E34);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80AB667Cu, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B10000u;
        R(5) = sp + 20;
        R(3) = TT_DATA_BDA0;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80AB66A4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(3) = 0x80B10000u;
        R(5) = sp + 20;
        R(3) = TT_DATA_BDB4;
        R(7) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        BL(0x80AB66C4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80AB66E0: (by use) no calls */
static void tt_f66E0(GM_CTX) {
}

/* 0x80AB66F0: (by use) no calls */
static void tt_f66F0(GM_CTX) {
    GM_FN(0x80AB66F0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + AC_SPEED_X);
    LFS(1, R(3) + AC_SPEED_Y);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(0));
    F(0) = frsp(F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        FU(2) = FU(0);
    }
    R(3) = 0x80AD0000u;
    LFS(0, TT_RO_4E5C);
    FS(0, F(0) * F(2));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x80AB6740: (by use) no calls */
static void tt_f6740(GM_CTX) {
    GM_FN(0x80AB6740u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = TT_RO_4D80;
    LFS(4, R(3) + AC_SPEED_X);
    LFS(0, TT_RO_4E00);
    FU(3) = FU(4) & ~0x8000000000000000ull;
    LFS(2, TT_RO_4E60);
    cr_fcmp(ctx, 0, F(4), F(0));
    LFS(1, TT_RO_4E64);
    F(0) = frsp(F(3));
    FS(0, F(0) * F(2));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(0) = R(0) - R(4);
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
    } else {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(0) = R(0) + R(4);
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
    }
}

/* 0x80AB67B0: hitCallback_Shell (vtable + 0x12C) */
static void tt_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80AB67B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(5) + 4));
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + 208);
    LFS(1, R(29) + AC_POS_X);
    LFS(0, R(29) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80AB67F8u, hle_fn_80064A30);
    R(0) = gm_u16(R(29) + FB_PROF_NAME);
    R(4) = R(3) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x59u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(1, R(28) + AC_SPEED_X);
        LFS(0, TT_RO_4E00);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0xFFu;
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(28) + 1368);
            FU(0) = FU(1) ^ 0x8000000000000000ull;
            R(3) = gm_u8(R(28) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(28) + AC_SPEED_X, 0);
            R(0) = R(3) ^ 0x1u;
            gm_set_u8(R(28) + 840, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80AB685Cu, hle_fn_3_113920);
                R(4) = 0x80430000u;
                NV_R(31, R(3));
                NV_R(30, gm_u32(D_80429D60));
                R(3) = sp + 8;
                R(4) = R(28) + 172;
                BL(0x80AB6874u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(6) = (uint32_t)(int16_t)R(31);
                R(4) = 724;
                R(7) = 0;
                BL(0x80AB688Cu, YetAnotherSoundPlayer_80198FC0);
                R(0) = 1;
                gm_set_u32(R(28) + 1368, R(0));
                gm_set_u32(R(29) + 1368, R(0));
            }
        }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x5Au);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(30);
            BL(0x80AB68B4u, collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0700);
        }
    }
    R(3) = 1;
}

/* 0x80AB68E0: initializeState_Wait (daEnTogeTekkyu_c::StateID_Wait) */
static void tt_initializeState_Wait(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, TT_RO_4E00);
    gm_set_u8(R(3) + 1366, R(0));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80AB6900: finalizeState_Wait (daEnTogeTekkyu_c::StateID_Wait) */
static void tt_finalizeState_Wait(GM_CTX) {
}

/* 0x80AB6910: executeState_Wait (daEnTogeTekkyu_c::StateID_Wait) */
static void tt_executeState_Wait(GM_CTX) {
    I2_FN(0x80AB6910u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1366);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = TT_BSS_BD18;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB6948u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        BL(0x80AB6950u, hle_HandleYSpeed);
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31) + 492;
        LFS(0, R(31) + AC_SPEED_Y);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_Y, 0);
        BL(0x80AB6968u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(0, TT_RO_4E00);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x80AB6990: initializeState_Waki (daEnTogeTekkyu_c::StateID_Waki) */
static void tt_initializeState_Waki(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, TT_RO_4E00);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80AB69B0: finalizeState_Waki (daEnTogeTekkyu_c::StateID_Waki) */
static void tt_finalizeState_Waki(GM_CTX) {
}

/* 0x80AB69C0: executeState_Waki (daEnTogeTekkyu_c::StateID_Waki) */
static void tt_executeState_Waki(GM_CTX) {
    I2_FN(0x80AB69C0u);
    NV_R(31, R(3));
    BL(0x80AB69D8u, hle_HandleYSpeed);
    LFS(1, R(31) + AC_POS_Y);
    R(3) = R(31) + 492;
    LFS(0, R(31) + AC_SPEED_Y);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x80AB69F0u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(2, R(31) + AC_SPEED_Y);
        LFS(1, TT_RO_4E68);
        LFS(0, TT_RO_4E6C);
        FS(1, F(2) * F(1));
        STFS(R(31) + AC_SPEED_Y, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = TT_BSS_BD18;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB6A3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB6A50: initializeState_InIceLump (daEnTogeTekkyu_c::StateID_InIceLump) */
static void tt_initializeState_InIceLump(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, TT_RO_4E00);
    gm_set_u8(R(3) + 1366, R(0));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80AB6A80: finalizeState_InIceLump (daEnTogeTekkyu_c::StateID_InIceLump) */
static void tt_finalizeState_InIceLump(GM_CTX) {
}

/* 0x80AB6A90: executeState_InIceLump (daEnTogeTekkyu_c::StateID_InIceLump) */
static void tt_executeState_InIceLump(GM_CTX) {
    I2_FN(0x80AB6A90u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1366);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 328;
        BL(0x80AB6AB8u, hle_ActivePhysics_AddToList);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = TT_BSS_BD18;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB6AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB6AF0: initializeState_Move (daEnTogeTekkyu_c::StateID_Move) */
static void tt_initializeState_Move(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(7) = TT_RO_4D80;
    R(0) = gm_u8(R(3) + 840);
    R(6) = rotl32(R(4), 3) & 0x18u;
    LFS(1, TT_RO_4E70);
    R(5) = TT_RO_4DD8;
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = R(5) + R(6);
    LFS(0, TT_RO_4E00);
    LFS(2, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + 244, 2);
    STFS(R(3) + 248, 1);
    STFS(R(3) + 252, 0);
}

/* 0x80AB6B30: finalizeState_Move (daEnTogeTekkyu_c::StateID_Move) */
static void tt_finalizeState_Move(GM_CTX) {
}

/* 0x80AB6B40: executeState_Move (daEnTogeTekkyu_c::StateID_Move) */
static void tt_executeState_Move(GM_CTX) {
    I2_FN(0x80AB6B40u);
    gptr sp = gm_frame_sp;
    NV_R(31, TT_RO_4D80);
    NV_R(30, R(3));
    BL(0x80AB6B6Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80AB6B74u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80AB6B7Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80AB6B84u, isFoot__5dBc_cFv_80070CB0);
    gm_set_u32(R(30) + 1360, R(3));
    R(3) = R(30) + 492;
    BL(0x80AB6B90u, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = gm_u8(R(30) + 1364);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, TT_RO_4E74);
        R(3) = R(30);
        LFS(2, TT_RO_4DF8);
        LFS(3, TT_RO_4E60);
        BL(0x80AB6BB0u, hle_stuffRelatingToCollisions__5dEn_cFfff);
        LFS(1, TT_RO_4E00);
        LFS(0, R(30) + AC_SPEED_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(30) + 1364, R(0));
        }
    }
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(30) + 184);
    LFS(0, TT_RO_4E00);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(30) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(30) + 840, R(0));
    }
    R(3) = R(30) + 492;
    BL(0x80AB6C00u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1360);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80AB6C1Cu, hle_fn_3_113860);
            R(3) = R(30);
            BL(0x80AB6C24u, hle_fn_3_113920);
            R(4) = 0x80430000u;
            NV_R(29, R(3));
            NV_R(28, gm_u32(D_80429D60));
            R(3) = sp + 16;
            R(4) = R(30) + 172;
            BL(0x80AB6C3Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(6) = (uint32_t)(int16_t)R(29);
            R(4) = 724;
            R(7) = 0;
            BL(0x80AB6C54u, YetAnotherSoundPlayer_80198FC0);
            R(0) = 1;
            gm_set_u8(R(30) + 1364, R(0));
        }
        LFS(1, TT_RO_4E00);
        LFS(0, R(30) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80AB6C74u, hle_fn_3_1137F0);
        }
        LFS(0, TT_RO_4E00);
        R(3) = R(30);
        STFS(R(30) + AC_SPEED_Y, 0);
        BL(0x80AB6C84u, hle_fn_3_113750);
    } else {
        LFS(0, TT_RO_4E00);
        STFS(R(30) + 284, 0);
    }
    R(0) = gm_u8(R(30) + 842);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, TT_RO_4E00);
        R(0) = sp + 24;
        LFS(0, TT_RO_4DF8);
        R(3) = R(30) + 492;
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        STFS(sp + 32, 1);
        gm_set_u32(R(30) + 520, R(0));
        R(4) = gm_u32(R(30) + 628);
        BL(0x80AB6CC4u, checkHead__5dBc_cFUl_8006EF40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, TT_RO_4E00);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
        R(0) = R(30) + 232;
        gm_set_u32(R(30) + 520, R(0));
    } else {
        R(4) = gm_u32(R(30) + 628);
        R(3) = R(30) + 492;
        BL(0x80AB6CECu, checkHead__5dBc_cFUl_8006EF40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, TT_RO_4E00);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80AB6D08u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u8(R(30) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        BL(0x80AB6D28u, isFoot__5dBc_cFv_80070CB0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(30) + 1364, R(0));
        }
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(30);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, R(0));
        BL(0x80AB6D4Cu, hle_fn_3_113910);
        R(3) = R(30);
        BL(0x80AB6D54u, hle_fn_3_1136B0);
    }
    R(3) = R(30);
    BL(0x80AB6D5Cu, hle_fn_3_113970);
    LFS(1, TT_RO_4E00);
    LFS(0, R(30) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AB6D74u, hle_fn_3_113920);
        R(4) = 0x80430000u;
        NV_R(31, R(3));
        NV_R(29, gm_u32(D_80429D60));
        R(3) = sp + 8;
        NV_R(28, gm_u32(R(30) + 0));
        R(4) = R(30) + 172;
        BL(0x80AB6D90u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = R(28);
        R(6) = sp + 8;
        R(7) = (uint32_t)(int16_t)R(31);
        R(4) = 723;
        R(8) = 0;
        BL(0x80AB6DACu, fn_801995A0);
    }
}

/* 0x80AB6DD0: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void tt_vf5C(GM_CTX) {
    hle_fn_3_113410(ctx, base); return;
}

/* 0x80AB6DE0: hitCallback_Ice (vtable + 0x134) */
static void tt_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80AB6DE0u);
    BL(0x80AB6DF0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80AB6E10: hitCallback_Fire (vtable + 0x130) */
static void tt_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80AB6E10u);
    BL(0x80AB6E20u, fn_80097E50);
    R(3) = 1;
}

/* 0x80AB6E40: hitCallback_HipAttk (vtable + 0x118) */
static void tt_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80AB6E50: dtor (vtable + 0x48) */
static void tt_dtor(GM_CTX) {
    I2_FN(0x80AB6E50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x55Cu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80AB6E98u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80AB6EACu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80AB6EB8u, hle_fn_8016A340);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80AB6EC4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80AB6ED0u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80AB6EE0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80AB6F00: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, togetekkyu_static_init_b6f00: static initialiser of daEnTogeTekkyu_c: its state objects Wait 0x80B1BCD8, Move 0x80B1BD18, Waki 0x80B1BD58, InIceLump 0x80B1BD98 (vtable 0x80B0C15C, functions from 0x80B0C048), each named (0x80B0C0D8..) and registered for destruction with 0x80AB7240) */
static void tt_staticInit(GM_CTX) {
    I2_FN(0x80AB6F00u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B10000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, TT_PROFILE);
    R(3) = TT_PTMF;
    NV_R(27, gm_u32(TT_PTMF));
    R(6) = TT_PTMF + 12;
    R(5) = TT_PTMF + 24;
    R(12) = gm_u32(TT_PTMF + 4);
    NV_R(29, TT_BSS_BCC8);
    R(11) = gm_u32(TT_PTMF + 8);
    R(4) = TT_STR_WAIT;
    R(10) = gm_u32(TT_PTMF + 12);
    R(3) = TT_BSS_BCD8;
    R(9) = gm_u32(TT_PTMF + 16);
    R(8) = gm_u32(TT_PTMF + 20);
    R(7) = gm_u32(TT_PTMF + 24);
    R(6) = gm_u32(TT_PTMF + 28);
    R(0) = gm_u32(TT_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AB6F84u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = TT_BSS_BCD8;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, TT_DATA_C15C);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80AB0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80AB7240;
    R(10) = gm_u32(sp + 128);
    R(5) = TT_BSS_BCC8;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(TT_BSS_BCD8, R(30));
    gm_set_u32(TT_BSS_BCE4, R(27));
    gm_set_u32(TT_BSS_BCE8, R(12));
    gm_set_u32(TT_BSS_BCEC, R(11));
    gm_set_u32(TT_BSS_BCF0, R(10));
    gm_set_u32(TT_BSS_BCF4, R(9));
    gm_set_u32(TT_BSS_BCF8, R(8));
    gm_set_u32(TT_BSS_BCFC, R(7));
    gm_set_u32(TT_BSS_BD00, R(6));
    gm_set_u32(TT_BSS_BD04, R(0));
    BL(0x80AB6FECu, __register_global_object_809A2E40);
    R(3) = TT_PTMF + 36;
    R(6) = TT_PTMF + 48;
    R(5) = TT_PTMF + 60;
    NV_R(27, gm_u32(TT_PTMF + 36));
    R(12) = gm_u32(TT_PTMF + 40);
    R(4) = TT_STR_MOVE;
    R(11) = gm_u32(TT_PTMF + 44);
    R(3) = TT_BSS_BD18;
    R(10) = gm_u32(TT_PTMF + 48);
    R(9) = gm_u32(TT_PTMF + 52);
    R(8) = gm_u32(TT_PTMF + 56);
    R(7) = gm_u32(TT_PTMF + 60);
    R(6) = gm_u32(TT_PTMF + 64);
    R(0) = gm_u32(TT_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AB704Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = TT_BSS_BD18;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AB7240;
    R(11) = gm_u32(sp + 112);
    R(5) = TT_BSS_BD08;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(TT_BSS_BD18, R(30));
    gm_set_u32(TT_BSS_BD24, R(27));
    gm_set_u32(TT_BSS_BD28, R(12));
    gm_set_u32(TT_BSS_BD2C, R(11));
    gm_set_u32(TT_BSS_BD30, R(10));
    gm_set_u32(TT_BSS_BD34, R(9));
    gm_set_u32(TT_BSS_BD38, R(8));
    gm_set_u32(TT_BSS_BD3C, R(7));
    gm_set_u32(TT_BSS_BD40, R(6));
    gm_set_u32(TT_BSS_BD44, R(0));
    BL(0x80AB70A8u, __register_global_object_809A2E40);
    R(3) = TT_PTMF + 72;
    R(6) = TT_PTMF + 84;
    R(5) = TT_PTMF + 96;
    NV_R(27, gm_u32(TT_PTMF + 72));
    R(12) = gm_u32(TT_PTMF + 76);
    R(4) = TT_STR_WAKI;
    R(11) = gm_u32(TT_PTMF + 80);
    R(3) = TT_BSS_BD58;
    R(10) = gm_u32(TT_PTMF + 84);
    R(9) = gm_u32(TT_PTMF + 88);
    R(8) = gm_u32(TT_PTMF + 92);
    R(7) = gm_u32(TT_PTMF + 96);
    R(6) = gm_u32(TT_PTMF + 100);
    R(0) = gm_u32(TT_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AB7108u, hle___ct__12dStateBase_cFPCc);
    R(3) = TT_BSS_BD58;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80AB7240;
    R(11) = gm_u32(sp + 76);
    R(5) = TT_BSS_BD48;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(TT_BSS_BD58, R(30));
    gm_set_u32(TT_BSS_BD64, R(27));
    gm_set_u32(TT_BSS_BD68, R(12));
    gm_set_u32(TT_BSS_BD6C, R(11));
    gm_set_u32(TT_BSS_BD70, R(10));
    gm_set_u32(TT_BSS_BD74, R(9));
    gm_set_u32(TT_BSS_BD78, R(8));
    gm_set_u32(TT_BSS_BD7C, R(7));
    gm_set_u32(TT_BSS_BD80, R(6));
    gm_set_u32(TT_BSS_BD84, R(0));
    BL(0x80AB7164u, __register_global_object_809A2E40);
    R(3) = TT_PTMF + 108;
    R(6) = TT_PTMF + 120;
    R(5) = TT_PTMF + 132;
    NV_R(27, gm_u32(TT_PTMF + 108));
    R(12) = gm_u32(TT_PTMF + 112);
    R(4) = TT_STR_INICELUMP;
    R(11) = gm_u32(TT_PTMF + 116);
    R(3) = TT_BSS_BD98;
    R(10) = gm_u32(TT_PTMF + 120);
    R(9) = gm_u32(TT_PTMF + 124);
    R(8) = gm_u32(TT_PTMF + 128);
    R(7) = gm_u32(TT_PTMF + 132);
    R(6) = gm_u32(TT_PTMF + 136);
    R(0) = gm_u32(TT_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AB71C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = TT_BSS_BD98;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AB7240;
    R(10) = gm_u32(sp + 20);
    R(5) = TT_BSS_BD88;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(TT_BSS_BD98, R(30));
    gm_set_u32(TT_BSS_BDA4, R(28));
    gm_set_u32(TT_BSS_BDA8, R(12));
    gm_set_u32(TT_BSS_BDAC, R(11));
    gm_set_u32(TT_BSS_BDB0, R(10));
    gm_set_u32(TT_BSS_BDB4, R(9));
    gm_set_u32(TT_BSS_BDB8, R(8));
    gm_set_u32(TT_BSS_BDBC, R(7));
    gm_set_u32(TT_BSS_BDC0, R(6));
    gm_set_u32(TT_BSS_BDC4, R(0));
    BL(0x80AB7220u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnTogezo_c (tz, linked 0x80AB73C0-0x80AB800F) */

/* 0x80AB73C0: the profile's build (EN_TOGEZO): new daEnTogezo_c, its constructor inlined - (gm_en_enemies.c, togezo_build_b73c0: build function of daEnTogezo_c (profile 0x80B0C190): allocates 2528 bytes, the DOL shell-enemy base (fn_80037EF0, its vtable 0x803063F8, heap allocator +2012, model +2044, anim +2108, +2168 via fn_8016A2F0, level effect +2204), then the vtable 0x80B0C19C and +2516 = 0; returns the object or 0) */
static void tz_build(GM_CTX) {
    I2_FN(0x80AB73C0u);
    R(3) = 2528;
    BL(0x80AB73E0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB73F0u, fn_80037EF0);
        R(4) = 0x80300000u;
        R(3) = R(30) + 2012;
        R(4) = D_803063F8;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AB7404u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 2040, R(31));
        R(3) = R(30) + 2044;
        BL(0x80AB7414u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 2108);
        R(3) = R(29);
        BL(0x80AB7420u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = TZ_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(3) = R(30) + 2168;
        gm_set_u32(R(30) + 2164, R(31));
        BL(0x80AB7438u, hle_fn_8016A2F0);
        NV_R(29, R(30) + 2204);
        gm_set_u16(R(30) + 2188, R(31));
        R(3) = R(29);
        BL(0x80AB7448u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(29) + 276, R(31));
        R(4) = D_8032989C;
        R(3) = R(29);
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(4));
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB7480u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = TZ_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        gm_set_u32(R(30) + 2516, R(31));
    }
    R(3) = R(30);
}

/* 0x80AB74B0: vf300 (vtable + 0x300) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, togezo_init_by_settings_b74b0: daEnTogezo_c slot +768: by settings bits 0-1; 0 = the collider +328 from the DOL default 0x802EE810 (copied to +1520) added, the sensors +1556..+1596 from 0x802EE7A0.., facing the furthest player with speed.x from 0x8042B6B0, +1988 = 0, +1916 = 1, the DOL state 0x80353CA8; 1 = other sensors (0x802EE7E0..), +1916 = 2, Hold_Jugem 0x80B1BDD8; 2 = like 0 but a constant speed.y, +1916 = 0 and the DOL state 0x803539E4; 3 = as 2 upside down (rot.x 0x8000, +1988 = 1); then the background sensors set on +492 and +568 = pos.x) */
static void tz_vf300(GM_CTX) {
    I2_FN(0x80AB74B0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 4);
    NV_R(31, R(3));
    R(0) = R(0) & 0x3u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x802F0000u;
        R(4) = R(31);
        R(11) = D_802EE810;
        LFS(3, D_802EE810);
        LFS(2, D_802EE814);
        R(5) = R(3) + 1520;
        LFS(1, D_802EE818);
        LFS(0, D_802EE81C);
        R(10) = gm_u8(D_802EE820);
        R(9) = gm_u8(D_802EE821);
        R(8) = gm_u32(D_802EE824);
        R(7) = gm_u32(D_802EE828);
        R(6) = gm_u16(D_802EE82C);
        R(0) = gm_u32(D_802EE830);
        STFS(R(3) + 1520, 3);
        STFS(R(3) + 1524, 2);
        STFS(R(3) + 1528, 1);
        STFS(R(3) + 1532, 0);
        gm_set_u8(R(3) + 1536, R(10));
        gm_set_u8(R(3) + 1537, R(9));
        gm_set_u32(R(3) + 1540, R(8));
        gm_set_u32(R(3) + 1544, R(7));
        gm_set_u16(R(3) + 1548, R(6));
        gm_set_u32(R(3) + 1552, R(0));
        R(3) = R(3) + 328;
        BL(0x80AB7558u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(31) + 328;
        BL(0x80AB7560u, hle_ActivePhysics_AddToList);
        R(3) = 0x802F0000u;
        R(8) = 0x802F0000u;
        R(6) = D_802EE7B0;
        R(5) = 0x802F0000u;
        R(9) = D_802EE7A0;
        NV_R(29, gm_u32(D_802EE7A0));
        R(12) = gm_u32(D_802EE7B0);
        R(7) = D_802EE7C0;
        R(8) = gm_u32(D_802EE7C0);
        R(3) = R(31);
        NV_R(28, gm_u32(D_802EE7A4));
        R(4) = R(31) + 172;
        NV_R(27, gm_u32(D_802EE7A8));
        R(11) = gm_u32(D_802EE7B4);
        R(10) = gm_u32(D_802EE7B8);
        R(9) = gm_u32(D_802EE7BC);
        R(6) = gm_u32(D_802EE7C4);
        R(5) = gm_u32(D_802EE7C8);
        R(0) = gm_u32(D_802EE7CC);
        gm_set_u32(R(31) + 1556, R(29));
        gm_set_u32(R(31) + 1560, R(28));
        gm_set_u32(R(31) + 1564, R(27));
        gm_set_u32(R(31) + 1568, R(12));
        gm_set_u32(R(31) + 1572, R(11));
        gm_set_u32(R(31) + 1576, R(10));
        gm_set_u32(R(31) + 1580, R(9));
        gm_set_u32(R(31) + 1584, R(8));
        gm_set_u32(R(31) + 1588, R(6));
        gm_set_u32(R(31) + 1592, R(5));
        gm_set_u32(R(31) + 1596, R(0));
        BL(0x80AB75DCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(4) = 0x80430000u;
        R(6) = 0;
        R(0) = rotl32(R(3), 2) & 0x3FCu;
        gm_set_u8(R(31) + 840, R(3));
        R(4) = D_8042B6B0;
        R(5) = 1;
        LFS(0, R(4) + R(0));
        R(4) = 0x80350000u;
        gm_set_u8(R(31) + 1988, R(6));
        R(3) = R(31);
        R(4) = D_80353CA8;
        gm_set_u32(R(31) + 1916, R(5));
        STFS(R(31) + AC_SPEED_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB7620u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(5) = 0x802F0000u;
            R(9) = 0x802F0000u;
            R(8) = D_802EE7F0;
            R(7) = 0x802F0000u;
            R(4) = D_802EE7E0;
            NV_R(27, gm_u32(D_802EE7E0));
            NV_R(28, gm_u32(D_802EE7F0));
            R(5) = 0;
            NV_R(30, gm_u32(D_802EE7E4));
            R(0) = 2;
            NV_R(29, gm_u32(D_802EE7E8));
            R(6) = D_802EE800;
            R(9) = gm_u32(D_802EE800);
            R(4) = 0x80B20000u;
            R(12) = gm_u32(D_802EE7F4);
            R(4) = TZ_BSS_BDD8;
            R(11) = gm_u32(D_802EE7F8);
            R(10) = gm_u32(D_802EE7FC);
            R(8) = gm_u32(D_802EE804);
            R(7) = gm_u32(D_802EE808);
            R(6) = gm_u32(D_802EE80C);
            gm_set_u32(R(3) + 1556, R(27));
            gm_set_u32(R(3) + 1560, R(30));
            gm_set_u32(R(3) + 1564, R(29));
            gm_set_u32(R(3) + 1568, R(28));
            gm_set_u32(R(3) + 1572, R(12));
            gm_set_u32(R(3) + 1576, R(11));
            gm_set_u32(R(3) + 1580, R(10));
            gm_set_u32(R(3) + 1584, R(9));
            gm_set_u32(R(3) + 1588, R(8));
            gm_set_u32(R(3) + 1592, R(7));
            gm_set_u32(R(3) + 1596, R(6));
            gm_set_u8(R(3) + 1988, R(5));
            gm_set_u32(R(3) + 1916, R(0));
            R(12) = gm_u32(R(3) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB76BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(5) = 0x802F0000u;
                R(4) = R(31);
                R(11) = D_802EE810;
                LFS(3, D_802EE810);
                LFS(2, D_802EE814);
                R(5) = R(3) + 1520;
                LFS(1, D_802EE818);
                LFS(0, D_802EE81C);
                R(10) = gm_u8(D_802EE820);
                R(9) = gm_u8(D_802EE821);
                R(8) = gm_u32(D_802EE824);
                R(7) = gm_u32(D_802EE828);
                R(6) = gm_u16(D_802EE82C);
                R(0) = gm_u32(D_802EE830);
                STFS(R(3) + 1520, 3);
                STFS(R(3) + 1524, 2);
                STFS(R(3) + 1528, 1);
                STFS(R(3) + 1532, 0);
                gm_set_u8(R(3) + 1536, R(10));
                gm_set_u8(R(3) + 1537, R(9));
                gm_set_u32(R(3) + 1540, R(8));
                gm_set_u32(R(3) + 1544, R(7));
                gm_set_u16(R(3) + 1548, R(6));
                gm_set_u32(R(3) + 1552, R(0));
                R(3) = R(3) + 328;
                BL(0x80AB7728u, hle_ActivePhysics_InitWithStruct);
                R(3) = R(31) + 328;
                BL(0x80AB7730u, hle_ActivePhysics_AddToList);
                R(3) = 0x802F0000u;
                R(8) = 0x802F0000u;
                R(6) = D_802EE7B0;
                R(5) = 0x802F0000u;
                R(9) = D_802EE7A0;
                NV_R(30, gm_u32(D_802EE7A0));
                R(12) = gm_u32(D_802EE7B0);
                R(7) = D_802EE7C0;
                R(8) = gm_u32(D_802EE7C0);
                R(3) = R(31);
                NV_R(29, gm_u32(D_802EE7A4));
                R(4) = R(31) + 172;
                NV_R(28, gm_u32(D_802EE7A8));
                R(11) = gm_u32(D_802EE7B4);
                R(10) = gm_u32(D_802EE7B8);
                R(9) = gm_u32(D_802EE7BC);
                R(6) = gm_u32(D_802EE7C4);
                R(5) = gm_u32(D_802EE7C8);
                R(0) = gm_u32(D_802EE7CC);
                gm_set_u32(R(31) + 1556, R(30));
                gm_set_u32(R(31) + 1560, R(29));
                gm_set_u32(R(31) + 1564, R(28));
                gm_set_u32(R(31) + 1568, R(12));
                gm_set_u32(R(31) + 1572, R(11));
                gm_set_u32(R(31) + 1576, R(10));
                gm_set_u32(R(31) + 1580, R(9));
                gm_set_u32(R(31) + 1584, R(8));
                gm_set_u32(R(31) + 1588, R(6));
                gm_set_u32(R(31) + 1592, R(5));
                gm_set_u32(R(31) + 1596, R(0));
                BL(0x80AB77ACu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                R(4) = 0x80AD0000u;
                R(0) = 0;
                LFS(0, TZ_RO_4E88);
                R(4) = 0x80350000u;
                gm_set_u8(R(31) + 840, R(3));
                R(3) = R(31);
                R(4) = D_803539E4;
                STFS(R(31) + AC_SPEED_Y, 0);
                gm_set_u8(R(31) + 1988, R(0));
                gm_set_u32(R(31) + 1916, R(0));
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AB77E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (CR_BIT(ctx, 2)) {
                    R(5) = 0x802F0000u;
                    R(4) = R(31);
                    R(11) = D_802EE810;
                    LFS(3, D_802EE810);
                    LFS(2, D_802EE814);
                    R(5) = R(3) + 1520;
                    LFS(1, D_802EE818);
                    LFS(0, D_802EE81C);
                    R(10) = gm_u8(D_802EE820);
                    R(9) = gm_u8(D_802EE821);
                    R(8) = gm_u32(D_802EE824);
                    R(7) = gm_u32(D_802EE828);
                    R(6) = gm_u16(D_802EE82C);
                    R(0) = gm_u32(D_802EE830);
                    STFS(R(3) + 1520, 3);
                    STFS(R(3) + 1524, 2);
                    STFS(R(3) + 1528, 1);
                    STFS(R(3) + 1532, 0);
                    gm_set_u8(R(3) + 1536, R(10));
                    gm_set_u8(R(3) + 1537, R(9));
                    gm_set_u32(R(3) + 1540, R(8));
                    gm_set_u32(R(3) + 1544, R(7));
                    gm_set_u16(R(3) + 1548, R(6));
                    gm_set_u32(R(3) + 1552, R(0));
                    R(3) = R(3) + 328;
                    BL(0x80AB7850u, hle_ActivePhysics_InitWithStruct);
                    R(3) = R(31) + 328;
                    BL(0x80AB7858u, hle_ActivePhysics_AddToList);
                    R(3) = 0x802F0000u;
                    R(8) = 0x802F0000u;
                    R(6) = D_802EE7B0;
                    R(5) = 0x802F0000u;
                    R(9) = D_802EE7A0;
                    NV_R(28, gm_u32(D_802EE7A0));
                    R(12) = gm_u32(D_802EE7B0);
                    R(7) = D_802EE7C0;
                    R(8) = gm_u32(D_802EE7C0);
                    R(3) = R(31);
                    NV_R(29, gm_u32(D_802EE7A4));
                    R(4) = R(31) + 172;
                    NV_R(30, gm_u32(D_802EE7A8));
                    R(11) = gm_u32(D_802EE7B4);
                    R(10) = gm_u32(D_802EE7B8);
                    R(9) = gm_u32(D_802EE7BC);
                    R(6) = gm_u32(D_802EE7C4);
                    R(5) = gm_u32(D_802EE7C8);
                    R(0) = gm_u32(D_802EE7CC);
                    gm_set_u32(R(31) + 1556, R(28));
                    gm_set_u32(R(31) + 1560, R(29));
                    gm_set_u32(R(31) + 1564, R(30));
                    gm_set_u32(R(31) + 1568, R(12));
                    gm_set_u32(R(31) + 1572, R(11));
                    gm_set_u32(R(31) + 1576, R(10));
                    gm_set_u32(R(31) + 1580, R(9));
                    gm_set_u32(R(31) + 1584, R(8));
                    gm_set_u32(R(31) + 1588, R(6));
                    gm_set_u32(R(31) + 1592, R(5));
                    gm_set_u32(R(31) + 1596, R(0));
                    BL(0x80AB78D4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                    R(4) = 0x80AD0000u;
                    gm_set_u8(R(31) + 840, R(3));
                    LFS(0, TZ_RO_4E88);
                    R(3) = -32768;
                    R(5) = 1;
                    R(0) = 0;
                    gm_set_u16(R(31) + AC_ANGLE_X, R(3));
                    R(4) = 0x80350000u;
                    R(3) = R(31);
                    STFS(R(31) + AC_SPEED_Y, 0);
                    R(4) = D_803539E4;
                    gm_set_u8(R(31) + 1988, R(5));
                    gm_set_u32(R(31) + 1916, R(0));
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AB7918u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(4) = R(31);
    R(3) = R(31) + 492;
    R(5) = R(31) + 1568;
    R(6) = R(31) + 1556;
    R(7) = R(31) + 1584;
    BL(0x80AB7930u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(31) + AC_POS_X);
    STFS(R(31) + 568, 0);
    R(11) = sp + 32;
}

/* 0x80AB7950: vf308 (vtable + 0x308) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, togezo_follow_holder_b7950: daEnTogezo_c slot +776: while the byte +2520 is set, the actor fBase_c::search(+2516) gives the position (its +2040..+2048) and rot.y) */
static void tz_vf308(GM_CTX) {
    I2_FN(0x80AB7950u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2516);
        BL(0x80AB7978u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(3) + 2040);
            STFS(R(31) + AC_POS_X, 0);
            LFS(0, R(3) + 2044);
            STFS(R(31) + AC_POS_Y, 0);
            LFS(0, R(3) + 2048);
            STFS(R(31) + AC_POS_Z, 0);
            R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        }
    }
}

/* 0x80AB79C0: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void tz_vf230(GM_CTX) {
    I2_FN(0x80AB79C0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 60);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AB79ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80350000u;
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 16);
    R(4) = D_80353CA8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB7A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 0);
        R(4) = 0x80350000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        R(4) = D_80353DA8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB7A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 2108;
    LFS(1, TZ_RO_4E88);
    BL(0x80AB7A44u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80AB7A60: (gm_en_enemies.c, togezo_spawn_b7a60: creates a stage actor of profile 57 (daEnTogezo_c's own) at the position r3 with the settings (r4 and 0x1113) or 0x8000, no rotation, layer 0; a tail call) */
static void tz_spawn(GM_CTX) {
    R(0) = R(4) & 0x1113u;
    CR0(ctx, R(0));
    R(5) = R(3);
    R(3) = 57;
    R(6) = 0;
    R(7) = 0;
    R(4) = R(0) | 0x8000u;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80AB7A80: initializeState_Hold_Jugem (daEnTogezo_c::StateID_Hold_Jugem) - (gm_en_enemies.c, togezo_state_holdjugem_init_b7a80: daEnTogezo_c StateID_Hold_Jugem initialise: +1916 = 2) */
static void tz_initializeState_Hold_Jugem(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 1916, R(0));
}

/* 0x80AB7A90: finalizeState_Hold_Jugem (daEnTogezo_c::StateID_Hold_Jugem) - (gm_en_enemies.c, togezo_state_holdjugem_final_b7a90: daEnTogezo_c StateID_Hold_Jugem finalise: the collider +328 set up again from the DOL default 0x802EE810 and added, the sensors +1556 / +1568 / +1584 flagged 0x80000000 and set on the background +492, +360 / +364 and pos.z from constants) */
static void tz_finalizeState_Hold_Jugem(GM_CTX) {
    I2_FN(0x80AB7A90u);
    R(4) = 0x802F0000u;
    R(5) = R(3) + 1520;
    R(11) = D_802EE810;
    LFS(3, D_802EE810);
    NV_R(31, 0x80AD0000u);
    LFS(2, D_802EE814);
    NV_R(31, TZ_RO_4E88);
    NV_R(30, R(3));
    LFS(1, D_802EE818);
    R(4) = R(30);
    LFS(0, D_802EE81C);
    R(10) = gm_u8(D_802EE820);
    R(9) = gm_u8(D_802EE821);
    R(8) = gm_u32(D_802EE824);
    R(7) = gm_u32(D_802EE828);
    R(6) = gm_u16(D_802EE82C);
    R(0) = gm_u32(D_802EE830);
    STFS(R(3) + 1520, 3);
    STFS(R(3) + 1524, 2);
    STFS(R(3) + 1528, 1);
    STFS(R(3) + 1532, 0);
    gm_set_u8(R(3) + 1536, R(10));
    gm_set_u8(R(3) + 1537, R(9));
    gm_set_u32(R(3) + 1540, R(8));
    gm_set_u32(R(3) + 1544, R(7));
    gm_set_u16(R(3) + 1548, R(6));
    gm_set_u32(R(3) + 1552, R(0));
    R(3) = R(3) + 328;
    BL(0x80AB7B18u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80AB7B20u, hle_ActivePhysics_AddToList);
    R(6) = gm_u32(R(30) + 1556);
    R(4) = R(30);
    R(5) = gm_u32(R(30) + 1568);
    R(3) = R(30) + 492;
    R(9) = R(6) | 0x80000000u;
    R(0) = gm_u32(R(30) + 1584);
    R(8) = R(5) | 0x80000000u;
    LFS(1, TZ_RO_4E8C);
    LFS(0, TZ_RO_4E88);
    R(0) = R(0) | 0x80000000u;
    STFS(R(30) + 364, 1);
    R(5) = R(30) + 1568;
    R(6) = R(30) + 1556;
    R(7) = R(30) + 1584;
    STFS(R(30) + 360, 0);
    gm_set_u32(R(30) + 1556, R(9));
    gm_set_u32(R(30) + 1568, R(8));
    gm_set_u32(R(30) + 1584, R(0));
    BL(0x80AB7B6Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, TZ_RO_4E90);
    STFS(R(30) + AC_POS_Z, 0);
}

/* 0x80AB7B90: executeState_Hold_Jugem (daEnTogezo_c::StateID_Hold_Jugem) - (gm_en_enemies.c, togezo_state_holdjugem_exec_b7b90: daEnTogezo_c StateID_Hold_Jugem execute: once the byte +2520 is cleared, the s16 +2188 = -3072, +248 = a constant and the DOL state 0x80353CE8 (a tail call)) */
static void tz_executeState_Hold_Jugem(GM_CTX) {
    R(0) = gm_u8(R(3) + 2520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(4) = 0x80AD0000u;
    R(0) = -3072;
    LFS(0, TZ_RO_4E94);
    R(4) = 0x80350000u;
    gm_set_u16(R(3) + 2188, R(0));
    R(4) = D_80353CE8;
    STFS(R(3) + 248, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AB7BC8: (by use) no calls */
static void tz_f7BC8(GM_CTX) {
}

/* 0x80AB7BD0: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, togezo_wall_hit_b7bd0: daEnTogezo_c slot +720: in the DOL state 0x80353CA8 changes to the DOL state 0x80353DA8) */
static void tz_vf2D0(GM_CTX) {
    I2_FN(0x80AB7BD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AB7BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353CA8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB7C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353DA8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB7C3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AB7C50: vf304 (vtable + 0x304) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, togezo_not_held_b7c50: daEnTogezo_c slot +772: 0 in Hold_Jugem 0x80B1BDD8, else 1) */
static void tz_vf304(GM_CTX) {
    I2_FN(0x80AB7C50u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB7C6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = TZ_BSS_BDD8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB7C84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80AB7CB0: dtor (vtable + 0x48) - (gm_en_enemies.c, togezo_dtor_b7cb0: daEnTogezo_c destructor: the level effect +2204 (cleaned up), the object +2168 (fn_8016A340), anim +2108, model +2044, heap allocator +2012, then the base destructor fn_80038080; freed when r4 > 0; returns this) */
static void tz_dtor(GM_CTX) {
    I2_FN(0x80AB7CB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x89Cu; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80330000u;
                    R(3) = R(31);
                    R(4) = D_80329958;
                    gm_set_u32(R(31) + 0, R(4));
                    BL(0x80AB7CFCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = 0;
                        BL(0x80AB7D10u, hle___dt__Q23EGG6EffectFv);
                    }
                }
            }
            R(3) = R(29) + 2168;
            R(4) = -1;
            BL(0x80AB7D1Cu, hle_fn_8016A340);
            { uint32_t a_ = R(29); R(3) = a_ + 0x83Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80AB7D2Cu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 2044;
            R(4) = -1;
            BL(0x80AB7D38u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 2012;
            R(4) = -1;
            BL(0x80AB7D44u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80AB7D50u, fn_80038080);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80AB7D60u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80AB7D80: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, togezo_static_init_b7d80: static initialiser of daEnTogezo_c: its state object Hold_Jugem 0x80B1BDD8 (vtable 0x80B0C508, functions from 0x80B0C4C0, name 0x80B0C4E4) registered for destruction with 0x80AB7E90) */
static void tz_staticInit(GM_CTX) {
    I2_FN(0x80AB7D80u);
    gptr sp = gm_frame_sp;
    R(7) = TZ_PROFILE;
    R(3) = TZ_PTMF;
    R(6) = TZ_PTMF + 12;
    R(5) = TZ_PTMF + 24;
    R(4) = TZ_STR_HOLD_JUGEM;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(TZ_PTMF));
    R(10) = gm_u32(TZ_PTMF + 12);
    R(12) = gm_u32(TZ_PTMF + 4);
    R(11) = gm_u32(TZ_PTMF + 8);
    R(3) = TZ_BSS_BDD8;
    R(9) = gm_u32(TZ_PTMF + 16);
    R(8) = gm_u32(TZ_PTMF + 20);
    R(7) = gm_u32(TZ_PTMF + 24);
    R(6) = gm_u32(TZ_PTMF + 28);
    R(0) = gm_u32(TZ_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AB7E04u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = TZ_BSS_BDD8;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, TZ_DATA_C508);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AB0000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80AB7E90;
    R(9) = gm_u32(sp + 24);
    R(5) = TZ_BSS_BDC8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(TZ_BSS_BDD8, R(30));
    gm_set_u32(TZ_BSS_BDE4, R(31));
    gm_set_u32(TZ_BSS_BDE8, R(12));
    gm_set_u32(TZ_BSS_BDEC, R(11));
    gm_set_u32(TZ_BSS_BDF0, R(10));
    gm_set_u32(TZ_BSS_BDF4, R(9));
    gm_set_u32(TZ_BSS_BDF8, R(8));
    gm_set_u32(TZ_BSS_BDFC, R(7));
    gm_set_u32(TZ_BSS_BE00, R(6));
    gm_set_u32(TZ_BSS_BE04, R(0));
    BL(0x80AB7E70u, __register_global_object_809A2E40);
}

/* ================================================================== daEnToridedoor_c (td, linked 0x80AB8010-0x80AB853F) */

/* 0x80AB8010: the profile's build (EN_TORIDEDOOR): new daEnToridedoor_c, its constructor inlined */
static void td_build(GM_CTX) {
    I2_FN(0x80AB8010u);
    R(3) = 1504;
    BL(0x80AB8030u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB8040u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80303658;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AB8054u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80AB8064u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80AB8070u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80B10000u;
        R(4) = TD_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = TD_VTABLE;
        gm_set_u32(R(30) + 1488, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80AB80B0: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void td_vf288(GM_CTX) {
    I2_FN(0x80AB80B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B10000u;
    R(4) = 0x80430000u;
    R(5) = TD_DATA_C55C;
    NV_R(30, 0x80B10000u);
    NV_R(29, R(3));
    R(6) = gm_u32(D_8042A038);
    R(4) = TD_DATA_C57C;
    R(3) = R(6) + 4;
    BL(0x80AB80ECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = TD_DATA_C57C;
    BL(0x80AB80FCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB8120u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80AB8128u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = TD_DATA_C57C;
    BL(0x80AB8134u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80AB8154u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80AB8170: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void td_vf28C(GM_CTX) {
    I2_FN(0x80AB8170u);
    gptr sp = gm_frame_sp;
    R(4) = TD_DATA_C57C;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AB8198u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80AB81B0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, TD_RO_4EBC);
    R(4) = R(30) + 1412;
    BL(0x80AB81C4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, TD_RO_4EBC);
    R(3) = R(30) + 1412;
    BL(0x80AB81D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80AB81F0: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void td_vf290(GM_CTX) {
    I2_FN(0x80AB81F0u);
    R(5) = TD_RO_4E98;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x80AB8218u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80AB8220u, hle_ActivePhysics_AddToList);
}

/* 0x80AB8240: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void td_vf294(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    LFS(1, TD_RO_4EC0);
    R(5) = 0x80430000u;
    LFS(0, D_8042BB08);
    FS(0, F(1) + F(0));
    LFS(2, D_8042BB0C);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 2);
    STFS(R(3) + 828, 2);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
}

/* 0x80AB8290: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void td_vf29C(GM_CTX) {
    I2_FN(0x80AB8290u);
    R(4) = 0x80AD0000u;
    LFS(1, TD_RO_4EC4);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80AB82B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u8(R(31) + 1464, R(0));
}

/* 0x80AB82D0: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void td_vf2A4(GM_CTX) {
    I2_FN(0x80AB82D0u);
    R(4) = 0x80AD0000u;
    LFS(1, TD_RO_4EC4);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80AB82F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 3;
    gm_set_u8(R(31) + 1464, R(0));
}

/* 0x80AB8310: vf2B0 (vtable + 0x2B0) (past dEn_c's slots: the class's own) */
static void td_vf2B0(GM_CTX) {
    I2_FN(0x80AB8310u);
    NV_R(31, 0x80AD0000u);
    LFS(1, TD_RO_4EBC);
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x80AB8338u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, TD_RO_4EBC);
    R(3) = R(30) + 1412;
    BL(0x80AB8344u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80AB8360: vf2AC (vtable + 0x2AC) (past dEn_c's slots: the class's own) */
static void td_vf2AC(GM_CTX) {
    I2_FN(0x80AB8360u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = R(3);
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80AB8390u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 656;
    R(7) = 0;
    BL(0x80AB83A8u, fn_80199390);
}

/* 0x80AB83C0: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void td_vf2A8(GM_CTX) {
    I2_FN(0x80AB83C0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80AB83E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 657;
    R(6) = 0;
    BL(0x80AB83FCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80AB8410: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void td_vf2A0(GM_CTX) {
    I2_FN(0x80AB8410u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80AB8438u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 655;
    R(6) = 0;
    BL(0x80AB844Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80AB8460: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void td_vf280(GM_CTX) {
    I2_FN(0x80AB8460u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB847Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353090;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB8494u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80AB84B0: dtor (vtable + 0x48) */
static void td_dtor(GM_CTX) {
    I2_FN(0x80AB84B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80AB84E8u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80AB84F4u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80AB8500u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80AB850Cu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AB851Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnTrplnWall_c (tw, linked 0x80AB8540-0x80AB8ABF) */

/* 0x80AB8540: the profile's build (EN_TRPLN_WALL): new daEnTrplnWall_c, its constructor inlined */
static void tw_build(GM_CTX) {
    I2_FN(0x80AB8540u);
    R(3) = 1600;
    BL(0x80AB8558u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB8568u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = TW_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AB857Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80AB858Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1368;
        BL(0x80AB8594u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x80AB85B0: create (vtable + 0x8) */
static void tw_create(GM_CTX) {
    I2_FN(0x80AB85B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, TW_RO_4EC8);
    NV_R(30, R(3));
    BL(0x80AB85DCu, hle_fn_3_1158B0);
    R(4) = gm_u32(R(30) + 4);
    R(3) = 0x43300000u;
    LFS(0, TW_RO_4EE8);
    R(0) = 0;
    R(4) = R(4) & 0xFu;
    LFS(2, TW_RO_4EE0);
    R(4) = R(4) + 1;
    gm_set_u32(sp + 8, R(3));
    R(3) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    { uint32_t ea_ = TW_RO_4EF8; FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30);
    LFS(1, TW_RO_4EE4);
    { uint32_t ea_ = sp + 8; FU(3) = ld64(base, ea_); }
    STFS(R(30) + AC_SCALE_Z, 0);
    FS(31, F(3) - F(4));
    STFS(R(30) + AC_SCALE_X, 2);
    FS(0, F(31) * F(1));
    gm_set_u16(R(30) + AC_ANGLE_Z, R(0));
    FU(1) = FU(31);
    STFS(R(30) + AC_SCALE_Y, 0);
    BL(0x80AB8634u, hle_fn_3_115960);
    FU(1) = FU(31) ^ 0x8000000000000000ull;
    LFS(3, TW_RO_4EEC);
    LFS(0, TW_RO_4EE0);
    R(3) = 1;
    LFS(2, TW_RO_4EF0);
    FS(0, F(0) * F(1));
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 1360, 3);
    STFS(R(30) + 1364, 0);
}

/* 0x80AB8680: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void tw_f8680(GM_CTX) {
    I2_FN(0x80AB8680u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AB86B4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B10000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B10000u);
    R(5) = TW_DATA_C854;
    R(4) = TW_DATA_C868;
    R(3) = R(3) + 4;
    BL(0x80AB86D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = TW_DATA_C868;
    BL(0x80AB86E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB8704u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80AB870Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80AB8714u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AB8730: (by use) calls set, entry */
static void tw_f8730(GM_CTX) {
    I2_FN(0x80AB8730u);
    R(5) = 0x80AD0000u;
    R(7) = 0x80AC0000u;
    R(5) = TW_RO_4EC8;
    FU(4) = FU(1) ^ 0x8000000000000000ull;
    LFS(1, TW_RO_4F00);
    NV_R(31, R(3));
    LFS(2, TW_RO_4F04);
    R(4) = R(31);
    LFS(3, TW_RO_4F08);
    R(7) = D_80AB87B0;
    R(5) = 0;
    R(6) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 1368;
    BL(0x80AB8784u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 1;
    gm_set_u32(R(31) + 1576, R(0));
    R(3) = R(31) + 1368;
    BL(0x80AB8794u, hle_entry__9dBg_ctr_cFv);
}

/* 0x80AB87B0: (by use) 1 call to the row's own */
static void tw_f87B0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(5) = 0x80AD0000u;
    LFS(0, R(3) + AC_POS_X);
    LFS(1, TW_RO_4EEC);
    LFS(2, R(4) + AC_POS_X);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = 0x80AD0000u;
        LFS(0, TW_RO_4EC8);
        FU(1) = FU(0) ^ 0x8000000000000000ull;
    } else {
        R(5) = 0x80AD0000u;
        LFS(1, TW_RO_4EC8);
    }
    hle_fn_3_115A30(ctx, base); return;
}

/* 0x80AB87F4: (by use) no calls */
static void tw_f87F4(GM_CTX) {
}

/* 0x80AB8800: (by use) calls fn_801472D0; 1 virtual / pointer call */
static void tw_f8800(GM_CTX) {
    I2_FN(0x80AB8800u);
    int skip_80AB8890 = 0;
    int skip_80AB8898 = 0;
    R(5) = TW_RO_4EC8;
    FU(30) = FU(1);
    NV_R(31, R(4));
    R(0) = gm_u32(R(4) + 4240);
    LFS(2, R(4) + AC_SPEED_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, TW_RO_4F04);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) skip_80AB8890 = 1;
        if (!skip_80AB8890) {
            R(3) = TW_RO_4EC8;
            LFS(0, TW_RO_4F0C);
            LFS(1, TW_RO_4ECC);
            FS(31, F(2) + F(1));
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 1)) skip_80AB8898 = 1;
            if (!skip_80AB8898) {
                FU(31) = FU(0);
                skip_80AB8898 = 1;
            }
        }
    }
    if (!skip_80AB8890 && !skip_80AB8898) {
        LFS(0, TW_RO_4F04);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = TW_RO_4EC8;
            LFS(31, TW_RO_4ED0);
            skip_80AB8898 = 1;
        }
        if (!skip_80AB8898) {
            R(3) = TW_RO_4EC8;
            LFS(31, TW_RO_4ED4);
            skip_80AB8898 = 1;
        }
    }
    if (!skip_80AB8898) {
        LFS(0, TW_RO_4F00);
        FS(31, F(0) * F(2));
    }
    R(3) = R(31);
    R(4) = 60;
    R(5) = 0;
    BL(0x80AB88A8u, hle_fn_801472D0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(1) = FU(31);
    FU(2) = FU(30);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1020);
    R(4) = 1;
    R(5) = 2;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB88D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AB8900: execute (vtable + 0x20) */
static void tw_execute(GM_CTX) {
    I2_FN(0x80AB8900u);
    NV_R(31, R(3));
    R(3) = R(3) + 1368;
    BL(0x80AB891Cu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AB8928u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AB8940: draw (vtable + 0x2C) */
static void tw_draw(GM_CTX) {
    I2_FN(0x80AB8940u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + 1364);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 1360);
    FS(2, F(3) + F(2));
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    FS(1, F(1) + F(0));
    BL(0x80AB8978u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + AC_ANGLE_Z);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB898Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AB8998u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80AB89A4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AB89B0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB89C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AB89E0: doDelete (vtable + 0x14) */
static void tw_doDelete(GM_CTX) {
    I2_FN(0x80AB89E0u);
    NV_R(31, R(3));
    BL(0x80AB89F8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB8A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + 1368;
    BL(0x80AB8A20u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80AB8A40: dtor (vtable + 0x48) */
static void tw_dtor(GM_CTX) {
    I2_FN(0x80AB8A40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1368;
        BL(0x80AB8A70u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80AB8A7Cu, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AB8A88u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AB8A94u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AB8AA4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnUnizoo_c (uz, linked 0x80AB8AC0-0x80ABB61F) */

/* 0x80AB8AC0: the profile's build (EN_UNIZOO): new daEnUnizoo_c, its constructor inlined - (gm_en_enemies.c, unizoo_build_b8ac0: build function of profile 0x11C (0x80B0CAF8), the unizo class: allocates 1648 bytes, dEn_c's constructor, the vtable 0x80B0CE48, the interface vtable 0x80B0D0C8 at +1316 with +1320 = this, heap allocator +1324, model +1356, anim +1420, the texture pattern +1476 with its allocator +1488; returns the object or 0) */
static void uz_build(GM_CTX) {
    I2_FN(0x80AB8AC0u);
    R(3) = 1648;
    BL(0x80AB8AE0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB8AF0u, hle___ct__5dEn_cFv);
        R(3) = 0x80B10000u;
        R(4) = 0x80B10000u;
        R(3) = UZ_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        R(4) = UZ_DATA_D0C8;
        gm_set_u32(R(30) + 1316, R(4));
        R(3) = R(30) + 1324;
        gm_set_u32(R(30) + 1320, R(30));
        BL(0x80AB8B14u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1352, R(31));
        R(3) = R(30) + 1356;
        BL(0x80AB8B24u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1420);
        R(3) = R(29);
        BL(0x80AB8B30u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80330000u;
        R(4) = UZ_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1476, R(3));
        R(3) = R(30) + 1488;
        gm_set_u32(R(30) + 1480, R(31));
        gm_set_u32(R(30) + 1484, R(31));
        BL(0x80AB8B58u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1476, R(3));
        gm_set_u32(R(30) + 1516, R(31));
    }
    R(3) = R(30);
}

/* 0x80AB8B90: (by use) referenced from 0x80B0D0D0 (a callback); calls __dl */
static void uz_callback_8B90(GM_CTX) {
    I2_FN(0x80AB8B90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80AB8BB8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80AB8BD0: the profile's build (EN_UNIRA): new daEnUnizoo_c, its constructor inlined */
static void uz_buildUnira(GM_CTX) {
    I2_FN(0x80AB8BD0u);
    R(3) = 1648;
    BL(0x80AB8BF0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AB8C00u, hle___ct__5dEn_cFv);
        R(3) = 0x80B10000u;
        R(4) = 0x80B10000u;
        R(3) = UZ_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        R(4) = UZ_DATA_D0C8;
        gm_set_u32(R(30) + 1316, R(4));
        R(3) = R(30) + 1324;
        gm_set_u32(R(30) + 1320, R(30));
        BL(0x80AB8C24u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1352, R(31));
        R(3) = R(30) + 1356;
        BL(0x80AB8C34u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1420);
        R(3) = R(29);
        BL(0x80AB8C40u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80330000u;
        R(4) = UZ_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1476, R(3));
        R(3) = R(30) + 1488;
        gm_set_u32(R(30) + 1480, R(31));
        gm_set_u32(R(30) + 1484, R(31));
        BL(0x80AB8C68u, hle___ct__12mAllocator_cFv);
        R(4) = 0x80330000u;
        R(3) = 0x80B10000u;
        R(4) = D_80329548;
        gm_set_u32(R(30) + 1476, R(4));
        R(3) = UZ_VTABLE0;
        gm_set_u32(R(30) + 1516, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80AB8CB0: dtor (vtable + 0x48) - (gm_en_enemies.c, unizoo_dtor_b8cb0: destructor of the unizo class (vtable 0x80B0CE48): the anmTexPat_c +1476, anim +1420, model +1356, heap allocator +1324, then dEn_c's destructor; freed when r4 > 0; returns this) */
static void uz_dtor(GM_CTX) {
    I2_FN(0x80AB8CB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1476;
        BL(0x80AB8CE0u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x58Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AB8CF0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1356;
        R(4) = -1;
        BL(0x80AB8CFCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1324;
        R(4) = -1;
        BL(0x80AB8D08u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AB8D14u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AB8D24u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AB8D40: create (vtable + 0x8) - (gm_en_enemies.c, unizoo_create_b8d40: create shared by the two unizo classes (vtables 0x80B0CBC8 and 0x80B0CE48): +1576 = 1 for profile 0x11D, else 0 (smaller scale and freezeMgr setSomething(2, 0, 5)); direction +840 = settings bits 8-11, mode +1560 = bits 0-3, the model setup fn_3_116BF0; the travel limits +1540 / +1544 around +1548 (y for mode 0, else x) from a constant times bits 4-7; the collider +328 (0x80AD4F70) added (flag 0x100 of +384 for the big one), +1552, the visible box, +832 / +836; then Wait 0x80B1BE18 (range 0, mode 2), Udmove 0x80B1BE58 (mode 0) or Lrmove 0x80B1BE98; returns 1) */
static void uz_create(GM_CTX) {
    I2_FN(0x80AB8D40u);
    gptr sp = gm_frame_sp;
    int skip_80AB8F6C = 0;
    int skip_80AB8F84 = 0;
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    R(4) = 0x43300000u;
    NV_R(29, 0x80B20000u);
    NV_R(30, 0x80B10000u);
    cr_cmp_u(ctx, 0, R(0), 0x11Du);
    NV_R(31, 0x80AD0000u);
    R(0) = 0;
    gm_set_u32(sp + 8, R(4));
    NV_R(28, R(3));
    NV_R(29, UZ_BSS_BE08);
    gm_set_u32(sp + 16, R(4));
    NV_R(30, UZ_PROFILE);
    NV_R(31, UZ_RO_4F10);
    gm_set_u32(R(3) + 1576, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1576, R(0));
    }
    R(5) = gm_u32(R(3) + 4);
    LFS(0, UZ_RO_4F94);
    R(4) = rotl32(R(5), 24) & 0xFu;
    R(0) = R(5) & 0xFu;
    gm_set_u8(R(3) + 840, R(4));
    NV_R(27, rotl32(R(5), 28) & 0xFu);
    gm_set_u32(R(3) + 1560, R(0));
    STFS(R(3) + 1556, 0);
    R(3) = R(28);
    BL(0x80AB8DC0u, hle_fn_3_116BF0);
    R(0) = gm_u32(R(28) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(0, UZ_DATA_CB20);
        STFS(R(28) + AC_SCALE_X, 0);
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
    } else {
        LFS(0, UZ_DATA_CB10);
        R(3) = R(28) + 1156;
        STFS(R(28) + AC_SCALE_X, 0);
        R(4) = 2;
        R(5) = 0;
        R(6) = 5;
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
        BL(0x80AB8E04u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    }
    R(0) = gm_u32(R(28) + 1560);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(sp + 12, R(27));
        LFS(2, R(28) + AC_POS_Y);
        gm_set_u32(sp + 20, R(27));
        { uint32_t ea_ = UZ_RO_4FA0; FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(4));
        LFS(3, UZ_RO_4F98);
        FS(0, F(0) - F(4));
        STFS(R(28) + 1548, 2);
        FS(1, F(3) * F(1));
        FS(0, F(3) * F(0));
        FS(1, F(2) - F(1));
        FS(0, F(2) + F(0));
        STFS(R(28) + 1540, 1);
        STFS(R(28) + 1544, 0);
    } else {
        gm_set_u32(sp + 12, R(27));
        LFS(2, R(28) + AC_POS_X);
        gm_set_u32(sp + 20, R(27));
        { uint32_t ea_ = UZ_RO_4FA0; FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(1, F(1) - F(4));
        LFS(3, UZ_RO_4F98);
        FS(0, F(0) - F(4));
        STFS(R(28) + 1548, 2);
        FS(1, F(3) * F(1));
        FS(0, F(3) * F(0));
        FS(1, F(2) - F(1));
        FS(0, F(2) + F(0));
        STFS(R(28) + 1540, 1);
        STFS(R(28) + 1544, 0);
    }
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = UZ_RO_4F70;
    BL(0x80AB8EA4u, hle_ActivePhysics_InitWithStruct);
    R(0) = 1;
    gm_set_u8(R(28) + 486, R(0));
    R(3) = R(28) + 328;
    BL(0x80AB8EB4u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(28) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(28) + 384);
        R(0) = R(0) | 0x100u;
        gm_set_u16(R(28) + 384, R(0));
    }
    R(3) = 0x80430000u;
    R(4) = UZ_RO_4F60;
    LFS(1, UZ_RO_4F9C);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    LFS(0, D_8042BB08);
    R(0) = 0;
    LFS(2, UZ_DATA_CB14);
    FS(0, F(1) + F(0));
    LFS(4, UZ_RO_4F64);
    LFS(5, UZ_RO_4F60);
    LFS(1, UZ_RO_4F6C);
    LFS(3, UZ_RO_4F68);
    STFS(R(28) + 1552, 2);
    STFS(R(28) + 800, 5);
    STFS(R(28) + 804, 4);
    STFS(R(28) + 792, 3);
    STFS(R(28) + 796, 1);
    STFS(R(28) + 832, 0);
    STFS(R(28) + 836, 0);
    gm_set_u8(R(28) + 877, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 1560);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80AB8F6C = 1;
        if (!skip_80AB8F6C) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = UZ_BSS_BE58;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AB8F68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_80AB8F84 = 1;
        }
    }
    if (!skip_80AB8F6C && !skip_80AB8F84) {
        R(0) = 2;
        gm_set_u32(R(28) + 1560, R(0));
        R(3) = R(28);
        R(4) = UZ_BSS_BE18;
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB8F40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_80AB8F84 = 1;
    }
    if (!skip_80AB8F84) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = UZ_BSS_BE98;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB8F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
    R(11) = sp + 48;
}

/* 0x80AB8FA0: execute (vtable + 0x20) - (gm_en_enemies.c, unizoo_execute_b8fa0: execute shared by the two unizo classes: counts +1588 down, sets the anim rates (also the texture pattern for +1576 = 0), runs the state manager +916; in Wait, Udmove or Lrmove fn_3_116E50 before and fn_3_1170C0 after; the collider size +364 / +368 from +1552 and the scale (scaled again for the big one); fn_3_116AB0; checkZoneBoundaries(0); returns 1) */
static void uz_execute(GM_CTX) {
    I2_FN(0x80AB8FA0u);
    NV_R(31, UZ_BSS_BE08);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1588);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1588, R(0));
    }
    R(0) = gm_u32(R(3) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(29, 0x80B10000u);
        R(3) = R(3) + 1420;
        LFS(1, UZ_DATA_CB24);
        BL(0x80AB8FF8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, UZ_DATA_CB24);
        R(3) = R(30) + 1476;
        R(4) = 0;
        BL(0x80AB9008u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        R(4) = 0x80B10000u;
        R(3) = R(3) + 1420;
        LFS(1, UZ_DATA_CB28);
        BL(0x80AB901Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB9030u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    NV_R(29, 1);
    NV_R(28, 1);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB904Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = UZ_BSS_BE18;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB9060u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB9084u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = UZ_BSS_BE58;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB9098u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(28, 0);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB90C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = UZ_BSS_BE98;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB90DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AB9100u, hle_fn_3_116E50);
    }
    R(0) = gm_u32(R(30) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(30) + 1552);
        R(3) = 0x80AD0000u;
        LFS(1, R(30) + AC_SCALE_Y);
        LFS(0, R(30) + AC_SCALE_X);
        FS(2, F(3) * F(1));
        LFS(1, UZ_RO_4FA8);
        FS(0, F(3) * F(0));
        FS(2, F(1) * F(2));
        FS(0, F(1) * F(0));
        STFS(R(30) + 368, 2);
        STFS(R(30) + 364, 0);
    } else {
        LFS(2, R(30) + 1552);
        LFS(1, R(30) + AC_SCALE_Y);
        LFS(0, R(30) + AC_SCALE_X);
        FS(1, F(2) * F(1));
        FS(0, F(2) * F(0));
        STFS(R(30) + 368, 1);
        STFS(R(30) + 364, 0);
    }
    R(3) = R(30);
    BL(0x80AB9160u, hle_fn_3_116AB0);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    NV_R(28, 1);
    NV_R(29, 1);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB917Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = UZ_BSS_BE18;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB9190u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB91B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = UZ_BSS_BE58;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB91C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB91F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = UZ_BSS_BE98;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB920Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(28, 0);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AB9230u, hle_fn_3_1170C0);
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80AB923Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AB9260: draw (vtable + 0x2C) - (gm_en_enemies.c, unizoo_draw_b9260: draw shared by the two unizo classes: the model +1356 vfunc +20; returns 1) */
static void uz_draw(GM_CTX) {
    I2_FN(0x80AB9260u);
    { uint32_t ea_ = R(3) + 1356; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB927Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AB9290: doDelete (vtable + 0x14) - (gm_en_enemies.c, unizoo_ret1_b9290: slot +20 (doDelete) shared by the two unizo classes: returns 1) */
static void uz_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AB92A0: Normal_VsPlHitCheck (vtable + 0xF8) - (gm_en_enemies.c, unizoo_collide_actor_b92a0: slot +248 shared by the two unizo classes, a collision: the vfunc +1012 of the actor of the collider r5 (its +4) with this and 0; a tail call) */
static void uz_Normal_VsPlHitCheck(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(5) + 4);
    R(5) = 0;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AB92C0: Normal_VsEnHitCheck (vtable + 0xF4) */
static void uz_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80AB92C0u);
    NV_R(29, R(4));
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB92F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = UZ_BSS_BE98;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB9310u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB9334u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = UZ_BSS_BE58;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB934Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(30) + FB_PROF_NAME);
            R(3) = gm_u16(R(31) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0x11Cu);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(3), 0x11Cu);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0x80AD0000u;
                    LFS(0, R(29) + 92);
                    LFS(1, UZ_RO_4FAC);
                    LFS(3, R(29) + 124);
                    FS(2, F(1) * F(0));
                    LFS(0, R(30) + AC_POS_X);
                    FS(1, F(1) * F(3));
                    FS(0, F(0) + F(2));
                    STFS(R(30) + AC_POS_X, 0);
                    LFS(0, R(30) + AC_POS_Y);
                    FS(0, F(0) + F(1));
                    STFS(R(30) + AC_POS_Y, 0);
                }
            }
        }
    }
}

/* 0x80AB93D0: hitCallback_Star (vtable + 0x100) */
static void uz_hitCallback_Star(GM_CTX) {
    I2_FN(0x80AB93D0u);
    R(6) = 0x80B10000u;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(0, UZ_DATA_CB10);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 328;
    BL(0x80AB9410u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80AB9420u, collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009F840);
}

/* 0x80AB9440: hitCallback_Large (vtable + 0x108) */
static void uz_hitCallback_Large(GM_CTX) {
    I2_FN(0x80AB9440u);
    R(6) = 0x80B10000u;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(0, UZ_DATA_CB10);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 328;
    BL(0x80AB9480u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80AB9490u, _vf108__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FE40);
}

/* 0x80AB94B0: hitCallback_Fire (vtable + 0x130) */
static void uz_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80AB94B0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80B10000u;
        LFS(0, UZ_DATA_CB10);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        STFS(R(3) + AC_SCALE_Z, 0);
        R(3) = R(3) + 328;
        BL(0x80AB94FCu, hle_removeFromList__13ActivePhysicsFv);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80AB950Cu, collisionCat1_Fireball_E_Explosion__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A08D0);
    } else {
        BL(0x80AB9514u, fn_80097E50);
    }
    R(3) = 1;
}

/* 0x80AB9540: hitCallback_Shell (vtable + 0x12C) */
static void uz_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80AB9540u);
    R(0) = gm_u32(R(3) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = 0x80B10000u;
        LFS(0, UZ_DATA_CB10);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        STFS(R(3) + AC_SCALE_Z, 0);
        BL(0x80AB9570u, collisionCat9_RollingObject__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0700);
    }
    R(3) = 1;
}

/* 0x80AB9590: hitCallback_Ice (vtable + 0x134) */
static void uz_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80AB9590u);
    R(0) = gm_u32(R(3) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80AB95ACu, hle_collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    } else {
        BL(0x80AB95B4u, hle_fn_80097EA0);
    }
    R(3) = 1;
}

/* 0x80AB95D0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void uz_CreateIceActors(GM_CTX) {
    I2_FN(0x80AB95D0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = UZ_RO_4F10;
    LFS(2, UZ_RO_4FB4);
    R(0) = 0;
    R(4) = sp + 44;
    LFS(0, UZ_RO_4FB0);
    LFS(5, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 32, 3);
    FS(4, F(1) - F(0));
    LFS(1, UZ_RO_4FB8);
    gm_set_u32(sp + 48, R(0));
    LFS(0, UZ_RO_4FBC);
    gm_set_u32(sp + 52, R(0));
    gm_set_u32(sp + 56, R(0));
    gm_set_u32(sp + 60, R(0));
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 96, R(0));
    gm_set_u32(sp + 100, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(sp + 20, 2);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 48, 3);
    STFS(sp + 52, 4);
    STFS(sp + 56, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 60, 2);
    STFS(sp + 64, 2);
    STFS(sp + 68, 1);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x80AB96B4u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80AB96D0u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80AB96F0: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void uz_vf230(GM_CTX) {
    I2_FN(0x80AB96F0u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0x80AD0000u);
        R(4) = 0;
        LFS(1, UZ_RO_4FBC);
        R(3) = R(3) + 1476;
        BL(0x80AB9728u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, UZ_RO_4FBC);
        R(3) = R(30) + 1420;
        BL(0x80AB9734u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(3) = 0x80B10000u;
        LFS(0, UZ_DATA_CB10);
        STFS(R(30) + AC_SCALE_X, 0);
        STFS(R(30) + AC_SCALE_Y, 0);
        STFS(R(30) + AC_SCALE_Z, 0);
    }
}

/* 0x80AB9760: (by use) calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_802418B0, fn_80241BE0, fn_80241A00 */
static void uz_f9760(GM_CTX) {
    I2_FN(0x80AB9760u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(6);
    NV_R(29, R(5));
    BL(0x80AB9788u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = UZ_DATA_CB4C;
    BL(0x80AB97B0u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = sp + 20;
        BL(0x80AB97C4u, hle_fn_802418B0);
        R(5) = gm_u32(R(30) + 4);
        R(3) = 0x80AD0000u;
        LFS(0, UZ_RO_4FC0);
        R(3) = R(29);
        LFS(2, R(5) + 1524);
        R(4) = sp + 20;
        LFS(1, sp + 20);
        FS(2, F(0) + F(2));
        LFS(0, sp + 24);
        FS(1, F(1) + F(2));
        STFS(sp + 20, 1);
        LFS(1, R(5) + 1520);
        FS(0, F(0) + F(1));
        STFS(sp + 24, 0);
        BL(0x80AB9800u, hle_fn_80241BE0);
    }
    NV_R(30, gm_u32(R(30) + 4));
    R(0) = gm_u32(R(30) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + R(0);
        } else {
            R(3) = 0;
        }
        R(4) = UZ_DATA_CB50;
        BL(0x80AB9834u, hle_strcmp);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(30) + 1556);
            R(3) = R(29);
            STFS(sp + 8, 0);
            R(4) = sp + 8;
            STFS(sp + 12, 0);
            STFS(sp + 16, 0);
            BL(0x80AB9858u, fn_80241A00);
        }
    }
}

/* 0x80AB9880: (gm_en_enemies.c, unizoo_calc_model_b9880: unizo model matrix: the matrix +124 from the position (fn_80064AF0) with rotations X, Y, Z, given to the model +1356 with the scale +1124.. and calcWorld; the translation of node 2 (big one, +1576 = 1) or node 1 kept at +1528..+1536) */
static void uz_calcModel(GM_CTX) {
    I2_FN(0x80AB9880u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 40;
    gm_set_u16(sp + 24, R(0));
    BL(0x80AB98D4u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80AB98E8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AB98FCu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AB9910u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AB9924u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1356;
    R(4) = R(31) + 124;
    BL(0x80AB9930u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1356;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80AB9954u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1356;
    R(4) = 0;
    BL(0x80AB9960u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = gm_u32(R(31) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1356;
        R(5) = sp + 56;
        R(4) = 2;
        BL(0x80AB997Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    } else {
        R(3) = R(31) + 1356;
        R(5) = sp + 56;
        R(4) = 1;
        BL(0x80AB9990u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    }
    LFS(2, sp + 100);
    LFS(1, sp + 84);
    LFS(0, sp + 68);
    STFS(R(31) + 1528, 0);
    STFS(R(31) + 1532, 1);
    STFS(R(31) + 1536, 2);
}

/* 0x80AB99C0: (gm_en_enemies.c, unizoo_model_setup_b99c0: unizo model setup: frame heap on +1324, the archive and brres by +1576 (unizo or unizoBig, "g3d/unizo.brres" or "g3d/unizoBig.brres", tables 0x80B0CB70 / 0x80B0CBA0) as +1352, the model from 0x80B0CBA8 set up at +1356 with the option from 0x80AD4FC8 (fn_80064BD0; fn_8016A000 with +1316 for the big one), the chr anim from 0x80B0CBB8 +1420 bound; for the small one the texture pattern from 0x80B0CBC0 at +1476 bound with frame and rate; the heap adjusted) */
static void uz_modelSetup(GM_CTX) {
    I2_FN(0x80AB99C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80B10000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(30, R(3));
    NV_R(31, UZ_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1324;
    BL(0x80AB99FCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(30) + 1576);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = UZ_DATA_CB70;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = UZ_DATA_CBA0;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x80AB9A24u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1576);
    R(4) = UZ_DATA_CBA8;
    gm_set_u32(R(30) + 1352, R(3));
    R(3) = R(30) + 1352;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80AB9A40u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(30) + 1576);
    R(4) = UZ_RO_4FC8;
    NV_R(27, R(3));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 24, R(3));
    R(6) = gm_u32(R(4) + R(0));
    R(3) = R(30) + 1356;
    R(4) = sp + 24;
    R(5) = R(30) + 1324;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AB9A74u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1356;
    BL(0x80AB9A7Cu, hle_sub_80064BD0);
    R(0) = gm_u32(R(30) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1356;
        R(4) = R(30) + 1316;
        BL(0x80AB9A94u, hle_fn_8016A000);
    }
    R(0) = gm_u32(R(30) + 1576);
    R(4) = UZ_DATA_CBB8;
    R(3) = R(30) + 1352;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80AB9AACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(28, R(3));
    R(3) = R(30) + 1420;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(27));
    R(5) = sp + 16;
    R(6) = R(30) + 1324;
    R(7) = 0;
    BL(0x80AB9AD0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(28));
    R(3) = R(30) + 1420;
    R(4) = R(30) + 1356;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x80AB9AE8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(28, 0x80AD0000u);
    R(3) = R(30) + 1356;
    LFS(1, UZ_RO_4F94);
    R(4) = R(30) + 1420;
    BL(0x80AB9AFCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(30) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = UZ_DATA_CBC0;
        R(4) = gm_u32(R(3) + R(0));
        R(3) = R(30) + 1352;
        BL(0x80AB9B1Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(29, R(3));
        R(3) = R(30) + 1476;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(27));
        R(5) = sp + 8;
        R(6) = R(30) + 1324;
        R(7) = 0;
        R(8) = 1;
        BL(0x80AB9B44u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
        gm_set_u32(sp + 28, R(29));
        R(3) = R(30) + 1476;
        R(4) = R(30) + 1356;
        R(5) = sp + 28;
        R(6) = 0;
        R(7) = 0;
        BL(0x80AB9B60u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(30) + 1356);
        R(3) = R(30) + 1356;
        R(4) = R(30) + 1476;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB9B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, UZ_RO_4F94);
        R(3) = R(30) + 1476;
        R(4) = 0;
        BL(0x80AB9B88u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, UZ_DATA_CB24);
        R(3) = R(30) + 1476;
        R(4) = 0;
        BL(0x80AB9B98u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(30) + 1324;
    BL(0x80AB9BA0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x80AB9BC0: (by use) 2 virtual / pointer calls - (gm_en_enemies.c, unizoo_play_anims_b9bc0: unizo: the texture pattern +1476 vfunc +20 for the small one (+1576 = 0), then the model +1356 vfunc +28) */
static void uz_playAnims(GM_CTX) {
    I2_FN(0x80AB9BC0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 1476; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AB9BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1356);
    R(3) = R(31) + 1356;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AB9C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AB9C20: (gm_en_enemies.c, unizoo_look_at_player_b9c20: unizo: with the nearest player (CalculateDistanceFromActorsNextPosToFurthestPlayer), the small one far from it (distance over a constant) eases rot.y +258 and rot.x +256 back to 0 (step 256); otherwise the angle to the player (fn_801611C0) gives +1520 / +1524 by its sine and cosine, and rot.y / rot.x ease toward the scaled x and y offsets (step 128, or 256 and other factors for the big one)) */
static void uz_lookAtPlayer(GM_CTX) {
    I2_FN(0x80AB9C20u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 24;
    NV_R(31, R(3));
    NV_R(29, UZ_RO_4F10);
    NV_R(28, UZ_PROFILE);
    BL(0x80AB9C58u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1576);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(3);
            R(3) = sp + 32;
            BL(0x80AB9C78u, hle_Actor_GetVec3WithValuesAdded);
            LFS(3, sp + 36);
            LFS(2, R(31) + AC_POS_Y);
            LFS(1, sp + 32);
            LFS(0, R(31) + AC_POS_X);
            FS(2, F(3) - F(2));
            FS(0, F(1) - F(0));
            FU(1) = FU(2) & ~0x8000000000000000ull;
            FU(2) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(1));
            F(1) = frsp(F(2));
            STFS(sp + 20, 0);
            FS(0, F(0) * F(0));
            STFS(sp + 16, 1);
            FS(1, F(1) * F(1));
            FS(1, F(1) + F(0));
            BL(0x80AB9CB8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            LFS(0, UZ_DATA_CB40);
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                R(3) = sp + 14;
                gm_set_u16(sp + 14, R(0));
                R(4) = 0;
                R(5) = 256;
                BL(0x80AB9CE4u, hle_SmoothRotation__FPsss);
                R(0) = (uint32_t)(int16_t)gm_u16(sp + 14);
                R(3) = sp + 14;
                gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                R(4) = 0;
                R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
                R(5) = 256;
                gm_set_u16(sp + 14, R(0));
                BL(0x80AB9D04u, hle_SmoothRotation__FPsss);
                R(0) = (uint32_t)(int16_t)gm_u16(sp + 14);
                gm_set_u16(R(31) + AC_ANGLE_X, R(0));
                return;
            }
        }
        LFS(0, sp + 24);
        LFS(2, sp + 28);
        FU(1) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80AB9D20u, hle_fn_801611C0);
        gm_set_u16(sp + 10, R(3));
        R(4) = sp + 10;
        NV_R(30, R(3));
        { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, UZ_RO_4FD0);
        FS(1, F(0) * F(1));
        BL(0x80AB9D3Cu, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, UZ_RO_4FD4);
        R(3) = sp + 8;
        LFS(3, UZ_DATA_CB2C);
        LFS(2, UZ_RO_4FC0);
        FS(0, F(0) * F(1));
        FS(1, F(3) * F(2));
        FS(0, F(1) * F(0));
        STFS(R(31) + 1520, 0);
        gm_set_u16(sp + 8, R(30));
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, UZ_RO_4FD0);
        FS(1, F(0) * F(1));
        BL(0x80AB9D70u, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(0, UZ_RO_4FD4);
        R(5) = 128;
        R(0) = gm_u32(R(31) + 1576);
        FS(0, F(0) * F(1));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        STFS(R(31) + 1524, 0);
        LFS(1, UZ_DATA_CB30);
        LFS(2, UZ_DATA_CB34);
        if (CR_BIT(ctx, 2)) {
            LFS(1, UZ_RO_4FD8);
            R(5) = 256;
            LFS(2, UZ_RO_4FDC);
        }
        LFS(0, sp + 24);
        R(3) = sp + 12;
        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        FS(0, F(0) * F(1));
        gm_set_u16(sp + 12, R(0));
        FS(0, F(0) / F(2));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        R(4) = (uint32_t)(int16_t)R(0);
        BL(0x80AB9DCCu, hle_SmoothRotation__FPsss);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 12);
        R(5) = 128;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = gm_u32(R(31) + 1576);
        LFS(1, UZ_DATA_CB38);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        LFS(2, UZ_DATA_CB3C);
        if (CR_BIT(ctx, 2)) {
            LFS(1, UZ_RO_4FD8);
            R(5) = 256;
            LFS(2, UZ_RO_4FDC);
        }
        LFS(0, sp + 28);
        R(3) = sp + 12;
        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        gm_set_u16(sp + 12, R(0));
        FS(0, F(0) * F(1));
        FS(0, F(0) / F(2));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        R(4) = (uint32_t)(int16_t)R(0);
        BL(0x80AB9E28u, hle_SmoothRotation__FPsss);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 12);
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    }
}

/* 0x80AB9E50: vf224 (vtable + 0x224) (dEn_c's slot: _vf224) */
static void uz_vf224(GM_CTX) {
    R(0) = gm_u32(R(3) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(5) = 0x80430000u;
        R(4) = gm_u32(D_8042C298);
        R(3) = R(3) + 1124;
        LFS(1, D_8042C29C);
        begin__12dEnBoyoMng_cFif_8009EA30(ctx, base); return;
    }
    R(4) = 0x80AD0000u;
    R(3) = R(3) + 1124;
    LFS(1, UZ_RO_4FE0);
    R(4) = 16;
    begin__12dEnBoyoMng_cFif_8009EA30(ctx, base); return;
}

/* 0x80AB9E90: (gm_en_enemies.c, unizoo_bubbles_b9e90: unizo: fn_3_117250; counts +1572 down and at 0 rearms 64 and calls fn_80078470 on dBg_c::m_bg_p with 3 (big) or 1, 1 and the point +1528; while +1612 is set counts +1620 down calling fn_80078470 with 10 each frame, clearing +1612 / +1620 at 1; for the big one with +1616 set, +1556 grows by a step to a limit (then +1640 = 1) and shrinks back to its base (then +1616 and +1640 cleared)) */
static void uz_bubbles(GM_CTX) {
    I2_FN(0x80AB9E90u);
    NV_R(31, UZ_RO_4F10);
    NV_R(30, R(3));
    BL(0x80AB9EB4u, hle_fn_3_117250);
    R(3) = gm_u32(R(30) + 1572);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 1572, R(0));
    }
    R(0) = gm_u32(R(30) + 1572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1576);
        R(3) = 64;
        gm_set_u32(R(30) + 1572, R(3));
        R(4) = 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(4) = 3;
        }
        R(3) = 0x80430000u;
        LFS(1, R(30) + 1528);
        R(3) = gm_u32(D_80429DD0);
        R(5) = 1;
        LFS(2, R(30) + 1532);
        BL(0x80AB9F08u, hle_fn_80078470);
    }
    R(0) = gm_u32(R(30) + 1612);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 1620);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 1620, R(0));
        }
        R(0) = gm_u32(R(30) + 1620);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 1576);
            R(4) = 1;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(4) = 3;
            }
            R(3) = 0x80430000u;
            LFS(1, R(30) + 1528);
            R(3) = gm_u32(D_80429DD0);
            R(5) = 10;
            LFS(2, R(30) + 1532);
            BL(0x80AB9F60u, hle_fn_80078470);
            R(0) = gm_u32(R(30) + 1620);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(30) + 1612, R(0));
                gm_set_u32(R(30) + 1620, R(0));
            }
        }
    }
    R(0) = gm_u32(R(30) + 1616);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1576);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 1640);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(2, R(30) + 1556);
                LFS(1, UZ_RO_4FE4);
                LFS(0, UZ_RO_4FE8);
                FS(1, F(2) + F(1));
                STFS(R(30) + 1556, 1);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    STFS(R(30) + 1556, 0);
                    gm_set_u8(R(30) + 1640, R(0));
                }
            } else {
                LFS(2, R(30) + 1556);
                LFS(1, UZ_RO_4FE4);
                LFS(0, UZ_RO_4F94);
                FS(1, F(2) - F(1));
                STFS(R(30) + 1556, 1);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    STFS(R(30) + 1556, 0);
                    gm_set_u32(R(30) + 1616, R(0));
                    gm_set_u8(R(30) + 1640, R(0));
                }
            }
        }
    }
}

/* 0x80ABA020: (gm_en_enemies.c, unizoo_start_burst_ba020: unizo: when fn_800665A0(dActorMng_c::m_instance) answers and +1612 is 0, sets +1612 = +1616 = 1, +1640 = 0, +1620 = 2) */
static void uz_startBurst(GM_CTX) {
    I2_FN(0x80ABA020u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(D_80429D40);
    BL(0x80ABA040u, fn_800665A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1612);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 1;
            R(3) = 0;
            R(0) = 2;
            gm_set_u32(R(31) + 1612, R(4));
            gm_set_u32(R(31) + 1616, R(4));
            gm_set_u8(R(31) + 1640, R(3));
            gm_set_u32(R(31) + 1620, R(0));
        }
    }
}

/* 0x80ABA090: (by use) calls checkWater, setWaterInWave */
static void uz_fA090(GM_CTX) {
    I2_FN(0x80ABA090u);
    gptr sp = gm_frame_sp;
    R(5) = UZ_RO_4F10;
    NV_R(31, R(3));
    LFS(0, R(3) + 1548);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(2, R(3) + 1544);
        R(4) = 1;
        LFS(0, UZ_RO_4FEC);
        FS(2, F(2) - F(1));
        FS(3, F(2) * F(0));
    } else {
        LFS(2, R(3) + 1540);
        R(4) = 0;
        LFS(0, UZ_RO_4FEC);
        FS(2, F(1) - F(2));
        FS(3, F(2) * F(0));
    }
    LFS(2, UZ_RO_4FF0);
    LFS(0, UZ_RO_4FAC);
    FS(3, F(3) + F(2));
    cr_fcmp(ctx, 0, F(3), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FU(3) = FU(0);
    }
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        FU(3) = FU(3) ^ 0x8000000000000000ull;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    FS(31, F(1) + F(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        LFS(0, R(4) + 1540);
        cr_fcmp(ctx, 0, F(31), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1576);
            R(4) = 0;
            FU(31) = FU(0);
            gm_set_u8(R(3) + 840, R(4));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                LFS(2, R(3) + AC_POS_Y);
                R(4) = sp + 8;
                LFS(0, UZ_RO_4FF4);
                LFS(1, R(3) + AC_POS_X);
                FS(2, F(2) - F(0));
                R(3) = gm_u8(R(3) + 911);
                BL(0x80ABA170u, checkWater__5dBc_cFffUcPf_80075270);
                R(3) = 0x80430000u;
                LFS(1, R(31) + AC_POS_X);
                R(3) = gm_u32(D_80429DD0);
                R(4) = 4;
                LFS(2, sp + 8);
                BL(0x80ABA188u, hle_setWaterInWave__5dBg_cFffUc);
            }
        }
    } else {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        LFS(0, R(4) + 1540);
        cr_fcmp(ctx, 0, F(31), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            FU(31) = FU(0);
            R(0) = 1;
            gm_set_u8(R(3) + 840, R(0));
        }
    }
    FU(1) = FU(31);
}

/* 0x80ABA1D0: (by use) no calls */
static void uz_fA1D0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1592);
    R(5) = UZ_RO_4F10;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 1596);
        R(0) = R(4) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(2, R(3) + AC_SCALE_X);
            LFS(1, UZ_RO_4FC0);
            LFS(0, UZ_RO_4FF8);
            FS(1, F(2) + F(1));
            STFS(R(3) + AC_SCALE_X, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) + 1;
                STFS(R(3) + AC_SCALE_X, 0);
                gm_set_u32(R(3) + 1596, R(0));
            }
        } else {
            LFS(2, R(3) + AC_SCALE_X);
            LFS(1, UZ_RO_4FC0);
            LFS(0, UZ_RO_4FE8);
            FS(1, F(2) - F(1));
            STFS(R(3) + AC_SCALE_X, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) + 1;
                STFS(R(3) + AC_SCALE_X, 0);
                gm_set_u32(R(3) + 1596, R(0));
            }
        }
        R(0) = gm_u32(R(3) + 1596);
        LFS(0, R(3) + AC_SCALE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
        STFS(R(3) + AC_SCALE_Y, 0);
        STFS(R(3) + AC_SCALE_Z, 0);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u32(R(3) + 1592, R(0));
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80ABA290: (by use) no calls */
static void uz_fA290(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = 0;
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(5));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
        }
    } else {
        R(0) = (uint32_t)-(int32_t)R(5);
        cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(3) = (uint32_t)gm_s16(R(9) + 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) - R(7);
        R(0) = (uint32_t)(int16_t)R(3);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0;
        }
    } else {
        R(3) = R(3) + R(7);
        R(0) = (uint32_t)(int16_t)R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(6));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(6);
        }
    }
    gm_set_u16(R(9) + 0, R(3));
}

/* 0x80ABA300: (by use) no calls */
static void uz_fA300(GM_CTX) {
    R(3) = gm_u8(R(5) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(6) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = R(0) + R(4);
        gm_set_u16(R(6) + 0, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
        }
    } else {
        R(0) = (uint32_t)gm_s16(R(6) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = R(0) - R(4);
        gm_set_u16(R(6) + 0, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        }
    }
    gm_set_u8(R(5) + 0, R(3));
}

/* 0x80ABA350: (by use) 4 calls to the row's own */
static void uz_fA350(GM_CTX) {
    I2_FN(0x80ABA350u);
    gptr sp = gm_frame_sp;
    NV_R(31, UZ_PROFILE);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1624);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1624, R(0));
    }
    R(0) = gm_u32(R(3) + 1624);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        gm_set_u16(R(3) + 1566, R(4));
        gm_set_u16(R(3) + 1568, R(0));
    }
    R(8) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(3) = R(30);
    gm_set_u16(sp + 8, R(8));
    R(9) = R(30) + 1632;
    R(6) = (uint32_t)gm_s16(UZ_DATA_CB44);
    R(5) = (uint32_t)gm_s16(R(30) + 1566);
    R(4) = gm_u8(R(30) + 1641);
    R(0) = R(5) + 2048;
    R(7) = (uint32_t)gm_s16(UZ_DATA_CB46);
    R(5) = (uint32_t)(int16_t)R(0);
    BL(0x80ABA3CCu, hle_fn_3_1174C0);
    R(4) = (uint32_t)gm_s16(R(30) + 1632);
    R(3) = R(30);
    R(5) = R(30) + 1641;
    R(6) = sp + 8;
    BL(0x80ABA3E0u, hle_fn_3_117530);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    R(3) = R(30);
    gm_set_u16(R(30) + AC_ANGLE_X, R(0));
    R(9) = R(30) + 1634;
    R(8) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
    gm_set_u16(sp + 8, R(8));
    R(6) = (uint32_t)gm_s16(UZ_DATA_CB48);
    R(5) = (uint32_t)gm_s16(R(30) + 1568);
    R(4) = gm_u8(R(30) + 1642);
    R(0) = R(5) + 512;
    R(7) = (uint32_t)gm_s16(UZ_DATA_CB4A);
    R(5) = (uint32_t)(int16_t)R(0);
    BL(0x80ABA414u, hle_fn_3_1174C0);
    R(4) = (uint32_t)gm_s16(R(30) + 1634);
    R(3) = R(30);
    R(5) = R(30) + 1642;
    R(6) = sp + 8;
    BL(0x80ABA428u, hle_fn_3_117530);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80ABA450: initializeState_Wait (daEnUnizoo_c::StateID_Wait) - (gm_en_enemies.c, unizoo_state_wait_init_ba450: daEnUnizoo_c StateID_Wait initialise: speed +232, +236, +240 = 0.0) */
static void uz_initializeState_Wait(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, UZ_RO_4FBC);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80ABA470: finalizeState_Wait (daEnUnizoo_c::StateID_Wait) */
static void uz_finalizeState_Wait(GM_CTX) {
}

/* 0x80ABA480: executeState_Wait (daEnUnizoo_c::StateID_Wait) - (gm_en_enemies.c, unizoo_state_wait_exec_ba480: daEnUnizoo_c StateID_Wait execute: +1552 = a constant, then the animations fn_3_116DF0 (a tail call)) */
static void uz_executeState_Wait(GM_CTX) {
    R(4) = 0x80B10000u;
    LFS(0, UZ_DATA_CB14);
    STFS(R(3) + 1552, 0);
    hle_fn_3_116DF0(ctx, base); return;
}

/* 0x80ABA490: initializeState_Udmove (daEnUnizoo_c::StateID_Udmove) */
static void uz_initializeState_Udmove(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, UZ_RO_4FBC);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80ABA4B0: finalizeState_Udmove (daEnUnizoo_c::StateID_Udmove) */
static void uz_finalizeState_Udmove(GM_CTX) {
}

/* 0x80ABA4C0: executeState_Udmove (daEnUnizoo_c::StateID_Udmove) */
static void uz_executeState_Udmove(GM_CTX) {
    I2_FN(0x80ABA4C0u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    BL(0x80ABA4DCu, hle_fn_3_1172C0);
    STFS(R(31) + AC_POS_Y, 1);
    R(4) = 0x80B10000u;
    R(3) = R(31);
    LFS(0, UZ_DATA_CB14);
    STFS(R(31) + 1552, 0);
    BL(0x80ABA4F4u, hle_fn_3_116DF0);
}

/* 0x80ABA510: initializeState_Lrmove (daEnUnizoo_c::StateID_Lrmove) */
static void uz_initializeState_Lrmove(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, UZ_RO_4FBC);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80ABA530: finalizeState_Lrmove (daEnUnizoo_c::StateID_Lrmove) */
static void uz_finalizeState_Lrmove(GM_CTX) {
}

/* 0x80ABA540: executeState_Lrmove (daEnUnizoo_c::StateID_Lrmove) */
static void uz_executeState_Lrmove(GM_CTX) {
    I2_FN(0x80ABA540u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    BL(0x80ABA55Cu, hle_fn_3_1172C0);
    STFS(R(31) + AC_POS_X, 1);
    R(4) = 0x80B10000u;
    R(3) = R(31);
    LFS(0, UZ_DATA_CB14);
    STFS(R(31) + 1552, 0);
    BL(0x80ABA574u, hle_fn_3_116DF0);
}

/* 0x80ABA590: initializeState_IceBreakFall (daEnUnizoo_c::StateID_IceBreakFall) */
static void uz_initializeState_IceBreakFall(GM_CTX) {
    I2_FN(0x80ABA590u);
    int skip_80ABA618 = 0;
    R(4) = 0;
    R(0) = 0;
    NV_R(31, UZ_RO_4F10);
    NV_R(30, R(3));
    LFS(1, UZ_RO_4FBC);
    LFS(2, UZ_RO_5008);
    LFS(0, UZ_RO_500C);
    gm_set_u32(R(3) + 1600, R(0));
    STFS(R(3) + 276, 2);
    STFS(R(3) + 284, 1);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
    R(3) = R(3) + 1476;
    BL(0x80ABA5F0u, hle_getFrameForEntry__Q23m3d11anmTexPat_cFi);
    LFS(0, UZ_RO_5010);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, UZ_RO_5014);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) skip_80ABA618 = 1;
    }
    if (!skip_80ABA618) {
        LFS(1, UZ_RO_5010);
        R(3) = R(30) + 1476;
        R(4) = 0;
        BL(0x80ABA618u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = UZ_RO_4FFC;
    R(6) = 0;
    R(7) = 0;
    BL(0x80ABA630u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 8;
    NV_R(31, 0);
    gm_set_u32(R(30) + 1604, R(0));
    R(3) = 2;
    gm_set_u32(R(30) + 1608, R(31));
    BL(0x80ABA648u, rndInt__8dGameComFUl_800B2EE0);
    gm_set_u8(R(30) + 1643, R(3));
    R(3) = 33;
    BL(0x80ABA654u, rndInt__8dGameComFUl_800B2EE0);
    R(4) = (uint32_t)(int16_t)R(3);
    R(3) = 33;
    R(0) = R(4) + 96;
    gm_set_u16(R(30) + 1636, R(0));
    BL(0x80ABA668u, rndInt__8dGameComFUl_800B2EE0);
    R(3) = (uint32_t)(int16_t)R(3);
    R(0) = 180;
    R(3) = R(3) + 128;
    gm_set_u16(R(30) + 1638, R(3));
    gm_set_u32(R(30) + 1624, R(0));
    gm_set_u16(R(30) + 1566, R(31));
    gm_set_u16(R(30) + 1568, R(31));
}

/* 0x80ABA6A0: finalizeState_IceBreakFall (daEnUnizoo_c::StateID_IceBreakFall) */
static void uz_finalizeState_IceBreakFall(GM_CTX) {
}

/* 0x80ABA6B0: executeState_IceBreakFall (daEnUnizoo_c::StateID_IceBreakFall) */
static void uz_executeState_IceBreakFall(GM_CTX) {
    I2_FN(0x80ABA6B0u);
    int skip_80ABA788 = 0;
    int skip_80ABA8D8 = 0;
    int skip_80ABA8E8 = 0;
    int skip_80ABA8F0 = 0;
    int skip_80ABA900 = 0;
    NV_R(31, R(3));
    NV_R(29, UZ_RO_4F10);
    R(4) = gm_u32(R(3) + 1604);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1604, R(0));
    }
    R(0) = gm_u32(R(3) + 1604);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80ABA704u, hle_fn_3_117400);
    } else {
        R(3) = R(31);
        BL(0x80ABA710u, hle_fn_3_117400);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(2, UZ_RO_4F94);
            LFS(1, R(31) + AC_SCALE_X);
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, UZ_RO_4FF0);
                FS(0, F(1) - F(0));
                STFS(R(31) + AC_SCALE_X, 0);
                cr_fcmp(ctx, 0, F(0), F(2));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    STFS(R(31) + AC_SCALE_X, 2);
                }
                LFS(0, R(31) + AC_SCALE_X);
                STFS(R(31) + AC_SCALE_Y, 0);
                STFS(R(31) + AC_SCALE_Z, 0);
            }
        }
        R(3) = R(31) + 1476;
        R(4) = 0;
        BL(0x80ABA75Cu, hle_getFrameForEntry__Q23m3d11anmTexPat_cFi);
        LFS(0, UZ_RO_5018);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, UZ_RO_5014);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) skip_80ABA788 = 1;
        }
        if (!skip_80ABA788) {
            R(12) = gm_u32(R(31) + 1476);
            R(3) = R(31) + 1476;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABA788u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31);
        BL(0x80ABA790u, hle_HandleXSpeed);
        R(3) = R(31);
        BL(0x80ABA798u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80ABA7A0u, hle_doSpriteMovement);
        R(3) = R(31);
        BL(0x80ABA7A8u, hle_SomeStrangeModification);
        R(0) = R(3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 492;
            BL(0x80ABA7B8u, getSakaType__5dBc_cFv_80070760);
            NV_R(30, R(3));
            R(3) = R(31) + 492;
            BL(0x80ABA7C4u, getSakaDir__5dBc_cFv_800707E0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1608);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) skip_80ABA8F0 = 1;
                if (!skip_80ABA8F0) {
                    R(0) = gm_u32(R(31) + 1628);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) skip_80ABA8D8 = 1;
                    if (!skip_80ABA8D8) {
                        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                        R(0) = (uint32_t)gm_s16(R(31) + 1564);
                        R(0) = R(3) + R(0);
                        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                        skip_80ABA8E8 = 1;
                    }
                }
            }
            if (!skip_80ABA8D8 && !skip_80ABA8E8 && !skip_80ABA8F0) {
                LFS(0, UZ_RO_501C);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
                STFS(R(31) + 284, 0);
                if (CR_BIT(ctx, 2)) {
                    LFS(31, UZ_RO_5020);
                    NV_R(29, 288);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
                    if (CR_BIT(ctx, 2)) {
                        LFS(31, UZ_RO_5024);
                        NV_R(29, 320);
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
                        if (CR_BIT(ctx, 2)) {
                            LFS(31, UZ_RO_5028);
                            NV_R(29, 352);
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
                            if (CR_BIT(ctx, 2)) {
                                LFS(31, UZ_RO_502C);
                                NV_R(29, 384);
                            }
                        }
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    FU(31) = FU(31) ^ 0x8000000000000000ull;
                }
                R(0) = gm_u32(R(31) + 1600);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 1608, R(0));
                    STFS(R(31) + 244, 31);
                    gm_set_u16(R(31) + 1564, R(29));
                    gm_set_u32(R(31) + 1628, R(3));
                    skip_80ABA900 = 1;
                }
                if (!skip_80ABA900) {
                    LFS(0, R(31) + 244);
                    FU(1) = FU(31) & ~0x8000000000000000ull;
                    FU(2) = FU(0) & ~0x8000000000000000ull;
                    F(0) = frsp(F(1));
                    F(1) = frsp(F(2));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        STFS(R(31) + 244, 31);
                        gm_set_u16(R(31) + 1564, R(29));
                        gm_set_u32(R(31) + 1628, R(3));
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = (uint32_t)gm_s16(R(31) + 1564);
                        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                        R(0) = R(0) - R(3);
                        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                        skip_80ABA900 = 1;
                    }
                    if (!skip_80ABA900) {
                        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                        R(0) = (uint32_t)gm_s16(R(31) + 1564);
                        R(0) = R(3) + R(0);
                        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                        skip_80ABA900 = 1;
                    }
                }
            }
            if (!skip_80ABA8E8 && !skip_80ABA8F0 && !skip_80ABA900) {
                R(3) = (uint32_t)gm_s16(R(31) + 1564);
                R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                R(0) = R(0) - R(3);
                gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
            }
            if (!skip_80ABA8F0 && !skip_80ABA900) {
                R(0) = 0;
                gm_set_u32(R(31) + 1608, R(0));
            }
            if (!skip_80ABA900) {
                LFS(1, R(29) + 288);
                LFS(0, R(29) + AC_POS_X);
                STFS(R(31) + 284, 1);
                STFS(R(31) + 244, 0);
            }
            R(0) = 1;
            gm_set_u32(R(31) + 1600, R(0));
        }
        R(0) = gm_u32(R(31) + 1608);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1600);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80ABA928u, hle_fn_3_117580);
            } else {
                R(0) = gm_u8(R(31) + 1643);
                R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
                R(3) = (uint32_t)gm_s16(R(31) + 1636);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                R(0) = R(4) + R(3);
                gm_set_u16(R(31) + AC_ANGLE_X, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                    R(0) = (uint32_t)gm_s16(R(31) + 1638);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                } else {
                    R(3) = (uint32_t)gm_s16(R(31) + 1638);
                    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                    R(0) = R(0) - R(3);
                    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                }
            }
        }
    }
}

/* 0x80ABA990: initializeState_DieFall (vtable + 0x178) */
static void uz_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80ABA990u);
    NV_R(30, R(3));
    NV_R(31, (uint32_t)gm_s16(R(3) + AC_ANGLE_Y));
    BL(0x80ABA9B0u, hle_dieFall_Begin__5dEn_cFv);
    R(3) = 0x80AD0000u;
    R(6) = 0x80430000u;
    LFS(1, UZ_RO_5034);
    R(5) = 0x80AD0000u;
    LFS(0, R(30) + AC_SPEED_X);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(2, UZ_RO_4FBC);
    FS(4, F(1) * F(0));
    LFS(3, D_8042C1BC);
    LFS(1, D_8042C1C0);
    LFS(0, D_8042C1B8);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(31));
    STFS(R(30) + AC_SPEED_X, 4);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + 244, 2);
    STFS(R(30) + 248, 1);
    STFS(R(30) + 252, 2);
    STFS(R(30) + 276, 0);
}

/* 0x80ABAA20: finalizeState_DieFall (vtable + 0x180) */
static void uz_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80ABAA30: executeState_DieFall (vtable + 0x17C) */
static void uz_executeState_DieFall(GM_CTX) {
    I2_FN(0x80ABAA30u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 840);
    R(0) = gm_u8(R(3) + 1113);
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = R(4) + 1280;
        gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    } else {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = R(4) - 1280;
        gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    }
    R(0) = gm_u8(R(3) + 1113);
    R(4) = UZ_RO_5038;
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = R(5) + R(0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    R(3) = R(31);
    BL(0x80ABAA98u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80ABAAA0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80ABAAA8u, hle_fn_3_116DF0);
}

/* 0x80ABAAC0: initializeState_Ice (vtable + 0x1FC) */
static void uz_initializeState_Ice(GM_CTX) {
    I2_FN(0x80ABAAC0u);
    NV_R(31, R(3));
    BL(0x80ABAAD8u, hle_ice_Begin__5dEn_cFv);
    R(0) = 0;
    gm_set_u32(R(31) + 1596, R(0));
    gm_set_u32(R(31) + 1592, R(0));
}

/* 0x80ABAB00: finalizeState_Ice (vtable + 0x204) */
static void uz_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x80ABAB10: executeState_Ice (vtable + 0x200) */
static void uz_executeState_Ice(GM_CTX) {
    I2_FN(0x80ABAB10u);
    gptr sp = gm_frame_sp;
    int skip_80ABAC50 = 0;
    int skip_80ABAC88 = 0;
    NV_R(29, R(3));
    R(3) = R(3) + 1156;
    BL(0x80ABAB34u, manageProc__9dIceMng_cFv_800B8EE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 564);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABAB64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(29) + 1576);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 156);
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABABA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 568);
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABABB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = UZ_BSS_BED8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABAB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1576);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u32(R(29) + 1592, R(0));
                R(3) = R(29);
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 156);
                ctx->ctr = R(12);
                { ctx->lr = 0x80ABABE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(30, gm_u32(R(29) + 1180));
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                if (CR_BIT(ctx, 2)) skip_80ABAC88 = 1;
                if (!skip_80ABAC88) {
                    R(3) = R(29) + 1156;
                    BL(0x80ABABFCu, breakEffect__9dIceMng_cFv_800B8BB0);
                    R(4) = 0x80430000u;
                    R(3) = sp + 8;
                    NV_R(31, gm_u32(D_80429D60));
                    R(4) = R(29) + 172;
                    BL(0x80ABAC10u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(31);
                    R(5) = sp + 8;
                    R(4) = 620;
                    R(6) = 0;
                    BL(0x80ABAC24u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(29) + FB_VTABLE);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 328);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80ABAC4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80ABAC88 = 1;
                    }
                    if (!skip_80ABAC88) {
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
                        if (CR_BIT(ctx, 2)) skip_80ABAC50 = 1;
                        if (!skip_80ABAC50) {
                            skip_80ABAC88 = 1;
                        }
                    }
                }
            }
            if (!skip_80ABAC50 && !skip_80ABAC88) {
                skip_80ABAC88 = 1;
            }
            if (!skip_80ABAC88) {
                R(4) = R(29);
                R(3) = sp + 16;
                BL(0x80ABAC5Cu, hle_Actor_GetVec3WithValuesAdded);
                R(3) = 0x80430000u;
                R(4) = sp + 16;
                R(3) = gm_u32(D_80429D40);
                R(5) = 5;
                R(6) = 0;
                BL(0x80ABAC74u, fn_80066740);
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 332);
                ctx->ctr = R(12);
                { ctx->lr = 0x80ABAC88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(0) = gm_u32(R(29) + 1576);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 1160);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 1596);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u32(R(29) + 1592, R(0));
            }
        }
    }
    R(3) = R(29);
    BL(0x80ABACBCu, hle_fn_3_117400);
}

/* 0x80ABACE0: dtor (vtable UZ_VTABLE0 + 0x48) */
static void uz_c0_dtor(GM_CTX) {
    I2_FN(0x80ABACE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1476;
            BL(0x80ABAD14u, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x58Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80ABAD24u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1356;
            R(4) = -1;
            BL(0x80ABAD30u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1324;
            R(4) = -1;
            BL(0x80ABAD3Cu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80ABAD48u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABAD58u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80ABAD80: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, unizoo_static_init_bad80: static initialiser of daEnUnizoo_c: the sFStateID_c states (vtable 0x80B0D2D8, functions from 0x80B0D110) Wait 0x80B1BE18, Udmove 0x80B1BE58, Lrmove 0x80B1BE98, IceBreakFall 0x80B1BED8, then the sFStateVirtualID_c DieFall 0x80B1BF14 and Ice 0x80B1BF54 (vtable 0x80B0D2A4, bases from fn_3_118560 / fn_3_118550), each named (0x80B0D1E8..) and registered for destruction with 0x80ABB2C0) */
static void uz_staticInit(GM_CTX) {
    I2_FN(0x80ABAD80u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, UZ_PROFILE);
    R(3) = UZ_PTMF;
    NV_R(26, gm_u32(UZ_PTMF));
    R(6) = UZ_PTMF + 12;
    R(5) = UZ_PTMF + 24;
    R(12) = gm_u32(UZ_PTMF + 4);
    NV_R(28, UZ_BSS_BE08);
    R(11) = gm_u32(UZ_PTMF + 8);
    R(4) = UZ_STR_WAIT;
    R(10) = gm_u32(UZ_PTMF + 12);
    R(3) = UZ_BSS_BE18;
    R(9) = gm_u32(UZ_PTMF + 16);
    R(8) = gm_u32(UZ_PTMF + 20);
    R(7) = gm_u32(UZ_PTMF + 24);
    R(6) = gm_u32(UZ_PTMF + 28);
    R(0) = gm_u32(UZ_PTMF + 32);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80ABAE04u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B10000u);
    R(3) = UZ_BSS_BE18;
    NV_R(26, gm_u32(sp + 212));
    NV_R(31, UZ_DATA_D2D8);
    R(12) = gm_u32(sp + 216);
    NV_R(30, 0x80AC0000u);
    R(11) = gm_u32(sp + 220);
    R(4) = D_80ABB260;
    R(10) = gm_u32(sp + 200);
    R(5) = UZ_BSS_BE08;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(UZ_BSS_BE18, R(31));
    gm_set_u32(UZ_BSS_BE24, R(26));
    gm_set_u32(UZ_BSS_BE28, R(12));
    gm_set_u32(UZ_BSS_BE2C, R(11));
    gm_set_u32(UZ_BSS_BE30, R(10));
    gm_set_u32(UZ_BSS_BE34, R(9));
    gm_set_u32(UZ_BSS_BE38, R(8));
    gm_set_u32(UZ_BSS_BE3C, R(7));
    gm_set_u32(UZ_BSS_BE40, R(6));
    gm_set_u32(UZ_BSS_BE44, R(0));
    BL(0x80ABAE6Cu, __register_global_object_809A2E40);
    R(3) = UZ_PTMF + 36;
    R(6) = UZ_PTMF + 48;
    R(5) = UZ_PTMF + 60;
    NV_R(26, gm_u32(UZ_PTMF + 36));
    R(12) = gm_u32(UZ_PTMF + 40);
    R(4) = UZ_STR_UDMOVE;
    R(11) = gm_u32(UZ_PTMF + 44);
    R(3) = UZ_BSS_BE58;
    R(10) = gm_u32(UZ_PTMF + 48);
    R(9) = gm_u32(UZ_PTMF + 52);
    R(8) = gm_u32(UZ_PTMF + 56);
    R(7) = gm_u32(UZ_PTMF + 60);
    R(6) = gm_u32(UZ_PTMF + 64);
    R(0) = gm_u32(UZ_PTMF + 68);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80ABAECCu, hle___ct__12dStateBase_cFPCc);
    R(3) = UZ_BSS_BE58;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80ABB260;
    R(11) = gm_u32(sp + 184);
    R(5) = UZ_BSS_BE48;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(UZ_BSS_BE58, R(31));
    gm_set_u32(UZ_BSS_BE64, R(26));
    gm_set_u32(UZ_BSS_BE68, R(12));
    gm_set_u32(UZ_BSS_BE6C, R(11));
    gm_set_u32(UZ_BSS_BE70, R(10));
    gm_set_u32(UZ_BSS_BE74, R(9));
    gm_set_u32(UZ_BSS_BE78, R(8));
    gm_set_u32(UZ_BSS_BE7C, R(7));
    gm_set_u32(UZ_BSS_BE80, R(6));
    gm_set_u32(UZ_BSS_BE84, R(0));
    BL(0x80ABAF28u, __register_global_object_809A2E40);
    R(3) = UZ_PTMF + 72;
    R(6) = UZ_PTMF + 84;
    R(5) = UZ_PTMF + 96;
    NV_R(26, gm_u32(UZ_PTMF + 72));
    R(12) = gm_u32(UZ_PTMF + 76);
    R(4) = UZ_STR_LRMOVE;
    R(11) = gm_u32(UZ_PTMF + 80);
    R(3) = UZ_BSS_BE98;
    R(10) = gm_u32(UZ_PTMF + 84);
    R(9) = gm_u32(UZ_PTMF + 88);
    R(8) = gm_u32(UZ_PTMF + 92);
    R(7) = gm_u32(UZ_PTMF + 96);
    R(6) = gm_u32(UZ_PTMF + 100);
    R(0) = gm_u32(UZ_PTMF + 104);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80ABAF88u, hle___ct__12dStateBase_cFPCc);
    R(3) = UZ_BSS_BE98;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80ABB260;
    R(11) = gm_u32(sp + 148);
    R(5) = UZ_BSS_BE88;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(UZ_BSS_BE98, R(31));
    gm_set_u32(UZ_BSS_BEA4, R(26));
    gm_set_u32(UZ_BSS_BEA8, R(12));
    gm_set_u32(UZ_BSS_BEAC, R(11));
    gm_set_u32(UZ_BSS_BEB0, R(10));
    gm_set_u32(UZ_BSS_BEB4, R(9));
    gm_set_u32(UZ_BSS_BEB8, R(8));
    gm_set_u32(UZ_BSS_BEBC, R(7));
    gm_set_u32(UZ_BSS_BEC0, R(6));
    gm_set_u32(UZ_BSS_BEC4, R(0));
    BL(0x80ABAFE4u, __register_global_object_809A2E40);
    R(3) = UZ_PTMF + 108;
    R(6) = UZ_PTMF + 120;
    R(5) = UZ_PTMF + 132;
    NV_R(26, gm_u32(UZ_PTMF + 108));
    R(12) = gm_u32(UZ_PTMF + 112);
    R(4) = UZ_STR_ICEBREAKFALL;
    R(11) = gm_u32(UZ_PTMF + 116);
    R(3) = UZ_BSS_BED8;
    R(10) = gm_u32(UZ_PTMF + 120);
    R(9) = gm_u32(UZ_PTMF + 124);
    R(8) = gm_u32(UZ_PTMF + 128);
    R(7) = gm_u32(UZ_PTMF + 132);
    R(6) = gm_u32(UZ_PTMF + 136);
    R(0) = gm_u32(UZ_PTMF + 140);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80ABB044u, hle___ct__12dStateBase_cFPCc);
    R(3) = UZ_BSS_BED8;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80ABB260;
    R(11) = gm_u32(sp + 112);
    R(5) = UZ_BSS_BEC8;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(UZ_BSS_BED8, R(31));
    gm_set_u32(UZ_BSS_BEE4, R(26));
    gm_set_u32(UZ_BSS_BEE8, R(12));
    gm_set_u32(UZ_BSS_BEEC, R(11));
    gm_set_u32(UZ_BSS_BEF0, R(10));
    gm_set_u32(UZ_BSS_BEF4, R(9));
    gm_set_u32(UZ_BSS_BEF8, R(8));
    gm_set_u32(UZ_BSS_BEFC, R(7));
    gm_set_u32(UZ_BSS_BF00, R(6));
    gm_set_u32(UZ_BSS_BF04, R(0));
    BL(0x80ABB0A0u, __register_global_object_809A2E40);
    R(5) = UZ_DATA_D1A0;
    R(4) = UZ_DATA_D1AC;
    R(3) = UZ_DATA_D1B8;
    R(11) = gm_u32(UZ_DATA_D1A0);
    R(10) = gm_u32(UZ_DATA_D1A4);
    NV_R(27, UZ_STR_DIEFALL);
    R(9) = gm_u32(UZ_DATA_D1A8);
    R(8) = gm_u32(UZ_DATA_D1AC);
    R(7) = gm_u32(UZ_DATA_D1B0);
    R(6) = gm_u32(UZ_DATA_D1B4);
    R(5) = gm_u32(UZ_DATA_D1B8);
    R(4) = gm_u32(UZ_DATA_D1BC);
    R(0) = gm_u32(UZ_DATA_D1C0);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80ABB0FCu, hle_fn_3_118560);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = UZ_BSS_BF14;
    BL(0x80ABB10Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = UZ_BSS_BF14;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, UZ_DATA_D2A4);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80AC0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80ABB2C0;
    R(8) = gm_u32(sp + 64);
    R(5) = UZ_BSS_BF08;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(UZ_BSS_BF20, R(27));
    gm_set_u32(UZ_BSS_BF24, R(12));
    gm_set_u32(UZ_BSS_BF28, R(11));
    gm_set_u32(UZ_BSS_BF2C, R(10));
    gm_set_u32(UZ_BSS_BF30, R(9));
    gm_set_u32(UZ_BSS_BF34, R(8));
    gm_set_u32(UZ_BSS_BF38, R(7));
    gm_set_u32(UZ_BSS_BF3C, R(6));
    gm_set_u32(UZ_BSS_BF40, R(0));
    gm_set_u32(UZ_BSS_BF14, R(30));
    gm_set_u32(UZ_BSS_BF44, R(26));
    BL(0x80ABB178u, __register_global_object_809A2E40);
    R(5) = UZ_DATA_D1C4;
    R(4) = UZ_DATA_D1D0;
    R(3) = UZ_DATA_D1DC;
    R(11) = gm_u32(UZ_DATA_D1C4);
    R(10) = gm_u32(UZ_DATA_D1C8);
    NV_R(27, UZ_STR_ICE);
    R(9) = gm_u32(UZ_DATA_D1CC);
    R(8) = gm_u32(UZ_DATA_D1D0);
    R(7) = gm_u32(UZ_DATA_D1D4);
    R(6) = gm_u32(UZ_DATA_D1D8);
    R(5) = gm_u32(UZ_DATA_D1DC);
    R(4) = gm_u32(UZ_DATA_D1E0);
    R(0) = gm_u32(UZ_DATA_D1E4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80ABB1D4u, hle_fn_3_118550);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = UZ_BSS_BF54;
    BL(0x80ABB1E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = UZ_BSS_BF54;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80ABB2C0;
    R(11) = gm_u32(sp + 40);
    R(5) = UZ_BSS_BF48;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(UZ_BSS_BF60, R(27));
    gm_set_u32(UZ_BSS_BF64, R(12));
    gm_set_u32(UZ_BSS_BF68, R(11));
    gm_set_u32(UZ_BSS_BF6C, R(10));
    gm_set_u32(UZ_BSS_BF70, R(9));
    gm_set_u32(UZ_BSS_BF74, R(8));
    gm_set_u32(UZ_BSS_BF78, R(7));
    gm_set_u32(UZ_BSS_BF7C, R(6));
    gm_set_u32(UZ_BSS_BF80, R(0));
    gm_set_u32(UZ_BSS_BF54, R(30));
    gm_set_u32(UZ_BSS_BF84, R(29));
    BL(0x80ABB244u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80ABB320: a state's base StateID (sFStateVirtualID_c: returns lbl_80358004, 0x80358004) - (gm_en_enemies.c, unizoo_base_state_ice_bb320: returns the state at 0x80358004 (dEn_c's ice state), the base of daEnUnizoo_c::StateID_Ice) */
static void uz_superID_Ice(GM_CTX) {
    R(3) = D_80358004;
}

/* 0x80ABB330: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, unizoo_base_state_diefall_bb330: returns dEn_c::StateID_DieFall 0x80357BF4, the base of daEnUnizoo_c::StateID_DieFall) */
static void uz_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* ================================================================== daEnDokanWakidashi_c (dw, linked 0x80ABB620-0x80ABBD4F) */

/* 0x80ABB620: the profile's build (DOKAN_WAKIDASHI): new daEnDokanWakidashi_c, its constructor inlined - (gm_en_enemies.c, en_80b0d31c_build_bb620: build function of profile 0x8A (0x80B0D310), an unnamed spawner class: allocates 960 bytes, dStageActor_c's constructor, the vtable 0x80B0D31C, the u16 timer +914 = 60, +916 = 0, the vector +944..+952 from 0x802FD328; returns the object or 0) */
static void dw_build(GM_CTX) {
    I2_FN(0x80ABB620u);
    R(3) = 960;
    BL(0x80ABB638u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ABB648u, hle___ct__13dStageActor_cFv);
        R(3) = 0x80B10000u;
        R(4) = 0x80300000u;
        R(3) = DW_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
        R(3) = 60;
        R(0) = 0;
        gm_set_u16(R(31) + 914, R(3));
        R(4) = D_802FD328;
        gm_set_u16(R(31) + 916, R(0));
        R(0) = gm_u32(D_802FD32C);
        R(3) = gm_u32(D_802FD328);
        gm_set_u32(R(31) + 944, R(3));
        gm_set_u32(R(31) + 948, R(0));
        R(0) = gm_u32(D_802FD330);
        gm_set_u32(R(31) + 952, R(0));
    }
    R(3) = R(31);
}

/* 0x80ABB6A0: (gm_en_enemies.c, en_80b0d31c_spawn_bb6a0: spawner 0x80B0D31C: while the count word +336 of the object 0x80429F10 points to is below 8, creates an actor of profile 51 at the position offset by 0x80AD5040[direction] / 0x80AD5050[direction] and a constant z, settings (direction << 4) or 2 with the top byte = +936) */
static void dw_spawn(GM_CTX) {
    I2_FN(0x80ABB6A0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(4) = 0x80430000u;
    R(7) = DW_RO_5040;
    R(4) = gm_u32(D_80429F10);
    R(0) = gm_u32(R(4) + 336);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 840);
        R(4) = DW_RO_5050;
        LFS(1, R(3) + AC_POS_Y);
        R(6) = DW_RO_5040;
        R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, R(3) + AC_POS_X);
        LFS(0, R(4) + R(8));
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        R(4) = R(0) | 0x2u;
        R(0) = gm_u32(R(3) + 936);
        FS(3, F(1) + F(0));
        LFS(1, R(6) + R(8));
        LFS(0, DW_RO_5060);
        R(5) = sp + 8;
        FS(1, F(2) + F(1));
        STFS(sp + 12, 3);
        STFS(sp + 8, 1);
        R(3) = 51;
        R(4) = (rotl32(R(0), 24) & 0xFF000000u) | (R(4) & ~0xFF000000u);
        R(6) = 0;
        STFS(sp + 16, 0);
        R(7) = 0;
        BL(0x80ABB724u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}

/* 0x80ABB740: (by use) calls create */
static void dw_fB740(GM_CTX) {
    I2_FN(0x80ABB740u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(4) = 0x80430000u;
    R(6) = DW_RO_5040;
    R(4) = gm_u32(D_80429F10);
    R(0) = gm_u32(R(4) + 332);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if (CR_BIT(ctx, 0)) {
        R(7) = gm_u8(R(3) + 840);
        R(5) = DW_RO_5078;
        R(4) = DW_RO_5068;
        LFS(3, R(3) + AC_POS_Y);
        R(8) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        LFS(2, R(3) + AC_POS_X);
        LFS(0, R(5) + R(8));
        LFS(1, R(4) + R(8));
        R(0) = gm_u32(R(3) + 936);
        FS(3, F(3) + F(0));
        LFS(0, DW_RO_5060);
        FS(1, F(2) + F(1));
        R(5) = rotl32(R(0), 24) & 0xFF000000u;
        R(0) = R(7) | 0x10000000u;
        R(4) = R(5) | R(0);
        STFS(sp + 12, 3);
        R(5) = sp + 8;
        R(3) = 133;
        R(6) = 0;
        STFS(sp + 8, 1);
        R(7) = 0;
        STFS(sp + 16, 0);
        BL(0x80ABB7C4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}

/* 0x80ABB7E0: (by use) 2 calls to the row's own - (gm_en_enemies.c, en_80b0d31c_tick_bb7e0: spawner 0x80B0D31C: counts the u16 +914 down; at 0, with settings bit 4 sets 339 and calls fn_3_118970, otherwise steps +916 through 0..2, takes the next delay from the u16 table 0x80AD5088 (row by bit 0 of +940) and spawns (fn_3_1188D0); then +936 advances modulo 16) */
static void dw_tick(GM_CTX) {
    I2_FN(0x80ABB7E0u);
    NV_R(31, R(3));
    R(4) = gm_u16(R(3) + 914);
    R(0) = R(4) - 1;
    gm_set_u16(R(3) + 914, R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 28) & 0x1u;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = 339;
            gm_set_u16(R(3) + 914, R(0));
            BL(0x80ABB824u, hle_fn_3_118970);
        } else {
            R(6) = gm_u16(R(3) + 916);
            R(4) = 0x55550000u;
            R(0) = gm_u32(R(3) + 940);
            R(5) = 0x80AD0000u;
            R(6) = R(6) + 1;
            R(4) = R(4) + 21846;
            R(7) = R(6) & 0xFFFFu;
            R(0) = R(0) & 0x1u;
            R(6) = (uint32_t)(((int64_t)(int32_t)R(4) * (int32_t)R(7)) >> 32);
            R(5) = DW_RO_5088;
            R(4) = rotl32(R(6), 1) & 0x1u;
            R(4) = R(6) + R(4);
            R(4) = (uint32_t)((int32_t)R(4) * 3);
            R(0) = (uint32_t)((int32_t)R(0) * 6);
            R(4) = R(7) - R(4);
            gm_set_u16(R(3) + 916, R(4));
            R(4) = rotl32(R(4), 1) & 0x1FFFEu;
            R(0) = R(5) + R(0);
            R(0) = gm_u16(R(4) + R(0));
            gm_set_u16(R(3) + 914, R(0));
            BL(0x80ABB87Cu, hle_fn_3_1188D0);
        }
        R(3) = gm_u32(R(31) + 936);
        R(0) = R(3) + 1;
        R(0) = R(0) & 0xFu;
        gm_set_u32(R(31) + 936, R(0));
    }
}

/* 0x80ABB8A0: create (vtable + 0x8) - (gm_en_enemies.c, en_80b0d31c_create_bb8a0: spawner 0x80B0D31C create: direction +840 = settings bits 0-1, the member-function pointer +944..+952 taken from the 12-byte table 0x80AD5098 by the direction, +936 = 0, +940 = settings bit 16, +208..+216 from constants; returns 1) */
static void dw_create(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(6) = DW_RO_5040;
    R(7) = 0;
    R(8) = R(0) & 0x3u;
    LFS(2, DW_RO_50C8);
    R(5) = (uint32_t)((int32_t)R(8) * 12);
    LFS(1, DW_RO_50CC);
    LFS(0, DW_RO_50D0);
    R(4) = DW_RO_5098;
    R(0) = rotl32(R(0), 16) & 0x1u;
    gm_set_u8(R(3) + 840, R(8));
    { uint32_t ea_ = R(4) + R(5); R(6) = gm_u32(ea_); R(4) = ea_; }
    gm_set_u32(R(3) + 936, R(7));
    R(5) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 8);
    gm_set_u32(R(3) + 944, R(6));
    gm_set_u32(R(3) + 948, R(5));
    gm_set_u32(R(3) + 952, R(4));
    gm_set_u32(R(3) + 940, R(0));
    STFS(R(3) + 208, 2);
    STFS(R(3) + 212, 1);
    STFS(R(3) + 216, 0);
    R(3) = 1;
}

/* 0x80ABB910: execute (vtable + 0x20) - (gm_en_enemies.c, en_80b0d31c_execute_bb910: spawner 0x80B0D31C execute: deletes itself (Delete(1)) when the background unit at a point offset from its position lacks the bit 0x10000 (getUnitType); otherwise when fn_3_118BD0 answers, the tick fn_3_118A10; checkZoneBoundaries(0); returns 1) */
static void dw_execute(GM_CTX) {
    I2_FN(0x80ABB910u);
    R(4) = 0x80AD0000u;
    LFS(2, DW_RO_50D4);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_POS_Y);
    R(3) = 0;
    FS(1, F(2) + F(1));
    FS(2, F(0) - F(2));
    BL(0x80ABB944u, hle_getUnitType__5dBc_cFffUc);
    R(0) = R(3) & 0x10000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80ABB958u, hle_Delete__13dStageActor_cFUc);
    } else {
        R(3) = R(31);
        BL(0x80ABB964u, hle_fn_3_118BD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80ABB974u, hle_fn_3_118A10);
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80ABB980u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80ABB9A0: (gm_en_enemies.c, en_80b0d31c_check_player_bb9a0: spawner 0x80B0D31C: 0 without a nearest player (CalculateDistanceFromActorsNextPosToFurthestPlayer); else the result of the member-function pointer +944 called with the distance vector) */
static void dw_checkPlayer(GM_CTX) {
    I2_FN(0x80ABB9A0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80ABB9BCu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        R(4) = sp + 8;
        R(12) = R(31) + 944;
        BL(0x80ABB9DCu, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
}

/* 0x80ABBA00: (by use) referenced from 0x80AD50A0 (a callback); 1 call to the row's own */
static void dw_callback_BA00(GM_CTX) {
    I2_FN(0x80ABBA00u);
    LFS(0, R(4) + 0);
    R(5) = DW_RO_5040;
    FU(1) = FU(0) & ~0x8000000000000000ull;
    LFS(0, DW_RO_50D8);
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
    } else {
        LFS(2, DW_RO_50D0);
        R(4) = 0;
        LFS(1, DW_RO_50C8);
        LFS(0, DW_RO_50DC);
        STFS(R(3) + 920, 2);
        STFS(R(3) + 924, 1);
        STFS(R(3) + 928, 0);
        STFS(R(3) + 932, 2);
        BL(0x80ABBA58u, hle_fn_3_118E30);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80ABBA70: (by use) referenced from 0x80AD50AC (a callback); 1 call to the row's own - (gm_en_enemies.c, en_80b0d31c_area_free_bba70: spawner 0x80B0D31C: sets the box offsets +920..+932 from constants and returns 1 when fn_3_118E30 finds no overlapping actor, else 0) */
static void dw_areaFree(GM_CTX) {
    I2_FN(0x80ABBA70u);
    R(5) = 0x80AD0000u;
    R(4) = 0;
    R(5) = DW_RO_5040;
    LFS(3, DW_RO_50D0);
    LFS(2, DW_RO_50CC);
    LFS(1, DW_RO_50DC);
    LFS(0, DW_RO_50E0);
    STFS(R(3) + 920, 3);
    STFS(R(3) + 924, 2);
    STFS(R(3) + 928, 1);
    STFS(R(3) + 932, 0);
    BL(0x80ABBAACu, hle_fn_3_118E30);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80ABBAD0: (by use) referenced from 0x80AD50B8 (a callback); 1 call to the row's own */
static void dw_callback_BAD0(GM_CTX) {
    I2_FN(0x80ABBAD0u);
    int skip_80ABBB24 = 0;
    R(5) = 0x80AD0000u;
    LFS(1, R(4) + 4);
    R(5) = DW_RO_5040;
    LFS(0, DW_RO_50E4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, DW_RO_50E8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, DW_RO_50EC);
            LFS(1, R(4) + 0);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, DW_RO_50F0);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 2)) skip_80ABBB24 = 1;
            }
            if (!skip_80ABBB24) {
                R(3) = 0;
                return;
            }
        }
    }
    LFS(3, DW_RO_50E0);
    R(4) = 0;
    LFS(2, DW_RO_50C8);
    LFS(1, DW_RO_50D0);
    LFS(0, DW_RO_50CC);
    STFS(R(3) + 920, 3);
    STFS(R(3) + 924, 2);
    STFS(R(3) + 928, 1);
    STFS(R(3) + 932, 0);
    BL(0x80ABBB4Cu, hle_fn_3_118E30);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80ABBB70: (by use) referenced from 0x80AD50C4 (a callback); 1 call to the row's own */
static void dw_callback_BB70(GM_CTX) {
    I2_FN(0x80ABBB70u);
    int skip_80ABBBC0 = 0;
    R(5) = 0x80AD0000u;
    LFS(1, R(4) + 4);
    R(5) = DW_RO_5040;
    LFS(0, DW_RO_50E4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, DW_RO_50E8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(4) + 0);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, DW_RO_50F4);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 2)) skip_80ABBBC0 = 1;
            }
            if (!skip_80ABBBC0) {
                R(3) = 0;
                return;
            }
        }
    }
    LFS(2, DW_RO_50C8);
    R(4) = 0;
    LFS(1, DW_RO_50DC);
    LFS(0, DW_RO_50CC);
    STFS(R(3) + 920, 2);
    STFS(R(3) + 924, 2);
    STFS(R(3) + 928, 1);
    STFS(R(3) + 932, 0);
    BL(0x80ABBBE4u, hle_fn_3_118E30);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80ABBC00: (gm_en_enemies.c, en_80b0d31c_find_overlap_bbc00: spawner 0x80B0D31C: searches the actors of profile 411 after r4 (fBase_c::search); 0 when there are no more; 1 when the found one's box (its x plus or minus a constant times +1460, y to y + +1464) overlaps this position plus the offsets +920..+932; otherwise calls itself to continue from that actor) */
static void dw_findOverlap(GM_CTX) {
    I2_FN(0x80ABBC00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 411;
    BL(0x80ABBC1Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = 0x80AD0000u;
        LFS(8, R(3) + 1460);
        LFS(0, DW_RO_50F8);
        R(4) = R(3);
        LFS(7, R(3) + AC_POS_X);
        FS(1, F(0) * F(8));
        LFS(6, R(3) + AC_POS_Y);
        LFS(4, R(31) + AC_POS_X);
        LFS(0, R(31) + 920);
        FS(5, F(7) + F(1));
        LFS(9, R(3) + 1464);
        FS(0, F(4) + F(0));
        LFS(3, R(31) + 928);
        FS(10, F(7) - F(1));
        LFS(2, R(31) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(5), F(0));
        LFS(1, R(31) + 924);
        LFS(0, R(31) + 932);
        FS(4, F(4) + F(3));
        LFS(5, R(3) + AC_POS_Z);
        FS(11, F(6) + F(9));
        LFS(3, R(3) + 1468);
        FS(1, F(2) + F(1));
        FS(0, F(2) + F(0));
        STFS(sp + 20, 7);
        STFS(sp + 24, 6);
        STFS(sp + 28, 5);
        STFS(sp + 8, 8);
        STFS(sp + 12, 9);
        STFS(sp + 16, 3);
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(10), F(4));
            if (!CR_BIT(ctx, 1)) {
                cr_fcmp(ctx, 0, F(11), F(0));
                if (!CR_BIT(ctx, 0)) {
                    cr_fcmp(ctx, 0, F(6), F(1));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
        R(3) = R(31);
        BL(0x80ABBCD0u, hle_fn_3_118E30);
    }
}

/* 0x80ABBCF0: dtor (vtable + 0x48) - (gm_en_enemies.c, en_80b0d31c_dtor_bbcf0: spawner 0x80B0D31C destructor: dStageActor_c's destructor; freed when r4 > 0; returns this) */
static void dw_dtor(GM_CTX) {
    I2_FN(0x80ABBCF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80ABBD1Cu, hle___dt__13dStageActor_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABBD2Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en17_test_hook(GM_CTX);   /* (below: RT_TEST_EN17, RT_GM_SELFTEST=en17) */
GM_HLE_INT (fn_3_108640, A(0), SPL_SIZE) { spl_build(GM_PASS); }
GM_HLE_VOID(fn_3_108720, A(0), SPL_SIZE) { spl_vf2C4(GM_PASS); }
GM_HLE_VOID(fn_3_1087D0, A(0), SPL_SIZE) { spl_vf2B0(GM_PASS); }
GM_HLE_VOID(fn_3_108860, A(0), SPL_SIZE) { spl_fB630(GM_PASS); }
GM_HLE_VOID(fn_3_108900, A(0), SPL_SIZE) { spl_fB6D0(GM_PASS); }
GM_HLE_VOID(fn_3_1089B0, A(0), SPL_SIZE) { spl_vf2D8(GM_PASS); }
GM_HLE_VOID(fn_3_108A50, A(0), SPL_SIZE) { spl_fB820(GM_PASS); }
GM_HLE_VOID(fn_3_108B00, A(0), SPL_SIZE) { spl_vf2DC(GM_PASS); }
GM_HLE_VOID(fn_3_108BA0, A(0), SPL_SIZE) { spl_vf2CC(GM_PASS); }
GM_HLE_VOID(fn_3_108BE0, A(0), SPL_SIZE) { spl_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_108C20, A(0), SPL_SIZE) { spl_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_108C30, A(0), SPL_SIZE) { spl_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_108D70, A(0), SPL_SIZE) { spl_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_108D80, A(0), SPL_SIZE) { spl_vf2AC(GM_PASS); }
GM_HLE_VOID(fn_3_108D90, A(0), SPL_SIZE) { spl_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_108E20, A(0), SPL_SIZE) { spl_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_108E30, A(0), SPL_SIZE) { spl_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_108E60, A(0), SPL_SIZE) { spl_vf2C8(GM_PASS); }
GM_HLE_INT (fn_3_108E80, A(0), SPL_SIZE) { spl_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_108F20, SPL_SID_BASE, SPL_SID_LEN) { spl_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_1091C0, A(0), SPL_SIZE) { spl_superID_RetMove(GM_PASS); }
GM_HLE_INT (fn_3_1091D0, A(0), SPL_SIZE) { spl_superID_GoMove(GM_PASS); }
GM_HLE_INT (fn_3_1094C0, A(0), SPR_SIZE) { spr_build(GM_PASS); }
GM_HLE_VOID(fn_3_1095A0, A(0), SPR_SIZE) { spr_vf2C4(GM_PASS); }
GM_HLE_VOID(fn_3_109650, A(0), SPR_SIZE) { spr_vf2B0(GM_PASS); }
GM_HLE_VOID(fn_3_1096E0, A(0), SPR_SIZE) { spr_fC4B0(GM_PASS); }
GM_HLE_VOID(fn_3_109780, A(0), SPR_SIZE) { spr_fC550(GM_PASS); }
GM_HLE_VOID(fn_3_109830, A(0), SPR_SIZE) { spr_vf2D8(GM_PASS); }
GM_HLE_VOID(fn_3_1098D0, A(0), SPR_SIZE) { spr_fC6A0(GM_PASS); }
GM_HLE_VOID(fn_3_109980, A(0), SPR_SIZE) { spr_vf2DC(GM_PASS); }
GM_HLE_VOID(fn_3_109A20, A(0), SPR_SIZE) { spr_vf2CC(GM_PASS); }
GM_HLE_VOID(fn_3_109A60, A(0), SPR_SIZE) { spr_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_109AA0, A(0), SPR_SIZE) { spr_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_109AB0, A(0), SPR_SIZE) { spr_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_109BF0, A(0), SPR_SIZE) { spr_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_109C00, A(0), SPR_SIZE) { spr_vf2AC(GM_PASS); }
GM_HLE_VOID(fn_3_109C10, A(0), SPR_SIZE) { spr_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_109CA0, A(0), SPR_SIZE) { spr_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_109CD0, A(0), SPR_SIZE) { spr_vf2C8(GM_PASS); }
GM_HLE_INT (fn_3_109CE0, A(0), SPR_SIZE) { spr_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_109D80, SPR_SID_BASE, SPR_SID_LEN) { spr_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_10A020, A(0), SPR_SIZE) { spr_superID_RetMove(GM_PASS); }
GM_HLE_INT (fn_3_10A030, A(0), SPR_SIZE) { spr_superID_GoMove(GM_PASS); }
GM_HLE_INT (fn_3_10A320, A(0), SD_SIZE) { sd_build(GM_PASS); }
GM_HLE_VOID(fn_3_10A3C0, A(0), SD_SIZE) { sd_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_10A460, A(0), SD_SIZE) { sd_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_10A4C0, A(0), SD_SIZE) { sd_fD290(GM_PASS); }
GM_HLE_INT (fn_3_10A4D0, A(0), SD_SIZE) { sd_preDraw(GM_PASS); }
GM_HLE_INT (fn_3_10A520, A(0), SD_SIZE) { sd_dtor(GM_PASS); }
GM_HLE_INT (fn_3_10A5B0, A(0), SYB_SIZE) { syb_build(GM_PASS); }
GM_HLE_VOID(fn_3_10A740, A(0), SYB_SIZE) { syb_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_10A790, A(0), SYB_SIZE) { syb_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_10A7E0, A(0), SYB_SIZE) { syb_fD5B0(GM_PASS); }
GM_HLE_VOID(fn_3_10A820, A(0), SYB_SIZE) { syb_callback_D5F0(GM_PASS); }
GM_HLE_VOID(fn_3_10A860, A(0), SYB_SIZE) { syb_callback_D630(GM_PASS); }
GM_HLE_VOID(fn_3_10A8B0, A(0), SYB_SIZE) { syb_callback_D680(GM_PASS); }
GM_HLE_VOID(fn_3_10A8F0, A(0), SYB_SIZE) { syb_callback_D6C0(GM_PASS); }
GM_HLE_INT (fn_3_10A940, A(0), SYB_SIZE) { syb_preExecute(GM_PASS); }
GM_HLE_VOID(fn_3_10AB00, A(0), SYB_SIZE) { syb_fD8D0(GM_PASS); }
GM_HLE_VOID(fn_3_10AB60, A(0), SYB_SIZE) { syb_fD930(GM_PASS); }
GM_HLE_VOID(fn_3_10ABD0, A(0), SYB_SIZE) { syb_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_10AC30, A(0), SYB_SIZE) { syb_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_10AC40, A(0), SYB_SIZE) { syb_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_10AD40, A(0), SYB_SIZE) { syb_vf280(GM_PASS); }
GM_HLE_VOID(fn_3_10AD60, A(0), SYB_SIZE) { syb_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_10AD70, A(0), SYB_SIZE) { syb_vf284(GM_PASS); }
GM_HLE_VOID(fn_3_10AE40, A(0), SYB_SIZE) { syb_initializeState_Syncro(GM_PASS); }
GM_HLE_VOID(fn_3_10AE60, A(0), SYB_SIZE) { syb_finalizeState_Syncro(GM_PASS); }
GM_HLE_VOID(fn_3_10AE70, A(0), SYB_SIZE) { syb_executeState_Syncro(GM_PASS); }
GM_HLE_VOID(fn_3_10AEC0, A(0), SYB_SIZE) { syb_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_10AEE0, A(0), SYB_SIZE) { syb_vf2A0(GM_PASS); }
GM_HLE_INT (fn_3_10AF30, A(0), SYB_SIZE) { syb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_10B0B0, SYB_SID_BASE, SYB_SID_LEN) { syb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_10B420, A(0), SYB_SIZE) { syb_superID_Fire(GM_PASS); }
GM_HLE_INT (fn_3_10B430, A(0), SYB_SIZE) { syb_superID_Wait(GM_PASS); }
GM_HLE_INT (fn_3_10B720, A(0), TR_SIZE) { tr_build(GM_PASS); }
GM_HLE_INT (fn_3_10B770, A(0), TR_SIZE) { tr_create(GM_PASS); }
GM_HLE_INT (fn_3_10B780, A(0), TR_SIZE) { tr_dtor(GM_PASS); }
GM_HLE_INT (fn_3_10B7E0, A(0), TER_SIZE) { ter_build(GM_PASS); }
GM_HLE_INT (fn_3_10B970, A(0), TER_SIZE) { ter_buildBig(GM_PASS); }
GM_HLE_INT (fn_3_10BB00, A(0), TER_SIZE) { ter_create(GM_PASS); }
GM_HLE_INT (fn_3_10BD90, A(0), TER_SIZE) { ter_execute(GM_PASS); }
GM_HLE_INT (fn_3_10BF60, A(0), TER_SIZE) { ter_draw(GM_PASS); }
GM_HLE_INT (fn_3_10BFE0, A(0), TER_SIZE) { ter_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_10C010, A(0), TER_SIZE) { ter_callback_EDE0(GM_PASS); }
GM_HLE_VOID(fn_3_10C034, A(0), TER_SIZE) { ter_fEE04(GM_PASS); }
GM_HLE_VOID(fn_3_10C040, A(0), TER_SIZE) { ter_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_10C0B0, A(0), TER_SIZE) { ter_fEE80(GM_PASS); }
GM_HLE_INT (fn_3_10C130, A(0), TER_SIZE) { ter_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_10C1B0, A(0), TER_SIZE) { ter_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_10C230, A(0), TER_SIZE) { ter_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_10C3D0, A(0), TER_SIZE) { ter_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_3_10C450, A(0), TER_SIZE) { ter_calcMatrices(GM_PASS); }
GM_HLE_VOID(fn_3_10C7A0, A(0), TER_SIZE) { ter_turnDone(GM_PASS); }
GM_HLE_VOID(fn_3_10C810, A(0), TER_SIZE) { ter_modelSetup(GM_PASS); }
GM_HLE_VOID(fn_3_10CC90, A(0), TER_SIZE) { ter_setAnim(GM_PASS); }
GM_HLE_VOID(fn_3_10CDC0, A(0), TER_SIZE) { ter_fFB90(GM_PASS); }
GM_HLE_VOID(fn_3_10CEE0, A(0), TER_SIZE) { ter_playAnims(GM_PASS); }
GM_HLE_VOID(fn_3_10CF80, A(0), TER_SIZE) { ter_anmMode1(GM_PASS); }
GM_HLE_VOID(fn_3_10CFF0, A(0), TER_SIZE) { ter_anmMode3(GM_PASS); }
GM_HLE_VOID(fn_3_10D060, A(0), TER_SIZE) { ter_animsDone(GM_PASS); }
GM_HLE_VOID(fn_3_10D0C0, A(0), TER_SIZE) { ter_effect(GM_PASS); }
GM_HLE_VOID(fn_3_10D140, A(0), TER_SIZE) { ter_killedByLevelClear(GM_PASS); }
GM_HLE_VOID(fn_3_10D1B0, A(0), TER_SIZE) { ter_targetOffset(GM_PASS); }
GM_HLE_VOID(fn_3_10D290, A(0), TER_SIZE) { ter_f0060(GM_PASS); }
GM_HLE_VOID(fn_3_10D3E0, A(0), TER_SIZE) { ter_f01B0(GM_PASS); }
GM_HLE_VOID(fn_3_10D5F0, A(0), TER_SIZE) { ter_chase(GM_PASS); }
GM_HLE_VOID(fn_3_10D8B0, A(0), TER_SIZE) { ter_moveUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_10DA00, A(0), TER_SIZE) { ter_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_10DA50, A(0), TER_SIZE) { ter_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_10DA60, A(0), TER_SIZE) { ter_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_10DAA0, A(0), TER_SIZE) { ter_initializeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_10DB40, A(0), TER_SIZE) { ter_finalizeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_10DB50, A(0), TER_SIZE) { ter_executeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_10DC90, A(0), TER_SIZE) { ter_initializeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_10DD10, A(0), TER_SIZE) { ter_finalizeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_10DD20, A(0), TER_SIZE) { ter_executeState_Recover(GM_PASS); }
GM_HLE_INT (fn_3_10DDE0, A(0), TER_SIZE) { ter_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_10DE10, A(0), TER_SIZE) { ter_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_10DE40, A(0), TER_SIZE) { ter_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_10DE50, A(0), TER_SIZE) { ter_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_10DFA0, TER_SID_BASE, TER_SID_LEN) { ter_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_10E3A0, A(0), TM_SIZE) { tm_build(GM_PASS); }
GM_HLE_INT (fn_3_10E430, A(0), TM_SIZE) { tm_create(GM_PASS); }
GM_HLE_VOID(fn_3_10E4F0, A(0), TM_SIZE) { tm_f12C0(GM_PASS); }
GM_HLE_INT (fn_3_10E5E0, A(0), TM_SIZE) { tm_execute(GM_PASS); }
GM_HLE_INT (fn_3_10E640, A(0), TM_SIZE) { tm_draw(GM_PASS); }
GM_HLE_VOID(fn_3_10E670, A(0), TM_SIZE) { tm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_10E680, A(0), TM_SIZE) { tm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_10E690, A(0), TM_SIZE) { tm_f1460(GM_PASS); }
GM_HLE_VOID(fn_3_10E7D0, A(0), TM_SIZE) { tm_initializeState_ReadySt(GM_PASS); }
GM_HLE_VOID(fn_3_10E870, A(0), TM_SIZE) { tm_finalizeState_ReadySt(GM_PASS); }
GM_HLE_VOID(fn_3_10E880, A(0), TM_SIZE) { tm_executeState_ReadySt(GM_PASS); }
GM_HLE_VOID(fn_3_10E920, A(0), TM_SIZE) { tm_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_10E9B0, A(0), TM_SIZE) { tm_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_10E9C0, A(0), TM_SIZE) { tm_executeState_Ready(GM_PASS); }
GM_HLE_INT (fn_3_10EA30, A(0), TM_SIZE) { tm_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_10EAC0, TM_SID_BASE, TM_SID_LEN) { tm_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_10EE00, A(0), TP_SIZE) { tp_build(GM_PASS); }
GM_HLE_INT (fn_3_10EEE0, A(0), TP_SIZE) { tp_create(GM_PASS); }
GM_HLE_INT (fn_3_10EFA0, A(0), TP_SIZE) { tp_execute(GM_PASS); }
GM_HLE_INT (fn_3_10F010, A(0), TP_SIZE) { tp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_10F040, A(0), TP_SIZE) { tp_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_10F050, A(0), TP_SIZE) { tp_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_10F120, A(0), TP_SIZE) { tp_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_10F1C0, A(0), TP_SIZE) { tp_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_10F220, A(0), TP_SIZE) { tp_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_10F280, A(0), TP_SIZE) { tp_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_10F3A0, A(0), TP_SIZE) { tp_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_10F3B0, A(0), TP_SIZE) { tp_f2180(GM_PASS); }
GM_HLE_VOID(fn_3_10F4B0, A(0), TP_SIZE) { tp_f2280(GM_PASS); }
GM_HLE_VOID(fn_3_10F670, A(0), TP_SIZE) { tp_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_10F700, A(0), TP_SIZE) { tp_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_10F710, A(0), TP_SIZE) { tp_executeState_Jump(GM_PASS); }
GM_HLE_INT (fn_3_10F940, A(0), TP_SIZE) { tp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_10F9F0, TP_SID_BASE, TP_SID_LEN) { tp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_10FC80, A(0), TGM_SIZE) { tgm_build(GM_PASS); }
GM_HLE_INT (fn_3_10FD40, A(0), TGM_SIZE) { tgm_create(GM_PASS); }
GM_HLE_VOID(fn_3_10FE60, A(0), TGM_SIZE) { tgm_f2C30(GM_PASS); }
GM_HLE_INT (fn_3_10FF80, A(0), TGM_SIZE) { tgm_execute(GM_PASS); }
GM_HLE_INT (fn_3_10FFE0, A(0), TGM_SIZE) { tgm_draw(GM_PASS); }
GM_HLE_VOID(fn_3_110020, A(0), TGM_SIZE) { tgm_f2DF0(GM_PASS); }
GM_HLE_VOID(fn_3_110030, A(0), TGM_SIZE) { tgm_f2E00(GM_PASS); }
GM_HLE_VOID(fn_3_110040, A(0), TGM_SIZE) { tgm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_110050, A(0), TGM_SIZE) { tgm_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_110060, A(0), TGM_SIZE) { tgm_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_110100, A(0), TGM_SIZE) { tgm_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_110144, A(0), TGM_SIZE) { tgm_f2F14(GM_PASS); }
GM_HLE_VOID(fn_3_110150, A(0), TGM_SIZE) { tgm_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_1101B0, A(0), TGM_SIZE) { tgm_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_110350, A(0), TGM_SIZE) { tgm_f3120(GM_PASS); }
GM_HLE_VOID(fn_3_110580, A(0), TGM_SIZE) { tgm_f3350(GM_PASS); }
GM_HLE_VOID(fn_3_1105A0, A(0), TGM_SIZE) { tgm_f3370(GM_PASS); }
GM_HLE_VOID(fn_3_1106F0, A(0), TGM_SIZE) { tgm_f34C0(GM_PASS); }
GM_HLE_VOID(fn_3_110850, A(0), TGM_SIZE) { tgm_f3620(GM_PASS); }
GM_HLE_VOID(fn_3_110A30, A(0), TGM_SIZE) { tgm_f3800(GM_PASS); }
GM_HLE_VOID(fn_3_110AF0, A(0), TGM_SIZE) { tgm_f38C0(GM_PASS); }
GM_HLE_VOID(fn_3_110BF0, A(0), TGM_SIZE) { tgm_f39C0(GM_PASS); }
GM_HLE_VOID(fn_3_110C60, A(0), TGM_SIZE) { tgm_f3A30(GM_PASS); }
GM_HLE_VOID(fn_3_110E90, A(0), TGM_SIZE) { tgm_f3C60(GM_PASS); }
GM_HLE_VOID(fn_3_110F30, A(0), TGM_SIZE) { tgm_f3D00(GM_PASS); }
GM_HLE_VOID(fn_3_111000, A(1), TGM_SIZE, A(0), 8) { tgm_f3DD0(GM_PASS); }
GM_HLE_VOID(fn_3_111210, A(0), TGM_SIZE) { tgm_f3FE0(GM_PASS); }
GM_HLE_VOID(fn_3_111270, A(0), TGM_SIZE) { tgm_f4040(GM_PASS); }
GM_HLE_VOID(fn_3_111390, A(0), TGM_SIZE) { tgm_f4160(GM_PASS); }
GM_HLE_VOID(fn_3_1114B0, A(0), TGM_SIZE) { tgm_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_111690, A(0), TGM_SIZE) { tgm_f4460(GM_PASS); }
GM_HLE_VOID(fn_3_111940, A(0), TGM_SIZE) { tgm_f4710(GM_PASS); }
GM_HLE_VOID(fn_3_111980, A(0), TGM_SIZE) { tgm_f4750(GM_PASS); }
GM_HLE_VOID(fn_3_111B00, A(0), TGM_SIZE) { tgm_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_111BF0, A(0), TGM_SIZE) { tgm_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_111C00, A(0), TGM_SIZE) { tgm_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_111DA0, A(0), TGM_SIZE) { tgm_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_111DB0, A(0), TGM_SIZE) { tgm_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_111DD0, A(0), TGM_SIZE) { tgm_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_111E70, A(0), TGM_SIZE) { tgm_initializeState_WindTurn(GM_PASS); }
GM_HLE_VOID(fn_3_111E80, A(0), TGM_SIZE) { tgm_finalizeState_WindTurn(GM_PASS); }
GM_HLE_VOID(fn_3_111E90, A(0), TGM_SIZE) { tgm_executeState_WindTurn(GM_PASS); }
GM_HLE_VOID(fn_3_111F90, A(0), TGM_SIZE) { tgm_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_111FD0, A(0), TGM_SIZE) { tgm_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_111FE0, A(0), TGM_SIZE) { tgm_executeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_112100, A(0), TGM_SIZE) { tgm_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_112220, A(0), TGM_SIZE) { tgm_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_112230, A(0), TGM_SIZE) { tgm_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_1122E0, A(0), TGM_SIZE) { tgm_initializeState_DieBreak(GM_PASS); }
GM_HLE_VOID(fn_3_112370, A(0), TGM_SIZE) { tgm_finalizeState_DieBreak(GM_PASS); }
GM_HLE_VOID(fn_3_112380, A(0), TGM_SIZE) { tgm_executeState_DieBreak(GM_PASS); }
GM_HLE_VOID(fn_3_112430, A(0), TGM_SIZE) { tgm_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_112440, A(0), TGM_SIZE) { tgm_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_112450, A(0), TGM_SIZE) { tgm_vf224(GM_PASS); }
GM_HLE_VOID(fn_3_112460, A(0), TGM_SIZE) { tgm_vf25C(GM_PASS); }
GM_HLE_INT (fn_3_112470, A(0), TGM_SIZE) { tgm_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_112480, A(0), TGM_SIZE) { tgm_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_1124B0, A(0), TGM_SIZE) { tgm_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_1124E0, A(0), TGM_SIZE) { tgm_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_1124F0, A(0), TGM_SIZE) { tgm_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_112500, A(0), TGM_SIZE) { tgm_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1125B0, TGM_SID_BASE, TGM_SID_LEN) { tgm_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_112B90, A(0), TGM_SIZE) { tgm_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_112BA0, A(0), TGM_SIZE) { tgm_superID_Ice(GM_PASS); }
GM_HLE_INT (fn_3_112E90, A(0), TT_SIZE) { tt_build(GM_PASS); }
GM_HLE_INT (fn_3_112F50, A(0), TT_SIZE) { tt_create(GM_PASS); }
GM_HLE_VOID(fn_3_113130, A(0), TT_SIZE) { tt_f5F00(GM_PASS); }
GM_HLE_VOID(fn_3_113210, A(0), TT_SIZE) { tt_f5FE0(GM_PASS); }
GM_HLE_VOID(fn_3_113280, A(0), TT_SIZE) { tt_f6050(GM_PASS); }
GM_HLE_INT (fn_3_113330, A(0), TT_SIZE) { tt_execute(GM_PASS); }
GM_HLE_INT (fn_3_1133C0, A(0), TT_SIZE) { tt_draw(GM_PASS); }
GM_HLE_VOID(fn_3_1133F0, A(0), TT_SIZE) { tt_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_113400, A(0), TT_SIZE) { tt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_113410, A(0), TT_SIZE) { tt_f61E0(GM_PASS); }
GM_HLE_VOID(fn_3_1134F0, A(0), TT_SIZE) { tt_f62C0(GM_PASS); }
GM_HLE_VOID(fn_3_113530, A(0), TT_SIZE) { tt_f6300(GM_PASS); }
GM_HLE_VOID(fn_3_1136B0, A(0), TT_SIZE) { tt_f6480(GM_PASS); }
GM_HLE_VOID(fn_3_113750, A(0), TT_SIZE) { tt_f6520(GM_PASS); }
GM_HLE_VOID(fn_3_1137F0, A(0), TT_SIZE) { tt_f65C0(GM_PASS); }
GM_HLE_VOID(fn_3_113860, A(0), TT_SIZE) { tt_f6630(GM_PASS); }
GM_HLE_VOID(fn_3_113910, A(0), TT_SIZE) { tt_f66E0(GM_PASS); }
GM_HLE_VOID(fn_3_113920, A(0), TT_SIZE) { tt_f66F0(GM_PASS); }
GM_HLE_VOID(fn_3_113970, A(0), TT_SIZE) { tt_f6740(GM_PASS); }
GM_HLE_INT (fn_3_1139E0, A(0), TT_SIZE) { tt_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_113B10, A(0), TT_SIZE) { tt_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_113B30, A(0), TT_SIZE) { tt_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_113B40, A(0), TT_SIZE) { tt_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_113BC0, A(0), TT_SIZE) { tt_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_113BE0, A(0), TT_SIZE) { tt_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_113BF0, A(0), TT_SIZE) { tt_executeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_113C80, A(0), TT_SIZE) { tt_initializeState_InIceLump(GM_PASS); }
GM_HLE_VOID(fn_3_113CB0, A(0), TT_SIZE) { tt_finalizeState_InIceLump(GM_PASS); }
GM_HLE_VOID(fn_3_113CC0, A(0), TT_SIZE) { tt_executeState_InIceLump(GM_PASS); }
GM_HLE_VOID(fn_3_113D20, A(0), TT_SIZE) { tt_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_113D60, A(0), TT_SIZE) { tt_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_113D70, A(0), TT_SIZE) { tt_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_114000, A(0), TT_SIZE) { tt_vf5C(GM_PASS); }
GM_HLE_INT (TogeTekkyuIceballCollision, A(0), TT_SIZE) { tt_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_114040, A(0), TT_SIZE) { tt_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_114070, A(0), TT_SIZE) { tt_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_114080, A(0), TT_SIZE) { tt_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_114130, TT_SID_BASE, TT_SID_LEN) { tt_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_1145F0, A(0), TZ_SIZE) { tz_build(GM_PASS); }
GM_HLE_VOID(fn_3_1146E0, A(0), TZ_SIZE) { tz_vf300(GM_PASS); }
GM_HLE_VOID(fn_3_114B80, A(0), TZ_SIZE) { tz_vf308(GM_PASS); }
GM_HLE_VOID(fn_3_114BF0, A(0), TZ_SIZE) { tz_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_114C90, A(0), TZ_SIZE) { tz_spawn(GM_PASS); }
GM_HLE_VOID(fn_3_114CB0, A(0), TZ_SIZE) { tz_initializeState_Hold_Jugem(GM_PASS); }
GM_HLE_VOID(fn_3_114CC0, A(0), TZ_SIZE) { tz_finalizeState_Hold_Jugem(GM_PASS); }
GM_HLE_VOID(fn_3_114DC0, A(0), TZ_SIZE) { tz_executeState_Hold_Jugem(GM_PASS); }
GM_HLE_VOID(fn_3_114DF8, A(0), TZ_SIZE) { tz_f7BC8(GM_PASS); }
GM_HLE_VOID(fn_3_114E00, A(0), TZ_SIZE) { tz_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_114E80, A(0), TZ_SIZE) { tz_vf304(GM_PASS); }
GM_HLE_INT (fn_3_114EE0, A(0), TZ_SIZE) { tz_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_114FB0, TZ_SID_BASE, TZ_SID_LEN) { tz_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_115240, A(0), TD_SIZE) { td_build(GM_PASS); }
GM_HLE_VOID(fn_3_1152E0, A(0), TD_SIZE) { td_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_1153A0, A(0), TD_SIZE) { td_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_115420, A(0), TD_SIZE) { td_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_115470, A(0), TD_SIZE) { td_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_1154C0, A(0), TD_SIZE) { td_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_115500, A(0), TD_SIZE) { td_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_115540, A(0), TD_SIZE) { td_vf2B0(GM_PASS); }
GM_HLE_VOID(fn_3_115590, A(0), TD_SIZE) { td_vf2AC(GM_PASS); }
GM_HLE_VOID(fn_3_1155F0, A(0), TD_SIZE) { td_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_115640, A(0), TD_SIZE) { td_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_115690, A(0), TD_SIZE) { td_vf280(GM_PASS); }
GM_HLE_INT (fn_3_1156E0, A(0), TD_SIZE) { td_dtor(GM_PASS); }
GM_HLE_INT (fn_3_115770, A(0), TW_SIZE) { tw_build(GM_PASS); }
GM_HLE_INT (fn_3_1157E0, A(0), TW_SIZE) { tw_create(GM_PASS); }
GM_HLE_VOID(fn_3_1158B0, A(0), TW_SIZE) { tw_f8680(GM_PASS); }
GM_HLE_VOID(fn_3_115960, A(0), TW_SIZE) { tw_f8730(GM_PASS); }
GM_HLE_VOID(fn_3_1159E0, A(0), TW_SIZE) { tw_f87B0(GM_PASS); }
GM_HLE_VOID(fn_3_115A24, A(0), TW_SIZE) { tw_f87F4(GM_PASS); }
GM_HLE_VOID(fn_3_115A30, A(0), TW_SIZE) { tw_f8800(GM_PASS); }
GM_HLE_INT (fn_3_115B30, A(0), TW_SIZE) { tw_execute(GM_PASS); }
GM_HLE_INT (fn_3_115B70, A(0), TW_SIZE) { tw_draw(GM_PASS); }
GM_HLE_INT (fn_3_115C10, A(0), TW_SIZE) { tw_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_115C70, A(0), TW_SIZE) { tw_dtor(GM_PASS); }
GM_HLE_INT (fn_3_115CF0, A(0), UZ_SIZE) { uz_build(GM_PASS); }
GM_HLE_VOID(fn_3_115DC0, A(0), UZ_SIZE) { uz_callback_8B90(GM_PASS); }
GM_HLE_INT (fn_3_115E00, A(0), UZ_SIZE) { uz_buildUnira(GM_PASS); }
GM_HLE_INT (fn_3_115EE0, A(0), UZ_SIZE) { uz_dtor(GM_PASS); }
GM_HLE_INT (fn_3_115F70, A(0), UZ_SIZE) { uz_create(GM_PASS); }
GM_HLE_INT (fn_3_1161D0, A(0), UZ_SIZE) { en17_test_hook(GM_PASS); uz_execute(GM_PASS); }
GM_HLE_INT (fn_3_116490, A(0), UZ_SIZE) { uz_draw(GM_PASS); }
GM_HLE_INT (fn_3_1164C0, A(0), UZ_SIZE) { uz_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1164D0, A(0), UZ_SIZE) { uz_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_1164F0, A(0), UZ_SIZE) { uz_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_116600, A(0), UZ_SIZE) { uz_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_116670, A(0), UZ_SIZE) { uz_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_1166E0, A(0), UZ_SIZE) { uz_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_116770, A(0), UZ_SIZE) { uz_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_1167C0, A(0), UZ_SIZE) { uz_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_116800, A(0), UZ_SIZE) { uz_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_116920, A(0), UZ_SIZE) { uz_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_116990, A(0), UZ_SIZE) { uz_f9760(GM_PASS); }
GM_HLE_VOID(fn_3_116AB0, A(0), UZ_SIZE) { uz_calcModel(GM_PASS); }
GM_HLE_VOID(fn_3_116BF0, A(0), UZ_SIZE) { uz_modelSetup(GM_PASS); }
GM_HLE_VOID(fn_3_116DF0, A(0), UZ_SIZE) { uz_playAnims(GM_PASS); }
GM_HLE_VOID(fn_3_116E50, A(0), UZ_SIZE) { uz_lookAtPlayer(GM_PASS); }
GM_HLE_VOID(fn_3_117080, A(0), UZ_SIZE) { uz_vf224(GM_PASS); }
GM_HLE_VOID(fn_3_1170C0, A(0), UZ_SIZE) { uz_bubbles(GM_PASS); }
GM_HLE_VOID(fn_3_117250, A(0), UZ_SIZE) { uz_startBurst(GM_PASS); }
GM_HLE_VOID(fn_3_1172C0, A(0), UZ_SIZE) { uz_fA090(GM_PASS); }
GM_HLE_VOID(fn_3_117400, A(0), UZ_SIZE) { uz_fA1D0(GM_PASS); }
GM_HLE_VOID(fn_3_1174C0, A(0), UZ_SIZE) { uz_fA290(GM_PASS); }
GM_HLE_VOID(fn_3_117530, A(0), UZ_SIZE) { uz_fA300(GM_PASS); }
GM_HLE_VOID(fn_3_117580, A(0), UZ_SIZE) { uz_fA350(GM_PASS); }
GM_HLE_VOID(fn_3_117680, A(0), UZ_SIZE) { uz_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1176A0, A(0), UZ_SIZE) { uz_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1176B0, A(0), UZ_SIZE) { uz_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1176C0, A(0), UZ_SIZE) { uz_initializeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_3_1176E0, A(0), UZ_SIZE) { uz_finalizeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_3_1176F0, A(0), UZ_SIZE) { uz_executeState_Udmove(GM_PASS); }
GM_HLE_VOID(fn_3_117740, A(0), UZ_SIZE) { uz_initializeState_Lrmove(GM_PASS); }
GM_HLE_VOID(fn_3_117760, A(0), UZ_SIZE) { uz_finalizeState_Lrmove(GM_PASS); }
GM_HLE_VOID(fn_3_117770, A(0), UZ_SIZE) { uz_executeState_Lrmove(GM_PASS); }
GM_HLE_VOID(fn_3_1177C0, A(0), UZ_SIZE) { uz_initializeState_IceBreakFall(GM_PASS); }
GM_HLE_VOID(fn_3_1178D0, A(0), UZ_SIZE) { uz_finalizeState_IceBreakFall(GM_PASS); }
GM_HLE_VOID(fn_3_1178E0, A(0), UZ_SIZE) { uz_executeState_IceBreakFall(GM_PASS); }
GM_HLE_VOID(fn_3_117BC0, A(0), UZ_SIZE) { uz_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_117C50, A(0), UZ_SIZE) { uz_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_117C60, A(0), UZ_SIZE) { uz_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_117CF0, A(0), UZ_SIZE) { uz_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_117D30, A(0), UZ_SIZE) { uz_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_117D40, A(0), UZ_SIZE) { uz_executeState_Ice(GM_PASS); }
GM_HLE_INT (fn_3_117F10, A(0), UZ_SIZE) { uz_c0_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_117FB0, UZ_SID_BASE, UZ_SID_LEN) { uz_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_118550, A(0), UZ_SIZE) { uz_superID_Ice(GM_PASS); }
GM_HLE_INT (fn_3_118560, A(0), UZ_SIZE) { uz_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_118850, A(0), DW_SIZE) { dw_build(GM_PASS); }
GM_HLE_VOID(fn_3_1188D0, A(0), DW_SIZE) { dw_spawn(GM_PASS); }
GM_HLE_VOID(fn_3_118970, A(0), DW_SIZE) { dw_fB740(GM_PASS); }
GM_HLE_VOID(fn_3_118A10, A(0), DW_SIZE) { dw_tick(GM_PASS); }
GM_HLE_INT (fn_3_118AD0, A(0), DW_SIZE) { dw_create(GM_PASS); }
GM_HLE_INT (fn_3_118B40, A(0), DW_SIZE) { dw_execute(GM_PASS); }
GM_HLE_VOID(fn_3_118BD0, A(0), DW_SIZE) { dw_checkPlayer(GM_PASS); }
GM_HLE_VOID(fn_3_118C30, A(0), DW_SIZE) { dw_callback_BA00(GM_PASS); }
GM_HLE_VOID(fn_3_118CA0, A(0), DW_SIZE) { dw_areaFree(GM_PASS); }
GM_HLE_VOID(fn_3_118D00, A(0), DW_SIZE) { dw_callback_BAD0(GM_PASS); }
GM_HLE_VOID(fn_3_118DA0, A(0), DW_SIZE) { dw_callback_BB70(GM_PASS); }
GM_HLE_VOID(fn_3_118E30, A(0), DW_SIZE) { dw_findOverlap(GM_PASS); }
GM_HLE_INT (fn_3_118F20, A(0), DW_SIZE) { dw_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en17)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   the Unizoo's execute (4-1: RT_WARP=3,0,0,0, the first at x 1040). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E17_SCRATCH         0x80380000u
#define E17_SCRATCH_LEN     0x2000
#define E17_S_PTR           (E17_SCRATCH + 0x1000)
#define E17_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E17_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E17_LOWMEM_LEN      0x20000
#define E17_ROUNDS          300
static const gm_test_t e17_tests[] = {
    GM_TEST(fn_3_108C20, 0, ""), GM_TEST(fn_3_108D80, 0, ""), GM_TEST(fn_3_108E20, 0, ""), GM_TEST(fn_3_108E60, 0, ""),
    GM_TEST(fn_3_109AA0, 0, ""), GM_TEST(fn_3_109C00, 0, ""), GM_TEST(fn_3_109CD0, 0, ""), GM_TEST(fn_3_10A4C0, 0, ""),
    GM_TEST(fn_3_10AC30, 0, ""), GM_TEST(fn_3_10AD60, 0, ""), GM_TEST(fn_3_10AE60, 0, ""), GM_TEST(fn_3_10B770, GMV_RET, ""),
    GM_TEST(fn_3_10C034, 0, ""), GM_TEST(fn_3_10DA50, 0, ""), GM_TEST(fn_3_10DB40, 0, ""), GM_TEST(fn_3_10DD10, 0, ""),
    GM_TEST(fn_3_10DE40, GMV_RET, ""), GM_TEST(fn_3_10E670, 0, ""), GM_TEST(fn_3_10E680, GMV_RET, ""), GM_TEST(fn_3_10E870, 0, ""),
    GM_TEST(fn_3_10E9B0, 0, ""), GM_TEST(fn_3_10F700, 0, ""), GM_TEST(fn_3_110040, 0, ""), GM_TEST(fn_3_110050, GMV_RET, ""),
    GM_TEST(fn_3_110144, 0, ""), GM_TEST(fn_3_111BF0, 0, ""), GM_TEST(fn_3_111DA0, 0, ""), GM_TEST(fn_3_111DB0, 0, ""),
    GM_TEST(fn_3_111E70, 0, ""), GM_TEST(fn_3_111E80, 0, ""), GM_TEST(fn_3_112370, 0, ""), GM_TEST(fn_3_112450, 0, ""),
    GM_TEST(fn_3_112460, 0, ""), GM_TEST(fn_3_112470, GMV_RET, ""), GM_TEST(fn_3_1124E0, GMV_RET, ""), GM_TEST(fn_3_1124F0, GMV_RET, ""),
    GM_TEST(fn_3_1133F0, 0, ""), GM_TEST(fn_3_113400, GMV_RET, ""), GM_TEST(fn_3_1134F0, 0, ""), GM_TEST(fn_3_113910, 0, ""),
    GM_TEST(fn_3_113B30, 0, ""), GM_TEST(fn_3_113BE0, 0, ""), GM_TEST(fn_3_113CB0, 0, ""), GM_TEST(fn_3_113D60, 0, ""),
    GM_TEST(fn_3_114070, GMV_RET, ""), GM_TEST(fn_3_114CB0, 0, ""), GM_TEST(fn_3_114DF8, 0, ""), GM_TEST(fn_3_115A24, 0, ""),
    GM_TEST(fn_3_1164C0, GMV_RET, ""), GM_TEST(fn_3_1174C0, 0, "PPPPPP"), GM_TEST(fn_3_117530, 0, "PPP"), GM_TEST(fn_3_1176A0, 0, ""),
    GM_TEST(fn_3_1176E0, 0, ""), GM_TEST(fn_3_117760, 0, ""), GM_TEST(fn_3_1178D0, 0, ""),
};
static void e17_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E17_SCRATCH_LEN; a += 4)
        gm_set_u32(E17_SCRATCH + a, gm_rand() % 2 ? E17_SCRATCH + (gm_rand() % E17_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e17_arg(char k) {
    if (k == 'P') return E17_S_PTR;
    return 0xDEADBEEFu;
}
static void e17_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en17")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E17_SCRATCH, E17_SCRATCH_LEN, E17_LOWMEM, E17_LOWMEM_LEN };
    const gm_selftest_t t = { "en17", e17_tests, (int)(sizeof e17_tests / sizeof *e17_tests), E17_ROUNDS, r, 2, e17_randomize, e17_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN17)
   RT_TEST_EN17="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   the Unizoo's execute (EN_UNIZOO / EN_UNIRA; so in 4-1: RT_WARP=3,0,0,0, from x 1040) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is the Unizoo's execute: leave fn_3_1161D0 out of
   an `orig:` list. */
#define TS_RES_MNG_P        0x8042A038u /* (the dResMng_c pointer: the archives) */
#define TS_CREATE           0x80064610u /* dStageActor_c::create(profile, param, &pos, &angle, layer) */
#define TS_GET_PLAYER       0x8005F900u /* daPyMng_c::getPlayer(i) */
#define TS_ALLOC            0x801628C0u /* AllocateMemoryBlock(size): the game heap */
#define TS_QUEUE_ARC_LOAD   0x800DF840u /* QueueArcLoad(dResMng's list, dir, name, 0) */
#define TS_ARCS_LOADING     0x800DF4E0u /* EnsureAllArcsAreLoaded(dResMng's list + 4): 0 once all are in */
#define TS_MAX              8
#define TS_BUF_POS          0           /* (the buffer: the position, x y z) */
#define TS_BUF_ANGLE        12          /* (the angle, s16 x 3 and a pad) */
#define TS_BUF_DIR          32          /* ("Object") */
#define TS_BUF_ARCS         48          /* (the archives' names, 32 bytes each) */
#define TS_ARC_LEN          32
#define TS_BUF_LEN          (TS_BUF_ARCS + TS_ARC_LEN * TS_MAX)
#define TS_OBJ_DIR          "Object"
enum { TS_WAIT, TS_LOADING, TS_DONE };
typedef struct { unsigned long long frame; uint32_t prof, param; float dx, dy; char arc[TS_ARC_LEN - 4]; int state; } ts_spawn_t;
static void ts_put_str(GM_CTX, uint32_t at, const char *s) {
    (void)ctx;
    do gm_set_u8(at++, (uint8_t)*s); while (*s++);
}
static void e17_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN17");
        while (e && *e && n < TS_MAX) {
            ts_spawn_t *s = &t[n];
            memset(s, 0, sizeof *s);
            if (sscanf(e, "%llu:%u:%x:%f:%f:%27[^;]", &s->frame, &s->prof, &s->param, &s->dx, &s->dy, s->arc) >= 5) n++;
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    for (int i = 0; i < n; i++) {
        ts_spawn_t *s = &t[i];
        if (s->state == TS_DONE || g_frames_presented < s->frame) continue;
        if (!buf) {
            buf = rt_gcall(ctx, base, TS_ALLOC, 1, TS_BUF_LEN);
            if (!buf) return;
            ts_put_str(GM_PASS, buf + TS_BUF_DIR, TS_OBJ_DIR);
        }
        if (s->state == TS_WAIT && s->arc[0]) {
            const uint32_t name = buf + TS_BUF_ARCS + TS_ARC_LEN * (uint32_t)i;
            ts_put_str(GM_PASS, name, s->arc);
            rt_gcall(ctx, base, TS_QUEUE_ARC_LOAD, 4, gm_u32(TS_RES_MNG_P), buf + TS_BUF_DIR, name, 0);
            rt_log("test", "RT_TEST_EN17: the archive %s queued", s->arc);
            s->state = TS_LOADING;
            continue;
        }
        if (s->state == TS_LOADING && rt_gcall(ctx, base, TS_ARCS_LOADING, 1, gm_u32(TS_RES_MNG_P) + 4)) continue;
        const uint32_t pl = rt_gcall(ctx, base, TS_GET_PLAYER, 1, 0);
        if (!pl) continue;
        gm_set_f32(buf + TS_BUF_POS, gm_f32(pl + AC_POS_X) + s->dx);
        gm_set_f32(buf + TS_BUF_POS + 4, gm_f32(pl + AC_POS_Y) + s->dy);
        gm_set_f32(buf + TS_BUF_POS + 8, gm_f32(pl + AC_POS_Z));
        gm_set_u32(buf + TS_BUF_ANGLE, 0);
        gm_set_u32(buf + TS_BUF_ANGLE + 4, 0);
        const uint32_t a = rt_gcall(ctx, base, TS_CREATE, 5, s->prof, s->param, buf + TS_BUF_POS, buf + TS_BUF_ANGLE, 0);
        rt_log("test", "RT_TEST_EN17: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (the Unizoo's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en17_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e17_selftest(GM_PASS);
    e17_spawn(GM_PASS);
    *ctx = keep;
}
