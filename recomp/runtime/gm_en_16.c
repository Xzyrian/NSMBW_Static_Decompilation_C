/* gm_en_16.c - d_enemiesNP's units linked 0x80A9B6E0-0x80AAB40F: the profiles built there -
 * daEnSakasaTogezo_c (EN_SAKASA_TOGEZO: the spiny on the ceiling), daEnSanbo_c (EN_SANBO: the
 * Pokey), daEnSanboEl_c (EN_SANBO_EL: its segments), daEnSanboParts_c (EN_SANBO_PARTS),
 * daEnSlipPenguin_c (EN_SLIP_PENGUIN), daEnSlipPenguin2_c (EN_SLIP_PENGUIN2: the sliding Cooligan),
 * daEnSnakeBlock_c (EN_SNAKEBLOCK: the snake blocks) and daEnStarCoin_c (EN_STAR_COIN,
 * EN_STAR_COIN_LINE, EN_STAR_COIN_VOLT: one class): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-16.md). Functions that were in gm_en_enemies.c
 * (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; daEnBlockMain_c's from its vtable's symbols for the classes that inherit from
 * it; past those, vfXXX); the states from the sFStateID_c PTMFs; the superID getters of the
 * virtual states (sFStateVirtualID_c) by what they return; the helpers by gm_en_enemies.c's names
 * where it had them, else by address (<unit>_fXXXX) with their calls in the comment. Assigned by a
 * script over the module's data (HANDOFF_en-16.md); not here: the StateID template copies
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

#define STZ_SIZE            2520        /* daEnSakasaTogezo_c */
#define SB_SIZE             2048        /* daEnSanbo_c */
#define SBE_SIZE            1560        /* daEnSanboEl_c */
#define SBP_SIZE            1360        /* daEnSanboParts_c */
#define SP_SIZE             1320        /* daEnSlipPenguin_c */
#define SP2_SIZE            4288        /* daEnSlipPenguin2_c */
#define SNK_SIZE            11072       /* daEnSnakeBlock_c */
#define SC_SIZE             1760        /* daEnStarCoin_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define STZ_SID_BASE        0x80B1AC00u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define STZ_SID_LEN         0xC0        /* (their extent, from the addresses the body uses) */
#define SB_SID_BASE         0x80B1ACC0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SB_SID_LEN          0x190       /* (their extent, from the addresses the body uses) */
#define SBE_SID_BASE        0x80B1AE40u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SBE_SID_LEN         0x2A0       /* (their extent, from the addresses the body uses) */
#define SBP_SID_BASE        0x80B1B0E0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SBP_SID_LEN         0x50        /* (their extent, from the addresses the body uses) */
#define SP2_SID_BASE        0x80B1B120u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SP2_SID_LEN         0x270       /* (their extent, from the addresses the body uses) */
#define SNK_SID_BASE        0x80B1B390u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SNK_SID_LEN         0x220       /* (their extent, from the addresses the body uses) */
#define SC_SID_BASE         0x80B1B5D0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define SC_SID_LEN          0x110       /* (their extent, from the addresses the body uses) */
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
#define D_80169CD0          0x80169CD0u /* __ct__Q23m3d5mdl_cFv (by use) */
#define D_80169D20          0x80169D20u /* __dt__Q23m3d5mdl_cFv (by use) */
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
#define D_802EE7D0          0x802EE7D0u /* (by use) */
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
#define D_803063F8          0x803063F8u /* (by use) */
#define D_80315B90          0x80315B90u /* m_startGameInfo__7dInfo_c (by use) */
#define D_80315B98          0x80315B98u /* (by use) */
#define D_80315B9C          0x80315B9Cu /* (by use) */
#define D_80315B9D          0x80315B9Du /* (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329578          0x80329578u /* __vt__Q23m3d11anmTexSrt_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_8032989C          0x8032989Cu /* __vt__Q23mEf16levelOneEffect_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80353A64          0x80353A64u /* (by use) */
#define D_80353CA8          0x80353CA8u /* (by use) */
#define D_80353DA8          0x80353DA8u /* (by use) */
#define D_80357BB4          0x80357BB4u /* StateID_DieFumi__5dEn_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_803741B0          0x803741B0u /* mCollectionCoin__10dScStage_c (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429D14          0x80429D14u /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429D40          0x80429D40u /* m_instance__11dActorMng_c (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E00          0x80429E00u /* ms_Instance_p__14dBgParameter_c (by use) */
#define D_80429E80          0x80429E80u /* (by use) */
#define D_80429E82          0x80429E82u /* (by use) */
#define D_80429E98          0x80429E98u /* m_instance__5dCd_c (by use) */
#define D_80429F10          0x80429F10u /* m_instance__11dEnemyMng_c (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_80429FB0          0x80429FB0u /* (by use) */
#define D_8042A008          0x8042A008u /* m_instance__8dQuake_c (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A040          0x8042A040u /* m_instance__10dSaveMng_c (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A078          0x8042A078u /* m_instance__16dSwitchFlagMng_c (by use) */
#define D_8042A100          0x8042A100u /* m_instance__16dWaterEntryMng_c (by use) */
#define D_8042A1C8          0x8042A1C8u /* m_instance__10dScStage_c (by use) */
#define D_8042B6B0          0x8042B6B0u /* (by use) */
#define D_8042B6B8          0x8042B6B8u /* (by use) */
#define D_8042BB08          0x8042BB08u /* (by use) */
#define D_8042BB0C          0x8042BB0Cu /* (by use) */
#define D_8042BB18          0x8042BB18u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_8042C2D0          0x8042C2D0u /* (by use) */
#define D_8042C2D4          0x8042C2D4u /* (by use) */
#define D_8042C2D8          0x8042C2D8u /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_80A9C820          0x80A9C820u /* (by use) */
#define D_80A9C880          0x80A9C880u /* (by use) */
#define D_80A9F4F0          0x80A9F4F0u /* (by use) */
#define D_80AA1900          0x80AA1900u /* (by use) */
#define D_80AA1960          0x80AA1960u /* (by use) */
#define D_80AA21D0          0x80AA21D0u /* (by use) */
#define D_80AA2E60          0x80AA2E60u /* (by use) */
#define D_80AA2EB0          0x80AA2EB0u /* (by use) */
#define D_80AA2F60          0x80AA2F60u /* (by use) */
#define D_80AA6460          0x80AA6460u /* (by use) */
#define D_80AA64C0          0x80AA64C0u /* (by use) */
#define D_80AA68D0          0x80AA68D0u /* (by use) */
#define D_80AA69A0          0x80AA69A0u /* (by use) */
#define D_80AA6A60          0x80AA6A60u /* (by use) */
#define D_80AA6B00          0x80AA6B00u /* (by use) */
#define D_80AA7260          0x80AA7260u /* (by use) */
#define D_80AA7340          0x80AA7340u /* (by use) */
#define D_80AA7350          0x80AA7350u /* (by use) */
#define D_80AA95B0          0x80AA95B0u /* (by use) */
#define D_80AAB290          0x80AAB290u /* (by use) */
#define SBE_BSS_AE48        0x80B1AE48u /* (bss, by use) */
#define SBE_BSS_AE4C        0x80B1AE4Cu /* (bss, by use) */
#define SBE_BSS_AE50        0x80B1AE50u /* (bss, by use) */
#define SBE_BSS_AE54        0x80B1AE54u /* (bss, by use) */
#define SBE_BSS_AE58        0x80B1AE58u /* (bss, by use) */
#define SBE_BSS_AE5C        0x80B1AE5Cu /* (bss, by use) */
#define SBE_BSS_AE60        0x80B1AE60u /* (bss, by use) */
#define SBE_BSS_AE64        0x80B1AE64u /* (bss, by use) */
#define SBE_BSS_AE68        0x80B1AE68u /* (bss, by use) */
#define SBE_BSS_AE6C        0x80B1AE6Cu /* (bss, by use) */
#define SBE_BSS_AE70        0x80B1AE70u /* (bss, by use) */
#define SBE_BSS_AE74        0x80B1AE74u /* (bss, by use) */
#define SBE_BSS_AE78        0x80B1AE78u /* (bss, by use) */
#define SBE_BSS_AE7C        0x80B1AE7Cu /* (bss, by use) */
#define SBE_BSS_AE80        0x80B1AE80u /* (bss, by use) */
#define SBE_BSS_AE84        0x80B1AE84u /* (bss, by use) */
#define SBE_BSS_AE88        0x80B1AE88u /* (bss, by use) */
#define SBE_BSS_AE8C        0x80B1AE8Cu /* (bss, by use) */
#define SBE_BSS_AE90        0x80B1AE90u /* (bss, by use) */
#define SBE_BSS_AE94        0x80B1AE94u /* (bss, by use) */
#define SBE_BSS_AE98        0x80B1AE98u /* (bss, by use) */
#define SBE_BSS_AE9C        0x80B1AE9Cu /* (bss, by use) */
#define SBE_BSS_AEA0        0x80B1AEA0u /* (bss, by use) */
#define SBE_BSS_AEA4        0x80B1AEA4u /* (bss, by use) */
#define SBE_BSS_AEA8        0x80B1AEA8u /* (bss, by use) */
#define SBE_BSS_AEAC        0x80B1AEACu /* (bss, by use) */
#define SBE_BSS_AEB0        0x80B1AEB0u /* (bss, by use) */
#define SBE_BSS_AEB4        0x80B1AEB4u /* (bss, by use) */
#define SBE_BSS_AEB8        0x80B1AEB8u /* (bss, by use) */
#define SBE_BSS_AEBC        0x80B1AEBCu /* (bss, by use) */
#define SBE_BSS_AEC0        0x80B1AEC0u /* (bss, by use) */
#define SBE_BSS_AEC4        0x80B1AEC4u /* (bss, by use) */
#define SBE_BSS_AEC8        0x80B1AEC8u /* (bss, by use) */
#define SBE_BSS_AECC        0x80B1AECCu /* (bss, by use) */
#define SBE_BSS_AED0        0x80B1AED0u /* (bss, by use) */
#define SBE_BSS_AED4        0x80B1AED4u /* (bss, by use) */
#define SBE_BSS_AED8        0x80B1AED8u /* (bss, by use) */
#define SBE_BSS_AEE8        0x80B1AEE8u /* (bss, by use) */
#define SBE_BSS_AEF4        0x80B1AEF4u /* (bss, by use) */
#define SBE_BSS_AEF8        0x80B1AEF8u /* (bss, by use) */
#define SBE_BSS_AEFC        0x80B1AEFCu /* (bss, by use) */
#define SBE_BSS_AF00        0x80B1AF00u /* (bss, by use) */
#define SBE_BSS_AF04        0x80B1AF04u /* (bss, by use) */
#define SBE_BSS_AF08        0x80B1AF08u /* (bss, by use) */
#define SBE_BSS_AF0C        0x80B1AF0Cu /* (bss, by use) */
#define SBE_BSS_AF10        0x80B1AF10u /* (bss, by use) */
#define SBE_BSS_AF14        0x80B1AF14u /* (bss, by use) */
#define SBE_BSS_AF18        0x80B1AF18u /* (bss, by use) */
#define SBE_BSS_AF28        0x80B1AF28u /* (bss, by use) */
#define SBE_BSS_AF34        0x80B1AF34u /* (bss, by use) */
#define SBE_BSS_AF38        0x80B1AF38u /* (bss, by use) */
#define SBE_BSS_AF3C        0x80B1AF3Cu /* (bss, by use) */
#define SBE_BSS_AF40        0x80B1AF40u /* (bss, by use) */
#define SBE_BSS_AF44        0x80B1AF44u /* (bss, by use) */
#define SBE_BSS_AF48        0x80B1AF48u /* (bss, by use) */
#define SBE_BSS_AF4C        0x80B1AF4Cu /* (bss, by use) */
#define SBE_BSS_AF50        0x80B1AF50u /* (bss, by use) */
#define SBE_BSS_AF54        0x80B1AF54u /* (bss, by use) */
#define SBE_BSS_AF58        0x80B1AF58u /* (bss, by use) */
#define SBE_BSS_AF68        0x80B1AF68u /* (bss, by use) */
#define SBE_BSS_AF74        0x80B1AF74u /* (bss, by use) */
#define SBE_BSS_AF78        0x80B1AF78u /* (bss, by use) */
#define SBE_BSS_AF7C        0x80B1AF7Cu /* (bss, by use) */
#define SBE_BSS_AF80        0x80B1AF80u /* (bss, by use) */
#define SBE_BSS_AF84        0x80B1AF84u /* (bss, by use) */
#define SBE_BSS_AF88        0x80B1AF88u /* (bss, by use) */
#define SBE_BSS_AF8C        0x80B1AF8Cu /* (bss, by use) */
#define SBE_BSS_AF90        0x80B1AF90u /* (bss, by use) */
#define SBE_BSS_AF94        0x80B1AF94u /* (bss, by use) */
#define SBE_BSS_AF98        0x80B1AF98u /* (bss, by use) */
#define SBE_BSS_AFA8        0x80B1AFA8u /* (bss, by use) */
#define SBE_BSS_AFB4        0x80B1AFB4u /* (bss, by use) */
#define SBE_BSS_AFB8        0x80B1AFB8u /* (bss, by use) */
#define SBE_BSS_AFBC        0x80B1AFBCu /* (bss, by use) */
#define SBE_BSS_AFC0        0x80B1AFC0u /* (bss, by use) */
#define SBE_BSS_AFC4        0x80B1AFC4u /* (bss, by use) */
#define SBE_BSS_AFC8        0x80B1AFC8u /* (bss, by use) */
#define SBE_BSS_AFCC        0x80B1AFCCu /* (bss, by use) */
#define SBE_BSS_AFD0        0x80B1AFD0u /* (bss, by use) */
#define SBE_BSS_AFD4        0x80B1AFD4u /* (bss, by use) */
#define SBE_BSS_AFD8        0x80B1AFD8u /* (bss, by use) */
#define SBE_BSS_AFE8        0x80B1AFE8u /* (bss, by use) */
#define SBE_BSS_AFF4        0x80B1AFF4u /* (bss, by use) */
#define SBE_BSS_AFF8        0x80B1AFF8u /* (bss, by use) */
#define SBE_BSS_AFFC        0x80B1AFFCu /* (bss, by use) */
#define SBE_BSS_B000        0x80B1B000u /* (bss, by use) */
#define SBE_BSS_B004        0x80B1B004u /* (bss, by use) */
#define SBE_BSS_B008        0x80B1B008u /* (bss, by use) */
#define SBE_BSS_B00C        0x80B1B00Cu /* (bss, by use) */
#define SBE_BSS_B010        0x80B1B010u /* (bss, by use) */
#define SBE_BSS_B014        0x80B1B014u /* (bss, by use) */
#define SBE_BSS_B018        0x80B1B018u /* (bss, by use) */
#define SBE_BSS_B028        0x80B1B028u /* (bss, by use) */
#define SBE_BSS_B034        0x80B1B034u /* (bss, by use) */
#define SBE_BSS_B038        0x80B1B038u /* (bss, by use) */
#define SBE_BSS_B03C        0x80B1B03Cu /* (bss, by use) */
#define SBE_BSS_B040        0x80B1B040u /* (bss, by use) */
#define SBE_BSS_B044        0x80B1B044u /* (bss, by use) */
#define SBE_BSS_B048        0x80B1B048u /* (bss, by use) */
#define SBE_BSS_B04C        0x80B1B04Cu /* (bss, by use) */
#define SBE_BSS_B050        0x80B1B050u /* (bss, by use) */
#define SBE_BSS_B054        0x80B1B054u /* (bss, by use) */
#define SBE_BSS_B058        0x80B1B058u /* (bss, by use) */
#define SBE_BSS_B068        0x80B1B068u /* (bss, by use) */
#define SBE_BSS_B074        0x80B1B074u /* (bss, by use) */
#define SBE_BSS_B078        0x80B1B078u /* (bss, by use) */
#define SBE_BSS_B07C        0x80B1B07Cu /* (bss, by use) */
#define SBE_BSS_B080        0x80B1B080u /* (bss, by use) */
#define SBE_BSS_B084        0x80B1B084u /* (bss, by use) */
#define SBE_BSS_B088        0x80B1B088u /* (bss, by use) */
#define SBE_BSS_B08C        0x80B1B08Cu /* (bss, by use) */
#define SBE_BSS_B090        0x80B1B090u /* (bss, by use) */
#define SBE_BSS_B094        0x80B1B094u /* (bss, by use) */
#define SBE_BSS_B098        0x80B1B098u /* (bss, by use) */
#define SBE_BSS_B0A4        0x80B1B0A4u /* (bss, by use) */
#define SBE_BSS_B0B0        0x80B1B0B0u /* (bss, by use) */
#define SBE_BSS_B0B4        0x80B1B0B4u /* (bss, by use) */
#define SBE_BSS_B0B8        0x80B1B0B8u /* (bss, by use) */
#define SBE_BSS_B0BC        0x80B1B0BCu /* (bss, by use) */
#define SBE_BSS_B0C0        0x80B1B0C0u /* (bss, by use) */
#define SBE_BSS_B0C4        0x80B1B0C4u /* (bss, by use) */
#define SBE_BSS_B0C8        0x80B1B0C8u /* (bss, by use) */
#define SBE_BSS_B0CC        0x80B1B0CCu /* (bss, by use) */
#define SBE_BSS_B0D0        0x80B1B0D0u /* (bss, by use) */
#define SBE_BSS_B0D4        0x80B1B0D4u /* (bss, by use) */
#define SBE_BSS_B0D8        0x80B1B0D8u /* (bss, by use) */
#define SBE_BSS_B0DC        0x80B1B0DCu /* (bss, by use) */
#define SBE_BSS_B0DE        0x80B1B0DEu /* (bss, by use) */
#define SBE_BSS_B0E0        0x80B1B0E0u /* (bss, by use) */
#define SBE_DATA_7DC0       0x80B07DC0u /* (data, by use) */
#define SBE_DATA_7DF0       0x80B07DF0u /* (data, by use) */
#define SBE_DATA_7E00       0x80B07E00u /* "g3d/sanbo.brres" (data, by use) */
#define SBE_DATA_7E10       0x80B07E10u /* "sanbo" (data, by use) */
#define SBE_DATA_8194       0x80B08194u /* (data, by use) */
#define SBE_DATA_8198       0x80B08198u /* (data, by use) */
#define SBE_DATA_819C       0x80B0819Cu /* (data, by use) */
#define SBE_DATA_81A0       0x80B081A0u /* (data, by use) */
#define SBE_DATA_81A4       0x80B081A4u /* (data, by use) */
#define SBE_DATA_81A8       0x80B081A8u /* (data, by use) */
#define SBE_DATA_81AC       0x80B081ACu /* (data, by use) */
#define SBE_DATA_81B0       0x80B081B0u /* (data, by use) */
#define SBE_DATA_81B4       0x80B081B4u /* (data, by use) */
#define SBE_DATA_82C8       0x80B082C8u /* (data, by use) */
#define SBE_DATA_82FC       0x80B082FCu /* (data, by use) */
#define SBE_PROFILE         0x80B07D98u /* the profile EN_SANBO_EL (id 147, its build first) and the unit's data after it */
#define SBE_PTMF            0x80B08098u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define SBE_RO_4430         0x80AD4430u /* 0x1000F000 (rodata, by use) */
#define SBE_RO_4438         0x80AD4438u /* 0xEC001400 (rodata, by use) */
#define SBE_RO_4458         0x80AD4458u /* 0xFC000800 (rodata, by use) */
#define SBE_RO_4460         0x80AD4460u /* u32 0 (rodata, by use) */
#define SBE_RO_4484         0x80AD4484u /* 1f (rodata, by use) */
#define SBE_RO_4488         0x80AD4488u /* u32 0 (rodata, by use) */
#define SBE_RO_448C         0x80AD448Cu /* 0.6f (rodata, by use) */
#define SBE_RO_4490         0x80AD4490u /* 0.3f (rodata, by use) */
#define SBE_RO_4498         0x80AD4498u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define SBE_RO_44A0         0x80AD44A0u /* 0.7f (rodata, by use) */
#define SBE_RO_44A4         0x80AD44A4u /* 1.34f (rodata, by use) */
#define SBE_RO_44A8         0x80AD44A8u /* 0.00390625f (rodata, by use) */
#define SBE_RO_44AC         0x80AD44ACu /* 8f (rodata, by use) */
#define SBE_RO_44B0         0x80AD44B0u /* 6f (rodata, by use) */
#define SBE_RO_44B4         0x80AD44B4u /* 11.5f (rodata, by use) */
#define SBE_RO_44B8         0x80AD44B8u /* 1.2f (rodata, by use) */
#define SBE_RO_44BC         0x80AD44BCu /* 10.5f (rodata, by use) */
#define SBE_RO_44C0         0x80AD44C0u /* 1.4f (rodata, by use) */
#define SBE_RO_44C4         0x80AD44C4u /* 1.5f (rodata, by use) */
#define SBE_RO_44C8         0x80AD44C8u /* 0.333f (rodata, by use) */
#define SBE_RO_44CC         0x80AD44CCu /* 0.0235f (rodata, by use) */
#define SBE_RO_44D0         0x80AD44D0u /* 16f (rodata, by use) */
#define SBE_RO_44D4         0x80AD44D4u /* 1536f (rodata, by use) */
#define SBE_RO_44D8         0x80AD44D8u /* 0.5f (rodata, by use) */
#define SBE_RO_44DC         0x80AD44DCu /* 0x00C0FF40 (rodata, by use) */
#define SBE_RO_44E0         0x80AD44E0u /* 1f (rodata, by use) */
#define SBE_RO_44E8         0x80AD44E8u /* 0.5f (rodata, by use) */
#define SBE_RO_44F0         0x80AD44F0u /* 2.5f (rodata, by use) */
#define SBE_RO_44F4         0x80AD44F4u /* -4f (rodata, by use) */
#define SBE_RO_44F8         0x80AD44F8u /* -0.1875f (rodata, by use) */
#define SBE_RO_44FC         0x80AD44FCu /* 0.025f (rodata, by use) */
#define SBE_RO_4500         0x80AD4500u /* 0x00C0FF40 (rodata, by use) */
#define SBE_RO_4504         0x80AD4504u /* 0.25f (rodata, by use) */
#define SBE_RO_4508         0x80AD4508u /* -0.5f (rodata, by use) */
#define SBE_RO_450C         0x80AD450Cu /* 1.875f (rodata, by use) */
#define SBE_RO_4510         0x80AD4510u /* 0.3125f (rodata, by use) */
#define SBE_RO_4514         0x80AD4514u /* 2.625f (rodata, by use) */
#define SBE_RO_4518         0x80AD4518u /* -0.4375f (rodata, by use) */
#define SBE_RO_451C         0x80AD451Cu /* 2.25f (rodata, by use) */
#define SBE_RO_4520         0x80AD4520u /* 0.5625f (rodata, by use) */
#define SBE_RO_4524         0x80AD4524u /* 3f (rodata, by use) */
#define SBE_RO_4528         0x80AD4528u /* -0.625f (rodata, by use) */
#define SBE_RO_452C         0x80AD452Cu /* 3.375f (rodata, by use) */
#define SBE_RO_4530         0x80AD4530u /* 4.125f (rodata, by use) */
#define SBE_RO_4534         0x80AD4534u /* -0.25f (rodata, by use) */
#define SBE_RO_4538         0x80AD4538u /* 3.75f (rodata, by use) */
#define SBE_RO_453C         0x80AD453Cu /* 0.125f (rodata, by use) */
#define SBE_RO_4540         0x80AD4540u /* 4.5f (rodata, by use) */
#define SBE_RO_4544         0x80AD4544u /* 0.9f (rodata, by use) */
#define SBE_RO_4548         0x80AD4548u /* -1.6f (rodata, by use) */
#define SBE_RO_454C         0x80AD454Cu /* 1.9f (rodata, by use) */
#define SBE_RO_4550         0x80AD4550u /* 2.4f (rodata, by use) */
#define SBE_RO_4554         0x80AD4554u /* 2.9f (rodata, by use) */
#define SBE_RO_4558         0x80AD4558u /* 3.4f (rodata, by use) */
#define SBE_RO_455C         0x80AD455Cu /* 3.9f (rodata, by use) */
#define SBE_RO_4560         0x80AD4560u /* 4.4f (rodata, by use) */
#define SBE_RO_4564         0x80AD4564u /* 4.9f (rodata, by use) */
#define SBE_STR_CRITICALFALL 0x80B08264u /* "daEnSanboEl_c::StateID_CriticalFall" */
#define SBE_STR_DAMAGEFALL  0x80B08240u /* "daEnSanboEl_c::StateID_DamageFall" */
#define SBE_STR_DAMAGEJUMP  0x80B081F4u /* "daEnSanboEl_c::StateID_DamageJump" */
#define SBE_STR_DAMAGEJUMP_FIN 0x80B08218u /* "daEnSanboEl_c::StateID_DamageJump_Fin" */
#define SBE_STR_FREEZEFALL  0x80B08288u /* "daEnSanboEl_c::StateID_FreezeFall" */
#define SBE_STR_ICE         0x80B082ACu /* "daEnSanboEl_c::StateID_Ice" */
#define SBE_STR_MOVE        0x80B081B8u /* "daEnSanboEl_c::StateID_Move" */
#define SBE_STR_VACUME      0x80B081D4u /* "daEnSanboEl_c::StateID_Vacume" */
#define SBE_VTABLE          0x80B07E18u /* daEnSanboEl_c's vtable */
#define SBP_BSS_B0E8        0x80B1B0E8u /* (bss, by use) */
#define SBP_BSS_B0F8        0x80B1B0F8u /* (bss, by use) */
#define SBP_BSS_B104        0x80B1B104u /* (bss, by use) */
#define SBP_BSS_B108        0x80B1B108u /* (bss, by use) */
#define SBP_BSS_B10C        0x80B1B10Cu /* (bss, by use) */
#define SBP_BSS_B110        0x80B1B110u /* (bss, by use) */
#define SBP_BSS_B114        0x80B1B114u /* (bss, by use) */
#define SBP_BSS_B118        0x80B1B118u /* (bss, by use) */
#define SBP_BSS_B11C        0x80B1B11Cu /* (bss, by use) */
#define SBP_BSS_B120        0x80B1B120u /* (bss, by use) */
#define SBP_BSS_B124        0x80B1B124u /* (bss, by use) */
#define SBP_DATA_8358       0x80B08358u /* (data, by use) */
#define SBP_DATA_8360       0x80B08360u /* "g3d/sanbo.brres" (data, by use) */
#define SBP_DATA_8370       0x80B08370u /* "sanbo" (data, by use) */
#define SBP_DATA_863C       0x80B0863Cu /* (data, by use) */
#define SBP_PROFILE         0x80B08330u /* the profile EN_SANBO_PARTS (id 146, its build first) and the unit's data after it */
#define SBP_PTMF            0x80B085F8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define SBP_RO_4570         0x80AD4570u /* u32 0 (rodata, by use) */
#define SBP_RO_4594         0x80AD4594u /* 1f (rodata, by use) */
#define SBP_STR_WAIT        0x80B0861Cu /* "daEnSanboParts_c::StateID_Wait" */
#define SBP_VTABLE          0x80B08378u /* daEnSanboParts_c's vtable */
#define SB_BSS_ACC0         0x80B1ACC0u /* (bss, by use) */
#define SB_BSS_ACC4         0x80B1ACC4u /* (bss, by use) */
#define SB_BSS_ACC8         0x80B1ACC8u /* (bss, by use) */
#define SB_BSS_ACCC         0x80B1ACCCu /* (bss, by use) */
#define SB_BSS_ACD0         0x80B1ACD0u /* (bss, by use) */
#define SB_BSS_ACD4         0x80B1ACD4u /* (bss, by use) */
#define SB_BSS_ACD8         0x80B1ACD8u /* (bss, by use) */
#define SB_BSS_ACDC         0x80B1ACDCu /* (bss, by use) */
#define SB_BSS_ACE0         0x80B1ACE0u /* (bss, by use) */
#define SB_BSS_ACE4         0x80B1ACE4u /* (bss, by use) */
#define SB_BSS_ACE8         0x80B1ACE8u /* (bss, by use) */
#define SB_BSS_ACEC         0x80B1ACECu /* (bss, by use) */
#define SB_BSS_ACF0         0x80B1ACF0u /* (bss, by use) */
#define SB_BSS_ACF4         0x80B1ACF4u /* (bss, by use) */
#define SB_BSS_ACF8         0x80B1ACF8u /* (bss, by use) */
#define SB_BSS_ACFC         0x80B1ACFCu /* (bss, by use) */
#define SB_BSS_AD00         0x80B1AD00u /* (bss, by use) */
#define SB_BSS_AD04         0x80B1AD04u /* (bss, by use) */
#define SB_BSS_AD08         0x80B1AD08u /* (bss, by use) */
#define SB_BSS_AD18         0x80B1AD18u /* (bss, by use) */
#define SB_BSS_AD24         0x80B1AD24u /* (bss, by use) */
#define SB_BSS_AD28         0x80B1AD28u /* (bss, by use) */
#define SB_BSS_AD2C         0x80B1AD2Cu /* (bss, by use) */
#define SB_BSS_AD30         0x80B1AD30u /* (bss, by use) */
#define SB_BSS_AD34         0x80B1AD34u /* (bss, by use) */
#define SB_BSS_AD38         0x80B1AD38u /* (bss, by use) */
#define SB_BSS_AD3C         0x80B1AD3Cu /* (bss, by use) */
#define SB_BSS_AD40         0x80B1AD40u /* (bss, by use) */
#define SB_BSS_AD44         0x80B1AD44u /* (bss, by use) */
#define SB_BSS_AD48         0x80B1AD48u /* (bss, by use) */
#define SB_BSS_AD58         0x80B1AD58u /* (bss, by use) */
#define SB_BSS_AD64         0x80B1AD64u /* (bss, by use) */
#define SB_BSS_AD68         0x80B1AD68u /* (bss, by use) */
#define SB_BSS_AD6C         0x80B1AD6Cu /* (bss, by use) */
#define SB_BSS_AD70         0x80B1AD70u /* (bss, by use) */
#define SB_BSS_AD74         0x80B1AD74u /* (bss, by use) */
#define SB_BSS_AD78         0x80B1AD78u /* (bss, by use) */
#define SB_BSS_AD7C         0x80B1AD7Cu /* (bss, by use) */
#define SB_BSS_AD80         0x80B1AD80u /* (bss, by use) */
#define SB_BSS_AD84         0x80B1AD84u /* (bss, by use) */
#define SB_BSS_AD88         0x80B1AD88u /* (bss, by use) */
#define SB_BSS_AD98         0x80B1AD98u /* (bss, by use) */
#define SB_BSS_ADA4         0x80B1ADA4u /* (bss, by use) */
#define SB_BSS_ADA8         0x80B1ADA8u /* (bss, by use) */
#define SB_BSS_ADAC         0x80B1ADACu /* (bss, by use) */
#define SB_BSS_ADB0         0x80B1ADB0u /* (bss, by use) */
#define SB_BSS_ADB4         0x80B1ADB4u /* (bss, by use) */
#define SB_BSS_ADB8         0x80B1ADB8u /* (bss, by use) */
#define SB_BSS_ADBC         0x80B1ADBCu /* (bss, by use) */
#define SB_BSS_ADC0         0x80B1ADC0u /* (bss, by use) */
#define SB_BSS_ADC4         0x80B1ADC4u /* (bss, by use) */
#define SB_BSS_ADC8         0x80B1ADC8u /* (bss, by use) */
#define SB_BSS_ADD8         0x80B1ADD8u /* (bss, by use) */
#define SB_BSS_ADE4         0x80B1ADE4u /* (bss, by use) */
#define SB_BSS_ADE8         0x80B1ADE8u /* (bss, by use) */
#define SB_BSS_ADEC         0x80B1ADECu /* (bss, by use) */
#define SB_BSS_ADF0         0x80B1ADF0u /* (bss, by use) */
#define SB_BSS_ADF4         0x80B1ADF4u /* (bss, by use) */
#define SB_BSS_ADF8         0x80B1ADF8u /* (bss, by use) */
#define SB_BSS_ADFC         0x80B1ADFCu /* (bss, by use) */
#define SB_BSS_AE00         0x80B1AE00u /* (bss, by use) */
#define SB_BSS_AE04         0x80B1AE04u /* (bss, by use) */
#define SB_BSS_AE08         0x80B1AE08u /* (bss, by use) */
#define SB_BSS_AE18         0x80B1AE18u /* (bss, by use) */
#define SB_BSS_AE24         0x80B1AE24u /* (bss, by use) */
#define SB_BSS_AE28         0x80B1AE28u /* (bss, by use) */
#define SB_BSS_AE2C         0x80B1AE2Cu /* (bss, by use) */
#define SB_BSS_AE30         0x80B1AE30u /* (bss, by use) */
#define SB_BSS_AE34         0x80B1AE34u /* (bss, by use) */
#define SB_BSS_AE38         0x80B1AE38u /* (bss, by use) */
#define SB_BSS_AE3C         0x80B1AE3Cu /* (bss, by use) */
#define SB_BSS_AE40         0x80B1AE40u /* (bss, by use) */
#define SB_BSS_AE44         0x80B1AE44u /* (bss, by use) */
#define SB_BSS_AEE8         0x80B1AEE8u /* (bss, by use) */
#define SB_BSS_AFA8         0x80B1AFA8u /* (bss, by use) */
#define SB_DATA_796C        0x80B0796Cu /* "Wm_en_sanbospillsand" (data, by use) */
#define SB_DATA_7984        0x80B07984u /* "Wm_en_sanbosmoke" (data, by use) */
#define SB_DATA_7D64        0x80B07D64u /* (data, by use) */
#define SB_PROFILE          0x80B07960u /* the profile EN_SANBO (id 145, its build first) and the unit's data after it */
#define SB_PTMF             0x80B07C18u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define SB_RO_42A0          0x80AD42A0u /* 3f (rodata, by use) */
#define SB_RO_42B0          0x80AD42B0u /* u32 4160 (rodata, by use) */
#define SB_RO_42C0          0x80AD42C0u /* u32 0 (rodata, by use) */
#define SB_RO_4314          0x80AD4314u /* 16f (rodata, by use) */
#define SB_RO_4318          0x80AD4318u /* 0.5f (rodata, by use) */
#define SB_RO_431C          0x80AD431Cu /* u32 0 (rodata, by use) */
#define SB_RO_4320          0x80AD4320u /* 1f (rodata, by use) */
#define SB_RO_4324          0x80AD4324u /* -0.1875f (rodata, by use) */
#define SB_RO_4328          0x80AD4328u /* -4f (rodata, by use) */
#define SB_RO_432C          0x80AD432Cu /* 128f (rodata, by use) */
#define SB_RO_4330          0x80AD4330u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define SB_RO_4338          0x80AD4338u /* 5500f (rodata, by use) */
#define SB_RO_433C          0x80AD433Cu /* 1.25f (rodata, by use) */
#define SB_RO_4340          0x80AD4340u /* -1.25f (rodata, by use) */
#define SB_RO_4344          0x80AD4344u /* 4.5f (rodata, by use) */
#define SB_RO_4348          0x80AD4348u /* 0.33f (rodata, by use) */
#define SB_RO_434C          0x80AD434Cu /* 0.25f (rodata, by use) */
#define SB_RO_4350          0x80AD4350u /* u32 0 (rodata, by use) */
#define SB_RO_4354          0x80AD4354u /* u32 0 (rodata, by use) */
#define SB_RO_4358          0x80AD4358u /* u32 0 (rodata, by use) */
#define SB_RO_435C          0x80AD435Cu /* u32 0 (rodata, by use) */
#define SB_RO_4360          0x80AD4360u /* 0x80B1ADD8 (rodata, by use) */
#define SB_RO_4368          0x80AD4368u /* 0xFFFFFFFF (rodata, by use) */
#define SB_RO_436C          0x80AD436Cu /* 0x00320000 (rodata, by use) */
#define SB_RO_4370          0x80AD4370u /* 8f (rodata, by use) */
#define SB_RO_4378          0x80AD4378u /* u32 0 (rodata, by use) */
#define SB_RO_43B8          0x80AD43B8u /* u32 0 (rodata, by use) */
#define SB_RO_43E0          0x80AD43E0u /* 4096f (rodata, by use) */
#define SB_RO_43E4          0x80AD43E4u /* 12f (rodata, by use) */
#define SB_RO_43E8          0x80AD43E8u /* 24f (rodata, by use) */
#define SB_RO_43EC          0x80AD43ECu /* 1.5f (rodata, by use) */
#define SB_RO_43F0          0x80AD43F0u /* -0.5f (rodata, by use) */
#define SB_RO_43F4          0x80AD43F4u /* 1.875f (rodata, by use) */
#define SB_RO_43F8          0x80AD43F8u /* 1.125f (rodata, by use) */
#define SB_RO_43FC          0x80AD43FCu /* 2.625f (rodata, by use) */
#define SB_RO_4400          0x80AD4400u /* -0.75f (rodata, by use) */
#define SB_RO_4404          0x80AD4404u /* 2.25f (rodata, by use) */
#define SB_RO_4408          0x80AD4408u /* 3f (rodata, by use) */
#define SB_RO_440C          0x80AD440Cu /* -1.125f (rodata, by use) */
#define SB_RO_4410          0x80AD4410u /* 3.375f (rodata, by use) */
#define SB_RO_4414          0x80AD4414u /* 4.125f (rodata, by use) */
#define SB_RO_4418          0x80AD4418u /* -0.25f (rodata, by use) */
#define SB_RO_441C          0x80AD441Cu /* 3.75f (rodata, by use) */
#define SB_RO_4420          0x80AD4420u /* 0.125f (rodata, by use) */
#define SB_STR_CRITICALDIE  0x80B07D20u /* "daEnSanbo_c::StateID_CriticalDie" */
#define SB_STR_DAMAGE       0x80B07CE8u /* "daEnSanbo_c::StateID_Damage" */
#define SB_STR_FREEZEDIE    0x80B07D44u /* "daEnSanbo_c::StateID_FreezeDie" */
#define SB_STR_MOVE         0x80B07CCCu /* "daEnSanbo_c::StateID_Move" */
#define SB_STR_VACUME       0x80B07D04u /* "daEnSanbo_c::StateID_Vacume" */
#define SB_VTABLE           0x80B07998u /* daEnSanbo_c's vtable */
#define SC_BSS_B5D8         0x80B1B5D8u /* (bss, by use) */
#define SC_BSS_B5E8         0x80B1B5E8u /* (bss, by use) */
#define SC_BSS_B5F4         0x80B1B5F4u /* (bss, by use) */
#define SC_BSS_B5F8         0x80B1B5F8u /* (bss, by use) */
#define SC_BSS_B5FC         0x80B1B5FCu /* (bss, by use) */
#define SC_BSS_B600         0x80B1B600u /* (bss, by use) */
#define SC_BSS_B604         0x80B1B604u /* (bss, by use) */
#define SC_BSS_B608         0x80B1B608u /* (bss, by use) */
#define SC_BSS_B60C         0x80B1B60Cu /* (bss, by use) */
#define SC_BSS_B610         0x80B1B610u /* (bss, by use) */
#define SC_BSS_B614         0x80B1B614u /* (bss, by use) */
#define SC_BSS_B618         0x80B1B618u /* (bss, by use) */
#define SC_BSS_B628         0x80B1B628u /* (bss, by use) */
#define SC_BSS_B634         0x80B1B634u /* (bss, by use) */
#define SC_BSS_B638         0x80B1B638u /* (bss, by use) */
#define SC_BSS_B63C         0x80B1B63Cu /* (bss, by use) */
#define SC_BSS_B640         0x80B1B640u /* (bss, by use) */
#define SC_BSS_B644         0x80B1B644u /* (bss, by use) */
#define SC_BSS_B648         0x80B1B648u /* (bss, by use) */
#define SC_BSS_B64C         0x80B1B64Cu /* (bss, by use) */
#define SC_BSS_B650         0x80B1B650u /* (bss, by use) */
#define SC_BSS_B654         0x80B1B654u /* (bss, by use) */
#define SC_BSS_B658         0x80B1B658u /* (bss, by use) */
#define SC_BSS_B668         0x80B1B668u /* (bss, by use) */
#define SC_BSS_B674         0x80B1B674u /* (bss, by use) */
#define SC_BSS_B678         0x80B1B678u /* (bss, by use) */
#define SC_BSS_B67C         0x80B1B67Cu /* (bss, by use) */
#define SC_BSS_B680         0x80B1B680u /* (bss, by use) */
#define SC_BSS_B684         0x80B1B684u /* (bss, by use) */
#define SC_BSS_B688         0x80B1B688u /* (bss, by use) */
#define SC_BSS_B68C         0x80B1B68Cu /* (bss, by use) */
#define SC_BSS_B690         0x80B1B690u /* (bss, by use) */
#define SC_BSS_B694         0x80B1B694u /* (bss, by use) */
#define SC_BSS_B698         0x80B1B698u /* (bss, by use) */
#define SC_BSS_B6A8         0x80B1B6A8u /* (bss, by use) */
#define SC_BSS_B6B4         0x80B1B6B4u /* (bss, by use) */
#define SC_BSS_B6B8         0x80B1B6B8u /* (bss, by use) */
#define SC_BSS_B6BC         0x80B1B6BCu /* (bss, by use) */
#define SC_BSS_B6C0         0x80B1B6C0u /* (bss, by use) */
#define SC_BSS_B6C4         0x80B1B6C4u /* (bss, by use) */
#define SC_BSS_B6C8         0x80B1B6C8u /* (bss, by use) */
#define SC_BSS_B6CC         0x80B1B6CCu /* (bss, by use) */
#define SC_BSS_B6D0         0x80B1B6D0u /* (bss, by use) */
#define SC_BSS_B6D4         0x80B1B6D4u /* (bss, by use) */
#define SC_DATA_9670        0x80B09670u /* (data, by use) */
#define SC_DATA_9678        0x80B09678u /* "g3d/star_coin.brres" (data, by use) */
#define SC_DATA_968C        0x80B0968Cu /* "star_coin" (data, by use) */
#define SC_DATA_9698        0x80B09698u /* "Wm_ob_starcoinget" (data, by use) */
#define SC_DATA_9A50        0x80B09A50u /* (data, by use) */
#define SC_PROFILE          0x80B09630u /* the profile EN_STAR_COIN (id 61, its build first) and the unit's data after it */
#define SC_PTMF             0x80B09930u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define SC_RO_47A0          0x80AD47A0u /* 0xFFFFFFFF (rodata, by use) */
#define SC_RO_47B8          0x80AD47B8u /* u32 0 (rodata, by use) */
#define SC_RO_47C4          0x80AD47C4u /* u32 0 (rodata, by use) */
#define SC_RO_47E8          0x80AD47E8u /* u32 0 (rodata, by use) */
#define SC_RO_4810          0x80AD4810u /* 1f (rodata, by use) */
#define SC_RO_4830          0x80AD4830u /* u32 0 (rodata, by use) */
#define SC_RO_4834          0x80AD4834u /* u32 0 (rodata, by use) */
#define SC_RO_4838          0x80AD4838u /* 1100f (rodata, by use) */
#define SC_RO_483C          0x80AD483Cu /* 256f (rodata, by use) */
#define SC_RO_4840          0x80AD4840u /* 3f (rodata, by use) */
#define SC_RO_4844          0x80AD4844u /* 16f (rodata, by use) */
#define SC_RO_4848          0x80AD4848u /* 8f (rodata, by use) */
#define SC_RO_484C          0x80AD484Cu /* -3000f (rodata, by use) */
#define SC_RO_4850          0x80AD4850u /* -32f (rodata, by use) */
#define SC_RO_4854          0x80AD4854u /* 500f (rodata, by use) */
#define SC_RO_4858          0x80AD4858u /* 1f (rodata, by use) */
#define SC_RO_485C          0x80AD485Cu /* u32 0 (rodata, by use) */
#define SC_RO_4860          0x80AD4860u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define SC_RO_4868          0x80AD4868u /* u32 1 (rodata, by use) */
#define SC_RO_4874          0x80AD4874u /* 2f (rodata, by use) */
#define SC_RO_4878          0x80AD4878u /* 4f (rodata, by use) */
#define SC_RO_487C          0x80AD487Cu /* 0.00390625f (rodata, by use) */
#define SC_RO_4880          0x80AD4880u /* 3.5f (rodata, by use) */
#define SC_RO_4884          0x80AD4884u /* -0.1875f (rodata, by use) */
#define SC_RO_4888          0x80AD4888u /* -6f (rodata, by use) */
#define SC_RO_488C          0x80AD488Cu /* -3f (rodata, by use) */
#define SC_RO_4890          0x80AD4890u /* 1.71875f (rodata, by use) */
#define SC_RO_4898          0x80AD4898u /* 0.5f (rodata, by use) */
#define SC_RO_489C          0x80AD489Cu /* 128f (rodata, by use) */
#define SC_RO_48A0          0x80AD48A0u /* 0.8f (rodata, by use) */
#define SC_RO_48A4          0x80AD48A4u /* -8f (rodata, by use) */
#define SC_RO_48A8          0x80AD48A8u /* u32 0 (rodata, by use) */
#define SC_RO_D4A0          0x80ACD4A0u /* 16f (rodata, by use) */
#define SC_STR_DEMODOWN     0x80B09A08u /* "daEnStarCoin_c::StateID_DemoDown" */
#define SC_STR_GETWAIT      0x80B099E8u /* "daEnStarCoin_c::StateID_GetWait" */
#define SC_STR_SEARCHID     0x80B099C0u /* "daEnStarCoin_c::StateID_SearchID" */
#define SC_STR_WAITDOWN     0x80B09A2Cu /* "daEnStarCoin_c::StateID_WaitDown" */
#define SC_VTABLE           0x80B096B0u /* daEnStarCoin_c's vtable */
#define SNK_BSS_B390        0x80B1B390u /* (bss, by use) */
#define SNK_BSS_B398        0x80B1B398u /* (bss, by use) */
#define SNK_BSS_B39C        0x80B1B39Cu /* (bss, by use) */
#define SNK_BSS_B3A0        0x80B1B3A0u /* (bss, by use) */
#define SNK_BSS_B3A4        0x80B1B3A4u /* (bss, by use) */
#define SNK_BSS_B3A8        0x80B1B3A8u /* (bss, by use) */
#define SNK_BSS_B3AC        0x80B1B3ACu /* (bss, by use) */
#define SNK_BSS_B3B0        0x80B1B3B0u /* (bss, by use) */
#define SNK_BSS_B3B4        0x80B1B3B4u /* (bss, by use) */
#define SNK_BSS_B3B8        0x80B1B3B8u /* (bss, by use) */
#define SNK_BSS_B3BC        0x80B1B3BCu /* (bss, by use) */
#define SNK_BSS_B3C0        0x80B1B3C0u /* (bss, by use) */
#define SNK_BSS_B3C4        0x80B1B3C4u /* (bss, by use) */
#define SNK_BSS_B3C8        0x80B1B3C8u /* (bss, by use) */
#define SNK_BSS_B3CC        0x80B1B3CCu /* (bss, by use) */
#define SNK_BSS_B3D0        0x80B1B3D0u /* (bss, by use) */
#define SNK_BSS_B3D4        0x80B1B3D4u /* (bss, by use) */
#define SNK_BSS_B3D8        0x80B1B3D8u /* (bss, by use) */
#define SNK_BSS_B3DC        0x80B1B3DCu /* (bss, by use) */
#define SNK_BSS_B3E0        0x80B1B3E0u /* (bss, by use) */
#define SNK_BSS_B3E4        0x80B1B3E4u /* (bss, by use) */
#define SNK_BSS_B3E8        0x80B1B3E8u /* (bss, by use) */
#define SNK_BSS_B3EC        0x80B1B3ECu /* (bss, by use) */
#define SNK_BSS_B3F8        0x80B1B3F8u /* (bss, by use) */
#define SNK_BSS_B404        0x80B1B404u /* (bss, by use) */
#define SNK_BSS_B408        0x80B1B408u /* (bss, by use) */
#define SNK_BSS_B40C        0x80B1B40Cu /* (bss, by use) */
#define SNK_BSS_B410        0x80B1B410u /* (bss, by use) */
#define SNK_BSS_B414        0x80B1B414u /* (bss, by use) */
#define SNK_BSS_B418        0x80B1B418u /* (bss, by use) */
#define SNK_BSS_B41C        0x80B1B41Cu /* (bss, by use) */
#define SNK_BSS_B420        0x80B1B420u /* (bss, by use) */
#define SNK_BSS_B424        0x80B1B424u /* (bss, by use) */
#define SNK_BSS_B428        0x80B1B428u /* (bss, by use) */
#define SNK_BSS_B438        0x80B1B438u /* (bss, by use) */
#define SNK_BSS_B444        0x80B1B444u /* (bss, by use) */
#define SNK_BSS_B448        0x80B1B448u /* (bss, by use) */
#define SNK_BSS_B44C        0x80B1B44Cu /* (bss, by use) */
#define SNK_BSS_B450        0x80B1B450u /* (bss, by use) */
#define SNK_BSS_B454        0x80B1B454u /* (bss, by use) */
#define SNK_BSS_B458        0x80B1B458u /* (bss, by use) */
#define SNK_BSS_B45C        0x80B1B45Cu /* (bss, by use) */
#define SNK_BSS_B460        0x80B1B460u /* (bss, by use) */
#define SNK_BSS_B464        0x80B1B464u /* (bss, by use) */
#define SNK_BSS_B468        0x80B1B468u /* (bss, by use) */
#define SNK_BSS_B478        0x80B1B478u /* (bss, by use) */
#define SNK_BSS_B484        0x80B1B484u /* (bss, by use) */
#define SNK_BSS_B488        0x80B1B488u /* (bss, by use) */
#define SNK_BSS_B48C        0x80B1B48Cu /* (bss, by use) */
#define SNK_BSS_B490        0x80B1B490u /* (bss, by use) */
#define SNK_BSS_B494        0x80B1B494u /* (bss, by use) */
#define SNK_BSS_B498        0x80B1B498u /* (bss, by use) */
#define SNK_BSS_B49C        0x80B1B49Cu /* (bss, by use) */
#define SNK_BSS_B4A0        0x80B1B4A0u /* (bss, by use) */
#define SNK_BSS_B4A4        0x80B1B4A4u /* (bss, by use) */
#define SNK_BSS_B4A8        0x80B1B4A8u /* (bss, by use) */
#define SNK_BSS_B4B8        0x80B1B4B8u /* (bss, by use) */
#define SNK_BSS_B4C4        0x80B1B4C4u /* (bss, by use) */
#define SNK_BSS_B4C8        0x80B1B4C8u /* (bss, by use) */
#define SNK_BSS_B4CC        0x80B1B4CCu /* (bss, by use) */
#define SNK_BSS_B4D0        0x80B1B4D0u /* (bss, by use) */
#define SNK_BSS_B4D4        0x80B1B4D4u /* (bss, by use) */
#define SNK_BSS_B4D8        0x80B1B4D8u /* (bss, by use) */
#define SNK_BSS_B4DC        0x80B1B4DCu /* (bss, by use) */
#define SNK_BSS_B4E0        0x80B1B4E0u /* (bss, by use) */
#define SNK_BSS_B4E4        0x80B1B4E4u /* (bss, by use) */
#define SNK_BSS_B4E8        0x80B1B4E8u /* (bss, by use) */
#define SNK_BSS_B4F8        0x80B1B4F8u /* (bss, by use) */
#define SNK_BSS_B504        0x80B1B504u /* (bss, by use) */
#define SNK_BSS_B508        0x80B1B508u /* (bss, by use) */
#define SNK_BSS_B50C        0x80B1B50Cu /* (bss, by use) */
#define SNK_BSS_B510        0x80B1B510u /* (bss, by use) */
#define SNK_BSS_B514        0x80B1B514u /* (bss, by use) */
#define SNK_BSS_B518        0x80B1B518u /* (bss, by use) */
#define SNK_BSS_B51C        0x80B1B51Cu /* (bss, by use) */
#define SNK_BSS_B520        0x80B1B520u /* (bss, by use) */
#define SNK_BSS_B524        0x80B1B524u /* (bss, by use) */
#define SNK_BSS_B528        0x80B1B528u /* (bss, by use) */
#define SNK_BSS_B538        0x80B1B538u /* (bss, by use) */
#define SNK_BSS_B544        0x80B1B544u /* (bss, by use) */
#define SNK_BSS_B548        0x80B1B548u /* (bss, by use) */
#define SNK_BSS_B54C        0x80B1B54Cu /* (bss, by use) */
#define SNK_BSS_B550        0x80B1B550u /* (bss, by use) */
#define SNK_BSS_B554        0x80B1B554u /* (bss, by use) */
#define SNK_BSS_B558        0x80B1B558u /* (bss, by use) */
#define SNK_BSS_B55C        0x80B1B55Cu /* (bss, by use) */
#define SNK_BSS_B560        0x80B1B560u /* (bss, by use) */
#define SNK_BSS_B564        0x80B1B564u /* (bss, by use) */
#define SNK_BSS_B568        0x80B1B568u /* (bss, by use) */
#define SNK_BSS_B578        0x80B1B578u /* (bss, by use) */
#define SNK_BSS_B584        0x80B1B584u /* (bss, by use) */
#define SNK_BSS_B588        0x80B1B588u /* (bss, by use) */
#define SNK_BSS_B58C        0x80B1B58Cu /* (bss, by use) */
#define SNK_BSS_B590        0x80B1B590u /* (bss, by use) */
#define SNK_BSS_B594        0x80B1B594u /* (bss, by use) */
#define SNK_BSS_B598        0x80B1B598u /* (bss, by use) */
#define SNK_BSS_B59C        0x80B1B59Cu /* (bss, by use) */
#define SNK_BSS_B5A0        0x80B1B5A0u /* (bss, by use) */
#define SNK_BSS_B5A4        0x80B1B5A4u /* (bss, by use) */
#define SNK_BSS_B5A8        0x80B1B5A8u /* (bss, by use) */
#define SNK_BSS_B5B0        0x80B1B5B0u /* (bss, by use) */
#define SNK_BSS_B5B4        0x80B1B5B4u /* (bss, by use) */
#define SNK_BSS_B5B8        0x80B1B5B8u /* (bss, by use) */
#define SNK_BSS_B5BC        0x80B1B5BCu /* (bss, by use) */
#define SNK_BSS_B5C0        0x80B1B5C0u /* (bss, by use) */
#define SNK_BSS_B5C4        0x80B1B5C4u /* (bss, by use) */
#define SNK_BSS_B5C8        0x80B1B5C8u /* (bss, by use) */
#define SNK_BSS_B5CC        0x80B1B5CCu /* (bss, by use) */
#define SNK_BSS_B5D0        0x80B1B5D0u /* (bss, by use) */
#define SNK_BSS_B5D4        0x80B1B5D4u /* (bss, by use) */
#define SNK_DATA_912C       0x80B0912Cu /* "g3d/block_snake_ice.brres" (data, by use) */
#define SNK_DATA_9148       0x80B09148u /* "block_snake_ice" (data, by use) */
#define SNK_DATA_9158       0x80B09158u /* "ridden" (data, by use) */
#define SNK_DATA_9160       0x80B09160u /* (data, by use) */
#define SNK_DATA_9170       0x80B09170u /* "create" (data, by use) */
#define SNK_DATA_93F8       0x80B093F8u /* (data, by use) */
#define SNK_DATA_9404       0x80B09404u /* (data, by use) */
#define SNK_DATA_95FC       0x80B095FCu /* (data, by use) */
#define SNK_PROFILE         0x80B09120u /* the profile EN_SNAKEBLOCK (id 500, its build first) and the unit's data after it */
#define SNK_PTMF            0x80B09410u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define SNK_RO_4730         0x80AD4730u /* -0.1875f (rodata, by use) */
#define SNK_RO_4738         0x80AD4738u /* u32 0 (rodata, by use) */
#define SNK_RO_473C         0x80AD473Cu /* 1f (rodata, by use) */
#define SNK_RO_4740         0x80AD4740u /* 8f (rodata, by use) */
#define SNK_RO_4744         0x80AD4744u /* -0.1875f (rodata, by use) */
#define SNK_RO_4748         0x80AD4748u /* -4f (rodata, by use) */
#define SNK_RO_474C         0x80AD474Cu /* 2f (rodata, by use) */
#define SNK_RO_4750         0x80AD4750u /* -2f (rodata, by use) */
#define SNK_RO_4754         0x80AD4754u /* 16f (rodata, by use) */
#define SNK_RO_4764         0x80AD4764u /* 0.5f (rodata, by use) */
#define SNK_RO_4770         0x80AD4770u /* 1f (rodata, by use) */
#define SNK_RO_4778         0x80AD4778u /* 1516f (rodata, by use) */
#define SNK_RO_477C         0x80AD477Cu /* 1500f (rodata, by use) */
#define SNK_RO_4780         0x80AD4780u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define SNK_RO_4788         0x80AD4788u /* 512f (rodata, by use) */
#define SNK_RO_478C         0x80AD478Cu /* 25f (rodata, by use) */
#define SNK_RO_4790         0x80AD4790u /* 3f (rodata, by use) */
#define SNK_RO_4794         0x80AD4794u /* -1f (rodata, by use) */
#define SNK_STR_COLLAPSE1   0x80B09570u /* "daEnSnakeBlock_c::StateID_Collapse1" */
#define SNK_STR_COLLAPSE2   0x80B09594u /* "daEnSnakeBlock_c::StateID_Collapse2" */
#define SNK_STR_COLLAPSE3   0x80B095B8u /* "daEnSnakeBlock_c::StateID_Collapse3" */
#define SNK_STR_MOVE        0x80B0952Cu /* "daEnSnakeBlock_c::StateID_Move" */
#define SNK_STR_SHAKE       0x80B09550u /* "daEnSnakeBlock_c::StateID_Shake" */
#define SNK_STR_STOP        0x80B095DCu /* "daEnSnakeBlock_c::StateID_Stop" */
#define SNK_STR_WAIT        0x80B0950Cu /* "daEnSnakeBlock_c::StateID_Wait" */
#define SNK_VTABLE          0x80B09178u /* daEnSnakeBlock_c's vtable */
#define SP2_BSS_B128        0x80B1B128u /* (bss, by use) */
#define SP2_BSS_B12C        0x80B1B12Cu /* (bss, by use) */
#define SP2_BSS_B130        0x80B1B130u /* (bss, by use) */
#define SP2_BSS_B134        0x80B1B134u /* (bss, by use) */
#define SP2_BSS_B138        0x80B1B138u /* (bss, by use) */
#define SP2_BSS_B13C        0x80B1B13Cu /* (bss, by use) */
#define SP2_BSS_B140        0x80B1B140u /* (bss, by use) */
#define SP2_BSS_B144        0x80B1B144u /* (bss, by use) */
#define SP2_BSS_B148        0x80B1B148u /* (bss, by use) */
#define SP2_BSS_B14C        0x80B1B14Cu /* (bss, by use) */
#define SP2_BSS_B150        0x80B1B150u /* (bss, by use) */
#define SP2_BSS_B160        0x80B1B160u /* (bss, by use) */
#define SP2_BSS_B16C        0x80B1B16Cu /* (bss, by use) */
#define SP2_BSS_B170        0x80B1B170u /* (bss, by use) */
#define SP2_BSS_B174        0x80B1B174u /* (bss, by use) */
#define SP2_BSS_B178        0x80B1B178u /* (bss, by use) */
#define SP2_BSS_B17C        0x80B1B17Cu /* (bss, by use) */
#define SP2_BSS_B180        0x80B1B180u /* (bss, by use) */
#define SP2_BSS_B184        0x80B1B184u /* (bss, by use) */
#define SP2_BSS_B188        0x80B1B188u /* (bss, by use) */
#define SP2_BSS_B18C        0x80B1B18Cu /* (bss, by use) */
#define SP2_BSS_B190        0x80B1B190u /* (bss, by use) */
#define SP2_BSS_B1A0        0x80B1B1A0u /* (bss, by use) */
#define SP2_BSS_B1AC        0x80B1B1ACu /* (bss, by use) */
#define SP2_BSS_B1B0        0x80B1B1B0u /* (bss, by use) */
#define SP2_BSS_B1B4        0x80B1B1B4u /* (bss, by use) */
#define SP2_BSS_B1B8        0x80B1B1B8u /* (bss, by use) */
#define SP2_BSS_B1BC        0x80B1B1BCu /* (bss, by use) */
#define SP2_BSS_B1C0        0x80B1B1C0u /* (bss, by use) */
#define SP2_BSS_B1C4        0x80B1B1C4u /* (bss, by use) */
#define SP2_BSS_B1C8        0x80B1B1C8u /* (bss, by use) */
#define SP2_BSS_B1CC        0x80B1B1CCu /* (bss, by use) */
#define SP2_BSS_B1D0        0x80B1B1D0u /* (bss, by use) */
#define SP2_BSS_B1E0        0x80B1B1E0u /* (bss, by use) */
#define SP2_BSS_B1EC        0x80B1B1ECu /* (bss, by use) */
#define SP2_BSS_B1F0        0x80B1B1F0u /* (bss, by use) */
#define SP2_BSS_B1F4        0x80B1B1F4u /* (bss, by use) */
#define SP2_BSS_B1F8        0x80B1B1F8u /* (bss, by use) */
#define SP2_BSS_B1FC        0x80B1B1FCu /* (bss, by use) */
#define SP2_BSS_B200        0x80B1B200u /* (bss, by use) */
#define SP2_BSS_B204        0x80B1B204u /* (bss, by use) */
#define SP2_BSS_B208        0x80B1B208u /* (bss, by use) */
#define SP2_BSS_B20C        0x80B1B20Cu /* (bss, by use) */
#define SP2_BSS_B210        0x80B1B210u /* (bss, by use) */
#define SP2_BSS_B220        0x80B1B220u /* (bss, by use) */
#define SP2_BSS_B22C        0x80B1B22Cu /* (bss, by use) */
#define SP2_BSS_B230        0x80B1B230u /* (bss, by use) */
#define SP2_BSS_B234        0x80B1B234u /* (bss, by use) */
#define SP2_BSS_B238        0x80B1B238u /* (bss, by use) */
#define SP2_BSS_B23C        0x80B1B23Cu /* (bss, by use) */
#define SP2_BSS_B240        0x80B1B240u /* (bss, by use) */
#define SP2_BSS_B244        0x80B1B244u /* (bss, by use) */
#define SP2_BSS_B248        0x80B1B248u /* (bss, by use) */
#define SP2_BSS_B24C        0x80B1B24Cu /* (bss, by use) */
#define SP2_BSS_B250        0x80B1B250u /* (bss, by use) */
#define SP2_BSS_B260        0x80B1B260u /* (bss, by use) */
#define SP2_BSS_B26C        0x80B1B26Cu /* (bss, by use) */
#define SP2_BSS_B270        0x80B1B270u /* (bss, by use) */
#define SP2_BSS_B274        0x80B1B274u /* (bss, by use) */
#define SP2_BSS_B278        0x80B1B278u /* (bss, by use) */
#define SP2_BSS_B27C        0x80B1B27Cu /* (bss, by use) */
#define SP2_BSS_B280        0x80B1B280u /* (bss, by use) */
#define SP2_BSS_B284        0x80B1B284u /* (bss, by use) */
#define SP2_BSS_B288        0x80B1B288u /* (bss, by use) */
#define SP2_BSS_B28C        0x80B1B28Cu /* (bss, by use) */
#define SP2_BSS_B290        0x80B1B290u /* (bss, by use) */
#define SP2_BSS_B2A0        0x80B1B2A0u /* (bss, by use) */
#define SP2_BSS_B2AC        0x80B1B2ACu /* (bss, by use) */
#define SP2_BSS_B2B0        0x80B1B2B0u /* (bss, by use) */
#define SP2_BSS_B2B4        0x80B1B2B4u /* (bss, by use) */
#define SP2_BSS_B2B8        0x80B1B2B8u /* (bss, by use) */
#define SP2_BSS_B2BC        0x80B1B2BCu /* (bss, by use) */
#define SP2_BSS_B2C0        0x80B1B2C0u /* (bss, by use) */
#define SP2_BSS_B2C4        0x80B1B2C4u /* (bss, by use) */
#define SP2_BSS_B2C8        0x80B1B2C8u /* (bss, by use) */
#define SP2_BSS_B2CC        0x80B1B2CCu /* (bss, by use) */
#define SP2_BSS_B2D0        0x80B1B2D0u /* (bss, by use) */
#define SP2_BSS_B2E0        0x80B1B2E0u /* (bss, by use) */
#define SP2_BSS_B2EC        0x80B1B2ECu /* (bss, by use) */
#define SP2_BSS_B2F0        0x80B1B2F0u /* (bss, by use) */
#define SP2_BSS_B2F4        0x80B1B2F4u /* (bss, by use) */
#define SP2_BSS_B2F8        0x80B1B2F8u /* (bss, by use) */
#define SP2_BSS_B2FC        0x80B1B2FCu /* (bss, by use) */
#define SP2_BSS_B300        0x80B1B300u /* (bss, by use) */
#define SP2_BSS_B304        0x80B1B304u /* (bss, by use) */
#define SP2_BSS_B308        0x80B1B308u /* (bss, by use) */
#define SP2_BSS_B30C        0x80B1B30Cu /* (bss, by use) */
#define SP2_BSS_B310        0x80B1B310u /* (bss, by use) */
#define SP2_BSS_B31C        0x80B1B31Cu /* (bss, by use) */
#define SP2_BSS_B328        0x80B1B328u /* (bss, by use) */
#define SP2_BSS_B32C        0x80B1B32Cu /* (bss, by use) */
#define SP2_BSS_B330        0x80B1B330u /* (bss, by use) */
#define SP2_BSS_B334        0x80B1B334u /* (bss, by use) */
#define SP2_BSS_B338        0x80B1B338u /* (bss, by use) */
#define SP2_BSS_B33C        0x80B1B33Cu /* (bss, by use) */
#define SP2_BSS_B340        0x80B1B340u /* (bss, by use) */
#define SP2_BSS_B344        0x80B1B344u /* (bss, by use) */
#define SP2_BSS_B348        0x80B1B348u /* (bss, by use) */
#define SP2_BSS_B34C        0x80B1B34Cu /* (bss, by use) */
#define SP2_BSS_B350        0x80B1B350u /* (bss, by use) */
#define SP2_BSS_B35C        0x80B1B35Cu /* (bss, by use) */
#define SP2_BSS_B368        0x80B1B368u /* (bss, by use) */
#define SP2_BSS_B36C        0x80B1B36Cu /* (bss, by use) */
#define SP2_BSS_B370        0x80B1B370u /* (bss, by use) */
#define SP2_BSS_B374        0x80B1B374u /* (bss, by use) */
#define SP2_BSS_B378        0x80B1B378u /* (bss, by use) */
#define SP2_BSS_B37C        0x80B1B37Cu /* (bss, by use) */
#define SP2_BSS_B380        0x80B1B380u /* (bss, by use) */
#define SP2_BSS_B384        0x80B1B384u /* (bss, by use) */
#define SP2_BSS_B388        0x80B1B388u /* (bss, by use) */
#define SP2_BSS_B38C        0x80B1B38Cu /* (bss, by use) */
#define SP2_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define SP2_DATA_890C       0x80B0890Cu /* "g3d/ice.brres" (data, by use) */
#define SP2_DATA_891C       0x80B0891Cu /* "ice" (data, by use) */
#define SP2_DATA_8920       0x80B08920u /* "ice_C1" (data, by use) */
#define SP2_DATA_8964       0x80B08964u /* (data, by use) */
#define SP2_DATA_8968       0x80B08968u /* (data, by use) */
#define SP2_DATA_896C       0x80B0896Cu /* (data, by use) */
#define SP2_DATA_8970       0x80B08970u /* (data, by use) */
#define SP2_DATA_8988       0x80B08988u /* "g3d/penguin2.brres" (data, by use) */
#define SP2_DATA_899C       0x80B0899Cu /* "penguin2" (data, by use) */
#define SP2_DATA_89A8       0x80B089A8u /* "penguin" (data, by use) */
#define SP2_DATA_89B0       0x80B089B0u /* "Wm_en_sweat" (data, by use) */
#define SP2_DATA_8C80       0x80B08C80u /* (data, by use) */
#define SP2_DATA_8C90       0x80B08C90u /* (data, by use) */
#define SP2_DATA_8CA0       0x80B08CA0u /* (data, by use) */
#define SP2_DATA_8CB0       0x80B08CB0u /* (data, by use) */
#define SP2_DATA_8E9C       0x80B08E9Cu /* (data, by use) */
#define SP2_DATA_8EA0       0x80B08EA0u /* (data, by use) */
#define SP2_DATA_8EA4       0x80B08EA4u /* (data, by use) */
#define SP2_DATA_8EA8       0x80B08EA8u /* (data, by use) */
#define SP2_DATA_8EAC       0x80B08EACu /* (data, by use) */
#define SP2_DATA_8EB0       0x80B08EB0u /* (data, by use) */
#define SP2_DATA_8EB4       0x80B08EB4u /* (data, by use) */
#define SP2_DATA_8EB8       0x80B08EB8u /* (data, by use) */
#define SP2_DATA_8EBC       0x80B08EBCu /* (data, by use) */
#define SP2_DATA_8EC0       0x80B08EC0u /* (data, by use) */
#define SP2_DATA_8EC4       0x80B08EC4u /* (data, by use) */
#define SP2_DATA_8EC8       0x80B08EC8u /* (data, by use) */
#define SP2_DATA_8ECC       0x80B08ECCu /* (data, by use) */
#define SP2_DATA_8ED0       0x80B08ED0u /* (data, by use) */
#define SP2_DATA_8ED4       0x80B08ED4u /* (data, by use) */
#define SP2_DATA_8ED8       0x80B08ED8u /* (data, by use) */
#define SP2_DATA_8EDC       0x80B08EDCu /* (data, by use) */
#define SP2_DATA_8EE0       0x80B08EE0u /* (data, by use) */
#define SP2_DATA_9028       0x80B09028u /* (data, by use) */
#define SP2_DATA_905C       0x80B0905Cu /* (data, by use) */
#define SP2_DATA_9090       0x80B09090u /* "Wm_ob_waterbreak" (data, by use) */
#define SP2_DATA_90A8       0x80B090A8u /* "Wm_ob_icepoison" (data, by use) */
#define SP2_DATA_90B8       0x80B090B8u /* "Wm_ob_iceevaporate" (data, by use) */
#define SP2_DATA_90CC       0x80B090CCu /* "Wm_ob_icethaw" (data, by use) */
#define SP2_DATA_90DC       0x80B090DCu /* "Wm_ob_icebreak" (data, by use) */
#define SP2_DATA_90EC       0x80B090ECu /* "Wm_ob_icehit" (data, by use) */
#define SP2_DATA_90FC       0x80B090FCu /* "Wm_ob_icewait" (data, by use) */
#define SP2_DATA_9110       0x80B09110u /* "Wm_ob_iceattack" (data, by use) */
#define SP2_DATA_EFF0       0x80AEEFF0u /* (data, by use) */
#define SP2_PROFILE         0x80B08900u /* the profile EN_SLIP_PENGUIN2 (id 198, its build first) and the unit's data after it */
#define SP2_PTMF            0x80B08DA0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define SP2_RO_4598         0x80AD4598u /* 1f (rodata, by use) */
#define SP2_RO_459C         0x80AD459Cu /* 0x80358B78 (rodata, by use) */
#define SP2_RO_45A0         0x80AD45A0u /* u32 0 (rodata, by use) */
#define SP2_RO_45A4         0x80AD45A4u /* 1.25f (rodata, by use) */
#define SP2_RO_45A8         0x80AD45A8u /* -1.25f (rodata, by use) */
#define SP2_RO_45AC         0x80AD45ACu /* 0x80B08928 (rodata, by use) */
#define SP2_RO_45D0         0x80AD45D0u /* 2.01172f (rodata, by use) */
#define SP2_RO_45D8         0x80AD45D8u /* 16f (rodata, by use) */
#define SP2_RO_45E8         0x80AD45E8u /* 2.5f (rodata, by use) */
#define SP2_RO_4604         0x80AD4604u /* 1f (rodata, by use) */
#define SP2_RO_4608         0x80AD4608u /* u32 0 (rodata, by use) */
#define SP2_RO_460C         0x80AD460Cu /* u32 0 (rodata, by use) */
#define SP2_RO_4630         0x80AD4630u /* u32 0 (rodata, by use) */
#define SP2_RO_463C         0x80AD463Cu /* u32 0 (rodata, by use) */
#define SP2_RO_464C         0x80AD464Cu /* 8f (rodata, by use) */
#define SP2_RO_4650         0x80AD4650u /* -16f (rodata, by use) */
#define SP2_RO_4658         0x80AD4658u /* u32 0 (rodata, by use) */
#define SP2_RO_465C         0x80AD465Cu /* u32 0 (rodata, by use) */
#define SP2_RO_4660         0x80AD4660u /* u32 0 (rodata, by use) */
#define SP2_RO_4664         0x80AD4664u /* u32 0 (rodata, by use) */
#define SP2_RO_4668         0x80AD4668u /* 0x80357BF4 (rodata, by use) */
#define SP2_RO_466C         0x80AD466Cu /* 0xFFFFFFFF (rodata, by use) */
#define SP2_RO_4670         0x80AD4670u /* 0xFFFFFFFF (rodata, by use) */
#define SP2_RO_4674         0x80AD4674u /* 0x00FF0000 (rodata, by use) */
#define SP2_RO_4678         0x80AD4678u /* u32 0 (rodata, by use) */
#define SP2_RO_4698         0x80AD4698u /* u32 0 (rodata, by use) */
#define SP2_RO_46B8         0x80AD46B8u /* 1.5f (rodata, by use) */
#define SP2_RO_46BC         0x80AD46BCu /* 16f (rodata, by use) */
#define SP2_RO_46C0         0x80AD46C0u /* -1.5f (rodata, by use) */
#define SP2_RO_46C4         0x80AD46C4u /* 0.5f (rodata, by use) */
#define SP2_RO_46C8         0x80AD46C8u /* 10f (rodata, by use) */
#define SP2_RO_46CC         0x80AD46CCu /* 0.15625f (rodata, by use) */
#define SP2_RO_46D0         0x80AD46D0u /* 64f (rodata, by use) */
#define SP2_RO_46D4         0x80AD46D4u /* 32f (rodata, by use) */
#define SP2_RO_46D8         0x80AD46D8u /* -2500f (rodata, by use) */
#define SP2_RO_46DC         0x80AD46DCu /* 1500f (rodata, by use) */
#define SP2_RO_46E0         0x80AD46E0u /* -0.09375f (rodata, by use) */
#define SP2_RO_46E4         0x80AD46E4u /* -0.1875f (rodata, by use) */
#define SP2_RO_46E8         0x80AD46E8u /* 0.104167f (rodata, by use) */
#define SP2_RO_46EC         0x80AD46ECu /* -0.0625f (rodata, by use) */
#define SP2_RO_46F0         0x80AD46F0u /* 1.25f (rodata, by use) */
#define SP2_RO_46F8         0x80AD46F8u /* 1.32f (rodata, by use) */
#define SP2_RO_46FC         0x80AD46FCu /* 0.85f (rodata, by use) */
#define SP2_RO_4700         0x80AD4700u /* 0.01f (rodata, by use) */
#define SP2_RO_4704         0x80AD4704u /* 100f (rodata, by use) */
#define SP2_RO_4708         0x80AD4708u /* 2f (rodata, by use) */
#define SP2_STR_DAMAGE      0x80B08F50u /* "daEnSlipPenguin2_c::StateID_Damage" */
#define SP2_STR_DIEFALL     0x80B09004u /* "daEnSlipPenguin2_c::StateID_DieFall" */
#define SP2_STR_DIEFUMI     0x80B08FE0u /* "daEnSlipPenguin2_c::StateID_DieFumi" */
#define SP2_STR_ICEFAST     0x80B08FBCu /* "daEnSlipPenguin2_c::StateID_IceFast" */
#define SP2_STR_ICESLOW     0x80B08F98u /* "daEnSlipPenguin2_c::StateID_IceSlow" */
#define SP2_STR_PIPE        0x80B08F08u /* "daEnSlipPenguin2_c::StateID_Pipe" */
#define SP2_STR_SLIDE       0x80B08F2Cu /* "daEnSlipPenguin2_c::StateID_Slide" */
#define SP2_STR_SLOW        0x80B08F74u /* "daEnSlipPenguin2_c::StateID_Slow" */
#define SP2_STR_WAIT        0x80B08EE4u /* "daEnSlipPenguin2_c::StateID_Wait" */
#define SP2_VTABLE          0x80B089C0u /* daEnSlipPenguin2_c's vtable */
#define SP2_VTABLE1         0x80B08C40u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define SP2_VTABLE2         0x80B08C50u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define SP2_VTABLE3         0x80B08C60u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define SP2_VTABLE4         0x80B08C70u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define SP_VTABLE           0x80B08680u /* daEnSlipPenguin_c's vtable */
#define STZ_BSS_AC00        0x80B1AC00u /* (bss, by use) */
#define STZ_BSS_AC10        0x80B1AC10u /* (bss, by use) */
#define STZ_BSS_AC1C        0x80B1AC1Cu /* (bss, by use) */
#define STZ_BSS_AC20        0x80B1AC20u /* (bss, by use) */
#define STZ_BSS_AC24        0x80B1AC24u /* (bss, by use) */
#define STZ_BSS_AC28        0x80B1AC28u /* (bss, by use) */
#define STZ_BSS_AC2C        0x80B1AC2Cu /* (bss, by use) */
#define STZ_BSS_AC30        0x80B1AC30u /* (bss, by use) */
#define STZ_BSS_AC34        0x80B1AC34u /* (bss, by use) */
#define STZ_BSS_AC38        0x80B1AC38u /* (bss, by use) */
#define STZ_BSS_AC3C        0x80B1AC3Cu /* (bss, by use) */
#define STZ_BSS_AC40        0x80B1AC40u /* (bss, by use) */
#define STZ_BSS_AC50        0x80B1AC50u /* (bss, by use) */
#define STZ_BSS_AC5C        0x80B1AC5Cu /* (bss, by use) */
#define STZ_BSS_AC60        0x80B1AC60u /* (bss, by use) */
#define STZ_BSS_AC64        0x80B1AC64u /* (bss, by use) */
#define STZ_BSS_AC68        0x80B1AC68u /* (bss, by use) */
#define STZ_BSS_AC6C        0x80B1AC6Cu /* (bss, by use) */
#define STZ_BSS_AC70        0x80B1AC70u /* (bss, by use) */
#define STZ_BSS_AC74        0x80B1AC74u /* (bss, by use) */
#define STZ_BSS_AC78        0x80B1AC78u /* (bss, by use) */
#define STZ_BSS_AC7C        0x80B1AC7Cu /* (bss, by use) */
#define STZ_BSS_AC80        0x80B1AC80u /* (bss, by use) */
#define STZ_BSS_AC8C        0x80B1AC8Cu /* (bss, by use) */
#define STZ_BSS_AC98        0x80B1AC98u /* (bss, by use) */
#define STZ_BSS_AC9C        0x80B1AC9Cu /* (bss, by use) */
#define STZ_BSS_ACA0        0x80B1ACA0u /* (bss, by use) */
#define STZ_BSS_ACA4        0x80B1ACA4u /* (bss, by use) */
#define STZ_BSS_ACA8        0x80B1ACA8u /* (bss, by use) */
#define STZ_BSS_ACAC        0x80B1ACACu /* (bss, by use) */
#define STZ_BSS_ACB0        0x80B1ACB0u /* (bss, by use) */
#define STZ_BSS_ACB4        0x80B1ACB4u /* (bss, by use) */
#define STZ_BSS_ACB8        0x80B1ACB8u /* (bss, by use) */
#define STZ_BSS_ACBC        0x80B1ACBCu /* (bss, by use) */
#define STZ_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define STZ_DATA_74D4       0x80B074D4u /* "walk" (data, by use) */
#define STZ_DATA_7848       0x80B07848u /* (data, by use) */
#define STZ_DATA_784C       0x80B0784Cu /* (data, by use) */
#define STZ_DATA_7850       0x80B07850u /* (data, by use) */
#define STZ_DATA_7854       0x80B07854u /* (data, by use) */
#define STZ_DATA_7858       0x80B07858u /* (data, by use) */
#define STZ_DATA_785C       0x80B0785Cu /* (data, by use) */
#define STZ_DATA_7860       0x80B07860u /* (data, by use) */
#define STZ_DATA_7864       0x80B07864u /* (data, by use) */
#define STZ_DATA_7868       0x80B07868u /* (data, by use) */
#define STZ_DATA_78E4       0x80B078E4u /* (data, by use) */
#define STZ_DATA_7918       0x80B07918u /* (data, by use) */
#define STZ_PROFILE         0x80B074C8u /* the profile EN_SAKASA_TOGEZO (id 58, its build first) and the unit's data after it */
#define STZ_PTMF            0x80B07800u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define STZ_RO_4250         0x80AD4250u /* 0xA0006000 (rodata, by use) */
#define STZ_RO_4258         0x80AD4258u /* 2f (rodata, by use) */
#define STZ_RO_4260         0x80AD4260u /* 6f (rodata, by use) */
#define STZ_RO_4264         0x80AD4264u /* 4f (rodata, by use) */
#define STZ_RO_4268         0x80AD4268u /* -0.1875f (rodata, by use) */
#define STZ_RO_426C         0x80AD426Cu /* u32 0 (rodata, by use) */
#define STZ_RO_4270         0x80AD4270u /* -4.5f (rodata, by use) */
#define STZ_RO_4274         0x80AD4274u /* 1.15f (rodata, by use) */
#define STZ_RO_4278         0x80AD4278u /* 2f (rodata, by use) */
#define STZ_RO_427C         0x80AD427Cu /* 1f (rodata, by use) */
#define STZ_RO_4280         0x80AD4280u /* 0.1875f (rodata, by use) */
#define STZ_RO_4288         0x80AD4288u /* 6f (rodata, by use) */
#define STZ_RO_4290         0x80AD4290u /* 64f (rodata, by use) */
#define STZ_RO_4294         0x80AD4294u /* 8f (rodata, by use) */
#define STZ_STR_SAKASA_TURN 0x80B07898u /* "daEnSakasaTogezo_c::StateID_Sakasa_Turn" */
#define STZ_STR_SAKASA_WALK 0x80B07870u /* "daEnSakasaTogezo_c::StateID_Sakasa_Walk" */
#define STZ_STR_SLIDE       0x80B078C0u /* "daEnSakasaTogezo_c::StateID_Slide" */
#define STZ_VTABLE          0x80B074DCu /* daEnSakasaTogezo_c's vtable */

/* ================================================================== daEnSakasaTogezo_c (stz, linked 0x80A9B6E0-0x80A9CBCF) */

/* 0x80A9B6E0: the profile's build (EN_SAKASA_TOGEZO): new daEnSakasaTogezo_c, its constructor inlined */
static void stz_build(GM_CTX) {
    I2_FN(0x80A9B6E0u);
    R(3) = 2520;
    BL(0x80A9B700u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A9B710u, fn_80037EF0);
        R(4) = 0x80300000u;
        R(3) = R(30) + 2012;
        R(4) = D_803063F8;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A9B724u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 2040, R(31));
        R(3) = R(30) + 2044;
        BL(0x80A9B734u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 2108);
        R(3) = R(29);
        BL(0x80A9B740u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = STZ_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(3) = R(30) + 2168;
        gm_set_u32(R(30) + 2164, R(31));
        BL(0x80A9B758u, hle_fn_8016A2F0);
        NV_R(29, R(30) + 2204);
        gm_set_u16(R(30) + 2188, R(31));
        R(3) = R(29);
        BL(0x80A9B768u, hle___ct__Q23EGG6EffectFv);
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
        { ctx->lr = 0x80A9B7A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = STZ_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80A9B7D0: vf300 (vtable + 0x300) (past dEn_c's slots: the class's own) */
static void stz_vf300(GM_CTX) {
    I2_FN(0x80A9B7D0u);
    gptr sp = gm_frame_sp;
    int skip_80A9B968 = 0;
    R(4) = 0x802F0000u;
    NV_R(31, R(3));
    R(11) = D_802EE810;
    LFS(3, D_802EE810);
    LFS(2, D_802EE814);
    R(4) = R(31);
    LFS(1, D_802EE818);
    R(5) = R(3) + 1520;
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
    BL(0x80A9B850u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80A9B858u, hle_ActivePhysics_AddToList);
    R(3) = 0x802F0000u;
    R(6) = 0x802F0000u;
    R(9) = D_802EE7B0;
    R(8) = 0x802F0000u;
    R(5) = D_802EE7A0;
    NV_R(25, gm_u32(D_802EE7A0));
    NV_R(28, gm_u32(D_802EE7B0));
    R(10) = D_802EE7C0;
    R(11) = gm_u32(D_802EE7C0);
    R(4) = R(31);
    NV_R(26, gm_u32(D_802EE7A4));
    R(3) = R(31) + 492;
    NV_R(27, gm_u32(D_802EE7A8));
    R(5) = R(31) + 1568;
    NV_R(29, gm_u32(D_802EE7B4));
    R(6) = R(31) + 1556;
    NV_R(30, gm_u32(D_802EE7B8));
    R(7) = R(31) + 1584;
    R(12) = gm_u32(D_802EE7BC);
    R(9) = gm_u32(D_802EE7C4);
    R(8) = gm_u32(D_802EE7C8);
    R(0) = gm_u32(D_802EE7CC);
    gm_set_u32(R(31) + 1556, R(25));
    gm_set_u32(R(31) + 1560, R(26));
    gm_set_u32(R(31) + 1564, R(27));
    gm_set_u32(R(31) + 1568, R(28));
    gm_set_u32(R(31) + 1572, R(29));
    gm_set_u32(R(31) + 1576, R(30));
    gm_set_u32(R(31) + 1580, R(12));
    gm_set_u32(R(31) + 1584, R(11));
    gm_set_u32(R(31) + 1588, R(9));
    gm_set_u32(R(31) + 1592, R(8));
    gm_set_u32(R(31) + 1596, R(0));
    BL(0x80A9B8E0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + AC_POS_X);
    LFS(0, STZ_RO_4260);
    R(3) = R(31);
    LFS(1, R(31) + AC_POS_Y);
    R(4) = R(31) + 172;
    STFS(R(31) + 568, 2);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x80A9B908u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, R(3));
    R(0) = 1;
    R(3) = R(31) + 1156;
    R(4) = 0;
    gm_set_u8(R(31) + 1988, R(0));
    R(5) = 1;
    R(6) = 4;
    BL(0x80A9B928u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 16) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80A9B940u, checkHead__5dBc_cFUl_8006EF40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80A9B968 = 1;
    }
    if (!skip_80A9B968) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = STZ_BSS_AC10;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9B964u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 48;
        return;
    }
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x80A9B974u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A9B988u, hle_fn_3_F8BE0);
        R(11) = sp + 48;
        return;
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A9B998u, hle_Delete__13dStageActor_cFUc);
    R(11) = sp + 48;
}

/* 0x80A9B9B0: (by use) calls set, cvtSndObjctPos, startSound, setSomething; 2 virtual / pointer calls */
static void stz_fB9B0(GM_CTX) {
    I2_FN(0x80A9B9B0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(6) = 1;
    R(7) = STZ_RO_4250;
    LFS(0, STZ_RO_4264);
    R(5) = 0;
    R(0) = -32768;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    gm_set_u8(R(3) + 1988, R(6));
    FS(1, F(1) - F(0));
    LFS(0, R(3) + AC_POS_X);
    gm_set_u32(R(3) + 1916, R(5));
    STFS(R(3) + AC_POS_Y, 1);
    gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    LFS(1, R(4) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        gm_set_u8(R(3) + 840, R(5));
    } else {
        gm_set_u8(R(3) + 840, R(6));
    }
    LFS(1, STZ_RO_426C);
    LFS(2, STZ_RO_4268);
    LFS(0, STZ_RO_4270);
    STFS(R(3) + 276, 2);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9BA54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(0) = 9;
    R(3) = gm_u32(R(31) + 376);
    R(5) = 0x802F0000u;
    gm_set_u8(R(31) + 909, R(4));
    R(4) = R(31);
    R(6) = R(3) | 0xA0u;
    R(3) = R(31) + 492;
    gm_set_u32(R(31) + 376, R(6));
    R(5) = D_802EE7D0;
    R(6) = R(31) + 1556;
    R(7) = R(31) + 1584;
    gm_set_u8(R(31) + 373, R(0));
    BL(0x80A9BA8Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u8(R(31) + 909);
    R(5) = 0x80430000u;
    gm_set_u8(R(31) + 644, R(0));
    R(3) = sp + 8;
    R(4) = R(31) + 172;
    NV_R(30, gm_u32(D_80429D5C));
    BL(0x80A9BAA8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 444;
    R(6) = 0;
    BL(0x80A9BABCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = R(31) + 1156;
    R(4) = 0;
    R(5) = 0;
    R(6) = 4;
    BL(0x80A9BAD0u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80350000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80353A64;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9BAECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1556);
    R(6) = -1;
    R(4) = gm_u32(R(31) + 1568);
    R(5) = R(0) & 0xFFF3FFFFu;
    R(3) = gm_u32(R(31) + 1584);
    R(0) = gm_u32(R(31) + 1600);
    R(4) = R(4) & 0xFFF3FFFFu;
    R(3) = R(3) & 0xFFF3FFFFu;
    gm_set_u8(R(31) + 909, R(6));
    R(0) = R(0) & 0xFFF3FFFFu;
    gm_set_u32(R(31) + 1556, R(5));
    gm_set_u32(R(31) + 1568, R(4));
    gm_set_u32(R(31) + 1584, R(3));
    gm_set_u32(R(31) + 1600, R(0));
}

/* 0x80A9BB40: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void stz_vf230(GM_CTX) {
    I2_FN(0x80A9BB40u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 60);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9BB6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80350000u;
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 16);
    R(4) = D_80353CA8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9BB88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 0);
        R(4) = 0x80350000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 16);
        R(4) = D_80353DA8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9BBACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 0);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 16);
            R(4) = STZ_BSS_AC10;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A9BBD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 0);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 16);
                R(4) = STZ_BSS_AC50;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9BBF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    return;
                }
            }
        }
    }
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 2108;
    LFS(1, STZ_RO_426C);
    BL(0x80A9BC0Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A9BC30: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void stz_vf2D0(GM_CTX) {
    I2_FN(0x80A9BC30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9BC58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353CA8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9BC70u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80A9BC9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9BCB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = STZ_BSS_AC10;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9BCCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = STZ_BSS_AC50;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A9BCF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A9BD10: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) */
static void stz_vf2E4(GM_CTX) {
    I2_FN(0x80A9BD10u);
    int skip_80A9BE00 = 0;
    int skip_80A9BE0C = 0;
    NV_R(29, 0);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9BD48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = STZ_BSS_AC10;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9BD60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9BD84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = STZ_BSS_AC50;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9BD9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A9BE00 = 1;
    }
    if (!skip_80A9BE00) {
        R(0) = gm_u8(R(28) + 840);
        R(4) = 0x80430000u;
        R(3) = 0x80AD0000u;
        R(6) = (uint32_t)gm_s16(R(28) + AC_ANGLE_Y);
        R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = D_8042B6B8;
        R(3) = STZ_RO_4250;
        R(0) = (uint32_t)gm_s16(R(4) + R(5));
        NV_R(30, (uint32_t)gm_s16(R(3) + R(5)));
        R(0) = R(6) + R(0);
        gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
        R(3) = R(30);
        BL(0x80A9BDE0u, abs_802DE514);
        NV_R(31, R(3));
        R(3) = (uint32_t)gm_s16(R(28) + AC_ANGLE_Y);
        BL(0x80A9BDECu, abs_802DE514);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(31));
        if (CR_BIT(ctx, 1)) skip_80A9BE0C = 1;
        if (!skip_80A9BE0C) {
            gm_set_u16(R(28) + AC_ANGLE_Y, R(30));
            NV_R(29, 1);
            skip_80A9BE0C = 1;
        }
    }
    if (!skip_80A9BE0C) {
        R(3) = R(28);
        BL(0x80A9BE08u, fn_8003E530);
        NV_R(29, R(3));
    }
    R(3) = R(29);
}

/* 0x80A9BE30: isQuakeDamage (vtable + 0x150) */
static void stz_isQuakeDamage(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 628);
    R(3) = R(0) & 0x1FE000u;
}

/* 0x80A9BE50: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void stz_CreateIceActors(GM_CTX) {
    I2_FN(0x80A9BE50u);
    gptr sp = gm_frame_sp;
    R(6) = STZ_RO_4250;
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 0)) {
        BL(0x80A9BE78u, fn_8003E6E0);
    } else {
        LFS(4, R(3) + AC_POS_Z);
        R(0) = 0;
        LFS(3, R(3) + AC_POS_X);
        R(4) = sp + 32;
        LFS(2, R(3) + AC_POS_Y);
        R(5) = 1;
        LFS(1, STZ_RO_4274);
        R(3) = R(3) + 1156;
        LFS(0, STZ_RO_4264);
        gm_set_u32(sp + 36, R(0));
        FS(2, F(2) - F(0));
        LFS(0, STZ_RO_426C);
        gm_set_u32(sp + 40, R(0));
        gm_set_u32(sp + 44, R(0));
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
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 4);
        gm_set_u32(sp + 32, R(0));
        STFS(sp + 36, 3);
        STFS(sp + 40, 2);
        STFS(sp + 44, 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 1);
        STFS(sp + 48, 1);
        STFS(sp + 52, 1);
        STFS(sp + 56, 1);
        STFS(sp + 60, 0);
        STFS(sp + 64, 0);
        STFS(sp + 68, 0);
        STFS(sp + 72, 0);
        STFS(sp + 76, 0);
        STFS(sp + 80, 0);
        STFS(sp + 84, 0);
        STFS(sp + 88, 0);
        BL(0x80A9BF38u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
        R(4) = 0x809B0000u;
        NV_R(31, R(3));
        R(3) = sp + 32;
        R(5) = 60;
        R(4) = D_809AE280;
        R(6) = 1;
        BL(0x80A9BF54u, __destroy_arr_802DCA98);
        R(3) = R(31);
    }
}

/* 0x80A9BF70: initializeState_Sakasa_Walk (daEnSakasaTogezo_c::StateID_Sakasa_Walk) */
static void stz_initializeState_Sakasa_Walk(GM_CTX) {
    I2_FN(0x80A9BF70u);
    gptr sp = gm_frame_sp;
    NV_R(31, STZ_RO_4250);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9BFA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = STZ_BSS_AC50;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9BFBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80B00000u;
        R(3) = R(30) + 2040;
        R(4) = STZ_DATA_74D4;
        BL(0x80A9BFD4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 2108;
        R(4) = R(30) + 2044;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80A9BFECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, STZ_RO_4278);
        R(3) = R(30) + 2044;
        R(4) = R(30) + 2108;
        BL(0x80A9BFFCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, STZ_RO_427C);
        R(3) = R(30) + 2108;
        BL(0x80A9C008u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(0) = gm_u32(R(30) + 4);
    R(3) = 0x80430000u;
    LFS(0, STZ_RO_426C);
    R(4) = -32768;
    R(7) = gm_u8(R(30) + 840);
    R(0) = rotl32(R(0), 16) & 0x1u;
    CR0(ctx, R(0));
    R(5) = STZ_RO_4250;
    R(3) = D_8042B6B0;
    R(6) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(5) = (uint32_t)gm_s16(R(5) + R(6));
    LFS(1, R(3) + R(0));
    gm_set_u16(R(30) + AC_ANGLE_Y, R(5));
    gm_set_u16(R(30) + AC_ANGLE_X, R(4));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 2516, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(30) + 2516, R(0));
    }
    LFS(0, STZ_RO_4280);
    R(0) = 3;
    gm_set_u32(R(30) + 1916, R(0));
    STFS(R(30) + 276, 0);
}

/* 0x80A9C090: finalizeState_Sakasa_Walk (daEnSakasaTogezo_c::StateID_Sakasa_Walk) */
static void stz_finalizeState_Sakasa_Walk(GM_CTX) {
}

/* 0x80A9C0A0: executeState_Sakasa_Walk (daEnSakasaTogezo_c::StateID_Sakasa_Walk) */
static void stz_executeState_Sakasa_Walk(GM_CTX) {
    I2_FN(0x80A9C0A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, STZ_RO_4250);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2516);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(4) = gm_u32(D_80429D40);
        R(0) = gm_u32(R(4) + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 1;
        gm_set_u32(R(3) + 2516, R(0));
    }
    { uint32_t ea_ = R(3) + 2044; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9C0FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A9C104u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A9C10Cu, hle_doSpriteMovement);
    R(3) = R(29);
    R(4) = sp + 16;
    BL(0x80A9C118u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, sp + 16);
        LFS(0, STZ_RO_4290);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(29);
            BL(0x80A9C144u, hle_fn_3_F8BE0);
            return;
        }
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80A9C154u, checkHead__5dBc_cFUl_8006EF40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, STZ_RO_426C);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = R(29);
    BL(0x80A9C170u, hle_fn_80097050);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = STZ_BSS_AC50;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9C194u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, STZ_RO_426C);
        R(4) = 0x80B20000u;
        STFS(R(29) + AC_SPEED_Y, 0);
        R(3) = R(29);
        R(4) = STZ_BSS_AC50;
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9C1C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(29) + 840);
    R(5) = STZ_RO_4288;
    LFS(3, STZ_RO_4294);
    R(3) = sp + 24;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(29) + AC_POS_Y);
    LFS(1, R(29) + AC_POS_X);
    R(4) = sp + 8;
    LFS(0, R(5) + R(0));
    FS(2, F(3) + F(2));
    LFS(3, R(29) + AC_POS_Z);
    R(6) = 1;
    FS(0, F(1) + F(0));
    STFS(sp + 32, 3);
    STFS(sp + 24, 0);
    STFS(sp + 28, 2);
    R(5) = gm_u8(R(29) + 911);
    BL(0x80A9C210u, checkTenjou__5dBc_cFPC7mVec3_cPfUcUc_80075CA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, sp + 8);
        LFS(1, sp + 28);
        LFS(0, STZ_RO_4294);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            return;
        }
    }
    LFS(0, STZ_RO_426C);
    R(4) = 0x80B20000u;
    STFS(R(29) + AC_SPEED_Y, 0);
    R(3) = R(29);
    R(4) = STZ_BSS_AC50;
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9C254u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A9C270: initializeState_Sakasa_Turn (daEnSakasaTogezo_c::StateID_Sakasa_Turn) */
static void stz_initializeState_Sakasa_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, STZ_RO_426C);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + 276, 0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80A9C2A0: finalizeState_Sakasa_Turn (daEnSakasaTogezo_c::StateID_Sakasa_Turn) */
static void stz_finalizeState_Sakasa_Turn(GM_CTX) {
}

/* 0x80A9C2B0: executeState_Sakasa_Turn (daEnSakasaTogezo_c::StateID_Sakasa_Turn) */
static void stz_executeState_Sakasa_Turn(GM_CTX) {
    I2_FN(0x80A9C2B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A9C2D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A9C2E0u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x80A9C2ECu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x80A9C2F4u, hle_fn_80097050);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9C308u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        R(5) = 0x80430000u;
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = D_8042B6B0;
        LFS(0, R(5) + R(0));
        R(4) = STZ_BSS_AC10;
        STFS(R(31) + AC_SPEED_X, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9C344u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A9C360: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void stz_vf298(GM_CTX) {
    fn_8003B3E0(ctx, base); return;
}

/* 0x80A9C370: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void stz_vf2A0(GM_CTX) {
    fn_8003B6F0(ctx, base); return;
}

/* 0x80A9C380: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void stz_vf29C(GM_CTX) {
    I2_FN(0x80A9C380u);
    NV_R(30, R(3));
    BL(0x80A9C39Cu, fn_8003B830);
    NV_R(31, 0x80AD0000u);
    LFS(0, R(30) + 244);
    LFS(1, STZ_RO_426C);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        BL(0x80A9C3B8u, isFoot__5dBc_cFv_80070CB0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 840);
            R(3) = 0x80AD0000u;
            R(4) = 2;
            gm_set_u16(R(30) + 2196, R(4));
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = STZ_RO_4258;
            LFS(0, R(3) + R(0));
            R(3) = R(30);
            STFS(R(30) + AC_SPEED_X, 0);
            LFS(1, STZ_RO_426C);
            STFS(R(30) + 244, 0);
            BL(0x80A9C3F0u, fn_8003EB50);
            R(0) = gm_u8(R(30) + 644);
            R(4) = R(30);
            R(3) = R(30) + 492;
            R(5) = R(30) + 1568;
            NV_R(31, (uint32_t)(int8_t)R(0));
            R(6) = R(30) + 1556;
            R(7) = R(30) + 1584;
            BL(0x80A9C410u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
            gm_set_u8(R(30) + 644, R(31));
        }
    }
}

/* 0x80A9C430: vf308 (vtable + 0x308) (past dEn_c's slots: the class's own) */
static void stz_vf308(GM_CTX) {
}

/* 0x80A9C440: vf304 (vtable + 0x304) (past dEn_c's slots: the class's own) */
static void stz_vf304(GM_CTX) {
    R(3) = 1;
}

/* 0x80A9C450: vf2FC (vtable + 0x2FC) (past dEn_c's slots: the class's own) */
static void stz_vf2FC(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 28) & 0x1u;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 1;
        }
    }
    R(3) = R(4);
}

/* 0x80A9C480: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, togezo_is_byte_1988_clear_9c480: slot +732 shared by daEnSakasaTogezo_c (vtable 0x80B074DC) and daEnTogezo_c (0x80B0C19C): 1 when the byte +1988 is 0, else 0) */
static void stz_vf2DC(GM_CTX) {
    R(0) = gm_u8(R(3) + 1988);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A9C490: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) - (gm_en_enemies.c, togezo_vcall_5c_9c490: slot +92 shared by daEnSakasaTogezo_c and daEnTogezo_c: a tail call to the DOL fn_8003DF50) */
static void stz_vf5C(GM_CTX) {
    fn_8003DF50(ctx, base); return;
}

/* 0x80A9C4A0: hitCallback_Slip (vtable + 0x104) */
static void stz_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80A9C4B0: dtor (vtable + 0x48) */
static void stz_dtor(GM_CTX) {
    I2_FN(0x80A9C4B0u);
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
                    BL(0x80A9C4FCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = 0;
                        BL(0x80A9C510u, hle___dt__Q23EGG6EffectFv);
                    }
                }
            }
            R(3) = R(29) + 2168;
            R(4) = -1;
            BL(0x80A9C51Cu, hle_fn_8016A340);
            { uint32_t a_ = R(29); R(3) = a_ + 0x83Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A9C52Cu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 2044;
            R(4) = -1;
            BL(0x80A9C538u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 2012;
            R(4) = -1;
            BL(0x80A9C544u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A9C550u, fn_80038080);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A9C560u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A9C580: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, sakasatogezo_static_init_9c580: static initialiser of daEnSakasaTogezo_c: Sakasa_Walk 0x80B1AC10 and Sakasa_Turn 0x80B1AC50 as sFStateID_c (vtable 0x80B07918), then Slide 0x80B1AC8C as an sFStateVirtualID_c (vtable 0x80B078E4, base from fn_3_F9B10), functions from 0x80B07800, named (0x80B07870..) and registered for destruction) */
static void stz_staticInit(GM_CTX) {
    I2_FN(0x80A9C580u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, STZ_PROFILE);
    R(3) = STZ_PTMF;
    NV_R(27, gm_u32(STZ_PTMF));
    R(6) = STZ_PTMF + 12;
    R(5) = STZ_PTMF + 24;
    R(12) = gm_u32(STZ_PTMF + 4);
    NV_R(28, STZ_BSS_AC00);
    R(11) = gm_u32(STZ_PTMF + 8);
    R(4) = STZ_STR_SAKASA_WALK;
    R(10) = gm_u32(STZ_PTMF + 12);
    R(3) = STZ_BSS_AC10;
    R(9) = gm_u32(STZ_PTMF + 16);
    R(8) = gm_u32(STZ_PTMF + 20);
    R(7) = gm_u32(STZ_PTMF + 24);
    R(6) = gm_u32(STZ_PTMF + 28);
    R(0) = gm_u32(STZ_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A9C604u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = STZ_BSS_AC10;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, STZ_DATA_7918);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80AA0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A9C820;
    R(10) = gm_u32(sp + 92);
    R(5) = STZ_BSS_AC00;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(STZ_BSS_AC10, R(30));
    gm_set_u32(STZ_BSS_AC1C, R(27));
    gm_set_u32(STZ_BSS_AC20, R(12));
    gm_set_u32(STZ_BSS_AC24, R(11));
    gm_set_u32(STZ_BSS_AC28, R(10));
    gm_set_u32(STZ_BSS_AC2C, R(9));
    gm_set_u32(STZ_BSS_AC30, R(8));
    gm_set_u32(STZ_BSS_AC34, R(7));
    gm_set_u32(STZ_BSS_AC38, R(6));
    gm_set_u32(STZ_BSS_AC3C, R(0));
    BL(0x80A9C66Cu, __register_global_object_809A2E40);
    R(3) = STZ_PTMF + 36;
    R(6) = STZ_PTMF + 48;
    R(5) = STZ_PTMF + 60;
    NV_R(27, gm_u32(STZ_PTMF + 36));
    R(12) = gm_u32(STZ_PTMF + 40);
    R(4) = STZ_STR_SAKASA_TURN;
    R(11) = gm_u32(STZ_PTMF + 44);
    R(3) = STZ_BSS_AC50;
    R(10) = gm_u32(STZ_PTMF + 48);
    R(9) = gm_u32(STZ_PTMF + 52);
    R(8) = gm_u32(STZ_PTMF + 56);
    R(7) = gm_u32(STZ_PTMF + 60);
    R(6) = gm_u32(STZ_PTMF + 64);
    R(0) = gm_u32(STZ_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A9C6CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = STZ_BSS_AC50;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A9C820;
    R(11) = gm_u32(sp + 76);
    R(5) = STZ_BSS_AC40;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(STZ_BSS_AC50, R(30));
    gm_set_u32(STZ_BSS_AC5C, R(27));
    gm_set_u32(STZ_BSS_AC60, R(12));
    gm_set_u32(STZ_BSS_AC64, R(11));
    gm_set_u32(STZ_BSS_AC68, R(10));
    gm_set_u32(STZ_BSS_AC6C, R(9));
    gm_set_u32(STZ_BSS_AC70, R(8));
    gm_set_u32(STZ_BSS_AC74, R(7));
    gm_set_u32(STZ_BSS_AC78, R(6));
    gm_set_u32(STZ_BSS_AC7C, R(0));
    BL(0x80A9C728u, __register_global_object_809A2E40);
    R(5) = STZ_DATA_7848;
    R(4) = STZ_DATA_7854;
    R(3) = STZ_DATA_7860;
    R(11) = gm_u32(STZ_DATA_7848);
    R(10) = gm_u32(STZ_DATA_784C);
    NV_R(27, STZ_STR_SLIDE);
    R(9) = gm_u32(STZ_DATA_7850);
    R(8) = gm_u32(STZ_DATA_7854);
    R(7) = gm_u32(STZ_DATA_7858);
    R(6) = gm_u32(STZ_DATA_785C);
    R(5) = gm_u32(STZ_DATA_7860);
    R(4) = gm_u32(STZ_DATA_7864);
    R(0) = gm_u32(STZ_DATA_7868);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A9C784u, hle_fn_3_F9B10);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = STZ_BSS_AC8C;
    BL(0x80A9C794u, hle___ct__12dStateBase_cFPCc);
    R(3) = STZ_BSS_AC8C;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(6) = 0x80B00000u;
    R(12) = gm_u32(sp + 40);
    R(6) = STZ_DATA_78E4;
    R(11) = gm_u32(sp + 20);
    R(4) = 0x80AA0000u;
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A9C880;
    R(9) = gm_u32(sp + 28);
    R(5) = STZ_BSS_AC80;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(STZ_BSS_AC98, R(30));
    gm_set_u32(STZ_BSS_AC9C, R(29));
    gm_set_u32(STZ_BSS_ACA0, R(12));
    gm_set_u32(STZ_BSS_ACA4, R(11));
    gm_set_u32(STZ_BSS_ACA8, R(10));
    gm_set_u32(STZ_BSS_ACAC, R(9));
    gm_set_u32(STZ_BSS_ACB0, R(8));
    gm_set_u32(STZ_BSS_ACB4, R(7));
    gm_set_u32(STZ_BSS_ACB8, R(0));
    gm_set_u32(STZ_BSS_AC8C, R(6));
    gm_set_u32(STZ_BSS_ACBC, R(31));
    BL(0x80A9C800u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x80A9C8E0: a state's base StateID (sFStateVirtualID_c: returns lbl_80353A64, 0x80353A64) - (gm_en_enemies.c, sakasatogezo_base_state_slide_9c8e0: returns the DOL state 0x80353A64, the base of daEnSakasaTogezo_c::StateID_Slide) */
static void stz_superID_Slide(GM_CTX) {
    R(3) = D_80353A64;
}

/* ================================================================== daEnSanbo_c (sb, linked 0x80A9CBD0-0x80A9F66F) */

/* 0x80A9CBD0: the profile's build (EN_SANBO): new daEnSanbo_c, its constructor inlined */
static void sb_build(GM_CTX) {
    I2_FN(0x80A9CBD0u);
    R(3) = 2048;
    BL(0x80A9CBF0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A9CC00u, hle___ct__5dEn_cFv);
        R(3) = 0x80B00000u;
        NV_R(29, R(30) + 1436);
        R(3) = SB_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        R(3) = R(29);
        BL(0x80A9CC18u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0);
        gm_set_u32(R(29) + 276, R(31));
        R(4) = 0x80330000u;
        R(3) = R(29);
        gm_set_u32(R(29) + 280, R(31));
        R(4) = D_8032989C;
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(4));
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9CC54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, R(30) + 1748);
        R(3) = R(29);
        BL(0x80A9CC60u, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329958;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
    }
    R(3) = R(30);
}

/* 0x80A9CCB0: create (vtable + 0x8) */
static void sb_create(GM_CTX) {
    I2_FN(0x80A9CCB0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    NV_R(30, SB_RO_42A0);
    R(4) = gm_u32(R(3) + 4);
    LFS(4, SB_RO_431C);
    R(4) = R(4) & 0x7u;
    gm_set_u32(sp + 24, R(0));
    R(6) = R(4) + 2;
    { uint32_t ea_ = SB_RO_4330; FU(2) = ld64(base, ea_); }
    R(5) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(5));
    LFS(5, SB_RO_4318);
    R(4) = R(3) + 172;
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(5));
    FS(3, F(1) - F(2));
    LFS(1, SB_RO_4314);
    gm_set_u32(sp + 32, R(0));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(6, F(1) * F(3));
    gm_set_u32(R(3) + 1316, R(6));
    FS(0, F(0) - F(2));
    LFS(2, SB_RO_4320);
    FS(6, F(6) * F(5));
    STFS(R(3) + 208, 4);
    FS(3, F(1) * F(0));
    LFS(1, SB_RO_4324);
    LFS(0, SB_RO_4328);
    STFS(R(3) + 212, 6);
    FS(3, F(3) * F(5));
    STFS(R(3) + 216, 4);
    STFS(R(3) + 800, 4);
    STFS(R(3) + 804, 3);
    STFS(R(3) + AC_SCALE_X, 2);
    STFS(R(3) + AC_SCALE_Y, 2);
    STFS(R(3) + AC_SCALE_Z, 2);
    STFS(R(3) + 276, 1);
    STFS(R(3) + 244, 4);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 4);
    BL(0x80A9CD6Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(1, SB_RO_432C);
    LFS(0, D_8042BB08);
    LFS(2, D_8042BB0C);
    FS(0, F(1) + F(0));
    gm_set_u8(R(31) + 840, R(3));
    R(3) = R(31);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(31) + 824, 2);
    STFS(R(31) + 828, 2);
    STFS(R(31) + 832, 0);
    STFS(R(31) + 836, 0);
    BL(0x80A9CDB0u, hle_fn_3_FA1F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A9CDC0u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + 1320, R(0));
        R(3) = 1;
        R(4) = 0;
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(31) + 1316);
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = gm_u32(R(31) + 1320);
            R(4) = R(4) + 1;
            R(0) = R(0) | R(3);
            gm_set_u32(R(31) + 1320, R(0));
            R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
        }
        R(0) = 0;
        gm_set_u8(R(31) + 1332, R(0));
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_80429F10);
        R(0) = gm_u32(R(3) + 372);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31);
            BL(0x80A9CE24u, hle_fn_3_FB800);
            R(0) = 1;
            gm_set_u8(R(31) + 1332, R(0));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SB_BSS_AD18;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9CE48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A9CE70: execute (vtable + 0x20) */
static void sb_execute(GM_CTX) {
    I2_FN(0x80A9CE70u);
    NV_R(31, R(3));
    BL(0x80A9CE88u, hle_fn_3_FA300);
    R(3) = R(31);
    BL(0x80A9CE90u, hle_fn_3_FA3D0);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x80A9CE9Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u32(R(31) + 1324, R(3));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9CEB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9CED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SB_BSS_AE18;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9CEECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_80429F10);
            R(0) = gm_u32(R(3) + 372);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 1332);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    BL(0x80A9CF24u, hle_fn_3_FB8B0);
                    R(0) = 0;
                    gm_set_u8(R(31) + 1332, R(0));
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9CF40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_BSS_AE18;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9CF58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A9CF74u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80A9CF90: draw (vtable + 0x2C) */
static void sb_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A9CFA0: deleteReady (vtable + 0x38) */
static void sb_deleteReady(GM_CTX) {
}

/* 0x80A9CFB0: doDelete (vtable + 0x14) */
static void sb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A9CFC0: (by use) calls createChild */
static void sb_fCFC0(GM_CTX) {
    I2_FN(0x80A9CFC0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = SB_RO_4330; FU(4) = ld64(base, ea_); }
    LFS(31, SB_RO_4314);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 1316);
    gm_set_u32(sp + 32, R(0));
    R(5) = R(5) ^ 0x80000000u;
    LFS(2, R(3) + AC_POS_Z);
    gm_set_u32(sp + 36, R(5));
    LFS(5, R(3) + AC_POS_X);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(5));
    FS(1, F(0) - F(4));
    LFS(0, R(3) + AC_POS_Y);
    gm_set_u32(sp + 24, R(0));
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    FS(1, F(31) * F(1));
    STFS(sp + 8, 5);
    FS(3, F(3) - F(4));
    FS(1, F(1) - F(31));
    FS(3, F(31) * F(3));
    FS(0, F(0) + F(1));
    FS(1, F(2) + F(3));
    STFS(sp + 12, 0);
    STFS(sp + 16, 1);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(30) + 1316);
        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = gm_u8(R(30) + 840);
        R(4) = R(30);
        R(6) = sp + 8;
        R(3) = 147;
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        R(7) = 0;
        R(5) = R(0) | R(31);
        R(8) = 0;
        BL(0x80A9D074u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        LFS(1, sp + 12);
        NV_R(31, R(31) + 1);
        LFS(0, sp + 16);
        FS(1, F(1) - F(31));
        FS(0, F(0) - F(31));
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    }
    R(3) = 1;
}

/* 0x80A9D0D0: (by use) calls fn_801625B0, fn_801625D0 */
static void sb_fD0D0(GM_CTX) {
    I2_FN(0x80A9D0D0u);
    NV_R(30, R(3));
    BL(0x80A9D0ECu, hle_fn_801625B0);
    NV_R(31, 1);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + FB_PROF_NAME);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 147);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1488);
            R(4) = gm_u32(R(3) + 1540);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(31) << s_; }
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1320);
                R(0) = R(0) | R(4);
                gm_set_u32(R(30) + 1320, R(0));
            } else {
                R(0) = gm_u32(R(30) + 1320);
                R(0) = R(0) & ~R(4);
                gm_set_u32(R(30) + 1320, R(0));
            }
        }
        BL(0x80A9D134u, hle_fn_801625D0);
    }
}

/* 0x80A9D160: (by use) no calls */
static void sb_fD160(GM_CTX) {
    R(0) = gm_u32(R(3) + 1316);
    R(4) = 0;
    R(5) = 1;
    ctx->ctr = R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = gm_u32(R(3) + 1320);
            R(0) = R(0) &R(5);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(4) + 1;
            }
            R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = R(4);
}

/* 0x80A9D1A0: (by use) calls fn_801625B0, fn_801625D0 */
static void sb_fD1A0(GM_CTX) {
    I2_FN(0x80A9D1A0u);
    NV_R(30, R(3));
    BL(0x80A9D1BCu, hle_fn_801625B0);
    NV_R(31, 1);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + FB_PROF_NAME);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 147);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(3) + 1540);
                R(6) = 0;
                R(5) = gm_u32(R(30) + 1316);
                R(7) = R(4) + 1;
                R(0) = R(5) - R(7);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(5));
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(4) = gm_u32(R(30) + 1320);
                        { uint32_t s_ = R(7) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                        R(0) = R(4) &R(0);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(6) = R(6) + 1;
                        }
                        R(7) = R(7) + 1;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
                gm_set_u32(R(3) + 1544, R(6));
            }
        }
        BL(0x80A9D224u, hle_fn_801625D0);
    }
}

/* 0x80A9D250: (by use) no calls */
static void sb_fD250(GM_CTX) {
    R(5) = -2048;
    R(4) = 0;
    R(0) = -1024;
    gm_set_u16(R(3) + 0, R(5));
    gm_set_u16(R(3) + 2, R(4));
    gm_set_u16(R(3) + 4, R(0));
}

/* 0x80A9D270: Normal_VsEnHitCheck (vtable + 0xF4) */
static void sb_Normal_VsEnHitCheck(GM_CTX) {
    int skip_80A9D2A8 = 0;
    R(0) = gm_u8(R(3) + 840);
    LFS(2, R(4) + 92);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, SB_RO_431C);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) skip_80A9D2A8 = 1;
    }
    if (!skip_80A9D2A8) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) return;
        R(4) = 0x80AD0000u;
        LFS(0, SB_RO_431C);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) return;
    }
    R(4) = 0x80AD0000u;
    LFS(1, SB_RO_431C);
    cr_fcmp(ctx, 0, F(2), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = rotl32(R(0), 3) & 0x1u;
    cr_fcmp(ctx, 0, F(0), F(1));
    R(0) = cntlzw(R(0));
    R(4) = rotl32(R(0), 27) & 0xFFu;
    gm_set_u8(R(3) + 840, R(4));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0xFFu;
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 2)) return;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A9D300: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void sb_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A9D300u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80A9D32Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80A9D344u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x80A9D360: hitCallback_Star (vtable + 0x100) */
static void sb_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A9D360u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    LFS(0, SB_RO_4338);
    NV_R(30, R(3));
    LFS(1, R(4) + 148);
    LFS(2, R(4) + 144);
    R(4) = sp + 16;
    NV_R(31, gm_u32(R(5) + 4));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A9D3A8u, hle_fn_800954D0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9D3BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (uint32_t)(int8_t)R(3);
    R(3) = R(31);
    R(5) = 0;
    BL(0x80A9D3CCu, hle_fn_80065B80);
    R(3) = R(31);
    BL(0x80A9D3D4u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(5) = R(3);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A9D3E4u, hle_fn_3_FB470);
    R(3) = 1;
}

/* 0x80A9D400: hitCallback_Fire (vtable + 0x130) */
static void sb_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A9D400u);
    gptr sp = gm_frame_sp;
    NV_R(30, gm_u32(R(5) + 4));
    R(6) = 0x80AD0000u;
    LFS(0, SB_RO_431C);
    NV_R(27, R(3));
    LFS(1, R(30) + AC_SPEED_X);
    NV_R(31, R(5));
    NV_R(28, gm_u32(R(4) + 24));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    LFS(1, R(4) + 148);
    LFS(2, R(4) + 144);
    R(4) = 0x80AD0000u;
    LFS(0, SB_RO_4338);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    STFS(sp + 8, 2);
    NV_R(29, rotl32(R(0), 27) & 0xFFu);
    R(4) = sp + 16;
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A9D474u, hle_fn_800954D0);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9D488u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(27) + AC_POS_X);
    R(3) = 0x80430000u;
    STFS(sp + 28, 0);
    R(5) = R(29);
    R(3) = gm_u32(D_80429D40);
    R(4) = sp + 28;
    LFS(0, R(31) + 148);
    R(6) = 1;
    STFS(sp + 32, 0);
    R(7) = 0;
    LFS(0, R(27) + AC_POS_Z);
    STFS(sp + 36, 0);
    BL(0x80A9D4BCu, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(27) + 1296;
        BL(0x80A9D4CCu, hle_getDamageScore__10dEnCombo_cCFv);
        R(5) = R(3);
        R(3) = R(27);
        R(4) = R(30);
        BL(0x80A9D4DCu, hle_fn_3_FB470);
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80430000u;
        R(3) = R(30);
        NV_R(29, gm_u32(D_8042A050));
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9D4FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(27) + 1296;
        NV_R(31, (uint32_t)(int8_t)R(0));
        BL(0x80A9D50Cu, hle_getDamageScore__10dEnCombo_cCFv);
        R(5) = 0x80430000u;
        R(4) = 0x80430000u;
        LFS(1, D_8042CC88);
        R(5) = R(3);
        LFS(2, D_8042CC8C);
        R(3) = R(29);
        R(4) = R(27);
        R(6) = R(31);
        BL(0x80A9D530u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        R(3) = R(27);
        R(4) = R(30);
        R(5) = R(28);
        BL(0x80A9D540u, hle_fn_3_FB580);
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(27);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SB_BSS_AD58;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9D55Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80A9D580: hitCallback_YoshiFire (vtable + 0x13C) */
static void sb_hitCallback_YoshiFire(GM_CTX) {
    I2_FN(0x80A9D580u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(5) = 0x80AD0000u;
    LFS(0, SB_RO_431C);
    LFS(1, R(31) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(4) = R(28);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = sp + 28;
    R(0) = cntlzw(R(0));
    NV_R(30, rotl32(R(0), 27) & 0xFFu);
    BL(0x80A9D5D8u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    R(5) = R(30);
    R(3) = gm_u32(D_80429D40);
    R(4) = sp + 28;
    R(6) = 1;
    R(7) = 0;
    BL(0x80A9D5F4u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9D608u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + 148);
    R(4) = 0x80AD0000u;
    LFS(2, R(29) + 144);
    R(3) = R(28);
    LFS(0, SB_RO_4338);
    R(4) = sp + 16;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A9D638u, hle_fn_800954D0);
    R(4) = gm_u32(R(31) + 308);
    R(3) = R(31);
    R(5) = 0;
    BL(0x80A9D648u, hle_fn_80065B80);
    R(3) = gm_u32(R(31) + 308);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 308, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 8;
        gm_set_u32(R(31) + 308, R(0));
    }
    R(5) = gm_u32(R(31) + 308);
    R(3) = R(28);
    R(4) = R(31);
    BL(0x80A9D674u, hle_fn_3_FB470);
    R(3) = 1;
}

/* 0x80A9D6A0: hitCallback_Shell (vtable + 0x12C) */
static void sb_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A9D6A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u32(R(5) + 4));
    NV_R(25, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(26, R(4));
    LFS(0, R(3) + 208);
    NV_R(27, R(5));
    LFS(3, R(29) + AC_POS_X);
    LFS(2, R(29) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A9D6E0u, hle_fn_80064A30);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9D6F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(5) = 0x80AD0000u;
    LFS(1, R(26) + 148);
    R(3) = R(25);
    LFS(2, R(26) + 144);
    R(4) = sp + 24;
    LFS(0, SB_RO_4338);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80A9D728u, hle_fn_800954D0);
    cr_cmp_u(ctx, 0, R(31), 0x4u);
    NV_R(28, -1);
    if (CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(29) + 308);
        R(3) = R(29);
        R(5) = 0;
        BL(0x80A9D744u, hle_fn_80065B80);
        R(3) = gm_u32(R(29) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 308, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 8;
            gm_set_u32(R(29) + 308, R(0));
        }
        NV_R(28, gm_u32(R(29) + 308));
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(D_80429D5C));
        R(4) = R(25) + 172;
        BL(0x80A9D77Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x80A9D790u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(5) = 0x80430000u;
        LFS(1, D_8042CC88);
        LFS(2, D_8042CC8C);
        R(4) = R(25);
        R(3) = gm_u32(D_8042A050);
        R(5) = R(28);
        R(6) = R(31);
        BL(0x80A9D7C0u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    }
    R(5) = gm_u32(R(26) + 24);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(25);
        R(4) = R(29);
        R(5) = -1;
        BL(0x80A9D7DCu, hle_fn_3_FB470);
    } else {
        R(4) = gm_u32(R(27) + 4);
        R(3) = R(25);
        BL(0x80A9D7ECu, hle_fn_3_FB580);
        R(12) = gm_u32(R(25) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(25);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SB_BSS_AD58;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9D808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x80A9D830: hitCallback_Spin (vtable + 0x10C) */
static void sb_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80A9D840: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void sb_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A9D840u);
    gptr sp = gm_frame_sp;
    int skip_80A9D8E8 = 0;
    int skip_80A9D8EC = 0;
    NV_R(30, SB_RO_42A0);
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9D880u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(28) + R(0);
    R(0) = gm_u16(R(3) + 1284);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        NV_R(31, 16);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9D8BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(28) + R(0);
        gm_set_u16(R(3) + 1284, R(31));
        LFS(1, R(29) + AC_POS_X);
        LFS(0, R(28) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) skip_80A9D8E8 = 1;
        if (!skip_80A9D8E8) {
            LFS(2, SB_RO_433C);
            skip_80A9D8EC = 1;
        }
    }
    if (!skip_80A9D8E8 && !skip_80A9D8EC) {
        R(3) = 1;
        return;
    }
    if (!skip_80A9D8EC) {
        LFS(2, SB_RO_4340);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(4) = 1;
    LFS(1, SB_RO_4344);
    R(12) = gm_u32(R(12) + 1020);
    R(5) = 0;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9D910u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(28) + 172;
    BL(0x80A9D924u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 353;
    R(6) = 0;
    BL(0x80A9D938u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = 1;
}

/* 0x80A9D960: hitCallback_Ice (vtable + 0x134) */
static void sb_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A9D960u);
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(31) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    NV_R(30, rotl32(R(0), 27) & 0xFFu);
    BL(0x80A9D9A8u, hle_fn_3_FA390);
    R(3) = R(28);
    BL(0x80A9D9B0u, hle_fn_801625B0);
    NV_R(29, R(3));
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(29) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = R(30);
                BL(0x80A9D9DCu, hle_fn_3_FD190);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9D9F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                gm_set_u8(R(29) + 909, R(0));
            }
        }
        R(3) = R(29);
        BL(0x80A9DA00u, hle_fn_801625D0);
        NV_R(29, R(3));
    }
    R(3) = gm_u32(R(28) + 288);
    R(0) = 1;
    gm_set_u8(R(28) + 912, R(0));
    R(4) = 0x80B20000u;
    R(0) = R(3) & 0xFFFFFFEFu;
    R(3) = R(28);
    gm_set_u32(R(28) + 288, R(0));
    R(4) = SB_BSS_AE18;
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9DA3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A9DA60: (by use) no calls */
static void sb_fDA60(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    { uint32_t a_ = R(4); R(4) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(4) < a_; }
    CR0(ctx, R(4));
    R(5) = 1;
    R(6) = 0;
    R(0) = R(4) + 1;
    { uint32_t s_ = R(4) & 63; R(5) = s_ > 31 ? 0 : R(5) << s_; }
    ctx->ctr = R(0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(3) + 1320);
            R(0) = R(0) &R(5);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(6) = R(6) + 1;
            }
            { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (uint32_t)(v_ >> 1); }
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = R(6);
}

/* 0x80A9DAB0: (by use) no calls */
static void sb_fDAB0(GM_CTX) {
    R(6) = gm_u32(R(3) + 1316);
    R(0) = R(6) - 1;
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    R(4) = R(4) + 1;
    R(5) = 1;
    R(0) = R(6) - R(4);
    R(7) = 0;
    { uint32_t s_ = R(4) & 63; R(5) = s_ > 31 ? 0 : R(5) << s_; }
    ctx->ctr = R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(6));
    if (CR_BIT(ctx, 0)) {
        for (;;) {
            R(0) = gm_u32(R(3) + 1320);
            R(0) = R(0) &R(5);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(7) = R(7) + 1;
            }
            R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = R(7);
}

/* 0x80A9DB10: (by use) calls abs */
static void sb_fDB10(GM_CTX) {
    I2_FN(0x80A9DB10u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(3) + 1316);
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = -1;
            return;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(3) + 1316);
        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = -1;
            return;
        }
    }
    R(0) = 1;
    R(3) = R(4) - R(5);
    { uint32_t s_ = R(5) & 63; R(31) = s_ > 31 ? 0 : R(0) << s_; }
    BL(0x80A9DB80u, abs_802DE514);
    cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(30));
    R(4) = 0;
    if (!CR_BIT(ctx, 0)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        if (CR_BIT(ctx, 1)) {
            for (;;) {
                R(0) = gm_u32(R(28) + 1320);
                R(0) = R(0) &R(31);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(4) + 1;
                }
                NV_R(31, rotl32(R(31), 1) & 0xFFFFFFFEu);
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    } else {
        { uint32_t a_ = R(3); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        if (CR_BIT(ctx, 1)) {
            for (;;) {
                R(0) = gm_u32(R(28) + 1320);
                R(0) = R(0) &R(31);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(4) + 1;
                }
                { int32_t v_ = (int32_t)R(31); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(31) = (uint32_t)(v_ >> 1); }
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(3) = R(4);
}

/* 0x80A9DC00: vf88 (vtable + 0x88) (dEn_c's slot: _vf88) */
static void sb_vf88(GM_CTX) {
    I2_FN(0x80A9DC00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9DC30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_BSS_AD98;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9DC48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A9DC60u, hle_fn_801625B0);
        R(4) = 0x80AD0000u;
        LFS(31, SB_RO_4348);
        for (;;) {                                  /* (entered at its test) */
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(0) = gm_u16(R(3) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0x93u);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    STFS(R(3) + AC_SCALE_X, 31);
                    STFS(R(3) + AC_SCALE_Y, 31);
                    STFS(sp + 8, 31);
                    STFS(sp + 12, 31);
                    STFS(sp + 16, 31);
                    STFS(R(3) + AC_SCALE_Z, 31);
                }
            }
            BL(0x80A9DC9Cu, hle_fn_801625D0);
        }
    }
}

/* 0x80A9DCC0: eatIn (vtable + 0x80) (dEn_c's slot: eatIn) */
static void sb_eatIn(GM_CTX) {
    R(0) = gm_u8(R(3) + 1332);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        hle_fn_3_FAF10(ctx, base); return;
    }
    hle_fn_3_FB0D0(ctx, base); return;
}

/* 0x80A9DCE0: (by use) calls fn_801625B0, fn_8008C4C0, fn_801625D0; 5 calls to the row's own; 1 virtual / pointer call */
static void sb_fDCE0(GM_CTX) {
    I2_FN(0x80A9DCE0u);
    gptr sp = gm_frame_sp;
    R(0) = -1;
    gm_set_u32(R(3) + 1344, R(0));
    NV_R(31, R(3));
    NV_R(29, R(4));
    BL(0x80A9DD08u, hle_fn_801625B0);
    R(4) = 0x10000u;
    NV_R(28, R(3));
    NV_R(30, R(4) - 32768);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(28) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(28) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28) + 328;
                R(4) = R(30) & 0xFFFFu;
                BL(0x80A9DD3Cu, fn_8008C4C0);
                R(0) = R(3) & 0xFFFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(28) + 1540);
                    gm_set_u32(R(31) + 1344, R(0));
                    break;
                }
            }
        }
        R(3) = R(28);
        BL(0x80A9DD58u, hle_fn_801625D0);
        NV_R(28, R(3));
    }
    R(0) = gm_u32(R(31) + 1344);
    R(3) = 0;
    gm_set_u32(R(31) + 872, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(31) + 876, R(3));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(31);
        BL(0x80A9DD84u, hle_fn_3_FA390);
        R(4) = gm_u32(R(31) + 1344);
        NV_R(28, R(3));
        R(3) = R(31);
        BL(0x80A9DD94u, hle_fn_3_FAC90);
        R(4) = gm_u32(R(31) + 1344);
        NV_R(30, R(3));
        R(3) = R(31);
        BL(0x80A9DDA4u, hle_fn_3_FACE0);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(3));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(30);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 6);
        R(0) = 0;
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(3) - 5;
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(0) = R(0) - R(3);
        }
        { uint32_t a_ = R(0); R(30) = 0xCu - a_; ctx->xer_ca = 0xCu >= a_; }
        NV_R(27, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x80A9DDD8u, hle_fn_801625B0);
            NV_R(26, R(3));
            for (;;) {                                  /* (entered at its test) */
                cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = gm_u16(R(26) + FB_PROF_NAME);
                cr_cmp_u(ctx, 0, R(0), 0x93u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(26) + 1540);
                    cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(26) + 1488);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = gm_u32(R(31) + 1344);
                            R(3) = R(31);
                            R(4) = R(27);
                            BL(0x80A9DE14u, hle_fn_3_FAD40);
                            R(0) = R(3);
                            R(3) = R(26);
                            R(5) = (uint32_t)((int32_t)R(30) * (int32_t)R(0));
                            R(4) = R(29);
                            R(5) = R(5) + 1;
                            BL(0x80A9DE2Cu, hle_fn_3_FD580);
                        }
                    }
                }
                R(3) = R(26);
                BL(0x80A9DE34u, hle_fn_801625D0);
                NV_R(26, R(3));
            }
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 9);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 1);
        gm_set_u32(R(31) + 1340, R(28));
        if (!CR_BIT(ctx, 0)) {
            gm_set_u32(R(29) + 5480, R(28));
        }
        R(0) = 1;
        gm_set_u32(R(31) + 892, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = SB_BSS_AD98;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9DE80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 32;
}

/* 0x80A9DEA0: (by use) calls fn_801625B0, fn_8008C4C0, fn_8014ED90, fn_801625D0; 3 calls to the row's own; 2 virtual / pointer calls */
static void sb_fDEA0(GM_CTX) {
    I2_FN(0x80A9DEA0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80AD0000u);
    NV_R(30, R(3));
    NV_R(27, R(4));
    NV_R(31, -1);
    NV_R(28, SB_RO_42A0);
    BL(0x80A9DEE4u, hle_fn_801625B0);
    R(4) = 0x10000u;
    NV_R(26, R(3));
    NV_R(29, R(4) - 32768);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(26) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(26) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26) + 328;
                R(4) = R(29) & 0xFFFFu;
                BL(0x80A9DF18u, fn_8008C4C0);
                R(0) = R(3) & 0xFFFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(26) + FB_VTABLE);
                    R(3) = R(26);
                    R(4) = R(27);
                    NV_R(31, gm_u32(R(26) + 1540));
                    R(12) = gm_u32(R(12) + 128);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A9DF3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = R(27);
                    R(4) = R(26);
                    BL(0x80A9DF48u, hle_fn_8014ED90);
                    break;
                }
            }
        }
        R(3) = R(26);
        BL(0x80A9DF54u, hle_fn_801625D0);
        NV_R(26, R(3));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(0) = 0;
    gm_set_u32(R(30) + 872, R(0));
    gm_set_u8(R(30) + 876, R(0));
    if (!CR_BIT(ctx, 0)) {
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(27);
            R(5) = -1;
            BL(0x80A9DF88u, hle_fn_3_FB470);
        } else {
            R(3) = R(30);
            BL(0x80A9DF94u, hle_fn_801625B0);
            { uint32_t ea_ = SB_RO_4330; FU(29) = ld64(base, ea_); }
            NV_R(26, R(3));
            LFS(30, SB_RO_434C);
            NV_R(29, 0x43300000u);
            LFS(31, SB_RO_433C);
            for (;;) {                                  /* (entered at its test) */
                cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = gm_u16(R(26) + FB_PROF_NAME);
                cr_cmp_u(ctx, 0, R(0), 0x93u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(26) + 1488);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(26) + 1540);
                        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(3));
                        if (CR_BIT(ctx, 1)) {
                            R(5) = 1;
                            R(4) = -1;
                            R(6) = 0;
                            ctx->ctr = R(31);
                            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                            if (CR_BIT(ctx, 1)) {
                                for (;;) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(3));
                                    if (CR_BIT(ctx, 1)) break;
                                    R(0) = gm_u32(R(30) + 1320);
                                    R(0) = R(0) &R(5);
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(4) = R(4) + 1;
                                    }
                                    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (!(ctx->ctr != 0)) break;
                                    GM_LOOP();
                                }
                            }
                            R(3) = R(31) - R(3);
                            gm_set_u32(sp + 8, R(29));
                            R(0) = R(3) - 1;
                            R(0) = R(0) ^ 0x80000000u;
                            gm_set_u32(sp + 12, R(0));
                            R(3) = R(26);
                            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                            FS(0, F(0) - F(29));
                            FS(0, F(30) * F(0));
                            FS(1, F(31) + F(0));
                            BL(0x80A9E038u, hle_fn_3_FD410);
                        } else {
                            if (CR_BIT(ctx, 0)) {
                                LFS(1, SB_RO_431C);
                                R(3) = R(26);
                                R(4) = -1;
                                BL(0x80A9E050u, hle_fn_3_FD410);
                            }
                        }
                    }
                }
                R(3) = R(26);
                BL(0x80A9E058u, hle_fn_801625D0);
                NV_R(26, R(3));
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = SB_BSS_AD58;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A9E080u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A9E0B0: setDeathInfo_Quake (vtable + 0x144) */
static void sb_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x80A9E0B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, R(4));
    NV_R(29, SB_RO_42A0);
    BL(0x80A9E0E4u, hle_fn_3_FA390);
    R(3) = R(3) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 60, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    { uint32_t ea_ = SB_RO_4330; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 56, R(0));
    LFS(2, R(31) + AC_POS_X);
    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
    STFS(sp + 8, 2);
    FS(3, F(0) - F(1));
    LFS(2, SB_RO_4370);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, SB_RO_4338);
    FS(2, F(2) * F(3));
    STFS(sp + 16, 0);
    LFS(31, SB_RO_431C);
    FS(0, F(1) + F(2));
    STFS(sp + 12, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = sp + 8;
        BL(0x80A9E138u, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = sp + 8;
            BL(0x80A9E14Cu, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
        }
    }
    NV_R(30, 0x80430000u);
    R(5) = R(31) + 172;
    R(3) = gm_u32(D_80429F10);
    R(4) = gm_u32(R(3) + 340);
    BL(0x80A9E160u, breakdownSE__11dEnemyMng_cFiRC7mVec3_c_800A7C60);
    R(3) = gm_u32(D_80429F10);
    R(4) = 0;
    BL(0x80A9E16Cu, incQuakeComboCount__11dEnemyMng_cFi_800A7C00);
    R(4) = gm_u32(D_80429F10);
    R(3) = R(31) + 1296;
    R(4) = gm_u32(R(4) + 340);
    BL(0x80A9E17Cu, getQuakeScore__10dEnCombo_cCFi_8009F6F0);
    R(11) = SB_RO_4350;
    R(4) = gm_u32(SB_RO_4350);
    R(0) = gm_u32(SB_RO_436C);
    R(7) = 0x80430000u;
    gm_set_u32(sp + 24, R(4));
    R(6) = 0x80430000u;
    R(9) = gm_u32(SB_RO_4360);
    R(4) = 1;
    R(8) = gm_u32(SB_RO_4368);
    gm_set_u32(sp + 52, R(0));
    R(5) = gm_u8(R(31) + 840);
    R(0) = gm_u32(SB_RO_435C);
    R(12) = gm_u32(SB_RO_4354);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 36, R(0));
    LFS(2, sp + 24);
    R(0) = gm_u8(sp + 53);
    gm_set_u32(sp + 28, R(12));
    R(10) = gm_u32(SB_RO_4358);
    gm_set_u32(sp + 32, R(10));
    gm_set_u8(R(31) + 1074, R(4));
    STFS(R(31) + 1044, 2);
    STFS(R(31) + 1048, 31);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(9));
    gm_set_u32(R(31) + 1064, R(3));
    gm_set_u32(R(31) + 1068, R(8));
    gm_set_u8(R(31) + 1072, R(5));
    gm_set_u8(R(31) + 1073, R(0));
    STFS(sp + 28, 31);
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 48, R(8));
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u32(sp + 44, R(3));
    gm_set_u8(sp + 52, R(5));
}

/* 0x80A9E240: (by use) calls fn_80064A30; 1 virtual / pointer call */
static void sb_fE240(GM_CTX) {
    I2_FN(0x80A9E240u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    LFS(3, R(4) + AC_POS_X);
    LFS(2, R(4) + 208);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80A9E284u, hle_fn_80064A30);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    NV_R(31, R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9E29Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(10) = gm_u8(R(3) + 0);
    R(9) = 0x80AD0000u;
    { uint32_t ea_ = SB_RO_4378; R(3) = gm_u32(ea_); R(9) = ea_; }
    R(0) = 1;
    gm_set_u32(sp + 8, R(3));
    R(8) = gm_u32(R(9) + 4);
    R(7) = gm_u32(R(9) + 8);
    R(5) = gm_u32(R(9) + 16);
    R(4) = gm_u32(R(9) + 24);
    R(6) = gm_u32(R(9) + 12);
    gm_set_u32(sp + 12, R(8));
    R(3) = gm_u32(R(9) + 28);
    gm_set_u32(sp + 36, R(3));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(7));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(6));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u8(R(28) + 1074, R(0));
    STFS(R(28) + 1044, 3);
    STFS(R(28) + 1048, 2);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(5));
    gm_set_u32(R(28) + 1064, R(30));
    gm_set_u32(R(28) + 1068, R(4));
    gm_set_u8(R(28) + 1072, R(31));
    gm_set_u8(R(28) + 1073, R(10));
    gm_set_u8(sp + 36, R(31));
    gm_set_u32(sp + 28, R(30));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 32, R(4));
    gm_set_u8(sp + 37, R(10));
}

/* 0x80A9E350: (by use) calls fn_80064A30, fn_801625B0, fn_801625D0; 3 calls to the row's own */
static void sb_fE350(GM_CTX) {
    I2_FN(0x80A9E350u);
    gptr sp = gm_frame_sp;
    LFS(3, R(4) + AC_POS_X);
    NV_R(30, 0x80AD0000u);
    LFS(2, R(4) + 208);
    NV_R(26, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(27, R(5));
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    NV_R(30, SB_RO_42A0);
    FS(1, F(1) + F(0));
    BL(0x80A9E3A8u, hle_fn_80064A30);
    NV_R(29, R(3) & 0xFFu);
    R(3) = R(26);
    BL(0x80A9E3B4u, hle_fn_801625B0);
    { uint32_t ea_ = SB_RO_4330; FU(29) = ld64(base, ea_); }
    NV_R(28, R(3));
    LFS(30, SB_RO_434C);
    NV_R(31, 0x43300000u);
    LFS(31, SB_RO_433C);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(28) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(28) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(28) + 1540);
                cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(3));
                if (CR_BIT(ctx, 1)) {
                    R(5) = 1;
                    R(4) = -1;
                    R(6) = 0;
                    ctx->ctr = R(27);
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                    if (CR_BIT(ctx, 1)) {
                        for (;;) {
                            cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(3));
                            if (CR_BIT(ctx, 1)) break;
                            R(0) = gm_u32(R(26) + 1320);
                            R(0) = R(0) &R(5);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = R(4) + 1;
                            }
                            R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                            R(6) = R(6) + 1;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                    }
                    R(3) = R(27) - R(3);
                    gm_set_u32(sp + 8, R(31));
                    R(0) = R(3) - 1;
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    R(3) = R(28);
                    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) - F(29));
                    FS(0, F(30) * F(0));
                    FS(1, F(31) + F(0));
                    BL(0x80A9E458u, hle_fn_3_FD410);
                } else {
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, SB_RO_431C);
                        R(3) = R(28);
                        R(4) = -1;
                        BL(0x80A9E470u, hle_fn_3_FD410);
                    } else {
                        R(3) = R(28);
                        R(4) = R(29);
                        BL(0x80A9E480u, hle_fn_3_FD460);
                    }
                }
            }
        }
        R(3) = R(28);
        BL(0x80A9E488u, hle_fn_801625D0);
        NV_R(28, R(3));
    }
    R(11) = sp + 48;
}

/* 0x80A9E4D0: (by use) calls fn_801625B0, fn_801625D0; 2 virtual / pointer calls */
static void sb_fE4D0(GM_CTX) {
    I2_FN(0x80A9E4D0u);
    BL(0x80A9E4E8u, hle_fn_801625B0);
    NV_R(30, R(3));
    NV_R(31, 0x80B20000u);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(30) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9E520u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = SB_BSS_AFA8;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9E534u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
            }
        }
        R(3) = R(30);
        BL(0x80A9E554u, hle_fn_801625D0);
        NV_R(30, R(3));
    }
    R(3) = 1;
}

/* 0x80A9E580: (by use) calls fn_801625B0, fn_801625D0 */
static void sb_fE580(GM_CTX) {
    I2_FN(0x80A9E580u);
    BL(0x80A9E590u, hle_fn_801625B0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        BL(0x80A9E5ACu, hle_fn_801625D0);
    }
    R(3) = 1;
}

/* 0x80A9E5D0: (by use) calls fn_801625B0, fn_801625D0 */
static void sb_fE5D0(GM_CTX) {
    I2_FN(0x80A9E5D0u);
    BL(0x80A9E5E4u, hle_fn_801625B0);
    NV_R(31, 1);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 1476, R(31));
        }
        BL(0x80A9E600u, hle_fn_801625D0);
    }
}

/* 0x80A9E620: (by use) calls fn_801625B0, fn_801625D0 */
static void sb_fE620(GM_CTX) {
    I2_FN(0x80A9E620u);
    BL(0x80A9E638u, hle_fn_801625B0);
    NV_R(30, 24);
    NV_R(31, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 1548, R(30));
            gm_set_u32(R(3) + 1552, R(30));
            gm_set_u32(R(3) + 1556, R(31));
        }
        BL(0x80A9E660u, hle_fn_801625D0);
    }
}

/* 0x80A9E680: (by use) calls fn_801625B0, fn_801625D0 */
static void sb_fE680(GM_CTX) {
    I2_FN(0x80A9E680u);
    BL(0x80A9E698u, hle_fn_801625B0);
    NV_R(30, 24);
    NV_R(31, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 1548, R(30));
            gm_set_u32(R(3) + 1552, R(30));
            gm_set_u32(R(3) + 1556, R(31));
        }
        BL(0x80A9E6C0u, hle_fn_801625D0);
    }
}

/* 0x80A9E6E0: removeMyActivePhysics (vtable + 0x98) (dEn_c's slot: removeMyActivePhysics) */
static void sb_removeMyActivePhysics(GM_CTX) {
    I2_FN(0x80A9E6E0u);
    BL(0x80A9E6F4u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(31) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 152);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9E728u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = R(31);
        BL(0x80A9E730u, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x80A9E750: addMyActivePhysics (vtable + 0x9C) (dEn_c's slot: addMyActivePhysics) */
static void sb_addMyActivePhysics(GM_CTX) {
    I2_FN(0x80A9E750u);
    BL(0x80A9E764u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(31) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 156);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9E798u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = R(31);
        BL(0x80A9E7A0u, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x80A9E7C0: (by use) 1 call to the row's own; 2 virtual / pointer calls */
static void sb_fE7C0(GM_CTX) {
    I2_FN(0x80A9E7C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, SB_RO_42A0);
    NV_R(29, R(3));
    BL(0x80A9E7E8u, hle_fn_3_FA390);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(3) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 36, R(3));
        R(4) = 0x80B00000u;
        { uint32_t ea_ = SB_RO_4330; FU(3) = ld64(base, ea_); }
        R(3) = R(29) + 1748;
        gm_set_u32(sp + 32, R(0));
        R(4) = SB_DATA_796C;
        LFS(2, SB_RO_4370);
        R(6) = sp + 20;
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        R(5) = 0;
        LFS(1, R(29) + AC_POS_Y);
        R(7) = 0;
        FS(3, F(0) - F(3));
        LFS(4, R(29) + AC_POS_X);
        LFS(0, SB_RO_4338);
        R(8) = 0;
        STFS(sp + 28, 0);
        FS(2, F(2) * F(3));
        STFS(sp + 20, 4);
        FS(0, F(1) + F(2));
        STFS(sp + 24, 0);
        R(12) = gm_u32(R(29) + 1748);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9E860u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(4) = SB_RO_43B8;
        LFS(0, SB_RO_4320);
        R(3) = R(29) + 1748;
        LFS(1, R(4) + R(0));
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        R(5) = 0;
        R(6) = 3;
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(12) = gm_u32(R(29) + 1748);
        R(12) = gm_u32(R(12) + 116);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9E89Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A9E8C0: initializeState_Move (daEnSanbo_c::StateID_Move) */
static void sb_initializeState_Move(GM_CTX) {
    I2_FN(0x80A9E8C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, SB_RO_42A0);
    NV_R(30, R(3));
    BL(0x80A9E8E4u, hle_fn_3_FA390);
    R(6) = R(3) - 1;
    LFS(5, SB_RO_431C);
    R(4) = 0x43300000u;
    gm_set_u32(sp + 16, R(4));
    R(0) = R(6) ^ 0x80000000u;
    R(5) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    R(3) = 0x10000u;
    { uint32_t ea_ = SB_RO_4330; FU(4) = ld64(base, ea_); }
    R(0) = R(3) - 32768;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(7) = rotl32(R(6), 3) & 0xFFFFFFF8u;
    LFS(2, SB_RO_4314);
    R(10) = 193;
    FS(3, F(0) - F(4));
    gm_set_u32(sp + 8, R(4));
    R(8) = 16384;
    LFS(1, SB_RO_43E4);
    LFS(0, SB_RO_43E0);
    R(6) = SB_RO_42C0;
    FS(2, F(2) * F(3));
    gm_set_u32(sp + 12, R(5));
    R(3) = gm_u8(R(30) + 840);
    R(4) = R(30);
    LFS(3, SB_RO_4370);
    FS(1, F(1) + F(2));
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(6) + R(7);
    STFS(R(30) + AC_SPEED_Y, 5);
    FS(0, F(0) * F(1));
    FS(2, F(2) - F(4));
    LFS(6, R(5) + R(3));
    STFS(R(30) + AC_SPEED_X, 6);
    R(3) = R(30) + 492;
    FU(0) = fctiw_bits(F(0), 1);
    FS(1, F(3) * F(2));
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(5) = SB_RO_42B0;
    R(7) = R(30) + 1420;
    R(6) = 0;
    R(9) = gm_u32(sp + 28);
    STFS(R(30) + AC_SPEED_Z, 5);
    STFS(R(30) + 208, 5);
    STFS(R(30) + 212, 1);
    STFS(R(30) + 216, 5);
    gm_set_u32(R(30) + 1420, R(10));
    gm_set_u32(R(30) + 1424, R(9));
    gm_set_u32(R(30) + 1428, R(8));
    gm_set_u32(R(30) + 1432, R(0));
    BL(0x80A9E9B0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x80A9E9D0: finalizeState_Move (daEnSanbo_c::StateID_Move) */
static void sb_finalizeState_Move(GM_CTX) {
}

/* 0x80A9E9E0: executeState_Move (daEnSanbo_c::StateID_Move) */
static void sb_executeState_Move(GM_CTX) {
    I2_FN(0x80A9E9E0u);
    gptr sp = gm_frame_sp;
    int skip_80A9EA80 = 0;
    int skip_80A9EAA4 = 0;
    NV_R(30, R(3));
    BL(0x80A9E9FCu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A9EA04u, hle_HandleYSpeed);
    R(3) = R(30) + 492;
    NV_R(31, 0);
    BL(0x80A9EA10u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        BL(0x80A9EA20u, getFootAttr__5dBc_cFv_80070720);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) skip_80A9EA80 = 1;
    }
    if (!skip_80A9EA80) {
        R(3) = 0x80AD0000u;
        R(4) = 0x80B00000u;
        LFS(0, SB_RO_431C);
        R(3) = R(30) + 1436;
        STFS(R(30) + AC_SPEED_Y, 0);
        R(4) = SB_DATA_7984;
        LFS(2, R(30) + AC_POS_Z);
        R(6) = sp + 8;
        LFS(1, R(30) + AC_POS_Y);
        R(5) = 0;
        LFS(0, R(30) + AC_POS_X);
        R(7) = 0;
        STFS(sp + 8, 0);
        R(8) = 0;
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        R(12) = gm_u32(R(30) + 1436);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9EA7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_80A9EAA4 = 1;
    }
    if (!skip_80A9EAA4) {
        LFS(0, R(30) + AC_SPEED_X);
        NV_R(31, 1);
        R(0) = gm_u8(R(30) + 840);
        FU(1) = FU(0) ^ 0x8000000000000000ull;
        LFS(0, R(30) + 184);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, R(0));
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_POS_X, 0);
    }
    R(0) = gm_u8(R(30) + 1332);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u8(R(30) + 877, R(0));
    } else {
        R(0) = 2;
        gm_set_u8(R(30) + 877, R(0));
        R(3) = 1;
        BL(0x80A9EACCu, isBgmAccentSign__6dAudioFUc_8006A200);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_80429F10);
            R(0) = gm_u32(R(3) + 372);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 1)) {
                R(0) = 100;
                gm_set_u32(R(3) + 372, R(0));
            }
            R(0) = 1;
            gm_set_u8(R(30) + 1332, R(0));
            R(3) = R(30);
            BL(0x80A9EB00u, hle_fn_3_FB850);
            R(0) = 3;
            gm_set_u8(R(30) + 877, R(0));
        }
    }
    R(3) = R(30);
    BL(0x80A9EB10u, hle_fn_3_FB9F0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        R(4) = 0;
        BL(0x80A9EB24u, checkWall__5dBc_cFPf_8006FA40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(30) + AC_SPEED_X);
            R(0) = gm_u8(R(30) + 840);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(30) + 840, R(0));
            STFS(R(30) + AC_SPEED_X, 0);
        }
    }
}

/* 0x80A9EB60: initializeState_Damage (daEnSanbo_c::StateID_Damage) */
static void sb_initializeState_Damage(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, SB_RO_431C);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A9EB80: finalizeState_Damage (daEnSanbo_c::StateID_Damage) */
static void sb_finalizeState_Damage(GM_CTX) {
}

/* 0x80A9EB90: executeState_Damage (daEnSanbo_c::StateID_Damage) */
static void sb_executeState_Damage(GM_CTX) {
    I2_FN(0x80A9EB90u);
    int skip_80A9EBE4 = 0;
    NV_R(30, R(3));
    BL(0x80A9EBACu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A9EBB4u, hle_HandleYSpeed);
    R(3) = R(30) + 492;
    BL(0x80A9EBBCu, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        BL(0x80A9EBCCu, getFootAttr__5dBc_cFv_80070720);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) skip_80A9EBE4 = 1;
    }
    if (!skip_80A9EBE4) {
        R(3) = 0x80AD0000u;
        LFS(0, SB_RO_431C);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30);
    BL(0x80A9EBECu, hle_fn_3_FB9F0);
    R(3) = R(30);
    BL(0x80A9EBF4u, hle_fn_3_FB700);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SB_BSS_AD18;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9EC18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80A9EC20u, hle_fn_801625B0);
        NV_R(30, R(3));
        NV_R(31, 0x80B20000u);
        for (;;) {                                  /* (entered at its test) */
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(0) = gm_u16(R(30) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0x93u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1488);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(4) = SB_BSS_AEE8;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A9EC5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            R(3) = R(30);
            BL(0x80A9EC64u, hle_fn_801625D0);
            NV_R(30, R(3));
        }
    }
}

/* 0x80A9EC90: initializeState_Vacume (daEnSanbo_c::StateID_Vacume) */
static void sb_initializeState_Vacume(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, SB_RO_431C);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u8(R(3) + 912, R(0));
}

/* 0x80A9ECB0: finalizeState_Vacume (daEnSanbo_c::StateID_Vacume) */
static void sb_finalizeState_Vacume(GM_CTX) {
}

/* 0x80A9ECC0: executeState_Vacume (daEnSanbo_c::StateID_Vacume) */
static void sb_executeState_Vacume(GM_CTX) {
}

/* 0x80A9ECD0: initializeState_CriticalDie (daEnSanbo_c::StateID_CriticalDie) */
static void sb_initializeState_CriticalDie(GM_CTX) {
    I2_FN(0x80A9ECD0u);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 1064);
    R(6) = gm_u8(R(3) + 1073);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(6) = (uint32_t)(int8_t)R(6);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_u(ctx, 0, R(6), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, D_8042CC88);
            R(3) = gm_u32(D_8042A050);
            R(4) = R(30);
            LFS(2, D_8042CC8C);
            BL(0x80A9ED24u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 50);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(4) = 0x80AD0000u;
                R(6) = 0x80AD0000u;
                LFS(1, SB_RO_431C);
                R(3) = gm_u32(D_8042A050);
                R(4) = R(30);
                LFS(2, SB_RO_43E8);
                BL(0x80A9ED50u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(3) = R(30);
    BL(0x80A9ED58u, hle_fn_801625B0);
    NV_R(31, R(3));
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(31) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1488);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1540);
                R(3) = 1;
                R(4) = 0;
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        R(0) = gm_u32(R(30) + 1320);
                        R(0) = R(0) &R(3);
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = R(4) + 1;
                        }
                        R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
                R(3) = R(31);
                BL(0x80A9EDB0u, hle_fn_3_FD4A0);
            }
        }
        R(3) = R(31);
        BL(0x80A9EDB8u, hle_fn_801625D0);
        NV_R(31, R(3));
    }
}

/* 0x80A9EDE0: finalizeState_CriticalDie (daEnSanbo_c::StateID_CriticalDie) */
static void sb_finalizeState_CriticalDie(GM_CTX) {
}

/* 0x80A9EDF0: executeState_CriticalDie (daEnSanbo_c::StateID_CriticalDie) */
static void sb_executeState_CriticalDie(GM_CTX) {
    I2_FN(0x80A9EDF0u);
    NV_R(31, R(3));
    BL(0x80A9EE08u, hle_fn_3_FB7B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80A9EE1Cu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A9EE30: initializeState_FreezeDie (daEnSanbo_c::StateID_FreezeDie) */
static void sb_initializeState_FreezeDie(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, SB_RO_431C);
    LFS(0, SB_RO_4370);
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 0);
    STFS(R(3) + 216, 1);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A9EE60: finalizeState_FreezeDie (daEnSanbo_c::StateID_FreezeDie) */
static void sb_finalizeState_FreezeDie(GM_CTX) {
}

/* 0x80A9EE70: executeState_FreezeDie (daEnSanbo_c::StateID_FreezeDie) */
static void sb_executeState_FreezeDie(GM_CTX) {
    I2_FN(0x80A9EE70u);
    NV_R(31, R(3));
    BL(0x80A9EE88u, hle_fn_801625B0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u16(R(3) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(0), 0x93u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1540);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(3) + AC_POS_X);
                STFS(R(31) + AC_POS_X, 0);
                LFS(0, R(3) + AC_POS_Y);
                STFS(R(31) + AC_POS_Y, 0);
                LFS(0, R(3) + AC_POS_Z);
                STFS(R(31) + AC_POS_Z, 0);
            }
        }
        BL(0x80A9EEC0u, hle_fn_801625D0);
    }
    R(3) = R(31);
    BL(0x80A9EED0u, hle_fn_3_FB7B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80A9EEE4u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A9EF00: vf25C (vtable + 0x25C) (dEn_c's slot: _vf25C) */
static void sb_vf25C(GM_CTX) {
}

/* 0x80A9EF10: hitCallback_HipAttk (vtable + 0x118) */
static void sb_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80A9EF20: hitCallback_Slip (vtable + 0x104) */
static void sb_hitCallback_Slip(GM_CTX) {
    I2_FN(0x80A9EF20u);
    R(4) = gm_u32(R(5) + 4);
    BL(0x80A9EF34u, fn_80097B90);
    R(3) = 1;
}

/* 0x80A9EF50: dtor (vtable + 0x48) */
static void sb_dtor(GM_CTX) {
    I2_FN(0x80A9EF50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x6D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A9EF94u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A9EFA8u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x59Cu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A9EFC8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A9EFDCu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A9EFE8u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A9EFF8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A9F020: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, sanbo_static_init_9f020: static initialiser of daEnSanbo_c: its state objects Move 0x80B1AD18, Damage 0x80B1AD58, Vacume 0x80B1AD98, CriticalDie 0x80B1ADD8, FreezeDie 0x80B1AE18 (vtable 0x80B07D64, functions from 0x80B07C3C), each named (0x80B07CCC..) and registered for destruction with 0x80A9F4F0, after filling the module's small tables at 0x80B1ACC0..) */
static void sb_staticInit(GM_CTX) {
    I2_FN(0x80A9F020u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, SB_PROFILE);
    R(8) = SB_RO_42A0;
    NV_R(28, SB_BSS_ACC0);
    R(7) = SB_PTMF;
    R(6) = SB_PTMF + 12;
    R(5) = SB_PTMF + 24;
    LFS(28, SB_RO_434C);
    NV_R(27, gm_u32(SB_PTMF));
    NV_R(30, SB_BSS_ACC0);
    LFS(29, SB_RO_43EC);
    R(4) = SB_STR_MOVE;
    LFS(30, SB_RO_43F0);
    R(3) = SB_BSS_AD18;
    LFS(31, SB_RO_43F4);
    LFS(13, SB_RO_43F8);
    LFS(12, SB_RO_43FC);
    LFS(11, SB_RO_4400);
    LFS(10, SB_RO_4404);
    LFS(9, SB_RO_433C);
    LFS(8, SB_RO_4408);
    LFS(7, SB_RO_440C);
    LFS(6, SB_RO_4410);
    LFS(5, SB_RO_4318);
    LFS(4, SB_RO_4414);
    LFS(3, SB_RO_4418);
    LFS(2, SB_RO_441C);
    LFS(1, SB_RO_4420);
    LFS(0, SB_RO_4344);
    R(12) = gm_u32(SB_PTMF + 4);
    R(11) = gm_u32(SB_PTMF + 8);
    R(10) = gm_u32(SB_PTMF + 12);
    R(9) = gm_u32(SB_PTMF + 16);
    R(8) = gm_u32(SB_PTMF + 20);
    R(7) = gm_u32(SB_PTMF + 24);
    R(6) = gm_u32(SB_PTMF + 28);
    R(0) = gm_u32(SB_PTMF + 32);
    STFS(SB_BSS_ACC0, 28);
    STFS(SB_BSS_ACC4, 29);
    STFS(SB_BSS_ACC8, 30);
    STFS(SB_BSS_ACCC, 31);
    STFS(SB_BSS_ACD0, 13);
    STFS(SB_BSS_ACD4, 12);
    STFS(SB_BSS_ACD8, 11);
    STFS(SB_BSS_ACDC, 10);
    STFS(SB_BSS_ACE0, 9);
    STFS(SB_BSS_ACE4, 8);
    STFS(SB_BSS_ACE8, 7);
    STFS(SB_BSS_ACEC, 6);
    STFS(SB_BSS_ACF0, 5);
    STFS(SB_BSS_ACF4, 4);
    STFS(SB_BSS_ACF8, 3);
    STFS(SB_BSS_ACFC, 2);
    STFS(SB_BSS_AD00, 1);
    STFS(SB_BSS_AD04, 0);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A9F160u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = SB_BSS_AD18;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, SB_DATA_7D64);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80AA0000u);
    R(11) = gm_u32(sp + 184);
    R(4) = D_80A9F4F0;
    R(10) = gm_u32(sp + 164);
    R(5) = SB_BSS_AD08;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(SB_BSS_AD18, R(30));
    gm_set_u32(SB_BSS_AD24, R(27));
    gm_set_u32(SB_BSS_AD28, R(12));
    gm_set_u32(SB_BSS_AD2C, R(11));
    gm_set_u32(SB_BSS_AD30, R(10));
    gm_set_u32(SB_BSS_AD34, R(9));
    gm_set_u32(SB_BSS_AD38, R(8));
    gm_set_u32(SB_BSS_AD3C, R(7));
    gm_set_u32(SB_BSS_AD40, R(6));
    gm_set_u32(SB_BSS_AD44, R(0));
    BL(0x80A9F1C8u, __register_global_object_809A2E40);
    R(3) = SB_PTMF + 36;
    R(6) = SB_PTMF + 48;
    R(5) = SB_PTMF + 60;
    NV_R(27, gm_u32(SB_PTMF + 36));
    R(12) = gm_u32(SB_PTMF + 40);
    R(4) = SB_STR_DAMAGE;
    R(11) = gm_u32(SB_PTMF + 44);
    R(3) = SB_BSS_AD58;
    R(10) = gm_u32(SB_PTMF + 48);
    R(9) = gm_u32(SB_PTMF + 52);
    R(8) = gm_u32(SB_PTMF + 56);
    R(7) = gm_u32(SB_PTMF + 60);
    R(6) = gm_u32(SB_PTMF + 64);
    R(0) = gm_u32(SB_PTMF + 68);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A9F228u, hle___ct__12dStateBase_cFPCc);
    R(3) = SB_BSS_AD58;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A9F4F0;
    R(11) = gm_u32(sp + 148);
    R(5) = SB_BSS_AD48;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SB_BSS_AD58, R(30));
    gm_set_u32(SB_BSS_AD64, R(27));
    gm_set_u32(SB_BSS_AD68, R(12));
    gm_set_u32(SB_BSS_AD6C, R(11));
    gm_set_u32(SB_BSS_AD70, R(10));
    gm_set_u32(SB_BSS_AD74, R(9));
    gm_set_u32(SB_BSS_AD78, R(8));
    gm_set_u32(SB_BSS_AD7C, R(7));
    gm_set_u32(SB_BSS_AD80, R(6));
    gm_set_u32(SB_BSS_AD84, R(0));
    BL(0x80A9F284u, __register_global_object_809A2E40);
    R(3) = SB_PTMF + 72;
    R(6) = SB_PTMF + 84;
    R(5) = SB_PTMF + 96;
    NV_R(27, gm_u32(SB_PTMF + 72));
    R(12) = gm_u32(SB_PTMF + 76);
    R(4) = SB_STR_VACUME;
    R(11) = gm_u32(SB_PTMF + 80);
    R(3) = SB_BSS_AD98;
    R(10) = gm_u32(SB_PTMF + 84);
    R(9) = gm_u32(SB_PTMF + 88);
    R(8) = gm_u32(SB_PTMF + 92);
    R(7) = gm_u32(SB_PTMF + 96);
    R(6) = gm_u32(SB_PTMF + 100);
    R(0) = gm_u32(SB_PTMF + 104);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A9F2E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SB_BSS_AD98;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A9F4F0;
    R(11) = gm_u32(sp + 112);
    R(5) = SB_BSS_AD88;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SB_BSS_AD98, R(30));
    gm_set_u32(SB_BSS_ADA4, R(27));
    gm_set_u32(SB_BSS_ADA8, R(12));
    gm_set_u32(SB_BSS_ADAC, R(11));
    gm_set_u32(SB_BSS_ADB0, R(10));
    gm_set_u32(SB_BSS_ADB4, R(9));
    gm_set_u32(SB_BSS_ADB8, R(8));
    gm_set_u32(SB_BSS_ADBC, R(7));
    gm_set_u32(SB_BSS_ADC0, R(6));
    gm_set_u32(SB_BSS_ADC4, R(0));
    BL(0x80A9F340u, __register_global_object_809A2E40);
    R(3) = SB_PTMF + 108;
    R(6) = SB_PTMF + 120;
    R(5) = SB_PTMF + 132;
    NV_R(27, gm_u32(SB_PTMF + 108));
    R(12) = gm_u32(SB_PTMF + 112);
    R(4) = SB_STR_CRITICALDIE;
    R(11) = gm_u32(SB_PTMF + 116);
    R(3) = SB_BSS_ADD8;
    R(10) = gm_u32(SB_PTMF + 120);
    R(9) = gm_u32(SB_PTMF + 124);
    R(8) = gm_u32(SB_PTMF + 128);
    R(7) = gm_u32(SB_PTMF + 132);
    R(6) = gm_u32(SB_PTMF + 136);
    R(0) = gm_u32(SB_PTMF + 140);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A9F3A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SB_BSS_ADD8;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A9F4F0;
    R(11) = gm_u32(sp + 76);
    R(5) = SB_BSS_ADC8;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SB_BSS_ADD8, R(30));
    gm_set_u32(SB_BSS_ADE4, R(27));
    gm_set_u32(SB_BSS_ADE8, R(12));
    gm_set_u32(SB_BSS_ADEC, R(11));
    gm_set_u32(SB_BSS_ADF0, R(10));
    gm_set_u32(SB_BSS_ADF4, R(9));
    gm_set_u32(SB_BSS_ADF8, R(8));
    gm_set_u32(SB_BSS_ADFC, R(7));
    gm_set_u32(SB_BSS_AE00, R(6));
    gm_set_u32(SB_BSS_AE04, R(0));
    BL(0x80A9F3FCu, __register_global_object_809A2E40);
    R(3) = SB_PTMF + 144;
    R(6) = SB_PTMF + 156;
    R(5) = SB_PTMF + 168;
    NV_R(27, gm_u32(SB_PTMF + 144));
    R(12) = gm_u32(SB_PTMF + 148);
    R(4) = SB_STR_FREEZEDIE;
    R(11) = gm_u32(SB_PTMF + 152);
    R(3) = SB_BSS_AE18;
    R(10) = gm_u32(SB_PTMF + 156);
    R(9) = gm_u32(SB_PTMF + 160);
    R(8) = gm_u32(SB_PTMF + 164);
    R(7) = gm_u32(SB_PTMF + 168);
    R(6) = gm_u32(SB_PTMF + 172);
    R(0) = gm_u32(SB_PTMF + 176);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A9F45Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SB_BSS_AE18;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A9F4F0;
    R(10) = gm_u32(sp + 20);
    R(5) = SB_BSS_AE08;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SB_BSS_AE18, R(30));
    gm_set_u32(SB_BSS_AE24, R(29));
    gm_set_u32(SB_BSS_AE28, R(12));
    gm_set_u32(SB_BSS_AE2C, R(11));
    gm_set_u32(SB_BSS_AE30, R(10));
    gm_set_u32(SB_BSS_AE34, R(9));
    gm_set_u32(SB_BSS_AE38, R(8));
    gm_set_u32(SB_BSS_AE3C, R(7));
    gm_set_u32(SB_BSS_AE40, R(6));
    gm_set_u32(SB_BSS_AE44, R(0));
    BL(0x80A9F4B8u, __register_global_object_809A2E40);
    R(11) = sp + 224;
}

/* ================================================================== daEnSanboEl_c (sbe, linked 0x80A9F670-0x80AA1CAF) */

/* 0x80A9F670: the profile's build (EN_SANBO_EL): new daEnSanboEl_c, its constructor inlined */
static void sbe_build(GM_CTX) {
    I2_FN(0x80A9F670u);
    R(3) = 1560;
    BL(0x80A9F68Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A9F69Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = SBE_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A9F6B0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 2;
        BL(0x80A9F6D8u, __construct_array_802DC9A0);
        gm_set_u32(R(30) + 1476, R(31));
        R(0) = 1;
        gm_set_u16(R(30) + 1480, R(31));
        gm_set_u32(R(30) + 1488, R(0));
    }
    R(3) = R(30);
}

/* 0x80A9F710: create (vtable + 0x8) */
static void sbe_create(GM_CTX) {
    I2_FN(0x80A9F710u);
    NV_R(31, SBE_RO_4430);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0x1u;
    gm_set_u32(R(3) + 1540, R(4));
    gm_set_u32(R(3) + 1544, R(4));
    gm_set_u8(R(3) + 840, R(0));
    BL(0x80A9F74Cu, hle_fn_3_FCA60);
    R(0) = gm_u32(R(30) + 1540);
    R(3) = 2;
    LFS(0, SBE_RO_4484);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    gm_set_u8(R(30) + 877, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = SBE_RO_4430;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    } else {
        R(3) = gm_u32(R(30) + 1540);
        R(4) = SBE_RO_4438;
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(3) - 1;
        R(5) = rotl32(R(3), 2) & 0xCu;
        R(3) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = R(4) + R(5);
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    }
    R(3) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
    R(0) = 0;
    gm_set_u16(R(30) + 1484, R(3));
    R(3) = R(30);
    gm_set_u16(R(30) + 1482, R(0));
    BL(0x80A9F7C4u, hle_GetObjectParent);
    R(4) = R(3);
    R(3) = R(30) + 328;
    R(5) = SBE_RO_4460;
    BL(0x80A9F7D4u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 328;
    gm_set_u32(R(30) + 352, R(0));
    BL(0x80A9F7E4u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1156;
    R(4) = 0;
    R(5) = 8;
    R(6) = 4;
    BL(0x80A9F7F8u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = SBE_BSS_AEE8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9F814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A9F830: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, adjustFrmHeap */
static void sbe_fF830(GM_CTX) {
    I2_FN(0x80A9F830u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, SBE_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A9F870u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = SBE_DATA_7E00;
    R(3) = gm_u32(D_8042A038);
    R(4) = SBE_DATA_7E10;
    R(3) = R(3) + 4;
    BL(0x80A9F888u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(5) = gm_u32(R(29) + 1540);
    R(4) = SBE_DATA_7DC0;
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) | R(5);
    NV_R(30, rotl32(R(0), 3) & 0x4u);
    R(4) = gm_u32(R(4) + R(30));
    BL(0x80A9F8ACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 12;
    R(5) = R(29) + 1316;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A9F8CCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A9F8D4u, hle_sub_80064BD0);
    R(4) = SBE_DATA_7DF0;
    R(3) = R(29) + 1344;
    R(4) = gm_u32(R(4) + R(30));
    BL(0x80A9F8E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A9F904u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1412;
    BL(0x80A9F90Cu, hle_sub_80064BD0);
    R(3) = R(29) + 1316;
    BL(0x80A9F914u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A9F930: execute (vtable + 0x20) */
static void sbe_execute(GM_CTX) {
    I2_FN(0x80A9F930u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9F958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A9F960u, hle_fn_3_FD120);
    R(3) = gm_u32(R(31) + 1548);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1548, R(0));
        R(3) = R(31);
        BL(0x80A9F97Cu, hle_fn_3_FCCE0);
    } else {
        R(3) = 0x80AD0000u;
        LFS(0, SBE_RO_4488);
        STFS(R(31) + 1504, 0);
        STFS(R(31) + 1508, 0);
        STFS(R(31) + 1512, 0);
    }
    R(3) = R(31) + 328;
    BL(0x80A9F99Cu, hle_clear__13ActivePhysicsFv);
    R(0) = gm_u32(R(31) + 1488);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A9F9B4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80A9F9D0: draw (vtable + 0x2C) */
static void sbe_draw(GM_CTX) {
    I2_FN(0x80A9F9D0u);
    R(0) = gm_u32(R(3) + 1476);
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(3) + R(0);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9F9F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A9FA10: deleteReady (vtable + 0x38) */
static void sbe_deleteReady(GM_CTX) {
}

/* 0x80A9FA20: doDelete (vtable + 0x14) */
static void sbe_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A9FA30: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void sbe_vf5C(GM_CTX) {
    I2_FN(0x80A9FA30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9FA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SBE_BSS_AF28;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9FA70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A9FA88u, hle_fn_3_FD630);
    }
    R(3) = R(31);
    BL(0x80A9FA90u, hle_fn_3_FCDE0);
}

/* 0x80A9FAB0: (by use) no calls */
static void sbe_fFAB0(GM_CTX) {
    GM_FN(0x80A9FAB0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    R(6) = 0x80AD0000u;
    R(7) = gm_u32(R(3) + 1552);
    R(6) = SBE_RO_4430;
    R(0) = gm_u32(R(3) + 1548);
    R(4) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 8, R(5));
    { uint32_t ea_ = SBE_RO_4498; FU(2) = ld64(base, ea_); }
    R(8) = R(7) - R(0);
    gm_set_u32(sp + 12, R(4));
    LFS(1, SBE_RO_448C);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(5));
    FS(0, F(0) - F(2));
    LFS(3, SBE_RO_4490);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(5) = gm_u32(sp + 28);
    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(5));
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(3) + 1556);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 1476);
            R(0) = 1;
            gm_set_u32(R(3) + 1556, R(0));
            R(0) = R(4) + 1;
            R(0) = R(0) & 0x1u;
            gm_set_u32(R(3) + 1476, R(0));
        }
        R(4) = R(7) - R(5);
        R(0) = R(8) - R(5);
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(4));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = SBE_RO_4498; FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(0));
        FS(1, F(0) - F(2));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(3) / F(1));
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
        FS(0, F(3) - F(0));
    } else {
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        R(0) = R(8) ^ 0x80000000u;
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(0));
        FS(1, F(0) - F(2));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(1, F(3) / F(1));
        FS(0, F(0) - F(2));
        FS(0, F(1) * F(0));
    }
    STFS(R(3) + 1504, 0);
    STFS(R(3) + 1508, 0);
    STFS(R(3) + 1512, 0);
}

/* 0x80A9FBB0: (by use) calls setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; 2 calls to the row's own */
static void sbe_fFBB0(GM_CTX) {
    I2_FN(0x80A9FBB0u);
    gptr sp = gm_frame_sp;
    int skip_80A9FBE8 = 0;
    int skip_80A9FBEC = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1476);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1540);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80A9FBE8 = 1;
    }
    if (!skip_80A9FBE8) {
        R(3) = R(31);
        BL(0x80A9FBE4u, hle_fn_3_FCEB0);
        skip_80A9FBEC = 1;
    }
    if (!skip_80A9FBEC) {
        BL(0x80A9FBECu, hle_fn_3_FCF70);
    }
    R(0) = gm_u32(R(31) + 1476);
    R(4) = R(31) + 124;
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 1348;
    BL(0x80A9FC04u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(31) + AC_SCALE_Z);
    R(4) = sp + 8;
    LFS(0, R(31) + 1512);
    LFS(3, R(31) + AC_SCALE_Y);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 1508);
    LFS(1, R(31) + AC_SCALE_X);
    LFS(0, R(31) + 1504);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(sp + 16, 4);
    R(0) = gm_u32(R(31) + 1476);
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 1348;
    BL(0x80A9FC4Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(0) = gm_u32(R(31) + 1476);
    R(4) = 0;
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 1348;
    BL(0x80A9FC64u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A9FC80: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ */
static void sbe_fFC80(GM_CTX) {
    I2_FN(0x80A9FC80u);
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
    BL(0x80A9FCD4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A9FCE8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A9FCFCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A9FD10u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A9FD24u, hle_applyRotationZ__4mMtxFPs);
}

/* 0x80A9FD40: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationZ, applyRotationX, applyRotationY */
static void sbe_fFD40(GM_CTX) {
    I2_FN(0x80A9FD40u);
    gptr sp = gm_frame_sp;
    R(9) = 0x80B20000u;
    NV_R(31, R(3));
    R(0) = gm_u8(SBE_BSS_B0D8);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(7) = 0x80B20000u;
        R(8) = 4915;
        R(5) = SBE_BSS_B0DC;
        R(6) = 0;
        R(4) = -3640;
        R(0) = 1;
        gm_set_u16(SBE_BSS_B0DC, R(8));
        gm_set_u16(SBE_BSS_B0DE, R(6));
        gm_set_u16(SBE_BSS_B0E0, R(4));
        gm_set_u8(SBE_BSS_B0D8, R(0));
    }
    LFS(0, R(3) + AC_POS_Z);
    R(8) = 0x80B20000u;
    LFS(1, R(3) + AC_POS_Y);
    R(6) = SBE_BSS_B0DC;
    LFS(2, R(3) + AC_POS_X);
    R(4) = sp + 20;
    STFS(sp + 28, 2);
    R(5) = 1;
    R(9) = (uint32_t)gm_s16(SBE_BSS_B0E0);
    STFS(sp + 32, 1);
    R(7) = (uint32_t)gm_s16(SBE_BSS_B0DE);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(SBE_BSS_B0DC);
    R(10) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(8) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(6) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(9) = R(10) + R(9);
    R(7) = R(8) + R(7);
    R(3) = sp + 28;
    R(0) = R(6) + R(0);
    gm_set_u16(sp + 20, R(0));
    gm_set_u16(sp + 22, R(7));
    gm_set_u16(sp + 24, R(9));
    BL(0x80A9FDECu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A9FE00u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A9FE14u, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A9FE28u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A9FE3Cu, hle_applyRotationY__4mMtxFPs);
}

/* 0x80A9FE50: (by use) calls SinFIdx__Q24nw4r4mathFf */
static void sbe_fFE50(GM_CTX) {
    I2_FN(0x80A9FE50u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1540);
    R(6) = SBE_RO_4430;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 1536;
    } else {
        R(5) = gm_u32(R(3) + 1540);
        R(4) = SBE_RO_4458;
        R(0) = R(5) - 1;
        R(0) = rotl32(R(0), 1) & 0x6u;
        R(5) = (uint32_t)gm_s16(R(4) + R(0));
    }
    R(0) = gm_u32(R(3) + 1544);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(31, SBE_RO_44A0);
    } else {
        LFS(31, SBE_RO_44A4);
    }
    R(0) = (uint32_t)gm_s16(R(3) + 1480);
    R(4) = sp + 8;
    R(0) = R(0) + R(5);
    gm_set_u16(R(3) + 1480, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, SBE_RO_44A8);
    FS(1, F(0) * F(1));
    BL(0x80A9FED0u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
}

/* 0x80A9FEF0: (by use) calls GetObjectParent */
static void sbe_fFEF0(GM_CTX) {
    I2_FN(0x80A9FEF0u);
    NV_R(31, R(3));
    BL(0x80A9FF08u, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(31) + AC_POS_Y);
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + AC_POS_Y);
        R(4) = 0x80AD0000u;
        LFS(2, R(31) + AC_POS_X);
        LFS(0, R(3) + AC_POS_X);
        FS(3, F(3) - F(1));
        LFS(1, SBE_RO_44AC);
        FS(2, F(2) - F(0));
        LFS(0, SBE_RO_44B0);
        STFS(R(31) + 360, 3);
        STFS(R(31) + 356, 2);
        STFS(R(31) + 364, 1);
        STFS(R(31) + 368, 0);
    }
}

/* 0x80A9FF60: (by use) calls GetObjectParent; 1 virtual / pointer call */
static void sbe_fFF60(GM_CTX) {
    I2_FN(0x80A9FF60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1168);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A9FF8Cu, hle_GetObjectParent);
        R(0) = gm_u32(R(30) + 1544);
        R(4) = 0x80B20000u;
        gm_set_u8(R(30) + 840, R(31));
        R(4) = SBE_BSS_AE90;
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(3) = 0x80AD0000u;
        LFS(0, R(4) + R(0));
        R(4) = R(4) + R(0);
        STFS(R(30) + AC_SPEED_X, 0);
        R(0) = gm_u32(R(30) + 1540);
        LFS(1, R(4) + 4);
        LFS(0, SBE_RO_4488);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 288);
            R(0) = R(0) | 0x10u;
            gm_set_u32(R(30) + 288, R(0));
        } else {
            R(0) = gm_u32(R(30) + 288);
            R(0) = R(0) | 0x20u;
            gm_set_u32(R(30) + 288, R(0));
        }
        R(0) = 0;
        gm_set_u32(R(30) + 1488, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = SBE_BSS_B0A4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA000Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AA0030: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void sbe_CreateIceActors(GM_CTX) {
    I2_FN(0x80AA0030u);
    gptr sp = gm_frame_sp;
    R(6) = SBE_RO_4430;
    LFS(0, SBE_RO_44B8);
    LFS(1, SBE_RO_44B4);
    LFS(2, R(3) + AC_POS_Y);
    R(0) = gm_u32(R(3) + 1540);
    FS(1, F(2) - F(1));
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 20, 3);
    STFS(sp + 24, 1);
    STFS(sp + 28, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, SBE_RO_44BC);
        LFS(1, SBE_RO_44C0);
        FS(2, F(2) - F(0));
        LFS(0, SBE_RO_44C4);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 1);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 20);
    R(4) = sp + 32;
    gm_set_u32(sp + 40, R(0));
    R(5) = 1;
    LFS(2, sp + 24);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 44, R(0));
    LFS(1, sp + 28);
    gm_set_u32(sp + 48, R(0));
    LFS(6, sp + 8);
    gm_set_u32(sp + 52, R(0));
    LFS(5, sp + 12);
    gm_set_u32(sp + 56, R(0));
    LFS(4, sp + 16);
    gm_set_u32(sp + 60, R(0));
    LFS(0, SBE_RO_4488);
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 6);
    STFS(sp + 52, 5);
    STFS(sp + 56, 4);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80AA0150u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80AA016Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80AA0190: vf238 (vtable + 0x238) (dEn_c's slot: _vf238) */
static void sbe_vf238(GM_CTX) {
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u8(R(3) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 840, R(0));
    }
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80B20000u;
    gm_set_u8(R(3) + 1113, R(0));
    R(4) = SBE_BSS_B068;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA01D0: eatIn (vtable + 0x80) (dEn_c's slot: eatIn) */
static void sbe_eatIn(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1488, R(0));
    hle_eatIn__5dEn_cFv(ctx, base); return;
}

/* 0x80AA01E0: (by use) 1 virtual / pointer call */
static void sbe_f01E0(GM_CTX) {
    R(5) = 0x80AD0000u;
    F(0) = frsp(F(1));
    LFS(2, SBE_RO_4488);
    STFS(R(3) + AC_SPEED_X, 2);
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(3) + AC_SPEED_Y, 1);
    gm_set_u32(R(3) + 1492, R(4));
    if (CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u32(R(3) + 1496, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 1496, R(0));
    }
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = SBE_BSS_AF68;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA0230: (by use) 1 virtual / pointer call */
static void sbe_f0230(GM_CTX) {
    R(6) = 0x80430000u;
    R(5) = 0x80AD0000u;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(0, SBE_RO_44C4);
    R(6) = D_8042C1B0;
    R(0) = 0;
    LFS(1, R(6) + R(4));
    R(4) = 0x80B20000u;
    STFS(R(3) + AC_SPEED_X, 1);
    R(4) = SBE_BSS_AFE8;
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u32(R(3) + 1488, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA0270: (by use) 1 virtual / pointer call */
static void sbe_f0270(GM_CTX) {
    R(7) = 0x80B20000u;
    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    R(7) = SBE_BSS_AE48;
    R(6) = 0x80AD0000u;
    LFS(0, R(7) + R(0));
    R(7) = R(7) + R(0);
    STFS(R(3) + AC_SPEED_X, 0);
    R(5) = 0x80AD0000u;
    R(4) = 0x80B20000u;
    LFS(2, SBE_RO_44C8);
    LFS(1, R(7) + 4);
    R(0) = 0;
    LFS(0, SBE_RO_44C4);
    R(4) = SBE_BSS_B028;
    FS(1, F(2) * F(1));
    gm_set_u32(R(3) + 1488, R(0));
    FS(0, F(0) + F(1));
    STFS(R(3) + AC_SPEED_Y, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA02D0: vf94 (vtable + 0x94) (dEn_c's slot: _vf94) */
static void sbe_vf94(GM_CTX) {
    I2_FN(0x80AA02D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AA0300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SBE_BSS_AF28;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA0318u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80AA0334u, _vf94__13dStageActor_cFPv_80065AC0);
    }
}

/* 0x80AA0350: (by use) 2 virtual / pointer calls */
static void sbe_f0350(GM_CTX) {
    I2_FN(0x80AA0350u);
    NV_R(31, R(3));
    LFS(1, R(4) + AC_POS_X);
    LFS(0, R(3) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 1536, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 1536, R(0));
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(3) + 1524, R(5));
    R(0) = R(0) - R(5);
    R(6) = 0x80B20000u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
    gm_set_u32(R(3) + 1520, R(5));
    { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    gm_set_u32(R(3) + 1532, R(0));
    gm_set_u32(R(3) + 1528, R(0));
    R(0) = gm_u32(R(4) + 0);
    R(4) = SBE_BSS_AF28;
    gm_set_u32(R(3) + 872, R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA03D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA03E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AA0400: (by use) calls search, getTongueTipMtx, fn_8016F130 */
static void sbe_f0400(GM_CTX) {
    I2_FN(0x80AA0400u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    gm_set_u32(sp + 72, R(0));
    R(3) = gm_u32(R(3) + 872);
    gm_set_u32(sp + 80, R(0));
    BL(0x80AA0428u, hle_search__7fBase_cFUi);
    R(4) = sp + 24;
    BL(0x80AA0430u, hle_getTongueTipMtx__9daYoshi_cFP6mMtx_c);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80AA043Cu, hle_fn_8016F130);
    R(3) = gm_u32(R(31) + 1520);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1520, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u32(R(31) + 1520, R(0));
    }
    R(3) = gm_u32(R(31) + 1528);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1528, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u32(R(31) + 1528, R(0));
    }
    R(4) = gm_u32(R(31) + 1520);
    R(5) = 0x80AD0000u;
    R(0) = gm_u32(R(31) + 1524);
    R(3) = 0x80AD0000u;
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 76, R(4));
    R(4) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = SBE_RO_4498; FU(5) = ld64(base, ea_); }
    gm_set_u32(sp + 84, R(4));
    { uint32_t ea_ = sp + 72; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    R(0) = gm_u32(R(31) + 1528);
    FS(1, F(1) - F(5));
    FS(0, F(0) - F(5));
    LFS(3, SBE_RO_4484);
    R(4) = R(0) ^ 0x80000000u;
    R(0) = gm_u32(R(31) + 1532);
    gm_set_u32(sp + 76, R(4));
    FS(9, F(1) / F(0));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 84, R(0));
    { uint32_t ea_ = sp + 72; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 80; FU(1) = ld64(base, ea_); }
    LFS(4, R(31) + AC_POS_X);
    FS(8, F(2) - F(5));
    LFS(2, sp + 8);
    FS(7, F(1) - F(5));
    LFS(0, R(31) + AC_POS_Z);
    FS(5, F(3) - F(9));
    LFS(1, R(31) + AC_POS_Y);
    FS(6, F(9) * F(4));
    FS(4, F(5) * F(2));
    FS(7, F(8) / F(7));
    FS(4, F(6) + F(4));
    FS(2, F(3) - F(7));
    FS(3, F(7) * F(1));
    STFS(R(31) + AC_POS_X, 4);
    FS(1, F(9) * F(0));
    LFS(0, sp + 12);
    FS(0, F(2) * F(0));
    FS(0, F(3) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    LFS(0, sp + 16);
    FS(0, F(5) * F(0));
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x80AA0540: (by use) no calls */
static void sbe_f0540(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SCALE_X);
    LFS(0, SBE_RO_44CC);
    FS(1, F(1) - F(0));
    STFS(R(3) + AC_SCALE_X, 1);
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 1);
}

/* 0x80AA0560: (by use) calls GetObjectParent; 1 call to the row's own */
static void sbe_f0560(GM_CTX) {
    I2_FN(0x80AA0560u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80AA0578u, hle_GetObjectParent);
    R(4) = R(3);
    R(3) = sp + 8;
    BL(0x80AA0584u, hle_fn_3_FA480);
    R(0) = gm_u16(sp + 8);
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(0) = (uint32_t)(int16_t)R(0);
    R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    R(0) = R(4) + R(0);
    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    R(0) = gm_u16(sp + 12);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(3) + R(0);
    gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
}

/* 0x80AA05C0: initializeState_Move (daEnSanboEl_c::StateID_Move) */
static void sbe_initializeState_Move(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, SBE_RO_4488);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80AA05E0: finalizeState_Move (daEnSanboEl_c::StateID_Move) */
static void sbe_finalizeState_Move(GM_CTX) {
}

/* 0x80AA05F0: executeState_Move (daEnSanboEl_c::StateID_Move) */
static void sbe_executeState_Move(GM_CTX) {
    I2_FN(0x80AA05F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, SBE_RO_4430);
    NV_R(30, R(3));
    BL(0x80AA0618u, hle_GetObjectParent);
    NV_R(29, R(3));
    R(3) = R(30);
    BL(0x80AA0624u, hle_fn_3_FD080);
    LFS(0, R(29) + AC_POS_X);
    R(3) = R(30);
    FS(0, F(1) + F(0));
    STFS(R(30) + AC_POS_X, 0);
    BL(0x80AA0638u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80AA0640u, hle_doSpriteMovement);
    R(3) = gm_u32(R(30) + 1544);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = SBE_RO_4498; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    LFS(4, SBE_RO_44AC);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    LFS(3, R(29) + AC_POS_Y);
    FS(2, F(0) - F(1));
    LFS(1, SBE_RO_44D0);
    FS(3, F(4) + F(3));
    LFS(0, R(30) + AC_POS_Y);
    FS(1, F(1) * F(2));
    FS(1, F(3) + F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_POS_Y, 1);
    }
    R(0) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 1484;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 1324);
        R(4) = SBE_RO_4430;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
    } else {
        R(4) = gm_u32(R(30) + 1540);
        R(5) = SBE_RO_4438;
        R(0) = gm_u32(R(29) + 1324);
        R(4) = R(4) - 1;
        R(6) = rotl32(R(4), 2) & 0xCu;
        R(4) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = R(5) + R(6);
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
    }
    R(4) = (uint32_t)(int16_t)R(4);
    R(5) = 256;
    BL(0x80AA06D8u, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(30) + 1544);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(30) + 1482);
        R(0) = R(3) + 2048;
        gm_set_u16(R(30) + 1482, R(0));
    } else {
        R(3) = (uint32_t)gm_s16(R(30) + 1482);
        R(0) = R(3) - 2048;
        gm_set_u16(R(30) + 1482, R(0));
    }
    R(0) = (uint32_t)gm_s16(R(30) + 1482);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, SBE_RO_44A8);
    FS(1, F(0) * F(1));
    BL(0x80AA071Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = (uint32_t)gm_s16(R(30) + 1484);
    R(0) = 0x43300000u;
    LFS(0, SBE_RO_44D4);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(3));
    { uint32_t ea_ = SBE_RO_4498; FU(2) = ld64(base, ea_); }
    FS(0, F(0) * F(1));
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(1) + F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80AA0780: initializeState_DamageJump (daEnSanboEl_c::StateID_DamageJump) */
static void sbe_initializeState_DamageJump(GM_CTX) {
}

/* 0x80AA0790: finalizeState_DamageJump (daEnSanboEl_c::StateID_DamageJump) */
static void sbe_finalizeState_DamageJump(GM_CTX) {
}

/* 0x80AA07A0: executeState_DamageJump (daEnSanboEl_c::StateID_DamageJump) */
static void sbe_executeState_DamageJump(GM_CTX) {
    I2_FN(0x80AA07A0u);
    gptr sp = gm_frame_sp;
    int skip_80AA08B0 = 0;
    int skip_80AA08BC = 0;
    int skip_80AA0928 = 0;
    NV_R(30, SBE_RO_4430);
    NV_R(29, R(3));
    BL(0x80AA07D4u, hle_GetObjectParent);
    LFS(2, SBE_RO_44D8);
    NV_R(28, R(3));
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(29) + 172;
    BL(0x80AA07E8u, fn_8015F470);
    NV_R(31, R(3));
    R(3) = R(29);
    BL(0x80AA07F4u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80AA07FCu, hle_doSpriteMovement);
    R(3) = gm_u32(R(29) + 1544);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = SBE_RO_4498; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(0));
    LFS(4, SBE_RO_44AC);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    LFS(3, R(28) + AC_POS_Y);
    FS(2, F(0) - F(1));
    LFS(1, SBE_RO_44D0);
    FS(3, F(4) + F(3));
    LFS(0, R(29) + AC_POS_Y);
    FS(1, F(1) * F(2));
    FS(31, F(3) + F(1));
    cr_fcmp(ctx, 0, F(0), F(31));
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(29) + 1544);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80AA08B0 = 1;
        if (!skip_80AA08B0) {
            R(3) = (uint32_t)gm_s16(R(29) + 1482);
            R(0) = R(3) + 3584;
            gm_set_u16(R(29) + 1482, R(0));
            skip_80AA08BC = 1;
        }
    }
    if (!skip_80AA08B0 && !skip_80AA08BC) {
        R(0) = gm_u32(R(29) + 1496);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(28, gm_u32(R(29) + 1492));
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (!CR_BIT(ctx, 0)) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(30, gm_u32(D_80429D5C));
                R(4) = R(29) + 172;
                BL(0x80AA086Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 16;
                R(6) = (uint32_t)(int16_t)R(28);
                R(4) = 437;
                R(7) = 0;
                BL(0x80AA0884u, fn_80198290);
            }
        }
        R(0) = 1;
        STFS(R(29) + AC_POS_Y, 31);
        gm_set_u32(R(29) + 1496, R(0));
        skip_80AA0928 = 1;
    }
    if (!skip_80AA08BC && !skip_80AA0928) {
        R(3) = (uint32_t)gm_s16(R(29) + 1482);
        R(0) = R(3) - 3584;
        gm_set_u16(R(29) + 1482, R(0));
    }
    if (!skip_80AA0928) {
        R(0) = (uint32_t)gm_s16(R(29) + 1482);
        R(3) = sp + 8;
        gm_set_u16(sp + 8, R(0));
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 120);
        FS(1, F(0) * F(1));
        BL(0x80AA08D8u, hle_SinFIdx__Q24nw4r4mathFf);
        R(0) = 3072;
        R(3) = 0x43300000u;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        R(0) = (uint32_t)gm_s16(R(29) + 1484);
        gm_set_u32(sp + 32, R(3));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = R(30) + 104; FU(3) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 28, R(0));
        FS(0, F(0) - F(3));
        gm_set_u32(sp + 24, R(3));
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        FS(0, F(0) * F(1));
        FS(1, F(2) - F(3));
        FS(0, F(1) + F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 44);
        gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 1496);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = SBE_BSS_AFA8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AA0958u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80AA0980: initializeState_Vacume (daEnSanboEl_c::StateID_Vacume) */
static void sbe_initializeState_Vacume(GM_CTX) {
    I2_FN(0x80AA0980u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80AA099Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u32(R(31) + 1488, R(0));
}

/* 0x80AA09C0: finalizeState_Vacume (daEnSanboEl_c::StateID_Vacume) */
static void sbe_finalizeState_Vacume(GM_CTX) {
}

/* 0x80AA09D0: executeState_Vacume (daEnSanboEl_c::StateID_Vacume) */
static void sbe_executeState_Vacume(GM_CTX) {
    I2_FN(0x80AA09D0u);
    NV_R(31, R(3));
    BL(0x80AA09E8u, hle_fn_3_FD770);
    R(3) = R(31);
    BL(0x80AA09F0u, hle_fn_3_FD790);
}

/* 0x80AA0A10: initializeState_DamageJump_Fin (daEnSanboEl_c::StateID_DamageJump_Fin) */
static void sbe_initializeState_DamageJump_Fin(GM_CTX) {
}

/* 0x80AA0A20: finalizeState_DamageJump_Fin (daEnSanboEl_c::StateID_DamageJump_Fin) */
static void sbe_finalizeState_DamageJump_Fin(GM_CTX) {
}

/* 0x80AA0A30: executeState_DamageJump_Fin (daEnSanboEl_c::StateID_DamageJump_Fin) */
static void sbe_executeState_DamageJump_Fin(GM_CTX) {
    I2_FN(0x80AA0A30u);
    gptr sp = gm_frame_sp;
    NV_R(31, SBE_RO_4430);
    NV_R(30, R(3));
    BL(0x80AA0A54u, hle_GetObjectParent);
    R(5) = gm_u32(R(30) + 1544);
    R(4) = 0x43300000u;
    R(0) = gm_u32(R(30) + 1540);
    R(6) = R(3);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(5));
    LFS(2, R(3) + AC_POS_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(sp + 16, R(4));
    R(3) = R(30) + 1484;
    { uint32_t ea_ = SBE_RO_4498; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    LFS(3, SBE_RO_44AC);
    FS(1, F(0) - F(1));
    LFS(0, SBE_RO_44D0);
    FS(2, F(3) + F(2));
    FS(0, F(0) * F(1));
    FS(0, F(2) + F(0));
    STFS(R(30) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(6) + 1324);
        R(4) = SBE_RO_4430;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
    } else {
        R(4) = gm_u32(R(30) + 1540);
        R(5) = SBE_RO_4438;
        R(0) = gm_u32(R(6) + 1324);
        R(4) = R(4) - 1;
        R(6) = rotl32(R(4), 2) & 0xCu;
        R(4) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = R(5) + R(6);
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
    }
    R(4) = (uint32_t)(int16_t)R(4);
    R(5) = 256;
    BL(0x80AA0AE4u, hle_SmoothRotation__FPsss);
    R(3) = (uint32_t)gm_s16(R(30) + 1482);
    R(4) = sp + 8;
    R(0) = R(3) + 2048;
    gm_set_u16(R(30) + 1482, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, SBE_RO_44A8);
    FS(1, F(0) * F(1));
    BL(0x80AA0B08u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = (uint32_t)gm_s16(R(30) + 1484);
    R(0) = 0x43300000u;
    LFS(0, SBE_RO_44D4);
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    { uint32_t ea_ = SBE_RO_4498; FU(2) = ld64(base, ea_); }
    FS(0, F(0) * F(1));
    gm_set_u32(sp + 24, R(0));
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(1) + F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80AA0B60: initializeState_DamageFall (daEnSanboEl_c::StateID_DamageFall) */
static void sbe_initializeState_DamageFall(GM_CTX) {
    I2_FN(0x80AA0B60u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80AA0B7Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, R(0));
    }
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SPEED_X);
    LFS(0, SBE_RO_4488);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 1113, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 1113, R(0));
    }
}

/* 0x80AA0BE0: finalizeState_DamageFall (daEnSanboEl_c::StateID_DamageFall) */
static void sbe_finalizeState_DamageFall(GM_CTX) {
}

/* 0x80AA0BF0: executeState_DamageFall (daEnSanboEl_c::StateID_DamageFall) */
static void sbe_executeState_DamageFall(GM_CTX) {
    dieFall_Execute__5dEn_cFv_800A1830(ctx, base); return;
}

/* 0x80AA0C00: initializeState_CriticalFall (daEnSanboEl_c::StateID_CriticalFall) */
static void sbe_initializeState_CriticalFall(GM_CTX) {
    I2_FN(0x80AA0C00u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80AA0C1Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, R(0));
    }
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SPEED_X);
    LFS(0, SBE_RO_4488);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 1113, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 1113, R(0));
    }
}

/* 0x80AA0C80: finalizeState_CriticalFall (daEnSanboEl_c::StateID_CriticalFall) */
static void sbe_finalizeState_CriticalFall(GM_CTX) {
}

/* 0x80AA0C90: executeState_CriticalFall (daEnSanboEl_c::StateID_CriticalFall) */
static void sbe_executeState_CriticalFall(GM_CTX) {
    I2_FN(0x80AA0C90u);
    int skip_80AA0D24 = 0;
    int skip_80AA0D38 = 0;
    NV_R(31, R(3));
    R(5) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_u(ctx, 0, R(0), R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1540);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80AA0D24 = 1;
        if (!skip_80AA0D24) {
            R(4) = 0x80AD0000u;
            R(0) = rotl32(R(5), 1) & 0x1FEu;
            R(4) = SBE_RO_44DC;
            R(5) = -64;
            R(6) = (uint32_t)gm_s16(R(4) + R(0));
            skip_80AA0D38 = 1;
        }
    }
    if (!skip_80AA0D24 && !skip_80AA0D38) {
        R(0) = gm_u32(R(3) + 1540);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(0) = rotl32(R(5), 1) & 0x1FEu;
            R(4) = SBE_RO_44DC;
            R(5) = 1792;
            R(0) = (uint32_t)gm_s16(R(4) + R(0));
            R(0) = (uint32_t)-(int32_t)R(0);
            R(6) = (uint32_t)(int16_t)R(0);
            skip_80AA0D38 = 1;
        }
        if (!skip_80AA0D38) {
            R(4) = 0x80AD0000u;
            R(0) = rotl32(R(5), 1) & 0x1FEu;
            R(4) = SBE_RO_44DC;
            R(5) = -64;
            R(0) = (uint32_t)gm_s16(R(4) + R(0));
            R(0) = (uint32_t)-(int32_t)R(0);
            R(6) = (uint32_t)(int16_t)R(0);
            skip_80AA0D38 = 1;
        }
    }
    if (!skip_80AA0D38) {
        R(4) = 0x80AD0000u;
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(4) = SBE_RO_44DC;
        R(5) = -1792;
        R(6) = (uint32_t)gm_s16(R(4) + R(0));
    }
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(4) = R(4) + R(5);
    gm_set_u16(R(3) + AC_ANGLE_X, R(4));
    R(0) = R(0) + R(6);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    R(3) = R(31);
    BL(0x80AA0D58u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AA0D60u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, SBE_RO_4484);
    R(4) = R(31) + 172;
    BL(0x80AA0D74u, hle_DoStuffAndMarkDead);
}

/* 0x80AA0D90: initializeState_Ice (vtable + 0x1FC) */
static void sbe_initializeState_Ice(GM_CTX) {
    hle_ice_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x80AA0DA0: finalizeState_Ice (vtable + 0x204) */
static void sbe_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x80AA0DB0: executeState_Ice (vtable + 0x200) */
static void sbe_executeState_Ice(GM_CTX) {
    I2_FN(0x80AA0DB0u);
    gptr sp = gm_frame_sp;
    int skip_80AA0E78 = 0;
    NV_R(29, R(3));
    R(3) = R(3) + 1156;
    BL(0x80AA0DD4u, manageProc__9dIceMng_cFv_800B8EE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 564);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA0DF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 568);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA0E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, gm_u32(R(29) + 1180));
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29) + 1156;
                BL(0x80AA0E24u, breakEffect__9dIceMng_cFv_800B8BB0);
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(D_80429D60));
                R(4) = R(29) + 172;
                BL(0x80AA0E38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 620;
                R(6) = 0;
                BL(0x80AA0E4Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
                    if (CR_BIT(ctx, 2)) skip_80AA0E78 = 1;
                    if (!skip_80AA0E78) {
                        return;
                    }
                }
                if (!skip_80AA0E78) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 328);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AA0E74u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 332);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AA0E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80AA0EB0: initializeState_FreezeFall (daEnSanboEl_c::StateID_FreezeFall) */
static void sbe_initializeState_FreezeFall(GM_CTX) {
    I2_FN(0x80AA0EB0u);
    NV_R(31, SBE_RO_4430);
    NV_R(30, R(3));
    R(3) = R(3) + 328;
    BL(0x80AA0ED8u, hle_removeFromList__13ActivePhysicsFv);
    R(5) = gm_u8(R(30) + 840);
    R(4) = SBE_RO_44E0;
    R(0) = gm_u32(R(30) + 1540);
    R(3) = SBE_RO_44E8;
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    LFS(3, SBE_RO_44F0);
    LFS(4, R(4) + R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, SBE_RO_44C4);
    LFS(5, R(3) + R(5));
    LFS(1, SBE_RO_44F4);
    LFS(0, SBE_RO_4488);
    STFS(R(30) + AC_SPEED_X, 4);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + 244, 5);
    STFS(R(30) + 248, 1);
    STFS(R(30) + 252, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 909);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(5) = 0x80430000u;
            LFS(1, D_8042CC88);
            LFS(2, D_8042CC8C);
            R(4) = R(30);
            R(3) = gm_u32(D_8042A050);
            R(6) = (uint32_t)(int8_t)R(0);
            R(5) = 1;
            BL(0x80AA0F58u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
    }
    R(0) = gm_u32(R(30) + 288);
    LFS(1, SBE_RO_44F8);
    LFS(0, SBE_RO_44FC);
    R(0) = R(0) & 0xFFFFFFCFu;
    STFS(R(30) + 276, 1);
    STFS(R(30) + 284, 0);
    gm_set_u32(R(30) + 288, R(0));
}

/* 0x80AA0F90: finalizeState_FreezeFall (daEnSanboEl_c::StateID_FreezeFall) */
static void sbe_finalizeState_FreezeFall(GM_CTX) {
}

/* 0x80AA0FA0: executeState_FreezeFall (daEnSanboEl_c::StateID_FreezeFall) */
static void sbe_executeState_FreezeFall(GM_CTX) {
    I2_FN(0x80AA0FA0u);
    R(5) = SBE_RO_4500;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1113);
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(6) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(5) = (uint32_t)gm_s16(R(5) + R(6));
    R(4) = R(4) + 1792;
    gm_set_u16(R(3) + AC_ANGLE_X, R(4));
    R(4) = (uint32_t)-(int32_t)R(5);
    R(4) = (uint32_t)(int16_t)R(4);
    R(0) = R(0) + R(4);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    BL(0x80AA0FECu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AA0FF4u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, SBE_RO_4484);
    R(4) = R(31) + 172;
    BL(0x80AA1008u, hle_DoStuffAndMarkDead);
}

/* 0x80AA1020: dtor (vtable + 0x48) */
static void sbe_dtor(GM_CTX) {
    I2_FN(0x80AA1020u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80170000u;
        R(5) = 64;
        R(4) = D_80169D20;
        R(6) = 2;
        R(3) = R(3) + 1348;
        BL(0x80AA105Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AA1068u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AA1074u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AA1084u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AA10A0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, sanboel_static_init_a10a0: static initialiser of daEnSanboEl_c: fills two tables of 18 floats at 0x80B1AE48 and 0x80B1AE90 from the constants 0x80AD4430.., then the sFStateID_c states (vtable 0x80B082FC, functions from 0x80B08098) Move 0x80B1AEE8, Vacume, DamageJump, DamageJump_Fin, DamageFall, CriticalFall, FreezeFall 0x80B1B068 (64 bytes apart) and the sFStateVirtualID_c Ice 0x80B1B0A4 (vtable 0x80B082C8, base from fn_3_FEBF0), each named (0x80B081B8..) and registered for destruction) */
static void sbe_staticInit(GM_CTX) {
    I2_FN(0x80AA10A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, SBE_PROFILE);
    R(8) = SBE_RO_4430;
    NV_R(28, SBE_BSS_AE48);
    R(7) = SBE_PTMF;
    R(6) = SBE_PTMF + 12;
    R(5) = SBE_PTMF + 24;
    LFS(16, SBE_RO_4504);
    LFS(11, SBE_RO_44B8);
    NV_R(30, SBE_BSS_AE90);
    LFS(9, SBE_RO_4548);
    NV_R(31, SBE_BSS_AE48);
    LFS(17, SBE_RO_44F0);
    R(4) = SBE_STR_MOVE;
    LFS(18, SBE_RO_4508);
    R(3) = SBE_BSS_AEE8;
    LFS(19, SBE_RO_450C);
    LFS(20, SBE_RO_4510);
    LFS(21, SBE_RO_4514);
    LFS(22, SBE_RO_4518);
    LFS(23, SBE_RO_451C);
    LFS(24, SBE_RO_4520);
    LFS(25, SBE_RO_4524);
    LFS(26, SBE_RO_4528);
    LFS(27, SBE_RO_452C);
    LFS(28, SBE_RO_44D8);
    LFS(29, SBE_RO_4530);
    LFS(30, SBE_RO_4534);
    LFS(31, SBE_RO_4538);
    LFS(13, SBE_RO_453C);
    LFS(12, SBE_RO_4540);
    LFS(10, SBE_RO_4544);
    LFS(8, SBE_RO_44C0);
    LFS(7, SBE_RO_454C);
    LFS(6, SBE_RO_4550);
    LFS(5, SBE_RO_4554);
    LFS(4, SBE_RO_4558);
    LFS(3, SBE_RO_455C);
    LFS(2, SBE_RO_4560);
    LFS(1, SBE_RO_44A0);
    LFS(0, SBE_RO_4564);
    NV_R(27, gm_u32(SBE_PTMF));
    R(12) = gm_u32(SBE_PTMF + 4);
    R(11) = gm_u32(SBE_PTMF + 8);
    R(10) = gm_u32(SBE_PTMF + 12);
    R(9) = gm_u32(SBE_PTMF + 16);
    R(8) = gm_u32(SBE_PTMF + 20);
    R(7) = gm_u32(SBE_PTMF + 24);
    R(6) = gm_u32(SBE_PTMF + 28);
    R(0) = gm_u32(SBE_PTMF + 32);
    STFS(SBE_BSS_AE48, 16);
    STFS(SBE_BSS_AE4C, 17);
    STFS(SBE_BSS_AE50, 18);
    STFS(SBE_BSS_AE54, 19);
    STFS(SBE_BSS_AE58, 20);
    STFS(SBE_BSS_AE5C, 21);
    STFS(SBE_BSS_AE60, 22);
    STFS(SBE_BSS_AE64, 23);
    STFS(SBE_BSS_AE68, 24);
    STFS(SBE_BSS_AE6C, 25);
    STFS(SBE_BSS_AE70, 26);
    STFS(SBE_BSS_AE74, 27);
    STFS(SBE_BSS_AE78, 28);
    STFS(SBE_BSS_AE7C, 29);
    STFS(SBE_BSS_AE80, 30);
    STFS(SBE_BSS_AE84, 31);
    STFS(SBE_BSS_AE88, 13);
    STFS(SBE_BSS_AE8C, 12);
    STFS(SBE_BSS_AE90, 11);
    STFS(SBE_BSS_AE94, 10);
    STFS(SBE_BSS_AE98, 9);
    STFS(SBE_BSS_AE9C, 8);
    STFS(SBE_BSS_AEA0, 11);
    STFS(SBE_BSS_AEA4, 7);
    STFS(SBE_BSS_AEA8, 9);
    STFS(SBE_BSS_AEAC, 6);
    STFS(SBE_BSS_AEB0, 11);
    STFS(SBE_BSS_AEB4, 5);
    STFS(SBE_BSS_AEB8, 9);
    STFS(SBE_BSS_AEBC, 4);
    STFS(SBE_BSS_AEC0, 11);
    STFS(SBE_BSS_AEC4, 3);
    STFS(SBE_BSS_AEC8, 9);
    STFS(SBE_BSS_AECC, 2);
    STFS(SBE_BSS_AED0, 1);
    STFS(SBE_BSS_AED4, 0);
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80AA12BCu, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = SBE_BSS_AEE8;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, SBE_DATA_82FC);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80AA0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = D_80AA1900;
    R(10) = gm_u32(sp + 272);
    R(5) = SBE_BSS_AED8;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(SBE_BSS_AEE8, R(30));
    gm_set_u32(SBE_BSS_AEF4, R(27));
    gm_set_u32(SBE_BSS_AEF8, R(12));
    gm_set_u32(SBE_BSS_AEFC, R(11));
    gm_set_u32(SBE_BSS_AF00, R(10));
    gm_set_u32(SBE_BSS_AF04, R(9));
    gm_set_u32(SBE_BSS_AF08, R(8));
    gm_set_u32(SBE_BSS_AF0C, R(7));
    gm_set_u32(SBE_BSS_AF10, R(6));
    gm_set_u32(SBE_BSS_AF14, R(0));
    BL(0x80AA1324u, __register_global_object_809A2E40);
    R(3) = SBE_PTMF + 36;
    R(6) = SBE_PTMF + 48;
    R(5) = SBE_PTMF + 60;
    NV_R(27, gm_u32(SBE_PTMF + 36));
    R(12) = gm_u32(SBE_PTMF + 40);
    R(4) = SBE_STR_VACUME;
    R(11) = gm_u32(SBE_PTMF + 44);
    R(3) = SBE_BSS_AF28;
    R(10) = gm_u32(SBE_PTMF + 48);
    R(9) = gm_u32(SBE_PTMF + 52);
    R(8) = gm_u32(SBE_PTMF + 56);
    R(7) = gm_u32(SBE_PTMF + 60);
    R(6) = gm_u32(SBE_PTMF + 64);
    R(0) = gm_u32(SBE_PTMF + 68);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80AA1384u, hle___ct__12dStateBase_cFPCc);
    R(3) = SBE_BSS_AF28;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80AA1900;
    R(11) = gm_u32(sp + 256);
    R(5) = SBE_BSS_AF18;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(SBE_BSS_AF28, R(30));
    gm_set_u32(SBE_BSS_AF34, R(27));
    gm_set_u32(SBE_BSS_AF38, R(12));
    gm_set_u32(SBE_BSS_AF3C, R(11));
    gm_set_u32(SBE_BSS_AF40, R(10));
    gm_set_u32(SBE_BSS_AF44, R(9));
    gm_set_u32(SBE_BSS_AF48, R(8));
    gm_set_u32(SBE_BSS_AF4C, R(7));
    gm_set_u32(SBE_BSS_AF50, R(6));
    gm_set_u32(SBE_BSS_AF54, R(0));
    BL(0x80AA13E0u, __register_global_object_809A2E40);
    R(3) = SBE_PTMF + 72;
    R(6) = SBE_PTMF + 84;
    R(5) = SBE_PTMF + 96;
    NV_R(27, gm_u32(SBE_PTMF + 72));
    R(12) = gm_u32(SBE_PTMF + 76);
    R(4) = SBE_STR_DAMAGEJUMP;
    R(11) = gm_u32(SBE_PTMF + 80);
    R(3) = SBE_BSS_AF68;
    R(10) = gm_u32(SBE_PTMF + 84);
    R(9) = gm_u32(SBE_PTMF + 88);
    R(8) = gm_u32(SBE_PTMF + 92);
    R(7) = gm_u32(SBE_PTMF + 96);
    R(6) = gm_u32(SBE_PTMF + 100);
    R(0) = gm_u32(SBE_PTMF + 104);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80AA1440u, hle___ct__12dStateBase_cFPCc);
    R(3) = SBE_BSS_AF68;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80AA1900;
    R(11) = gm_u32(sp + 220);
    R(5) = SBE_BSS_AF58;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(SBE_BSS_AF68, R(30));
    gm_set_u32(SBE_BSS_AF74, R(27));
    gm_set_u32(SBE_BSS_AF78, R(12));
    gm_set_u32(SBE_BSS_AF7C, R(11));
    gm_set_u32(SBE_BSS_AF80, R(10));
    gm_set_u32(SBE_BSS_AF84, R(9));
    gm_set_u32(SBE_BSS_AF88, R(8));
    gm_set_u32(SBE_BSS_AF8C, R(7));
    gm_set_u32(SBE_BSS_AF90, R(6));
    gm_set_u32(SBE_BSS_AF94, R(0));
    BL(0x80AA149Cu, __register_global_object_809A2E40);
    R(3) = SBE_PTMF + 108;
    R(6) = SBE_PTMF + 120;
    R(5) = SBE_PTMF + 132;
    NV_R(27, gm_u32(SBE_PTMF + 108));
    R(12) = gm_u32(SBE_PTMF + 112);
    R(4) = SBE_STR_DAMAGEJUMP_FIN;
    R(11) = gm_u32(SBE_PTMF + 116);
    R(3) = SBE_BSS_AFA8;
    R(10) = gm_u32(SBE_PTMF + 120);
    R(9) = gm_u32(SBE_PTMF + 124);
    R(8) = gm_u32(SBE_PTMF + 128);
    R(7) = gm_u32(SBE_PTMF + 132);
    R(6) = gm_u32(SBE_PTMF + 136);
    R(0) = gm_u32(SBE_PTMF + 140);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80AA14FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = SBE_BSS_AFA8;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80AA1900;
    R(11) = gm_u32(sp + 184);
    R(5) = SBE_BSS_AF98;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(SBE_BSS_AFA8, R(30));
    gm_set_u32(SBE_BSS_AFB4, R(27));
    gm_set_u32(SBE_BSS_AFB8, R(12));
    gm_set_u32(SBE_BSS_AFBC, R(11));
    gm_set_u32(SBE_BSS_AFC0, R(10));
    gm_set_u32(SBE_BSS_AFC4, R(9));
    gm_set_u32(SBE_BSS_AFC8, R(8));
    gm_set_u32(SBE_BSS_AFCC, R(7));
    gm_set_u32(SBE_BSS_AFD0, R(6));
    gm_set_u32(SBE_BSS_AFD4, R(0));
    BL(0x80AA1558u, __register_global_object_809A2E40);
    R(3) = SBE_PTMF + 144;
    R(6) = SBE_PTMF + 156;
    R(5) = SBE_PTMF + 168;
    NV_R(27, gm_u32(SBE_PTMF + 144));
    R(12) = gm_u32(SBE_PTMF + 148);
    R(4) = SBE_STR_DAMAGEFALL;
    R(11) = gm_u32(SBE_PTMF + 152);
    R(3) = SBE_BSS_AFE8;
    R(10) = gm_u32(SBE_PTMF + 156);
    R(9) = gm_u32(SBE_PTMF + 160);
    R(8) = gm_u32(SBE_PTMF + 164);
    R(7) = gm_u32(SBE_PTMF + 168);
    R(6) = gm_u32(SBE_PTMF + 172);
    R(0) = gm_u32(SBE_PTMF + 176);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AA15B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SBE_BSS_AFE8;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80AA1900;
    R(11) = gm_u32(sp + 148);
    R(5) = SBE_BSS_AFD8;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SBE_BSS_AFE8, R(30));
    gm_set_u32(SBE_BSS_AFF4, R(27));
    gm_set_u32(SBE_BSS_AFF8, R(12));
    gm_set_u32(SBE_BSS_AFFC, R(11));
    gm_set_u32(SBE_BSS_B000, R(10));
    gm_set_u32(SBE_BSS_B004, R(9));
    gm_set_u32(SBE_BSS_B008, R(8));
    gm_set_u32(SBE_BSS_B00C, R(7));
    gm_set_u32(SBE_BSS_B010, R(6));
    gm_set_u32(SBE_BSS_B014, R(0));
    BL(0x80AA1614u, __register_global_object_809A2E40);
    R(3) = SBE_PTMF + 180;
    R(6) = SBE_PTMF + 192;
    R(5) = SBE_PTMF + 204;
    NV_R(27, gm_u32(SBE_PTMF + 180));
    R(12) = gm_u32(SBE_PTMF + 184);
    R(4) = SBE_STR_CRITICALFALL;
    R(11) = gm_u32(SBE_PTMF + 188);
    R(3) = SBE_BSS_B028;
    R(10) = gm_u32(SBE_PTMF + 192);
    R(9) = gm_u32(SBE_PTMF + 196);
    R(8) = gm_u32(SBE_PTMF + 200);
    R(7) = gm_u32(SBE_PTMF + 204);
    R(6) = gm_u32(SBE_PTMF + 208);
    R(0) = gm_u32(SBE_PTMF + 212);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AA1674u, hle___ct__12dStateBase_cFPCc);
    R(3) = SBE_BSS_B028;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AA1900;
    R(11) = gm_u32(sp + 112);
    R(5) = SBE_BSS_B018;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SBE_BSS_B028, R(30));
    gm_set_u32(SBE_BSS_B034, R(27));
    gm_set_u32(SBE_BSS_B038, R(12));
    gm_set_u32(SBE_BSS_B03C, R(11));
    gm_set_u32(SBE_BSS_B040, R(10));
    gm_set_u32(SBE_BSS_B044, R(9));
    gm_set_u32(SBE_BSS_B048, R(8));
    gm_set_u32(SBE_BSS_B04C, R(7));
    gm_set_u32(SBE_BSS_B050, R(6));
    gm_set_u32(SBE_BSS_B054, R(0));
    BL(0x80AA16D0u, __register_global_object_809A2E40);
    R(3) = SBE_PTMF + 216;
    R(6) = SBE_PTMF + 228;
    R(5) = SBE_PTMF + 240;
    NV_R(27, gm_u32(SBE_PTMF + 216));
    R(12) = gm_u32(SBE_PTMF + 220);
    R(4) = SBE_STR_FREEZEFALL;
    R(11) = gm_u32(SBE_PTMF + 224);
    R(3) = SBE_BSS_B068;
    R(10) = gm_u32(SBE_PTMF + 228);
    R(9) = gm_u32(SBE_PTMF + 232);
    R(8) = gm_u32(SBE_PTMF + 236);
    R(7) = gm_u32(SBE_PTMF + 240);
    R(6) = gm_u32(SBE_PTMF + 244);
    R(0) = gm_u32(SBE_PTMF + 248);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AA1730u, hle___ct__12dStateBase_cFPCc);
    R(3) = SBE_BSS_B068;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80AA1900;
    R(11) = gm_u32(sp + 76);
    R(5) = SBE_BSS_B058;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SBE_BSS_B068, R(30));
    gm_set_u32(SBE_BSS_B074, R(27));
    gm_set_u32(SBE_BSS_B078, R(12));
    gm_set_u32(SBE_BSS_B07C, R(11));
    gm_set_u32(SBE_BSS_B080, R(10));
    gm_set_u32(SBE_BSS_B084, R(9));
    gm_set_u32(SBE_BSS_B088, R(8));
    gm_set_u32(SBE_BSS_B08C, R(7));
    gm_set_u32(SBE_BSS_B090, R(6));
    gm_set_u32(SBE_BSS_B094, R(0));
    BL(0x80AA178Cu, __register_global_object_809A2E40);
    R(5) = SBE_DATA_8194;
    R(4) = SBE_DATA_81A0;
    R(3) = SBE_DATA_81AC;
    R(11) = gm_u32(SBE_DATA_8194);
    R(10) = gm_u32(SBE_DATA_8198);
    NV_R(27, SBE_STR_ICE);
    R(9) = gm_u32(SBE_DATA_819C);
    R(8) = gm_u32(SBE_DATA_81A0);
    R(7) = gm_u32(SBE_DATA_81A4);
    R(6) = gm_u32(SBE_DATA_81A8);
    R(5) = gm_u32(SBE_DATA_81AC);
    R(4) = gm_u32(SBE_DATA_81B0);
    R(0) = gm_u32(SBE_DATA_81B4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AA17E8u, hle_fn_3_FEBF0);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = SBE_BSS_B0A4;
    BL(0x80AA17F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SBE_BSS_B0A4;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(6) = 0x80B10000u;
    R(12) = gm_u32(sp + 40);
    R(6) = SBE_DATA_82C8;
    R(11) = gm_u32(sp + 20);
    R(4) = 0x80AA0000u;
    R(10) = gm_u32(sp + 24);
    R(4) = D_80AA1960;
    R(9) = gm_u32(sp + 28);
    R(5) = SBE_BSS_B098;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SBE_BSS_B0B0, R(30));
    gm_set_u32(SBE_BSS_B0B4, R(29));
    gm_set_u32(SBE_BSS_B0B8, R(12));
    gm_set_u32(SBE_BSS_B0BC, R(11));
    gm_set_u32(SBE_BSS_B0C0, R(10));
    gm_set_u32(SBE_BSS_B0C4, R(9));
    gm_set_u32(SBE_BSS_B0C8, R(8));
    gm_set_u32(SBE_BSS_B0CC, R(7));
    gm_set_u32(SBE_BSS_B0D0, R(0));
    gm_set_u32(SBE_BSS_B0A4, R(6));
    gm_set_u32(SBE_BSS_B0D4, R(31));
    BL(0x80AA1864u, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* 0x80AA19C0: a state's base StateID (sFStateVirtualID_c: returns lbl_80358004, 0x80358004) - (gm_en_enemies.c, sanboel_base_state_ice_a19c0: returns the state at 0x80358004 (dEn_c's ice state), the base of daEnSanboEl_c::StateID_Ice) */
static void sbe_superID_Ice(GM_CTX) {
    R(3) = D_80358004;
}

/* ================================================================== daEnSanboParts_c (sbp, linked 0x80AA1CB0-0x80AA234F) */

/* 0x80AA1CB0: the profile's build (EN_SANBO_PARTS): new daEnSanboParts_c, its constructor inlined */
static void sbp_build(GM_CTX) {
    I2_FN(0x80AA1CB0u);
    R(3) = 1360;
    BL(0x80AA1CC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AA1CD8u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = SBP_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AA1CECu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80AA1CFCu, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x80AA1D20: create (vtable + 0x8) */
static void sbp_create(GM_CTX) {
    I2_FN(0x80AA1D20u);
    NV_R(31, R(3));
    BL(0x80AA1D38u, hle_fn_3_FEFE0);
    R(3) = 0x80AD0000u;
    R(0) = 2;
    LFS(0, SBP_RO_4594);
    R(5) = 0x80AD0000u;
    STFS(R(31) + AC_SCALE_X, 0);
    R(4) = R(31);
    R(3) = R(31) + 328;
    R(5) = SBP_RO_4570;
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    gm_set_u8(R(31) + 877, R(0));
    BL(0x80AA1D68u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80AA1D70u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = SBP_BSS_B0F8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA1D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AA1DB0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub, adjustFrmHeap */
static void sbp_f1DB0(GM_CTX) {
    I2_FN(0x80AA1DB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, SBP_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AA1DECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = SBP_DATA_8360;
    R(3) = gm_u32(D_8042A038);
    R(4) = SBP_DATA_8370;
    R(3) = R(3) + 4;
    BL(0x80AA1E04u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 4);
    R(4) = SBP_DATA_8358;
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(0) = rotl32(R(0), 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80AA1E20u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AA1E40u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80AA1E48u, hle_sub_80064BD0);
    R(3) = R(30) + 1316;
    BL(0x80AA1E50u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AA1E70: execute (vtable + 0x20) */
static void sbp_execute(GM_CTX) {
    I2_FN(0x80AA1E70u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA1E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AA1EA0: draw (vtable + 0x2C) */
static void sbp_draw(GM_CTX) {
    I2_FN(0x80AA1EA0u);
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
    BL(0x80AA1EF4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80AA1F08u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AA1F1Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AA1F30u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AA1F44u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AA1F50u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80AA1F5Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AA1F68u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA1F7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AA1FA0: deleteReady (vtable + 0x38) */
static void sbp_deleteReady(GM_CTX) {
}

/* 0x80AA1FB0: doDelete (vtable + 0x14) */
static void sbp_doDelete(GM_CTX) {
    I2_FN(0x80AA1FB0u);
    NV_R(31, R(3));
    BL(0x80AA1FC8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA1FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AA2000: initializeState_Wait (daEnSanboParts_c::StateID_Wait) */
static void sbp_initializeState_Wait(GM_CTX) {
}

/* 0x80AA2010: finalizeState_Wait (daEnSanboParts_c::StateID_Wait) */
static void sbp_finalizeState_Wait(GM_CTX) {
}

/* 0x80AA2020: executeState_Wait (daEnSanboParts_c::StateID_Wait) */
static void sbp_executeState_Wait(GM_CTX) {
}

/* 0x80AA2030: eatIn (vtable + 0x80) (dEn_c's slot: eatIn) */
static void sbp_eatIn(GM_CTX) {
    hle_eatIn__5dEn_cFv(ctx, base); return;
}

/* 0x80AA2040: dtor (vtable + 0x48) */
static void sbp_dtor(GM_CTX) {
    I2_FN(0x80AA2040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x80AA2070u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AA207Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AA2088u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AA2098u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AA20C0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, sanboparts_static_init_a20c0: static initialiser of daEnSanboParts_c: its state object Wait 0x80B1B0F8 (vtable 0x80B0863C, functions from 0x80B085F8, name 0x80B0861C) registered for destruction with 0x80AA21D0) */
static void sbp_staticInit(GM_CTX) {
    I2_FN(0x80AA20C0u);
    gptr sp = gm_frame_sp;
    R(7) = SBP_PROFILE;
    R(3) = SBP_PTMF;
    R(6) = SBP_PTMF + 12;
    R(5) = SBP_PTMF + 24;
    R(4) = SBP_STR_WAIT;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(SBP_PTMF));
    R(10) = gm_u32(SBP_PTMF + 12);
    R(12) = gm_u32(SBP_PTMF + 4);
    R(11) = gm_u32(SBP_PTMF + 8);
    R(3) = SBP_BSS_B0F8;
    R(9) = gm_u32(SBP_PTMF + 16);
    R(8) = gm_u32(SBP_PTMF + 20);
    R(7) = gm_u32(SBP_PTMF + 24);
    R(6) = gm_u32(SBP_PTMF + 28);
    R(0) = gm_u32(SBP_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AA2144u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = SBP_BSS_B0F8;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, SBP_DATA_863C);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AA0000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80AA21D0;
    R(9) = gm_u32(sp + 24);
    R(5) = SBP_BSS_B0E8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SBP_BSS_B0F8, R(30));
    gm_set_u32(SBP_BSS_B104, R(31));
    gm_set_u32(SBP_BSS_B108, R(12));
    gm_set_u32(SBP_BSS_B10C, R(11));
    gm_set_u32(SBP_BSS_B110, R(10));
    gm_set_u32(SBP_BSS_B114, R(9));
    gm_set_u32(SBP_BSS_B118, R(8));
    gm_set_u32(SBP_BSS_B11C, R(7));
    gm_set_u32(SBP_BSS_B120, R(6));
    gm_set_u32(SBP_BSS_B124, R(0));
    BL(0x80AA21B0u, __register_global_object_809A2E40);
}

/* ================================================================== daEnSlipPenguin_c (sp, linked 0x80AA2350-0x80AA246F) */

/* 0x80AA2350: the profile's build (EN_SLIP_PENGUIN): new daEnSlipPenguin_c, its constructor inlined */
static void sp_build(GM_CTX) {
    I2_FN(0x80AA2350u);
    R(3) = 1320;
    BL(0x80AA2368u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AA2378u, hle___ct__5dEn_cFv);
        R(3) = SP_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80AA23A0: create (vtable + 0x8) */
static void sp_create(GM_CTX) {
    I2_FN(0x80AA23A0u);
    BL(0x80AA23B0u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80AA23D0: execute (vtable + 0x20) */
static void sp_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80AA23E0: draw (vtable + 0x2C) */
static void sp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80AA23F0: deleteReady (vtable + 0x38) */
static void sp_deleteReady(GM_CTX) {
}

/* 0x80AA2400: doDelete (vtable + 0x14) */
static void sp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AA2410: dtor (vtable + 0x48) */
static void sp_dtor(GM_CTX) {
    I2_FN(0x80AA2410u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80AA243Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AA244Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnSlipPenguin2_c (sp2, linked 0x80AA2470-0x80AA681F) */

/* 0x80AA2470: the profile's build (EN_SLIP_PENGUIN2): new daEnSlipPenguin2_c, its constructor inlined */
static void sp2_build(GM_CTX) {
    I2_FN(0x80AA2470u);
    gptr sp = gm_frame_sp;
    R(3) = 4288;
    BL(0x80AA248Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AA249Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1320;
        R(4) = SP2_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AA24B0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80AA24C0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(24, R(30) + 1416);
        R(3) = R(24);
        BL(0x80AA24CCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = SP2_DATA_5DC0;
        gm_set_u32(R(24) + 0, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x80AA24E4u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1544, R(31));
        R(3) = D_803295D8;
        NV_R(27, R(30) + 1548);
        gm_set_u32(R(30) + 1548, R(3));
        R(3) = R(27) + 12;
        gm_set_u32(R(30) + 1552, R(31));
        gm_set_u32(R(30) + 1556, R(31));
        BL(0x80AA2508u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(26, 0x80AD0000u);
        R(3) = D_80329578;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(29, R(30) + 1592);
        R(4) = 0x80B10000u;
        gm_set_u32(R(27) + 40, R(31));
        NV_R(24, R(29) + 24);
        LFS(0, SP2_RO_4598);
        R(4) = SP2_DATA_8CB0;
        gm_set_u32(R(30) + 1592, R(31));
        R(3) = R(24);
        STFS(R(30) + 1604, 0);
        STFS(R(30) + 1608, 0);
        STFS(R(30) + 1612, 0);
        gm_set_u32(R(30) + 1600, R(4));
        BL(0x80AA254Cu, hle___ct__Q23EGG6EffectFv);
        NV_R(27, 0x80AF0000u);
        R(4) = 0x80B10000u;
        NV_R(27, SP2_DATA_EFF0);
        gm_set_u32(R(24) + 0, R(27));
        LFS(0, SP2_RO_4598);
        NV_R(24, R(29) + 316);
        STFS(R(29) + 304, 0);
        R(4) = SP2_DATA_8CA0;
        R(3) = R(24);
        STFS(R(29) + 308, 0);
        STFS(R(29) + 312, 0);
        gm_set_u32(R(29) + 300, R(4));
        BL(0x80AA2580u, hle___ct__Q23EGG6EffectFv);
        NV_R(28, 0x80330000u);
        R(4) = 0x80B10000u;
        NV_R(28, D_80329958);
        gm_set_u32(R(24) + 0, R(28));
        NV_R(25, R(29) + 628);
        LFS(0, SP2_RO_4598);
        gm_set_u32(R(24) + 276, R(31));
        R(4) = SP2_DATA_8C90;
        R(3) = R(25);
        gm_set_u32(R(24) + 280, R(31));
        gm_set_u8(R(24) + 284, R(31));
        gm_set_u8(R(24) + 285, R(31));
        gm_set_u32(R(24) + 288, R(31));
        gm_set_u32(R(24) + 292, R(31));
        STFS(R(29) + 616, 0);
        STFS(R(29) + 620, 0);
        STFS(R(29) + 624, 0);
        gm_set_u32(R(29) + 612, R(4));
        BL(0x80AA25CCu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(25) + 0, R(27));
        R(4) = 0x80B10000u;
        LFS(0, SP2_RO_4598);
        NV_R(25, R(29) + 920);
        STFS(R(29) + 908, 0);
        R(4) = SP2_DATA_8C80;
        R(3) = R(25);
        STFS(R(29) + 912, 0);
        STFS(R(29) + 916, 0);
        gm_set_u32(R(29) + 904, R(4));
        BL(0x80AA25F8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(25) + 0, R(27));
        R(4) = 0x80B10000u;
        LFS(0, SP2_RO_4598);
        NV_R(25, R(29) + 1212);
        STFS(R(29) + 1200, 0);
        R(4) = SP2_VTABLE4;
        R(3) = R(25);
        STFS(R(29) + 1204, 0);
        STFS(R(29) + 1208, 0);
        gm_set_u32(R(29) + 1196, R(4));
        BL(0x80AA2624u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(25) + 0, R(27));
        R(4) = 0x80B10000u;
        LFS(0, SP2_RO_4598);
        NV_R(25, R(29) + 1504);
        STFS(R(29) + 1492, 0);
        R(4) = SP2_VTABLE3;
        R(3) = R(25);
        STFS(R(29) + 1496, 0);
        STFS(R(29) + 1500, 0);
        gm_set_u32(R(29) + 1488, R(4));
        BL(0x80AA2650u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(25) + 0, R(27));
        R(4) = 0x80B10000u;
        LFS(0, SP2_RO_4598);
        NV_R(25, R(29) + 1796);
        STFS(R(29) + 1784, 0);
        R(4) = SP2_VTABLE2;
        R(3) = R(25);
        STFS(R(29) + 1788, 0);
        STFS(R(29) + 1792, 0);
        gm_set_u32(R(29) + 1780, R(4));
        BL(0x80AA267Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(25) + 0, R(27));
        R(10) = 0x80B10000u;
        LFS(0, SP2_RO_4598);
        R(10) = SP2_VTABLE1;
        STFS(R(29) + 2076, 0);
        R(9) = R(29) + 8;
        R(8) = R(29) + 300;
        R(7) = R(29) + 612;
        STFS(R(29) + 2080, 0);
        R(6) = R(29) + 904;
        R(5) = R(29) + 1196;
        R(4) = R(29) + 1488;
        STFS(R(29) + 2084, 0);
        R(0) = R(29) + 1780;
        R(11) = R(29) + 2072;
        R(3) = R(30) + 3752;
        gm_set_u32(R(29) + 2072, R(10));
        gm_set_u32(R(29) + 2120, R(30));
        gm_set_u32(R(29) + 2088, R(9));
        gm_set_u32(R(29) + 2092, R(8));
        gm_set_u32(R(29) + 2096, R(7));
        gm_set_u32(R(29) + 2100, R(6));
        gm_set_u32(R(29) + 2104, R(5));
        gm_set_u32(R(29) + 2108, R(4));
        gm_set_u32(R(29) + 2112, R(0));
        gm_set_u32(R(29) + 2116, R(11));
        BL(0x80AA26E8u, hle___ct__9dBg_ctr_cFv);
        NV_R(26, R(30) + 3980);
        R(3) = R(26);
        BL(0x80AA26F4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(28));
        gm_set_u32(R(26) + 276, R(31));
        gm_set_u32(R(26) + 280, R(31));
        gm_set_u8(R(26) + 284, R(31));
        gm_set_u8(R(26) + 285, R(31));
        gm_set_u32(R(26) + 288, R(31));
        gm_set_u32(R(26) + 292, R(31));
    }
    R(3) = R(30);
    R(11) = sp + 48;
}

/* 0x80AA2730: (by use) calls cvtSndObjctPos, startSound */
static void sp2_f2730(GM_CTX) {
    I2_FN(0x80AA2730u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(5) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    BL(0x80AA2754u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 620;
    R(6) = 0;
    BL(0x80AA2768u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80AA2780: (by use) calls cvtSndObjctPos, startSound */
static void sp2_f2780(GM_CTX) {
    I2_FN(0x80AA2780u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(5) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    BL(0x80AA27A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 619;
    R(6) = 0;
    BL(0x80AA27B8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80AA27D0: (by use) calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii .. */
static void sp2_f27D0(GM_CTX) {
    I2_FN(0x80AA27D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, SP2_PROFILE);
    NV_R(29, R(4));
    R(4) = SP2_DATA_891C;
    NV_R(28, R(3));
    R(6) = gm_u32(D_8042A038);
    R(5) = SP2_DATA_890C;
    R(3) = R(6) + 4;
    BL(0x80AA2814u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(28);
    R(4) = SP2_DATA_8920;
    BL(0x80AA2824u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 4;
    R(4) = sp + 16;
    R(6) = 36;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AA2848u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 4;
    BL(0x80AA2850u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28);
    R(4) = SP2_DATA_8920;
    BL(0x80AA285Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 68, R(3));
    R(6) = R(29);
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 72;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80AA2884u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 68);
    R(3) = R(28) + 72;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(28) + 4;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x80AA28A4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
}

/* 0x80AA28D0: (by use) calls hle_fn_800B80E0 */
static void sp2_f28D0(GM_CTX) {
    I2_FN(0x80AA28D0u);
    R(5) = 0;
    NV_R(31, R(4));
    R(4) = 2;
    NV_R(30, R(3));
    R(3) = R(3) + 116;
    BL(0x80AA28FCu, hle_fn_800B80E0);
    LFS(0, R(31) + 0);
    R(5) = 0x80B20000u;
    LFS(2, R(31) + 4);
    R(4) = SP2_BSS_B128;
    LFS(1, R(31) + 8);
    R(3) = 0x80AD0000u;
    STFS(R(30) + 2240, 0);
    R(0) = 0;
    LFS(0, SP2_RO_45A0);
    STFS(R(30) + 2244, 2);
    STFS(R(30) + 2248, 1);
    LFS(1, SP2_BSS_B128);
    STFS(R(30) + 2252, 1);
    LFS(1, SP2_BSS_B12C);
    STFS(R(30) + 2256, 1);
    LFS(1, SP2_BSS_B130);
    STFS(R(30) + 2260, 1);
    STFS(R(30) + 2264, 0);
    STFS(R(30) + 2268, 0);
    gm_set_u8(R(30) + 2274, R(0));
    gm_set_u8(R(30) + 2275, R(0));
}

/* 0x80AA2970: (by use) calls setEntryByte34__Q23m3d11anmTexSrt_cFUci, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, hle_fn_800B8250, cvtSndObjctPos, startSound, hle_fn_800B82D0 ..; 3 calls to the row's own; 1 virtual / pointer call */
static void sp2_f2970(GM_CTX) {
    I2_FN(0x80AA2970u);
    gptr sp = gm_frame_sp;
    int skip_80AA2B90 = 0;
    int skip_80AA2C3C = 0;
    NV_R(31, SP2_RO_4598);
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(28, SP2_BSS_B128);
    LFS(0, R(4) + 0);
    STFS(R(3) + 2240, 0);
    R(0) = gm_u8(R(3) + 2275);
    LFS(0, R(4) + 4);
    STFS(R(3) + 2244, 0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, R(4) + 8);
    STFS(R(3) + 2248, 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (!CR_BIT(ctx, 2)) skip_80AA2B90 = 1;
                if (!skip_80AA2B90) {
                    R(0) = gm_u32(R(3) + 116);
                    R(4) = 2;
                    R(0) = R(0) & 0xFFFFFFFDu;
                    { uint32_t ea_ = R(3) + 116; st32(base, ea_, R(0)); R(3) = ea_; }
                    BL(0x80AA2B68u, hle_fn_800B8250);
                    R(3) = R(29) + 116;
                    BL(0x80AA2B70u, hle_fn_800B82D0);
                    LFS(0, SP2_RO_45A0);
                    R(0) = 0;
                    STFS(R(29) + 2264, 0);
                    R(3) = R(30);
                    gm_set_u8(R(29) + 2274, R(0));
                    gm_set_u8(R(29) + 2275, R(0));
                    BL(0x80AA2B8Cu, hle_fn_3_FF960);
                    skip_80AA2C3C = 1;
                }
            }
            if (!skip_80AA2B90 && !skip_80AA2C3C) {
                R(4) = gm_u16(R(3) + 2272);
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + 2272, R(0));
                R(0) = R(0) & 0xFFFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) skip_80AA2C3C = 1;
                if (!skip_80AA2C3C) {
                    R(0) = 0;
                    gm_set_u8(R(3) + 2275, R(0));
                    skip_80AA2C3C = 1;
                }
            }
        }
        if (!skip_80AA2B90 && !skip_80AA2C3C) {
            R(4) = gm_u16(R(3) + 2272);
            R(0) = R(4) - 1;
            gm_set_u16(R(3) + 2272, R(0));
            R(4) = R(0) & 0xFFFFu;
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(4) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, SP2_RO_45A8);
                        STFS(R(3) + 2264, 0);
                        skip_80AA2C3C = 1;
                    }
                    if (!skip_80AA2C3C) {
                        LFS(0, SP2_RO_45A4);
                        STFS(R(3) + 2264, 0);
                        skip_80AA2C3C = 1;
                    }
                }
                if (!skip_80AA2C3C) {
                    LFS(0, SP2_RO_45A0);
                    STFS(R(3) + 2264, 0);
                    skip_80AA2C3C = 1;
                }
            }
            if (!skip_80AA2C3C) {
                R(0) = gm_u32(R(3) + 116);
                R(4) = 3;
                R(0) = R(0) & 0xFFFFFFFDu;
                { uint32_t ea_ = R(3) + 116; st32(base, ea_, R(0)); R(3) = ea_; }
                BL(0x80AA2ABCu, hle_fn_800B8250);
                R(3) = R(29) + 116;
                BL(0x80AA2AC4u, hle_fn_800B82D0);
                LFS(0, SP2_RO_45A0);
                R(5) = 20;
                R(4) = 0;
                R(0) = 3;
                STFS(R(29) + 2264, 0);
                R(3) = R(30);
                gm_set_u16(R(29) + 2272, R(5));
                gm_set_u8(R(29) + 2274, R(4));
                gm_set_u8(R(29) + 2275, R(0));
                BL(0x80AA2AECu, hle_fn_3_FF960);
                skip_80AA2C3C = 1;
            }
        }
    }
    if (!skip_80AA2B90 && !skip_80AA2C3C) {
        R(0) = gm_u16(R(3) + 2272);
        cr_cmp_u(ctx, 0, R(0), 0x186u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
            R(5) = 0;
            R(3) = R(3) + 72;
            BL(0x80AA29E4u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
            LFS(1, SP2_RO_4598);
            R(3) = R(29) + 4;
            R(4) = R(29) + 72;
            BL(0x80AA29F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            R(3) = R(29) + 116;
            R(4) = 0;
            BL(0x80AA2A00u, hle_fn_800B8250);
            R(3) = R(29) + 116;
            R(4) = 1;
            BL(0x80AA2A0Cu, hle_fn_800B8250);
            LFS(0, SP2_BSS_B128);
            R(6) = SP2_BSS_B128;
            STFS(R(29) + 2252, 0);
            R(0) = 1;
            LFS(0, SP2_RO_45A0);
            R(5) = 0x80430000u;
            LFS(1, SP2_BSS_B12C);
            R(4) = R(30);
            STFS(R(29) + 2256, 1);
            R(3) = sp + 8;
            LFS(1, SP2_BSS_B130);
            STFS(R(29) + 2260, 1);
            STFS(R(29) + 2264, 0);
            STFS(R(29) + 2268, 0);
            gm_set_u8(R(29) + 2274, R(0));
            NV_R(28, gm_u32(D_80429D60));
            BL(0x80AA2A50u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 8;
            R(4) = 618;
            R(6) = 0;
            BL(0x80AA2A64u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = gm_u16(R(29) + 2272);
        R(0) = R(3) - 1;
        gm_set_u16(R(29) + 2272, R(0));
        R(0) = R(0) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) skip_80AA2C3C = 1;
        if (!skip_80AA2C3C) {
            R(3) = 90;
            R(0) = 2;
            gm_set_u16(R(29) + 2272, R(3));
            gm_set_u8(R(29) + 2275, R(0));
            skip_80AA2C3C = 1;
        }
    }
    if (!skip_80AA2C3C) {
        cr_cmp_u(ctx, 0, R(0), 0x5u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(3) + 2272);
            cr_cmp_u(ctx, 0, R(0), 0x64u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 116);
                R(4) = 4;
                R(0) = R(0) & 0xFFFFFFFDu;
                { uint32_t ea_ = R(3) + 116; st32(base, ea_, R(0)); R(3) = ea_; }
                BL(0x80AA2BB8u, hle_fn_800B8250);
                LFS(0, SP2_RO_45A0);
                R(3) = R(30);
                STFS(R(29) + 2264, 0);
                STFS(R(29) + 2268, 0);
                BL(0x80AA2BCCu, hle_fn_3_FF9B0);
            }
            LFS(1, R(29) + 2252);
            R(4) = R(28) + 12;
            LFS(0, R(28) + 12);
            R(3) = gm_u16(R(29) + 2272);
            FS(0, F(1) - F(0));
            LFS(3, R(29) + 2256);
            R(3) = R(3) - 1;
            LFS(1, R(29) + 2268);
            STFS(R(29) + 2252, 0);
            R(0) = R(3) & 0xFFFFu;
            CR0(ctx, R(0));
            LFS(0, R(4) + 4);
            LFS(2, R(29) + 2260);
            FS(3, F(3) - F(0));
            LFS(0, R(28) + 36);
            STFS(R(29) + 2256, 3);
            FS(0, F(1) + F(0));
            LFS(1, R(4) + 8);
            FS(1, F(2) - F(1));
            STFS(R(29) + 2268, 0);
            STFS(R(29) + 2260, 1);
            gm_set_u16(R(29) + 2272, R(3));
            if (CR_BIT(ctx, 2)) {
                LFS(0, SP2_RO_45A0);
                R(0) = 0;
                STFS(R(29) + 2264, 0);
                STFS(R(29) + 2268, 0);
                gm_set_u8(R(29) + 2274, R(0));
                gm_set_u8(R(29) + 2275, R(0));
            }
        }
    }
    R(0) = gm_u8(R(29) + 2274);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 72);
        R(3) = R(29) + 72;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA2C5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29) + 116;
    BL(0x80AA2C64u, hle_fn_800B8110);
}

/* 0x80AA2C90: (by use) calls PSMTXTrans, PSMTXConcat, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; 1 virtual / pointer call */
static void sp2_f2C90(GM_CTX) {
    I2_FN(0x80AA2C90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2274);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2240);
        R(3) = sp + 56;
        LFS(2, R(31) + 2244);
        LFS(3, R(31) + 2248);
        BL(0x80AA2CC4u, PSMTXTrans_801C0BD0);
        R(4) = 0x80AD0000u;
        LFS(2, R(31) + 2268);
        LFS(1, R(31) + 2264);
        R(3) = sp + 8;
        LFS(3, SP2_RO_45A0);
        BL(0x80AA2CDCu, PSMTXTrans_801C0BD0);
        R(3) = sp + 56;
        R(4) = sp + 8;
        R(5) = R(3);
        BL(0x80AA2CECu, PSMTXConcat_801C0540);
        R(3) = R(31) + 4;
        R(4) = sp + 56;
        BL(0x80AA2CF8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 4;
        R(4) = R(31) + 2252;
        BL(0x80AA2D04u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(12) = gm_u32(R(31) + 4);
        R(3) = R(31) + 4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA2D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AA2D30: (by use) no calls */
static void sp2_f2D30(GM_CTX) {
    R(4) = 390;
    R(0) = 1;
    gm_set_u16(R(3) + 2272, R(4));
    gm_set_u8(R(3) + 2275, R(0));
}

/* 0x80AA2D50: (by use) no calls */
static void sp2_f2D50(GM_CTX) {
    R(4) = gm_u8(R(3) + 2275);
    R(0) = R(4) + 255;
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 1)) return;
    R(0) = 4;
    gm_set_u8(R(3) + 2275, R(0));
}

/* 0x80AA2D70: (by use) no calls */
static void sp2_f2D70(GM_CTX) {
    R(4) = gm_u8(R(3) + 2275);
    R(0) = R(4) + 255;
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 1)) return;
    R(4) = 100;
    R(0) = 5;
    gm_set_u16(R(3) + 2272, R(4));
    gm_set_u8(R(3) + 2275, R(0));
}

/* 0x80AA2DA0: (by use) 1 call to the row's own; 1 virtual / pointer call */
static void sp2_f2DA0(GM_CTX) {
    I2_FN(0x80AA2DA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 980);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA2DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80AA2DF0u, hle_fn_3_100790);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80AA2E20: (by use) 1 call to the row's own */
static void sp2_f2E20(GM_CTX) {
    I2_FN(0x80AA2E20u);
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x69u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1476;
        BL(0x80AA2E40u, hle_fn_3_FFFA0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80AA2E60: (by use) 2 calls to the row's own */
static void sp2_f2E60(GM_CTX) {
    I2_FN(0x80AA2E60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80AA2E80u, hle_fn_3_FFFD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80AA2E94u, hle_fn_3_100050);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    }
}

/* 0x80AA2EB0: (by use) calls testFlag; 2 calls to the row's own; 1 virtual / pointer call */
static void sp2_f2EB0(GM_CTX) {
    I2_FN(0x80AA2EB0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA2EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u8(R(3) + 0));
        NV_R(31, (uint32_t)(int8_t)R(31));
        cr_cmp_u(ctx, 0, R(31), 0x4u);
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            R(4) = 28;
            BL(0x80AA2F0Cu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(29) + AC_SPEED_X);
                R(3) = R(29);
                gm_set_u8(R(29) + 909, R(31));
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(29) + AC_SPEED_X, 0);
                BL(0x80AA2F2Cu, hle_fn_3_100640);
                return;
            }
        }
    }
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80AA2F3Cu, hle_fn_3_100050);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
}

/* 0x80AA2F60: (by use) 2 calls to the row's own */
static void sp2_f2F60(GM_CTX) {
    I2_FN(0x80AA2F60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80AA2F80u, hle_fn_3_FFFD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80AA2F94u, hle_fn_3_100050);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    }
}

/* 0x80AA2FB0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 call to the row's own */
static void sp2_f2FB0(GM_CTX) {
    I2_FN(0x80AA2FB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, SP2_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AA2FECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = SP2_DATA_8988;
    R(3) = gm_u32(D_8042A038);
    R(4) = SP2_DATA_899C;
    R(3) = R(3) + 4;
    BL(0x80AA3004u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1348, R(3));
    R(3) = R(30) + 1348;
    R(4) = SP2_DATA_89A8;
    BL(0x80AA3014u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1352;
    R(4) = sp + 16;
    R(5) = R(30) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AA3038u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1352;
    BL(0x80AA3040u, hle_sub_80064BD0);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1348;
    R(4) = gm_u32(SP2_RO_45AC);
    BL(0x80AA3050u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(30) + 1320;
    R(7) = 0;
    BL(0x80AA3070u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(30) + 1476;
    R(4) = R(30) + 1320;
    BL(0x80AA307Cu, hle_fn_3_FFA00);
    R(3) = R(30) + 1320;
    BL(0x80AA3084u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AA30A0: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void sp2_f30A0(GM_CTX) {
    I2_FN(0x80AA30A0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = SP2_RO_45AC;
    FU(31) = FU(2);
    R(4) = gm_u32(R(6) + R(0));
    FU(30) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80AA30E4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    BL(0x80AA30FCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80AA310Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 1416;
    BL(0x80AA3118u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80AA3140: (by use) calls fn_80064AF0, PSMTXTrans, PSMTXConcat, applyRotationY, applyRotationX, applyRotationZ .. */
static void sp2_f3140(GM_CTX) {
    I2_FN(0x80AA3140u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, SP2_RO_4598);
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
    BL(0x80AA31A0u, hle_fn_80064AF0);
    LFS(1, sp + 28);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x80AA31B4u, PSMTXTrans_801C0BD0);
    LFS(2, SP2_RO_45A0);
    R(3) = sp + 184;
    LFS(1, R(30) + 3740);
    FU(3) = FU(2);
    BL(0x80AA31C8u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 184;
    R(5) = R(3);
    BL(0x80AA31D8u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AA31ECu, hle_applyRotationY__4mMtxFPs);
    LFS(1, SP2_RO_45A0);
    R(3) = sp + 136;
    LFS(2, SP2_RO_464C);
    FU(3) = FU(1);
    BL(0x80AA3200u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 136;
    R(5) = R(3);
    BL(0x80AA3210u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AA3224u, hle_applyRotationX__4mMtxFPs);
    LFS(1, SP2_RO_45A0);
    R(3) = sp + 88;
    LFS(2, SP2_RO_464C);
    FU(3) = FU(1);
    BL(0x80AA3238u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80AA3248u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AA325Cu, hle_applyRotationZ__4mMtxFPs);
    LFS(1, SP2_RO_45A0);
    R(3) = sp + 40;
    LFS(2, SP2_RO_4650);
    FU(3) = FU(1);
    BL(0x80AA3270u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80AA3280u, PSMTXConcat_801C0540);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 124;
    BL(0x80AA328Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 220;
    BL(0x80AA3298u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1352;
    R(4) = 0;
    BL(0x80AA32A4u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AA32C0: (by use) no calls */
static void sp2_f32C0(GM_CTX) {
    I2_FN(0x80AA32C0u);
    gptr sp = gm_frame_sp;
    LFS(1, R(3) + AC_SPEED_X);
    R(4) = 0x80AD0000u;
    LFS(0, SP2_RO_45A0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(4) = ctx->cr;
    NV_R(31, SP2_RO_4658);
    R(4) = rotl32(R(4), 3) & 0x1u;
    R(0) = gm_u32(SP2_RO_4674);
    NV_R(27, cntlzw(R(4)));
    R(9) = 0x80430000u;
    gm_set_u32(sp + 36, R(0));
    R(8) = 0x80430000u;
    R(7) = 0x80430000u;
    R(12) = gm_u32(SP2_RO_4668);
    R(6) = 0x80430000u;
    R(11) = gm_u32(SP2_RO_466C);
    R(4) = rotl32(R(27), 27) & 0xFFu;
    R(10) = gm_u32(SP2_RO_4670);
    R(5) = 1;
    NV_R(28, gm_u32(SP2_RO_4658));
    NV_R(26, rotl32(R(27), 27) & 0x7FFFFFFu);
    NV_R(29, gm_u32(SP2_RO_465C));
    R(0) = rotl32(R(27), 29) & 0x1FFFFFFCu;
    NV_R(30, gm_u32(SP2_RO_4660));
    R(9) = D_8042C1B0;
    LFS(3, R(9) + R(0));
    NV_R(31, gm_u32(SP2_RO_4664));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    R(0) = gm_u8(sp + 37);
    gm_set_u32(sp + 8, R(28));
    gm_set_u32(sp + 12, R(29));
    gm_set_u32(sp + 16, R(30));
    gm_set_u32(sp + 20, R(31));
    gm_set_u8(R(3) + 1074, R(5));
    STFS(R(3) + 1044, 3);
    STFS(R(3) + 1048, 2);
    STFS(R(3) + 1052, 1);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(12));
    gm_set_u32(R(3) + 1064, R(11));
    gm_set_u32(sp + 28, R(11));
    gm_set_u32(R(3) + 1068, R(10));
    gm_set_u8(R(3) + 1072, R(4));
    gm_set_u8(R(3) + 1073, R(0));
    gm_set_u32(sp + 24, R(12));
    gm_set_u32(sp + 32, R(10));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    gm_set_u8(sp + 36, R(26));
    R(11) = sp + 64;
}

/* 0x80AA33D0: (by use) 1 call to the row's own; 1 virtual / pointer call */
static void sp2_f33D0(GM_CTX) {
    I2_FN(0x80AA33D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA33F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AA33FCu, hle_fn_3_1004F0);
}

/* 0x80AA3410: (by use) calls release, getDamageScore */
static void sp2_f3410(GM_CTX) {
    I2_FN(0x80AA3410u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 4284);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 3752;
        BL(0x80AA343Cu, hle_release__9dBg_ctr_cFv);
        R(0) = gm_u8(R(31) + 909);
        R(3) = -1;
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(31) + 1296;
            BL(0x80AA3454u, hle_getDamageScore__10dEnCombo_cCFv);
        } else {
            R(0) = (uint32_t)(int8_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 50);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31) + 1296;
                BL(0x80AA346Cu, hle_getDamageScore__10dEnCombo_cCFv);
            }
        }
        LFS(1, R(31) + AC_SPEED_X);
        R(4) = 0x80AD0000u;
        LFS(0, SP2_RO_45A0);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(9) = 0x80AD0000u;
        { uint32_t ea_ = SP2_RO_4678; R(27) = gm_u32(ea_); R(9) = ea_; }
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(8) = 0x80430000u;
        R(7) = 0x80430000u;
        R(12) = gm_u32(R(9) + 16);
        NV_R(26, cntlzw(R(0)));
        R(11) = gm_u32(R(9) + 24);
        R(6) = 0x80430000u;
        LFS(2, D_8042C2D4);
        R(5) = 0x80430000u;
        LFS(0, D_8042C2D0);
        R(0) = rotl32(R(26), 27) & 0xFFu;
        NV_R(28, gm_u32(R(9) + 4));
        R(4) = 1;
        NV_R(29, gm_u32(R(9) + 8));
        R(8) = D_8042C1B0;
        NV_R(30, gm_u32(R(9) + 12));
        R(7) = rotl32(R(26), 27) & 0x7FFFFFFu;
        R(10) = gm_u32(R(9) + 28);
        R(9) = rotl32(R(26), 29) & 0x1FFFFFFCu;
        gm_set_u32(sp + 12, R(28));
        LFS(3, R(8) + R(9));
        gm_set_u32(sp + 8, R(27));
        LFS(1, D_8042C2D8);
        gm_set_u32(sp + 16, R(29));
        R(5) = gm_u8(R(31) + 909);
        gm_set_u32(sp + 36, R(10));
        gm_set_u32(sp + 20, R(30));
        gm_set_u32(sp + 24, R(12));
        gm_set_u32(sp + 32, R(11));
        STFS(sp + 8, 3);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
        gm_set_u32(sp + 28, R(3));
        gm_set_u8(sp + 36, R(7));
        gm_set_u8(sp + 37, R(5));
        gm_set_u8(R(31) + 1074, R(4));
        STFS(R(31) + 1044, 3);
        STFS(R(31) + 1048, 2);
        STFS(R(31) + 1052, 1);
        STFS(R(31) + 1056, 0);
        gm_set_u32(R(31) + 1060, R(12));
        gm_set_u32(R(31) + 1064, R(3));
        gm_set_u32(R(31) + 1068, R(11));
        gm_set_u8(R(31) + 1072, R(0));
        gm_set_u8(R(31) + 1073, R(5));
    }
    R(11) = sp + 64;
}

/* 0x80AA3560: (by use) calls calcPlStarCnt, getComboScore, OneofManySoundPlayers; 1 virtual / pointer call */
static void sp2_f3560(GM_CTX) {
    I2_FN(0x80AA3560u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(26, R(4));
    gm_set_u8(R(3) + 4284, R(0));
    NV_R(29, R(3));
    R(3) = R(26);
    BL(0x80AA358Cu, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(4) = R(3);
    R(3) = R(29) + 1296;
    BL(0x80AA3598u, getComboScore__10dEnCombo_cFi_8009F710);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_80429FB0);
        BL(0x80AA35B0u, hle_OneofManySoundPlayers);
    }
    LFS(1, R(29) + AC_SPEED_X);
    R(3) = 0x80AD0000u;
    LFS(0, SP2_RO_45A0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(26) + FB_VTABLE);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 108);
    R(0) = cntlzw(R(0));
    NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA35ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = 0x80AD0000u;
    { uint32_t ea_ = SP2_RO_4698; R(27) = gm_u32(ea_); R(8) = ea_; }
    NV_R(26, gm_u8(R(3) + 0));
    R(6) = 0x80430000u;
    R(10) = gm_u32(R(8) + 16);
    R(5) = 0x80430000u;
    R(9) = gm_u32(R(8) + 24);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    NV_R(28, gm_u32(R(8) + 4));
    R(12) = gm_u32(R(8) + 8);
    R(0) = 1;
    R(11) = gm_u32(R(8) + 12);
    R(7) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(6) = D_8042C1B0;
    R(8) = gm_u32(R(8) + 28);
    gm_set_u32(sp + 36, R(8));
    LFS(3, R(6) + R(7));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 20, R(11));
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(28));
    gm_set_u32(sp + 16, R(12));
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(10));
    gm_set_u32(R(29) + 1064, R(30));
    gm_set_u32(R(29) + 1068, R(9));
    gm_set_u8(R(29) + 1072, R(31));
    gm_set_u8(R(29) + 1073, R(26));
    gm_set_u32(sp + 24, R(10));
    gm_set_u32(sp + 32, R(9));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    gm_set_u32(sp + 28, R(30));
    gm_set_u8(sp + 36, R(31));
    gm_set_u8(sp + 37, R(26));
    R(11) = sp + 64;
}

/* 0x80AA36C0: (by use) calls create */
static void sp2_f36C0(GM_CTX) {
    I2_FN(0x80AA36C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1472);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(31) + 172;
        R(3) = 199;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80AA36F8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 1472, R(0));
        } else {
            R(0) = gm_u32(R(3) + 0);
            gm_set_u32(R(31) + 1472, R(0));
        }
    }
}

/* 0x80AA3730: (by use) calls search, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void sp2_f3730(GM_CTX) {
    I2_FN(0x80AA3730u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1472);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        BL(0x80AA375Cu, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1352;
            R(5) = sp + 8;
            R(4) = 3;
            BL(0x80AA3778u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(0, sp + 8);
            STFS(R(31) + 124, 0);
            LFS(0, sp + 12);
            STFS(R(31) + 128, 0);
            LFS(0, sp + 16);
            STFS(R(31) + 132, 0);
            LFS(0, sp + 20);
            STFS(R(31) + 136, 0);
            LFS(0, sp + 24);
            STFS(R(31) + 140, 0);
            LFS(0, sp + 28);
            STFS(R(31) + 144, 0);
            LFS(0, sp + 32);
            STFS(R(31) + 148, 0);
            LFS(0, sp + 36);
            STFS(R(31) + 152, 0);
            LFS(0, sp + 40);
            STFS(R(31) + 156, 0);
            LFS(0, sp + 44);
            STFS(R(31) + 160, 0);
            LFS(0, sp + 48);
            STFS(R(31) + 164, 0);
            LFS(0, sp + 52);
            STFS(R(31) + 168, 0);
        }
    }
}

/* 0x80AA37F0: (by use) calls search, fn_2_13A4A0 */
static void sp2_f37F0(GM_CTX) {
    I2_FN(0x80AA37F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1472);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        BL(0x80AA3818u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            LFS(1, R(31) + AC_SPEED_X);
            LFS(0, SP2_RO_45A0);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 3) & 0x1u;
            R(0) = cntlzw(R(0));
            R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
            BL(0x80AA3848u, hle_fn_2_13A4A0);
        }
        R(0) = 0;
        gm_set_u32(R(31) + 1472, R(0));
    }
}

/* 0x80AA3870: (by use) calls search, Delete */
static void sp2_f3870(GM_CTX) {
    I2_FN(0x80AA3870u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1472);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        BL(0x80AA3898u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80AA38A4u, hle_Delete__7fBase_cFv);
        }
        R(0) = 0;
        gm_set_u32(R(31) + 1472, R(0));
    }
}

/* 0x80AA38C0: (by use) calls getUnitType */
static void sp2_f38C0(GM_CTX) {
    I2_FN(0x80AA38C0u);
    R(5) = SP2_RO_4598;
    R(4) = SP2_RO_45D8;
    LFS(3, SP2_RO_46B8);
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(3) + AC_POS_Y);
    LFS(4, R(4) + R(0));
    LFS(0, SP2_RO_464C);
    FS(3, F(3) * F(4));
    R(3) = gm_u8(R(3) + 911);
    FS(2, F(2) - F(0));
    FS(1, F(1) + F(3));
    BL(0x80AA3908u, hle_getUnitType__5dBc_cFffUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(3), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(3), 0x20u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(3), 0x2000u);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x80AA3950: (by use) calls getUnitType */
static void sp2_f3950(GM_CTX) {
    I2_FN(0x80AA3950u);
    R(5) = SP2_RO_4598;
    LFS(0, SP2_RO_464C);
    R(4) = SP2_RO_45D8;
    LFS(31, SP2_RO_46BC);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(28, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(29, R(3) + AC_POS_X);
    FS(28, F(28) + F(0));
    LFS(30, R(4) + R(0));
    for (;;) {
        FU(1) = FU(29);
        R(3) = gm_u8(R(30) + 911);
        FU(2) = FU(28);
        BL(0x80AA39C8u, hle_getUnitType__5dBc_cFffUc);
        cr_cmp_u(ctx, 0, R(3), 0x20u);
        if (CR_BIT(ctx, 2)) {
            FS(28, F(28) + F(31));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(3), 0x2u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(3), 0x2000u);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
        NV_R(31, R(31) + 1);
        FS(29, F(29) + F(30));
        cr_cmp_u(ctx, 0, R(31), 0x4u);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80AA3A50: (by use) calls getSakaAngle, SmoothRotation */
static void sp2_f3A50(GM_CTX) {
    I2_FN(0x80AA3A50u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(3) + 840);
        R(3) = R(3) + 492;
        BL(0x80AA3A78u, getSakaAngle__5dBc_cFUc_800708C0);
        R(0) = (uint32_t)(int16_t)R(3);
        R(0) = (uint32_t)-(int32_t)R(0);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        R(4) = (uint32_t)(int16_t)R(0);
    } else {
        R(4) = 0;
    }
    R(3) = R(31) + 256;
    R(5) = 256;
    BL(0x80AA3A9Cu, hle_SmoothRotation__FPsss);
}

/* 0x80AA3AB0: (by use) calls fn_80075230 */
static void sp2_f3AB0(GM_CTX) {
    I2_FN(0x80AA3AB0u);
    int skip_80AA3B10 = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 3772);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = gm_u32(R(4) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 4308);
                R(0) = R(3) & 0x20u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(3) & 0x80000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) skip_80AA3B10 = 1;
                }
                if (!skip_80AA3B10) {
                    R(0) = R(3) & 0x40u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = R(3) & 0x100000u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) skip_80AA3B10 = 1;
                    }
                    if (!skip_80AA3B10) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
        skip_80AA3B10 = 0;
        R(3) = R(4);
        R(4) = R(31) + 3752;
        BL(0x80AA3B1Cu, fn_80075230);
        R(4) = R(3);
    }
    R(3) = 0;
}

/* 0x80AA3B40: (by use) no calls */
static void sp2_f3B40(GM_CTX) {
    R(4) = gm_u32(R(3) + 3768);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = gm_u32(R(4) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
        R(4) = gm_u32(R(4) + 112);
    }
    R(3) = 0;
}

/* 0x80AA3B80: (by use) 3 calls to the row's own */
static void sp2_f3B80(GM_CTX) {
    I2_FN(0x80AA3B80u);
    NV_R(31, R(3));
    BL(0x80AA3B98u, hle_fn_3_100D70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AA3BA8u, hle_fn_3_100CE0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AA3BB8u, hle_fn_3_100640);
    }
}

/* 0x80AA3BD0: (by use) no calls */
static void sp2_f3BD0(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(2, R(4) + AC_POS_Y);
    LFS(0, SP2_RO_46C0);
    LFS(1, R(4) + AC_POS_Z);
    LFS(3, R(4) + AC_POS_X);
    FS(0, F(2) + F(0));
    STFS(R(3) + 0, 3);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 4, 0);
}

/* 0x80AA3C00: (by use) calls set */
static void sp2_f3C00(GM_CTX) {
    I2_FN(0x80AA3C00u);
    R(8) = 0x80AD0000u;
    R(5) = 0x80B20000u;
    R(8) = SP2_RO_4598;
    R(6) = 0x80AA0000u;
    R(7) = 0x80AA0000u;
    NV_R(31, R(3));
    LFS(1, SP2_RO_46C4);
    R(4) = SP2_BSS_B140;
    LFS(0, SP2_BSS_B140);
    R(5) = 0x80AA0000u;
    LFS(4, SP2_RO_45A0);
    R(5) = D_80AA2EB0;
    FS(2, F(1) * F(0));
    LFS(1, SP2_RO_4598);
    LFS(0, SP2_BSS_B144);
    R(4) = R(31);
    R(6) = D_80AA2E60;
    R(7) = D_80AA2F60;
    FS(3, F(2) - F(1));
    R(8) = 1;
    FS(2, F(0) - F(1));
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 3752;
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    BL(0x80AA3C78u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = gm_u8(R(31) + 911);
    R(0) = 1025;
    gm_set_u8(R(31) + 3974, R(3));
    gm_set_u32(R(31) + 3960, R(0));
}

/* 0x80AA3CA0: (by use) calls cvtSndObjctPos, startSound, fn_801995A0; 1 call to the row's own */
static void sp2_f3CA0(GM_CTX) {
    I2_FN(0x80AA3CA0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 24;
    R(4) = R(30);
    BL(0x80AA3CC8u, hle_fn_3_100E00);
    R(0) = gm_u8(R(30) + 4283);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(D_80429D60));
        R(4) = sp + 24;
        BL(0x80AA3CE8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 623;
        R(6) = 0;
        BL(0x80AA3CFCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(3) = 0x80AD0000u;
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, SP2_RO_45A0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    R(3) = 0x80AD0000u;
    LFS(0, SP2_RO_46C8);
    FS(1, F(1) * F(0));
    FU(0) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 1);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 25);
        if (CR_BIT(ctx, 1)) {
            NV_R(29, 25);
        }
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(30) + 0));
        NV_R(30, gm_u32(D_80429D60));
        R(3) = sp + 8;
        R(4) = sp + 24;
        BL(0x80AA3D58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(7) = (uint32_t)(int16_t)R(29);
        R(4) = 622;
        R(8) = 0;
        BL(0x80AA3D74u, fn_801995A0);
    }
}

/* 0x80AA3D90: (by use) no calls */
static void sp2_f3D90(GM_CTX) {
    R(0) = gm_u8(R(3) + 4280);
    R(5) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, SP2_RO_45A0);
        STFS(R(3) + AC_SPEED_X, 0);
        return;
    }
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(4) = SP2_RO_45D0;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
}

/* 0x80AA3DD0: (by use) calls HandleYSpeed, doSpriteMovement, checkFootEnm, cvtSndObjctPos, fn_80198660, SmoothRotation ..; 1 call to the row's own; 1 virtual / pointer call */
static void sp2_f3DD0(GM_CTX) {
    I2_FN(0x80AA3DD0u);
    gptr sp = gm_frame_sp;
    R(12) = gm_u32(R(3) + 1352);
    NV_R(30, 0x80AD0000u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(30, SP2_RO_4598);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA3E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AA3E0Cu, hle_HandleYSpeed);
    R(0) = gm_u8(R(31) + 4280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        LFS(2, R(31) + AC_SPEED_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, SP2_RO_46CC);
            LFS(0, SP2_RO_45A8);
            FS(2, F(2) - F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                FU(2) = FU(0);
            }
        } else {
            LFS(1, SP2_RO_46CC);
            LFS(0, SP2_RO_45A4);
            FS(2, F(2) + F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                FU(2) = FU(0);
            }
        }
        STFS(R(31) + AC_SPEED_X, 2);
    }
    R(3) = R(31);
    BL(0x80AA3E70u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80AA3E78u, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(31);
    NV_R(27, rotl32(R(0), 1) & 0x1u);
    R(4) = R(27);
    BL(0x80AA3E90u, hle_fn_3_100C80);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        NV_R(29, gm_u32(R(31) + 0));
        NV_R(28, gm_u32(D_80429D5C));
        R(3) = sp + 8;
        R(4) = R(31) + 172;
        BL(0x80AA3EB0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = R(29);
        R(6) = sp + 8;
        R(4) = 503;
        R(7) = 0;
        BL(0x80AA3EC8u, fn_80198660);
        LFS(0, SP2_RO_45A0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(31) + 4280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        R(4) = SP2_RO_45D0;
        R(3) = R(31) + 258;
        R(5) = 1366;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
        BL(0x80AA3EF8u, hle_SmoothRotation__FPsss);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + 4280, R(0));
        }
    } else {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80AA3F18u, checkWall__5dBc_cFPf_8006FA40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = 1;
            LFS(0, SP2_RO_45A0);
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(31) + 4280, R(3));
            STFS(R(31) + AC_SPEED_X, 0);
            gm_set_u8(R(31) + 840, R(0));
        }
    }
    R(0) = (uint32_t)-(int32_t)R(27);
    R(0) = R(0) | R(27);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(31) + 4283, R(0));
    R(11) = sp + 48;
}

/* 0x80AA3F70: (by use) calls ActivePhysics_AddToList; 1 virtual / pointer call */
static void sp2_f3F70(GM_CTX) {
    I2_FN(0x80AA3F70u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80AA3F8Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = SP2_BSS_B1E0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA3FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AA3FC0: (by use) calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; 1 virtual / pointer call */
static void sp2_f3FC0(GM_CTX) {
    I2_FN(0x80AA3FC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 24;
    NV_R(31, R(3));
    R(3) = R(3) + 1352;
    BL(0x80AA3FE4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80AA3FF0u, hle_fn_8016F130);
    R(12) = gm_u32(R(31) + 3980);
    R(4) = 0x80B10000u;
    R(3) = R(31) + 3980;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = SP2_DATA_89B0;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA401Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AA4030: create (vtable + 0x8) */
static void sp2_create(GM_CTX) {
    I2_FN(0x80AA4030u);
    gptr sp = gm_frame_sp;
    int skip_80AA4234 = 0;
    int skip_80AA4264 = 0;
    NV_R(29, SP2_RO_4598);
    NV_R(28, R(3));
    BL(0x80AA405Cu, hle_fn_3_1001E0);
    LFS(4, SP2_RO_4598);
    R(4) = R(28);
    LFS(3, SP2_RO_45A0);
    R(3) = R(28) + 492;
    LFS(2, SP2_RO_464C);
    R(5) = SP2_RO_4630;
    LFS(1, SP2_RO_46D0);
    R(7) = SP2_RO_463C;
    LFS(0, SP2_RO_46D4);
    R(6) = 0;
    STFS(R(28) + AC_SCALE_X, 4);
    STFS(R(28) + AC_SCALE_Y, 4);
    STFS(R(28) + AC_SCALE_Z, 4);
    STFS(R(28) + 800, 3);
    STFS(R(28) + 804, 2);
    STFS(R(28) + 792, 1);
    STFS(R(28) + 796, 0);
    STFS(R(28) + 208, 3);
    STFS(R(28) + 212, 2);
    STFS(R(28) + 216, 3);
    BL(0x80AA40B0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = SP2_RO_460C;
    BL(0x80AA40C0u, hle_ActivePhysics_InitWithStruct);
    NV_R(30, 0);
    gm_set_u32(R(28) + 1472, R(30));
    R(4) = R(28);
    R(3) = sp + 8;
    BL(0x80AA40D4u, hle_fn_3_100E00);
    R(3) = R(28) + 1476;
    R(4) = sp + 8;
    BL(0x80AA40E0u, hle_fn_3_FFB00);
    R(3) = R(28);
    BL(0x80AA40E8u, hle_fn_3_100E30);
    R(0) = gm_u32(R(28) + 4);
    NV_R(31, rotl32(R(0), 4) & 0x1u);
    CR0(ctx, R(31));
    R(3) = R(0) & 0x3u;
    R(0) = (uint32_t)-(int32_t)R(31);
    R(0) = R(0) | R(31);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(28) + 4278, R(0));
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (!CR_BIT(ctx, 2)) skip_80AA4234 = 1;
            if (!skip_80AA4234) {
                R(0) = 1;
                gm_set_u8(R(28) + 840, R(0));
                R(3) = 0x80430000u;
                LFS(1, SP2_RO_46BC);
                LFS(0, R(28) + AC_POS_X);
                R(3) = gm_u32(D_80429E00);
                FS(0, F(1) + F(0));
                LFS(1, R(3) + 56);
                cr_fcmp(ctx, 0, F(0), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, SP2_RO_4608);
                    R(3) = R(28);
                    LFS(2, SP2_RO_4604);
                    R(4) = 0;
                    R(5) = 0;
                    BL(0x80AA4228u, hle_fn_3_1002D0);
                    R(3) = R(28);
                    BL(0x80AA4230u, hle_fn_3_1011A0);
                    skip_80AA4264 = 1;
                }
                if (!skip_80AA4264) {
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(4) = 0x80B20000u;
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = SP2_BSS_B160;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AA420Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_80AA4264 = 1;
                }
            }
        }
        if (!skip_80AA4234 && !skip_80AA4264) {
            gm_set_u8(R(28) + 840, R(30));
            R(3) = 0x80430000u;
            LFS(1, R(28) + AC_POS_X);
            R(3) = gm_u32(D_80429E00);
            LFS(0, SP2_RO_46BC);
            LFS(2, R(3) + 64);
            LFS(3, R(3) + 56);
            FS(1, F(1) - F(0));
            FS(0, F(3) + F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, SP2_RO_4608);
                R(3) = R(28);
                LFS(2, SP2_RO_4604);
                R(4) = 0;
                R(5) = 0;
                BL(0x80AA41B0u, hle_fn_3_1002D0);
                R(3) = R(28);
                BL(0x80AA41B8u, hle_fn_3_1011A0);
                skip_80AA4264 = 1;
            }
            if (!skip_80AA4264) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 212);
                R(4) = SP2_BSS_B160;
                ctx->ctr = R(12);
                { ctx->lr = 0x80AA4194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80AA4264 = 1;
            }
        }
    }
    if (!skip_80AA4234 && !skip_80AA4264) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            gm_set_u8(R(28) + 840, R(30));
        } else {
            R(0) = 1;
            gm_set_u8(R(28) + 840, R(0));
        }
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SP2_BSS_B1A0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA413Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_80AA4264 = 1;
    }
    if (!skip_80AA4264) {
        R(3) = R(28);
        R(4) = R(28) + 172;
        BL(0x80AA4240u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(28) + 840, R(3));
        R(3) = R(28);
        LFS(1, SP2_RO_4608);
        R(4) = 0;
        LFS(2, SP2_RO_4604);
        R(5) = 0;
        BL(0x80AA425Cu, hle_fn_3_1002D0);
        R(3) = R(28);
        BL(0x80AA4264u, hle_fn_3_1011A0);
    }
    R(3) = R(28);
    BL(0x80AA426Cu, hle_fn_3_100370);
    R(3) = R(28);
    BL(0x80AA4274u, hle_fn_3_100960);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(5) = gm_u32(D_80429F10);
        R(0) = gm_u8(R(5) + 368);
        cr_cmp_u(ctx, 0, R(0), 0x8u);
        if (!CR_BIT(ctx, 0)) {
            R(4) = gm_u8(R(5) + 368);
            R(3) = 2;
            R(0) = R(4) + 1;
            gm_set_u8(R(5) + 368, R(0));
            return;
        }
        R(3) = gm_u8(R(5) + 368);
        R(0) = R(3) + 1;
        gm_set_u8(R(5) + 368, R(0));
    }
    R(3) = 1;
}

/* 0x80AA42E0: execute (vtable + 0x20) */
static void sp2_execute(GM_CTX) {
    I2_FN(0x80AA42E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80AA42FCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4320u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80AA4328u, hle_fn_3_100DB0);
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x80AA4334u, hle_fn_3_100E00);
        R(3) = R(31) + 1476;
        R(4) = sp + 8;
        BL(0x80AA4340u, hle_fn_3_FFBA0);
        R(3) = R(31);
        BL(0x80AA4348u, hle_fn_3_100370);
        R(0) = gm_u8(R(31) + 4279);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AA435Cu, hle_fn_3_1011F0);
        }
        R(3) = R(31);
        BL(0x80AA4364u, hle_fn_3_100960);
        R(3) = R(31) + 3752;
        BL(0x80AA436Cu, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x80AA4390: draw (vtable + 0x2C) */
static void sp2_draw(GM_CTX) {
    I2_FN(0x80AA4390u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AA43B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SP2_BSS_B160;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA43D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1352);
        R(3) = R(31) + 1352;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA43F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + 1476;
    BL(0x80AA43FCu, hle_fn_3_FFEC0);
    R(3) = 1;
}

/* 0x80AA4420: doDelete (vtable + 0x14) */
static void sp2_doDelete(GM_CTX) {
    I2_FN(0x80AA4420u);
    NV_R(31, R(3));
    BL(0x80AA4438u, hle_fn_3_100AA0);
    R(3) = R(31) + 1592;
    BL(0x80AA4440u, hle_fn_800B81B0);
    R(3) = R(31) + 3752;
    BL(0x80AA4448u, hle_release__9dBg_ctr_cFv);
    R(0) = gm_u8(R(31) + 4278);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(D_80429F10);
        R(3) = gm_u8(R(4) + 368);
        R(0) = R(3) - 1;
        gm_set_u8(R(4) + 368, R(0));
    }
    R(3) = 1;
}

/* 0x80AA4480: Normal_VsEnHitCheck (vtable + 0xF4) */
static void sp2_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80AA4480u);
    gptr sp = gm_frame_sp;
    int skip_80AA455C = 0;
    int skip_80AA457C = 0;
    int skip_80AA4640 = 0;
    int skip_80AA467C = 0;
    int skip_80AA46D4 = 0;
    R(12) = gm_u32(R(3) + 916);
    NV_R(30, 0x80B20000u);
    NV_R(31, 0x80AD0000u);
    NV_R(27, R(3));
    R(12) = gm_u32(R(12) + 40);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, SP2_BSS_B128);
    NV_R(31, SP2_RO_4598);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AA44C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SP2_BSS_B220;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA44D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(27) + 916);
        R(3) = R(27) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA44FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SP2_BSS_B260;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4510u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80AA457C = 1;
    }
    if (!skip_80AA457C) {
        R(0) = gm_u8(R(27) + 4280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80AA46D4 = 1;
        if (!skip_80AA46D4) {
            R(0) = gm_u8(R(27) + 840);
            LFS(1, R(28) + 92);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                LFS(0, SP2_RO_45A0);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) skip_80AA455C = 1;
            }
            if (!skip_80AA455C) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) skip_80AA46D4 = 1;
                if (!skip_80AA46D4) {
                    LFS(0, SP2_RO_45A0);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) skip_80AA46D4 = 1;
                }
            }
            if (!skip_80AA46D4) {
                R(0) = gm_u8(R(27) + 840);
                R(3) = 1;
                LFS(0, SP2_RO_45A0);
                R(0) = R(0) ^ 0x1u;
                gm_set_u8(R(27) + 4280, R(3));
                STFS(R(27) + AC_SPEED_X, 0);
                gm_set_u8(R(27) + 840, R(0));
                R(11) = sp + 32;
                return;
            }
        }
    }
    if (!skip_80AA455C && !skip_80AA46D4) {
        R(12) = gm_u32(R(27) + 916);
        R(3) = R(27) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4590u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SP2_BSS_B1E0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA45A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(26, gm_u32(R(29) + 4));
            R(0) = gm_u16(R(26) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0xC6u);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(26) + 916);
                R(3) = R(26) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AA45D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = SP2_BSS_B220;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AA45ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(26) + 916);
                    R(3) = R(26) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AA4610u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = SP2_BSS_B260;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AA4624u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) skip_80AA4640 = 1;
                }
                if (!skip_80AA4640) {
                    R(3) = R(26);
                    BL(0x80AA463Cu, hle_fn_3_100600);
                    R(11) = sp + 32;
                    return;
                }
            }
            R(0) = gm_u8(R(27) + 4280);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(27) + 840);
                LFS(1, R(28) + 92);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    LFS(0, SP2_RO_45A0);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 1)) skip_80AA467C = 1;
                }
                if (!skip_80AA467C) {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) skip_80AA46D4 = 1;
                    if (!skip_80AA46D4) {
                        LFS(0, SP2_RO_45A0);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) skip_80AA46D4 = 1;
                    }
                }
                if (!skip_80AA46D4) {
                    R(0) = gm_u8(R(27) + 4279);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, SP2_RO_4608);
                        R(3) = R(27);
                        LFS(2, SP2_RO_4604);
                        R(4) = 6;
                        R(5) = 1;
                        BL(0x80AA46A0u, hle_fn_3_1002D0);
                        R(0) = 1;
                        gm_set_u8(R(27) + 4282, R(0));
                    }
                    R(3) = gm_u8(R(27) + 840);
                    R(0) = 1;
                    LFS(0, SP2_RO_45A0);
                    R(3) = R(3) ^ 0x1u;
                    gm_set_u8(R(27) + 840, R(3));
                    STFS(R(27) + AC_SPEED_X, 0);
                    gm_set_u8(R(27) + 4280, R(0));
                    R(11) = sp + 32;
                    return;
                }
            }
            if (!skip_80AA46D4) {
                LFS(0, SP2_RO_45A0);
                STFS(R(27) + AC_SPEED_X, 0);
                R(11) = sp + 32;
                return;
            }
        }
    }
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    BL(0x80AA46E4u, spriteCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C10);
    R(11) = sp + 32;
}

/* 0x80AA4700: Normal_VsPlHitCheck (vtable + 0xF8) */
static void sp2_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80AA4700u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80AA4734u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80AA474Cu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
        }
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = R(31) + 172;
        R(12) = gm_u32(R(12) + 520);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4778u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA478Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SP2_BSS_B1E0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA47A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(28) + 172;
            BL(0x80AA47C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 501;
            R(6) = 0;
            BL(0x80AA47DCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 212);
            R(4) = SP2_BSS_B220;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AA47F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            LFS(0, R(28) + AC_SPEED_Y);
            R(6) = 0x80350000u;
            LFS(1, R(28) + AC_SPEED_X);
            R(3) = R(28);
            STFS(sp + 8, 1);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = D_80357BB4;
            STFS(sp + 12, 0);
            R(7) = 1;
            BL(0x80AA4828u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        }
    }
}

/* 0x80AA4850: hitCallback_PenguinSlide (vtable + 0x124) */
static void sp2_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x80AA4850u);
    int skip_80AA4924 = 0;
    int skip_80AA494C = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AA4888u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SP2_BSS_B2A0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA48A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA48C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SP2_BSS_B2E0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA48DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80AA4924 = 1;
    }
    if (!skip_80AA4924) {
        R(3) = gm_u32(R(31) + 4);
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 980);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4900u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) skip_80AA494C = 1;
        if (!skip_80AA494C) {
            R(3) = R(29) + 3752;
            BL(0x80AA4910u, hle_release__9dBg_ctr_cFv);
            R(3) = R(29);
            R(4) = R(30);
            R(5) = R(31);
            BL(0x80AA4920u, collisionCatA_PenguinMario__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FCC0);
            return;
        }
    }
    if (!skip_80AA494C) {
        NV_R(31, gm_u32(R(31) + 4));
        R(4) = R(29);
        R(5) = 3;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4944u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 15;
        gm_set_u32(R(31) + 4216, R(0));
    }
    R(3) = 1;
}

/* 0x80AA4970: hitCallback_Ice (vtable + 0x134) */
static void sp2_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80AA4970u);
    NV_R(31, SP2_BSS_B128);
    NV_R(30, R(3));
    R(3) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA49A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(5) = 0x80B10000u;
    gm_set_u8(R(30) + 909, R(0));
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = SP2_DATA_8964;
    BL(0x80AA49C0u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30);
    BL(0x80AA49C8u, hle_fn_3_100E30);
    R(3) = R(30) + 3752;
    BL(0x80AA49D0u, hle_entry__9dBg_ctr_cFv);
    R(0) = 0;
    gm_set_u8(R(30) + 4280, R(0));
    R(3) = R(30) + 1476;
    BL(0x80AA49E0u, hle_fn_3_FFF60);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA49F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SP2_BSS_B1E0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA4A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = SP2_BSS_B2E0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4A30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = SP2_BSS_B2A0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA4A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AA4A70: initializeState_Wait (daEnSlipPenguin2_c::StateID_Wait) */
static void sp2_initializeState_Wait(GM_CTX) {
}

/* 0x80AA4A80: finalizeState_Wait (daEnSlipPenguin2_c::StateID_Wait) */
static void sp2_finalizeState_Wait(GM_CTX) {
}

/* 0x80AA4A90: executeState_Wait (daEnSlipPenguin2_c::StateID_Wait) */
static void sp2_executeState_Wait(GM_CTX) {
    I2_FN(0x80AA4A90u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    R(5) = SP2_RO_4598;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(4) = gm_u32(D_80429E00);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(2, R(3) + AC_POS_X);
        LFS(1, SP2_RO_46BC);
        FS(0, F(3) + F(0));
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(1, SP2_RO_4608);
            R(4) = 0;
            LFS(2, SP2_RO_4604);
            R(5) = 0;
            BL(0x80AA4AF8u, hle_fn_3_1002D0);
            R(3) = R(31);
            BL(0x80AA4B00u, hle_fn_3_1011A0);
        }
    } else {
        LFS(1, SP2_RO_46BC);
        LFS(0, R(3) + AC_POS_X);
        LFS(2, R(4) + 56);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(0), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(1, SP2_RO_4608);
            R(4) = 0;
            LFS(2, SP2_RO_4604);
            R(5) = 0;
            BL(0x80AA4B34u, hle_fn_3_1002D0);
            R(3) = R(31);
            BL(0x80AA4B3Cu, hle_fn_3_1011A0);
        }
    }
}

/* 0x80AA4B50: initializeState_Pipe (daEnSlipPenguin2_c::StateID_Pipe) */
static void sp2_initializeState_Pipe(GM_CTX) {
    I2_FN(0x80AA4B50u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, SP2_RO_4598);
    LFS(0, SP2_RO_46D8);
    NV_R(29, R(3));
    LFS(1, SP2_RO_4608);
    STFS(R(3) + AC_POS_Z, 0);
    LFS(2, SP2_RO_4604);
    BL(0x80AA4B90u, hle_fn_3_1002D0);
    NV_R(30, gm_u8(R(29) + 840));
    R(3) = R(29);
    BL(0x80AA4B9Cu, hle_fn_3_1008F0);
    R(5) = rotl32(R(30), 1) & 0xFFFFFFFEu;
    R(4) = SP2_RO_45D0;
    LFS(0, SP2_RO_45A0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = SP2_RO_45E8;
    R(4) = (uint32_t)gm_s16(R(4) + R(5));
    LFS(1, R(3) + R(0));
    R(0) = 13;
    gm_set_u16(R(29) + AC_ANGLE_Y, R(4));
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    gm_set_u16(R(29) + 4276, R(0));
}

/* 0x80AA4BF0: finalizeState_Pipe (daEnSlipPenguin2_c::StateID_Pipe) */
static void sp2_finalizeState_Pipe(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, SP2_RO_46DC);
    STFS(R(3) + AC_POS_Z, 0);
}

/* 0x80AA4C00: executeState_Pipe (daEnSlipPenguin2_c::StateID_Pipe) */
static void sp2_executeState_Pipe(GM_CTX) {
    I2_FN(0x80AA4C00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA4C28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AA4C30u, hle_doSpriteMovement);
    R(3) = (uint32_t)gm_s16(R(31) + 4276);
    R(0) = R(3) - 1;
    gm_set_u16(R(31) + 4276, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AA4C4Cu, hle_fn_3_1011A0);
    }
}

/* 0x80AA4C60: initializeState_Slide (daEnSlipPenguin2_c::StateID_Slide) */
static void sp2_initializeState_Slide(GM_CTX) {
    I2_FN(0x80AA4C60u);
    NV_R(31, SP2_RO_4598);
    NV_R(29, R(3));
    NV_R(30, gm_u8(R(3) + 840));
    BL(0x80AA4C8Cu, hle_fn_3_1008F0);
    R(0) = gm_u8(R(29) + 4280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = rotl32(R(30), 1) & 0xFFFFFFFEu;
        R(4) = SP2_RO_45D0;
        LFS(0, SP2_RO_45A0);
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(3) = SP2_RO_45E8;
        R(4) = (uint32_t)gm_s16(R(4) + R(5));
        LFS(1, R(3) + R(0));
        gm_set_u16(R(29) + AC_ANGLE_Y, R(4));
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        STFS(R(29) + AC_SPEED_Z, 0);
    }
    LFS(0, SP2_RO_46E0);
    R(0) = 0;
    STFS(R(29) + 276, 0);
    gm_set_u8(R(29) + 4279, R(0));
    gm_set_u8(R(29) + 4281, R(0));
    gm_set_u8(R(29) + 4282, R(0));
    gm_set_u8(R(29) + 4285, R(0));
}

/* 0x80AA4D00: finalizeState_Slide (daEnSlipPenguin2_c::StateID_Slide) */
static void sp2_finalizeState_Slide(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, SP2_RO_46E4);
    STFS(R(3) + 276, 0);
    gm_set_u8(R(3) + 4279, R(0));
}

/* 0x80AA4D20: executeState_Slide (daEnSlipPenguin2_c::StateID_Slide) */
static void sp2_executeState_Slide(GM_CTX) {
    I2_FN(0x80AA4D20u);
    gptr sp = gm_frame_sp;
    int skip_80AA4E18 = 0;
    int skip_80AA4EBC = 0;
    R(12) = gm_u32(R(3) + 1352);
    NV_R(31, 0x80AD0000u);
    NV_R(29, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(31, SP2_RO_4598);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA4D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 4282);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 1416;
        BL(0x80AA4D68u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, SP2_RO_4608);
            R(3) = R(29);
            LFS(2, SP2_RO_4604);
            R(4) = 0;
            R(5) = 0;
            BL(0x80AA4D88u, hle_fn_3_1002D0);
            R(0) = 0;
            gm_set_u8(R(29) + 4282, R(0));
        }
    }
    R(0) = gm_u8(R(29) + 4280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 840);
        LFS(2, R(29) + AC_SPEED_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, SP2_RO_46E8);
            LFS(0, SP2_RO_45A0);
            FS(2, F(2) - F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                FU(2) = FU(0);
            }
        } else {
            LFS(1, SP2_RO_46E8);
            LFS(0, SP2_RO_45A0);
            FS(2, F(2) + F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                FU(2) = FU(0);
            }
        }
        STFS(R(29) + AC_SPEED_X, 2);
    }
    R(0) = gm_u8(R(29) + 4285);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 4280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 4281);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) skip_80AA4E18 = 1;
        }
        if (!skip_80AA4E18) {
            R(3) = R(29);
            BL(0x80AA4E18u, hle_HandleYSpeed);
        }
    }
    R(3) = R(29);
    BL(0x80AA4E20u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x80AA4E28u, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(29);
    NV_R(30, rotl32(R(0), 1) & 0x1u);
    R(4) = R(30);
    BL(0x80AA4E40u, hle_fn_3_100C80);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        NV_R(28, gm_u32(R(29) + 0));
        NV_R(27, gm_u32(D_80429D5C));
        R(3) = sp + 8;
        R(4) = R(29) + 172;
        BL(0x80AA4E60u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(5) = R(28);
        R(6) = sp + 8;
        R(4) = 502;
        R(7) = 0;
        BL(0x80AA4E78u, fn_80198660);
        R(0) = gm_u8(R(29) + 4283);
        LFS(0, SP2_RO_45A0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(29) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 4279);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(29) + 4282);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) skip_80AA4EBC = 1;
            }
            if (!skip_80AA4EBC) {
                LFS(1, SP2_RO_4608);
                R(3) = R(29);
                LFS(2, SP2_RO_4604);
                R(4) = 0;
                R(5) = 0;
                BL(0x80AA4EBCu, hle_fn_3_1002D0);
            }
            R(0) = 0;
            gm_set_u8(R(29) + 4279, R(0));
            gm_set_u8(R(29) + 4282, R(0));
        }
        R(0) = 0;
        gm_set_u8(R(29) + 4285, R(0));
    } else {
        R(0) = gm_u8(R(29) + 4283);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(27, gm_u8(R(29) + 4280));
            LFS(0, SP2_RO_45A0);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            STFS(R(29) + AC_SPEED_Y, 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29);
                BL(0x80AA4EFCu, hle_fn_3_100AF0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, 1);
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, SP2_RO_4608);
                R(3) = R(29);
                LFS(2, SP2_RO_4604);
                R(4) = 4;
                R(5) = 0;
                BL(0x80AA4F28u, hle_fn_3_1002D0);
                R(3) = 1;
                R(0) = 0;
                gm_set_u8(R(29) + 4279, R(3));
                gm_set_u8(R(29) + 4282, R(0));
            }
            R(3) = 1;
            R(0) = 10;
            gm_set_u8(R(29) + 4281, R(3));
            gm_set_u8(R(29) + 4285, R(0));
        } else {
            R(3) = gm_u8(R(29) + 4285);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) - 1;
                gm_set_u8(R(29) + 4285, R(0));
            }
        }
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80AA4F6Cu, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u8(R(29) + 4280);
    NV_R(28, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 840);
        R(4) = SP2_RO_45D0;
        R(3) = R(29) + 258;
        R(5) = 1366;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
        BL(0x80AA4F98u, hle_SmoothRotation__FPsss);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, SP2_RO_45A0);
                STFS(R(29) + AC_SPEED_X, 0);
            }
        } else {
            R(4) = gm_u8(R(29) + 840);
            R(0) = 0;
            R(3) = SP2_RO_45E8;
            gm_set_u8(R(29) + 4280, R(0));
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(4));
            STFS(R(29) + AC_SPEED_X, 0);
            gm_set_u8(R(29) + 4281, R(0));
        }
    } else {
        R(0) = (uint32_t)-(int32_t)R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        R(0) = R(0) | R(3);
        NV_R(27, rotl32(R(0), 1) & 0x1u);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80AA4FF4u, hle_fn_3_100B80);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(27, 1);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 4279);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, SP2_RO_4608);
                R(3) = R(29);
                LFS(2, SP2_RO_4604);
                R(4) = 6;
                R(5) = 1;
                BL(0x80AA502Cu, hle_fn_3_1002D0);
                R(0) = 1;
                gm_set_u8(R(29) + 4282, R(0));
            }
            R(0) = gm_u8(R(29) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(29) + 840, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, SP2_RO_45A0);
                STFS(R(29) + AC_SPEED_X, 0);
            }
            R(0) = 1;
            gm_set_u8(R(29) + 4280, R(0));
        }
    }
    R(0) = (uint32_t)-(int32_t)R(30);
    R(0) = R(0) | R(30);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(29) + 4283, R(0));
    R(11) = sp + 48;
}

/* 0x80AA5080: initializeState_Damage (daEnSlipPenguin2_c::StateID_Damage) */
static void sp2_initializeState_Damage(GM_CTX) {
    I2_FN(0x80AA5080u);
    R(4) = 2;
    R(5) = 1;
    NV_R(31, SP2_RO_4598);
    NV_R(30, R(3));
    LFS(1, SP2_RO_4608);
    LFS(2, SP2_RO_4604);
    BL(0x80AA50B4u, hle_fn_3_1002D0);
    R(0) = gm_u8(R(30) + 4280);
    R(3) = gm_u8(R(30) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, SP2_RO_45A0);
        STFS(R(30) + AC_SPEED_X, 0);
    } else {
        R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
        R(3) = SP2_RO_45D0;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    }
    R(3) = R(30);
    BL(0x80AA50E8u, hle_fn_3_100A20);
}

/* 0x80AA5100: finalizeState_Damage (daEnSlipPenguin2_c::StateID_Damage) */
static void sp2_finalizeState_Damage(GM_CTX) {
}

/* 0x80AA5110: executeState_Damage (daEnSlipPenguin2_c::StateID_Damage) */
static void sp2_executeState_Damage(GM_CTX) {
    I2_FN(0x80AA5110u);
    NV_R(31, R(3));
    NV_R(30, SP2_RO_4598);
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA5148u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 4280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        LFS(2, R(31) + AC_SPEED_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, SP2_RO_46EC);
            LFS(0, SP2_RO_45A8);
            FS(2, F(2) - F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 1)) {
                FU(2) = FU(0);
            }
        } else {
            LFS(1, SP2_RO_46EC);
            LFS(0, SP2_RO_45A4);
            FS(2, F(2) + F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                FU(2) = FU(0);
            }
        }
        STFS(R(31) + AC_SPEED_X, 2);
    }
    R(3) = R(31);
    BL(0x80AA51A4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AA51ACu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80AA51B4u, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(31);
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    R(4) = R(29);
    BL(0x80AA51CCu, hle_fn_3_100C80);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, SP2_RO_45A0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(31) + 4280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        R(4) = SP2_RO_45D0;
        R(3) = R(31) + 258;
        R(5) = 1366;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
        BL(0x80AA5204u, hle_SmoothRotation__FPsss);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + 4280, R(0));
        }
    } else {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80AA5224u, checkWall__5dBc_cFPf_8006FA40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = 1;
            LFS(0, SP2_RO_45A0);
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(31) + 4280, R(3));
            STFS(R(31) + AC_SPEED_X, 0);
            gm_set_u8(R(31) + 840, R(0));
        }
    }
    R(3) = R(31) + 1416;
    BL(0x80AA5250u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SP2_BSS_B260;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA5274u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = (uint32_t)-(int32_t)R(29);
    R(0) = R(0) | R(29);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(31) + 4283, R(0));
}

/* 0x80AA52A0: initializeState_Slow (daEnSlipPenguin2_c::StateID_Slow) */
static void sp2_initializeState_Slow(GM_CTX) {
    I2_FN(0x80AA52A0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, SP2_RO_4608);
    R(5) = 0;
    NV_R(31, R(3));
    LFS(2, SP2_RO_4604);
    R(4) = 1;
    BL(0x80AA52D0u, hle_fn_3_1002D0);
    R(3) = R(31);
    BL(0x80AA52D8u, hle_fn_3_100FC0);
}

/* 0x80AA52F0: finalizeState_Slow (daEnSlipPenguin2_c::StateID_Slow) */
static void sp2_finalizeState_Slow(GM_CTX) {
}

/* 0x80AA5300: executeState_Slow (daEnSlipPenguin2_c::StateID_Slow) */
static void sp2_executeState_Slow(GM_CTX) {
    hle_fn_3_101000(ctx, base); return;
}

/* 0x80AA5310: initializeState_IceSlow (daEnSlipPenguin2_c::StateID_IceSlow) */
static void sp2_initializeState_IceSlow(GM_CTX) {
    I2_FN(0x80AA5310u);
    R(4) = 5;
    R(5) = 0;
    NV_R(31, SP2_RO_4598);
    NV_R(30, R(3));
    LFS(1, SP2_RO_4608);
    LFS(2, SP2_RO_4604);
    BL(0x80AA5344u, hle_fn_3_1002D0);
    R(0) = gm_u8(R(30) + 840);
    R(6) = 0;
    R(4) = SP2_RO_46F0;
    R(3) = SP2_RO_45D0;
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(0, R(4) + R(5));
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    gm_set_u16(R(30) + AC_ANGLE_X, R(6));
    STFS(R(30) + AC_SPEED_X, 0);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80AA5390: finalizeState_IceSlow (daEnSlipPenguin2_c::StateID_IceSlow) */
static void sp2_finalizeState_IceSlow(GM_CTX) {
}

/* 0x80AA53A0: executeState_IceSlow (daEnSlipPenguin2_c::StateID_IceSlow) */
static void sp2_executeState_IceSlow(GM_CTX) {
    I2_FN(0x80AA53A0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA53CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80AA53D4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80AA53DCu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80AA53E4u, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = R(30);
        LFS(0, SP2_RO_45A0);
        STFS(R(30) + AC_SPEED_Y, 0);
        BL(0x80AA5408u, hle_fn_3_100ED0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80AA5414u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AA5424u, hle_fn_3_100640);
        R(0) = (uint32_t)-(int32_t)R(31);
        R(0) = R(0) | R(31);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(30) + 4283, R(0));
    } else {
        R(0) = gm_u8(R(30) + 3751);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = 0x80AD0000u;
            R(4) = R(30);
            R(3) = R(30) + 328;
            R(5) = SP2_RO_460C;
            BL(0x80AA5458u, hle_ActivePhysics_InitWithStruct);
            R(3) = R(30) + 3752;
            BL(0x80AA5460u, hle_release__9dBg_ctr_cFv);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = SP2_BSS_B260;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AA547Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = (uint32_t)-(int32_t)R(31);
        R(0) = R(0) | R(31);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(30) + 4283, R(0));
    }
}

/* 0x80AA54B0: initializeState_IceFast (daEnSlipPenguin2_c::StateID_IceFast) */
static void sp2_initializeState_IceFast(GM_CTX) {
    I2_FN(0x80AA54B0u);
    R(4) = 5;
    R(5) = 0;
    NV_R(31, SP2_RO_4598);
    NV_R(30, R(3));
    LFS(1, SP2_RO_4608);
    LFS(2, SP2_RO_4604);
    BL(0x80AA54E4u, hle_fn_3_1002D0);
    R(0) = gm_u8(R(30) + 840);
    R(4) = 0;
    R(5) = SP2_RO_45E8;
    R(3) = SP2_RO_45D0;
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(0, R(5) + R(6));
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    gm_set_u16(R(30) + AC_ANGLE_X, R(4));
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    gm_set_u8(R(30) + 4285, R(4));
}

/* 0x80AA5530: finalizeState_IceFast (daEnSlipPenguin2_c::StateID_IceFast) */
static void sp2_finalizeState_IceFast(GM_CTX) {
}

/* 0x80AA5540: executeState_IceFast (daEnSlipPenguin2_c::StateID_IceFast) */
static void sp2_executeState_IceFast(GM_CTX) {
    I2_FN(0x80AA5540u);
    int skip_80AA55E0 = 0;
    int skip_80AA55F4 = 0;
    NV_R(31, R(3));
    NV_R(29, SP2_RO_4598);
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA5578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 4285);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AA558Cu, hle_HandleYSpeed);
    }
    R(3) = R(31);
    BL(0x80AA5594u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80AA559Cu, checkFootEnm__5dBc_cFv_80072BC0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    NV_R(30, rotl32(R(0), 1) & 0x1u);
    CR0(ctx, R(30));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 4283);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80AA55E0 = 1;
        if (!skip_80AA55E0) {
            LFS(0, SP2_RO_45A0);
            R(0) = 5;
            STFS(R(31) + AC_SPEED_Y, 0);
            gm_set_u8(R(31) + 4285, R(0));
            skip_80AA55F4 = 1;
        }
    }
    if (!skip_80AA55E0 && !skip_80AA55F4) {
        LFS(0, SP2_RO_45A0);
        R(0) = 0;
        STFS(R(31) + AC_SPEED_Y, 0);
        gm_set_u8(R(31) + 4285, R(0));
        skip_80AA55F4 = 1;
    }
    if (!skip_80AA55F4) {
        R(3) = gm_u8(R(31) + 4285);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) - 1;
            gm_set_u8(R(31) + 4285, R(0));
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80AA5600u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AA5610u, hle_fn_3_100640);
        R(0) = (uint32_t)-(int32_t)R(30);
        R(0) = R(0) | R(30);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(31) + 4283, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AA5634u, hle_fn_3_100ED0);
        }
        R(0) = gm_u8(R(31) + 3751);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(31);
            R(3) = R(31) + 328;
            R(5) = SP2_RO_460C;
            BL(0x80AA5650u, hle_ActivePhysics_InitWithStruct);
            R(3) = R(31) + 3752;
            BL(0x80AA5658u, hle_release__9dBg_ctr_cFv);
            LFS(1, SP2_RO_4608);
            R(3) = R(31);
            LFS(2, SP2_RO_4604);
            R(4) = 0;
            R(5) = 0;
            BL(0x80AA5670u, hle_fn_3_1002D0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = SP2_BSS_B1E0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AA568Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = (uint32_t)-(int32_t)R(30);
        R(0) = R(0) | R(30);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(31) + 4283, R(0));
    }
}

/* 0x80AA56C0: initializeState_DieFumi (vtable + 0x16C) */
static void sp2_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80AA56C0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, SP2_RO_4608);
    R(5) = 0;
    NV_R(31, R(3));
    LFS(2, SP2_RO_4604);
    R(4) = 3;
    BL(0x80AA56F0u, hle_fn_3_1002D0);
    R(3) = R(31) + 1476;
    BL(0x80AA56F8u, hle_fn_3_FFF80);
    R(3) = R(31) + 3752;
    BL(0x80AA5700u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80AA5708u, dieFumi_Begin__5dEn_cFv_800A1470);
    R(3) = R(31);
    BL(0x80AA5710u, hle_fn_3_100A20);
}

/* 0x80AA5730: finalizeState_DieFumi (vtable + 0x174) */
static void sp2_finalizeState_DieFumi(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x80AA5740: executeState_DieFumi (vtable + 0x170) */
static void sp2_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80AA5740u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA5768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AA5770u, dieFumi_Execute__5dEn_cFv_800A1600);
}

/* 0x80AA5790: initializeState_DieFall (vtable + 0x178) */
static void sp2_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80AA5790u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, SP2_RO_4608);
    R(5) = 0;
    NV_R(31, R(3));
    LFS(2, SP2_RO_4604);
    R(4) = 3;
    BL(0x80AA57C0u, hle_fn_3_1002D0);
    R(3) = R(31) + 1476;
    BL(0x80AA57C8u, hle_fn_3_FFF80);
    R(3) = R(31) + 3752;
    BL(0x80AA57D0u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80AA57D8u, hle_dieFall_Begin__5dEn_cFv);
    R(3) = R(31);
    BL(0x80AA57E0u, hle_fn_3_100A20);
}

/* 0x80AA5800: finalizeState_DieFall (vtable + 0x180) */
static void sp2_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80AA5810: executeState_DieFall (vtable + 0x17C) */
static void sp2_executeState_DieFall(GM_CTX) {
    I2_FN(0x80AA5810u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80AA5838u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AA5840u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x80AA5860: vf8 (vtable SP2_VTABLE1 + 0x8) */
static void sp2_c1_vf8(GM_CTX) {
    R(6) = R(3);
    R(3) = 0x80B10000u;
    R(5) = R(4);
    R(4) = 0;
    R(7) = R(6) + 4;
    R(3) = SP2_DATA_9090;
    R(6) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x80AA5880: vfC (vtable SP2_VTABLE1 + 0xC) */
static void sp2_c1_vfC(GM_CTX) {
    R(3) = 0;
}

/* 0x80AA5890: vf8 (vtable SP2_VTABLE2 + 0x8) */
static void sp2_c2_vf8(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80B10000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = SP2_DATA_90A8;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA58C0: vfC (vtable SP2_VTABLE2 + 0xC) */
static void sp2_c2_vfC(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + AC_POS_Y);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA58E0: vf8 (vtable SP2_VTABLE3 + 0x8) */
static void sp2_c3_vf8(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80B10000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = SP2_DATA_90B8;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5910: vfC (vtable SP2_VTABLE3 + 0xC) */
static void sp2_c3_vfC(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + AC_POS_Y);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5930: vf8 (vtable SP2_VTABLE4 + 0x8) */
static void sp2_c4_vf8(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80B10000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = SP2_DATA_90CC;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5960: vfC (vtable SP2_VTABLE4 + 0xC) */
static void sp2_c4_vfC(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + AC_POS_Y);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5980: (by use) 1 virtual / pointer call */
static void sp2_f5980(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80B10000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = SP2_DATA_90DC;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA59B0: (by use) 1 virtual / pointer call */
static void sp2_f59B0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + AC_POS_Y);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA59D0: (by use) 1 virtual / pointer call */
static void sp2_f59D0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80B10000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = SP2_DATA_90EC;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5A00: (by use) 1 virtual / pointer call */
static void sp2_f5A00(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + AC_POS_Y);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5A20: (by use) 1 virtual / pointer call */
static void sp2_f5A20(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5A30: (by use) 1 virtual / pointer call */
static void sp2_f5A30(GM_CTX) {
    I2_FN(0x80AA5A30u);
    R(5) = 0x80B10000u;
    R(6) = R(4);
    R(4) = SP2_DATA_90FC;
    R(8) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(3) + 16);
    R(7) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ctx->lr = 0x80AA5A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AA5A80: (by use) 1 virtual / pointer call */
static void sp2_f5A80(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80B10000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = SP2_DATA_9110;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5AB0: (by use) 1 virtual / pointer call */
static void sp2_f5AB0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + AC_POS_Y);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA5AD0: dtor (vtable + 0x48) */
static void sp2_dtor(GM_CTX) {
    I2_FN(0x80AA5AD0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0xF8Cu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80AA5B10u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80AA5B24u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(27) + 3752;
        R(4) = -1;
        BL(0x80AA5B30u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(27); R(31) = a_ + 0x5C4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(29) = a_ + 0x74u; ctx->xer_ca = R(29) < a_; }
            CR0(ctx, R(29));
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(29); R(3) = a_ + 0x6F4u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80AA5B5Cu, hle___dt__Q23EGG6EffectFv);
                        }
                    }
                }
                { uint32_t a_ = R(29); R(3) = a_ + 0x5D0u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80AA5B78u, hle___dt__Q23EGG6EffectFv);
                        }
                    }
                }
                { uint32_t a_ = R(29); R(3) = a_ + 0x4ACu; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80AA5B94u, hle___dt__Q23EGG6EffectFv);
                        }
                    }
                }
                { uint32_t a_ = R(29); R(3) = a_ + 0x388u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80AA5BB0u, hle___dt__Q23EGG6EffectFv);
                        }
                    }
                }
                { uint32_t a_ = R(29); R(3) = a_ + 0x264u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80AA5BCCu, hle___dt__Q23EGG6EffectFv);
                        }
                    }
                }
                { uint32_t a_ = R(29); R(0) = a_ + 0x12Cu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(30) = a_ + 0x10u; ctx->xer_ca = R(30) < a_; }
                    CR0(ctx, R(30));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0x80330000u;
                        R(3) = R(30);
                        R(4) = D_80329958;
                        gm_set_u32(R(30) + 0, R(4));
                        BL(0x80AA5BF0u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(30);
                            R(4) = 0;
                            BL(0x80AA5C04u, hle___dt__Q23EGG6EffectFv);
                        }
                    }
                }
                { uint32_t a_ = R(29); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80AA5C20u, hle___dt__Q23EGG6EffectFv);
                        }
                    }
                }
            }
            R(3) = R(31) + 72;
            R(4) = -1;
            BL(0x80AA5C2Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(31) + 4;
            R(4) = -1;
            BL(0x80AA5C38u, hle___dt__Q23m3d5mdl_cFv);
        }
        { uint32_t a_ = R(27); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AA5C48u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(27) + 1352;
        R(4) = -1;
        BL(0x80AA5C54u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1320;
        R(4) = -1;
        BL(0x80AA5C60u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(27);
        R(4) = 0;
        BL(0x80AA5C6Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(27);
            BL(0x80AA5C7Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(27);
    R(11) = sp + 32;
}

/* 0x80AA5CA0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, slippenguin2_static_init_a5ca0: static initialiser of daEnSlipPenguin2_c: a few vectors at 0x80B1B128.. from constants, the sFStateID_c states (vtable 0x80B0905C, functions from 0x80B08DA0) Wait 0x80B1B160, Pipe 0x80B1B1A0, Slide 0x80B1B1E0, Damage 0x80B1B220, Slow 0x80B1B260, IceSlow 0x80B1B2A0, IceFast 0x80B1B2E0, then the sFStateVirtualID_c DieFumi 0x80B1B31C and DieFall 0x80B1B35C (vtable 0x80B09028, bases from fn_3_103760 / fn_3_103750), each named (0x80B08EE4..) and registered for destruction) */
static void sp2_staticInit(GM_CTX) {
    I2_FN(0x80AA5CA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    NV_R(28, 0x80B20000u);
    NV_R(31, SP2_RO_4598);
    NV_R(29, 0x80B10000u);
    LFS(5, SP2_RO_46F8);
    NV_R(29, SP2_PROFILE);
    LFS(1, SP2_RO_4700);
    NV_R(28, SP2_BSS_B128);
    LFS(4, SP2_RO_46FC);
    R(3) = SP2_BSS_B128;
    FS(0, F(5) * F(1));
    R(8) = SP2_BSS_B134;
    FS(2, F(4) * F(1));
    STFS(SP2_BSS_B128, 5);
    R(9) = gm_u32(SP2_RO_459C);
    R(7) = SP2_PTMF;
    STFS(SP2_BSS_B12C, 4);
    R(5) = SP2_PTMF + 24;
    NV_R(26, gm_u32(SP2_PTMF));
    R(6) = SP2_PTMF + 12;
    STFS(SP2_BSS_B130, 5);
    NV_R(30, SP2_BSS_B140);
    LFS(1, SP2_RO_46C4);
    NV_R(27, SP2_DATA_8964);
    STFS(SP2_BSS_B134, 0);
    R(4) = SP2_STR_WAIT;
    LFS(3, SP2_RO_4704);
    R(3) = SP2_BSS_B160;
    STFS(SP2_BSS_B138, 2);
    R(12) = gm_u32(SP2_PTMF + 4);
    STFS(SP2_BSS_B13C, 0);
    R(11) = gm_u32(SP2_PTMF + 8);
    LFS(2, R(9) + 4);
    LFS(0, R(9) + 0);
    FS(7, F(2) * F(4));
    LFS(2, R(9) + 8);
    FS(6, F(0) * F(5));
    R(10) = gm_u32(SP2_PTMF + 12);
    FS(5, F(2) * F(5));
    R(9) = gm_u32(SP2_PTMF + 16);
    FS(4, F(1) * F(7));
    R(8) = gm_u32(SP2_PTMF + 20);
    LFS(2, SP2_RO_46C0);
    FS(1, F(1) * F(6));
    LFS(0, SP2_RO_4708);
    FS(3, F(4) / F(3));
    R(7) = gm_u32(SP2_PTMF + 24);
    R(6) = gm_u32(SP2_PTMF + 28);
    R(0) = gm_u32(SP2_PTMF + 32);
    STFS(SP2_BSS_B140, 6);
    STFS(SP2_BSS_B144, 7);
    FS(1, F(0) + F(1));
    STFS(SP2_BSS_B148, 5);
    FS(2, F(2) + F(4));
    FS(0, F(0) + F(4));
    STFS(SP2_BSS_B14C, 3);
    STFS(SP2_DATA_8968, 2);
    STFS(SP2_DATA_896C, 1);
    STFS(SP2_DATA_8970, 0);
    gm_set_u32(sp + 296, R(26));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80AA5DC8u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B10000u);
    R(3) = SP2_BSS_B160;
    NV_R(26, gm_u32(sp + 320));
    NV_R(31, SP2_DATA_905C);
    R(12) = gm_u32(sp + 324);
    NV_R(30, 0x80AA0000u);
    R(11) = gm_u32(sp + 328);
    R(4) = D_80AA6460;
    R(10) = gm_u32(sp + 308);
    R(5) = SP2_BSS_B150;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(SP2_BSS_B160, R(31));
    gm_set_u32(SP2_BSS_B16C, R(26));
    gm_set_u32(SP2_BSS_B170, R(12));
    gm_set_u32(SP2_BSS_B174, R(11));
    gm_set_u32(SP2_BSS_B178, R(10));
    gm_set_u32(SP2_BSS_B17C, R(9));
    gm_set_u32(SP2_BSS_B180, R(8));
    gm_set_u32(SP2_BSS_B184, R(7));
    gm_set_u32(SP2_BSS_B188, R(6));
    gm_set_u32(SP2_BSS_B18C, R(0));
    BL(0x80AA5E30u, __register_global_object_809A2E40);
    R(3) = SP2_PTMF + 36;
    R(6) = SP2_PTMF + 48;
    R(5) = SP2_PTMF + 60;
    NV_R(26, gm_u32(SP2_PTMF + 36));
    R(12) = gm_u32(SP2_PTMF + 40);
    R(4) = SP2_STR_PIPE;
    R(11) = gm_u32(SP2_PTMF + 44);
    R(3) = SP2_BSS_B1A0;
    R(10) = gm_u32(SP2_PTMF + 48);
    R(9) = gm_u32(SP2_PTMF + 52);
    R(8) = gm_u32(SP2_PTMF + 56);
    R(7) = gm_u32(SP2_PTMF + 60);
    R(6) = gm_u32(SP2_PTMF + 64);
    R(0) = gm_u32(SP2_PTMF + 68);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80AA5E90u, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B1A0;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = D_80AA6460;
    R(11) = gm_u32(sp + 292);
    R(5) = SP2_BSS_B190;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(SP2_BSS_B1A0, R(31));
    gm_set_u32(SP2_BSS_B1AC, R(26));
    gm_set_u32(SP2_BSS_B1B0, R(12));
    gm_set_u32(SP2_BSS_B1B4, R(11));
    gm_set_u32(SP2_BSS_B1B8, R(10));
    gm_set_u32(SP2_BSS_B1BC, R(9));
    gm_set_u32(SP2_BSS_B1C0, R(8));
    gm_set_u32(SP2_BSS_B1C4, R(7));
    gm_set_u32(SP2_BSS_B1C8, R(6));
    gm_set_u32(SP2_BSS_B1CC, R(0));
    BL(0x80AA5EECu, __register_global_object_809A2E40);
    R(3) = SP2_PTMF + 72;
    R(6) = SP2_PTMF + 84;
    R(5) = SP2_PTMF + 96;
    NV_R(26, gm_u32(SP2_PTMF + 72));
    R(12) = gm_u32(SP2_PTMF + 76);
    R(4) = SP2_STR_SLIDE;
    R(11) = gm_u32(SP2_PTMF + 80);
    R(3) = SP2_BSS_B1E0;
    R(10) = gm_u32(SP2_PTMF + 84);
    R(9) = gm_u32(SP2_PTMF + 88);
    R(8) = gm_u32(SP2_PTMF + 92);
    R(7) = gm_u32(SP2_PTMF + 96);
    R(6) = gm_u32(SP2_PTMF + 100);
    R(0) = gm_u32(SP2_PTMF + 104);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80AA5F4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B1E0;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80AA6460;
    R(11) = gm_u32(sp + 256);
    R(5) = SP2_BSS_B1D0;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(SP2_BSS_B1E0, R(31));
    gm_set_u32(SP2_BSS_B1EC, R(26));
    gm_set_u32(SP2_BSS_B1F0, R(12));
    gm_set_u32(SP2_BSS_B1F4, R(11));
    gm_set_u32(SP2_BSS_B1F8, R(10));
    gm_set_u32(SP2_BSS_B1FC, R(9));
    gm_set_u32(SP2_BSS_B200, R(8));
    gm_set_u32(SP2_BSS_B204, R(7));
    gm_set_u32(SP2_BSS_B208, R(6));
    gm_set_u32(SP2_BSS_B20C, R(0));
    BL(0x80AA5FA8u, __register_global_object_809A2E40);
    R(3) = SP2_PTMF + 108;
    R(6) = SP2_PTMF + 120;
    R(5) = SP2_PTMF + 132;
    NV_R(26, gm_u32(SP2_PTMF + 108));
    R(12) = gm_u32(SP2_PTMF + 112);
    R(4) = SP2_STR_DAMAGE;
    R(11) = gm_u32(SP2_PTMF + 116);
    R(3) = SP2_BSS_B220;
    R(10) = gm_u32(SP2_PTMF + 120);
    R(9) = gm_u32(SP2_PTMF + 124);
    R(8) = gm_u32(SP2_PTMF + 128);
    R(7) = gm_u32(SP2_PTMF + 132);
    R(6) = gm_u32(SP2_PTMF + 136);
    R(0) = gm_u32(SP2_PTMF + 140);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80AA6008u, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B220;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80AA6460;
    R(11) = gm_u32(sp + 220);
    R(5) = SP2_BSS_B210;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(SP2_BSS_B220, R(31));
    gm_set_u32(SP2_BSS_B22C, R(26));
    gm_set_u32(SP2_BSS_B230, R(12));
    gm_set_u32(SP2_BSS_B234, R(11));
    gm_set_u32(SP2_BSS_B238, R(10));
    gm_set_u32(SP2_BSS_B23C, R(9));
    gm_set_u32(SP2_BSS_B240, R(8));
    gm_set_u32(SP2_BSS_B244, R(7));
    gm_set_u32(SP2_BSS_B248, R(6));
    gm_set_u32(SP2_BSS_B24C, R(0));
    BL(0x80AA6064u, __register_global_object_809A2E40);
    R(3) = SP2_PTMF + 144;
    R(6) = SP2_PTMF + 156;
    R(5) = SP2_PTMF + 168;
    NV_R(26, gm_u32(SP2_PTMF + 144));
    R(12) = gm_u32(SP2_PTMF + 148);
    R(4) = SP2_STR_SLOW;
    R(11) = gm_u32(SP2_PTMF + 152);
    R(3) = SP2_BSS_B260;
    R(10) = gm_u32(SP2_PTMF + 156);
    R(9) = gm_u32(SP2_PTMF + 160);
    R(8) = gm_u32(SP2_PTMF + 164);
    R(7) = gm_u32(SP2_PTMF + 168);
    R(6) = gm_u32(SP2_PTMF + 172);
    R(0) = gm_u32(SP2_PTMF + 176);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80AA60C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B260;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80AA6460;
    R(11) = gm_u32(sp + 184);
    R(5) = SP2_BSS_B250;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(SP2_BSS_B260, R(31));
    gm_set_u32(SP2_BSS_B26C, R(26));
    gm_set_u32(SP2_BSS_B270, R(12));
    gm_set_u32(SP2_BSS_B274, R(11));
    gm_set_u32(SP2_BSS_B278, R(10));
    gm_set_u32(SP2_BSS_B27C, R(9));
    gm_set_u32(SP2_BSS_B280, R(8));
    gm_set_u32(SP2_BSS_B284, R(7));
    gm_set_u32(SP2_BSS_B288, R(6));
    gm_set_u32(SP2_BSS_B28C, R(0));
    BL(0x80AA6120u, __register_global_object_809A2E40);
    R(3) = SP2_PTMF + 180;
    R(6) = SP2_PTMF + 192;
    R(5) = SP2_PTMF + 204;
    NV_R(26, gm_u32(SP2_PTMF + 180));
    R(12) = gm_u32(SP2_PTMF + 184);
    R(4) = SP2_STR_ICESLOW;
    R(11) = gm_u32(SP2_PTMF + 188);
    R(3) = SP2_BSS_B2A0;
    R(10) = gm_u32(SP2_PTMF + 192);
    R(9) = gm_u32(SP2_PTMF + 196);
    R(8) = gm_u32(SP2_PTMF + 200);
    R(7) = gm_u32(SP2_PTMF + 204);
    R(6) = gm_u32(SP2_PTMF + 208);
    R(0) = gm_u32(SP2_PTMF + 212);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AA6180u, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B2A0;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80AA6460;
    R(11) = gm_u32(sp + 148);
    R(5) = SP2_BSS_B290;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SP2_BSS_B2A0, R(31));
    gm_set_u32(SP2_BSS_B2AC, R(26));
    gm_set_u32(SP2_BSS_B2B0, R(12));
    gm_set_u32(SP2_BSS_B2B4, R(11));
    gm_set_u32(SP2_BSS_B2B8, R(10));
    gm_set_u32(SP2_BSS_B2BC, R(9));
    gm_set_u32(SP2_BSS_B2C0, R(8));
    gm_set_u32(SP2_BSS_B2C4, R(7));
    gm_set_u32(SP2_BSS_B2C8, R(6));
    gm_set_u32(SP2_BSS_B2CC, R(0));
    BL(0x80AA61DCu, __register_global_object_809A2E40);
    R(3) = SP2_PTMF + 216;
    R(6) = SP2_PTMF + 228;
    R(5) = SP2_PTMF + 240;
    NV_R(26, gm_u32(SP2_PTMF + 216));
    R(12) = gm_u32(SP2_PTMF + 220);
    R(4) = SP2_STR_ICEFAST;
    R(11) = gm_u32(SP2_PTMF + 224);
    R(3) = SP2_BSS_B2E0;
    R(10) = gm_u32(SP2_PTMF + 228);
    R(9) = gm_u32(SP2_PTMF + 232);
    R(8) = gm_u32(SP2_PTMF + 236);
    R(7) = gm_u32(SP2_PTMF + 240);
    R(6) = gm_u32(SP2_PTMF + 244);
    R(0) = gm_u32(SP2_PTMF + 248);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AA623Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B2E0;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AA6460;
    R(11) = gm_u32(sp + 112);
    R(5) = SP2_BSS_B2D0;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SP2_BSS_B2E0, R(31));
    gm_set_u32(SP2_BSS_B2EC, R(26));
    gm_set_u32(SP2_BSS_B2F0, R(12));
    gm_set_u32(SP2_BSS_B2F4, R(11));
    gm_set_u32(SP2_BSS_B2F8, R(10));
    gm_set_u32(SP2_BSS_B2FC, R(9));
    gm_set_u32(SP2_BSS_B300, R(8));
    gm_set_u32(SP2_BSS_B304, R(7));
    gm_set_u32(SP2_BSS_B308, R(6));
    gm_set_u32(SP2_BSS_B30C, R(0));
    BL(0x80AA6298u, __register_global_object_809A2E40);
    R(5) = SP2_DATA_8E9C;
    R(4) = SP2_DATA_8EA8;
    R(3) = SP2_DATA_8EB4;
    R(11) = gm_u32(SP2_DATA_8E9C);
    R(10) = gm_u32(SP2_DATA_8EA0);
    NV_R(27, SP2_STR_DIEFUMI);
    R(9) = gm_u32(SP2_DATA_8EA4);
    R(8) = gm_u32(SP2_DATA_8EA8);
    R(7) = gm_u32(SP2_DATA_8EAC);
    R(6) = gm_u32(SP2_DATA_8EB0);
    R(5) = gm_u32(SP2_DATA_8EB4);
    R(4) = gm_u32(SP2_DATA_8EB8);
    R(0) = gm_u32(SP2_DATA_8EBC);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AA62F4u, hle_fn_3_103760);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SP2_BSS_B31C;
    BL(0x80AA6304u, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B31C;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, SP2_DATA_9028);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80AA0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80AA64C0;
    R(8) = gm_u32(sp + 64);
    R(5) = SP2_BSS_B310;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SP2_BSS_B328, R(27));
    gm_set_u32(SP2_BSS_B32C, R(12));
    gm_set_u32(SP2_BSS_B330, R(11));
    gm_set_u32(SP2_BSS_B334, R(10));
    gm_set_u32(SP2_BSS_B338, R(9));
    gm_set_u32(SP2_BSS_B33C, R(8));
    gm_set_u32(SP2_BSS_B340, R(7));
    gm_set_u32(SP2_BSS_B344, R(6));
    gm_set_u32(SP2_BSS_B348, R(0));
    gm_set_u32(SP2_BSS_B31C, R(30));
    gm_set_u32(SP2_BSS_B34C, R(26));
    BL(0x80AA6370u, __register_global_object_809A2E40);
    R(5) = SP2_DATA_8EC0;
    R(4) = SP2_DATA_8ECC;
    R(3) = SP2_DATA_8ED8;
    R(11) = gm_u32(SP2_DATA_8EC0);
    R(10) = gm_u32(SP2_DATA_8EC4);
    NV_R(27, SP2_STR_DIEFALL);
    R(9) = gm_u32(SP2_DATA_8EC8);
    R(8) = gm_u32(SP2_DATA_8ECC);
    R(7) = gm_u32(SP2_DATA_8ED0);
    R(6) = gm_u32(SP2_DATA_8ED4);
    R(5) = gm_u32(SP2_DATA_8ED8);
    R(4) = gm_u32(SP2_DATA_8EDC);
    R(0) = gm_u32(SP2_DATA_8EE0);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AA63CCu, hle_fn_3_103750);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = SP2_BSS_B35C;
    BL(0x80AA63DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = SP2_BSS_B35C;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80AA64C0;
    R(11) = gm_u32(sp + 40);
    R(5) = SP2_BSS_B350;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SP2_BSS_B368, R(27));
    gm_set_u32(SP2_BSS_B36C, R(12));
    gm_set_u32(SP2_BSS_B370, R(11));
    gm_set_u32(SP2_BSS_B374, R(10));
    gm_set_u32(SP2_BSS_B378, R(9));
    gm_set_u32(SP2_BSS_B37C, R(8));
    gm_set_u32(SP2_BSS_B380, R(7));
    gm_set_u32(SP2_BSS_B384, R(6));
    gm_set_u32(SP2_BSS_B388, R(0));
    gm_set_u32(SP2_BSS_B35C, R(30));
    gm_set_u32(SP2_BSS_B38C, R(29));
    BL(0x80AA643Cu, __register_global_object_809A2E40);
    R(11) = sp + 368;
}

/* 0x80AA6520: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, slippenguin2_base_state_diefall_a6520: returns dEn_c::StateID_DieFall 0x80357BF4, the base of daEnSlipPenguin2_c::StateID_DieFall) */
static void sp2_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80AA6530: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFumi__5dEn_c, 0x80357BB4) - (gm_en_enemies.c, slippenguin2_base_state_diefumi_a6530: returns dEn_c::StateID_DieFumi 0x80357BB4, the base of daEnSlipPenguin2_c::StateID_DieFumi) */
static void sp2_superID_DieFumi(GM_CTX) {
    R(3) = D_80357BB4;
}

/* ================================================================== daEnSnakeBlock_c (snk, linked 0x80AA6820-0x80AA972F) */

/* 0x80AA6820: the profile's build (EN_SNAKEBLOCK): new daEnSnakeBlock_c, its constructor inlined */
static void snk_build(GM_CTX) {
    I2_FN(0x80AA6820u);
    R(3) = 11072;
    BL(0x80AA6838u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AA6848u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = SNK_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AA685Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80AA0000u;
        R(5) = 0x80AA0000u;
        R(3) = R(31) + 1344;
        R(6) = 444;
        R(4) = D_80AA68D0;
        R(5) = D_80AA6B00;
        R(7) = 2;
        BL(0x80AA687Cu, __construct_array_802DC9A0);
        R(4) = 0x80AA0000u;
        R(5) = 0x80AA0000u;
        R(3) = R(31) + 2232;
        R(6) = 440;
        R(4) = D_80AA69A0;
        R(5) = D_80AA6A60;
        R(7) = 20;
        BL(0x80AA689Cu, __construct_array_802DC9A0);
        R(0) = 0;
        gm_set_u32(R(31) + 11036, R(0));
        gm_set_u32(R(31) + 11040, R(0));
        gm_set_u16(R(31) + 11044, R(0));
    }
    R(3) = R(31);
}

/* 0x80AA68D0: (by use) calls __ct__Q23m3d5mdl_cFv, __ct */
static void snk_f68D0(GM_CTX) {
    I2_FN(0x80AA68D0u);
    R(4) = SNK_DATA_9404;
    NV_R(30, 0);
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(30));
    R(3) = R(3) + 8;
    BL(0x80AA6908u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, 0x80330000u);
    gm_set_u32(R(29) + 76, R(30));
    NV_R(31, D_803295D8);
    R(3) = R(29) + 84;
    gm_set_u32(R(29) + 72, R(31));
    gm_set_u32(R(29) + 80, R(30));
    BL(0x80AA6924u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 112, R(30));
    R(3) = D_80329518;
    gm_set_u32(R(29) + 72, R(3));
    R(3) = R(29) + 132;
    gm_set_u32(R(29) + 116, R(30));
    gm_set_u32(R(29) + 120, R(31));
    gm_set_u32(R(29) + 124, R(30));
    gm_set_u32(R(29) + 128, R(30));
    BL(0x80AA694Cu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 160, R(30));
    R(3) = D_80329578;
    gm_set_u32(R(29) + 120, R(3));
    R(3) = R(29) + 200;
    BL(0x80AA6964u, hle___ct__9dBg_ctr_cFv);
    R(4) = 0x80B10000u;
    gm_set_u32(R(29) + 432, R(30));
    R(4) = SNK_DATA_93F8;
    R(3) = R(29);
    gm_set_u16(R(29) + 436, R(30));
    gm_set_u32(R(29) + 0, R(4));
}

/* 0x80AA69A0: (by use) calls __ct__Q23m3d5mdl_cFv, __ct */
static void snk_f69A0(GM_CTX) {
    I2_FN(0x80AA69A0u);
    R(4) = SNK_DATA_9404;
    NV_R(30, 0);
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(30));
    R(3) = R(3) + 8;
    BL(0x80AA69D8u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, 0x80330000u);
    gm_set_u32(R(29) + 76, R(30));
    NV_R(31, D_803295D8);
    R(3) = R(29) + 84;
    gm_set_u32(R(29) + 72, R(31));
    gm_set_u32(R(29) + 80, R(30));
    BL(0x80AA69F4u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 112, R(30));
    R(3) = D_80329518;
    gm_set_u32(R(29) + 72, R(3));
    R(3) = R(29) + 132;
    gm_set_u32(R(29) + 116, R(30));
    gm_set_u32(R(29) + 120, R(31));
    gm_set_u32(R(29) + 124, R(30));
    gm_set_u32(R(29) + 128, R(30));
    BL(0x80AA6A1Cu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 160, R(30));
    R(3) = D_80329578;
    gm_set_u32(R(29) + 120, R(3));
    R(3) = R(29) + 200;
    BL(0x80AA6A34u, hle___ct__9dBg_ctr_cFv);
    gm_set_u32(R(29) + 432, R(30));
    R(3) = R(29);
    gm_set_u16(R(29) + 436, R(30));
}

/* 0x80AA6A60: (by use) calls release, __dt, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d8anmClr_cFv, __dt__Q23m3d5mdl_cFv, __dl */
static void snk_f6A60(GM_CTX) {
    I2_FN(0x80AA6A60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = SNK_DATA_9404;
        gm_set_u32(R(3) + 0, R(4));
        R(3) = R(3) + 200;
        BL(0x80AA6A98u, hle_release__9dBg_ctr_cFv);
        R(3) = R(30) + 200;
        R(4) = -1;
        BL(0x80AA6AA4u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 120;
        R(4) = -1;
        BL(0x80AA6AB0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 72;
        R(4) = -1;
        BL(0x80AA6ABCu, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 8;
        R(4) = -1;
        BL(0x80AA6AC8u, hle___dt__Q23m3d5mdl_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AA6AD8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80AA6B00: (by use) calls release, __dt, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d8anmClr_cFv, __dt__Q23m3d5mdl_cFv, __dl */
static void snk_f6B00(GM_CTX) {
    I2_FN(0x80AA6B00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = SNK_DATA_93F8;
        gm_set_u32(R(3) + 0, R(4));
        R(3) = R(3) + 200;
        BL(0x80AA6B38u, hle_release__9dBg_ctr_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80B10000u;
            R(3) = R(30) + 200;
            R(4) = SNK_DATA_9404;
            gm_set_u32(R(30) + 0, R(4));
            BL(0x80AA6B54u, hle_release__9dBg_ctr_cFv);
            R(3) = R(30) + 200;
            R(4) = -1;
            BL(0x80AA6B60u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 120;
            R(4) = -1;
            BL(0x80AA6B6Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(30) + 72;
            R(4) = -1;
            BL(0x80AA6B78u, hle___dt__Q23m3d8anmClr_cFv);
            R(3) = R(30) + 8;
            R(4) = -1;
            BL(0x80AA6B84u, hle___dt__Q23m3d5mdl_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AA6B94u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80AA6BB0: (by use) calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii ..; 1 virtual / pointer call */
static void snk_f6BB0(GM_CTX) {
    I2_FN(0x80AA6BB0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(31, 0x80B10000u);
    R(6) = gm_u32(D_8042A038);
    NV_R(31, SNK_PROFILE);
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(5) = SNK_DATA_912C;
    R(4) = SNK_DATA_9148;
    R(3) = R(6) + 4;
    BL(0x80AA6BECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 4, R(3));
    R(3) = R(27) + 4;
    R(4) = SNK_DATA_9148;
    BL(0x80AA6BFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(29, R(3));
    R(5) = R(28);
    R(3) = R(27) + 8;
    R(4) = sp + 32;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AA6C20u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 8;
    BL(0x80AA6C28u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(27) + 4;
    R(4) = SNK_DATA_9148;
    BL(0x80AA6C34u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(27) + 116, R(3));
    R(6) = R(28);
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(27) + 120;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 28, R(29));
    BL(0x80AA6C5Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(27) + 116);
    R(3) = R(27) + 120;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(27) + 8;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x80AA6C7Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(30, 0x80AD0000u);
    R(3) = R(27) + 8;
    LFS(1, SNK_RO_4738);
    R(4) = R(27) + 120;
    BL(0x80AA6C90u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(27) + 120;
    LFS(1, SNK_RO_473C);
    R(4) = 0;
    BL(0x80AA6CA4u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(27) + 4;
    R(4) = SNK_DATA_9158;
    BL(0x80AA6CB0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(31, R(3));
    R(6) = R(28);
    R(3) = R(27) + 72;
    gm_set_u32(sp + 16, R(29));
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(7) = 0;
    R(8) = 1;
    BL(0x80AA6CD8u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(27) + 72;
    R(4) = R(27) + 8;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 1;
    BL(0x80AA6CF4u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(27) + 8);
    R(3) = R(27) + 8;
    R(4) = R(27) + 72;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA6D0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, SNK_RO_4738);
    R(3) = R(27) + 72;
    R(4) = 0;
    BL(0x80AA6D1Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(11) = sp + 64;
}

/* 0x80AA6D40: (by use) 3 virtual / pointer calls */
static void snk_f6D40(GM_CTX) {
    I2_FN(0x80AA6D40u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 8);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 8;
    { ctx->lr = 0x80AA6D68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 72);
    R(3) = R(31) + 72;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA6D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + 120;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA6D90u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AA6DB0: (by use) 2 virtual / pointer calls */
static void snk_f6DB0(GM_CTX) {
    I2_FN(0x80AA6DB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 72);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 72;
    { ctx->lr = 0x80AA6DD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + 120;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA6DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AA6E00: (by use) calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii, setUpdateRateForEntry__Q23m3d8anmClrFfi; 1 virtual / pointer call */
static void snk_f6E00(GM_CTX) {
    I2_FN(0x80AA6E00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x80AA6E1Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 72;
    R(4) = R(31) + 8;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 1;
    BL(0x80AA6E38u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 8);
    R(3) = R(31) + 8;
    R(4) = R(31) + 72;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA6E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 72;
    LFS(1, SNK_RO_473C);
    R(4) = 0;
    BL(0x80AA6E64u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
}

/* 0x80AA6E80: (by use) calls fn_80064AF0, PSMTXTrans, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; 1 virtual / pointer call */
static void snk_f6E80(GM_CTX) {
    I2_FN(0x80AA6E80u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + 8);
    R(5) = 1;
    LFS(2, R(4) + 4);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(3, R(3) + 168);
    FS(4, F(1) + F(0));
    LFS(1, R(3) + 164);
    LFS(0, R(4) + 0);
    FS(2, F(3) + F(2));
    STFS(sp + 28, 4);
    R(3) = sp + 20;
    FS(0, F(1) + F(0));
    STFS(sp + 24, 2);
    R(4) = 0;
    STFS(sp + 20, 0);
    BL(0x80AA6ED4u, hle_fn_80064AF0);
    LFS(3, sp + 28);
    R(3) = sp + 32;
    LFS(2, sp + 24);
    LFS(1, sp + 20);
    BL(0x80AA6EE8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 8;
    R(4) = sp + 32;
    BL(0x80AA6EF4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 8;
    LFS(0, SNK_RO_473C);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80AA6F14u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 8;
    R(4) = 0;
    BL(0x80AA6F20u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 8);
    R(3) = R(31) + 8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA6F34u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AA6F50: (by use) calls set, entry */
static void snk_f6F50(GM_CTX) {
    I2_FN(0x80AA6F50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 432);
    LFS(0, R(5) + 8);
    LFS(1, R(5) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(5) + 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(3) + 164, 2);
    STFS(R(3) + 168, 1);
    STFS(R(3) + AC_POS_X, 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 432, R(4));
    }
    R(4) = gm_u32(R(3) + 432);
    R(5) = 0x80AA0000u;
    R(6) = 0x80AA0000u;
    R(7) = 0x80AA0000u;
    LFS(3, R(3) + 164);
    R(8) = 0x80AD0000u;
    LFS(0, R(4) + AC_POS_X);
    R(5) = D_80AA7260;
    LFS(2, R(3) + 168);
    R(6) = D_80AA7340;
    LFS(1, R(4) + AC_POS_Y);
    FS(3, F(3) - F(0));
    LFS(0, SNK_RO_4740);
    R(7) = D_80AA7350;
    FS(4, F(2) - F(1));
    R(8) = 1;
    FS(1, F(3) - F(0));
    FS(3, F(0) + F(3));
    R(9) = 0;
    FS(2, F(0) + F(4));
    FS(4, F(4) - F(0));
    R(10) = 0;
    R(3) = R(3) + 200;
    BL(0x80AA6FF8u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 0;
    R(3) = R(31) + 200;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(31) + 408, R(0));
    BL(0x80AA700Cu, hle_entry__9dBg_ctr_cFv);
}

/* 0x80AA7020: (by use) calls setOfs, calc */
static void snk_f7020(GM_CTX) {
    I2_FN(0x80AA7020u);
    R(5) = 0x80AD0000u;
    R(4) = 0;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 432);
    LFS(3, R(3) + 164);
    LFS(0, R(6) + AC_POS_X);
    LFS(2, R(3) + 168);
    R(3) = R(3) + 200;
    LFS(1, R(6) + AC_POS_Y);
    FS(3, F(3) - F(0));
    LFS(0, SNK_RO_4740);
    FS(4, F(2) - F(1));
    FS(1, F(3) - F(0));
    FS(3, F(0) + F(3));
    FS(2, F(0) + F(4));
    FS(4, F(4) - F(0));
    BL(0x80AA7074u, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    R(0) = gm_u32(R(31) + 408);
    R(3) = R(31) + 200;
    R(0) = R(0) | 0x2u;
    gm_set_u32(R(31) + 408, R(0));
    BL(0x80AA7088u, hle_calc__9dBg_ctr_cFv);
}

/* 0x80AA70A0: (by use) no calls */
static void snk_f70A0(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, SNK_RO_4744);
    LFS(0, SNK_RO_4748);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_POS_Z, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) return;
    STFS(R(3) + AC_POS_Z, 0);
}

/* 0x80AA70D0: (by use) calls release, sqrt__Q23EGG7Math_f_Ff; 1 call to the row's own */
static void snk_f70D0(GM_CTX) {
    I2_FN(0x80AA70D0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B20000u;
    NV_R(31, SNK_RO_4730);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(SNK_BSS_B390);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(2, SNK_RO_4738);
        R(4) = SNK_BSS_B398;
        LFS(1, SNK_RO_474C);
        LFS(0, SNK_RO_4750);
        R(0) = 1;
        STFS(SNK_BSS_B398, 2);
        STFS(SNK_BSS_B39C, 2);
        STFS(SNK_BSS_B3A0, 2);
        STFS(SNK_BSS_B3A4, 1);
        STFS(SNK_BSS_B3A8, 2);
        STFS(SNK_BSS_B3AC, 0);
        STFS(SNK_BSS_B3B0, 0);
        STFS(SNK_BSS_B3B4, 2);
        STFS(SNK_BSS_B3B8, 1);
        STFS(SNK_BSS_B3BC, 2);
        gm_set_u8(SNK_BSS_B390, R(0));
    }
    R(0) = gm_u8(R(3) + 420);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 200;
        BL(0x80AA7160u, hle_release__9dBg_ctr_cFv);
    }
    R(0) = gm_u32(R(29) + 428);
    R(0) = gm_u8(R(30) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80AA7178u, hle_fn_3_1042D0);
        LFS(1, R(29) + 164);
        LFS(0, R(29) + AC_POS_Y);
        LFS(3, R(29) + 168);
        FS(4, F(1) + F(0));
        LFS(2, R(29) + AC_POS_Z);
        LFS(1, R(29) + AC_POS_X);
        LFS(0, R(29) + 184);
        FS(2, F(3) + F(2));
        STFS(R(29) + 164, 4);
        FS(0, F(1) + F(0));
        STFS(R(29) + 168, 2);
        STFS(R(29) + AC_POS_X, 0);
    } else {
        R(4) = 0x80B20000u;
        R(0) = rotl32(R(0), 3) & 0x7F8u;
        R(4) = SNK_BSS_B398;
        LFS(3, R(29) + 164);
        R(3) = R(4) + R(0);
        LFS(0, R(4) + R(0));
        LFS(2, R(29) + 168);
        LFS(1, R(3) + 4);
        FS(3, F(3) + F(0));
        LFS(0, R(29) + 188);
        FS(2, F(2) + F(1));
        LFS(1, R(29) + 192);
        FS(0, F(3) - F(0));
        STFS(R(29) + 164, 3);
        FS(3, F(2) - F(1));
        STFS(sp + 8, 0);
        FS(1, F(0) * F(0));
        STFS(R(29) + 168, 2);
        FS(0, F(3) * F(3));
        STFS(sp + 12, 3);
        FS(1, F(1) + F(0));
        BL(0x80AA7204u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, SNK_RO_4754);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(29) + 428);
            LFS(2, R(29) + 164);
            LFS(1, R(29) + 168);
            R(0) = R(3) + 1;
            LFS(0, R(29) + AC_POS_X);
            STFS(R(29) + 188, 2);
            STFS(R(29) + 192, 1);
            STFS(R(29) + 196, 0);
            gm_set_u32(R(29) + 428, R(0));
        }
    }
}

/* 0x80AA7260: (by use) 4 virtual / pointer calls */
static void snk_f7260(GM_CTX) {
    I2_FN(0x80AA7260u);
    NV_R(31, R(3));
    NV_R(30, 0);
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 1);
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(4) + FB_VTABLE);
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AA72ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (uint32_t)(int8_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, 1);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA72DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SNK_BSS_B3F8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA72F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = SNK_BSS_B438;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AA7320u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80AA7340: (by use) no calls */
static void snk_f7340(GM_CTX) {
}

/* 0x80AA7350: (by use) no calls */
static void snk_f7350(GM_CTX) {
}

/* 0x80AA7360: (by use) no calls */
static void snk_f7360(GM_CTX) {
    GM_FN(0x80AA7360u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    int skip_80AA740C = 0;
    R(6) = 0x80AD0000u;
    R(5) = 0x80B20000u;
    R(0) = gm_u32(R(3) + 428);
    R(6) = SNK_RO_4764;
    R(7) = gm_u32(R(3) + 440);
    R(5) = SNK_BSS_B3C0;
    R(0) = gm_u8(R(4) + R(0));
    R(4) = 0x80AD0000u;
    R(7) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    LFS(3, R(3) + 164);
    R(0) = (uint32_t)(int8_t)R(0);
    LFS(1, R(6) + R(7));
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(0, R(3) + 188);
    LFS(6, R(5) + R(0));
    R(5) = R(5) + R(0);
    LFS(5, R(5) + 4);
    FS(4, F(1) * F(6));
    STFS(sp + 8, 6);
    FS(2, F(1) * F(5));
    LFS(1, R(3) + 168);
    STFS(sp + 12, 5);
    FS(3, F(3) + F(4));
    FS(2, F(1) + F(2));
    LFS(1, SNK_RO_4754);
    STFS(R(3) + 164, 3);
    FS(0, F(3) - F(0));
    STFS(R(3) + 168, 2);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 192);
        FS(0, F(2) - F(0));
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) skip_80AA740C = 1;
    }
    if (!skip_80AA740C) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80AA7420: (by use) no calls */
static void snk_f7420(GM_CTX) {
    GM_FN(0x80AA7420u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(6) = 0x80B20000u;
    LFS(2, SNK_RO_4754);
    R(8) = gm_u32(R(3) + 428);
    R(6) = SNK_BSS_B3C0;
    LFS(3, R(3) + 188);
    R(7) = gm_u8(R(4) + R(8));
    R(0) = R(8) + 1;
    LFS(1, R(3) + 192);
    R(5) = (uint32_t)(int8_t)R(7);
    LFS(0, R(3) + AC_POS_X);
    R(7) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    R(5) = R(6) + R(7);
    LFS(6, R(6) + R(7));
    LFS(5, R(5) + 4);
    FS(4, F(2) * F(6));
    STFS(sp + 8, 6);
    FS(2, F(2) * F(5));
    STFS(R(3) + 196, 0);
    FS(3, F(3) + F(4));
    FS(0, F(1) + F(2));
    gm_set_u32(R(3) + 428, R(0));
    STFS(R(3) + 164, 3);
    STFS(R(3) + 168, 0);
    STFS(R(3) + 188, 3);
    STFS(R(3) + 192, 0);
    R(0) = gm_u8(R(4) + R(0));
    STFS(sp + 12, 5);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80AA74B0: create (vtable + 0x8) */
static void snk_create(GM_CTX) {
    I2_FN(0x80AA74B0u);
    R(4) = 0x80B20000u;
    NV_R(31, R(3));
    R(0) = gm_u32(SNK_BSS_B3E8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 20) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80AA74E4u, hle_Delete__7fBase_cFv);
            R(3) = 0;
            return;
        }
    }
    R(5) = 0x80B20000u;
    R(4) = gm_u32(SNK_BSS_B3E8);
    R(0) = R(4) + 1;
    gm_set_u32(SNK_BSS_B3E8, R(0));
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 12) & 0x1u;
    R(4) = R(4) + 2;
    gm_set_u32(R(3) + 11032, R(4));
    gm_set_u32(R(3) + 11052, R(0));
    R(3) = R(31);
    BL(0x80AA751Cu, hle_fn_3_104940);
    R(3) = R(31);
    BL(0x80AA7524u, hle_fn_3_1049A0);
    R(3) = R(31);
    BL(0x80AA752Cu, hle_fn_3_104D00);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = SNK_BSS_B3F8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA7548u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AA7560: execute (vtable + 0x20) */
static void snk_execute(GM_CTX) {
    I2_FN(0x80AA7560u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AA7588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AA7590u, hle_fn_3_104BA0);
    R(3) = R(31);
    BL(0x80AA7598u, hle_fn_3_1054E0);
    R(3) = R(31);
    BL(0x80AA75A0u, hle_fn_3_104D20);
    R(3) = R(31);
    BL(0x80AA75A8u, hle_fn_3_105580);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80AA75BCu, hle_Delete__13dStageActor_cFUc);
    }
    R(3) = 1;
}

/* 0x80AA75E0: draw (vtable + 0x2C) */
static void snk_draw(GM_CTX) {
    I2_FN(0x80AA75E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(1, SNK_RO_4738);
    NV_R(29, R(3));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    R(0) = (uint32_t)gm_s16(R(3) + 11044);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        R(4) = 0x80AD0000u;
        R(0) = rotl32(R(0), 1) & 0x4u;
        R(4) = SNK_RO_4770;
        LFS(0, R(4) + R(0));
        FS(0, F(1) + F(0));
        STFS(sp + 8, 0);
    }
    R(3) = R(3) + 1344;
    R(4) = sp + 8;
    BL(0x80AA7640u, hle_fn_3_1040B0);
    R(3) = R(29) + 1788;
    R(4) = sp + 8;
    BL(0x80AA764Cu, hle_fn_3_1040B0);
    NV_R(31, R(29) + 2232);
    NV_R(30, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(29) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x80AA7664u, hle_fn_3_1040B0);
        NV_R(31, R(31) + 440);
        NV_R(30, R(30) + 1);
    }
    R(3) = 1;
}

/* 0x80AA76A0: deleteReady (vtable + 0x38) */
static void snk_deleteReady(GM_CTX) {
}

/* 0x80AA76B0: doDelete (vtable + 0x14) */
static void snk_doDelete(GM_CTX) {
    I2_FN(0x80AA76B0u);
    NV_R(31, R(3));
    BL(0x80AA76C8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AA76DCu, hle_fn_3_104C90);
    }
    R(4) = 0x80B20000u;
    R(3) = gm_u32(SNK_BSS_B3E8);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(SNK_BSS_B3E8, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(SNK_BSS_B3E8, R(0));
    }
    R(3) = 1;
}

/* 0x80AA7710: (by use) calls fn_8016A960, fn_8016A9B0; 2 calls to the row's own */
static void snk_f7710(GM_CTX) {
    I2_FN(0x80AA7710u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AA7744u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x80AA774Cu, hle_fn_3_104C10);
    R(3) = R(31);
    BL(0x80AA7754u, hle_fn_3_104DA0);
    R(3) = R(31) + 1316;
    BL(0x80AA775Cu, hle_fn_8016A9B0);
}

/* 0x80AA7770: (by use) calls GetRail; 3 calls to the row's own */
static void snk_f7770(GM_CTX) {
    I2_FN(0x80AA7770u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 4);
    NV_R(31, 0x80AD0000u);
    NV_R(30, R(3));
    NV_R(31, SNK_RO_4730);
    R(3) = rotl32(R(0), 28) & 0xFu;
    BL(0x80AA77BCu, hle_GetRail);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    R(5) = gm_u32(D_80429E98);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(6) = R(5) + R(0);
    R(0) = gm_u32(R(6) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
    }
    R(3) = gm_u16(R(3) + 2);
    R(7) = 0x43300000u;
    R(8) = gm_u32(R(30) + 4);
    R(4) = R(30);
    R(0) = gm_u32(R(30) + 11032);
    R(5) = rotl32(R(3), 4) & 0xFFFFFFF0u;
    R(6) = gm_u32(R(6) + 60);
    R(3) = rotl32(R(8), 24) & 0xFF0u;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 68, R(0));
    R(9) = R(6) + R(5);
    { uint32_t ea_ = R(9) + R(3); R(5) = (uint32_t)gm_s16(ea_); R(9) = ea_; }
    gm_set_u32(sp + 64, R(7));
    NV_R(29, rotl32(R(8), 12) & 0x1u);
    R(0) = (uint32_t)gm_s16(R(9) + 2);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(5));
    R(6) = R(29);
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = SNK_RO_4780; FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 48, R(7));
    R(3) = R(30) + 1344;
    { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
    R(5) = sp + 32;
    { uint32_t ea_ = sp + 48; FU(3) = ld64(base, ea_); }
    FS(2, F(0) - F(4));
    LFS(1, SNK_RO_4754);
    LFS(0, SNK_RO_4778);
    FS(5, F(3) - F(4));
    gm_set_u32(sp + 60, R(0));
    FS(2, F(1) * F(2));
    gm_set_u32(sp + 56, R(7));
    LFS(1, SNK_RO_4740);
    FS(2, F(5) + F(2));
    { uint32_t ea_ = sp + 56; FU(3) = ld64(base, ea_); }
    STFS(sp + 40, 0);
    FS(0, F(3) - F(4));
    FS(29, F(1) + F(2));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(sp + 32, 29);
    FS(28, F(0) - F(1));
    STFS(sp + 36, 28);
    BL(0x80AA7898u, hle_fn_3_104180);
    R(0) = gm_u32(R(30) + 11032);
    NV_R(28, R(30) + 2232);
    NV_R(27, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        LFS(30, SNK_RO_477C);
        LFS(31, SNK_RO_4754);
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(30) + 11032);
            cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            STFS(sp + 20, 29);
            R(3) = R(28);
            R(4) = R(30);
            R(6) = R(29);
            STFS(sp + 24, 28);
            R(5) = sp + 20;
            STFS(sp + 28, 30);
            BL(0x80AA78D8u, hle_fn_3_104180);
            FS(29, F(29) - F(31));
            NV_R(28, R(28) + 440);
            NV_R(27, R(27) + 1);
        }
    }
    LFS(0, SNK_RO_4778);
    R(4) = R(30);
    STFS(sp + 8, 29);
    R(6) = R(29);
    R(3) = R(30) + 1788;
    R(5) = sp + 8;
    STFS(sp + 12, 28);
    STFS(sp + 16, 0);
    BL(0x80AA7914u, hle_fn_3_104180);
    R(4) = gm_u32(R(30) + 11032);
    R(3) = 1;
    R(0) = gm_u32(R(30) + 4);
    R(4) = R(4) + 1;
    gm_set_u32(R(30) + 1772, R(4));
    R(0) = rotl32(R(0), 24) & 0x3u;
    gm_set_u32(R(30) + 2216, R(3));
    gm_set_u32(R(30) + 1784, R(0));
    gm_set_u32(R(30) + 2228, R(0));
    R(11) = sp + 96;
}

/* 0x80AA7970: (by use) 3 calls to the row's own */
static void snk_f7970(GM_CTX) {
    I2_FN(0x80AA7970u);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AA7994u, hle_fn_3_103FE0);
    R(3) = R(29) + 1788;
    BL(0x80AA799Cu, hle_fn_3_103FE0);
    NV_R(31, R(29) + 2232);
    NV_R(30, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(29) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80AA79B0u, hle_fn_3_103FE0);
        NV_R(31, R(31) + 440);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80AA79E0: (by use) 3 calls to the row's own */
static void snk_f79E0(GM_CTX) {
    I2_FN(0x80AA79E0u);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    R(4) = R(29) + 1316;
    BL(0x80AA7A08u, hle_fn_3_103DE0);
    R(3) = R(29) + 1788;
    R(4) = R(29) + 1316;
    BL(0x80AA7A14u, hle_fn_3_103DE0);
    NV_R(31, R(29) + 2232);
    NV_R(30, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(29) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(29) + 1316;
        BL(0x80AA7A2Cu, hle_fn_3_103DE0);
        NV_R(31, R(31) + 440);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80AA7A60: (by use) 3 calls to the row's own */
static void snk_f7A60(GM_CTX) {
    I2_FN(0x80AA7A60u);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AA7A84u, hle_fn_3_103F70);
    R(3) = R(29) + 1788;
    BL(0x80AA7A8Cu, hle_fn_3_103F70);
    NV_R(31, R(29) + 2232);
    NV_R(30, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(29) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80AA7AA0u, hle_fn_3_103F70);
        NV_R(31, R(31) + 440);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80AA7AD0: (by use) no calls */
static void snk_f7AD0(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(4) = SNK_DATA_9160;
    R(0) = rotl32(R(0), 6) & 0x3Cu;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 11048, R(0));
}

/* 0x80AA7AF0: (by use) 3 calls to the row's own */
static void snk_f7AF0(GM_CTX) {
    I2_FN(0x80AA7AF0u);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AA7B14u, hle_fn_3_104250);
    R(3) = R(29) + 1788;
    BL(0x80AA7B1Cu, hle_fn_3_104250);
    R(0) = gm_u32(R(29) + 2196);
    NV_R(31, R(29) + 2232);
    NV_R(30, 0);
    R(0) = R(0) | 0x1u;
    gm_set_u32(R(29) + 2196, R(0));
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(29) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80AA7B3Cu, hle_fn_3_104250);
        NV_R(31, R(31) + 440);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80AA7B70: (by use) calls GetRail, abs, __nwa */
static void snk_f7B70(GM_CTX) {
    I2_FN(0x80AA7B70u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 4);
    NV_R(30, R(3));
    R(3) = rotl32(R(0), 28) & 0xFu;
    BL(0x80AA7B94u, hle_GetRail);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    NV_R(28, R(3));
    R(5) = gm_u32(D_80429E98);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(4) = R(5) + R(0);
    R(0) = gm_u32(R(4) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    }
    R(0) = gm_u16(R(3) + 2);
    NV_R(25, 0);
    R(6) = gm_u32(R(30) + 4);
    R(5) = gm_u32(R(4) + 60);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(3) = gm_u16(R(3) + 4);
    R(4) = rotl32(R(6), 24) & 0xFF0u;
    R(0) = R(5) + R(0);
    NV_R(31, rotl32(R(6), 20) & 0xFFu);
    NV_R(27, R(4) + R(0));
    NV_R(29, R(3) - 1);
    NV_R(26, R(31));
    NV_R(24, R(27));
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(29));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = (uint32_t)gm_s16(R(24) + 0);
        R(0) = (uint32_t)gm_s16(R(24) + 16);
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(3) = (uint32_t)(v_ >> 4); }
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
        R(3) = R(0) - R(3);
        BL(0x80AA7C18u, abs_802DE514);
        R(4) = (uint32_t)gm_s16(R(24) + 2);
        NV_R(21, (uint32_t)(int16_t)R(3));
        R(0) = (uint32_t)gm_s16(R(24) + 18);
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(3) = (uint32_t)(v_ >> 4); }
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
        R(3) = R(0) - R(3);
        BL(0x80AA7C34u, abs_802DE514);
        R(3) = (uint32_t)(int16_t)R(3);
        R(0) = R(25) + R(21);
        NV_R(25, R(3) + R(0));
        NV_R(24, R(24) + 16);
        NV_R(26, R(26) + 1);
    }
    gm_set_u32(R(30) + 11040, R(25));
    R(3) = R(25) + 2;
    BL(0x80AA7C5Cu, __nwa__FUl_802B9250);
    gm_set_u32(R(30) + 11036, R(3));
    NV_R(24, 1);
    NV_R(29, 0x80000000u);
    for (;;) {                                  /* (entered at its test) */
        R(3) = gm_u16(R(28) + 4);
        R(0) = R(3) - 1;
        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = (uint32_t)gm_s16(R(27) + 0);
        R(0) = (uint32_t)gm_s16(R(27) + 16);
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(5) = (uint32_t)(v_ >> 4); }
        R(3) = (uint32_t)gm_s16(R(27) + 2);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(4) = (uint32_t)(v_ >> 4); }
        R(0) = (uint32_t)gm_s16(R(27) + 18);
        { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(3) = (uint32_t)(v_ >> 4); }
        R(4) = R(4) - R(5);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
        R(0) = R(0) - R(3);
        NV_R(23, (uint32_t)(int16_t)R(4));
        R(3) = R(23);
        NV_R(22, (uint32_t)(int16_t)R(0));
        BL(0x80AA7CA4u, abs_802DE514);
        NV_R(26, (uint32_t)(int16_t)R(3));
        R(3) = R(22);
        BL(0x80AA7CB0u, abs_802DE514);
        cr_cmp_s(ctx, 0, (int32_t)R(23), 0);
        R(6) = (uint32_t)(int16_t)R(3);
        R(7) = 0;
        R(8) = 0;
        if (CR_BIT(ctx, 1)) {
            R(7) = 4;
        } else {
            if (CR_BIT(ctx, 0)) {
                R(7) = 3;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
        if (CR_BIT(ctx, 0)) {
            R(8) = 1;
        } else {
            if (CR_BIT(ctx, 1)) {
                R(8) = 2;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(6));
        R(9) = 0;
        if (!CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 1, (int32_t)R(26), 0);
            R(10) = 0;
            if (CR_BIT(ctx, 5)) {
                cr_cmp_s(ctx, 0, (int32_t)R(26), 8);
                R(3) = R(26) - 8;
                if (CR_BIT(ctx, 1)) {
                    R(4) = 0;
                    if (!CR_BIT(ctx, 4)) {
                        R(0) = R(29) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(4) = 1;
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(3) + 7;
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(3) = gm_u32(R(30) + 11036);
                                NV_R(23, R(24) + R(9));
                                NV_R(22, R(23) + 2);
                                R(9) = R(9) + 16;
                                gm_set_u8(R(3) + R(23), R(7));
                                NV_R(21, R(23) + 4);
                                R(12) = R(23) + 6;
                                R(5) = R(23) + 8;
                                R(11) = gm_u32(R(30) + 11036);
                                R(4) = R(23) + 10;
                                R(3) = R(23) + 12;
                                R(0) = R(23) + 14;
                                R(11) = R(11) + R(23);
                                R(10) = R(10) + 8;
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(22), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(11) = R(11) + R(22);
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(21), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(11) = R(11) + R(21);
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(12), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(11) = R(11) + R(12);
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(5), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(5) = R(11) + R(5);
                                gm_set_u8(R(5) + 1, R(8));
                                R(5) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(5) + R(4), R(7));
                                R(5) = gm_u32(R(30) + 11036);
                                R(4) = R(5) + R(4);
                                gm_set_u8(R(4) + 1, R(8));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(3), R(7));
                                R(4) = gm_u32(R(30) + 11036);
                                R(3) = R(4) + R(3);
                                gm_set_u8(R(3) + 1, R(8));
                                R(3) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(3) + R(0), R(7));
                                R(3) = gm_u32(R(30) + 11036);
                                R(3) = R(3) + R(0);
                                gm_set_u8(R(3) + 1, R(8));
                                ctx->ctr--;
                                if (!(ctx->ctr != 0)) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(0) = R(26) - R(10);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(10), (int32_t)R(26));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(3) = gm_u32(R(30) + 11036);
                        R(4) = R(24) + R(9);
                        R(9) = R(9) + 2;
                        R(10) = R(10) + 1;
                        gm_set_u8(R(3) + R(4), R(7));
                        R(0) = gm_u32(R(30) + 11036);
                        R(3) = R(0) + R(4);
                        gm_set_u8(R(3) + 1, R(8));
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
            R(6) = R(6) - R(26);
            R(3) = 0;
            cr_cmp_s(ctx, 1, (int32_t)R(6), 0);
            if (CR_BIT(ctx, 5)) {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 8);
                R(4) = R(6) - 8;
                if (CR_BIT(ctx, 1)) {
                    R(5) = 0;
                    if (!CR_BIT(ctx, 4)) {
                        R(0) = R(29) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(5) = 1;
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(4) + 7;
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(4) = gm_u32(R(30) + 11036);
                                NV_R(21, R(24) + R(9));
                                R(12) = R(21) + 1;
                                R(9) = R(9) + 8;
                                gm_set_u8(R(4) + R(21), R(8));
                                R(11) = R(21) + 2;
                                R(10) = R(21) + 3;
                                R(7) = R(21) + 4;
                                R(4) = gm_u32(R(30) + 11036);
                                R(5) = R(21) + 5;
                                R(0) = R(21) + 6;
                                R(3) = R(3) + 8;
                                gm_set_u8(R(4) + R(12), R(8));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(11), R(8));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(10), R(8));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(7), R(8));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(5), R(8));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(0), R(8));
                                R(0) = gm_u32(R(30) + 11036);
                                R(4) = R(21) + R(0);
                                gm_set_u8(R(4) + 7, R(8));
                                ctx->ctr--;
                                if (!(ctx->ctr != 0)) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(0) = R(6) - R(3);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(6));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(4) = gm_u32(R(30) + 11036);
                        R(0) = R(24) + R(9);
                        R(9) = R(9) + 1;
                        R(3) = R(3) + 1;
                        gm_set_u8(R(4) + R(0), R(8));
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        } else {
            cr_cmp_s(ctx, 1, (int32_t)R(6), 0);
            R(10) = 0;
            if (CR_BIT(ctx, 5)) {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 8);
                R(3) = R(6) - 8;
                if (CR_BIT(ctx, 1)) {
                    R(4) = 0;
                    if (!CR_BIT(ctx, 4)) {
                        R(0) = R(29) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(4) = 1;
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(3) + 7;
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(3) = gm_u32(R(30) + 11036);
                                NV_R(21, R(24) + R(9));
                                NV_R(23, R(21) + 2);
                                R(9) = R(9) + 16;
                                gm_set_u8(R(3) + R(21), R(7));
                                NV_R(22, R(21) + 4);
                                R(12) = R(21) + 6;
                                R(5) = R(21) + 8;
                                R(11) = gm_u32(R(30) + 11036);
                                R(4) = R(21) + 10;
                                R(3) = R(21) + 12;
                                R(0) = R(21) + 14;
                                R(11) = R(11) + R(21);
                                R(10) = R(10) + 8;
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(23), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(11) = R(11) + R(23);
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(22), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(11) = R(11) + R(22);
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(12), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(11) = R(11) + R(12);
                                gm_set_u8(R(11) + 1, R(8));
                                R(11) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(11) + R(5), R(7));
                                R(11) = gm_u32(R(30) + 11036);
                                R(5) = R(11) + R(5);
                                gm_set_u8(R(5) + 1, R(8));
                                R(5) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(5) + R(4), R(7));
                                R(5) = gm_u32(R(30) + 11036);
                                R(4) = R(5) + R(4);
                                gm_set_u8(R(4) + 1, R(8));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(3), R(7));
                                R(4) = gm_u32(R(30) + 11036);
                                R(3) = R(4) + R(3);
                                gm_set_u8(R(3) + 1, R(8));
                                R(3) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(3) + R(0), R(7));
                                R(3) = gm_u32(R(30) + 11036);
                                R(3) = R(3) + R(0);
                                gm_set_u8(R(3) + 1, R(8));
                                ctx->ctr--;
                                if (!(ctx->ctr != 0)) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(0) = R(6) - R(10);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(10), (int32_t)R(6));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(3) = gm_u32(R(30) + 11036);
                        R(4) = R(24) + R(9);
                        R(9) = R(9) + 2;
                        R(10) = R(10) + 1;
                        gm_set_u8(R(3) + R(4), R(7));
                        R(0) = gm_u32(R(30) + 11036);
                        R(3) = R(0) + R(4);
                        gm_set_u8(R(3) + 1, R(8));
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
            R(6) = R(26) - R(6);
            R(3) = 0;
            cr_cmp_s(ctx, 1, (int32_t)R(6), 0);
            if (CR_BIT(ctx, 5)) {
                cr_cmp_s(ctx, 0, (int32_t)R(6), 8);
                R(4) = R(6) - 8;
                if (CR_BIT(ctx, 1)) {
                    R(5) = 0;
                    if (!CR_BIT(ctx, 4)) {
                        R(0) = R(29) - 2;
                        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(5) = 1;
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(4) + 7;
                        R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(4) = gm_u32(R(30) + 11036);
                                NV_R(22, R(24) + R(9));
                                R(12) = R(22) + 1;
                                R(9) = R(9) + 8;
                                gm_set_u8(R(4) + R(22), R(7));
                                R(11) = R(22) + 2;
                                R(10) = R(22) + 3;
                                R(8) = R(22) + 4;
                                R(4) = gm_u32(R(30) + 11036);
                                R(5) = R(22) + 5;
                                R(0) = R(22) + 6;
                                R(3) = R(3) + 8;
                                gm_set_u8(R(4) + R(12), R(7));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(11), R(7));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(10), R(7));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(8), R(7));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(5), R(7));
                                R(4) = gm_u32(R(30) + 11036);
                                gm_set_u8(R(4) + R(0), R(7));
                                R(0) = gm_u32(R(30) + 11036);
                                R(4) = R(22) + R(0);
                                gm_set_u8(R(4) + 7, R(7));
                                ctx->ctr--;
                                if (!(ctx->ctr != 0)) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(0) = R(6) - R(3);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(6));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(4) = gm_u32(R(30) + 11036);
                        R(0) = R(24) + R(9);
                        R(9) = R(9) + 1;
                        R(3) = R(3) + 1;
                        gm_set_u8(R(4) + R(0), R(7));
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
        }
        NV_R(24, R(24) + R(9));
        NV_R(27, R(27) + 16);
        NV_R(31, R(31) + 1);
    }
    R(3) = gm_u32(R(30) + 11036);
    R(4) = 0;
    gm_set_u8(R(3) + 0, R(4));
    R(0) = gm_u32(R(30) + 11036);
    R(3) = R(0) + R(25);
    gm_set_u8(R(3) + 1, R(4));
    R(11) = sp + 64;
}

/* 0x80AA81B0: (by use) no calls */
static void snk_f81B0(GM_CTX) {
    GM_FN(0x80AA81B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(4) = gm_u32(R(3) + 11032);
    { uint32_t a_ = R(4); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    R(0) = R(4) - 2;
    R(4) = (uint32_t)((int32_t)R(0) * 440);
    R(0) = (uint32_t)((int32_t)R(5) * 440);
    R(5) = R(3) + R(4);
    R(4) = R(3) + R(0);
    R(5) = R(5) + 2232;
    R(6) = R(4) + 2232;
    if (CR_BIT(ctx, 1)) {
        R(4) = 0x80AD0000u;
        LFS(0, SNK_RO_477C);
        for (;;) {                                  /* (entered at its test) */
            R(4) = gm_u32(R(3) + 11032);
            R(0) = R(4) - 1;
            cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            LFS(2, R(5) + 168);
            R(7) = R(7) + 1;
            LFS(1, R(5) + 164);
            LFS(3, R(5) + AC_POS_X);
            R(5) = R(5) - 440;
            STFS(sp + 68, 1);
            STFS(R(6) + 164, 1);
            STFS(R(6) + 168, 2);
            STFS(R(6) + AC_POS_X, 0);
            R(6) = R(6) - 440;
            STFS(sp + 72, 2);
            STFS(sp + 76, 3);
            STFS(sp + 80, 1);
            STFS(sp + 56, 1);
            STFS(sp + 60, 2);
            STFS(sp + 64, 3);
            STFS(sp + 84, 2);
            STFS(sp + 88, 0);
            STFS(sp + 44, 1);
            STFS(sp + 48, 2);
            STFS(sp + 52, 0);
        }
    }
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + 1512);
    LFS(1, R(3) + 1508);
    LFS(0, SNK_RO_477C);
    LFS(3, R(3) + 1516);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    STFS(sp + 40, 3);
    STFS(sp + 80, 1);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
    STFS(sp + 84, 2);
    STFS(sp + 88, 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(R(3) + 2396, 1);
    STFS(R(3) + 2400, 2);
    STFS(R(3) + 2404, 0);
}

/* 0x80AA82B0: (by use) no calls */
static void snk_f82B0(GM_CTX) {
    GM_FN(0x80AA82B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, SNK_RO_477C);
    LFS(2, R(3) + 1512);
    LFS(1, R(3) + 1508);
    LFS(3, R(3) + 1516);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
    STFS(R(3) + AC_POS_X, 1);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    STFS(R(3) + AC_POS_Y, 2);
    STFS(R(3) + AC_POS_Z, 0);
}

/* 0x80AA8300: (by use) no calls */
static void snk_f8300(GM_CTX) {
    GM_FN(0x80AA8300u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(5) = gm_u32(D_80429E00);
    LFS(2, R(3) + 1956);
    LFS(0, R(5) + 68);
    LFS(1, R(5) + 60);
    LFS(3, R(3) + 1960);
    FS(4, F(1) - F(0));
    LFS(0, SNK_RO_4754);
    LFS(1, R(3) + 1952);
    STFS(sp + 8, 1);
    FS(0, F(4) - F(0));
    STFS(sp + 12, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(sp + 16, 3);
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80AA8350: (by use) 2 virtual / pointer calls */
static void snk_f8350(GM_CTX) {
    I2_FN(0x80AA8350u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AA8378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SNK_BSS_B3F8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA8390u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = 0x80430000u;
        R(3) = 0x80AD0000u;
        R(4) = gm_u32(D_80429E00);
        LFS(0, SNK_RO_4788);
        LFS(2, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(3) + F(2));
        FS(0, F(0) + F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 3) & 0x1u;
    }
}

/* 0x80AA83F0: initializeState_Wait (daEnSnakeBlock_c::StateID_Wait) */
static void snk_initializeState_Wait(GM_CTX) {
}

/* 0x80AA8400: finalizeState_Wait (daEnSnakeBlock_c::StateID_Wait) */
static void snk_finalizeState_Wait(GM_CTX) {
}

/* 0x80AA8410: executeState_Wait (daEnSnakeBlock_c::StateID_Wait) */
static void snk_executeState_Wait(GM_CTX) {
}

/* 0x80AA8420: initializeState_Move (daEnSnakeBlock_c::StateID_Move) */
static void snk_initializeState_Move(GM_CTX) {
    I2_FN(0x80AA8420u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AD0000u);
    NV_R(30, 0x80B10000u);
    NV_R(27, R(3));
    R(3) = R(3) + 1344;
    NV_R(29, SNK_RO_4730);
    R(4) = SNK_DATA_9170;
    BL(0x80AA8450u, hle_fn_3_104030);
    LFS(1, SNK_RO_4738);
    R(3) = R(27) + 1416;
    R(4) = 0;
    BL(0x80AA8460u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(1, SNK_RO_478C);
    R(3) = R(27) + 1416;
    R(4) = 0;
    BL(0x80AA8470u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    NV_R(31, 0x80B10000u);
    R(3) = R(27) + 1788;
    R(4) = SNK_DATA_9158;
    BL(0x80AA8480u, hle_fn_3_104030);
    R(3) = R(27) + 2232;
    R(4) = SNK_DATA_9170;
    BL(0x80AA848Cu, hle_fn_3_104030);
    NV_R(30, R(27) + 2672);
    NV_R(28, 1);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(27) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = SNK_DATA_9158;
        BL(0x80AA84A4u, hle_fn_3_104030);
        NV_R(30, R(30) + 440);
        NV_R(28, R(28) + 1);
    }
    R(3) = gm_u32(R(27) + 4);
    R(0) = 0;
    LFS(6, R(27) + 1508);
    R(4) = SNK_RO_4764;
    R(5) = rotl32(R(3), 26) & 0xCu;
    LFS(5, R(27) + 1512);
    LFS(0, R(4) + R(5));
    R(3) = R(27) + 1416;
    LFS(1, SNK_RO_4754);
    R(4) = 0;
    LFS(4, R(27) + 1516);
    FS(0, F(1) / F(0));
    LFS(3, R(27) + 1952);
    LFS(2, R(27) + 1956);
    LFS(1, R(27) + 1960);
    STFS(R(27) + 1532, 6);
    STFS(R(27) + 1536, 5);
    FU(0) = fctiw_bits(F(0), 1);
    STFS(R(27) + 1540, 4);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    STFS(R(27) + 1976, 3);
    NV_R(28, gm_u32(sp + 12));
    STFS(R(27) + 1980, 2);
    STFS(R(27) + 1984, 1);
    gm_set_u32(R(27) + 11060, R(0));
    BL(0x80AA8520u, getEntryField28__Q23m3d8anmClrFv_80166360);
    R(3) = R(28) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 20, R(3));
    { uint32_t ea_ = SNK_RO_4780; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(1) / F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    gm_set_u32(R(27) + 11064, R(0));
    R(11) = sp + 64;
}

/* 0x80AA8570: finalizeState_Move (daEnSnakeBlock_c::StateID_Move) */
static void snk_finalizeState_Move(GM_CTX) {
}

/* 0x80AA8580: executeState_Move (daEnSnakeBlock_c::StateID_Move) */
static void snk_executeState_Move(GM_CTX) {
    I2_FN(0x80AA8580u);
    gptr sp = gm_frame_sp;
    int skip_80AA86D0 = 0;
    R(4) = gm_u32(R(3) + 11036);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AA85ACu, hle_fn_3_104590);
    R(4) = gm_u32(R(29) + 11036);
    NV_R(27, R(3));
    R(3) = R(29) + 1788;
    BL(0x80AA85BCu, hle_fn_3_104590);
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    NV_R(31, 0);
    NV_R(30, 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80AA86D0 = 1;
    }
    if (!skip_80AA86D0) {
        R(4) = gm_u32(R(29) + 11036);
        R(3) = R(29) + 1344;
        BL(0x80AA85E0u, hle_fn_3_104650);
        R(4) = gm_u32(R(29) + 11036);
        NV_R(31, R(3));
        R(3) = R(29) + 1788;
        BL(0x80AA85F0u, hle_fn_3_104650);
        R(4) = 0x80430000u;
        NV_R(30, R(3));
        NV_R(27, gm_u32(D_80429D60));
        R(3) = sp + 8;
        R(4) = R(29) + 172;
        BL(0x80AA8608u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(27);
        R(5) = sp + 8;
        R(4) = 636;
        R(6) = 0;
        BL(0x80AA861Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(29);
        BL(0x80AA8624u, hle_fn_3_1053E0);
        R(3) = gm_u32(R(29) + 11060);
        R(4) = gm_u32(R(29) + 11064);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 11060, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(4));
        if (CR_BIT(ctx, 1)) {
            gm_set_u32(R(29) + 11060, R(4));
        }
        R(0) = gm_u32(R(29) + 4);
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        R(0) = rotl32(R(0), 26) & 0xCu;
        R(5) = SNK_RO_4764;
        LFS(1, SNK_RO_4754);
        NV_R(26, R(29) + 2232);
        LFS(0, R(5) + R(0));
        NV_R(23, 0);
        { uint32_t ea_ = SNK_RO_4780; FU(31) = ld64(base, ea_); }
        NV_R(25, 0);
        FS(0, F(1) / F(0));
        NV_R(27, 0x80B10000u);
        NV_R(28, 0x43300000u);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        NV_R(24, gm_u32(sp + 20));
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(29) + 11060);
            cr_cmp_s(ctx, 0, (int32_t)R(23), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(3) = R(26);
            R(4) = SNK_DATA_9170;
            BL(0x80AA8698u, hle_fn_3_104030);
            R(0) = R(25) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            R(3) = R(26) + 72;
            R(4) = 0;
            gm_set_u32(sp + 16, R(28));
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            FS(1, F(0) - F(31));
            BL(0x80AA86B8u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            NV_R(25, R(25) + R(24));
            NV_R(23, R(23) + 1);
            NV_R(26, R(26) + 440);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = gm_u32(R(29) + 11048);
    NV_R(30, 0x80B20000u);
    R(4) = SNK_BSS_B578;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA86FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = SNK_BSS_B578;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA871Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = SNK_BSS_B478;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AA873Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 64;
}

/* 0x80AA8760: initializeState_Shake (daEnSnakeBlock_c::StateID_Shake) */
static void snk_initializeState_Shake(GM_CTX) {
    I2_FN(0x80AA8760u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80B10000u);
    NV_R(27, R(3));
    R(4) = SNK_DATA_9158;
    R(3) = R(3) + 1344;
    BL(0x80AA8788u, hle_fn_3_104030);
    NV_R(31, 0x80AD0000u);
    R(3) = R(27) + 1416;
    LFS(1, SNK_RO_4738);
    R(4) = 0;
    BL(0x80AA879Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(27) + 1788;
    R(4) = SNK_DATA_9158;
    BL(0x80AA87A8u, hle_fn_3_104030);
    LFS(1, SNK_RO_4738);
    R(3) = R(27) + 1860;
    R(4) = 0;
    BL(0x80AA87B8u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    NV_R(29, R(27) + 2232);
    NV_R(28, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(27) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = SNK_DATA_9158;
        BL(0x80AA87D0u, hle_fn_3_104030);
        LFS(1, SNK_RO_4738);
        R(3) = R(29) + 72;
        R(4) = 0;
        BL(0x80AA87E0u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        NV_R(29, R(29) + 440);
        NV_R(28, R(28) + 1);
    }
    R(0) = 60;
    gm_set_u16(R(27) + 11044, R(0));
    R(11) = sp + 32;
}

/* 0x80AA8820: finalizeState_Shake (daEnSnakeBlock_c::StateID_Shake) */
static void snk_finalizeState_Shake(GM_CTX) {
}

/* 0x80AA8830: executeState_Shake (daEnSnakeBlock_c::StateID_Shake) */
static void snk_executeState_Shake(GM_CTX) {
    R(4) = (uint32_t)gm_s16(R(3) + 11044);
    R(0) = R(4) - 1;
    gm_set_u16(R(3) + 11044, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = gm_u32(R(3) + 11048);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AA8858: (by use) no calls */
static void snk_f8858(GM_CTX) {
}

/* 0x80AA8860: initializeState_Stop (daEnSnakeBlock_c::StateID_Stop) */
static void snk_initializeState_Stop(GM_CTX) {
    I2_FN(0x80AA8860u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80B10000u);
    NV_R(27, R(3));
    R(4) = SNK_DATA_9158;
    R(3) = R(3) + 1344;
    BL(0x80AA8888u, hle_fn_3_104030);
    NV_R(31, 0x80AD0000u);
    R(3) = R(27) + 1416;
    LFS(1, SNK_RO_4738);
    R(4) = 0;
    BL(0x80AA889Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(27) + 1788;
    R(4) = SNK_DATA_9158;
    BL(0x80AA88A8u, hle_fn_3_104030);
    LFS(1, SNK_RO_4738);
    R(3) = R(27) + 1860;
    R(4) = 0;
    BL(0x80AA88B8u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    NV_R(29, R(27) + 2232);
    NV_R(28, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(27) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = SNK_DATA_9158;
        BL(0x80AA88D0u, hle_fn_3_104030);
        LFS(1, SNK_RO_4738);
        R(3) = R(29) + 72;
        R(4) = 0;
        BL(0x80AA88E0u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        NV_R(29, R(29) + 440);
        NV_R(28, R(28) + 1);
    }
    R(11) = sp + 32;
}

/* 0x80AA8910: finalizeState_Stop (daEnSnakeBlock_c::StateID_Stop) */
static void snk_finalizeState_Stop(GM_CTX) {
}

/* 0x80AA8920: executeState_Stop (daEnSnakeBlock_c::StateID_Stop) */
static void snk_executeState_Stop(GM_CTX) {
}

/* 0x80AA8930: initializeState_Collapse1 (daEnSnakeBlock_c::StateID_Collapse1) */
static void snk_initializeState_Collapse1(GM_CTX) {
    GM_FN(0x80AA8930u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x80B20000u;
    R(7) = 0x80AD0000u;
    R(0) = gm_u8(SNK_BSS_B5A8);
    R(7) = SNK_RO_4730;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(3, SNK_RO_4738);
        R(4) = SNK_BSS_B5B0;
        LFS(2, SNK_RO_473C);
        LFS(1, SNK_RO_4790);
        R(0) = 1;
        LFS(0, SNK_RO_4794);
        STFS(SNK_BSS_B5B0, 3);
        STFS(SNK_BSS_B5B4, 3);
        STFS(SNK_BSS_B5B8, 2);
        STFS(SNK_BSS_B5BC, 1);
        STFS(SNK_BSS_B5C0, 3);
        STFS(SNK_BSS_B5C4, 0);
        STFS(SNK_BSS_B5C8, 3);
        STFS(SNK_BSS_B5CC, 3);
        STFS(SNK_BSS_B5D0, 3);
        STFS(SNK_BSS_B5D4, 3);
        gm_set_u8(SNK_BSS_B5A8, R(0));
    }
    LFS(5, R(3) + 1508);
    R(4) = R(3) + 2232;
    LFS(4, R(3) + 1512);
    R(5) = 0;
    LFS(3, R(3) + 1516);
    LFS(2, R(3) + 1952);
    LFS(1, R(3) + 1956);
    LFS(0, R(3) + 1960);
    STFS(R(3) + 1532, 5);
    STFS(R(3) + 1536, 4);
    STFS(R(3) + 1540, 3);
    STFS(R(3) + 1976, 2);
    STFS(R(3) + 1980, 1);
    STFS(R(3) + 1984, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(3) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        LFS(0, R(4) + 164);
        R(5) = R(5) + 1;
        STFS(R(4) + 188, 0);
        LFS(0, R(4) + 168);
        STFS(R(4) + 192, 0);
        LFS(0, R(4) + AC_POS_X);
        STFS(R(4) + 196, 0);
        R(4) = R(4) + 440;
    }
    R(5) = gm_u32(R(3) + 1772);
    R(4) = R(3) + 2232;
    R(6) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(3) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        gm_set_u32(R(4) + 428, R(5));
        R(5) = R(5) - 1;
        R(4) = R(4) + 440;
        R(6) = R(6) + 1;
    }
    gm_set_u32(R(3) + 2216, R(5));
    R(4) = 0x80B20000u;
    R(5) = gm_u32(R(3) + 11036);
    R(4) = SNK_BSS_B5B0;
    R(0) = gm_u32(R(3) + 11040);
    R(6) = R(3) + 2232;
    LFS(0, SNK_RO_4738);
    R(7) = 0;
    R(0) = gm_u8(R(5) + R(0));
    R(0) = (uint32_t)(int8_t)R(0);
    STFS(R(3) + 1528, 0);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(2, R(4) + R(0));
    R(4) = R(4) + R(0);
    LFS(1, R(4) + 4);
    F(3) = frsp(F(2));
    STFS(sp + 8, 2);
    F(4) = frsp(F(1));
    STFS(sp + 12, 1);
    STFS(R(3) + 1520, 2);
    STFS(R(3) + 1524, 1);
    STFS(R(3) + 1964, 2);
    STFS(R(3) + 1968, 1);
    STFS(R(3) + 1972, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(3) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        STFS(R(6) + AC_POS_Y, 3);
        R(7) = R(7) + 1;
        STFS(R(6) + AC_POS_Z, 4);
        STFS(R(6) + 184, 0);
        R(6) = R(6) + 440;
    }
}

/* 0x80AA8AC0: finalizeState_Collapse1 (daEnSnakeBlock_c::StateID_Collapse1) */
static void snk_finalizeState_Collapse1(GM_CTX) {
}

/* 0x80AA8AD0: executeState_Collapse1 (daEnSnakeBlock_c::StateID_Collapse1) */
static void snk_executeState_Collapse1(GM_CTX) {
    I2_FN(0x80AA8AD0u);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 11036);
    R(3) = R(3) + 1344;
    BL(0x80AA8AF8u, hle_fn_3_104300);
    R(4) = gm_u32(R(29) + 11036);
    R(3) = R(29) + 1788;
    BL(0x80AA8B04u, hle_fn_3_104300);
    NV_R(31, R(29) + 2232);
    NV_R(30, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(29) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(4) = gm_u32(R(29) + 11036);
        R(3) = R(31);
        BL(0x80AA8B1Cu, hle_fn_3_104300);
        NV_R(31, R(31) + 440);
        NV_R(30, R(30) + 1);
    }
    R(3) = R(29);
    BL(0x80AA8B38u, hle_fn_3_105530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = 1;
        BL(0x80AA8B4Cu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80AA8B70: initializeState_Collapse2 (daEnSnakeBlock_c::StateID_Collapse2) */
static void snk_initializeState_Collapse2(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, SNK_RO_4738);
    R(4) = R(3) + 2232;
    gm_set_u32(R(3) + 11056, R(0));
    R(5) = 0;
    STFS(R(3) + 1520, 0);
    STFS(R(3) + 1524, 0);
    STFS(R(3) + 1528, 0);
    STFS(R(3) + 1964, 0);
    STFS(R(3) + 1968, 0);
    STFS(R(3) + 1972, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(3) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        STFS(R(4) + AC_POS_Y, 0);
        R(5) = R(5) + 1;
        STFS(R(4) + AC_POS_Z, 0);
        STFS(R(4) + 184, 0);
        R(4) = R(4) + 440;
    }
}

/* 0x80AA8BD0: finalizeState_Collapse2 (daEnSnakeBlock_c::StateID_Collapse2) */
static void snk_finalizeState_Collapse2(GM_CTX) {
}

/* 0x80AA8BE0: executeState_Collapse2 (daEnSnakeBlock_c::StateID_Collapse2) */
static void snk_executeState_Collapse2(GM_CTX) {
    I2_FN(0x80AA8BE0u);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 1764);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1544;
        BL(0x80AA8C14u, hle_release__9dBg_ctr_cFv);
    }
    R(3) = R(28) + 1344;
    BL(0x80AA8C1Cu, hle_fn_3_1042D0);
    LFS(1, R(28) + 1508);
    LFS(0, R(28) + 1520);
    R(0) = gm_u32(R(28) + 11032);
    FS(4, F(1) + F(0));
    LFS(3, R(28) + 1512);
    LFS(2, R(28) + 1524);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(3) = gm_u32(R(28) + 11056);
    FS(2, F(3) + F(2));
    LFS(1, R(28) + 1516);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    LFS(0, R(28) + 1528);
    STFS(R(28) + 1508, 4);
    FS(0, F(1) + F(0));
    STFS(R(28) + 1512, 2);
    STFS(R(28) + 1516, 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(28) + 2208);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28) + 1988;
            BL(0x80AA8C74u, hle_release__9dBg_ctr_cFv);
        }
        R(3) = R(28) + 1788;
        BL(0x80AA8C7Cu, hle_fn_3_1042D0);
        LFS(1, R(28) + 1952);
        LFS(0, R(28) + 1964);
        LFS(3, R(28) + 1956);
        FS(4, F(1) + F(0));
        LFS(2, R(28) + 1968);
        LFS(1, R(28) + 1960);
        LFS(0, R(28) + 1972);
        FS(2, F(3) + F(2));
        STFS(R(28) + 1952, 4);
        FS(0, F(1) + F(0));
        STFS(R(28) + 1956, 2);
        STFS(R(28) + 1960, 0);
    }
    R(0) = gm_u32(R(28) + 11056);
    R(3) = gm_u32(R(28) + 11032);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7u) != 0; R(4) = (uint32_t)(v_ >> 3); }
    R(0) = R(3) - 1;
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = R(0);
    }
    NV_R(30, R(28) + 2232);
    NV_R(31, R(4) + 1);
    NV_R(29, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(31));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(30) + 200;
        BL(0x80AA8CE0u, hle_release__9dBg_ctr_cFv);
        R(0) = gm_u8(R(30) + 420);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 200;
            BL(0x80AA8CF4u, hle_release__9dBg_ctr_cFv);
        }
        R(3) = R(30);
        BL(0x80AA8CFCu, hle_fn_3_1042D0);
        LFS(1, R(30) + 164);
        NV_R(29, R(29) + 1);
        LFS(0, R(30) + AC_POS_Y);
        FS(0, F(1) + F(0));
        STFS(R(30) + 164, 0);
        LFS(1, R(30) + 168);
        LFS(0, R(30) + AC_POS_Z);
        FS(0, F(1) + F(0));
        STFS(R(30) + 168, 0);
        LFS(1, R(30) + AC_POS_X);
        LFS(0, R(30) + 184);
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 0);
        NV_R(30, R(30) + 440);
    }
    R(4) = gm_u32(R(28) + 11056);
    R(3) = R(28);
    R(0) = R(4) + 1;
    gm_set_u32(R(28) + 11056, R(0));
    BL(0x80AA8D50u, hle_fn_3_105530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = 1;
        BL(0x80AA8D64u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80AA8D90: initializeState_Collapse3 (daEnSnakeBlock_c::StateID_Collapse3) */
static void snk_initializeState_Collapse3(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(5) = R(3) + 2232;
    LFS(0, SNK_RO_4738);
    R(4) = 0;
    STFS(R(3) + 1520, 0);
    STFS(R(3) + 1524, 0);
    STFS(R(3) + 1528, 0);
    STFS(R(3) + 1964, 0);
    STFS(R(3) + 1968, 0);
    STFS(R(3) + 1972, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(3) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        STFS(R(5) + AC_POS_Y, 0);
        R(4) = R(4) + 1;
        STFS(R(5) + AC_POS_Z, 0);
        STFS(R(5) + 184, 0);
        R(5) = R(5) + 440;
    }
}

/* 0x80AA8DF0: finalizeState_Collapse3 (daEnSnakeBlock_c::StateID_Collapse3) */
static void snk_finalizeState_Collapse3(GM_CTX) {
}

/* 0x80AA8E00: executeState_Collapse3 (daEnSnakeBlock_c::StateID_Collapse3) */
static void snk_executeState_Collapse3(GM_CTX) {
    I2_FN(0x80AA8E00u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1764);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1544;
        BL(0x80AA8E30u, hle_release__9dBg_ctr_cFv);
    }
    R(3) = R(29) + 1344;
    BL(0x80AA8E38u, hle_fn_3_1042D0);
    LFS(1, R(29) + 1508);
    LFS(0, R(29) + 1520);
    LFS(3, R(29) + 1512);
    FS(4, F(1) + F(0));
    LFS(2, R(29) + 1524);
    R(0) = gm_u8(R(29) + 2208);
    FS(2, F(3) + F(2));
    LFS(1, R(29) + 1516);
    LFS(0, R(29) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(29) + 1508, 4);
    FS(0, F(1) + F(0));
    STFS(R(29) + 1512, 2);
    STFS(R(29) + 1516, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 1988;
        BL(0x80AA8E7Cu, hle_release__9dBg_ctr_cFv);
    }
    R(3) = R(29) + 1788;
    BL(0x80AA8E84u, hle_fn_3_1042D0);
    LFS(1, R(29) + 1952);
    NV_R(31, R(29) + 2232);
    LFS(0, R(29) + 1964);
    NV_R(30, 0);
    LFS(3, R(29) + 1956);
    FS(4, F(1) + F(0));
    LFS(2, R(29) + 1968);
    LFS(1, R(29) + 1960);
    LFS(0, R(29) + 1972);
    FS(2, F(3) + F(2));
    STFS(R(29) + 1952, 4);
    FS(0, F(1) + F(0));
    STFS(R(29) + 1956, 2);
    STFS(R(29) + 1960, 0);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(29) + 11032);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = gm_u8(R(31) + 420);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 200;
            BL(0x80AA8ED4u, hle_release__9dBg_ctr_cFv);
        }
        R(3) = R(31);
        BL(0x80AA8EDCu, hle_fn_3_1042D0);
        LFS(1, R(31) + 164);
        NV_R(30, R(30) + 1);
        LFS(0, R(31) + AC_POS_Y);
        FS(0, F(1) + F(0));
        STFS(R(31) + 164, 0);
        LFS(1, R(31) + 168);
        LFS(0, R(31) + AC_POS_Z);
        FS(0, F(1) + F(0));
        STFS(R(31) + 168, 0);
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 184);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_X, 0);
        NV_R(31, R(31) + 440);
    }
    R(3) = R(29);
    BL(0x80AA8F28u, hle_fn_3_105530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = 1;
        BL(0x80AA8F3Cu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80AA8F60: dtor (vtable + 0x48) */
static void snk_dtor(GM_CTX) {
    I2_FN(0x80AA8F60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AA0000u;
        R(5) = 440;
        R(4) = D_80AA6A60;
        R(6) = 20;
        R(3) = R(3) + 2232;
        BL(0x80AA8F9Cu, __destroy_arr_802DCA98);
        R(4) = 0x80AA0000u;
        R(3) = R(30) + 1344;
        R(4) = D_80AA6B00;
        R(5) = 444;
        R(6) = 2;
        BL(0x80AA8FB4u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AA8FC0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AA8FCCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AA8FDCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AA9000: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, snakeblock_static_init_a9000: static initialiser of daEnSnakeBlock_c: its state objects Wait 0x80B1B3F8, Move 0x80B1B438, Shake 0x80B1B478, Collapse1 0x80B1B4B8, Collapse2 0x80B1B4F8, Collapse3 0x80B1B538, Stop 0x80B1B578 (vtable 0x80B095FC, functions from 0x80B09434), each named (0x80B0950C..) and registered for destruction with 0x80AA95B0) */
static void snk_staticInit(GM_CTX) {
    I2_FN(0x80AA9000u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, SNK_PROFILE);
    R(3) = SNK_RO_4730;
    NV_R(28, SNK_BSS_B390);
    R(7) = SNK_PTMF;
    R(6) = SNK_PTMF + 12;
    R(5) = SNK_PTMF + 24;
    LFS(2, SNK_RO_4738);
    NV_R(30, SNK_BSS_B3C0);
    LFS(1, SNK_RO_473C);
    LFS(0, SNK_RO_4794);
    R(4) = SNK_STR_WAIT;
    NV_R(27, gm_u32(SNK_PTMF));
    R(3) = SNK_BSS_B3F8;
    R(12) = gm_u32(SNK_PTMF + 4);
    R(11) = gm_u32(SNK_PTMF + 8);
    R(10) = gm_u32(SNK_PTMF + 12);
    R(9) = gm_u32(SNK_PTMF + 16);
    R(8) = gm_u32(SNK_PTMF + 20);
    R(7) = gm_u32(SNK_PTMF + 24);
    R(6) = gm_u32(SNK_PTMF + 28);
    R(0) = gm_u32(SNK_PTMF + 32);
    STFS(SNK_BSS_B3C0, 2);
    STFS(SNK_BSS_B3C4, 2);
    STFS(SNK_BSS_B3C8, 2);
    STFS(SNK_BSS_B3CC, 1);
    STFS(SNK_BSS_B3D0, 2);
    STFS(SNK_BSS_B3D4, 0);
    STFS(SNK_BSS_B3D8, 0);
    STFS(SNK_BSS_B3DC, 2);
    STFS(SNK_BSS_B3E0, 1);
    STFS(SNK_BSS_B3E4, 2);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80AA90C4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = SNK_BSS_B3F8;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, SNK_DATA_95FC);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80AB0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = D_80AA95B0;
    R(10) = gm_u32(sp + 236);
    R(5) = SNK_BSS_B3EC;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(SNK_BSS_B3F8, R(30));
    gm_set_u32(SNK_BSS_B404, R(27));
    gm_set_u32(SNK_BSS_B408, R(12));
    gm_set_u32(SNK_BSS_B40C, R(11));
    gm_set_u32(SNK_BSS_B410, R(10));
    gm_set_u32(SNK_BSS_B414, R(9));
    gm_set_u32(SNK_BSS_B418, R(8));
    gm_set_u32(SNK_BSS_B41C, R(7));
    gm_set_u32(SNK_BSS_B420, R(6));
    gm_set_u32(SNK_BSS_B424, R(0));
    BL(0x80AA912Cu, __register_global_object_809A2E40);
    R(3) = SNK_PTMF + 36;
    R(6) = SNK_PTMF + 48;
    R(5) = SNK_PTMF + 60;
    NV_R(27, gm_u32(SNK_PTMF + 36));
    R(12) = gm_u32(SNK_PTMF + 40);
    R(4) = SNK_STR_MOVE;
    R(11) = gm_u32(SNK_PTMF + 44);
    R(3) = SNK_BSS_B438;
    R(10) = gm_u32(SNK_PTMF + 48);
    R(9) = gm_u32(SNK_PTMF + 52);
    R(8) = gm_u32(SNK_PTMF + 56);
    R(7) = gm_u32(SNK_PTMF + 60);
    R(6) = gm_u32(SNK_PTMF + 64);
    R(0) = gm_u32(SNK_PTMF + 68);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80AA918Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SNK_BSS_B438;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80AA95B0;
    R(11) = gm_u32(sp + 220);
    R(5) = SNK_BSS_B428;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(SNK_BSS_B438, R(30));
    gm_set_u32(SNK_BSS_B444, R(27));
    gm_set_u32(SNK_BSS_B448, R(12));
    gm_set_u32(SNK_BSS_B44C, R(11));
    gm_set_u32(SNK_BSS_B450, R(10));
    gm_set_u32(SNK_BSS_B454, R(9));
    gm_set_u32(SNK_BSS_B458, R(8));
    gm_set_u32(SNK_BSS_B45C, R(7));
    gm_set_u32(SNK_BSS_B460, R(6));
    gm_set_u32(SNK_BSS_B464, R(0));
    BL(0x80AA91E8u, __register_global_object_809A2E40);
    R(3) = SNK_PTMF + 72;
    R(6) = SNK_PTMF + 84;
    R(5) = SNK_PTMF + 96;
    NV_R(27, gm_u32(SNK_PTMF + 72));
    R(12) = gm_u32(SNK_PTMF + 76);
    R(4) = SNK_STR_SHAKE;
    R(11) = gm_u32(SNK_PTMF + 80);
    R(3) = SNK_BSS_B478;
    R(10) = gm_u32(SNK_PTMF + 84);
    R(9) = gm_u32(SNK_PTMF + 88);
    R(8) = gm_u32(SNK_PTMF + 92);
    R(7) = gm_u32(SNK_PTMF + 96);
    R(6) = gm_u32(SNK_PTMF + 100);
    R(0) = gm_u32(SNK_PTMF + 104);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80AA9248u, hle___ct__12dStateBase_cFPCc);
    R(3) = SNK_BSS_B478;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80AA95B0;
    R(11) = gm_u32(sp + 184);
    R(5) = SNK_BSS_B468;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(SNK_BSS_B478, R(30));
    gm_set_u32(SNK_BSS_B484, R(27));
    gm_set_u32(SNK_BSS_B488, R(12));
    gm_set_u32(SNK_BSS_B48C, R(11));
    gm_set_u32(SNK_BSS_B490, R(10));
    gm_set_u32(SNK_BSS_B494, R(9));
    gm_set_u32(SNK_BSS_B498, R(8));
    gm_set_u32(SNK_BSS_B49C, R(7));
    gm_set_u32(SNK_BSS_B4A0, R(6));
    gm_set_u32(SNK_BSS_B4A4, R(0));
    BL(0x80AA92A4u, __register_global_object_809A2E40);
    R(3) = SNK_PTMF + 108;
    R(6) = SNK_PTMF + 120;
    R(5) = SNK_PTMF + 132;
    NV_R(27, gm_u32(SNK_PTMF + 108));
    R(12) = gm_u32(SNK_PTMF + 112);
    R(4) = SNK_STR_COLLAPSE1;
    R(11) = gm_u32(SNK_PTMF + 116);
    R(3) = SNK_BSS_B4B8;
    R(10) = gm_u32(SNK_PTMF + 120);
    R(9) = gm_u32(SNK_PTMF + 124);
    R(8) = gm_u32(SNK_PTMF + 128);
    R(7) = gm_u32(SNK_PTMF + 132);
    R(6) = gm_u32(SNK_PTMF + 136);
    R(0) = gm_u32(SNK_PTMF + 140);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AA9304u, hle___ct__12dStateBase_cFPCc);
    R(3) = SNK_BSS_B4B8;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80AA95B0;
    R(11) = gm_u32(sp + 148);
    R(5) = SNK_BSS_B4A8;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SNK_BSS_B4B8, R(30));
    gm_set_u32(SNK_BSS_B4C4, R(27));
    gm_set_u32(SNK_BSS_B4C8, R(12));
    gm_set_u32(SNK_BSS_B4CC, R(11));
    gm_set_u32(SNK_BSS_B4D0, R(10));
    gm_set_u32(SNK_BSS_B4D4, R(9));
    gm_set_u32(SNK_BSS_B4D8, R(8));
    gm_set_u32(SNK_BSS_B4DC, R(7));
    gm_set_u32(SNK_BSS_B4E0, R(6));
    gm_set_u32(SNK_BSS_B4E4, R(0));
    BL(0x80AA9360u, __register_global_object_809A2E40);
    R(3) = SNK_PTMF + 144;
    R(6) = SNK_PTMF + 156;
    R(5) = SNK_PTMF + 168;
    NV_R(27, gm_u32(SNK_PTMF + 144));
    R(12) = gm_u32(SNK_PTMF + 148);
    R(4) = SNK_STR_COLLAPSE2;
    R(11) = gm_u32(SNK_PTMF + 152);
    R(3) = SNK_BSS_B4F8;
    R(10) = gm_u32(SNK_PTMF + 156);
    R(9) = gm_u32(SNK_PTMF + 160);
    R(8) = gm_u32(SNK_PTMF + 164);
    R(7) = gm_u32(SNK_PTMF + 168);
    R(6) = gm_u32(SNK_PTMF + 172);
    R(0) = gm_u32(SNK_PTMF + 176);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AA93C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SNK_BSS_B4F8;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AA95B0;
    R(11) = gm_u32(sp + 112);
    R(5) = SNK_BSS_B4E8;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SNK_BSS_B4F8, R(30));
    gm_set_u32(SNK_BSS_B504, R(27));
    gm_set_u32(SNK_BSS_B508, R(12));
    gm_set_u32(SNK_BSS_B50C, R(11));
    gm_set_u32(SNK_BSS_B510, R(10));
    gm_set_u32(SNK_BSS_B514, R(9));
    gm_set_u32(SNK_BSS_B518, R(8));
    gm_set_u32(SNK_BSS_B51C, R(7));
    gm_set_u32(SNK_BSS_B520, R(6));
    gm_set_u32(SNK_BSS_B524, R(0));
    BL(0x80AA941Cu, __register_global_object_809A2E40);
    R(3) = SNK_PTMF + 180;
    R(6) = SNK_PTMF + 192;
    R(5) = SNK_PTMF + 204;
    NV_R(27, gm_u32(SNK_PTMF + 180));
    R(12) = gm_u32(SNK_PTMF + 184);
    R(4) = SNK_STR_COLLAPSE3;
    R(11) = gm_u32(SNK_PTMF + 188);
    R(3) = SNK_BSS_B538;
    R(10) = gm_u32(SNK_PTMF + 192);
    R(9) = gm_u32(SNK_PTMF + 196);
    R(8) = gm_u32(SNK_PTMF + 200);
    R(7) = gm_u32(SNK_PTMF + 204);
    R(6) = gm_u32(SNK_PTMF + 208);
    R(0) = gm_u32(SNK_PTMF + 212);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AA947Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SNK_BSS_B538;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80AA95B0;
    R(11) = gm_u32(sp + 76);
    R(5) = SNK_BSS_B528;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SNK_BSS_B538, R(30));
    gm_set_u32(SNK_BSS_B544, R(27));
    gm_set_u32(SNK_BSS_B548, R(12));
    gm_set_u32(SNK_BSS_B54C, R(11));
    gm_set_u32(SNK_BSS_B550, R(10));
    gm_set_u32(SNK_BSS_B554, R(9));
    gm_set_u32(SNK_BSS_B558, R(8));
    gm_set_u32(SNK_BSS_B55C, R(7));
    gm_set_u32(SNK_BSS_B560, R(6));
    gm_set_u32(SNK_BSS_B564, R(0));
    BL(0x80AA94D8u, __register_global_object_809A2E40);
    R(3) = SNK_PTMF + 216;
    R(6) = SNK_PTMF + 228;
    R(5) = SNK_PTMF + 240;
    NV_R(27, gm_u32(SNK_PTMF + 216));
    R(12) = gm_u32(SNK_PTMF + 220);
    R(4) = SNK_STR_STOP;
    R(11) = gm_u32(SNK_PTMF + 224);
    R(3) = SNK_BSS_B578;
    R(10) = gm_u32(SNK_PTMF + 228);
    R(9) = gm_u32(SNK_PTMF + 232);
    R(8) = gm_u32(SNK_PTMF + 236);
    R(7) = gm_u32(SNK_PTMF + 240);
    R(6) = gm_u32(SNK_PTMF + 244);
    R(0) = gm_u32(SNK_PTMF + 248);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AA9538u, hle___ct__12dStateBase_cFPCc);
    R(3) = SNK_BSS_B578;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AA95B0;
    R(10) = gm_u32(sp + 20);
    R(5) = SNK_BSS_B568;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SNK_BSS_B578, R(30));
    gm_set_u32(SNK_BSS_B584, R(29));
    gm_set_u32(SNK_BSS_B588, R(12));
    gm_set_u32(SNK_BSS_B58C, R(11));
    gm_set_u32(SNK_BSS_B590, R(10));
    gm_set_u32(SNK_BSS_B594, R(9));
    gm_set_u32(SNK_BSS_B598, R(8));
    gm_set_u32(SNK_BSS_B59C, R(7));
    gm_set_u32(SNK_BSS_B5A0, R(6));
    gm_set_u32(SNK_BSS_B5A4, R(0));
    BL(0x80AA9594u, __register_global_object_809A2E40);
    R(11) = sp + 288;
}

/* ================================================================== daEnStarCoin_c (sc, linked 0x80AA9730-0x80AAB40F) */

/* 0x80AA9730: the profile's build (EN_STAR_COIN): new daEnStarCoin_c, its constructor inlined - (gm_en_enemies.c, starcoin_build_a9730: build function of daEnStarCoin_c (profile 0x80B09630): allocates 1760 bytes, dEn_c's constructor, the vtable 0x80B096B0, fn_800C0D70 on +1320, heap allocator +1556, +1584 cleared, model +1588; returns the object or 0) */
static void sc_build(GM_CTX) {
    I2_FN(0x80AA9730u);
    R(3) = 1760;
    BL(0x80AA9748u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AA9758u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1320;
        R(4) = SC_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AA976Cu, fn_800C0D70);
        R(3) = R(31) + 1556;
        BL(0x80AA9774u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1584, R(0));
        R(3) = R(31) + 1588;
        BL(0x80AA9784u, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80AA97A0: the profile's build (EN_STAR_COIN_LINE): new daEnStarCoin_c (the same class as EN_STAR_COIN), its constructor inlined */
static void sc_buildLine(GM_CTX) {
    I2_FN(0x80AA97A0u);
    R(3) = 1760;
    BL(0x80AA97B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AA97C8u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1320;
        R(4) = SC_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AA97DCu, fn_800C0D70);
        R(3) = R(31) + 1556;
        BL(0x80AA97E4u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1584, R(0));
        R(3) = R(31) + 1588;
        BL(0x80AA97F4u, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80AA9810: the profile's build (EN_STAR_COIN_VOLT): new daEnStarCoin_c, its constructor inlined */
static void sc_buildVolt(GM_CTX) {
    I2_FN(0x80AA9810u);
    R(3) = 1760;
    BL(0x80AA9828u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AA9838u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1320;
        R(4) = SC_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AA984Cu, fn_800C0D70);
        R(3) = R(31) + 1556;
        BL(0x80AA9854u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1584, R(0));
        R(3) = R(31) + 1588;
        BL(0x80AA9864u, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80AA9880: create (vtable + 0x8) - (gm_en_enemies.c, starcoin_create_a9880: daEnStarCoin_c create: kind +1680 by profile (0x3E = 1, 0x3F = 2, else 0) with its own settings fields; returns 2 when RestoreObjectState says it is gone or fn_3_1072B0 says the coin +1708 (settings bits 8-11) is taken; else the model fn_3_107380, position and pos.z adjusted, rot.y from the shared s16 0x80429E82, the collider +328 added, the visible box; kind 1 runs fn_3_107200, kind 2 fn_3_1070F0 (SearchID 0x80B1B5E8 when it finds nothing); otherwise the state GetWait 0x80B1B628; returns 1) */
static void sc_create(GM_CTX) {
    I2_FN(0x80AA9880u);
    gptr sp = gm_frame_sp;
    int skip_80AA9960 = 0;
    int skip_80AA9998 = 0;
    int skip_80AA9A68 = 0;
    int skip_80AA9A74 = 0;
    int skip_80AA9ABC = 0;
    int skip_80AA9AC4 = 0;
    int skip_80AA9BC4 = 0;
    int skip_80AA9C0C = 0;
    int skip_80AA9C14 = 0;
    int skip_80AA9C84 = 0;
    R(0) = 0;
    NV_R(31, SC_RO_47A0);
    NV_R(29, R(3));
    R(4) = gm_u16(R(3) + FB_PROF_NAME);
    gm_set_u32(R(3) + 1680, R(0));
    cr_cmp_u(ctx, 0, R(4), 0x3Eu);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1680, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(4), 0x3Fu);
        if (CR_BIT(ctx, 2)) {
            R(0) = 2;
            gm_set_u32(R(3) + 1680, R(0));
        }
    }
    LFS(1, R(3) + AC_POS_Y);
    NV_R(28, 0);
    LFS(0, SC_RO_4840);
    R(0) = gm_u32(R(3) + 1680);
    LFS(2, R(3) + AC_POS_Y);
    FS(0, F(1) - F(0));
    LFS(3, R(3) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(3) + AC_POS_Z);
    STFS(R(3) + 1664, 3);
    NV_R(30, gm_u32(R(3) + 4));
    STFS(R(3) + 1668, 2);
    STFS(R(3) + 1672, 1);
    STFS(R(3) + AC_POS_Y, 0);
    gm_set_u32(R(3) + 1716, R(28));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (!CR_BIT(ctx, 2)) skip_80AA9960 = 1;
        if (!skip_80AA9960) {
            R(0) = R(30) & 0xFu;
            CR0(ctx, R(0));
            R(5) = rotl32(R(30), 30) & 0x1Cu;
            R(4) = SC_RO_4810;
            LFS(0, R(4) + R(5));
            gm_set_u32(R(3) + 1688, R(0));
            STFS(R(3) + 1692, 0);
            if (CR_BIT(ctx, 2)) skip_80AA9998 = 1;
            if (!skip_80AA9998) {
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(3) + 1692, 0);
                skip_80AA9998 = 1;
            }
        }
    }
    if (!skip_80AA9960 && !skip_80AA9998) {
        R(4) = rotl32(R(30), 28) & 0xFu;
        R(0) = rotl32(R(30), 3) & 0x1u;
        gm_set_u32(R(3) + 1696, R(4));
        NV_R(28, rotl32(R(30), 4) & 0x1u);
        gm_set_u32(R(3) + 1716, R(0));
        skip_80AA9998 = 1;
    }
    if (!skip_80AA9998) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(30), 28) & 0x7u;
            R(4) = 0x43300000u;
            gm_set_u32(sp + 12, R(0));
            R(5) = R(30) & 0xFu;
            { uint32_t ea_ = SC_RO_4860; FU(1) = ld64(base, ea_); }
            R(0) = rotl32(R(30), 4) & 0xFu;
            gm_set_u32(sp + 8, R(4));
            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
            gm_set_u32(R(3) + 1748, R(5));
            FS(0, F(0) - F(1));
            gm_set_u8(R(3) + 1752, R(0));
            STFS(R(3) + 1740, 0);
        }
    }
    R(3) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    R(3) = gm_u32(D_80429F30);
    R(4) = gm_u8(R(4) + 4622);
    LFS(1, R(29) + 1664);
    LFS(2, R(29) + 1668);
    BL(0x80AA99B8u, hle_RestoreObjectState);
    R(0) = R(3) & 0xFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_80429D14);
            R(0) = gm_u8(R(3) + 0);
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 0, R(0));
        }
        R(3) = 2;
    } else {
        R(3) = rotl32(R(30), 24) & 0xFu;
        R(0) = 0;
        gm_set_u32(R(29) + 1708, R(3));
        gm_set_u32(R(29) + 1704, R(0));
        BL(0x80AA99F8u, hle_fn_3_1072E0);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(29) + 1704, R(0));
        }
        R(3) = gm_u32(R(29) + 1708);
        BL(0x80AA9A18u, hle_fn_3_1072B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80AA9A30u, hle_fn_3_107380);
            LFS(0, R(29) + AC_POS_X);
            R(3) = rotl32(R(30), 12) & 0xFu;
            LFS(1, SC_RO_4844);
            R(0) = gm_u32(R(29) + 1680);
            FS(0, F(0) + F(1));
            gm_set_u32(R(29) + 1700, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            STFS(R(29) + AC_POS_X, 0);
            if (!CR_BIT(ctx, 2)) skip_80AA9A68 = 1;
            if (!skip_80AA9A68) {
                LFS(1, R(29) + AC_POS_Y);
                LFS(0, SC_RO_4848);
                FS(0, F(1) - F(0));
                STFS(R(29) + AC_POS_Y, 0);
                skip_80AA9A74 = 1;
            }
        }
        if (!skip_80AA9A68 && !skip_80AA9A74) {
            R(3) = 2;
            return;
        }
        if (!skip_80AA9A74) {
            LFS(0, R(29) + AC_POS_Y);
            FS(0, F(0) - F(1));
            STFS(R(29) + AC_POS_Y, 0);
        }
        R(3) = 0x80430000u;
        R(0) = gm_u8(D_80429D28);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1680);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) skip_80AA9ABC = 1;
            if (!skip_80AA9ABC) {
                R(0) = R(30) & 0xFu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(0, SC_RO_4854);
                    STFS(R(29) + AC_POS_Z, 0);
                    skip_80AA9AC4 = 1;
                }
                if (!skip_80AA9AC4) {
                    LFS(0, SC_RO_4850);
                    STFS(R(29) + AC_POS_Z, 0);
                    skip_80AA9AC4 = 1;
                }
            }
        }
        if (!skip_80AA9ABC && !skip_80AA9AC4) {
            LFS(0, SC_RO_484C);
            STFS(R(29) + AC_POS_Z, 0);
            skip_80AA9AC4 = 1;
        }
        if (!skip_80AA9AC4) {
            LFS(0, SC_RO_4854);
            STFS(R(29) + AC_POS_Z, 0);
        }
        R(0) = rotl32(R(30), 20) & 0xFu;
        R(3) = 0x80430000u;
        gm_set_u32(R(29) + 1712, R(0));
        R(3) = D_80429E80;
        R(0) = rotl32(R(30), 16) & 0xFu;
        CR0(ctx, R(0));
        LFS(3, R(29) + AC_POS_X);
        R(4) = (uint32_t)gm_s16(D_80429E82);
        R(3) = 0;
        LFS(0, SC_RO_4858);
        R(0) = -1;
        LFS(2, R(29) + AC_POS_Y);
        LFS(1, R(29) + AC_POS_Z);
        gm_set_u16(R(29) + AC_ANGLE_Y, R(4));
        gm_set_u16(R(29) + 1726, R(3));
        gm_set_u8(R(29) + 1730, R(0));
        gm_set_u8(R(29) + 1733, R(3));
        gm_set_u8(R(29) + 1734, R(3));
        gm_set_u32(R(29) + 1736, R(3));
        gm_set_u32(R(29) + 1296, R(3));
        STFS(R(29) + 1652, 3);
        STFS(R(29) + 1656, 2);
        STFS(R(29) + 1660, 1);
        STFS(R(29) + AC_SCALE_X, 0);
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(29);
            R(3) = R(29) + 328;
            R(5) = SC_RO_47E8;
            BL(0x80AA9B3Cu, hle_ActivePhysics_InitWithStruct);
        } else {
            R(4) = R(29);
            R(3) = R(29) + 328;
            R(5) = SC_RO_47C4;
            BL(0x80AA9B50u, hle_ActivePhysics_InitWithStruct);
        }
        R(3) = R(29) + 328;
        BL(0x80AA9B58u, hle_ActivePhysics_AddToList);
        R(0) = gm_u32(R(29) + 1712);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                LFS(0, SC_RO_4854);
                STFS(R(29) + AC_POS_Z, 0);
            } else {
                R(3) = 0x80430000u;
                LFS(0, SC_RO_484C);
                R(3) = D_8042BB18;
                STFS(R(29) + AC_POS_Z, 0);
                R(0) = gm_u8(R(3) + R(0));
                gm_set_u8(R(29) + 487, R(0));
            }
        }
        R(3) = 0x80430000u;
        R(0) = gm_u8(D_80429D18);
        gm_set_u16(R(29) + 1724, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1700);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 54;
                gm_set_u8(R(29) + 1732, R(0));
                skip_80AA9BC4 = 1;
            }
        }
        if (!skip_80AA9BC4) {
            R(0) = 0;
            gm_set_u8(R(29) + 1732, R(0));
        }
        R(0) = gm_u32(R(29) + 1680);
        LFS(1, SC_RO_485C);
        LFS(0, SC_RO_4844);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        STFS(R(29) + 800, 1);
        STFS(R(29) + 804, 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (!CR_BIT(ctx, 2)) skip_80AA9C84 = 1;
            if (!skip_80AA9C84) {
                R(0) = gm_u32(R(29) + 1748);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 1)) skip_80AA9C0C = 1;
                if (!skip_80AA9C0C) {
                    LFS(0, R(29) + AC_POS_X);
                    STFS(R(29) + 1744, 0);
                    skip_80AA9C14 = 1;
                }
            }
        }
        if (!skip_80AA9C0C && !skip_80AA9C14 && !skip_80AA9C84) {
            R(3) = R(29);
            BL(0x80AA9BE8u, hle_fn_3_107200);
            skip_80AA9C84 = 1;
        }
        if (!skip_80AA9C14 && !skip_80AA9C84) {
            LFS(0, R(29) + AC_POS_Y);
            STFS(R(29) + 1744, 0);
        }
        if (!skip_80AA9C84) {
            R(4) = SC_RO_4830;
            LFS(3, SC_RO_4830);
            LFS(2, SC_RO_4834);
            R(3) = R(29);
            LFS(0, SC_RO_483C);
            LFS(1, SC_RO_4838);
            STFS(R(29) + 800, 3);
            STFS(R(29) + 804, 2);
            STFS(R(29) + 792, 1);
            STFS(R(29) + 796, 0);
            BL(0x80AA9C40u, hle_fn_3_1070F0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                BL(0x80AA9C54u, hle_fn_3_107150);
                R(3) = R(29);
                BL(0x80AA9C5Cu, hle_fn_3_107160);
            } else {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = SC_BSS_B5E8;
                ctx->ctr = R(12);
                { ctx->lr = 0x80AA9C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 1;
                return;
            }
        }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SC_BSS_B628;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA9CA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80AA9CD0: execute (vtable + 0x20) - (gm_en_enemies.c, starcoin_execute_a9cd0: daEnStarCoin_c execute: runs the state manager +916; while the byte +1734 is 0, kind 1 runs fn_3_107260 and outside DemoDown 0x80B1B668 checkZoneBoundaries(0); otherwise follows the parent actor (GetObjectParent): position from its +2272..+2280 (raised by a constant) and scale from its +2296; returns 1) */
static void sc_execute(GM_CTX) {
    I2_FN(0x80AA9CD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AA9CF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1734);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1680);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AA9D18u, hle_fn_3_107260);
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA9D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SC_BSS_B668;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA9D44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80AA9D60u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        }
    } else {
        R(3) = R(31);
        BL(0x80AA9D6Cu, hle_GetObjectParent);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(3) + 2272);
            R(4) = 0x80AD0000u;
            STFS(R(31) + AC_POS_X, 0);
            LFS(1, SC_RO_D4A0);
            LFS(0, R(3) + 2276);
            STFS(R(31) + AC_POS_Y, 0);
            FS(0, F(0) + F(1));
            LFS(1, R(3) + 2280);
            STFS(R(31) + AC_POS_Z, 1);
            STFS(R(31) + AC_POS_Y, 0);
            LFS(0, R(3) + 2296);
            STFS(R(31) + AC_SCALE_X, 0);
            STFS(R(31) + AC_SCALE_Y, 0);
            STFS(R(31) + AC_SCALE_Z, 0);
        }
    }
    R(3) = 1;
}

/* 0x80AA9DD0: draw (vtable + 0x2C) - (gm_en_enemies.c, starcoin_draw_a9dd0: daEnStarCoin_c draw: unless the byte +1733 is set, the matrix +124 from the position (fn_80064AF0) and rot.y, given to the model +1588 with the scale +220 and calcWorld, then its vfunc +20; returns 1) */
static void sc_draw(GM_CTX) {
    I2_FN(0x80AA9DD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1733);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + AC_POS_Z);
        R(4) = sp + 12;
        LFS(1, R(3) + AC_POS_Y);
        R(5) = 1;
        LFS(2, R(3) + AC_POS_X);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        gm_set_u16(sp + 12, R(0));
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        gm_set_u16(sp + 14, R(0));
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(3) = sp + 20;
        gm_set_u16(sp + 16, R(0));
        BL(0x80AA9E30u, hle_fn_80064AF0);
        LFS(3, sp + 28);
        R(3) = R(31) + 124;
        LFS(2, sp + 24);
        LFS(1, sp + 20);
        BL(0x80AA9E44u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(sp + 14);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80AA9E58u, hle_applyRotationY__4mMtxFPs);
        R(3) = R(31) + 1588;
        R(4) = R(31) + 124;
        BL(0x80AA9E64u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1588;
        R(4) = R(31) + 220;
        BL(0x80AA9E70u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1588;
        R(4) = 0;
        BL(0x80AA9E7Cu, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(31) + 1588);
        R(3) = R(31) + 1588;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AA9E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AA9EB0: doDelete (vtable + 0x14) - (gm_en_enemies.c, starcoin_ret1_a9eb0: daEnStarCoin_c slot +20 (doDelete): returns 1) */
static void sc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AA9EC0: (by use) calls search */
static void sc_f9EC0(GM_CTX) {
    I2_FN(0x80AA9EC0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 572;
        BL(0x80AA9EFCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1752);
        R(0) = gm_u8(R(3) + 1080);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
}

/* 0x80AA9F20: (by use) no calls */
static void sc_f9F20(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1736, R(0));
}

/* 0x80AA9F30: (by use) calls search */
static void sc_f9F30(GM_CTX) {
    I2_FN(0x80AA9F30u);
    int skip_80AA9F90 = 0;
    int skip_80AA9FA0 = 0;
    int skip_80AA9FB0 = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1736);
    BL(0x80AA9F4Cu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1748);
        LFS(1, R(3) + 1076);
        LFS(0, R(31) + 1740);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        FS(1, F(1) * F(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) skip_80AA9F90 = 1;
            if (!skip_80AA9F90) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                if (CR_BIT(ctx, 2)) skip_80AA9FA0 = 1;
                if (!skip_80AA9FA0) {
                    skip_80AA9FB0 = 1;
                }
            }
        }
        if (!skip_80AA9F90 && !skip_80AA9FA0 && !skip_80AA9FB0) {
            LFS(0, R(31) + 1744);
            FS(0, F(0) + F(1));
            STFS(R(31) + AC_POS_X, 0);
            return;
        }
        if (!skip_80AA9FA0 && !skip_80AA9FB0) {
            LFS(0, R(31) + 1744);
            FS(0, F(0) - F(1));
            STFS(R(31) + AC_POS_X, 0);
            return;
        }
        if (!skip_80AA9FB0) {
            LFS(0, R(31) + 1744);
            FS(0, F(0) + F(1));
            STFS(R(31) + AC_POS_Y, 0);
            return;
        }
        LFS(0, R(31) + 1744);
        FS(0, F(0) - F(1));
        STFS(R(31) + AC_POS_Y, 0);
    }
}

/* 0x80AA9FD0: (by use) calls fn_800C10F0, fn_800C1580 */
static void sc_f9FD0(GM_CTX) {
    I2_FN(0x80AA9FD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = 0;
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    LFS(1, R(3) + 1692);
    R(3) = R(3) + 1320;
    BL(0x80AAA00Cu, fn_800C10F0);
    R(3) = R(31) + 1320;
    BL(0x80AAA014u, fn_800C1580);
}

/* 0x80AAA030: (by use) calls fn_800C1230, fn_800C12B0 */
static void sc_fA030(GM_CTX) {
    I2_FN(0x80AAA030u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1320;
    BL(0x80AAA04Cu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1320;
    BL(0x80AAA058u, fn_800C12B0);
    LFS(0, sp + 8);
    STFS(R(31) + AC_POS_X, 0);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80AAA080: (by use) no calls */
static void sc_fA080(GM_CTX) {
    R(4) = 0x80370000u;
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = D_803741B0;
    R(4) = gm_u32(R(4) + R(0));
    { uint32_t a_ = R(4); R(3) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
    R(0) = R(4) - 4;
    R(0) = R(3) | R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80AAA0B0: (gm_en_enemies.c, starcoin_is_collected_aa0b0: daEnStarCoin_c: 1 when the coin number r3 is marked in the current save (getSaveGame(-1), fn_800CE210 with the world +4620 and level +4621 of the global 0x8042A1C8), which is only checked when the word 0x80315B98 is 0 and the world is below 10 and the level below 42; else 0) */
static void sc_isCollected(GM_CTX) {
    I2_FN(0x80AAA0B0u);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = gm_u32(D_8042A040);
    R(4) = -1;
    NV_R(31, gm_u32(D_8042A1C8));
    BL(0x80AAA0E4u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = 0x80310000u;
    NV_R(30, 0);
    R(4) = D_80315B90;
    R(0) = gm_u32(D_80315B98);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(31) + 4620);
        R(5) = gm_u8(R(31) + 4621);
        cr_cmp_u(ctx, 0, R(4), 0xAu);
        if (CR_BIT(ctx, 0)) {
            cr_cmp_u(ctx, 0, R(5), 0x2Au);
            if (CR_BIT(ctx, 0)) {
                R(6) = R(29);
                BL(0x80AAA11Cu, hle_fn_800CE210);
                R(0) = R(3) & 0xFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(30, 1);
                }
            }
        }
    }
    R(3) = R(30);
}

/* 0x80AAA150: (gm_en_enemies.c, starcoin_model_setup_aa150: daEnStarCoin_c model setup: frame heap on +1556, "g3d/star_coin.brres" from the archive "star_coin" as +1584, the model named by the table 0x80B09670[+1704] (star_coinA or star_coinB) set up at +1588 (fn_80064BF0); the heap adjusted) */
static void sc_modelSetup(GM_CTX) {
    I2_FN(0x80AAA150u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, SC_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1556;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AAA18Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = SC_DATA_9678;
    R(3) = gm_u32(D_8042A038);
    R(4) = SC_DATA_968C;
    R(3) = R(3) + 4;
    BL(0x80AAA1A4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1704);
    R(4) = SC_DATA_9670;
    gm_set_u32(R(30) + 1584, R(3));
    R(3) = R(30) + 1584;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80AAA1C0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1588;
    R(4) = sp + 8;
    R(5) = R(30) + 1556;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AAA1E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1588;
    BL(0x80AAA1E8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1556;
    BL(0x80AAA1F0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AAA210: (by use) no calls */
static void sc_fA210(GM_CTX) {
    R(3) = 0x80370000u;
    { uint32_t ea_ = D_803741B0; R(0) = gm_u32(ea_); R(3) = ea_; }
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
    }
    R(0) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = gm_u32(R(3) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = R(4) - 3;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80AAA260: (by use) calls getSaveGame, CheckLevelCondition */
static void sc_fA260(GM_CTX) {
    I2_FN(0x80AAA260u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1704);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(5) = 0x80310000u;
        R(3) = 0x80430000u;
        R(5) = D_80315B90;
        R(3) = gm_u32(D_8042A040);
        NV_R(29, gm_u8(D_80315B9C));
        R(4) = -1;
        NV_R(28, gm_u8(D_80315B9D));
        BL(0x80AAA2A8u, hle_getSaveGame__10dSaveMng_cFSc);
        NV_R(31, 0x80AD0000u);
        NV_R(30, 0x80370000u);
        NV_R(27, R(3));
        NV_R(26, 0);
        NV_R(31, SC_RO_4868);
        NV_R(30, D_803741B0);
        NV_R(25, 0);
        for (;;) {
            R(6) = gm_u32(R(31) + 0);
            R(3) = R(27);
            R(4) = R(29);
            R(5) = R(28);
            BL(0x80AAA2D8u, hle_CheckLevelCondition__9SaveBlockFiii);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(26, R(26) + 1);
            } else {
                R(0) = gm_u32(R(30) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(26, R(26) + 1);
                }
            }
            NV_R(25, R(25) + 1);
            NV_R(30, R(30) + 4);
            cr_cmp_u(ctx, 0, R(25), 0x3u);
            NV_R(31, R(31) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(0) = R(26) - 3;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
    R(11) = sp + 48;
}

/* 0x80AAA330: (by use) calls ScoreSet, getPlayer, bta_sys_register, StoreObjectState, OneofManySoundPlayers, fn_80058170 ..; 3 calls to the row's own; 1 virtual / pointer call */
static void sc_fA330(GM_CTX) {
    I2_FN(0x80AAA330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1704);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u16(R(3) + 1726, R(0));
    }
    R(6) = gm_u8(R(31) + 1730);
    R(3) = 0x80430000u;
    R(7) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(2, D_8042CC8C);
    R(4) = R(31);
    R(3) = gm_u32(D_8042A050);
    R(6) = (uint32_t)(int8_t)R(6);
    LFS(1, D_8042CC88);
    R(5) = 6;
    BL(0x80AAA38Cu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(3) = gm_u8(R(31) + 1730);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80AAA398u, hle_getPlayer__9daPyMng_cFi);
    NV_R(29, R(3));
    R(3) = gm_u32(R(31) + 1708);
    R(4) = gm_u32(R(29) + 5332);
    BL(0x80AAA3A8u, hle_bta_sys_register);
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    R(5) = 1;
    R(3) = gm_u32(D_80429F30);
    R(4) = gm_u8(R(4) + 4622);
    LFS(1, R(31) + 1664);
    LFS(2, R(31) + 1668);
    BL(0x80AAA3CCu, hle_StoreObjectState);
    R(3) = D_80315B90;
    R(0) = gm_u32(D_80315B98);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AAA3E8u, hle_fn_3_107440);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_80429FB0);
            BL(0x80AAA3FCu, hle_OneofManySoundPlayers);
        }
        R(3) = R(31);
        BL(0x80AAA404u, hle_fn_3_107490);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80AAA414u, hle_fn_80058170);
            R(3) = gm_u8(R(31) + 1730);
            R(3) = (uint32_t)(int8_t)R(3);
            BL(0x80AAA420u, getRemotePlayer__6dAudioFi_80069530);
            R(4) = 0x80430000u;
            NV_R(30, R(3));
            NV_R(29, gm_u32(D_80429D60));
            R(3) = sp + 16;
            R(4) = R(31) + 172;
            BL(0x80AAA438u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(6) = R(30);
            R(5) = sp + 16;
            R(4) = 590;
            BL(0x80AAA44Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    }
    R(3) = gm_u8(R(31) + 1730);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80AAA458u, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(30, gm_u32(D_80429D60));
    R(3) = sp + 8;
    R(4) = R(31) + 172;
    BL(0x80AAA470u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(29);
    R(5) = sp + 8;
    R(4) = 589;
    BL(0x80AAA484u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(31);
    BL(0x80AAA48Cu, hle_fn_3_107BA0);
    R(4) = gm_u16(R(31) + 1724);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1700);
        R(8) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(8) = 1;
        }
        R(3) = 0x80430000u;
        R(0) = R(4) - 1;
        R(3) = gm_u32(D_8042A078);
        R(4) = R(0) & 0xFFu;
        R(5) = gm_u8(R(31) + 1732);
        R(6) = 1;
        R(7) = 0;
        R(9) = 0;
        BL(0x80AAA4D0u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
    }
    LFS(0, R(31) + AC_POS_Z);
    R(3) = 0x80B10000u;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = SC_DATA_9698;
    LFS(2, R(31) + AC_POS_X);
    R(5) = sp + 24;
    STFS(sp + 24, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80AAA504u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31) + 328;
    BL(0x80AAA50Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = gm_u32(R(31) + 1704);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AAA520u, hle_Delete__7fBase_cFv);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SC_BSS_B668;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAA540u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AAA560: (by use) 1 call to the row's own - (gm_en_enemies.c, starcoin_try_107560_aa560: daEnStarCoin_c: when the signed byte +1730 is not -1, calls fn_3_107560 and returns 1; else 0) */
static void sc_try107560(GM_CTX) {
    I2_FN(0x80AAA560u);
    R(0) = gm_u8(R(3) + 1730);
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AAA580u, hle_fn_3_107560);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80AAA5A0: (by use) calls getCtrlPlayer; 3 virtual / pointer calls */
static void sc_fA5A0(GM_CTX) {
    I2_FN(0x80AAA5A0u);
    NV_R(30, R(4));
    NV_R(31, gm_u32(R(5) + 4));
    R(3) = gm_u8(R(31) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAA5E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = (uint32_t)(int8_t)R(0);
        BL(0x80AAA5F0u, hle_getCtrlPlayer__9daPyMng_cFi);
        R(0) = gm_u32(R(3) + 4220);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + FB_VTABLE);
            NV_R(30, gm_u32(R(30) + 4));
            R(12) = gm_u32(R(12) + AC_SCALE_Y);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AAA610u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(30) + 1730, R(0));
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AAA638u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                gm_set_u8(R(30) + 1730, R(0));
            }
        }
    }
}

/* 0x80AAA660: Normal_VsPlHitCheck (vtable + 0xF8) */
static void sc_Normal_VsPlHitCheck(GM_CTX) {
    hle_fn_3_1077D0(ctx, base); return;
}

/* 0x80AAA670: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void sc_Normal_VsYoshiHitCheck(GM_CTX) {
    hle_fn_3_1077D0(ctx, base); return;
}

/* 0x80AAA680: hitCallback_Star (vtable + 0x100) */
static void sc_hitCallback_Star(GM_CTX) {
    I2_FN(0x80AAA680u);
    BL(0x80AAA690u, hle_fn_3_1077D0);
    R(3) = 1;
}

/* 0x80AAA6B0: hitCallback_Slip (vtable + 0x104) */
static void sc_hitCallback_Slip(GM_CTX) {
    I2_FN(0x80AAA6B0u);
    BL(0x80AAA6C0u, hle_fn_3_1077D0);
    R(3) = 1;
}

/* 0x80AAA6E0: hitCallback_Screw (vtable + 0x120) */
static void sc_hitCallback_Screw(GM_CTX) {
    I2_FN(0x80AAA6E0u);
    BL(0x80AAA6F0u, hle_fn_3_1077D0);
    R(3) = 1;
}

/* 0x80AAA710: hitCallback_WireNet (vtable + 0x114) */
static void sc_hitCallback_WireNet(GM_CTX) {
    R(3) = 1;
}

/* 0x80AAA720: hitCallback_Large (vtable + 0x108) */
static void sc_hitCallback_Large(GM_CTX) {
    I2_FN(0x80AAA720u);
    BL(0x80AAA730u, hle_fn_3_1077D0);
    R(3) = 1;
}

/* 0x80AAA750: hitCallback_Rolling (vtable + 0x110) */
static void sc_hitCallback_Rolling(GM_CTX) {
    I2_FN(0x80AAA750u);
    BL(0x80AAA760u, hle_fn_3_1077D0);
    R(3) = 1;
}

/* 0x80AAA780: hitCallback_Spin (vtable + 0x10C) */
static void sc_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80AAA780u);
    BL(0x80AAA790u, hle_fn_3_1077D0);
    R(3) = 1;
}

/* 0x80AAA7B0: hitCallback_HipAttk (vtable + 0x118) */
static void sc_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80AAA7B0u);
    BL(0x80AAA7C0u, hle_fn_3_1077D0);
    R(3) = 1;
}

/* 0x80AAA7E0: hitCallback_Shell (vtable + 0x12C) */
static void sc_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80AAA7E0u);
    int skip_80AAA824 = 0;
    R(3) = gm_u32(R(5) + 4);
    R(0) = gm_u8(R(3) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80AAA824 = 1;
    }
    if (!skip_80AAA824) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        NV_R(31, gm_u32(R(4) + 4));
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAA81Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        gm_set_u8(R(31) + 1730, R(0));
    }
    R(3) = 1;
}

/* 0x80AAA840: hitCallback_Fire (vtable + 0x130) */
static void sc_hitCallback_Fire(GM_CTX) {
    R(3) = 1;
}

/* 0x80AAA850: hitCallback_Ice (vtable + 0x134) */
static void sc_hitCallback_Ice(GM_CTX) {
    R(3) = 1;
}

/* 0x80AAA860: kill (vtable + 0x64) (dEn_c's slot: kill) */
static void sc_kill(GM_CTX) {
}

/* 0x80AAA870: setDeathInfo_Quake (vtable + 0x144) */
static void sc_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x80AAA870u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAA89Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SC_BSS_B628;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAA8B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1696);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = SC_BSS_B6A8;
                ctx->ctr = R(12);
                { ctx->lr = 0x80AAA8ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80AAA900: (by use) no calls */
static void sc_fA900(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 4);
    R(4) = 0x80430000u;
    LFS(0, R(5) + 4);
    R(3) = 0x80AD0000u;
    FS(1, F(1) + F(0));
    LFS(3, R(5) + 12);
    R(4) = gm_u32(D_80429E00);
    LFS(0, SC_RO_4874);
    FU(2) = FU(1) ^ 0x8000000000000000ull;
    LFS(4, R(4) + 60);
    FS(1, F(3) * F(0));
    LFS(5, R(4) + 68);
    FS(2, F(2) - F(3));
    STFS(sp + 12, 1);
    FS(0, F(1) + F(5));
    STFS(sp + 20, 2);
    FS(2, F(2) - F(4));
    STFS(sp + 28, 2);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80AAA970: (by use) calls fn_800D8B00 */
static void sc_fA970(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 1730);
    R(3) = gm_u32(D_8042A008);
    R(5) = 7;
    R(6) = 2;
    R(4) = (uint32_t)(int8_t)R(0);
    R(7) = 0;
    R(8) = 0;
    fn_800D8B00(ctx, base); return;
}

/* 0x80AAA9A0: initializeState_SearchID (daEnStarCoin_c::StateID_SearchID) */
static void sc_initializeState_SearchID(GM_CTX) {
}

/* 0x80AAA9B0: finalizeState_SearchID (daEnStarCoin_c::StateID_SearchID) */
static void sc_finalizeState_SearchID(GM_CTX) {
}

/* 0x80AAA9C0: executeState_SearchID (daEnStarCoin_c::StateID_SearchID) */
static void sc_executeState_SearchID(GM_CTX) {
    I2_FN(0x80AAA9C0u);
    NV_R(31, R(3));
    BL(0x80AAA9D8u, hle_fn_3_1070F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AAA9ECu, hle_fn_3_107150);
        R(3) = R(31);
        BL(0x80AAA9F4u, hle_fn_3_107160);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = SC_BSS_B628;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AAAA10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AAAA30: initializeState_GetWait (daEnStarCoin_c::StateID_GetWait) - (gm_en_enemies.c, starcoin_state_getwait_init_aaa30: daEnStarCoin_c StateID_GetWait initialise: empty) */
static void sc_initializeState_GetWait(GM_CTX) {
}

/* 0x80AAAA40: finalizeState_GetWait (daEnStarCoin_c::StateID_GetWait) */
static void sc_finalizeState_GetWait(GM_CTX) {
}

/* 0x80AAAA50: executeState_GetWait (daEnStarCoin_c::StateID_GetWait) - (gm_en_enemies.c, starcoin_state_getwait_exec_aaa50: daEnStarCoin_c StateID_GetWait execute: fn_3_107790, fn_3_107160 for kind 2; with +1716 set and the coin at or below the level line of dBg_c::m_bg_p (+0x90000-316, less a constant), x moves with the float +2240 of the global 0x8042A100 and y floats on the line by a sine of the s16 +1720 (advanced 1024 a frame); rot.y from the shared s16 0x80429E82) */
static void sc_executeState_GetWait(GM_CTX) {
    I2_FN(0x80AAAA50u);
    gptr sp = gm_frame_sp;
    NV_R(31, SC_RO_47A0);
    NV_R(30, R(3));
    BL(0x80AAAA7Cu, hle_fn_3_107790);
    R(0) = gm_u32(R(30) + 1680);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AAAA90u, hle_fn_3_107160);
    }
    R(0) = gm_u32(R(30) + 1716);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        LFS(1, SC_RO_4848);
        R(3) = gm_u32(D_80429DD0);
        LFS(0, R(30) + AC_POS_Y);
        R(3) = R(3) + 0x90000u;
        LFS(2, R(3) - 316);
        FS(2, F(2) - F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            LFS(0, SC_RO_4878);
            R(3) = gm_u32(D_8042A100);
            R(4) = sp + 8;
            FS(31, F(2) - F(0));
            LFS(1, R(30) + AC_POS_X);
            LFS(0, R(3) + 2240);
            R(0) = (uint32_t)gm_s16(R(30) + 1720);
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_POS_X, 0);
            gm_set_u16(sp + 8, R(0));
            { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, SC_RO_487C);
            FS(1, F(0) * F(1));
            BL(0x80AAAB00u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(0, SC_RO_4878);
            R(3) = (uint32_t)gm_s16(R(30) + 1720);
            FS(0, F(0) * F(1));
            R(0) = R(3) + 1024;
            gm_set_u16(R(30) + 1720, R(0));
            FS(0, F(31) + F(0));
            STFS(R(30) + AC_POS_Y, 0);
        }
    }
    R(3) = D_80429E80;
    R(0) = (uint32_t)gm_s16(D_80429E82);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80AAAB50: initializeState_DemoDown (daEnStarCoin_c::StateID_DemoDown) */
static void sc_initializeState_DemoDown(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    R(4) = SC_RO_47A0;
    gm_set_u16(R(3) + 1728, R(0));
    LFS(3, SC_RO_485C);
    LFS(2, SC_RO_4880);
    LFS(1, SC_RO_4884);
    LFS(0, SC_RO_4888);
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 3);
    STFS(R(3) + 276, 1);
    STFS(R(3) + 244, 3);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 3);
    gm_set_u16(R(3) + 1722, R(0));
    gm_set_u8(R(3) + 1731, R(0));
}

/* 0x80AAABA0: finalizeState_DemoDown (daEnStarCoin_c::StateID_DemoDown) */
static void sc_finalizeState_DemoDown(GM_CTX) {
}

/* 0x80AAABB0: executeState_DemoDown (daEnStarCoin_c::StateID_DemoDown) */
static void sc_executeState_DemoDown(GM_CTX) {
    I2_FN(0x80AAABB0u);
    gptr sp = gm_frame_sp;
    int skip_80AAAC64 = 0;
    int skip_80AAAC88 = 0;
    int skip_R0000 = 0;
    NV_R(31, SC_RO_47A0);
    NV_R(30, R(3));
    R(5) = gm_u16(R(3) + 1728);
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = R(4) + 7000;
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(5), 0x1u);
        if (CR_BIT(ctx, 2)) skip_R0000 = 1;
        if (!skip_R0000) {
            R(0) = gm_u8(R(3) + 1731);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) skip_80AAAC64 = 1;
            if (!skip_80AAAC64) {
                BL(0x80AAAC60u, hle_HandleYSpeed);
                skip_80AAAC88 = 1;
            }
        }
    }
    if (!skip_80AAAC64 && !skip_80AAAC88 && !skip_R0000) {
        BL(0x80AAABECu, hle_HandleYSpeed);
        R(3) = R(30);
        BL(0x80AAABF4u, hle_doSpriteMovement);
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, SC_RO_485C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        LFS(0, SC_RO_488C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(30);
        BL(0x80AAAC18u, hle_Delete__7fBase_cFv);
        return;
    }
    if (!skip_80AAAC64 && !skip_80AAAC88) {
        R(4) = gm_u16(R(3) + 1722);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) - 1;
            gm_set_u16(R(3) + 1722, R(0));
        }
        R(0) = gm_u16(R(3) + 1722);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(30);
        BL(0x80AAAC4Cu, hle_Delete__7fBase_cFv);
        return;
    }
    if (!skip_80AAAC88) {
        LFS(2, R(3) + AC_SPEED_Y);
        { uint32_t ea_ = SC_RO_4890; FU(1) = ld64(base, ea_); }
        LFS(0, R(3) + 248);
        F(1) = F(1) + F(2);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(1) = FU(0);
        }
        STFS(R(3) + AC_SPEED_Y, 1);
    }
    R(3) = R(30);
    BL(0x80AAAC90u, hle_doSpriteMovement);
    LFS(0, R(30) + 800);
    R(3) = R(30);
    STFS(sp + 8, 0);
    R(4) = R(30) + 172;
    LFS(2, SC_RO_4898);
    R(5) = sp + 8;
    LFS(0, R(30) + 804);
    STFS(sp + 12, 0);
    LFS(0, SC_RO_489C);
    LFS(1, R(30) + 792);
    FS(1, F(2) * F(1));
    STFS(sp + 20, 0);
    STFS(sp + 16, 1);
    BL(0x80AAACC8u, hle_fn_3_107B30);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u16(R(30) + 1726, R(0));
        R(3) = R(30);
        BL(0x80AAACE0u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80AAAD00: initializeState_WaitDown (daEnStarCoin_c::StateID_WaitDown) */
static void sc_initializeState_WaitDown(GM_CTX) {
    I2_FN(0x80AAAD00u);
    R(6) = 0;
    R(7) = 0;
    NV_R(31, SC_RO_47A0);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = SC_RO_47B8;
    R(3) = R(3) + 492;
    BL(0x80AAAD38u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(4, SC_RO_485C);
    LFS(3, SC_RO_48A0);
    LFS(2, SC_RO_4884);
    LFS(1, SC_RO_4878);
    LFS(0, SC_RO_48A4);
    STFS(R(30) + AC_SPEED_X, 4);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 4);
    STFS(R(30) + 276, 2);
    STFS(R(30) + 244, 1);
    STFS(R(30) + 248, 0);
    STFS(R(30) + 252, 4);
}

/* 0x80AAAD80: finalizeState_WaitDown (daEnStarCoin_c::StateID_WaitDown) */
static void sc_finalizeState_WaitDown(GM_CTX) {
}

/* 0x80AAAD90: executeState_WaitDown (daEnStarCoin_c::StateID_WaitDown) */
static void sc_executeState_WaitDown(GM_CTX) {
    I2_FN(0x80AAAD90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80AAADA8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AAADB0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80AAADB8u, hle_fn_80096F60);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1684);
        R(4) = 0x80AD0000u;
        LFS(0, SC_RO_485C);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        STFS(R(31) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 0)) {
            R(4) = 0x80AD0000u;
            { uint32_t ea_ = SC_RO_48A8; R(7) = gm_u32(ea_); R(4) = ea_; }
            R(8) = R(3) + 1;
            gm_set_u32(sp + 8, R(7));
            R(6) = gm_u32(R(4) + 4);
            R(3) = sp + 8;
            R(5) = gm_u32(R(4) + 8);
            R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
            R(4) = gm_u32(R(4) + 12);
            gm_set_u32(sp + 12, R(6));
            gm_set_u32(sp + 16, R(5));
            gm_set_u32(sp + 20, R(4));
            LFS(0, R(3) + R(0));
            gm_set_u32(R(31) + 1684, R(8));
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31);
    BL(0x80AAAE1Cu, hle_fn_3_107790);
    R(3) = D_80429E80;
    R(0) = (uint32_t)gm_s16(D_80429E82);
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
}

/* 0x80AAAE40: vf218 (vtable + 0x218) (dEn_c's slot: _vf218) */
static void sc_vf218(GM_CTX) {
    R(3) = 1;
}

/* 0x80AAAE50: isQuakeDamage (vtable + 0x150) - (gm_en_enemies.c, starcoin_ret1_aae50: daEnStarCoin_c slot +336: returns 1) */
static void sc_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x80AAAE60: dtor (vtable + 0x48) - (gm_en_enemies.c, starcoin_dtor_aae60: daEnStarCoin_c destructor: the model +1588 and heap allocator +1556, the two state managers of the object at +1428 and the 7 entries of 8 bytes at +1320 (destructor 0x809A2F20), then dEn_c's destructor; freed when r4 > 0; returns this) */
static void sc_dtor(GM_CTX) {
    I2_FN(0x80AAAE60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1588;
        BL(0x80AAAE98u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1556;
        R(4) = -1;
        BL(0x80AAAEA4u, __dt__16dHeapAllocator_cFv_80069060);
        { uint32_t a_ = R(28); R(31) = a_ + 0x528u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(30) = a_ + 0x6Cu; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(30); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80AAAED4u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                    { uint32_t a_ = R(30); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80AAAEF0u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
            }
            R(4) = 0x809A0000u;
            R(3) = R(31);
            R(4) = D_809A2F20;
            R(5) = 8;
            R(6) = 7;
            BL(0x80AAAF08u, __destroy_arr_802DCA98);
        }
        R(3) = R(28);
        R(4) = 0;
        BL(0x80AAAF14u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            BL(0x80AAAF24u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(28);
}

/* 0x80AAAF50: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, starcoin_static_init_aaf50: static initialiser of daEnStarCoin_c: its state objects SearchID 0x80B1B5E8, GetWait 0x80B1B628, DemoDown 0x80B1B668, WaitDown 0x80B1B6A8 (vtable 0x80B09A50, functions from 0x80B09930), each named (0x80B099C0..) and registered for destruction with 0x80AAB290) */
static void sc_staticInit(GM_CTX) {
    I2_FN(0x80AAAF50u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, SC_PROFILE);
    R(3) = SC_PTMF;
    NV_R(27, gm_u32(SC_PTMF));
    R(6) = SC_PTMF + 12;
    R(5) = SC_PTMF + 24;
    R(12) = gm_u32(SC_PTMF + 4);
    NV_R(28, SC_BSS_B5D8);
    R(11) = gm_u32(SC_PTMF + 8);
    R(4) = SC_STR_SEARCHID;
    R(10) = gm_u32(SC_PTMF + 12);
    R(3) = SC_BSS_B5E8;
    R(9) = gm_u32(SC_PTMF + 16);
    R(8) = gm_u32(SC_PTMF + 20);
    R(7) = gm_u32(SC_PTMF + 24);
    R(6) = gm_u32(SC_PTMF + 28);
    R(0) = gm_u32(SC_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AAAFD4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = SC_BSS_B5E8;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, SC_DATA_9A50);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80AB0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80AAB290;
    R(10) = gm_u32(sp + 128);
    R(5) = SC_BSS_B5D8;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SC_BSS_B5E8, R(30));
    gm_set_u32(SC_BSS_B5F4, R(27));
    gm_set_u32(SC_BSS_B5F8, R(12));
    gm_set_u32(SC_BSS_B5FC, R(11));
    gm_set_u32(SC_BSS_B600, R(10));
    gm_set_u32(SC_BSS_B604, R(9));
    gm_set_u32(SC_BSS_B608, R(8));
    gm_set_u32(SC_BSS_B60C, R(7));
    gm_set_u32(SC_BSS_B610, R(6));
    gm_set_u32(SC_BSS_B614, R(0));
    BL(0x80AAB03Cu, __register_global_object_809A2E40);
    R(3) = SC_PTMF + 36;
    R(6) = SC_PTMF + 48;
    R(5) = SC_PTMF + 60;
    NV_R(27, gm_u32(SC_PTMF + 36));
    R(12) = gm_u32(SC_PTMF + 40);
    R(4) = SC_STR_GETWAIT;
    R(11) = gm_u32(SC_PTMF + 44);
    R(3) = SC_BSS_B628;
    R(10) = gm_u32(SC_PTMF + 48);
    R(9) = gm_u32(SC_PTMF + 52);
    R(8) = gm_u32(SC_PTMF + 56);
    R(7) = gm_u32(SC_PTMF + 60);
    R(6) = gm_u32(SC_PTMF + 64);
    R(0) = gm_u32(SC_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AAB09Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SC_BSS_B628;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AAB290;
    R(11) = gm_u32(sp + 112);
    R(5) = SC_BSS_B618;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SC_BSS_B628, R(30));
    gm_set_u32(SC_BSS_B634, R(27));
    gm_set_u32(SC_BSS_B638, R(12));
    gm_set_u32(SC_BSS_B63C, R(11));
    gm_set_u32(SC_BSS_B640, R(10));
    gm_set_u32(SC_BSS_B644, R(9));
    gm_set_u32(SC_BSS_B648, R(8));
    gm_set_u32(SC_BSS_B64C, R(7));
    gm_set_u32(SC_BSS_B650, R(6));
    gm_set_u32(SC_BSS_B654, R(0));
    BL(0x80AAB0F8u, __register_global_object_809A2E40);
    R(3) = SC_PTMF + 72;
    R(6) = SC_PTMF + 84;
    R(5) = SC_PTMF + 96;
    NV_R(27, gm_u32(SC_PTMF + 72));
    R(12) = gm_u32(SC_PTMF + 76);
    R(4) = SC_STR_DEMODOWN;
    R(11) = gm_u32(SC_PTMF + 80);
    R(3) = SC_BSS_B668;
    R(10) = gm_u32(SC_PTMF + 84);
    R(9) = gm_u32(SC_PTMF + 88);
    R(8) = gm_u32(SC_PTMF + 92);
    R(7) = gm_u32(SC_PTMF + 96);
    R(6) = gm_u32(SC_PTMF + 100);
    R(0) = gm_u32(SC_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AAB158u, hle___ct__12dStateBase_cFPCc);
    R(3) = SC_BSS_B668;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80AAB290;
    R(11) = gm_u32(sp + 76);
    R(5) = SC_BSS_B658;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SC_BSS_B668, R(30));
    gm_set_u32(SC_BSS_B674, R(27));
    gm_set_u32(SC_BSS_B678, R(12));
    gm_set_u32(SC_BSS_B67C, R(11));
    gm_set_u32(SC_BSS_B680, R(10));
    gm_set_u32(SC_BSS_B684, R(9));
    gm_set_u32(SC_BSS_B688, R(8));
    gm_set_u32(SC_BSS_B68C, R(7));
    gm_set_u32(SC_BSS_B690, R(6));
    gm_set_u32(SC_BSS_B694, R(0));
    BL(0x80AAB1B4u, __register_global_object_809A2E40);
    R(3) = SC_PTMF + 108;
    R(6) = SC_PTMF + 120;
    R(5) = SC_PTMF + 132;
    NV_R(27, gm_u32(SC_PTMF + 108));
    R(12) = gm_u32(SC_PTMF + 112);
    R(4) = SC_STR_WAITDOWN;
    R(11) = gm_u32(SC_PTMF + 116);
    R(3) = SC_BSS_B6A8;
    R(10) = gm_u32(SC_PTMF + 120);
    R(9) = gm_u32(SC_PTMF + 124);
    R(8) = gm_u32(SC_PTMF + 128);
    R(7) = gm_u32(SC_PTMF + 132);
    R(6) = gm_u32(SC_PTMF + 136);
    R(0) = gm_u32(SC_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AAB214u, hle___ct__12dStateBase_cFPCc);
    R(3) = SC_BSS_B6A8;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AAB290;
    R(10) = gm_u32(sp + 20);
    R(5) = SC_BSS_B698;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SC_BSS_B6A8, R(30));
    gm_set_u32(SC_BSS_B6B4, R(29));
    gm_set_u32(SC_BSS_B6B8, R(12));
    gm_set_u32(SC_BSS_B6BC, R(11));
    gm_set_u32(SC_BSS_B6C0, R(10));
    gm_set_u32(SC_BSS_B6C4, R(9));
    gm_set_u32(SC_BSS_B6C8, R(8));
    gm_set_u32(SC_BSS_B6CC, R(7));
    gm_set_u32(SC_BSS_B6D0, R(6));
    gm_set_u32(SC_BSS_B6D4, R(0));
    BL(0x80AAB270u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en16_test_hook(GM_CTX);   /* (below: RT_TEST_EN16, RT_GM_SELFTEST=en16) */
GM_HLE_INT (fn_3_F8910, A(0), STZ_SIZE) { stz_build(GM_PASS); }
GM_HLE_VOID(fn_3_F8A00, A(0), STZ_SIZE) { stz_vf300(GM_PASS); }
GM_HLE_VOID(fn_3_F8BE0, A(0), STZ_SIZE) { stz_fB9B0(GM_PASS); }
GM_HLE_VOID(fn_3_F8D70, A(0), STZ_SIZE) { stz_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_F8E60, A(0), STZ_SIZE) { stz_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_F8F40, A(0), STZ_SIZE) { stz_vf2E4(GM_PASS); }
GM_HLE_INT (fn_3_F9060, A(0), STZ_SIZE) { stz_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_3_F9080, A(0), STZ_SIZE) { stz_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_F91A0, A(0), STZ_SIZE) { stz_initializeState_Sakasa_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_F92C0, A(0), STZ_SIZE) { stz_finalizeState_Sakasa_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_F92D0, A(0), STZ_SIZE) { stz_executeState_Sakasa_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_F94A0, A(0), STZ_SIZE) { stz_initializeState_Sakasa_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_F94D0, A(0), STZ_SIZE) { stz_finalizeState_Sakasa_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_F94E0, A(0), STZ_SIZE) { stz_executeState_Sakasa_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_F9590, A(0), STZ_SIZE) { stz_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_F95A0, A(0), STZ_SIZE) { stz_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_F95B0, A(0), STZ_SIZE) { stz_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_F9660, A(0), STZ_SIZE) { stz_vf308(GM_PASS); }
GM_HLE_VOID(fn_3_F9670, A(0), STZ_SIZE) { stz_vf304(GM_PASS); }
GM_HLE_VOID(fn_3_F9680, A(0), STZ_SIZE) { stz_vf2FC(GM_PASS); }
GM_HLE_VOID(fn_3_F96B0, A(0), STZ_SIZE) { stz_vf2DC(GM_PASS); }
GM_HLE_VOID(fn_3_F96C0, A(0), STZ_SIZE) { stz_vf5C(GM_PASS); }
GM_HLE_INT (fn_3_F96D0, A(0), STZ_SIZE) { stz_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_F96E0, A(0), STZ_SIZE) { stz_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_F97B0, STZ_SID_BASE, STZ_SID_LEN) { stz_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_F9B10, A(0), STZ_SIZE) { stz_superID_Slide(GM_PASS); }
GM_HLE_INT (fn_3_F9E00, A(0), SB_SIZE) { sb_build(GM_PASS); }
GM_HLE_INT (fn_3_F9EE0, A(0), SB_SIZE) { sb_create(GM_PASS); }
GM_HLE_INT (fn_3_FA0A0, A(0), SB_SIZE) { en16_test_hook(GM_PASS); sb_execute(GM_PASS); }
GM_HLE_INT (fn_3_FA1C0, A(0), SB_SIZE) { sb_draw(GM_PASS); }
GM_HLE_VOID(fn_3_FA1D0, A(0), SB_SIZE) { sb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_FA1E0, A(0), SB_SIZE) { sb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_FA1F0, A(0), SB_SIZE) { sb_fCFC0(GM_PASS); }
GM_HLE_VOID(fn_3_FA300, A(0), SB_SIZE) { sb_fD0D0(GM_PASS); }
GM_HLE_VOID(fn_3_FA390, A(0), SB_SIZE) { sb_fD160(GM_PASS); }
GM_HLE_VOID(fn_3_FA3D0, A(0), SB_SIZE) { sb_fD1A0(GM_PASS); }
GM_HLE_VOID(fn_3_FA480, A(0), SB_SIZE) { sb_fD250(GM_PASS); }
GM_HLE_VOID(fn_3_FA4A0, A(0), SB_SIZE) { sb_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_FA530, A(0), SB_SIZE) { sb_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_FA590, A(0), SB_SIZE) { sb_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_FA630, A(0), SB_SIZE) { sb_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_FA7B0, A(0), SB_SIZE) { sb_hitCallback_YoshiFire(GM_PASS); }
GM_HLE_INT (fn_3_FA8D0, A(0), SB_SIZE) { sb_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_FAA60, A(0), SB_SIZE) { sb_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_FAA70, A(0), SB_SIZE) { sb_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_FAB90, A(0), SB_SIZE) { sb_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_FAC90, A(0), SB_SIZE) { sb_fDA60(GM_PASS); }
GM_HLE_VOID(fn_3_FACE0, A(0), SB_SIZE) { sb_fDAB0(GM_PASS); }
GM_HLE_VOID(fn_3_FAD40, A(0), SB_SIZE) { sb_fDB10(GM_PASS); }
GM_HLE_VOID(fn_3_FAE30, A(0), SB_SIZE) { sb_vf88(GM_PASS); }
GM_HLE_VOID(fn_3_FAEF0, A(0), SB_SIZE) { sb_eatIn(GM_PASS); }
GM_HLE_VOID(fn_3_FAF10, A(0), SB_SIZE) { sb_fDCE0(GM_PASS); }
GM_HLE_VOID(fn_3_FB0D0, A(0), SB_SIZE) { sb_fDEA0(GM_PASS); }
GM_HLE_VOID(fn_3_FB2E0, A(0), SB_SIZE) { sb_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_FB470, A(0), SB_SIZE) { sb_fE240(GM_PASS); }
GM_HLE_VOID(fn_3_FB580, A(0), SB_SIZE) { sb_fE350(GM_PASS); }
GM_HLE_VOID(fn_3_FB700, A(0), SB_SIZE) { sb_fE4D0(GM_PASS); }
GM_HLE_VOID(fn_3_FB7B0, A(0), SB_SIZE) { sb_fE580(GM_PASS); }
GM_HLE_VOID(fn_3_FB800, A(0), SB_SIZE) { sb_fE5D0(GM_PASS); }
GM_HLE_VOID(fn_3_FB850, A(0), SB_SIZE) { sb_fE620(GM_PASS); }
GM_HLE_VOID(fn_3_FB8B0, A(0), SB_SIZE) { sb_fE680(GM_PASS); }
GM_HLE_VOID(fn_3_FB910, A(0), SB_SIZE) { sb_removeMyActivePhysics(GM_PASS); }
GM_HLE_VOID(fn_3_FB980, A(0), SB_SIZE) { sb_addMyActivePhysics(GM_PASS); }
GM_HLE_VOID(fn_3_FB9F0, A(0), SB_SIZE) { sb_fE7C0(GM_PASS); }
GM_HLE_VOID(fn_3_FBAF0, A(0), SB_SIZE) { sb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_FBC00, A(0), SB_SIZE) { sb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_FBC10, A(0), SB_SIZE) { sb_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_FBD90, A(0), SB_SIZE) { sb_initializeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_FBDB0, A(0), SB_SIZE) { sb_finalizeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_FBDC0, A(0), SB_SIZE) { sb_executeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_FBEC0, A(0), SB_SIZE) { sb_initializeState_Vacume(GM_PASS); }
GM_HLE_VOID(fn_3_FBEE0, A(0), SB_SIZE) { sb_finalizeState_Vacume(GM_PASS); }
GM_HLE_VOID(fn_3_FBEF0, A(0), SB_SIZE) { sb_executeState_Vacume(GM_PASS); }
GM_HLE_VOID(fn_3_FBF00, A(0), SB_SIZE) { sb_initializeState_CriticalDie(GM_PASS); }
GM_HLE_VOID(fn_3_FC010, A(0), SB_SIZE) { sb_finalizeState_CriticalDie(GM_PASS); }
GM_HLE_VOID(fn_3_FC020, A(0), SB_SIZE) { sb_executeState_CriticalDie(GM_PASS); }
GM_HLE_VOID(fn_3_FC060, A(0), SB_SIZE) { sb_initializeState_FreezeDie(GM_PASS); }
GM_HLE_VOID(fn_3_FC090, A(0), SB_SIZE) { sb_finalizeState_FreezeDie(GM_PASS); }
GM_HLE_VOID(fn_3_FC0A0, A(0), SB_SIZE) { sb_executeState_FreezeDie(GM_PASS); }
GM_HLE_VOID(fn_3_FC130, A(0), SB_SIZE) { sb_vf25C(GM_PASS); }
GM_HLE_INT (fn_3_FC140, A(0), SB_SIZE) { sb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_FC150, A(0), SB_SIZE) { sb_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_FC180, A(0), SB_SIZE) { sb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_FC250, SB_SID_BASE, SB_SID_LEN) { sb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_FC8A0, A(0), SBE_SIZE) { sbe_build(GM_PASS); }
GM_HLE_INT (fn_3_FC940, A(0), SBE_SIZE) { sbe_create(GM_PASS); }
GM_HLE_VOID(fn_3_FCA60, A(0), SBE_SIZE) { sbe_fF830(GM_PASS); }
GM_HLE_INT (fn_3_FCB60, A(0), SBE_SIZE) { sbe_execute(GM_PASS); }
GM_HLE_INT (fn_3_FCC00, A(0), SBE_SIZE) { sbe_draw(GM_PASS); }
GM_HLE_VOID(fn_3_FCC40, A(0), SBE_SIZE) { sbe_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_FCC50, A(0), SBE_SIZE) { sbe_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_FCC60, A(0), SBE_SIZE) { sbe_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_FCCE0, A(0), SBE_SIZE) { sbe_fFAB0(GM_PASS); }
GM_HLE_VOID(fn_3_FCDE0, A(0), SBE_SIZE) { sbe_fFBB0(GM_PASS); }
GM_HLE_VOID(fn_3_FCEB0, A(0), SBE_SIZE) { sbe_fFC80(GM_PASS); }
GM_HLE_VOID(fn_3_FCF70, A(0), SBE_SIZE) { sbe_fFD40(GM_PASS); }
GM_HLE_VOID(fn_3_FD080, A(0), SBE_SIZE) { sbe_fFE50(GM_PASS); }
GM_HLE_VOID(fn_3_FD120, A(0), SBE_SIZE) { sbe_fFEF0(GM_PASS); }
GM_HLE_VOID(fn_3_FD190, A(0), SBE_SIZE) { sbe_fFF60(GM_PASS); }
GM_HLE_VOID(fn_3_FD260, A(0), SBE_SIZE) { sbe_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_FD3C0, A(0), SBE_SIZE) { sbe_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_FD400, A(0), SBE_SIZE) { sbe_eatIn(GM_PASS); }
GM_HLE_VOID(fn_3_FD410, A(0), SBE_SIZE) { sbe_f01E0(GM_PASS); }
GM_HLE_VOID(fn_3_FD460, A(0), SBE_SIZE) { sbe_f0230(GM_PASS); }
GM_HLE_VOID(fn_3_FD4A0, A(0), SBE_SIZE) { sbe_f0270(GM_PASS); }
GM_HLE_VOID(fn_3_FD500, A(0), SBE_SIZE) { sbe_vf94(GM_PASS); }
GM_HLE_VOID(fn_3_FD580, A(0), SBE_SIZE) { sbe_f0350(GM_PASS); }
GM_HLE_VOID(fn_3_FD630, A(0), SBE_SIZE) { sbe_f0400(GM_PASS); }
GM_HLE_VOID(fn_3_FD770, A(0), SBE_SIZE) { sbe_f0540(GM_PASS); }
GM_HLE_VOID(fn_3_FD790, A(0), SBE_SIZE) { sbe_f0560(GM_PASS); }
GM_HLE_VOID(fn_3_FD7F0, A(0), SBE_SIZE) { sbe_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_FD810, A(0), SBE_SIZE) { sbe_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_FD820, A(0), SBE_SIZE) { sbe_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_FD9B0, A(0), SBE_SIZE) { sbe_initializeState_DamageJump(GM_PASS); }
GM_HLE_VOID(fn_3_FD9C0, A(0), SBE_SIZE) { sbe_finalizeState_DamageJump(GM_PASS); }
GM_HLE_VOID(fn_3_FD9D0, A(0), SBE_SIZE) { sbe_executeState_DamageJump(GM_PASS); }
GM_HLE_VOID(fn_3_FDBB0, A(0), SBE_SIZE) { sbe_initializeState_Vacume(GM_PASS); }
GM_HLE_VOID(fn_3_FDBF0, A(0), SBE_SIZE) { sbe_finalizeState_Vacume(GM_PASS); }
GM_HLE_VOID(fn_3_FDC00, A(0), SBE_SIZE) { sbe_executeState_Vacume(GM_PASS); }
GM_HLE_VOID(fn_3_FDC40, A(0), SBE_SIZE) { sbe_initializeState_DamageJump_Fin(GM_PASS); }
GM_HLE_VOID(fn_3_FDC50, A(0), SBE_SIZE) { sbe_finalizeState_DamageJump_Fin(GM_PASS); }
GM_HLE_VOID(fn_3_FDC60, A(0), SBE_SIZE) { sbe_executeState_DamageJump_Fin(GM_PASS); }
GM_HLE_VOID(fn_3_FDD90, A(0), SBE_SIZE) { sbe_initializeState_DamageFall(GM_PASS); }
GM_HLE_VOID(fn_3_FDE10, A(0), SBE_SIZE) { sbe_finalizeState_DamageFall(GM_PASS); }
GM_HLE_VOID(fn_3_FDE20, A(0), SBE_SIZE) { sbe_executeState_DamageFall(GM_PASS); }
GM_HLE_VOID(fn_3_FDE30, A(0), SBE_SIZE) { sbe_initializeState_CriticalFall(GM_PASS); }
GM_HLE_VOID(fn_3_FDEB0, A(0), SBE_SIZE) { sbe_finalizeState_CriticalFall(GM_PASS); }
GM_HLE_VOID(fn_3_FDEC0, A(0), SBE_SIZE) { sbe_executeState_CriticalFall(GM_PASS); }
GM_HLE_VOID(fn_3_FDFC0, A(0), SBE_SIZE) { sbe_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_FDFD0, A(0), SBE_SIZE) { sbe_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_FDFE0, A(0), SBE_SIZE) { sbe_executeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_FE0E0, A(0), SBE_SIZE) { sbe_initializeState_FreezeFall(GM_PASS); }
GM_HLE_VOID(fn_3_FE1C0, A(0), SBE_SIZE) { sbe_finalizeState_FreezeFall(GM_PASS); }
GM_HLE_VOID(fn_3_FE1D0, A(0), SBE_SIZE) { sbe_executeState_FreezeFall(GM_PASS); }
GM_HLE_INT (fn_3_FE250, A(0), SBE_SIZE) { sbe_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_FE2D0, SBE_SID_BASE, SBE_SID_LEN) { sbe_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_FEBF0, A(0), SBE_SIZE) { sbe_superID_Ice(GM_PASS); }
GM_HLE_INT (fn_3_FEEE0, A(0), SBP_SIZE) { sbp_build(GM_PASS); }
GM_HLE_INT (fn_3_FEF50, A(0), SBP_SIZE) { sbp_create(GM_PASS); }
GM_HLE_VOID(fn_3_FEFE0, A(0), SBP_SIZE) { sbp_f1DB0(GM_PASS); }
GM_HLE_INT (fn_3_FF0A0, A(0), SBP_SIZE) { sbp_execute(GM_PASS); }
GM_HLE_INT (fn_3_FF0D0, A(0), SBP_SIZE) { sbp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_FF1D0, A(0), SBP_SIZE) { sbp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_FF1E0, A(0), SBP_SIZE) { sbp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_FF230, A(0), SBP_SIZE) { sbp_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_FF240, A(0), SBP_SIZE) { sbp_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_FF250, A(0), SBP_SIZE) { sbp_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_FF260, A(0), SBP_SIZE) { sbp_eatIn(GM_PASS); }
GM_HLE_INT (fn_3_FF270, A(0), SBP_SIZE) { sbp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_FF2F0, SBP_SID_BASE, SBP_SID_LEN) { sbp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_FF580, A(0), SP_SIZE) { sp_build(GM_PASS); }
GM_HLE_INT (fn_3_FF5D0, A(0), SP_SIZE) { sp_create(GM_PASS); }
GM_HLE_INT (fn_3_FF600, A(0), SP_SIZE) { sp_execute(GM_PASS); }
GM_HLE_INT (fn_3_FF610, A(0), SP_SIZE) { sp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_FF620, A(0), SP_SIZE) { sp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_FF630, A(0), SP_SIZE) { sp_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_FF640, A(0), SP_SIZE) { sp_dtor(GM_PASS); }
GM_HLE_INT (fn_3_FF6A0, A(0), SP2_SIZE) { sp2_build(GM_PASS); }
GM_HLE_VOID(fn_3_FF960, A(0), SP2_SIZE) { sp2_f2730(GM_PASS); }
GM_HLE_VOID(fn_3_FF9B0, A(0), SP2_SIZE) { sp2_f2780(GM_PASS); }
GM_HLE_VOID(fn_3_FFA00, A(0), SP2_SIZE) { sp2_f27D0(GM_PASS); }
GM_HLE_VOID(fn_3_FFB00, A(0), SP2_SIZE) { sp2_f28D0(GM_PASS); }
GM_HLE_VOID(fn_3_FFBA0, A(0), SP2_SIZE) { sp2_f2970(GM_PASS); }
GM_HLE_VOID(fn_3_FFEC0, A(0), SP2_SIZE) { sp2_f2C90(GM_PASS); }
GM_HLE_VOID(fn_3_FFF60, A(0), SP2_SIZE) { sp2_f2D30(GM_PASS); }
GM_HLE_VOID(fn_3_FFF80, A(0), SP2_SIZE) { sp2_f2D50(GM_PASS); }
GM_HLE_VOID(fn_3_FFFA0, A(0), SP2_SIZE) { sp2_f2D70(GM_PASS); }
GM_HLE_VOID(fn_3_FFFD0, A(0), SP2_SIZE) { sp2_f2DA0(GM_PASS); }
GM_HLE_VOID(fn_3_100050, A(0), SP2_SIZE) { sp2_f2E20(GM_PASS); }
GM_HLE_VOID(fn_3_100090, A(0), SP2_SIZE) { sp2_f2E60(GM_PASS); }
GM_HLE_VOID(fn_3_1000E0, A(0), SP2_SIZE) { sp2_f2EB0(GM_PASS); }
GM_HLE_VOID(fn_3_100190, A(0), SP2_SIZE) { sp2_f2F60(GM_PASS); }
GM_HLE_VOID(fn_3_1001E0, A(0), SP2_SIZE) { sp2_f2FB0(GM_PASS); }
GM_HLE_VOID(fn_3_1002D0, A(0), SP2_SIZE) { sp2_f30A0(GM_PASS); }
GM_HLE_VOID(fn_3_100370, A(0), SP2_SIZE) { sp2_f3140(GM_PASS); }
GM_HLE_VOID(fn_3_1004F0, A(0), SP2_SIZE) { sp2_f32C0(GM_PASS); }
GM_HLE_VOID(fn_3_100600, A(0), SP2_SIZE) { sp2_f33D0(GM_PASS); }
GM_HLE_VOID(fn_3_100640, A(0), SP2_SIZE) { sp2_f3410(GM_PASS); }
GM_HLE_VOID(fn_3_100790, A(0), SP2_SIZE) { sp2_f3560(GM_PASS); }
GM_HLE_VOID(fn_3_1008F0, A(0), SP2_SIZE) { sp2_f36C0(GM_PASS); }
GM_HLE_VOID(fn_3_100960, A(0), SP2_SIZE) { sp2_f3730(GM_PASS); }
GM_HLE_VOID(fn_3_100A20, A(0), SP2_SIZE) { sp2_f37F0(GM_PASS); }
GM_HLE_VOID(fn_3_100AA0, A(0), SP2_SIZE) { sp2_f3870(GM_PASS); }
GM_HLE_VOID(fn_3_100AF0, A(0), SP2_SIZE) { sp2_f38C0(GM_PASS); }
GM_HLE_VOID(fn_3_100B80, A(0), SP2_SIZE) { sp2_f3950(GM_PASS); }
GM_HLE_VOID(fn_3_100C80, A(0), SP2_SIZE) { sp2_f3A50(GM_PASS); }
GM_HLE_VOID(fn_3_100CE0, A(0), SP2_SIZE) { sp2_f3AB0(GM_PASS); }
GM_HLE_VOID(fn_3_100D70, A(0), SP2_SIZE) { sp2_f3B40(GM_PASS); }
GM_HLE_VOID(fn_3_100DB0, A(0), SP2_SIZE) { sp2_f3B80(GM_PASS); }
GM_HLE_VOID(fn_3_100E00, A(0), SP2_SIZE) { sp2_f3BD0(GM_PASS); }
GM_HLE_VOID(fn_3_100E30, A(0), SP2_SIZE) { sp2_f3C00(GM_PASS); }
GM_HLE_VOID(fn_3_100ED0, A(0), SP2_SIZE) { sp2_f3CA0(GM_PASS); }
GM_HLE_VOID(fn_3_100FC0, A(0), SP2_SIZE) { sp2_f3D90(GM_PASS); }
GM_HLE_VOID(fn_3_101000, A(0), SP2_SIZE) { sp2_f3DD0(GM_PASS); }
GM_HLE_VOID(fn_3_1011A0, A(0), SP2_SIZE) { sp2_f3F70(GM_PASS); }
GM_HLE_VOID(fn_3_1011F0, A(0), SP2_SIZE) { sp2_f3FC0(GM_PASS); }
GM_HLE_INT (fn_3_101260, A(0), SP2_SIZE) { sp2_create(GM_PASS); }
GM_HLE_INT (fn_3_101510, A(0), SP2_SIZE) { sp2_execute(GM_PASS); }
GM_HLE_INT (fn_3_1015C0, A(0), SP2_SIZE) { sp2_draw(GM_PASS); }
GM_HLE_INT (fn_3_101650, A(0), SP2_SIZE) { sp2_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1016B0, A(0), SP2_SIZE) { sp2_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_101930, A(0), SP2_SIZE) { sp2_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_101A80, A(0), SP2_SIZE) { sp2_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_3_101BA0, A(0), SP2_SIZE) { sp2_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_101CA0, A(0), SP2_SIZE) { sp2_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_101CB0, A(0), SP2_SIZE) { sp2_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_101CC0, A(0), SP2_SIZE) { sp2_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_101D80, A(0), SP2_SIZE) { sp2_initializeState_Pipe(GM_PASS); }
GM_HLE_VOID(fn_3_101E20, A(0), SP2_SIZE) { sp2_finalizeState_Pipe(GM_PASS); }
GM_HLE_VOID(fn_3_101E30, A(0), SP2_SIZE) { sp2_executeState_Pipe(GM_PASS); }
GM_HLE_VOID(fn_3_101E90, A(0), SP2_SIZE) { sp2_initializeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_101F30, A(0), SP2_SIZE) { sp2_finalizeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_101F50, A(0), SP2_SIZE) { sp2_executeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_1022B0, A(0), SP2_SIZE) { sp2_initializeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_102330, A(0), SP2_SIZE) { sp2_finalizeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_102340, A(0), SP2_SIZE) { sp2_executeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_1024D0, A(0), SP2_SIZE) { sp2_initializeState_Slow(GM_PASS); }
GM_HLE_VOID(fn_3_102520, A(0), SP2_SIZE) { sp2_finalizeState_Slow(GM_PASS); }
GM_HLE_VOID(fn_3_102530, A(0), SP2_SIZE) { sp2_executeState_Slow(GM_PASS); }
GM_HLE_VOID(fn_3_102540, A(0), SP2_SIZE) { sp2_initializeState_IceSlow(GM_PASS); }
GM_HLE_VOID(fn_3_1025C0, A(0), SP2_SIZE) { sp2_finalizeState_IceSlow(GM_PASS); }
GM_HLE_VOID(fn_3_1025D0, A(0), SP2_SIZE) { sp2_executeState_IceSlow(GM_PASS); }
GM_HLE_VOID(fn_3_1026E0, A(0), SP2_SIZE) { sp2_initializeState_IceFast(GM_PASS); }
GM_HLE_VOID(fn_3_102760, A(0), SP2_SIZE) { sp2_finalizeState_IceFast(GM_PASS); }
GM_HLE_VOID(fn_3_102770, A(0), SP2_SIZE) { sp2_executeState_IceFast(GM_PASS); }
GM_HLE_VOID(fn_3_1028F0, A(0), SP2_SIZE) { sp2_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_102960, A(0), SP2_SIZE) { sp2_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_102970, A(0), SP2_SIZE) { sp2_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_1029C0, A(0), SP2_SIZE) { sp2_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_102A30, A(0), SP2_SIZE) { sp2_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_102A40, A(0), SP2_SIZE) { sp2_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_102A90, A(0), SP2_SIZE) { sp2_c1_vf8(GM_PASS); }
GM_HLE_INT (fn_3_102AB0, A(0), SP2_SIZE) { sp2_c1_vfC(GM_PASS); }
GM_HLE_INT (fn_3_102AC0, A(0), SP2_SIZE) { sp2_c2_vf8(GM_PASS); }
GM_HLE_INT (fn_3_102AF0, A(0), SP2_SIZE) { sp2_c2_vfC(GM_PASS); }
GM_HLE_INT (fn_3_102B10, A(0), SP2_SIZE) { sp2_c3_vf8(GM_PASS); }
GM_HLE_INT (fn_3_102B40, A(0), SP2_SIZE) { sp2_c3_vfC(GM_PASS); }
GM_HLE_INT (fn_3_102B60, A(0), SP2_SIZE) { sp2_c4_vf8(GM_PASS); }
GM_HLE_INT (fn_3_102B90, A(0), SP2_SIZE) { sp2_c4_vfC(GM_PASS); }
GM_HLE_VOID(fn_3_102BB0, A(0), SP2_SIZE) { sp2_f5980(GM_PASS); }
GM_HLE_VOID(fn_3_102BE0, A(0), SP2_SIZE) { sp2_f59B0(GM_PASS); }
GM_HLE_VOID(fn_3_102C00, A(0), SP2_SIZE) { sp2_f59D0(GM_PASS); }
GM_HLE_VOID(fn_3_102C30, A(0), SP2_SIZE) { sp2_f5A00(GM_PASS); }
GM_HLE_VOID(fn_3_102C50, A(0), SP2_SIZE) { sp2_f5A20(GM_PASS); }
GM_HLE_VOID(fn_3_102C60, A(0), SP2_SIZE) { sp2_f5A30(GM_PASS); }
GM_HLE_VOID(fn_3_102CB0, A(0), SP2_SIZE) { sp2_f5A80(GM_PASS); }
GM_HLE_VOID(fn_3_102CE0, A(0), SP2_SIZE) { sp2_f5AB0(GM_PASS); }
GM_HLE_INT (fn_3_102D00, A(0), SP2_SIZE) { sp2_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_102ED0, SP2_SID_BASE, SP2_SID_LEN) { sp2_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_103750, A(0), SP2_SIZE) { sp2_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_103760, A(0), SP2_SIZE) { sp2_superID_DieFumi(GM_PASS); }
GM_HLE_INT (fn_3_103A50, A(0), SNK_SIZE) { snk_build(GM_PASS); }
GM_HLE_VOID(fn_3_103B00, A(0), SNK_SIZE) { snk_f68D0(GM_PASS); }
GM_HLE_VOID(fn_3_103BD0, A(0), SNK_SIZE) { snk_f69A0(GM_PASS); }
GM_HLE_VOID(fn_3_103C90, A(0), SNK_SIZE) { snk_f6A60(GM_PASS); }
GM_HLE_VOID(fn_3_103D30, A(0), SNK_SIZE) { snk_f6B00(GM_PASS); }
GM_HLE_VOID(fn_3_103DE0, A(0), SNK_SIZE) { snk_f6BB0(GM_PASS); }
GM_HLE_VOID(fn_3_103F70, A(0), SNK_SIZE) { snk_f6D40(GM_PASS); }
GM_HLE_VOID(fn_3_103FE0, A(0), SNK_SIZE) { snk_f6DB0(GM_PASS); }
GM_HLE_VOID(fn_3_104030, A(0), SNK_SIZE) { snk_f6E00(GM_PASS); }
GM_HLE_VOID(fn_3_1040B0, A(0), SNK_SIZE) { snk_f6E80(GM_PASS); }
GM_HLE_VOID(fn_3_104180, A(0), SNK_SIZE) { snk_f6F50(GM_PASS); }
GM_HLE_VOID(fn_3_104250, A(0), SNK_SIZE) { snk_f7020(GM_PASS); }
GM_HLE_VOID(fn_3_1042D0, A(0), SNK_SIZE) { snk_f70A0(GM_PASS); }
GM_HLE_VOID(fn_3_104300, A(0), SNK_SIZE) { snk_f70D0(GM_PASS); }
GM_HLE_VOID(fn_3_104490, A(0), SNK_SIZE) { snk_f7260(GM_PASS); }
GM_HLE_VOID(fn_3_104570, A(0), SNK_SIZE) { snk_f7340(GM_PASS); }
GM_HLE_VOID(fn_3_104580, A(0), SNK_SIZE) { snk_f7350(GM_PASS); }
GM_HLE_VOID(fn_3_104590, A(0), SNK_SIZE) { snk_f7360(GM_PASS); }
GM_HLE_VOID(fn_3_104650, A(0), SNK_SIZE) { snk_f7420(GM_PASS); }
GM_HLE_INT (fn_3_1046E0, A(0), SNK_SIZE) { snk_create(GM_PASS); }
GM_HLE_INT (fn_3_104790, A(0), SNK_SIZE) { snk_execute(GM_PASS); }
GM_HLE_INT (fn_3_104810, A(0), SNK_SIZE) { snk_draw(GM_PASS); }
GM_HLE_VOID(fn_3_1048D0, A(0), SNK_SIZE) { snk_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_1048E0, A(0), SNK_SIZE) { snk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_104940, A(0), SNK_SIZE) { snk_f7710(GM_PASS); }
GM_HLE_VOID(fn_3_1049A0, A(0), SNK_SIZE) { snk_f7770(GM_PASS); }
GM_HLE_VOID(fn_3_104BA0, A(0), SNK_SIZE) { snk_f7970(GM_PASS); }
GM_HLE_VOID(fn_3_104C10, A(0), SNK_SIZE) { snk_f79E0(GM_PASS); }
GM_HLE_VOID(fn_3_104C90, A(0), SNK_SIZE) { snk_f7A60(GM_PASS); }
GM_HLE_VOID(fn_3_104D00, A(0), SNK_SIZE) { snk_f7AD0(GM_PASS); }
GM_HLE_VOID(fn_3_104D20, A(0), SNK_SIZE) { snk_f7AF0(GM_PASS); }
GM_HLE_VOID(fn_3_104DA0, A(0), SNK_SIZE) { snk_f7B70(GM_PASS); }
GM_HLE_VOID(fn_3_1053E0, A(0), SNK_SIZE) { snk_f81B0(GM_PASS); }
GM_HLE_VOID(fn_3_1054E0, A(0), SNK_SIZE) { snk_f82B0(GM_PASS); }
GM_HLE_VOID(fn_3_105530, A(0), SNK_SIZE) { snk_f8300(GM_PASS); }
GM_HLE_VOID(fn_3_105580, A(0), SNK_SIZE) { snk_f8350(GM_PASS); }
GM_HLE_VOID(fn_3_105620, A(0), SNK_SIZE) { snk_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_105630, A(0), SNK_SIZE) { snk_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_105640, A(0), SNK_SIZE) { snk_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_105650, A(0), SNK_SIZE) { snk_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_1057A0, A(0), SNK_SIZE) { snk_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_1057B0, A(0), SNK_SIZE) { snk_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_105990, A(0), SNK_SIZE) { snk_initializeState_Shake(GM_PASS); }
GM_HLE_VOID(fn_3_105A50, A(0), SNK_SIZE) { snk_finalizeState_Shake(GM_PASS); }
GM_HLE_VOID(fn_3_105A60, A(0), SNK_SIZE) { snk_executeState_Shake(GM_PASS); }
GM_HLE_VOID(fn_3_105A88, A(0), SNK_SIZE) { snk_f8858(GM_PASS); }
GM_HLE_VOID(fn_3_105A90, A(0), SNK_SIZE) { snk_initializeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_105B40, A(0), SNK_SIZE) { snk_finalizeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_105B50, A(0), SNK_SIZE) { snk_executeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_3_105B60, A(0), SNK_SIZE) { snk_initializeState_Collapse1(GM_PASS); }
GM_HLE_VOID(fn_3_105CF0, A(0), SNK_SIZE) { snk_finalizeState_Collapse1(GM_PASS); }
GM_HLE_VOID(fn_3_105D00, A(0), SNK_SIZE) { snk_executeState_Collapse1(GM_PASS); }
GM_HLE_VOID(fn_3_105DA0, A(0), SNK_SIZE) { snk_initializeState_Collapse2(GM_PASS); }
GM_HLE_VOID(fn_3_105E00, A(0), SNK_SIZE) { snk_finalizeState_Collapse2(GM_PASS); }
GM_HLE_VOID(fn_3_105E10, A(0), SNK_SIZE) { snk_executeState_Collapse2(GM_PASS); }
GM_HLE_VOID(fn_3_105FC0, A(0), SNK_SIZE) { snk_initializeState_Collapse3(GM_PASS); }
GM_HLE_VOID(fn_3_106020, A(0), SNK_SIZE) { snk_finalizeState_Collapse3(GM_PASS); }
GM_HLE_VOID(fn_3_106030, A(0), SNK_SIZE) { snk_executeState_Collapse3(GM_PASS); }
GM_HLE_INT (fn_3_106190, A(0), SNK_SIZE) { snk_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_106230, SNK_SID_BASE, SNK_SID_LEN) { snk_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_106960, A(0), SC_SIZE) { sc_build(GM_PASS); }
GM_HLE_INT (fn_3_1069D0, A(0), SC_SIZE) { sc_buildLine(GM_PASS); }
GM_HLE_INT (fn_3_106A40, A(0), SC_SIZE) { sc_buildVolt(GM_PASS); }
GM_HLE_INT (fn_3_106AB0, A(0), SC_SIZE) { sc_create(GM_PASS); }
GM_HLE_INT (fn_3_106F00, A(0), SC_SIZE) { sc_execute(GM_PASS); }
GM_HLE_INT (fn_3_107000, A(0), SC_SIZE) { sc_draw(GM_PASS); }
GM_HLE_INT (fn_3_1070E0, A(0), SC_SIZE) { sc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1070F0, A(0), SC_SIZE) { sc_f9EC0(GM_PASS); }
GM_HLE_VOID(fn_3_107150, A(0), SC_SIZE) { sc_f9F20(GM_PASS); }
GM_HLE_VOID(fn_3_107160, A(0), SC_SIZE) { sc_f9F30(GM_PASS); }
GM_HLE_VOID(fn_3_107200, A(0), SC_SIZE) { sc_f9FD0(GM_PASS); }
GM_HLE_VOID(fn_3_107260, A(0), SC_SIZE) { sc_fA030(GM_PASS); }
GM_HLE_VOID(fn_3_1072B0, A(0), SC_SIZE) { sc_fA080(GM_PASS); }
GM_HLE_VOID(fn_3_1072E0, A(0), SC_SIZE) { sc_isCollected(GM_PASS); }
GM_HLE_VOID(fn_3_107380, A(0), SC_SIZE) { sc_modelSetup(GM_PASS); }
GM_HLE_VOID(fn_3_107440, A(0), SC_SIZE) { sc_fA210(GM_PASS); }
GM_HLE_VOID(fn_3_107490, A(0), SC_SIZE) { sc_fA260(GM_PASS); }
GM_HLE_VOID(fn_3_107560, A(0), SC_SIZE) { sc_fA330(GM_PASS); }
GM_HLE_VOID(fn_3_107790, A(0), SC_SIZE) { sc_try107560(GM_PASS); }
GM_HLE_VOID(fn_3_1077D0, A(0), SC_SIZE) { sc_fA5A0(GM_PASS); }
GM_HLE_VOID(fn_3_107890, A(0), SC_SIZE) { sc_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_1078A0, A(0), SC_SIZE) { sc_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_1078B0, A(0), SC_SIZE) { sc_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_1078E0, A(0), SC_SIZE) { sc_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_107910, A(0), SC_SIZE) { sc_hitCallback_Screw(GM_PASS); }
GM_HLE_INT (fn_3_107940, A(0), SC_SIZE) { sc_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT (fn_3_107950, A(0), SC_SIZE) { sc_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_107980, A(0), SC_SIZE) { sc_hitCallback_Rolling(GM_PASS); }
GM_HLE_INT (fn_3_1079B0, A(0), SC_SIZE) { sc_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_1079E0, A(0), SC_SIZE) { sc_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_107A10, A(0), SC_SIZE) { sc_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_107A70, A(0), SC_SIZE) { sc_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_107A80, A(0), SC_SIZE) { sc_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_107A90, A(0), SC_SIZE) { sc_kill(GM_PASS); }
GM_HLE_VOID(fn_3_107AA0, A(0), SC_SIZE) { sc_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_107B30, A(0), SC_SIZE) { sc_fA900(GM_PASS); }
GM_HLE_VOID(fn_3_107BA0, A(0), SC_SIZE) { sc_fA970(GM_PASS); }
GM_HLE_VOID(fn_3_107BD0, A(0), SC_SIZE) { sc_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_107BE0, A(0), SC_SIZE) { sc_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_107BF0, A(0), SC_SIZE) { sc_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_107C60, A(0), SC_SIZE) { sc_initializeState_GetWait(GM_PASS); }
GM_HLE_VOID(fn_3_107C70, A(0), SC_SIZE) { sc_finalizeState_GetWait(GM_PASS); }
GM_HLE_VOID(fn_3_107C80, A(0), SC_SIZE) { sc_executeState_GetWait(GM_PASS); }
GM_HLE_VOID(fn_3_107D80, A(0), SC_SIZE) { sc_initializeState_DemoDown(GM_PASS); }
GM_HLE_VOID(fn_3_107DD0, A(0), SC_SIZE) { sc_finalizeState_DemoDown(GM_PASS); }
GM_HLE_VOID(fn_3_107DE0, A(0), SC_SIZE) { sc_executeState_DemoDown(GM_PASS); }
GM_HLE_VOID(fn_3_107F30, A(0), SC_SIZE) { sc_initializeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_107FB0, A(0), SC_SIZE) { sc_finalizeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_107FC0, A(0), SC_SIZE) { sc_executeState_WaitDown(GM_PASS); }
GM_HLE_VOID(fn_3_108070, A(0), SC_SIZE) { sc_vf218(GM_PASS); }
GM_HLE_INT (fn_3_108080, A(0), SC_SIZE) { sc_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_108090, A(0), SC_SIZE) { sc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_108180, SC_SID_BASE, SC_SID_LEN) { sc_staticInit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en16)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   the Pokey's execute (2-5: RT_WARP=1,4,0,0, its first at x 880). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E16_SCRATCH         0x80380000u
#define E16_SCRATCH_LEN     0x3000      /* (the snake block is 0x2B40 bytes) */
#define E16_S_PTR           (E16_SCRATCH + 0x1000)
#define E16_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E16_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E16_LOWMEM_LEN      0x20000
#define E16_ROUNDS          300
static const gm_test_t e16_tests[] = {
    GM_TEST(fn_3_F9060, GMV_RET, ""), GM_TEST(fn_3_F92C0, 0, ""), GM_TEST(fn_3_F94D0, 0, ""), GM_TEST(fn_3_F9660, 0, ""),
    GM_TEST(fn_3_F9670, 0, ""), GM_TEST(fn_3_F9680, 0, ""), GM_TEST(fn_3_F96B0, 0, ""), GM_TEST(fn_3_F96D0, GMV_RET, ""),
    GM_TEST(fn_3_FA1C0, GMV_RET, ""), GM_TEST(fn_3_FA1D0, 0, ""), GM_TEST(fn_3_FA1E0, GMV_RET, ""), GM_TEST(fn_3_FA480, 0, ""),
    GM_TEST(fn_3_FAA60, GMV_RET, ""), GM_TEST(fn_3_FBC00, 0, ""), GM_TEST(fn_3_FBDB0, 0, ""), GM_TEST(fn_3_FBEE0, 0, ""),
    GM_TEST(fn_3_FBEF0, 0, ""), GM_TEST(fn_3_FC010, 0, ""), GM_TEST(fn_3_FC090, 0, ""), GM_TEST(fn_3_FC130, 0, ""),
    GM_TEST(fn_3_FC140, GMV_RET, ""), GM_TEST(fn_3_FCC40, 0, ""), GM_TEST(fn_3_FCC50, GMV_RET, ""), GM_TEST(fn_3_FD810, 0, ""),
    GM_TEST(fn_3_FD9B0, 0, ""), GM_TEST(fn_3_FD9C0, 0, ""), GM_TEST(fn_3_FDBF0, 0, ""), GM_TEST(fn_3_FDC40, 0, ""),
    GM_TEST(fn_3_FDC50, 0, ""), GM_TEST(fn_3_FDE10, 0, ""), GM_TEST(fn_3_FDEB0, 0, ""), GM_TEST(fn_3_FE1C0, 0, ""),
    GM_TEST(fn_3_FF1D0, 0, ""), GM_TEST(fn_3_FF230, 0, ""), GM_TEST(fn_3_FF240, 0, ""), GM_TEST(fn_3_FF250, 0, ""),
    GM_TEST(fn_3_FF600, GMV_RET, ""), GM_TEST(fn_3_FF610, GMV_RET, ""), GM_TEST(fn_3_FF620, 0, ""), GM_TEST(fn_3_FF630, GMV_RET, ""),
    GM_TEST(fn_3_FFF60, 0, ""), GM_TEST(fn_3_FFF80, 0, ""), GM_TEST(fn_3_FFFA0, 0, ""), GM_TEST(fn_3_101CA0, 0, ""),
    GM_TEST(fn_3_101CB0, 0, ""), GM_TEST(fn_3_102330, 0, ""), GM_TEST(fn_3_102520, 0, ""), GM_TEST(fn_3_1025C0, 0, ""),
    GM_TEST(fn_3_102760, 0, ""), GM_TEST(fn_3_102AB0, GMV_RET, ""), GM_TEST(fn_3_104570, 0, ""), GM_TEST(fn_3_104580, 0, ""),
    GM_TEST(fn_3_1048D0, 0, ""), GM_TEST(fn_3_105620, 0, ""), GM_TEST(fn_3_105630, 0, ""), GM_TEST(fn_3_105640, 0, ""),
    GM_TEST(fn_3_1057A0, 0, ""), GM_TEST(fn_3_105A50, 0, ""), GM_TEST(fn_3_105A88, 0, ""), GM_TEST(fn_3_105B40, 0, ""),
    GM_TEST(fn_3_105B50, 0, ""), GM_TEST(fn_3_105CF0, 0, ""), GM_TEST(fn_3_105E00, 0, ""), GM_TEST(fn_3_106020, 0, ""),
    GM_TEST(fn_3_1070E0, GMV_RET, ""), GM_TEST(fn_3_107150, 0, "P"), GM_TEST(fn_3_107940, GMV_RET, ""), GM_TEST(fn_3_107A70, GMV_RET, ""),
    GM_TEST(fn_3_107A80, GMV_RET, ""), GM_TEST(fn_3_107A90, 0, ""), GM_TEST(fn_3_107BD0, 0, ""), GM_TEST(fn_3_107BE0, 0, ""),
    GM_TEST(fn_3_107C60, 0, ""), GM_TEST(fn_3_107C70, 0, ""), GM_TEST(fn_3_107DD0, 0, ""), GM_TEST(fn_3_107FB0, 0, ""),
    GM_TEST(fn_3_108070, 0, ""), GM_TEST(fn_3_108080, GMV_RET, ""),
};
static void e16_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E16_SCRATCH_LEN; a += 4)
        gm_set_u32(E16_SCRATCH + a, gm_rand() % 2 ? E16_SCRATCH + (gm_rand() % E16_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e16_arg(char k) {
    if (k == 'P') return E16_S_PTR;
    return 0xDEADBEEFu;
}
static void e16_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en16")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E16_SCRATCH, E16_SCRATCH_LEN, E16_LOWMEM, E16_LOWMEM_LEN };
    const gm_selftest_t t = { "en16", e16_tests, (int)(sizeof e16_tests / sizeof *e16_tests), E16_ROUNDS, r, 2, e16_randomize, e16_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN16)
   RT_TEST_EN16="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   the Pokey's execute (EN_SANBO; so in 2-5: RT_WARP=1,4,0,0, its first at x 880, while it lives) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is the Pokey's execute: leave fn_3_FA0A0 out of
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
static void e16_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN16");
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
            rt_log("test", "RT_TEST_EN16: the archive %s queued", s->arc);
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
        rt_log("test", "RT_TEST_EN16: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (the Pokey's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en16_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e16_selftest(GM_PASS);
    e16_spawn(GM_PASS);
    *ctx = keep;
}
