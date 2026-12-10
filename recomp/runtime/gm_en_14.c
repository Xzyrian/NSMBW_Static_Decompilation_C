/* gm_en_14.c - d_enemiesNP's units linked 0x80A7AB80-0x80A8D5EF: the profiles built there -
 * daEnObjPolToride_c (EN_OBJ_POL_TORIDE), daEnObjRotationBlock_c (EN_ROTATION_BLOCK),
 * daEnOnewayGate_c (EN_ONEWAY_GATE), the pair objects daEnPairObjChild_c, daEnPairObjChildToride_c
 * and daEnPairObjParent_c (EN_PAIR_OBJ_CHILD / _CHILD_TORIDE / _PARENT), daEnParaBomhei_c
 * (EN_PARA_BOMHEI: the parachuting Bob-omb), daEnPataBlock_c (EN_PATABLOCK: the winged block),
 * daEnPataKuribo_c (EN_PATA_KURIBO: the Paragoomba), daEnPataMet_c (EN_PATAMET and
 * EN_BIG_PATAMET: the Para-Beetles, one class), daEnPata_c (EN_PATAPATA: the Paratroopa),
 * daEnPolter_c (EN_POLTER) and daEnPuku_c (EN_PUKUPUKU, EN_MIDDLE_PUKU, EN_PUKUCOIN, EN_TOGEPUKU:
 * the cheep cheeps, one class): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6; HANDOFF_en-14.md). Functions that were in gm_en_enemies.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; daEnBlockMain_c's from its vtable's symbols for the classes that inherit from
 * it; past those, vfXXX; a unit's further vtables `c<n>_vfXX`); the states from the sFStateID_c
 * PTMFs; the superID getters of the virtual states (sFStateVirtualID_c) by what they return; the
 * helpers by gm_en_enemies.c's names where it had them, else by address (<unit>_fXXXX) with their
 * calls in the comment. Assigned by a script over the module's data (HANDOFF_en-14.md); not here:
 * the StateID template copies (gm_state_ids.c). NSMBW-Decomp has no source for these units.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos: loops, if / else, a skip flag where a branch leaves a nested block), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define OPT_SIZE            19504       /* daEnObjPolToride_c */
#define RTB_SIZE            1808        /* daEnObjRotationBlock_c */
#define OWG_SIZE            1600        /* daEnOnewayGate_c */
#define POC_SIZE            19360       /* daEnPairObjChild_c */
#define POT_SIZE            19360       /* daEnPairObjChildToride_c */
#define POP_SIZE            1448        /* daEnPairObjParent_c */
#define PBH_SIZE            2112        /* daEnParaBomhei_c */
#define PTB_SIZE            2200        /* daEnPataBlock_c */
#define PKU_SIZE            2280        /* daEnPataKuribo_c */
#define PM_SIZE             2104        /* daEnPataMet_c */
#define PP_SIZE             2736        /* daEnPata_c */
#define POL_SIZE            1736        /* daEnPolter_c */
#define PK_SIZE             3784        /* daEnPuku_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define RTB_SID_BASE        0x80B196D0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RTB_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define OWG_SID_BASE        0x80B19790u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define OWG_SID_LEN         0x110       /* (their extent, from the addresses the body uses) */
#define POC_SID_BASE        0x80B199A0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define POC_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define POP_SID_BASE        0x80B19A70u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define POP_SID_LEN         0x110       /* (their extent, from the addresses the body uses) */
#define PBH_SID_BASE        0x80B19B70u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define PBH_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define PTB_SID_BASE        0x80B19C30u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define PTB_SID_LEN         0x110       /* (their extent, from the addresses the body uses) */
#define PKU_SID_BASE        0x80B19D30u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define PKU_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define PM_SID_BASE         0x80B19DB0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define PM_SID_LEN          0x50        /* (their extent, from the addresses the body uses) */
#define PP_SID_BASE         0x80B19E20u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define PP_SID_LEN          0x110       /* (their extent, from the addresses the body uses) */
#define POL_SID_BASE        0x80B19F20u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define POL_SID_LEN         0x210       /* (their extent, from the addresses the body uses) */
#define PK_SID_BASE         0x80B1A120u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define PK_SID_LEN          0x3C0       /* (their extent, from the addresses the body uses) */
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
#define D_80020BF0          0x80020BF0u /* OPhysicsCallback1__15daEnBlockMain_c (by use) */
#define D_80020E70          0x80020E70u /* OPhysicsCallback2__15daEnBlockMain_c (by use) */
#define D_80021010          0x80021010u /* OPhysicsCallback3__15daEnBlockMain_c (by use) */
#define D_802F2C48          0x802F2C48u /* (by use) */
#define D_80301EA8          0x80301EA8u /* __vt__15daEnBlockMain_c (by use) */
#define D_80304938          0x80304938u /* (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_80329578          0x80329578u /* __vt__Q23m3d11anmTexSrt_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_8032989C          0x8032989Cu /* __vt__Q23mEf16levelOneEffect_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80352A34          0x80352A34u /* StateID_UpMove__15daEnBlockMain_c (by use) */
#define D_80352A74          0x80352A74u /* StateID_DownMove__15daEnBlockMain_c (by use) */
#define D_80352AF4          0x80352AF4u /* StateID_UpMove_Diff__15daEnBlockMain_c (by use) */
#define D_80352B34          0x80352B34u /* StateID_DownMove_Diff__15daEnBlockMain_c (by use) */
#define D_80352DB4          0x80352DB4u /* (by use) */
#define D_803534EC          0x803534ECu /* (by use) */
#define D_8035352C          0x8035352Cu /* (by use) */
#define D_803539E4          0x803539E4u /* (by use) */
#define D_80353A64          0x80353A64u /* (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80357D74          0x80357D74u /* StateID_DieOther__5dEn_c (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80377A04          0x80377A04u /* mNoState__12dStateBase_c (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429CA8          0x80429CA8u /* mActPlayerInfo__9daPyMng_c (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D19          0x80429D19u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429D40          0x80429D40u /* m_instance__11dActorMng_c (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E00          0x80429E00u /* ms_Instance_p__14dBgParameter_c (by use) */
#define D_80429E98          0x80429E98u /* m_instance__5dCd_c (by use) */
#define D_80429EE8          0x80429EE8u /* m_instance__14dEffActorMng_c (by use) */
#define D_80429F10          0x80429F10u /* m_instance__11dEnemyMng_c (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A078          0x8042A078u /* m_instance__16dSwitchFlagMng_c (by use) */
#define D_8042A1C8          0x8042A1C8u /* m_instance__10dScStage_c (by use) */
#define D_8042A200          0x8042A200u /* m_exeFrame__10dScStage_c (by use) */
#define D_8042B290          0x8042B290u /* (by use) */
#define D_8042B4C8          0x8042B4C8u /* (by use) */
#define D_8042B4CC          0x8042B4CCu /* (by use) */
#define D_8042B4D0          0x8042B4D0u /* (by use) */
#define D_8042BB08          0x8042BB08u /* (by use) */
#define D_8042BB0C          0x8042BB0Cu /* (by use) */
#define D_8042BB20          0x8042BB20u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1B8          0x8042C1B8u /* (by use) */
#define D_8042C1BC          0x8042C1BCu /* (by use) */
#define D_8042C1C0          0x8042C1C0u /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_80A77D30          0x80A77D30u /* (by use) */
#define D_80A77EA0          0x80A77EA0u /* (by use) */
#define D_80A7BB70          0x80A7BB70u /* (by use) */
#define D_80A7C260          0x80A7C260u /* (by use) */
#define D_80A7C340          0x80A7C340u /* (by use) */
#define D_80A7C420          0x80A7C420u /* (by use) */
#define D_80A7CE80          0x80A7CE80u /* (by use) */
#define D_80A7D030          0x80A7D030u /* (by use) */
#define D_80A7D090          0x80A7D090u /* (by use) */
#define D_80A7D0F0          0x80A7D0F0u /* (by use) */
#define D_80A7D190          0x80A7D190u /* (by use) */
#define D_80A7D1C0          0x80A7D1C0u /* (by use) */
#define D_80A7D1F0          0x80A7D1F0u /* (by use) */
#define D_80A7E0B0          0x80A7E0B0u /* (by use) */
#define D_80A7EC50          0x80A7EC50u /* (by use) */
#define D_80A7FDC0          0x80A7FDC0u /* (by use) */
#define D_80A80820          0x80A80820u /* (by use) */
#define D_80A808B0          0x80A808B0u /* (by use) */
#define D_80A809F0          0x80A809F0u /* (by use) */
#define D_80A81650          0x80A81650u /* (by use) */
#define D_80A82930          0x80A82930u /* (by use) */
#define D_80A84110          0x80A84110u /* (by use) */
#define D_80A860A0          0x80A860A0u /* (by use) */
#define D_80A884E0          0x80A884E0u /* (by use) */
#define D_80A8D210          0x80A8D210u /* (by use) */
#define D_80A8D270          0x80A8D270u /* (by use) */
#define OPT_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define OPT_DATA_A268       0x80AFA268u /* (data, by use) */
#define OPT_DATA_A298       0x80AFA298u /* (data, by use) */
#define OPT_DATA_A2C8       0x80AFA2C8u /* (data, by use) */
#define OPT_DATA_A2E0       0x80AFA2E0u /* (data, by use) */
#define OPT_DATA_EF30       0x80AFEF30u /* (data, by use) */
#define OPT_VTABLE          0x80B0042Cu /* daEnObjPolToride_c's vtable */
#define OWG_BSS_9798        0x80B19798u /* (bss, by use) */
#define OWG_BSS_97A8        0x80B197A8u /* (bss, by use) */
#define OWG_BSS_97B4        0x80B197B4u /* (bss, by use) */
#define OWG_BSS_97B8        0x80B197B8u /* (bss, by use) */
#define OWG_BSS_97BC        0x80B197BCu /* (bss, by use) */
#define OWG_BSS_97C0        0x80B197C0u /* (bss, by use) */
#define OWG_BSS_97C4        0x80B197C4u /* (bss, by use) */
#define OWG_BSS_97C8        0x80B197C8u /* (bss, by use) */
#define OWG_BSS_97CC        0x80B197CCu /* (bss, by use) */
#define OWG_BSS_97D0        0x80B197D0u /* (bss, by use) */
#define OWG_BSS_97D4        0x80B197D4u /* (bss, by use) */
#define OWG_BSS_97D8        0x80B197D8u /* (bss, by use) */
#define OWG_BSS_97E8        0x80B197E8u /* (bss, by use) */
#define OWG_BSS_97F4        0x80B197F4u /* (bss, by use) */
#define OWG_BSS_97F8        0x80B197F8u /* (bss, by use) */
#define OWG_BSS_97FC        0x80B197FCu /* (bss, by use) */
#define OWG_BSS_9800        0x80B19800u /* (bss, by use) */
#define OWG_BSS_9804        0x80B19804u /* (bss, by use) */
#define OWG_BSS_9808        0x80B19808u /* (bss, by use) */
#define OWG_BSS_980C        0x80B1980Cu /* (bss, by use) */
#define OWG_BSS_9810        0x80B19810u /* (bss, by use) */
#define OWG_BSS_9814        0x80B19814u /* (bss, by use) */
#define OWG_BSS_9818        0x80B19818u /* (bss, by use) */
#define OWG_BSS_9828        0x80B19828u /* (bss, by use) */
#define OWG_BSS_9834        0x80B19834u /* (bss, by use) */
#define OWG_BSS_9838        0x80B19838u /* (bss, by use) */
#define OWG_BSS_983C        0x80B1983Cu /* (bss, by use) */
#define OWG_BSS_9840        0x80B19840u /* (bss, by use) */
#define OWG_BSS_9844        0x80B19844u /* (bss, by use) */
#define OWG_BSS_9848        0x80B19848u /* (bss, by use) */
#define OWG_BSS_984C        0x80B1984Cu /* (bss, by use) */
#define OWG_BSS_9850        0x80B19850u /* (bss, by use) */
#define OWG_BSS_9854        0x80B19854u /* (bss, by use) */
#define OWG_BSS_9858        0x80B19858u /* (bss, by use) */
#define OWG_BSS_9868        0x80B19868u /* (bss, by use) */
#define OWG_BSS_9874        0x80B19874u /* (bss, by use) */
#define OWG_BSS_9878        0x80B19878u /* (bss, by use) */
#define OWG_BSS_987C        0x80B1987Cu /* (bss, by use) */
#define OWG_BSS_9880        0x80B19880u /* (bss, by use) */
#define OWG_BSS_9884        0x80B19884u /* (bss, by use) */
#define OWG_BSS_9888        0x80B19888u /* (bss, by use) */
#define OWG_BSS_988C        0x80B1988Cu /* (bss, by use) */
#define OWG_BSS_9890        0x80B19890u /* (bss, by use) */
#define OWG_BSS_9894        0x80B19894u /* (bss, by use) */
#define OWG_BSS_9898        0x80B19898u /* (bss, by use) */
#define OWG_BSS_98A0        0x80B198A0u /* (bss, by use) */
#define OWG_BSS_98A4        0x80B198A4u /* (bss, by use) */
#define OWG_BSS_98A8        0x80B198A8u /* (bss, by use) */
#define OWG_BSS_98AC        0x80B198ACu /* (bss, by use) */
#define OWG_BSS_98B0        0x80B198B0u /* (bss, by use) */
#define OWG_BSS_98B4        0x80B198B4u /* (bss, by use) */
#define OWG_BSS_98B8        0x80B198B8u /* (bss, by use) */
#define OWG_BSS_98BC        0x80B198BCu /* (bss, by use) */
#define OWG_BSS_98C0        0x80B198C0u /* (bss, by use) */
#define OWG_BSS_98C8        0x80B198C8u /* (bss, by use) */
#define OWG_BSS_98CC        0x80B198CCu /* (bss, by use) */
#define OWG_BSS_98D0        0x80B198D0u /* (bss, by use) */
#define OWG_BSS_98D4        0x80B198D4u /* (bss, by use) */
#define OWG_BSS_98D8        0x80B198D8u /* (bss, by use) */
#define OWG_BSS_98DC        0x80B198DCu /* (bss, by use) */
#define OWG_BSS_98E0        0x80B198E0u /* (bss, by use) */
#define OWG_BSS_98E4        0x80B198E4u /* (bss, by use) */
#define OWG_BSS_98E8        0x80B198E8u /* (bss, by use) */
#define OWG_BSS_98F0        0x80B198F0u /* (bss, by use) */
#define OWG_BSS_98F4        0x80B198F4u /* (bss, by use) */
#define OWG_BSS_98F8        0x80B198F8u /* (bss, by use) */
#define OWG_BSS_98FC        0x80B198FCu /* (bss, by use) */
#define OWG_BSS_9900        0x80B19900u /* (bss, by use) */
#define OWG_BSS_9904        0x80B19904u /* (bss, by use) */
#define OWG_BSS_9908        0x80B19908u /* (bss, by use) */
#define OWG_BSS_990C        0x80B1990Cu /* (bss, by use) */
#define OWG_BSS_9910        0x80B19910u /* (bss, by use) */
#define OWG_BSS_9918        0x80B19918u /* (bss, by use) */
#define OWG_BSS_991C        0x80B1991Cu /* (bss, by use) */
#define OWG_BSS_9920        0x80B19920u /* (bss, by use) */
#define OWG_BSS_9924        0x80B19924u /* (bss, by use) */
#define OWG_BSS_9928        0x80B19928u /* (bss, by use) */
#define OWG_BSS_992C        0x80B1992Cu /* (bss, by use) */
#define OWG_BSS_9930        0x80B19930u /* (bss, by use) */
#define OWG_BSS_9934        0x80B19934u /* (bss, by use) */
#define OWG_BSS_9938        0x80B19938u /* (bss, by use) */
#define OWG_BSS_993C        0x80B1993Cu /* (bss, by use) */
#define OWG_BSS_9940        0x80B19940u /* (bss, by use) */
#define OWG_BSS_9944        0x80B19944u /* (bss, by use) */
#define OWG_BSS_9948        0x80B19948u /* (bss, by use) */
#define OWG_BSS_994C        0x80B1994Cu /* (bss, by use) */
#define OWG_BSS_9950        0x80B19950u /* (bss, by use) */
#define OWG_BSS_9954        0x80B19954u /* (bss, by use) */
#define OWG_BSS_9958        0x80B19958u /* (bss, by use) */
#define OWG_BSS_9960        0x80B19960u /* (bss, by use) */
#define OWG_BSS_9964        0x80B19964u /* (bss, by use) */
#define OWG_BSS_9968        0x80B19968u /* (bss, by use) */
#define OWG_BSS_996C        0x80B1996Cu /* (bss, by use) */
#define OWG_BSS_9970        0x80B19970u /* (bss, by use) */
#define OWG_BSS_9974        0x80B19974u /* (bss, by use) */
#define OWG_BSS_9978        0x80B19978u /* (bss, by use) */
#define OWG_BSS_997C        0x80B1997Cu /* (bss, by use) */
#define OWG_BSS_9980        0x80B19980u /* (bss, by use) */
#define OWG_BSS_9984        0x80B19984u /* (bss, by use) */
#define OWG_BSS_9988        0x80B19988u /* (bss, by use) */
#define OWG_BSS_998C        0x80B1998Cu /* (bss, by use) */
#define OWG_BSS_9990        0x80B19990u /* (bss, by use) */
#define OWG_BSS_9994        0x80B19994u /* (bss, by use) */
#define OWG_BSS_9998        0x80B19998u /* (bss, by use) */
#define OWG_BSS_999C        0x80B1999Cu /* (bss, by use) */
#define OWG_DATA_0B00       0x80B00B00u /* (data, by use) */
#define OWG_DATA_0B08       0x80B00B08u /* "g3d/ben.brres" (data, by use) */
#define OWG_DATA_0B18       0x80B00B18u /* "ben" (data, by use) */
#define OWG_DATA_0EB8       0x80B00EB8u /* (data, by use) */
#define OWG_PROFILE         0x80B00AD8u /* the profile EN_ONEWAY_GATE (id 222, its build first) and the unit's data after it */
#define OWG_PTMF            0x80B00DA0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define OWG_RO_36E0         0x80AD36E0u /* 1f (rodata, by use) */
#define OWG_RO_36E4         0x80AD36E4u /* 1468f (rodata, by use) */
#define OWG_RO_36E8         0x80AD36E8u /* u32 0 (rodata, by use) */
#define OWG_RO_36EC         0x80AD36ECu /* -16f (rodata, by use) */
#define OWG_RO_36F0         0x80AD36F0u /* 16f (rodata, by use) */
#define OWG_RO_36F8         0x80AD36F8u /* u32 32768 (rodata, by use) */
#define OWG_RO_3700         0x80AD3700u /* -8f (rodata, by use) */
#define OWG_RO_3704         0x80AD3704u /* 40f (rodata, by use) */
#define OWG_RO_3708         0x80AD3708u /* -40f (rodata, by use) */
#define OWG_RO_370C         0x80AD370Cu /* 8f (rodata, by use) */
#define OWG_RO_3710         0x80AD3710u /* -32f (rodata, by use) */
#define OWG_RO_3714         0x80AD3714u /* 32f (rodata, by use) */
#define OWG_RO_3718         0x80AD3718u /* 0xF6000A00 (rodata, by use) */
#define OWG_RO_371C         0x80AD371Cu /* -2.00391f (rodata, by use) */
#define OWG_RO_3720         0x80AD3720u /* 0x0A00F600 (rodata, by use) */
#define OWG_RO_3724         0x80AD3724u /* 2.01172f (rodata, by use) */
#define OWG_STR_CLOSE       0x80B00E98u /* "daEnOnewayGate_c::StateID_Close" */
#define OWG_STR_CLOSEWAIT   0x80B00E30u /* "daEnOnewayGate_c::StateID_CloseWait" */
#define OWG_STR_OPEN        0x80B00E54u /* "daEnOnewayGate_c::StateID_Open" */
#define OWG_STR_OPENWAIT    0x80B00E74u /* "daEnOnewayGate_c::StateID_OpenWait" */
#define OWG_VTABLE          0x80B00B20u /* daEnOnewayGate_c's vtable */
#define PBH_BSS_2AC8        0x80B12AC8u /* (bss, by use) */
#define PBH_BSS_9B78        0x80B19B78u /* (bss, by use) */
#define PBH_BSS_9B88        0x80B19B88u /* (bss, by use) */
#define PBH_BSS_9B94        0x80B19B94u /* (bss, by use) */
#define PBH_BSS_9B98        0x80B19B98u /* (bss, by use) */
#define PBH_BSS_9B9C        0x80B19B9Cu /* (bss, by use) */
#define PBH_BSS_9BA0        0x80B19BA0u /* (bss, by use) */
#define PBH_BSS_9BA4        0x80B19BA4u /* (bss, by use) */
#define PBH_BSS_9BA8        0x80B19BA8u /* (bss, by use) */
#define PBH_BSS_9BAC        0x80B19BACu /* (bss, by use) */
#define PBH_BSS_9BB0        0x80B19BB0u /* (bss, by use) */
#define PBH_BSS_9BB4        0x80B19BB4u /* (bss, by use) */
#define PBH_BSS_9BB8        0x80B19BB8u /* (bss, by use) */
#define PBH_BSS_9BC8        0x80B19BC8u /* (bss, by use) */
#define PBH_BSS_9BD4        0x80B19BD4u /* (bss, by use) */
#define PBH_BSS_9BD8        0x80B19BD8u /* (bss, by use) */
#define PBH_BSS_9BDC        0x80B19BDCu /* (bss, by use) */
#define PBH_BSS_9BE0        0x80B19BE0u /* (bss, by use) */
#define PBH_BSS_9BE4        0x80B19BE4u /* (bss, by use) */
#define PBH_BSS_9BE8        0x80B19BE8u /* (bss, by use) */
#define PBH_BSS_9BEC        0x80B19BECu /* (bss, by use) */
#define PBH_BSS_9BF0        0x80B19BF0u /* (bss, by use) */
#define PBH_BSS_9BF4        0x80B19BF4u /* (bss, by use) */
#define PBH_BSS_9BF8        0x80B19BF8u /* (bss, by use) */
#define PBH_BSS_9C08        0x80B19C08u /* (bss, by use) */
#define PBH_BSS_9C14        0x80B19C14u /* (bss, by use) */
#define PBH_BSS_9C18        0x80B19C18u /* (bss, by use) */
#define PBH_BSS_9C1C        0x80B19C1Cu /* (bss, by use) */
#define PBH_BSS_9C20        0x80B19C20u /* (bss, by use) */
#define PBH_BSS_9C24        0x80B19C24u /* (bss, by use) */
#define PBH_BSS_9C28        0x80B19C28u /* (bss, by use) */
#define PBH_BSS_9C2C        0x80B19C2Cu /* (bss, by use) */
#define PBH_BSS_9C30        0x80B19C30u /* (bss, by use) */
#define PBH_BSS_9C34        0x80B19C34u /* (bss, by use) */
#define PBH_DATA_1A8C       0x80B01A8Cu /* "g3d/bombhei.brres" (data, by use) */
#define PBH_DATA_1AA0       0x80B01AA0u /* "bombhei" (data, by use) */
#define PBH_DATA_1AA8       0x80B01AA8u /* "parachute" (data, by use) */
#define PBH_DATA_1AB4       0x80B01AB4u /* "para_drop" (data, by use) */
#define PBH_DATA_1AC0       0x80B01AC0u /* "root_parachute" (data, by use) */
#define PBH_DATA_1AD0       0x80B01AD0u /* "para_receive" (data, by use) */
#define PBH_DATA_1AE0       0x80B01AE0u /* "walk" (data, by use) */
#define PBH_DATA_1E74       0x80B01E74u /* (data, by use) */
#define PBH_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define PBH_DATA_DBD8       0x80ADDBD8u /* (data, by use) */
#define PBH_PROFILE         0x80B01A80u /* the profile EN_PARA_BOMHEI (id 134, its build first) and the unit's data after it */
#define PBH_PTMF            0x80B01DA0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define PBH_RO_3768         0x80AD3768u /* 0x01101000 (rodata, by use) */
#define PBH_RO_377C         0x80AD377Cu /* 24f (rodata, by use) */
#define PBH_RO_3780         0x80AD3780u /* u32 0 (rodata, by use) */
#define PBH_RO_3784         0x80AD3784u /* 0x001BFFE5 (rodata, by use) */
#define PBH_RO_3788         0x80AD3788u /* 0x0110FEF0 (rodata, by use) */
#define PBH_RO_378C         0x80AD378Cu /* 1f (rodata, by use) */
#define PBH_RO_3790         0x80AD3790u /* -0.005f (rodata, by use) */
#define PBH_RO_3794         0x80AD3794u /* -0.32f (rodata, by use) */
#define PBH_RO_3798         0x80AD3798u /* -0.04f (rodata, by use) */
#define PBH_RO_379C         0x80AD379Cu /* -0.4f (rodata, by use) */
#define PBH_RO_37A8         0x80AD37A8u /* 4096f (rodata, by use) */
#define PBH_RO_37AC         0x80AD37ACu /* 14f (rodata, by use) */
#define PBH_RO_37B0         0x80AD37B0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define PBH_RO_37B8         0x80AD37B8u /* 2f (rodata, by use) */
#define PBH_RO_E558         0x80ACE558u /* u32 240 (rodata, by use) */
#define PBH_STR_FALL        0x80B01E0Cu /* "daEnParaBomhei_c::StateID_Fall" */
#define PBH_STR_LANDON      0x80B01E50u /* "daEnParaBomhei_c::StateID_LandOn" */
#define PBH_STR_PARAEND     0x80B01E2Cu /* "daEnParaBomhei_c::StateID_ParaEnd" */
#define PBH_VTABLE          0x80B01AE8u /* daEnParaBomhei_c's vtable */
#define PKU_BSS_9D38        0x80B19D38u /* (bss, by use) */
#define PKU_BSS_9D48        0x80B19D48u /* (bss, by use) */
#define PKU_BSS_9D54        0x80B19D54u /* (bss, by use) */
#define PKU_BSS_9D58        0x80B19D58u /* (bss, by use) */
#define PKU_BSS_9D5C        0x80B19D5Cu /* (bss, by use) */
#define PKU_BSS_9D60        0x80B19D60u /* (bss, by use) */
#define PKU_BSS_9D64        0x80B19D64u /* (bss, by use) */
#define PKU_BSS_9D68        0x80B19D68u /* (bss, by use) */
#define PKU_BSS_9D6C        0x80B19D6Cu /* (bss, by use) */
#define PKU_BSS_9D70        0x80B19D70u /* (bss, by use) */
#define PKU_BSS_9D74        0x80B19D74u /* (bss, by use) */
#define PKU_BSS_9D78        0x80B19D78u /* (bss, by use) */
#define PKU_BSS_9D88        0x80B19D88u /* (bss, by use) */
#define PKU_BSS_9D94        0x80B19D94u /* (bss, by use) */
#define PKU_BSS_9D98        0x80B19D98u /* (bss, by use) */
#define PKU_BSS_9D9C        0x80B19D9Cu /* (bss, by use) */
#define PKU_BSS_9DA0        0x80B19DA0u /* (bss, by use) */
#define PKU_BSS_9DA4        0x80B19DA4u /* (bss, by use) */
#define PKU_BSS_9DA8        0x80B19DA8u /* (bss, by use) */
#define PKU_BSS_9DAC        0x80B19DACu /* (bss, by use) */
#define PKU_BSS_9DB0        0x80B19DB0u /* (bss, by use) */
#define PKU_BSS_9DB4        0x80B19DB4u /* (bss, by use) */
#define PKU_DATA_2364       0x80B02364u /* "g3d/wing.brres" (data, by use) */
#define PKU_DATA_2374       0x80B02374u /* "wing" (data, by use) */
#define PKU_DATA_237C       0x80B0237Cu /* "wing_kuri" (data, by use) */
#define PKU_DATA_2388       0x80B02388u /* "jnt_wing" (data, by use) */
#define PKU_DATA_2394       0x80B02394u /* "walk" (data, by use) */
#define PKU_DATA_2738       0x80B02738u /* (data, by use) */
#define PKU_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define PKU_PROFILE         0x80B02358u /* the profile EN_PATA_KURIBO (id 52, its build first) and the unit's data after it */
#define PKU_PTMF            0x80B026A8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define PKU_RO_3840         0x80AD3840u /* 0.5f (rodata, by use) */
#define PKU_RO_3848         0x80AD3848u /* u32 1 (rodata, by use) */
#define PKU_RO_3858         0x80AD3858u /* u32 0 (rodata, by use) */
#define PKU_RO_3864         0x80AD3864u /* u32 0 (rodata, by use) */
#define PKU_RO_3870         0x80AD3870u /* 0.5f (rodata, by use) */
#define PKU_RO_3878         0x80AD3878u /* 0.5f (rodata, by use) */
#define PKU_RO_3880         0x80AD3880u /* 1f (rodata, by use) */
#define PKU_RO_3884         0x80AD3884u /* u32 0 (rodata, by use) */
#define PKU_RO_3888         0x80AD3888u /* 8f (rodata, by use) */
#define PKU_RO_388C         0x80AD388Cu /* 16f (rodata, by use) */
#define PKU_RO_3890         0x80AD3890u /* 1.8f (rodata, by use) */
#define PKU_RO_3894         0x80AD3894u /* 1.3f (rodata, by use) */
#define PKU_RO_3898         0x80AD3898u /* 1.2f (rodata, by use) */
#define PKU_RO_389C         0x80AD389Cu /* 2f (rodata, by use) */
#define PKU_RO_38A0         0x80AD38A0u /* 2.5f (rodata, by use) */
#define PKU_RO_38A4         0x80AD38A4u /* -0.125f (rodata, by use) */
#define PKU_RO_38A8         0x80AD38A8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define PKU_RO_38B0         0x80AD38B0u /* 1.25f (rodata, by use) */
#define PKU_RO_38B4         0x80AD38B4u /* 3f (rodata, by use) */
#define PKU_RO_38B8         0x80AD38B8u /* 12f (rodata, by use) */
#define PKU_STR_PATA_TURN   0x80B02714u /* "daEnPataKuribo_c::StateID_Pata_Turn" */
#define PKU_STR_PATA_WALK   0x80B026F0u /* "daEnPataKuribo_c::StateID_Pata_Walk" */
#define PKU_VTABLE          0x80B023A0u /* daEnPataKuribo_c's vtable */
#define PK_BSS_A120         0x80B1A120u /* (bss, by use) */
#define PK_BSS_A130         0x80B1A130u /* (bss, by use) */
#define PK_BSS_A13C         0x80B1A13Cu /* (bss, by use) */
#define PK_BSS_A140         0x80B1A140u /* (bss, by use) */
#define PK_BSS_A144         0x80B1A144u /* (bss, by use) */
#define PK_BSS_A148         0x80B1A148u /* (bss, by use) */
#define PK_BSS_A14C         0x80B1A14Cu /* (bss, by use) */
#define PK_BSS_A150         0x80B1A150u /* (bss, by use) */
#define PK_BSS_A154         0x80B1A154u /* (bss, by use) */
#define PK_BSS_A158         0x80B1A158u /* (bss, by use) */
#define PK_BSS_A15C         0x80B1A15Cu /* (bss, by use) */
#define PK_BSS_A160         0x80B1A160u /* (bss, by use) */
#define PK_BSS_A170         0x80B1A170u /* (bss, by use) */
#define PK_BSS_A17C         0x80B1A17Cu /* (bss, by use) */
#define PK_BSS_A180         0x80B1A180u /* (bss, by use) */
#define PK_BSS_A184         0x80B1A184u /* (bss, by use) */
#define PK_BSS_A188         0x80B1A188u /* (bss, by use) */
#define PK_BSS_A18C         0x80B1A18Cu /* (bss, by use) */
#define PK_BSS_A190         0x80B1A190u /* (bss, by use) */
#define PK_BSS_A194         0x80B1A194u /* (bss, by use) */
#define PK_BSS_A198         0x80B1A198u /* (bss, by use) */
#define PK_BSS_A19C         0x80B1A19Cu /* (bss, by use) */
#define PK_BSS_A1A0         0x80B1A1A0u /* (bss, by use) */
#define PK_BSS_A1B0         0x80B1A1B0u /* (bss, by use) */
#define PK_BSS_A1BC         0x80B1A1BCu /* (bss, by use) */
#define PK_BSS_A1C0         0x80B1A1C0u /* (bss, by use) */
#define PK_BSS_A1C4         0x80B1A1C4u /* (bss, by use) */
#define PK_BSS_A1C8         0x80B1A1C8u /* (bss, by use) */
#define PK_BSS_A1CC         0x80B1A1CCu /* (bss, by use) */
#define PK_BSS_A1D0         0x80B1A1D0u /* (bss, by use) */
#define PK_BSS_A1D4         0x80B1A1D4u /* (bss, by use) */
#define PK_BSS_A1D8         0x80B1A1D8u /* (bss, by use) */
#define PK_BSS_A1DC         0x80B1A1DCu /* (bss, by use) */
#define PK_BSS_A1E0         0x80B1A1E0u /* (bss, by use) */
#define PK_BSS_A1F0         0x80B1A1F0u /* (bss, by use) */
#define PK_BSS_A1FC         0x80B1A1FCu /* (bss, by use) */
#define PK_BSS_A200         0x80B1A200u /* (bss, by use) */
#define PK_BSS_A204         0x80B1A204u /* (bss, by use) */
#define PK_BSS_A208         0x80B1A208u /* (bss, by use) */
#define PK_BSS_A20C         0x80B1A20Cu /* (bss, by use) */
#define PK_BSS_A210         0x80B1A210u /* (bss, by use) */
#define PK_BSS_A214         0x80B1A214u /* (bss, by use) */
#define PK_BSS_A218         0x80B1A218u /* (bss, by use) */
#define PK_BSS_A21C         0x80B1A21Cu /* (bss, by use) */
#define PK_BSS_A220         0x80B1A220u /* (bss, by use) */
#define PK_BSS_A230         0x80B1A230u /* (bss, by use) */
#define PK_BSS_A23C         0x80B1A23Cu /* (bss, by use) */
#define PK_BSS_A240         0x80B1A240u /* (bss, by use) */
#define PK_BSS_A244         0x80B1A244u /* (bss, by use) */
#define PK_BSS_A248         0x80B1A248u /* (bss, by use) */
#define PK_BSS_A24C         0x80B1A24Cu /* (bss, by use) */
#define PK_BSS_A250         0x80B1A250u /* (bss, by use) */
#define PK_BSS_A254         0x80B1A254u /* (bss, by use) */
#define PK_BSS_A258         0x80B1A258u /* (bss, by use) */
#define PK_BSS_A25C         0x80B1A25Cu /* (bss, by use) */
#define PK_BSS_A260         0x80B1A260u /* (bss, by use) */
#define PK_BSS_A270         0x80B1A270u /* (bss, by use) */
#define PK_BSS_A27C         0x80B1A27Cu /* (bss, by use) */
#define PK_BSS_A280         0x80B1A280u /* (bss, by use) */
#define PK_BSS_A284         0x80B1A284u /* (bss, by use) */
#define PK_BSS_A288         0x80B1A288u /* (bss, by use) */
#define PK_BSS_A28C         0x80B1A28Cu /* (bss, by use) */
#define PK_BSS_A290         0x80B1A290u /* (bss, by use) */
#define PK_BSS_A294         0x80B1A294u /* (bss, by use) */
#define PK_BSS_A298         0x80B1A298u /* (bss, by use) */
#define PK_BSS_A29C         0x80B1A29Cu /* (bss, by use) */
#define PK_BSS_A2A0         0x80B1A2A0u /* (bss, by use) */
#define PK_BSS_A2B0         0x80B1A2B0u /* (bss, by use) */
#define PK_BSS_A2BC         0x80B1A2BCu /* (bss, by use) */
#define PK_BSS_A2C0         0x80B1A2C0u /* (bss, by use) */
#define PK_BSS_A2C4         0x80B1A2C4u /* (bss, by use) */
#define PK_BSS_A2C8         0x80B1A2C8u /* (bss, by use) */
#define PK_BSS_A2CC         0x80B1A2CCu /* (bss, by use) */
#define PK_BSS_A2D0         0x80B1A2D0u /* (bss, by use) */
#define PK_BSS_A2D4         0x80B1A2D4u /* (bss, by use) */
#define PK_BSS_A2D8         0x80B1A2D8u /* (bss, by use) */
#define PK_BSS_A2DC         0x80B1A2DCu /* (bss, by use) */
#define PK_BSS_A2E0         0x80B1A2E0u /* (bss, by use) */
#define PK_BSS_A2F0         0x80B1A2F0u /* (bss, by use) */
#define PK_BSS_A2FC         0x80B1A2FCu /* (bss, by use) */
#define PK_BSS_A300         0x80B1A300u /* (bss, by use) */
#define PK_BSS_A304         0x80B1A304u /* (bss, by use) */
#define PK_BSS_A308         0x80B1A308u /* (bss, by use) */
#define PK_BSS_A30C         0x80B1A30Cu /* (bss, by use) */
#define PK_BSS_A310         0x80B1A310u /* (bss, by use) */
#define PK_BSS_A314         0x80B1A314u /* (bss, by use) */
#define PK_BSS_A318         0x80B1A318u /* (bss, by use) */
#define PK_BSS_A31C         0x80B1A31Cu /* (bss, by use) */
#define PK_BSS_A320         0x80B1A320u /* (bss, by use) */
#define PK_BSS_A330         0x80B1A330u /* (bss, by use) */
#define PK_BSS_A33C         0x80B1A33Cu /* (bss, by use) */
#define PK_BSS_A340         0x80B1A340u /* (bss, by use) */
#define PK_BSS_A344         0x80B1A344u /* (bss, by use) */
#define PK_BSS_A348         0x80B1A348u /* (bss, by use) */
#define PK_BSS_A34C         0x80B1A34Cu /* (bss, by use) */
#define PK_BSS_A350         0x80B1A350u /* (bss, by use) */
#define PK_BSS_A354         0x80B1A354u /* (bss, by use) */
#define PK_BSS_A358         0x80B1A358u /* (bss, by use) */
#define PK_BSS_A35C         0x80B1A35Cu /* (bss, by use) */
#define PK_BSS_A360         0x80B1A360u /* (bss, by use) */
#define PK_BSS_A370         0x80B1A370u /* (bss, by use) */
#define PK_BSS_A37C         0x80B1A37Cu /* (bss, by use) */
#define PK_BSS_A380         0x80B1A380u /* (bss, by use) */
#define PK_BSS_A384         0x80B1A384u /* (bss, by use) */
#define PK_BSS_A388         0x80B1A388u /* (bss, by use) */
#define PK_BSS_A38C         0x80B1A38Cu /* (bss, by use) */
#define PK_BSS_A390         0x80B1A390u /* (bss, by use) */
#define PK_BSS_A394         0x80B1A394u /* (bss, by use) */
#define PK_BSS_A398         0x80B1A398u /* (bss, by use) */
#define PK_BSS_A39C         0x80B1A39Cu /* (bss, by use) */
#define PK_BSS_A3A0         0x80B1A3A0u /* (bss, by use) */
#define PK_BSS_A3B0         0x80B1A3B0u /* (bss, by use) */
#define PK_BSS_A3BC         0x80B1A3BCu /* (bss, by use) */
#define PK_BSS_A3C0         0x80B1A3C0u /* (bss, by use) */
#define PK_BSS_A3C4         0x80B1A3C4u /* (bss, by use) */
#define PK_BSS_A3C8         0x80B1A3C8u /* (bss, by use) */
#define PK_BSS_A3CC         0x80B1A3CCu /* (bss, by use) */
#define PK_BSS_A3D0         0x80B1A3D0u /* (bss, by use) */
#define PK_BSS_A3D4         0x80B1A3D4u /* (bss, by use) */
#define PK_BSS_A3D8         0x80B1A3D8u /* (bss, by use) */
#define PK_BSS_A3DC         0x80B1A3DCu /* (bss, by use) */
#define PK_BSS_A3E0         0x80B1A3E0u /* (bss, by use) */
#define PK_BSS_A3EC         0x80B1A3ECu /* (bss, by use) */
#define PK_BSS_A3F8         0x80B1A3F8u /* (bss, by use) */
#define PK_BSS_A3FC         0x80B1A3FCu /* (bss, by use) */
#define PK_BSS_A400         0x80B1A400u /* (bss, by use) */
#define PK_BSS_A404         0x80B1A404u /* (bss, by use) */
#define PK_BSS_A408         0x80B1A408u /* (bss, by use) */
#define PK_BSS_A40C         0x80B1A40Cu /* (bss, by use) */
#define PK_BSS_A410         0x80B1A410u /* (bss, by use) */
#define PK_BSS_A414         0x80B1A414u /* (bss, by use) */
#define PK_BSS_A418         0x80B1A418u /* (bss, by use) */
#define PK_BSS_A41C         0x80B1A41Cu /* (bss, by use) */
#define PK_BSS_A420         0x80B1A420u /* (bss, by use) */
#define PK_BSS_A42C         0x80B1A42Cu /* (bss, by use) */
#define PK_BSS_A438         0x80B1A438u /* (bss, by use) */
#define PK_BSS_A43C         0x80B1A43Cu /* (bss, by use) */
#define PK_BSS_A440         0x80B1A440u /* (bss, by use) */
#define PK_BSS_A444         0x80B1A444u /* (bss, by use) */
#define PK_BSS_A448         0x80B1A448u /* (bss, by use) */
#define PK_BSS_A44C         0x80B1A44Cu /* (bss, by use) */
#define PK_BSS_A450         0x80B1A450u /* (bss, by use) */
#define PK_BSS_A454         0x80B1A454u /* (bss, by use) */
#define PK_BSS_A458         0x80B1A458u /* (bss, by use) */
#define PK_BSS_A45C         0x80B1A45Cu /* (bss, by use) */
#define PK_BSS_A460         0x80B1A460u /* (bss, by use) */
#define PK_BSS_A46C         0x80B1A46Cu /* (bss, by use) */
#define PK_BSS_A478         0x80B1A478u /* (bss, by use) */
#define PK_BSS_A47C         0x80B1A47Cu /* (bss, by use) */
#define PK_BSS_A480         0x80B1A480u /* (bss, by use) */
#define PK_BSS_A484         0x80B1A484u /* (bss, by use) */
#define PK_BSS_A488         0x80B1A488u /* (bss, by use) */
#define PK_BSS_A48C         0x80B1A48Cu /* (bss, by use) */
#define PK_BSS_A490         0x80B1A490u /* (bss, by use) */
#define PK_BSS_A494         0x80B1A494u /* (bss, by use) */
#define PK_BSS_A498         0x80B1A498u /* (bss, by use) */
#define PK_BSS_A49C         0x80B1A49Cu /* (bss, by use) */
#define PK_BSS_A4A0         0x80B1A4A0u /* (bss, by use) */
#define PK_BSS_A4AC         0x80B1A4ACu /* (bss, by use) */
#define PK_BSS_A4B8         0x80B1A4B8u /* (bss, by use) */
#define PK_BSS_A4BC         0x80B1A4BCu /* (bss, by use) */
#define PK_BSS_A4C0         0x80B1A4C0u /* (bss, by use) */
#define PK_BSS_A4C4         0x80B1A4C4u /* (bss, by use) */
#define PK_BSS_A4C8         0x80B1A4C8u /* (bss, by use) */
#define PK_BSS_A4CC         0x80B1A4CCu /* (bss, by use) */
#define PK_BSS_A4D0         0x80B1A4D0u /* (bss, by use) */
#define PK_BSS_A4D4         0x80B1A4D4u /* (bss, by use) */
#define PK_BSS_A4D8         0x80B1A4D8u /* (bss, by use) */
#define PK_BSS_A4DC         0x80B1A4DCu /* (bss, by use) */
#define PK_DATA_3670        0x80B03670u /* "g3d/pukupuku.brres" (data, by use) */
#define PK_DATA_3684        0x80B03684u /* "pukupuku" (data, by use) */
#define PK_DATA_3690        0x80B03690u /* "swim" (data, by use) */
#define PK_DATA_3698        0x80B03698u /* "g3d/pukupuku_toge.brres" (data, by use) */
#define PK_DATA_36B0        0x80B036B0u /* "pukupuku_toge" (data, by use) */
#define PK_DATA_3AE4        0x80B03AE4u /* (data, by use) */
#define PK_DATA_3AE8        0x80B03AE8u /* (data, by use) */
#define PK_DATA_3AEC        0x80B03AECu /* (data, by use) */
#define PK_DATA_3AF0        0x80B03AF0u /* (data, by use) */
#define PK_DATA_3AF4        0x80B03AF4u /* (data, by use) */
#define PK_DATA_3AF8        0x80B03AF8u /* (data, by use) */
#define PK_DATA_3AFC        0x80B03AFCu /* (data, by use) */
#define PK_DATA_3B00        0x80B03B00u /* (data, by use) */
#define PK_DATA_3B04        0x80B03B04u /* (data, by use) */
#define PK_DATA_3B08        0x80B03B08u /* (data, by use) */
#define PK_DATA_3B0C        0x80B03B0Cu /* (data, by use) */
#define PK_DATA_3B10        0x80B03B10u /* (data, by use) */
#define PK_DATA_3B14        0x80B03B14u /* (data, by use) */
#define PK_DATA_3B18        0x80B03B18u /* (data, by use) */
#define PK_DATA_3B1C        0x80B03B1Cu /* (data, by use) */
#define PK_DATA_3B20        0x80B03B20u /* (data, by use) */
#define PK_DATA_3B24        0x80B03B24u /* (data, by use) */
#define PK_DATA_3B28        0x80B03B28u /* (data, by use) */
#define PK_DATA_3B2C        0x80B03B2Cu /* (data, by use) */
#define PK_DATA_3B30        0x80B03B30u /* (data, by use) */
#define PK_DATA_3B34        0x80B03B34u /* (data, by use) */
#define PK_DATA_3B38        0x80B03B38u /* (data, by use) */
#define PK_DATA_3B3C        0x80B03B3Cu /* (data, by use) */
#define PK_DATA_3B40        0x80B03B40u /* (data, by use) */
#define PK_DATA_3B44        0x80B03B44u /* (data, by use) */
#define PK_DATA_3B48        0x80B03B48u /* (data, by use) */
#define PK_DATA_3B4C        0x80B03B4Cu /* (data, by use) */
#define PK_DATA_3B50        0x80B03B50u /* (data, by use) */
#define PK_DATA_3B54        0x80B03B54u /* (data, by use) */
#define PK_DATA_3B58        0x80B03B58u /* (data, by use) */
#define PK_DATA_3B5C        0x80B03B5Cu /* (data, by use) */
#define PK_DATA_3B60        0x80B03B60u /* (data, by use) */
#define PK_DATA_3B64        0x80B03B64u /* (data, by use) */
#define PK_DATA_3B68        0x80B03B68u /* (data, by use) */
#define PK_DATA_3B6C        0x80B03B6Cu /* (data, by use) */
#define PK_DATA_3B70        0x80B03B70u /* (data, by use) */
#define PK_DATA_3D48        0x80B03D48u /* (data, by use) */
#define PK_DATA_3D7C        0x80B03D7Cu /* (data, by use) */
#define PK_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define PK_PROFILE          0x80B03640u /* the profile EN_PUKUPUKU (id 159, its build first) and the unit's data after it */
#define PK_PTMF             0x80B03958u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define PK_RO_3B90          0x80AD3B90u /* 0xFFFFFFFF (rodata, by use) */
#define PK_RO_3BF0          0x80AD3BF0u /* 0x2AABD555 (rodata, by use) */
#define PK_RO_3BF4          0x80AD3BF4u /* 0x0400FC00 (rodata, by use) */
#define PK_RO_3BF8          0x80AD3BF8u /* 0.5f (rodata, by use) */
#define PK_RO_3C00          0x80AD3C00u /* 0.25f (rodata, by use) */
#define PK_RO_3C08          0x80AD3C08u /* 0.4f (rodata, by use) */
#define PK_RO_3C10          0x80AD3C10u /* 0.15f (rodata, by use) */
#define PK_RO_3C20          0x80AD3C20u /* 0.75f (rodata, by use) */
#define PK_RO_3C28          0x80AD3C28u /* 0.5f (rodata, by use) */
#define PK_RO_3C30          0x80AD3C30u /* 1f (rodata, by use) */
#define PK_RO_3C38          0x80AD3C38u /* u32 0 (rodata, by use) */
#define PK_RO_3C3C          0x80AD3C3Cu /* 16f (rodata, by use) */
#define PK_RO_3C40          0x80AD3C40u /* 32f (rodata, by use) */
#define PK_RO_3C44          0x80AD3C44u /* 32f (rodata, by use) */
#define PK_RO_3C48          0x80AD3C48u /* u32 0 (rodata, by use) */
#define PK_RO_3C4C          0x80AD3C4Cu /* 16f (rodata, by use) */
#define PK_RO_3C50          0x80AD3C50u /* 512f (rodata, by use) */
#define PK_RO_3C54          0x80AD3C54u /* 32f (rodata, by use) */
#define PK_RO_3C58          0x80AD3C58u /* u32 0 (rodata, by use) */
#define PK_RO_3C64          0x80AD3C64u /* u32 0 (rodata, by use) */
#define PK_RO_3C88          0x80AD3C88u /* u32 0 (rodata, by use) */
#define PK_RO_3CAC          0x80AD3CACu /* 0x00800068 (rodata, by use) */
#define PK_RO_3CB8          0x80AD3CB8u /* u32 0 (rodata, by use) */
#define PK_RO_3CBC          0x80AD3CBCu /* 3f (rodata, by use) */
#define PK_RO_3CC0          0x80AD3CC0u /* 2f (rodata, by use) */
#define PK_RO_3CC4          0x80AD3CC4u /* 1.5f (rodata, by use) */
#define PK_RO_3CC8          0x80AD3CC8u /* 1f (rodata, by use) */
#define PK_RO_3CCC          0x80AD3CCCu /* -0.25f (rodata, by use) */
#define PK_RO_3CD0          0x80AD3CD0u /* 0.25f (rodata, by use) */
#define PK_RO_3CD4          0x80AD3CD4u /* 16f (rodata, by use) */
#define PK_RO_3CD8          0x80AD3CD8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define PK_RO_3CE0          0x80AD3CE0u /* 0x009F00A1 (rodata, by use) */
#define PK_RO_3CE8          0x80AD3CE8u /* -4f (rodata, by use) */
#define PK_RO_3CEC          0x80AD3CECu /* -0.1875f (rodata, by use) */
#define PK_RO_3CF0          0x80AD3CF0u /* 0.5f (rodata, by use) */
#define PK_RO_3CF8          0x80AD3CF8u /* u32 0 (rodata, by use) */
#define PK_RO_3D18          0x80AD3D18u /* u32 0 (rodata, by use) */
#define PK_RO_3D1C          0x80AD3D1Cu /* u32 0 (rodata, by use) */
#define PK_RO_3D20          0x80AD3D20u /* u32 0 (rodata, by use) */
#define PK_RO_3D24          0x80AD3D24u /* u32 0 (rodata, by use) */
#define PK_RO_3D28          0x80AD3D28u /* 0x80357BF4 (rodata, by use) */
#define PK_RO_3D2C          0x80AD3D2Cu /* u32 0 (rodata, by use) */
#define PK_RO_3D30          0x80AD3D30u /* 0xFFFFFFFF (rodata, by use) */
#define PK_RO_3D34          0x80AD3D34u /* u32 0 (rodata, by use) */
#define PK_RO_3D38          0x80AD3D38u /* 5500f (rodata, by use) */
#define PK_RO_3D40          0x80AD3D40u /* u32 0 (rodata, by use) */
#define PK_RO_3D44          0x80AD3D44u /* u32 0 (rodata, by use) */
#define PK_RO_3D48          0x80AD3D48u /* u32 0 (rodata, by use) */
#define PK_RO_3D4C          0x80AD3D4Cu /* u32 0 (rodata, by use) */
#define PK_RO_3D50          0x80AD3D50u /* 0x80357BF4 (rodata, by use) */
#define PK_RO_3D58          0x80AD3D58u /* 0xFFFFFFFF (rodata, by use) */
#define PK_RO_3D5C          0x80AD3D5Cu /* u32 0 (rodata, by use) */
#define PK_RO_3D60          0x80AD3D60u /* 9f (rodata, by use) */
#define PK_RO_3D64          0x80AD3D64u /* 1.2f (rodata, by use) */
#define PK_RO_3D68          0x80AD3D68u /* 15.6f (rodata, by use) */
#define PK_RO_3D6C          0x80AD3D6Cu /* 1.8f (rodata, by use) */
#define PK_RO_3D70          0x80AD3D70u /* 10.4f (rodata, by use) */
#define PK_RO_3D74          0x80AD3D74u /* 0x0100FF00 (rodata, by use) */
#define PK_RO_3D7C          0x80AD3D7Cu /* 96f (rodata, by use) */
#define PK_RO_3D80          0x80AD3D80u /* 6f (rodata, by use) */
#define PK_RO_3D84          0x80AD3D84u /* 8f (rodata, by use) */
#define PK_RO_3D88          0x80AD3D88u /* 0.125f (rodata, by use) */
#define PK_RO_3D90          0x80AD3D90u /* -0.0625f (rodata, by use) */
#define PK_RO_3D98          0x80AD3D98u /* -0.25f (rodata, by use) */
#define PK_RO_3DA0          0x80AD3DA0u /* -0.109375f (rodata, by use) */
#define PK_RO_3DA8          0x80AD3DA8u /* -0.375f (rodata, by use) */
#define PK_RO_3DB0          0x80AD3DB0u /* -0.078125f (rodata, by use) */
#define PK_RO_3DB8          0x80AD3DB8u /* -0.0625f (rodata, by use) */
#define PK_RO_3DC0          0x80AD3DC0u /* 104f (rodata, by use) */
#define PK_RO_3DC8          0x80AD3DC8u /* 13f (rodata, by use) */
#define PK_RO_3DCC          0x80AD3DCCu /* 0.75f (rodata, by use) */
#define PK_RO_3DD0          0x80AD3DD0u /* 0.8f (rodata, by use) */
#define PK_RO_3DD4          0x80AD3DD4u /* 256f (rodata, by use) */
#define PK_RO_3DD8          0x80AD3DD8u /* 1f (rodata, by use) */
#define PK_RO_3DE0          0x80AD3DE0u /* 192f (rodata, by use) */
#define PK_RO_3DE8          0x80AD3DE8u /* 64f (rodata, by use) */
#define PK_RO_3DEC          0x80AD3DECu /* -64f (rodata, by use) */
#define PK_RO_3DF0          0x80AD3DF0u /* 88f (rodata, by use) */
#define PK_RO_3DF8          0x80AD3DF8u /* u32 0 (rodata, by use) */
#define PK_RO_3E00          0x80AD3E00u /* 0.03125f (rodata, by use) */
#define PK_RO_3E04          0x80AD3E04u /* 0.00390625f (rodata, by use) */
#define PK_RO_3E08          0x80AD3E08u /* -1f (rodata, by use) */
#define PK_RO_3E0C          0x80AD3E0Cu /* 0x0100FF00 (rodata, by use) */
#define PK_RO_3E10          0x80AD3E10u /* 2.5f (rodata, by use) */
#define PK_RO_3E18          0x80AD3E18u /* 0.5f (rodata, by use) */
#define PK_RO_3E20          0x80AD3E20u /* 0x1000F000 (rodata, by use) */
#define PK_RO_3E24          0x80AD3E24u /* 0x0C00F400 (rodata, by use) */
#define PK_STR_DIEFALL      0x80B03CD4u /* "daEnPuku_c::StateID_DieFall" */
#define PK_STR_DIEOTHER     0x80B03CF0u /* "daEnPuku_c::StateID_DieOther" */
#define PK_STR_EATOUT       0x80B03D10u /* "daEnPuku_c::StateID_EatOut" */
#define PK_STR_ESCAPESWIM   0x80B03CB4u /* "daEnPuku_c::StateID_EscapeSwim" */
#define PK_STR_HELLSRCRETURN 0x80B03BD0u /* "daEnPuku_c::StateID_HellSrcReturn" */
#define PK_STR_HELLSRCSWIM  0x80B03BB0u /* "daEnPuku_c::StateID_HellSrcSwim" */
#define PK_STR_ICE          0x80B03D30u /* "daEnPuku_c::StateID_Ice" */
#define PK_STR_LRSRCSWIM    0x80B03C94u /* "daEnPuku_c::StateID_LrSrcSwim" */
#define PK_STR_LRSWIM       0x80B03C58u /* "daEnPuku_c::StateID_LrSwim" */
#define PK_STR_LRTURNSWIM   0x80B03C74u /* "daEnPuku_c::StateID_LrTurnSwim" */
#define PK_STR_REVERSESRCSWIM 0x80B03BF4u /* "daEnPuku_c::StateID_ReverseSrcSwim" */
#define PK_STR_SRCSWIM      0x80B03B90u /* "daEnPuku_c::StateID_SrcSwim" */
#define PK_STR_SWIM         0x80B03B74u /* "daEnPuku_c::StateID_Swim" */
#define PK_STR_WATERMOVE    0x80B03C38u /* "daEnPuku_c::StateID_WaterMove" */
#define PK_STR_WATERWAIT    0x80B03C18u /* "daEnPuku_c::StateID_WaterWait" */
#define PK_VTABLE           0x80B036C0u /* daEnPuku_c's vtable */
#define PM_BSS_9DB8         0x80B19DB8u /* (bss, by use) */
#define PM_BSS_9DC8         0x80B19DC8u /* (bss, by use) */
#define PM_BSS_9DD4         0x80B19DD4u /* (bss, by use) */
#define PM_BSS_9DD8         0x80B19DD8u /* (bss, by use) */
#define PM_BSS_9DDC         0x80B19DDCu /* (bss, by use) */
#define PM_BSS_9DE0         0x80B19DE0u /* (bss, by use) */
#define PM_BSS_9DE4         0x80B19DE4u /* (bss, by use) */
#define PM_BSS_9DE8         0x80B19DE8u /* (bss, by use) */
#define PM_BSS_9DEC         0x80B19DECu /* (bss, by use) */
#define PM_BSS_9DF0         0x80B19DF0u /* (bss, by use) */
#define PM_BSS_9DF4         0x80B19DF4u /* (bss, by use) */
#define PM_BSS_9DF8         0x80B19DF8u /* (bss, by use) */
#define PM_BSS_9DFC         0x80B19DFCu /* (bss, by use) */
#define PM_BSS_9E00         0x80B19E00u /* (bss, by use) */
#define PM_BSS_9E04         0x80B19E04u /* (bss, by use) */
#define PM_BSS_9E08         0x80B19E08u /* (bss, by use) */
#define PM_BSS_9E0C         0x80B19E0Cu /* (bss, by use) */
#define PM_BSS_9E10         0x80B19E10u /* (bss, by use) */
#define PM_BSS_9E14         0x80B19E14u /* (bss, by use) */
#define PM_BSS_9E18         0x80B19E18u /* (bss, by use) */
#define PM_BSS_9E1C         0x80B19E1Cu /* (bss, by use) */
#define PM_DATA_27A0        0x80B027A0u /* (data, by use) */
#define PM_DATA_27D8        0x80B027D8u /* (data, by use) */
#define PM_DATA_27E0        0x80B027E0u /* (data, by use) */
#define PM_DATA_27E8        0x80B027E8u /* "wait" (data, by use) */
#define PM_DATA_2808        0x80B02808u /* (data, by use) */
#define PM_DATA_2814        0x80B02814u /* "Wm_en_patametsweat" (data, by use) */
#define PM_DATA_2B00        0x80B02B00u /* (data, by use) */
#define PM_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define PM_PROFILE          0x80B02770u /* the profile EN_PATAMET (id 540, its build first) and the unit's data after it */
#define PM_PTMF             0x80B02AC0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define PM_RO_38C0          0x80AD38C0u /* 0xFFFFFFFF (rodata, by use) */
#define PM_RO_3910          0x80AD3910u /* 0x07440000 (rodata, by use) */
#define PM_RO_3914          0x80AD3914u /* 8f (rodata, by use) */
#define PM_RO_3918          0x80AD3918u /* 8f (rodata, by use) */
#define PM_RO_391C          0x80AD391Cu /* u32 0 (rodata, by use) */
#define PM_RO_3940          0x80AD3940u /* u32 0 (rodata, by use) */
#define PM_RO_3964          0x80AD3964u /* u32 0 (rodata, by use) */
#define PM_RO_3988          0x80AD3988u /* 2.01172f (rodata, by use) */
#define PM_RO_398C          0x80AD398Cu /* 10f (rodata, by use) */
#define PM_RO_3990          0x80AD3990u /* 1.5f (rodata, by use) */
#define PM_RO_3994          0x80AD3994u /* 40f (rodata, by use) */
#define PM_RO_3998          0x80AD3998u /* 1f (rodata, by use) */
#define PM_RO_399C          0x80AD399Cu /* 0.25f (rodata, by use) */
#define PM_RO_39A0          0x80AD39A0u /* u32 0 (rodata, by use) */
#define PM_RO_39A4          0x80AD39A4u /* -19.5f (rodata, by use) */
#define PM_RO_39A8          0x80AD39A8u /* 18f (rodata, by use) */
#define PM_RO_39AC          0x80AD39ACu /* 19.5f (rodata, by use) */
#define PM_RO_39B0          0x80AD39B0u /* -44f (rodata, by use) */
#define PM_RO_39B4          0x80AD39B4u /* -24f (rodata, by use) */
#define PM_RO_39B8          0x80AD39B8u /* 68f (rodata, by use) */
#define PM_RO_39BC          0x80AD39BCu /* 24f (rodata, by use) */
#define PM_RO_39C0          0x80AD39C0u /* 44f (rodata, by use) */
#define PM_RO_39C8          0x80AD39C8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define PM_RO_39D0          0x80AD39D0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define PM_RO_39D8          0x80AD39D8u /* u32 0 (rodata, by use) */
#define PM_RO_39E4          0x80AD39E4u /* 2f (rodata, by use) */
#define PM_RO_39E8          0x80AD39E8u /* 0x01020408 (rodata, by use) */
#define PM_RO_39EC          0x80AD39ECu /* -1.875f (rodata, by use) */
#define PM_RO_39F0          0x80AD39F0u /* -1.5f (rodata, by use) */
#define PM_RO_39F4          0x80AD39F4u /* -0.5f (rodata, by use) */
#define PM_RO_39F8          0x80AD39F8u /* -1.25f (rodata, by use) */
#define PM_RO_39FC          0x80AD39FCu /* -1f (rodata, by use) */
#define PM_RO_3A00          0x80AD3A00u /* 0.0625f (rodata, by use) */
#define PM_RO_3A04          0x80AD3A04u /* -0.0625f (rodata, by use) */
#define PM_RO_3A08          0x80AD3A08u /* 0.5f (rodata, by use) */
#define PM_STR_MOVE         0x80B02AE4u /* "daEnPataMet_c::StateID_Move" */
#define PM_VTABLE           0x80B02828u /* daEnPataMet_c's vtable */
#define POC_BSS_99A0        0x80B199A0u /* (bss, by use) */
#define POC_BSS_99B0        0x80B199B0u /* (bss, by use) */
#define POC_BSS_99BC        0x80B199BCu /* (bss, by use) */
#define POC_BSS_99C0        0x80B199C0u /* (bss, by use) */
#define POC_BSS_99C4        0x80B199C4u /* (bss, by use) */
#define POC_BSS_99C8        0x80B199C8u /* (bss, by use) */
#define POC_BSS_99CC        0x80B199CCu /* (bss, by use) */
#define POC_BSS_99D0        0x80B199D0u /* (bss, by use) */
#define POC_BSS_99D4        0x80B199D4u /* (bss, by use) */
#define POC_BSS_99D8        0x80B199D8u /* (bss, by use) */
#define POC_BSS_99DC        0x80B199DCu /* (bss, by use) */
#define POC_BSS_99E0        0x80B199E0u /* (bss, by use) */
#define POC_BSS_99F0        0x80B199F0u /* (bss, by use) */
#define POC_BSS_99FC        0x80B199FCu /* (bss, by use) */
#define POC_BSS_9A00        0x80B19A00u /* (bss, by use) */
#define POC_BSS_9A04        0x80B19A04u /* (bss, by use) */
#define POC_BSS_9A08        0x80B19A08u /* (bss, by use) */
#define POC_BSS_9A0C        0x80B19A0Cu /* (bss, by use) */
#define POC_BSS_9A10        0x80B19A10u /* (bss, by use) */
#define POC_BSS_9A14        0x80B19A14u /* (bss, by use) */
#define POC_BSS_9A18        0x80B19A18u /* (bss, by use) */
#define POC_BSS_9A1C        0x80B19A1Cu /* (bss, by use) */
#define POC_BSS_9A20        0x80B19A20u /* (bss, by use) */
#define POC_BSS_9A30        0x80B19A30u /* (bss, by use) */
#define POC_BSS_9A3C        0x80B19A3Cu /* (bss, by use) */
#define POC_BSS_9A40        0x80B19A40u /* (bss, by use) */
#define POC_BSS_9A44        0x80B19A44u /* (bss, by use) */
#define POC_BSS_9A48        0x80B19A48u /* (bss, by use) */
#define POC_BSS_9A4C        0x80B19A4Cu /* (bss, by use) */
#define POC_BSS_9A50        0x80B19A50u /* (bss, by use) */
#define POC_BSS_9A54        0x80B19A54u /* (bss, by use) */
#define POC_BSS_9A58        0x80B19A58u /* (bss, by use) */
#define POC_BSS_9A5C        0x80B19A5Cu /* (bss, by use) */
#define POC_BSS_9A60        0x80B19A60u /* (bss, by use) */
#define POC_BSS_9A68        0x80B19A68u /* (bss, by use) */
#define POC_BSS_9A6C        0x80B19A6Cu /* (bss, by use) */
#define POC_BSS_9A70        0x80B19A70u /* (bss, by use) */
#define POC_BSS_9A74        0x80B19A74u /* (bss, by use) */
#define POC_BSS_9AC8        0x80B19AC8u /* (bss, by use) */
#define POC_DATA_0EFC       0x80B00EFCu /* (data, by use) */
#define POC_DATA_0F08       0x80B00F08u /* (data, by use) */
#define POC_DATA_0F14       0x80B00F14u /* (data, by use) */
#define POC_DATA_1298       0x80B01298u /* (data, by use) */
#define POC_PROFILE         0x80B00EF0u /* the profile EN_PAIR_OBJ_CHILD (id 449, its build first) and the unit's data after it */
#define POC_PTMF            0x80B011B8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define POC_RO_3728         0x80AD3728u /* u32 0 (rodata, by use) */
#define POC_RO_372C         0x80AD372Cu /* 0.5f (rodata, by use) */
#define POC_RO_3730         0x80AD3730u /* 128f (rodata, by use) */
#define POC_RO_3734         0x80AD3734u /* -128f (rodata, by use) */
#define POC_RO_3738         0x80AD3738u /* 768f (rodata, by use) */
#define POC_RO_373C         0x80AD373Cu /* 32f (rodata, by use) */
#define POC_RO_3740         0x80AD3740u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define POC_RO_3748         0x80AD3748u /* -16f (rodata, by use) */
#define POC_RO_374C         0x80AD374Cu /* 16f (rodata, by use) */
#define POC_RO_3750         0x80AD3750u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define POC_RO_3758         0x80AD3758u /* 256f (rodata, by use) */
#define POC_RO_375C         0x80AD375Cu /* 80f (rodata, by use) */
#define POC_STR_MOVE        0x80B01250u /* "daEnPairObjChild_c::StateID_Move" */
#define POC_STR_SEARCHPARENT 0x80B01224u /* "daEnPairObjChild_c::StateID_Searchparent" */
#define POC_STR_VANISH      0x80B01274u /* "daEnPairObjChild_c::StateID_Vanish" */
#define POC_VTABLE          0x80B00F20u /* daEnPairObjChild_c's vtable */
#define POL_BSS_9F20        0x80B19F20u /* (bss, by use) */
#define POL_BSS_9F30        0x80B19F30u /* (bss, by use) */
#define POL_BSS_9F3C        0x80B19F3Cu /* (bss, by use) */
#define POL_BSS_9F40        0x80B19F40u /* (bss, by use) */
#define POL_BSS_9F44        0x80B19F44u /* (bss, by use) */
#define POL_BSS_9F48        0x80B19F48u /* (bss, by use) */
#define POL_BSS_9F4C        0x80B19F4Cu /* (bss, by use) */
#define POL_BSS_9F50        0x80B19F50u /* (bss, by use) */
#define POL_BSS_9F54        0x80B19F54u /* (bss, by use) */
#define POL_BSS_9F58        0x80B19F58u /* (bss, by use) */
#define POL_BSS_9F5C        0x80B19F5Cu /* (bss, by use) */
#define POL_BSS_9F60        0x80B19F60u /* (bss, by use) */
#define POL_BSS_9F70        0x80B19F70u /* (bss, by use) */
#define POL_BSS_9F7C        0x80B19F7Cu /* (bss, by use) */
#define POL_BSS_9F80        0x80B19F80u /* (bss, by use) */
#define POL_BSS_9F84        0x80B19F84u /* (bss, by use) */
#define POL_BSS_9F88        0x80B19F88u /* (bss, by use) */
#define POL_BSS_9F8C        0x80B19F8Cu /* (bss, by use) */
#define POL_BSS_9F90        0x80B19F90u /* (bss, by use) */
#define POL_BSS_9F94        0x80B19F94u /* (bss, by use) */
#define POL_BSS_9F98        0x80B19F98u /* (bss, by use) */
#define POL_BSS_9F9C        0x80B19F9Cu /* (bss, by use) */
#define POL_BSS_9FA0        0x80B19FA0u /* (bss, by use) */
#define POL_BSS_9FB0        0x80B19FB0u /* (bss, by use) */
#define POL_BSS_9FBC        0x80B19FBCu /* (bss, by use) */
#define POL_BSS_9FC0        0x80B19FC0u /* (bss, by use) */
#define POL_BSS_9FC4        0x80B19FC4u /* (bss, by use) */
#define POL_BSS_9FC8        0x80B19FC8u /* (bss, by use) */
#define POL_BSS_9FCC        0x80B19FCCu /* (bss, by use) */
#define POL_BSS_9FD0        0x80B19FD0u /* (bss, by use) */
#define POL_BSS_9FD4        0x80B19FD4u /* (bss, by use) */
#define POL_BSS_9FD8        0x80B19FD8u /* (bss, by use) */
#define POL_BSS_9FDC        0x80B19FDCu /* (bss, by use) */
#define POL_BSS_9FE0        0x80B19FE0u /* (bss, by use) */
#define POL_BSS_9FF0        0x80B19FF0u /* (bss, by use) */
#define POL_BSS_9FFC        0x80B19FFCu /* (bss, by use) */
#define POL_BSS_A000        0x80B1A000u /* (bss, by use) */
#define POL_BSS_A004        0x80B1A004u /* (bss, by use) */
#define POL_BSS_A008        0x80B1A008u /* (bss, by use) */
#define POL_BSS_A00C        0x80B1A00Cu /* (bss, by use) */
#define POL_BSS_A010        0x80B1A010u /* (bss, by use) */
#define POL_BSS_A014        0x80B1A014u /* (bss, by use) */
#define POL_BSS_A018        0x80B1A018u /* (bss, by use) */
#define POL_BSS_A01C        0x80B1A01Cu /* (bss, by use) */
#define POL_BSS_A020        0x80B1A020u /* (bss, by use) */
#define POL_BSS_A030        0x80B1A030u /* (bss, by use) */
#define POL_BSS_A03C        0x80B1A03Cu /* (bss, by use) */
#define POL_BSS_A040        0x80B1A040u /* (bss, by use) */
#define POL_BSS_A044        0x80B1A044u /* (bss, by use) */
#define POL_BSS_A048        0x80B1A048u /* (bss, by use) */
#define POL_BSS_A04C        0x80B1A04Cu /* (bss, by use) */
#define POL_BSS_A050        0x80B1A050u /* (bss, by use) */
#define POL_BSS_A054        0x80B1A054u /* (bss, by use) */
#define POL_BSS_A058        0x80B1A058u /* (bss, by use) */
#define POL_BSS_A05C        0x80B1A05Cu /* (bss, by use) */
#define POL_BSS_A060        0x80B1A060u /* (bss, by use) */
#define POL_BSS_A070        0x80B1A070u /* (bss, by use) */
#define POL_BSS_A07C        0x80B1A07Cu /* (bss, by use) */
#define POL_BSS_A080        0x80B1A080u /* (bss, by use) */
#define POL_BSS_A084        0x80B1A084u /* (bss, by use) */
#define POL_BSS_A088        0x80B1A088u /* (bss, by use) */
#define POL_BSS_A08C        0x80B1A08Cu /* (bss, by use) */
#define POL_BSS_A090        0x80B1A090u /* (bss, by use) */
#define POL_BSS_A094        0x80B1A094u /* (bss, by use) */
#define POL_BSS_A098        0x80B1A098u /* (bss, by use) */
#define POL_BSS_A09C        0x80B1A09Cu /* (bss, by use) */
#define POL_BSS_A0A0        0x80B1A0A0u /* (bss, by use) */
#define POL_BSS_A0B0        0x80B1A0B0u /* (bss, by use) */
#define POL_BSS_A0BC        0x80B1A0BCu /* (bss, by use) */
#define POL_BSS_A0C0        0x80B1A0C0u /* (bss, by use) */
#define POL_BSS_A0C4        0x80B1A0C4u /* (bss, by use) */
#define POL_BSS_A0C8        0x80B1A0C8u /* (bss, by use) */
#define POL_BSS_A0CC        0x80B1A0CCu /* (bss, by use) */
#define POL_BSS_A0D0        0x80B1A0D0u /* (bss, by use) */
#define POL_BSS_A0D4        0x80B1A0D4u /* (bss, by use) */
#define POL_BSS_A0D8        0x80B1A0D8u /* (bss, by use) */
#define POL_BSS_A0DC        0x80B1A0DCu /* (bss, by use) */
#define POL_BSS_A0E0        0x80B1A0E0u /* (bss, by use) */
#define POL_BSS_A0F0        0x80B1A0F0u /* (bss, by use) */
#define POL_BSS_A0FC        0x80B1A0FCu /* (bss, by use) */
#define POL_BSS_A100        0x80B1A100u /* (bss, by use) */
#define POL_BSS_A104        0x80B1A104u /* (bss, by use) */
#define POL_BSS_A108        0x80B1A108u /* (bss, by use) */
#define POL_BSS_A10C        0x80B1A10Cu /* (bss, by use) */
#define POL_BSS_A110        0x80B1A110u /* (bss, by use) */
#define POL_BSS_A114        0x80B1A114u /* (bss, by use) */
#define POL_BSS_A118        0x80B1A118u /* (bss, by use) */
#define POL_BSS_A11C        0x80B1A11Cu /* (bss, by use) */
#define POL_DATA_30C0       0x80B030C0u /* (data, by use) */
#define POL_DATA_30C8       0x80B030C8u /* (data, by use) */
#define POL_DATA_30F8       0x80B030F8u /* (data, by use) */
#define POL_DATA_3100       0x80B03100u /* (data, by use) */
#define POL_DATA_3108       0x80B03108u /* "g3d/poltergeist.brres" (data, by use) */
#define POL_DATA_3120       0x80B03120u /* "poltergeist" (data, by use) */
#define POL_DATA_312C       0x80B0312Cu /* "pol_light" (data, by use) */
#define POL_DATA_3138       0x80B03138u /* "pol_light_st" (data, by use) */
#define POL_DATA_360C       0x80B0360Cu /* (data, by use) */
#define POL_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define POL_PROFILE         0x80B03090u /* the profile EN_POLTER (id 338, its build first) and the unit's data after it */
#define POL_PTMF            0x80B033E0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define POL_RO_3AA8         0x80AD3AA8u /* 0xFFFFFFFF (rodata, by use) */
#define POL_RO_3AC4         0x80AD3AC4u /* 48f (rodata, by use) */
#define POL_RO_3AC8         0x80AD3AC8u /* 48f (rodata, by use) */
#define POL_RO_3AE4         0x80AD3AE4u /* 200f (rodata, by use) */
#define POL_RO_3AE8         0x80AD3AE8u /* 40f (rodata, by use) */
#define POL_RO_3AEC         0x80AD3AECu /* 1f (rodata, by use) */
#define POL_RO_3AF0         0x80AD3AF0u /* u32 0 (rodata, by use) */
#define POL_RO_3AFC         0x80AD3AFCu /* u32 0 (rodata, by use) */
#define POL_RO_3B08         0x80AD3B08u /* u32 0 (rodata, by use) */
#define POL_RO_3B2C         0x80AD3B2Cu /* u32 0 (rodata, by use) */
#define POL_RO_3B50         0x80AD3B50u /* 1f (rodata, by use) */
#define POL_RO_3B54         0x80AD3B54u /* 8f (rodata, by use) */
#define POL_RO_3B58         0x80AD3B58u /* 32f (rodata, by use) */
#define POL_RO_3B5C         0x80AD3B5Cu /* 3f (rodata, by use) */
#define POL_RO_3B64         0x80AD3B64u /* u32 0 (rodata, by use) */
#define POL_RO_3B68         0x80AD3B68u /* 0.00390625f (rodata, by use) */
#define POL_RO_3B6C         0x80AD3B6Cu /* 128f (rodata, by use) */
#define POL_RO_3B70         0x80AD3B70u /* 0.5f (rodata, by use) */
#define POL_RO_3B74         0x80AD3B74u /* 16f (rodata, by use) */
#define POL_RO_3B78         0x80AD3B78u /* 20f (rodata, by use) */
#define POL_RO_3B7C         0x80AD3B7Cu /* 0.3f (rodata, by use) */
#define POL_RO_3B80         0x80AD3B80u /* 30f (rodata, by use) */
#define POL_RO_3B84         0x80AD3B84u /* 3.5f (rodata, by use) */
#define POL_STR_BLOCKUPWAIT 0x80B035A4u /* "daEnPolter_c::StateID_BlockUpWait" */
#define POL_STR_SEARCHMOVE  0x80B035E8u /* "daEnPolter_c::StateID_SearchMove" */
#define POL_STR_STANDANGLERESET 0x80B0355Cu /* "daEnPolter_c::StateID_StandAngleReset" */
#define POL_STR_UPMOVE      0x80B0353Cu /* "daEnPolter_c::StateID_UpMove" */
#define POL_STR_UPSWING     0x80B03584u /* "daEnPolter_c::StateID_UpSwing" */
#define POL_STR_UPWAIT      0x80B035C8u /* "daEnPolter_c::StateID_UpWait" */
#define POL_STR_WAIT        0x80B03500u /* "daEnPolter_c::StateID_Wait" */
#define POL_STR_WAITTIME    0x80B0351Cu /* "daEnPolter_c::StateID_WaitTime" */
#define POL_VTABLE          0x80B03148u /* daEnPolter_c's vtable */
#define POP_BSS_9A78        0x80B19A78u /* (bss, by use) */
#define POP_BSS_9A88        0x80B19A88u /* (bss, by use) */
#define POP_BSS_9A94        0x80B19A94u /* (bss, by use) */
#define POP_BSS_9A98        0x80B19A98u /* (bss, by use) */
#define POP_BSS_9A9C        0x80B19A9Cu /* (bss, by use) */
#define POP_BSS_9AA0        0x80B19AA0u /* (bss, by use) */
#define POP_BSS_9AA4        0x80B19AA4u /* (bss, by use) */
#define POP_BSS_9AA8        0x80B19AA8u /* (bss, by use) */
#define POP_BSS_9AAC        0x80B19AACu /* (bss, by use) */
#define POP_BSS_9AB0        0x80B19AB0u /* (bss, by use) */
#define POP_BSS_9AB4        0x80B19AB4u /* (bss, by use) */
#define POP_BSS_9AB8        0x80B19AB8u /* (bss, by use) */
#define POP_BSS_9AC8        0x80B19AC8u /* (bss, by use) */
#define POP_BSS_9AD4        0x80B19AD4u /* (bss, by use) */
#define POP_BSS_9AD8        0x80B19AD8u /* (bss, by use) */
#define POP_BSS_9ADC        0x80B19ADCu /* (bss, by use) */
#define POP_BSS_9AE0        0x80B19AE0u /* (bss, by use) */
#define POP_BSS_9AE4        0x80B19AE4u /* (bss, by use) */
#define POP_BSS_9AE8        0x80B19AE8u /* (bss, by use) */
#define POP_BSS_9AEC        0x80B19AECu /* (bss, by use) */
#define POP_BSS_9AF0        0x80B19AF0u /* (bss, by use) */
#define POP_BSS_9AF4        0x80B19AF4u /* (bss, by use) */
#define POP_BSS_9AF8        0x80B19AF8u /* (bss, by use) */
#define POP_BSS_9B08        0x80B19B08u /* (bss, by use) */
#define POP_BSS_9B14        0x80B19B14u /* (bss, by use) */
#define POP_BSS_9B18        0x80B19B18u /* (bss, by use) */
#define POP_BSS_9B1C        0x80B19B1Cu /* (bss, by use) */
#define POP_BSS_9B20        0x80B19B20u /* (bss, by use) */
#define POP_BSS_9B24        0x80B19B24u /* (bss, by use) */
#define POP_BSS_9B28        0x80B19B28u /* (bss, by use) */
#define POP_BSS_9B2C        0x80B19B2Cu /* (bss, by use) */
#define POP_BSS_9B30        0x80B19B30u /* (bss, by use) */
#define POP_BSS_9B34        0x80B19B34u /* (bss, by use) */
#define POP_BSS_9B38        0x80B19B38u /* (bss, by use) */
#define POP_BSS_9B48        0x80B19B48u /* (bss, by use) */
#define POP_BSS_9B54        0x80B19B54u /* (bss, by use) */
#define POP_BSS_9B58        0x80B19B58u /* (bss, by use) */
#define POP_BSS_9B5C        0x80B19B5Cu /* (bss, by use) */
#define POP_BSS_9B60        0x80B19B60u /* (bss, by use) */
#define POP_BSS_9B64        0x80B19B64u /* (bss, by use) */
#define POP_BSS_9B68        0x80B19B68u /* (bss, by use) */
#define POP_BSS_9B6C        0x80B19B6Cu /* (bss, by use) */
#define POP_BSS_9B70        0x80B19B70u /* (bss, by use) */
#define POP_BSS_9B74        0x80B19B74u /* (bss, by use) */
#define POP_DATA_1A48       0x80B01A48u /* (data, by use) */
#define POP_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define POP_DATA_A268       0x80AFA268u /* (data, by use) */
#define POP_DATA_A298       0x80AFA298u /* (data, by use) */
#define POP_DATA_A2C8       0x80AFA2C8u /* (data, by use) */
#define POP_DATA_A2E0       0x80AFA2E0u /* (data, by use) */
#define POP_PROFILE         0x80B01578u /* the profile EN_PAIR_OBJ_PARENT (id 448, its build first) and the unit's data after it */
#define POP_PTMF            0x80B01918u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define POP_RO_3760         0x80AD3760u /* u32 0 (rodata, by use) */
#define POP_STR_MOVEFOREVER 0x80B019F0u /* "daEnPairObjParent_c::StateID_MoveForever" */
#define POP_STR_MOVENORMAL  0x80B01A20u /* "daEnPairObjParent_c::StateID_MoveNormal" */
#define POP_STR_STILL       0x80B019A8u /* "daEnPairObjParent_c::StateID_Still" */
#define POP_STR_VANISH      0x80B019CCu /* "daEnPairObjParent_c::StateID_Vanish" */
#define POP_VTABLE          0x80B01588u /* daEnPairObjParent_c's vtable */
#define POT_VTABLE          0x80B012E0u /* daEnPairObjChildToride_c's vtable */
#define PP_BSS_9310         0x80B19310u /* (bss, by use) */
#define PP_BSS_9350         0x80B19350u /* (bss, by use) */
#define PP_BSS_9E20         0x80B19E20u /* (bss, by use) */
#define PP_BSS_9E30         0x80B19E30u /* (bss, by use) */
#define PP_BSS_9E3C         0x80B19E3Cu /* (bss, by use) */
#define PP_BSS_9E40         0x80B19E40u /* (bss, by use) */
#define PP_BSS_9E44         0x80B19E44u /* (bss, by use) */
#define PP_BSS_9E48         0x80B19E48u /* (bss, by use) */
#define PP_BSS_9E4C         0x80B19E4Cu /* (bss, by use) */
#define PP_BSS_9E50         0x80B19E50u /* (bss, by use) */
#define PP_BSS_9E54         0x80B19E54u /* (bss, by use) */
#define PP_BSS_9E58         0x80B19E58u /* (bss, by use) */
#define PP_BSS_9E5C         0x80B19E5Cu /* (bss, by use) */
#define PP_BSS_9E60         0x80B19E60u /* (bss, by use) */
#define PP_BSS_9E70         0x80B19E70u /* (bss, by use) */
#define PP_BSS_9E7C         0x80B19E7Cu /* (bss, by use) */
#define PP_BSS_9E80         0x80B19E80u /* (bss, by use) */
#define PP_BSS_9E84         0x80B19E84u /* (bss, by use) */
#define PP_BSS_9E88         0x80B19E88u /* (bss, by use) */
#define PP_BSS_9E8C         0x80B19E8Cu /* (bss, by use) */
#define PP_BSS_9E90         0x80B19E90u /* (bss, by use) */
#define PP_BSS_9E94         0x80B19E94u /* (bss, by use) */
#define PP_BSS_9E98         0x80B19E98u /* (bss, by use) */
#define PP_BSS_9E9C         0x80B19E9Cu /* (bss, by use) */
#define PP_BSS_9EA0         0x80B19EA0u /* (bss, by use) */
#define PP_BSS_9EB0         0x80B19EB0u /* (bss, by use) */
#define PP_BSS_9EBC         0x80B19EBCu /* (bss, by use) */
#define PP_BSS_9EC0         0x80B19EC0u /* (bss, by use) */
#define PP_BSS_9EC4         0x80B19EC4u /* (bss, by use) */
#define PP_BSS_9EC8         0x80B19EC8u /* (bss, by use) */
#define PP_BSS_9ECC         0x80B19ECCu /* (bss, by use) */
#define PP_BSS_9ED0         0x80B19ED0u /* (bss, by use) */
#define PP_BSS_9ED4         0x80B19ED4u /* (bss, by use) */
#define PP_BSS_9ED8         0x80B19ED8u /* (bss, by use) */
#define PP_BSS_9EDC         0x80B19EDCu /* (bss, by use) */
#define PP_BSS_9EE0         0x80B19EE0u /* (bss, by use) */
#define PP_BSS_9EF0         0x80B19EF0u /* (bss, by use) */
#define PP_BSS_9EFC         0x80B19EFCu /* (bss, by use) */
#define PP_BSS_9F00         0x80B19F00u /* (bss, by use) */
#define PP_BSS_9F04         0x80B19F04u /* (bss, by use) */
#define PP_BSS_9F08         0x80B19F08u /* (bss, by use) */
#define PP_BSS_9F0C         0x80B19F0Cu /* (bss, by use) */
#define PP_BSS_9F10         0x80B19F10u /* (bss, by use) */
#define PP_BSS_9F14         0x80B19F14u /* (bss, by use) */
#define PP_BSS_9F18         0x80B19F18u /* (bss, by use) */
#define PP_BSS_9F1C         0x80B19F1Cu /* (bss, by use) */
#define PP_DATA_2B44        0x80B02B44u /* "g3d/wing.brres" (data, by use) */
#define PP_DATA_2B54        0x80B02B54u /* "wing" (data, by use) */
#define PP_DATA_2B5C        0x80B02B5Cu /* "wing_pata" (data, by use) */
#define PP_DATA_2B68        0x80B02B68u /* "skl_root_shell" (data, by use) */
#define PP_DATA_2B78        0x80B02B78u /* "walkA" (data, by use) */
#define PP_DATA_2BA0        0x80B02BA0u /* (data, by use) */
#define PP_DATA_2BAC        0x80B02BACu /* "flyA" (data, by use) */
#define PP_DATA_301C        0x80B0301Cu /* (data, by use) */
#define PP_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define PP_DATA_DDEC        0x80AFDDECu /* (data, by use) */
#define PP_DATA_E120        0x80AFE120u /* (data, by use) */
#define PP_PROFILE          0x80B02B38u /* the profile EN_PATAPATA (id 55, its build first) and the unit's data after it */
#define PP_PTMF             0x80B02F18u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define PP_RO_34FC          0x80AD34FCu /* 2.01172f (rodata, by use) */
#define PP_RO_3A30          0x80AD3A30u /* u32 1 (rodata, by use) */
#define PP_RO_3A40          0x80AD3A40u /* 1f (rodata, by use) */
#define PP_RO_3A44          0x80AD3A44u /* -1f (rodata, by use) */
#define PP_RO_3A48          0x80AD3A48u /* 0x0400FC00 (rodata, by use) */
#define PP_RO_3A60          0x80AD3A60u /* 9f (rodata, by use) */
#define PP_RO_3A64          0x80AD3A64u /* 16f (rodata, by use) */
#define PP_RO_3A68          0x80AD3A68u /* 8f (rodata, by use) */
#define PP_RO_3A70          0x80AD3A70u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define PP_RO_3A78          0x80AD3A78u /* 1f (rodata, by use) */
#define PP_RO_3A7C          0x80AD3A7Cu /* u32 0 (rodata, by use) */
#define PP_RO_3A80          0x80AD3A80u /* 3.5625f (rodata, by use) */
#define PP_RO_3A84          0x80AD3A84u /* 0.00390625f (rodata, by use) */
#define PP_RO_3A88          0x80AD3A88u /* 1.5f (rodata, by use) */
#define PP_RO_3A8C          0x80AD3A8Cu /* 0.015625f (rodata, by use) */
#define PP_RO_3A90          0x80AD3A90u /* -2.00391f (rodata, by use) */
#define PP_RO_3A98          0x80AD3A98u /* 0.6875f (rodata, by use) */
#define PP_RO_3AA0          0x80AD3AA0u /* -0.140625f (rodata, by use) */
#define PP_RO_3AA4          0x80AD3AA4u /* -4f (rodata, by use) */
#define PP_STR_LRFLY        0x80B02FC4u /* "daEnPata_c::StateID_LRfly" */
#define PP_STR_PATAJ        0x80B02FE0u /* "daEnPata_c::StateID_PataJ" */
#define PP_STR_PATAJTURN    0x80B02FFCu /* "daEnPata_c::StateID_PataJTurn" */
#define PP_STR_UDFLY        0x80B02FA8u /* "daEnPata_c::StateID_UDfly" */
#define PP_VTABLE           0x80B02BB4u /* daEnPata_c's vtable */
#define PTB_BSS_9C38        0x80B19C38u /* (bss, by use) */
#define PTB_BSS_9C48        0x80B19C48u /* (bss, by use) */
#define PTB_BSS_9C54        0x80B19C54u /* (bss, by use) */
#define PTB_BSS_9C58        0x80B19C58u /* (bss, by use) */
#define PTB_BSS_9C5C        0x80B19C5Cu /* (bss, by use) */
#define PTB_BSS_9C60        0x80B19C60u /* (bss, by use) */
#define PTB_BSS_9C64        0x80B19C64u /* (bss, by use) */
#define PTB_BSS_9C68        0x80B19C68u /* (bss, by use) */
#define PTB_BSS_9C6C        0x80B19C6Cu /* (bss, by use) */
#define PTB_BSS_9C70        0x80B19C70u /* (bss, by use) */
#define PTB_BSS_9C74        0x80B19C74u /* (bss, by use) */
#define PTB_BSS_9C78        0x80B19C78u /* (bss, by use) */
#define PTB_BSS_9C88        0x80B19C88u /* (bss, by use) */
#define PTB_BSS_9C94        0x80B19C94u /* (bss, by use) */
#define PTB_BSS_9C98        0x80B19C98u /* (bss, by use) */
#define PTB_BSS_9C9C        0x80B19C9Cu /* (bss, by use) */
#define PTB_BSS_9CA0        0x80B19CA0u /* (bss, by use) */
#define PTB_BSS_9CA4        0x80B19CA4u /* (bss, by use) */
#define PTB_BSS_9CA8        0x80B19CA8u /* (bss, by use) */
#define PTB_BSS_9CAC        0x80B19CACu /* (bss, by use) */
#define PTB_BSS_9CB0        0x80B19CB0u /* (bss, by use) */
#define PTB_BSS_9CB4        0x80B19CB4u /* (bss, by use) */
#define PTB_BSS_9CB8        0x80B19CB8u /* (bss, by use) */
#define PTB_BSS_9CC8        0x80B19CC8u /* (bss, by use) */
#define PTB_BSS_9CD4        0x80B19CD4u /* (bss, by use) */
#define PTB_BSS_9CD8        0x80B19CD8u /* (bss, by use) */
#define PTB_BSS_9CDC        0x80B19CDCu /* (bss, by use) */
#define PTB_BSS_9CE0        0x80B19CE0u /* (bss, by use) */
#define PTB_BSS_9CE4        0x80B19CE4u /* (bss, by use) */
#define PTB_BSS_9CE8        0x80B19CE8u /* (bss, by use) */
#define PTB_BSS_9CEC        0x80B19CECu /* (bss, by use) */
#define PTB_BSS_9CF0        0x80B19CF0u /* (bss, by use) */
#define PTB_BSS_9CF4        0x80B19CF4u /* (bss, by use) */
#define PTB_BSS_9CF8        0x80B19CF8u /* (bss, by use) */
#define PTB_BSS_9D08        0x80B19D08u /* (bss, by use) */
#define PTB_BSS_9D14        0x80B19D14u /* (bss, by use) */
#define PTB_BSS_9D18        0x80B19D18u /* (bss, by use) */
#define PTB_BSS_9D1C        0x80B19D1Cu /* (bss, by use) */
#define PTB_BSS_9D20        0x80B19D20u /* (bss, by use) */
#define PTB_BSS_9D24        0x80B19D24u /* (bss, by use) */
#define PTB_BSS_9D28        0x80B19D28u /* (bss, by use) */
#define PTB_BSS_9D2C        0x80B19D2Cu /* (bss, by use) */
#define PTB_BSS_9D30        0x80B19D30u /* (bss, by use) */
#define PTB_BSS_9D34        0x80B19D34u /* (bss, by use) */
#define PTB_DATA_1EB8       0x80B01EB8u /* "fly_sea" (data, by use) */
#define PTB_DATA_1EC0       0x80B01EC0u /* "fly_normal" (data, by use) */
#define PTB_DATA_1ECC       0x80B01ECCu /* "g3d/block_pata.brres" (data, by use) */
#define PTB_DATA_1EE4       0x80B01EE4u /* "block_pata" (data, by use) */
#define PTB_DATA_1EF0       0x80B01EF0u /* (data, by use) */
#define PTB_DATA_2324       0x80B02324u /* (data, by use) */
#define PTB_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define PTB_PROFILE         0x80B01EA8u /* the profile EN_PATABLOCK (id 223, its build first) and the unit's data after it */
#define PTB_PTMF            0x80B02208u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define PTB_RO_37C0         0x80AD37C0u /* 16f (rodata, by use) */
#define PTB_RO_37C8         0x80AD37C8u /* 0.625f (rodata, by use) */
#define PTB_RO_37D0         0x80AD37D0u /* u32 17 (rodata, by use) */
#define PTB_RO_3810         0x80AD3810u /* 500f (rodata, by use) */
#define PTB_RO_3814         0x80AD3814u /* 1f (rodata, by use) */
#define PTB_RO_3818         0x80AD3818u /* u32 0 (rodata, by use) */
#define PTB_RO_381C         0x80AD381Cu /* 16f (rodata, by use) */
#define PTB_RO_3820         0x80AD3820u /* -8f (rodata, by use) */
#define PTB_RO_3824         0x80AD3824u /* 8f (rodata, by use) */
#define PTB_RO_3828         0x80AD3828u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define PTB_RO_3830         0x80AD3830u /* 0.00390625f (rodata, by use) */
#define PTB_RO_3834         0x80AD3834u /* 36f (rodata, by use) */
#define PTB_RO_3838         0x80AD3838u /* 256f (rodata, by use) */
#define PTB_RO_383C         0x80AD383Cu /* 282f (rodata, by use) */
#define PTB_STR_FLY_8LOOP   0x80B022BCu /* "daEnPataBlock_c::StateID_Fly_8Loop" */
#define PTB_STR_FLY_NORMAL  0x80B02298u /* "daEnPataBlock_c::StateID_Fly_Normal" */
#define PTB_STR_FLY_UPDOWN  0x80B022E0u /* "daEnPataBlock_c::StateID_Fly_UpDown" */
#define PTB_STR_STILL       0x80B02304u /* "daEnPataBlock_c::StateID_Still" */
#define PTB_VTABLE          0x80B01F00u /* daEnPataBlock_c's vtable */
#define RTB_BSS_96D8        0x80B196D8u /* (bss, by use) */
#define RTB_BSS_96E8        0x80B196E8u /* (bss, by use) */
#define RTB_BSS_96F4        0x80B196F4u /* (bss, by use) */
#define RTB_BSS_96F8        0x80B196F8u /* (bss, by use) */
#define RTB_BSS_96FC        0x80B196FCu /* (bss, by use) */
#define RTB_BSS_9700        0x80B19700u /* (bss, by use) */
#define RTB_BSS_9704        0x80B19704u /* (bss, by use) */
#define RTB_BSS_9708        0x80B19708u /* (bss, by use) */
#define RTB_BSS_970C        0x80B1970Cu /* (bss, by use) */
#define RTB_BSS_9710        0x80B19710u /* (bss, by use) */
#define RTB_BSS_9714        0x80B19714u /* (bss, by use) */
#define RTB_BSS_9718        0x80B19718u /* (bss, by use) */
#define RTB_BSS_9728        0x80B19728u /* (bss, by use) */
#define RTB_BSS_9734        0x80B19734u /* (bss, by use) */
#define RTB_BSS_9738        0x80B19738u /* (bss, by use) */
#define RTB_BSS_973C        0x80B1973Cu /* (bss, by use) */
#define RTB_BSS_9740        0x80B19740u /* (bss, by use) */
#define RTB_BSS_9744        0x80B19744u /* (bss, by use) */
#define RTB_BSS_9748        0x80B19748u /* (bss, by use) */
#define RTB_BSS_974C        0x80B1974Cu /* (bss, by use) */
#define RTB_BSS_9750        0x80B19750u /* (bss, by use) */
#define RTB_BSS_9754        0x80B19754u /* (bss, by use) */
#define RTB_BSS_9758        0x80B19758u /* (bss, by use) */
#define RTB_BSS_9768        0x80B19768u /* (bss, by use) */
#define RTB_BSS_9774        0x80B19774u /* (bss, by use) */
#define RTB_BSS_9778        0x80B19778u /* (bss, by use) */
#define RTB_BSS_977C        0x80B1977Cu /* (bss, by use) */
#define RTB_BSS_9780        0x80B19780u /* (bss, by use) */
#define RTB_BSS_9784        0x80B19784u /* (bss, by use) */
#define RTB_BSS_9788        0x80B19788u /* (bss, by use) */
#define RTB_BSS_978C        0x80B1978Cu /* (bss, by use) */
#define RTB_BSS_9790        0x80B19790u /* (bss, by use) */
#define RTB_BSS_9794        0x80B19794u /* (bss, by use) */
#define RTB_DATA_0AA0       0x80B00AA0u /* (data, by use) */
#define RTB_PROFILE         0x80B006C0u /* the profile EN_ROTATION_BLOCK (id 529, its build first) and the unit's data after it */
#define RTB_PTMF            0x80B009B8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RTB_RO_36C8         0x80AD36C8u /* 1f (rodata, by use) */
#define RTB_RO_36CC         0x80AD36CCu /* u32 0 (rodata, by use) */
#define RTB_RO_36D0         0x80AD36D0u /* 8f (rodata, by use) */
#define RTB_RO_36D4         0x80AD36D4u /* -8f (rodata, by use) */
#define RTB_RO_36D8         0x80AD36D8u /* 16f (rodata, by use) */
#define RTB_RO_36DC         0x80AD36DCu /* 0.00390625f (rodata, by use) */
#define RTB_STR_MOVEEND     0x80B00A78u /* "daEnObjRotationBlock_c::StateID_MoveEnd" */
#define RTB_STR_SEARCHID    0x80B00A24u /* "daEnObjRotationBlock_c::StateID_SearchID" */
#define RTB_STR_WAIT        0x80B00A50u /* "daEnObjRotationBlock_c::StateID_Wait" */
#define RTB_VTABLE          0x80B006CCu /* daEnObjRotationBlock_c's vtable */

/* ================================================================== daEnObjPolToride_c (opt, linked 0x80A7AB80-0x80A7AD8F) */

/* 0x80A7AB80: the profile's build (EN_OBJ_POL_TORIDE): new daEnObjPolToride_c, its constructor inlined */
static void opt_build(GM_CTX) {
    I2_FN(0x80A7AB80u);
    R(3) = 19504;
    BL(0x80A7ABA0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7ABB0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OPT_DATA_EF30;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A7ABC4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A7ABD4u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OPT_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OPT_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OPT_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OPT_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A7AC2Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OPT_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A7AC40u, hle___ct__9dBg_ctr_cFv);
        NV_R(29, R(30) + 1756);
        R(3) = R(29);
        BL(0x80A7AC4Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(29) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A7AC6Cu, __construct_array_802DC9A0);
        R(3) = OPT_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80A7ACA0: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void opt_vf290(GM_CTX) {
    R(3) = 1;
}

/* 0x80A7ACB0: dtor (vtable + 0x48) */
static void opt_dtor(GM_CTX) {
    I2_FN(0x80A7ACB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80A70000u;
                R(3) = R(31) + 28;
                R(4) = D_80A77EA0;
                R(5) = 8848;
                R(6) = 2;
                BL(0x80A7ACFCu, __destroy_arr_802DCA98);
                R(3) = R(31);
                R(4) = -1;
                BL(0x80A7AD08u, __dt__16dHeapAllocator_cFv_80069060);
            }
            R(3) = R(29) + 1500;
            R(4) = -1;
            BL(0x80A7AD14u, hle___dt__9dBg_ctr_cFv);
            { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80A7AD34u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A7AD40u, hle_fn_8016A340);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A7AD4Cu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A7AD58u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7AD68u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== daEnObjRotationBlock_c (rtb, linked 0x80A7AD90-0x80A7BCEF) */

/* 0x80A7AD90: the profile's build (EN_ROTATION_BLOCK): new daEnObjRotationBlock_c, its constructor inlined */
static void rtb_build(GM_CTX) {
    I2_FN(0x80A7AD90u);
    R(3) = 1808;
    BL(0x80A7ADA8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7ADB8u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A7ADCCu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1688;
        R(4) = RTB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A7ADE0u, __ct__12TileRendererFv_800145B0);
        R(0) = 0;
        gm_set_u32(R(31) + 1724, R(0));
        gm_set_u32(R(31) + 1728, R(0));
    }
    R(3) = R(31);
}

/* 0x80A7AE10: create (vtable + 0x8) */
static void rtb_create(GM_CTX) {
    I2_FN(0x80A7AE10u);
    R(4) = D_80429D18;
    NV_R(31, R(3));
    NV_R(30, RTB_RO_36C8);
    R(4) = gm_u8(D_80429D19);
    gm_set_u8(R(3) + 1786, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 1784, R(0));
    } else {
        R(0) = 0;
        gm_set_u16(R(3) + 1784, R(0));
    }
    R(4) = gm_u32(R(3) + 4);
    R(0) = 0;
    gm_set_u32(R(3) + 1788, R(0));
    R(0) = rotl32(R(4), 24) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 1800, R(4));
    gm_set_u32(R(3) + 1772, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = -1;
        gm_set_u32(R(3) + 1772, R(0));
    }
    LFS(3, RTB_RO_36C8);
    LFS(2, RTB_RO_36CC);
    LFS(0, RTB_RO_36D0);
    STFS(R(3) + AC_SCALE_X, 3);
    LFS(1, R(31) + AC_POS_Y);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    STFS(R(3) + 208, 2);
    STFS(R(3) + 212, 0);
    R(3) = R(31);
    BL(0x80A7AEB0u, blockInit__15daEnBlockMain_cFf_80021690);
    LFS(4, RTB_RO_36C8);
    R(11) = 0x80020000u;
    LFS(3, RTB_RO_36D4);
    R(10) = 0x80020000u;
    LFS(2, RTB_RO_36D8);
    R(9) = 0x80020000u;
    LFS(1, RTB_RO_36D0);
    R(11) = D_80020BF0;
    LFS(0, RTB_RO_36CC);
    R(10) = D_80020E70;
    R(9) = D_80021010;
    STFS(R(31) + 1760, 4);
    R(7) = gm_u8(R(31) + 911);
    R(4) = R(31);
    STFS(R(31) + 1764, 4);
    R(3) = R(31) + 1332;
    R(5) = R(31) + 1732;
    R(8) = R(31) + 1760;
    STFS(R(31) + 1768, 4);
    R(6) = 3;
    STFS(R(31) + 1732, 3);
    STFS(R(31) + 1736, 2);
    STFS(R(31) + 1740, 1);
    STFS(R(31) + 1744, 0);
    gm_set_u32(R(31) + 1748, R(11));
    gm_set_u32(R(31) + 1752, R(10));
    gm_set_u32(R(31) + 1756, R(9));
    BL(0x80A7AF20u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 609;
    gm_set_u32(R(31) + 1540, R(0));
    R(3) = R(31) + 1332;
    BL(0x80A7AF30u, hle_entry__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(31) + 1724);
    NV_R(29, gm_u32(D_80429DD0));
    cr_cmp_u(ctx, 0, R(29), R(4));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(31) + 1724;
            BL(0x80A7AF64u, hle_fn_80161800);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(29); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(29) + 100;
            R(4) = R(31) + 1724;
            BL(0x80A7AF84u, hle_fn_80161750);
        }
    }
    R(3) = gm_u32(R(31) + 1724);
    R(4) = 0;
    BL(0x80A7AF90u, hle_getTileRendererList__7dBgGm_cFi);
    R(4) = R(31) + 1688;
    BL(0x80A7AF98u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
    LFS(1, RTB_RO_36D8);
    R(3) = 49;
    LFS(0, R(31) + AC_POS_Y);
    R(0) = gm_u8(R(31) + 1786);
    FS(1, F(1) + F(0));
    LFS(3, R(31) + AC_POS_X);
    LFS(2, RTB_RO_36D0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(31) + AC_POS_Z);
    FS(2, F(3) - F(2));
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    gm_set_u16(R(31) + 1696, R(3));
    STFS(R(31) + 1700, 2);
    STFS(R(31) + 1704, 1);
    STFS(R(31) + 1708, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A7AFE0u, hle_fn_3_D86A0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A7B014u, hle_fn_3_D8730);
            R(3) = R(31);
            BL(0x80A7B01Cu, hle_fn_3_D8810);
            R(3) = R(31);
            BL(0x80A7B024u, hle_fn_3_D8630);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = RTB_BSS_9728;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7B040u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = RTB_BSS_96E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7B008u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = RTB_BSS_9728;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7B060u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A7B080: execute (vtable + 0x20) */
static void rtb_execute(GM_CTX) {
    I2_FN(0x80A7B080u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1776);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1776, R(0));
    }
    R(0) = gm_u32(R(3) + 1788);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A7B0BCu, hle_fn_3_D8810);
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7B0D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1776);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(31) + 1784);
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_8042A078);
        R(5) = 0;
        R(4) = R(0) & 0xFFu;
        R(6) = 0;
        R(7) = 0;
        R(8) = 0;
        R(9) = 0;
        BL(0x80A7B104u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
    }
    R(3) = R(31) + 1332;
    BL(0x80A7B10Cu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A7B114u, blockUpdate__15daEnBlockMain_cFv_800217B0);
    R(0) = gm_u32(R(31) + 1788);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(31) + 1782);
        gm_set_u16(R(31) + 1780, R(0));
    }
    R(3) = R(31);
    BL(0x80A7B130u, hle_fn_3_D8630);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7B144u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = RTB_BSS_9728;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7B15Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A7B178u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80A7B190: draw (vtable + 0x2C) */
static void rtb_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A7B1A0: doDelete (vtable + 0x14) */
static void rtb_doDelete(GM_CTX) {
    I2_FN(0x80A7B1A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(4) = 0;
        BL(0x80A7B1CCu, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(31) + 1688;
        BL(0x80A7B1D4u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
    }
    R(3) = R(31) + 1332;
    BL(0x80A7B1DCu, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A7B200: (by use) calls blockResult, set; 4 virtual / pointer calls */
static void rtb_fB200(GM_CTX) {
    I2_FN(0x80A7B200u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A7B228u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = RTB_BSS_9728;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7B240u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A7B258u, blockResult__15daEnBlockMain_cFv_800212C0);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80350000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80352AF4;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7B284u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(31) + 1674, R(3));
                gm_set_u8(R(31) + 1673, R(0));
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80350000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80352B34;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7B2B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(31) + 1674, R(0));
                gm_set_u8(R(31) + 1673, R(0));
            }
            R(0) = 3;
            gm_set_u32(R(31) + 1776, R(0));
            R(0) = gm_u16(R(31) + 1784);
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_8042A078);
            R(5) = 0;
            R(4) = R(0) & 0xFFu;
            R(6) = 1;
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x80A7B2F0u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
        }
    }
}

/* 0x80A7B310: (by use) 2 virtual / pointer calls */
static void rtb_fB310(GM_CTX) {
    I2_FN(0x80A7B310u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1772);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 1772, R(0));
        }
        R(0) = gm_u32(R(3) + 1772);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(3) + 1540);
            NV_R(31, 0);
            R(0) = 50;
            R(4) = 0x80B20000u;
            R(5) = R(5) | 0x40u;
            gm_set_u32(R(3) + 1748, R(31));
            R(4) = RTB_BSS_9768;
            gm_set_u32(R(3) + 1752, R(31));
            gm_set_u32(R(3) + 1756, R(31));
            gm_set_u32(R(3) + 1396, R(31));
            gm_set_u32(R(3) + 1400, R(31));
            gm_set_u32(R(3) + 1404, R(31));
            gm_set_u32(R(3) + 1540, R(5));
            gm_set_u16(R(3) + 1696, R(0));
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7B39Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u8(R(30) + 1674, R(31));
            return;
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = RTB_BSS_9728;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7B3C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u8(R(30) + 1674, R(0));
}

/* 0x80A7B3E0: calledWhenUpMoveDiffExecutes (vtable + 0x28C) (daEnBlockMain_c's slot: calledWhenUpMoveDiffExecutes) */
static void rtb_calledWhenUpMoveDiffExecutes(GM_CTX) {
    hle_fn_3_D8540(ctx, base); return;
}

/* 0x80A7B3F0: calledWhenDownMoveDiffExecutes (vtable + 0x298) (daEnBlockMain_c's slot: calledWhenDownMoveDiffExecutes) */
static void rtb_calledWhenDownMoveDiffExecutes(GM_CTX) {
    hle_fn_3_D8540(ctx, base); return;
}

/* 0x80A7B400: (by use) calls setPosition, fn_800146F0 */
static void rtb_fB400(GM_CTX) {
    I2_FN(0x80A7B400u);
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(1, RTB_RO_36D8);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    LFS(1, RTB_RO_36D0);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 1688;
    FS(1, F(2) - F(1));
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    BL(0x80A7B444u, setPosition__12TileRendererFfff_800146B0);
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    R(3) = R(31) + 1688;
    LFS(1, R(31) + AC_SCALE_X);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = (uint32_t)(int16_t)R(0);
    BL(0x80A7B45Cu, fn_800146F0);
}

/* 0x80A7B470: (by use) calls search */
static void rtb_fB470(GM_CTX) {
    I2_FN(0x80A7B470u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 419;
        BL(0x80A7B4ACu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1800);
        R(0) = gm_u8(R(3) + 924);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 420;
        BL(0x80A7B4DCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1800);
        R(0) = gm_u8(R(3) + 994);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
}

/* 0x80A7B500: (by use) calls Actor_GetVec3WithValuesAdded, sqrt__Q23EGG7Math_f_Ff, fn_80237ED0, fn_2_1072B0 */
static void rtb_fB500(GM_CTX) {
    I2_FN(0x80A7B500u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1788, R(0));
    R(3) = sp + 16;
    LFS(0, R(4) + AC_POS_Z);
    LFS(1, R(4) + AC_POS_Y);
    LFS(2, R(4) + AC_POS_X);
    R(4) = R(30);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x80A7B548u, hle_Actor_GetVec3WithValuesAdded);
    LFS(2, sp + 32);
    LFS(0, sp + 20);
    LFS(1, sp + 28);
    FS(2, F(2) - F(0));
    LFS(0, sp + 16);
    FS(1, F(1) - F(0));
    STFS(sp + 12, 2);
    FS(0, F(2) * F(2));
    STFS(sp + 8, 1);
    FS(1, F(1) * F(1));
    FS(1, F(1) + F(0));
    BL(0x80A7B578u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(0, sp + 8);
    LFS(3, sp + 12);
    STFS(R(30) + 1792, 1);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    BL(0x80A7B590u, hle_fn_80237ED0);
    gm_set_u16(R(30) + 1798, R(3));
    R(3) = R(31);
    BL(0x80A7B59Cu, hle_fn_2_1072B0);
    R(0) = (uint32_t)gm_s16(R(30) + 1798);
    R(4) = (uint32_t)(int16_t)R(3);
    R(3) = R(31);
    R(0) = R(0) - R(4);
    gm_set_u16(R(30) + 1798, R(0));
    BL(0x80A7B5B4u, hle_fn_2_1072B0);
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    R(0) = R(0) - R(3);
    gm_set_u16(R(30) + 1796, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    gm_set_u16(R(30) + 1780, R(0));
}

/* 0x80A7B5E0: (by use) calls search, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf */
static void rtb_fB5E0(GM_CTX) {
    I2_FN(0x80A7B5E0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 1788);
    BL(0x80A7B604u, hle_search__7fBase_cFUi);
    LFS(0, R(3) + AC_POS_Z);
    R(4) = sp + 10;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = (uint32_t)gm_s16(R(29) + 1796);
    R(0) = (uint32_t)gm_s16(R(29) + 1798);
    R(3) = R(3) + R(5);
    gm_set_u16(R(29) + 1782, R(5));
    R(0) = R(5) + R(0);
    gm_set_u16(R(29) + AC_ANGLE_Z, R(3));
    NV_R(30, (uint32_t)(int16_t)R(0));
    gm_set_u16(sp + 10, R(0));
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    STFS(sp + 56, 0);
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, RTB_RO_36DC);
    FS(1, F(0) * F(1));
    BL(0x80A7B658u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 1792);
    R(3) = sp + 8;
    LFS(0, sp + 48);
    FS(1, F(2) * F(1));
    gm_set_u16(sp + 8, R(30));
    FS(0, F(0) + F(1));
    STFS(sp + 36, 0);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RTB_RO_36DC);
    FS(1, F(0) * F(1));
    BL(0x80A7B684u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(29) + 1792);
    LFS(4, R(29) + AC_POS_Z);
    FS(1, F(0) * F(1));
    LFS(0, sp + 52);
    LFS(2, R(29) + 216);
    LFS(3, R(29) + 212);
    FS(5, F(0) + F(1));
    LFS(1, sp + 36);
    LFS(0, R(29) + 208);
    FS(6, F(4) - F(2));
    LFS(2, R(29) + 1568);
    FS(7, F(1) - F(0));
    FS(3, F(5) - F(3));
    LFS(1, R(29) + 1564);
    LFS(0, R(29) + 1560);
    FS(2, F(6) + F(2));
    STFS(sp + 40, 5);
    FS(1, F(3) + F(1));
    FS(0, F(7) + F(0));
    STFS(R(29) + AC_POS_Z, 2);
    STFS(R(29) + AC_POS_X, 0);
    STFS(R(29) + AC_POS_Y, 1);
    STFS(sp + 44, 4);
    STFS(sp + 24, 7);
    STFS(sp + 28, 3);
    STFS(sp + 32, 6);
    STFS(sp + 12, 0);
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
}

/* 0x80A7B720: initializeState_SearchID (daEnObjRotationBlock_c::StateID_SearchID) */
static void rtb_initializeState_SearchID(GM_CTX) {
}

/* 0x80A7B730: finalizeState_SearchID (daEnObjRotationBlock_c::StateID_SearchID) */
static void rtb_finalizeState_SearchID(GM_CTX) {
}

/* 0x80A7B740: executeState_SearchID (daEnObjRotationBlock_c::StateID_SearchID) */
static void rtb_executeState_SearchID(GM_CTX) {
    I2_FN(0x80A7B740u);
    NV_R(31, R(3));
    BL(0x80A7B758u, hle_fn_3_D86A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A7B76Cu, hle_fn_3_D8730);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = RTB_BSS_9728;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7B788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A7B7A0: initializeState_Wait (daEnObjRotationBlock_c::StateID_Wait) */
static void rtb_initializeState_Wait(GM_CTX) {
}

/* 0x80A7B7B0: finalizeState_Wait (daEnObjRotationBlock_c::StateID_Wait) */
static void rtb_finalizeState_Wait(GM_CTX) {
}

/* 0x80A7B7C0: executeState_Wait (daEnObjRotationBlock_c::StateID_Wait) */
static void rtb_executeState_Wait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1788);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = (uint32_t)gm_s16(R(3) + 1782);
        R(0) = (uint32_t)gm_s16(R(3) + 1780);
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(4));
        if (!CR_BIT(ctx, 2)) return;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 16384);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), -16384);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), -32768);
                    if (!CR_BIT(ctx, 2)) return;
                }
            }
        }
        hle_fn_3_D8430(ctx, base); return;
    }
    hle_fn_3_D8430(ctx, base); return;
}

/* 0x80A7B804: (by use) no calls */
static void rtb_fB804(GM_CTX) {
}

/* 0x80A7B810: initializeState_MoveEnd (daEnObjRotationBlock_c::StateID_MoveEnd) */
static void rtb_initializeState_MoveEnd(GM_CTX) {
}

/* 0x80A7B820: finalizeState_MoveEnd (daEnObjRotationBlock_c::StateID_MoveEnd) */
static void rtb_finalizeState_MoveEnd(GM_CTX) {
}

/* 0x80A7B830: executeState_MoveEnd (daEnObjRotationBlock_c::StateID_MoveEnd) */
static void rtb_executeState_MoveEnd(GM_CTX) {
}

/* 0x80A7B840: dtor (vtable + 0x48) */
static void rtb_dtor(GM_CTX) {
    I2_FN(0x80A7B840u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x6BCu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 1724);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(3) + 100;
                R(4) = R(30) + 1724;
                BL(0x80A7B890u, hle_fn_80161800);
            }
        }
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x80A7B89Cu, __dt__12TileRendererFv_800145F0);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x80A7B8B0u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A7B8BCu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A7B8CCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A7B8F0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, objrotationblock_static_init_7b8f0: static initialiser of daEnObjRotationBlock_c: its state objects SearchID 0x80B196E8, Wait 0x80B19728, MoveEnd 0x80B19768, each named (0x80B00A24..) and registered for destruction) */
static void rtb_staticInit(GM_CTX) {
    I2_FN(0x80A7B8F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, RTB_PROFILE);
    R(3) = RTB_PTMF;
    NV_R(27, gm_u32(RTB_PTMF));
    R(6) = RTB_PTMF + 12;
    R(5) = RTB_PTMF + 24;
    R(12) = gm_u32(RTB_PTMF + 4);
    NV_R(28, RTB_BSS_96D8);
    R(11) = gm_u32(RTB_PTMF + 8);
    R(4) = RTB_STR_SEARCHID;
    R(10) = gm_u32(RTB_PTMF + 12);
    R(3) = RTB_BSS_96E8;
    R(9) = gm_u32(RTB_PTMF + 16);
    R(8) = gm_u32(RTB_PTMF + 20);
    R(7) = gm_u32(RTB_PTMF + 24);
    R(6) = gm_u32(RTB_PTMF + 28);
    R(0) = gm_u32(RTB_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A7B974u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RTB_BSS_96E8;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, RTB_DATA_0AA0);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A7BB70;
    R(10) = gm_u32(sp + 92);
    R(5) = RTB_BSS_96D8;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(RTB_BSS_96E8, R(30));
    gm_set_u32(RTB_BSS_96F4, R(27));
    gm_set_u32(RTB_BSS_96F8, R(12));
    gm_set_u32(RTB_BSS_96FC, R(11));
    gm_set_u32(RTB_BSS_9700, R(10));
    gm_set_u32(RTB_BSS_9704, R(9));
    gm_set_u32(RTB_BSS_9708, R(8));
    gm_set_u32(RTB_BSS_970C, R(7));
    gm_set_u32(RTB_BSS_9710, R(6));
    gm_set_u32(RTB_BSS_9714, R(0));
    BL(0x80A7B9DCu, __register_global_object_809A2E40);
    R(3) = RTB_PTMF + 36;
    R(6) = RTB_PTMF + 48;
    R(5) = RTB_PTMF + 60;
    NV_R(27, gm_u32(RTB_PTMF + 36));
    R(12) = gm_u32(RTB_PTMF + 40);
    R(4) = RTB_STR_WAIT;
    R(11) = gm_u32(RTB_PTMF + 44);
    R(3) = RTB_BSS_9728;
    R(10) = gm_u32(RTB_PTMF + 48);
    R(9) = gm_u32(RTB_PTMF + 52);
    R(8) = gm_u32(RTB_PTMF + 56);
    R(7) = gm_u32(RTB_PTMF + 60);
    R(6) = gm_u32(RTB_PTMF + 64);
    R(0) = gm_u32(RTB_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A7BA3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = RTB_BSS_9728;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A7BB70;
    R(11) = gm_u32(sp + 76);
    R(5) = RTB_BSS_9718;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(RTB_BSS_9728, R(30));
    gm_set_u32(RTB_BSS_9734, R(27));
    gm_set_u32(RTB_BSS_9738, R(12));
    gm_set_u32(RTB_BSS_973C, R(11));
    gm_set_u32(RTB_BSS_9740, R(10));
    gm_set_u32(RTB_BSS_9744, R(9));
    gm_set_u32(RTB_BSS_9748, R(8));
    gm_set_u32(RTB_BSS_974C, R(7));
    gm_set_u32(RTB_BSS_9750, R(6));
    gm_set_u32(RTB_BSS_9754, R(0));
    BL(0x80A7BA98u, __register_global_object_809A2E40);
    R(3) = RTB_PTMF + 72;
    R(6) = RTB_PTMF + 84;
    R(5) = RTB_PTMF + 96;
    NV_R(27, gm_u32(RTB_PTMF + 72));
    R(12) = gm_u32(RTB_PTMF + 76);
    R(4) = RTB_STR_MOVEEND;
    R(11) = gm_u32(RTB_PTMF + 80);
    R(3) = RTB_BSS_9768;
    R(10) = gm_u32(RTB_PTMF + 84);
    R(9) = gm_u32(RTB_PTMF + 88);
    R(8) = gm_u32(RTB_PTMF + 92);
    R(7) = gm_u32(RTB_PTMF + 96);
    R(6) = gm_u32(RTB_PTMF + 100);
    R(0) = gm_u32(RTB_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A7BAF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = RTB_BSS_9768;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A7BB70;
    R(10) = gm_u32(sp + 20);
    R(5) = RTB_BSS_9758;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RTB_BSS_9768, R(30));
    gm_set_u32(RTB_BSS_9774, R(29));
    gm_set_u32(RTB_BSS_9778, R(12));
    gm_set_u32(RTB_BSS_977C, R(11));
    gm_set_u32(RTB_BSS_9780, R(10));
    gm_set_u32(RTB_BSS_9784, R(9));
    gm_set_u32(RTB_BSS_9788, R(8));
    gm_set_u32(RTB_BSS_978C, R(7));
    gm_set_u32(RTB_BSS_9790, R(6));
    gm_set_u32(RTB_BSS_9794, R(0));
    BL(0x80A7BB54u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnOnewayGate_c (owg, linked 0x80A7BCF0-0x80A7CFFF) */

/* 0x80A7BCF0: the profile's build (EN_ONEWAY_GATE): new daEnOnewayGate_c, its constructor inlined */
static void owg_build(GM_CTX) {
    I2_FN(0x80A7BCF0u);
    R(3) = 1600;
    BL(0x80A7BD08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7BD18u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1316;
        R(4) = OWG_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A7BD2Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A7BD3Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1368;
        BL(0x80A7BD44u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x80A7BD60: create (vtable + 0x8) */
static void owg_create(GM_CTX) {
    I2_FN(0x80A7BD60u);
    NV_R(31, OWG_RO_36E0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(0) & 0x3u;
    R(0) = rotl32(R(0), 28) & 0x1u;
    gm_set_u32(R(3) + 1360, R(4));
    gm_set_u8(R(3) + 840, R(0));
    BL(0x80A7BD98u, hle_fn_3_D9040);
    LFS(2, OWG_RO_36E0);
    R(3) = R(30);
    LFS(0, OWG_RO_36E8);
    LFS(1, OWG_RO_36E4);
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + 800, 0);
    STFS(R(30) + 804, 0);
    BL(0x80A7BDC4u, hle_fn_3_D92D0);
    R(3) = R(30);
    BL(0x80A7BDCCu, hle_fn_3_D9360);
    R(3) = R(30);
    BL(0x80A7BDD4u, hle_fn_3_D9380);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = OWG_BSS_97A8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7BDF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A7BE10: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void owg_fBE10(GM_CTX) {
    I2_FN(0x80A7BE10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, OWG_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A7BE4Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = OWG_DATA_0B08;
    R(3) = gm_u32(D_8042A038);
    R(4) = OWG_DATA_0B18;
    R(3) = R(3) + 4;
    BL(0x80A7BE64u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u8(R(30) + 840);
    R(4) = OWG_DATA_0B00;
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A7BE80u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A7BEA0u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80A7BEA8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80A7BEB0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A7BED0: execute (vtable + 0x20) */
static void owg_execute(GM_CTX) {
    I2_FN(0x80A7BED0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A7BEF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1368;
    BL(0x80A7BF00u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A7BF0Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A7BF30: draw (vtable + 0x2C) */
static void owg_draw(GM_CTX) {
    I2_FN(0x80A7BF30u);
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
    BL(0x80A7BF84u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A7BF98u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A7BFACu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A7BFC0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A7BFD4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A7BFE0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A7BFECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A7BFF8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7C00Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A7C030: deleteReady (vtable + 0x38) */
static void owg_deleteReady(GM_CTX) {
}

/* 0x80A7C040: doDelete (vtable + 0x14) */
static void owg_doDelete(GM_CTX) {
    I2_FN(0x80A7C040u);
    NV_R(31, R(3));
    BL(0x80A7C058u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7C078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + 1368;
    BL(0x80A7C080u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A7C0A0: (by use) no calls */
static void owg_fC0A0(GM_CTX) {
    R(6) = 0x80B20000u;
    R(7) = 0x80AD0000u;
    R(0) = gm_u8(OWG_BSS_9898);
    R(7) = OWG_RO_36E0;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(2, OWG_RO_36E8);
        R(4) = OWG_BSS_98A0;
        LFS(1, OWG_RO_36EC);
        LFS(0, OWG_RO_36F0);
        R(0) = 1;
        STFS(OWG_BSS_98A0, 2);
        STFS(OWG_BSS_98A4, 1);
        STFS(OWG_BSS_98A8, 2);
        STFS(OWG_BSS_98AC, 0);
        STFS(OWG_BSS_98B0, 0);
        STFS(OWG_BSS_98B4, 2);
        STFS(OWG_BSS_98B8, 1);
        STFS(OWG_BSS_98BC, 2);
        gm_set_u8(OWG_BSS_9898, R(0));
    }
    R(0) = gm_u32(R(3) + 1360);
    R(5) = OWG_BSS_98A0;
    LFS(3, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(1, R(3) + AC_POS_Y);
    R(4) = R(5) + R(0);
    LFS(2, R(5) + R(0));
    LFS(0, R(4) + 4);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_X, 2);
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x80A7C130: (by use) no calls */
static void owg_fC130(GM_CTX) {
    R(0) = gm_u32(R(3) + 1360);
    R(4) = OWG_RO_36F8;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
}

/* 0x80A7C150: (by use) calls set, entry */
static void owg_fC150(GM_CTX) {
    I2_FN(0x80A7C150u);
    R(5) = 0x80B20000u;
    R(8) = 0x80AD0000u;
    R(5) = OWG_BSS_9798;
    R(8) = OWG_RO_36E0;
    NV_R(31, R(3));
    R(0) = gm_u8(OWG_BSS_98C0);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, OWG_RO_3700);
        R(4) = OWG_BSS_98C8;
        LFS(0, OWG_RO_370C);
        R(0) = 1;
        LFS(2, OWG_RO_3704);
        LFS(1, OWG_RO_3708);
        STFS(OWG_BSS_98C8, 3);
        STFS(OWG_BSS_98CC, 2);
        STFS(OWG_BSS_98D0, 3);
        STFS(OWG_BSS_98D4, 3);
        STFS(OWG_BSS_98D8, 1);
        STFS(OWG_BSS_98DC, 0);
        STFS(OWG_BSS_98E0, 0);
        STFS(OWG_BSS_98E4, 0);
        gm_set_u8(OWG_BSS_98C0, R(0));
    }
    R(0) = gm_u8(OWG_BSS_98E8);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, OWG_RO_36F0);
        R(4) = OWG_BSS_98F0;
        LFS(2, OWG_RO_3710);
        R(0) = 1;
        LFS(1, OWG_RO_3714);
        LFS(0, OWG_RO_36EC);
        STFS(OWG_BSS_98F0, 3);
        STFS(OWG_BSS_98F4, 2);
        STFS(OWG_BSS_98F8, 3);
        STFS(OWG_BSS_98FC, 2);
        STFS(OWG_BSS_9900, 1);
        STFS(OWG_BSS_9904, 0);
        STFS(OWG_BSS_9908, 1);
        STFS(OWG_BSS_990C, 0);
        gm_set_u8(OWG_BSS_98E8, R(0));
    }
    LFS(3, OWG_RO_370C);
    R(5) = 0x80A80000u;
    R(6) = 0x80A80000u;
    R(7) = 0x80A80000u;
    FU(4) = FU(3);
    LFS(1, OWG_RO_3700);
    LFS(2, OWG_RO_3704);
    R(4) = R(31);
    R(5) = D_80A7C260;
    R(6) = D_80A7C340;
    R(7) = D_80A7C420;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 1368;
    BL(0x80A7C244u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(31) + 1368;
    BL(0x80A7C24Cu, hle_entry__9dBg_ctr_cFv);
}

/* 0x80A7C260: (by use) 4 virtual / pointer calls */
static void owg_fC260(GM_CTX) {
    I2_FN(0x80A7C260u);
    int skip_80A7C304 = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7C298u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OWG_BSS_97A8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7C2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1360);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80A7C304 = 1;
            if (!skip_80A7C304) {
                return;
            }
        }
        if (!skip_80A7C304) {
            R(0) = gm_u8(R(31) + 840);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = OWG_BSS_97E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7C300u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(0) = gm_u8(R(31) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = OWG_BSS_97E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7C32Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A7C340: (by use) 4 virtual / pointer calls */
static void owg_fC340(GM_CTX) {
    I2_FN(0x80A7C340u);
    int skip_80A7C3E4 = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7C378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OWG_BSS_97A8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7C390u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1360);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80A7C3E4 = 1;
            if (!skip_80A7C3E4) {
                return;
            }
        }
        if (!skip_80A7C3E4) {
            R(0) = gm_u8(R(31) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = OWG_BSS_97E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7C3E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(0) = gm_u8(R(31) + 840);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = OWG_BSS_97E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7C40Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A7C420: (by use) 6 virtual / pointer calls */
static void owg_fC420(GM_CTX) {
    I2_FN(0x80A7C420u);
    int skip_80A7C50C = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7C460u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OWG_BSS_97A8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7C478u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1360);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) skip_80A7C50C = 1;
            if (!skip_80A7C50C) {
                return;
            }
        }
        if (!skip_80A7C50C) {
            R(0) = gm_u8(R(30) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(30) + AC_POS_X);
                LFS(0, R(31) + AC_POS_X);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 1)) {
                    return;
                }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = OWG_BSS_97E8;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7C4D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            LFS(1, R(30) + AC_POS_X);
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = OWG_BSS_97E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7C508u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(0) = gm_u8(R(30) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + AC_POS_X);
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = OWG_BSS_97E8;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7C544u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            LFS(1, R(30) + AC_POS_X);
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = OWG_BSS_97E8;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7C574u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A7C590: (by use) calls getPlayer */
static void owg_fC590(GM_CTX) {
    I2_FN(0x80A7C590u);
    R(5) = 0x80B20000u;
    R(7) = 0x80AD0000u;
    R(5) = OWG_BSS_9798;
    R(7) = OWG_RO_36E0;
    R(0) = gm_u8(OWG_BSS_9910);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, OWG_RO_3700);
        R(4) = OWG_BSS_9918;
        LFS(2, OWG_RO_3704);
        R(0) = 1;
        LFS(1, OWG_RO_3708);
        LFS(0, OWG_RO_370C);
        STFS(OWG_BSS_9918, 3);
        STFS(OWG_BSS_991C, 2);
        STFS(OWG_BSS_9920, 1);
        STFS(OWG_BSS_9924, 0);
        STFS(OWG_BSS_9928, 1);
        STFS(OWG_BSS_992C, 2);
        STFS(OWG_BSS_9930, 3);
        STFS(OWG_BSS_9934, 0);
        STFS(OWG_BSS_9938, 1);
        STFS(OWG_BSS_993C, 2);
        STFS(OWG_BSS_9940, 3);
        STFS(OWG_BSS_9944, 0);
        STFS(OWG_BSS_9948, 1);
        STFS(OWG_BSS_994C, 0);
        STFS(OWG_BSS_9950, 3);
        STFS(OWG_BSS_9954, 2);
        gm_set_u8(OWG_BSS_9910, R(0));
    }
    R(0) = gm_u8(OWG_BSS_9958);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, OWG_RO_3704);
        R(4) = OWG_BSS_9960;
        LFS(2, OWG_RO_3700);
        R(0) = 1;
        LFS(1, OWG_RO_370C);
        LFS(0, OWG_RO_3708);
        STFS(OWG_BSS_9960, 3);
        STFS(OWG_BSS_9964, 2);
        STFS(OWG_BSS_9968, 1);
        STFS(OWG_BSS_996C, 0);
        STFS(OWG_BSS_9970, 1);
        STFS(OWG_BSS_9974, 2);
        STFS(OWG_BSS_9978, 3);
        STFS(OWG_BSS_997C, 0);
        STFS(OWG_BSS_9980, 1);
        STFS(OWG_BSS_9984, 2);
        STFS(OWG_BSS_9988, 3);
        STFS(OWG_BSS_998C, 0);
        STFS(OWG_BSS_9990, 1);
        STFS(OWG_BSS_9994, 0);
        STFS(OWG_BSS_9998, 3);
        STFS(OWG_BSS_999C, 2);
        gm_set_u8(OWG_BSS_9958, R(0));
    }
    R(0) = gm_u8(R(3) + 840);
    R(4) = OWG_BSS_9918;
    R(6) = gm_u32(R(3) + 1360);
    R(5) = OWG_BSS_9960;
    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    LFS(5, R(3) + AC_POS_X);
    R(8) = rotl32(R(6), 3) & 0xFFFFFFF8u;
    LFS(2, R(3) + AC_POS_Y);
    R(6) = R(8) + R(0);
    R(3) = R(4) + R(0);
    LFS(4, R(4) + R(6));
    R(4) = R(3) + R(8);
    R(0) = R(5) + R(0);
    LFS(3, R(5) + R(6));
    R(3) = R(0) + R(8);
    LFS(1, R(4) + 4);
    LFS(0, R(3) + 4);
    FS(30, F(5) + F(4));
    FS(29, F(5) + F(3));
    LFS(31, OWG_RO_370C);
    FS(28, F(2) + F(1));
    NV_R(31, 0);
    FS(27, F(2) + F(0));
    for (;;) {
        R(3) = R(31);
        BL(0x80A7C70Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(3) + AC_POS_X);
            LFS(2, R(3) + 4144);
            FS(3, F(31) + F(1));
            LFS(0, R(3) + AC_POS_Y);
            FS(1, F(1) - F(31));
            FS(2, F(0) + F(2));
            cr_fcmp(ctx, 0, F(3), F(30));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(1), F(29));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(2), F(27));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        cr_fcmp(ctx, 0, F(0), F(28));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0;
                            return;
                        }
                    }
                }
            }
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x80A7C7B0: initializeState_CloseWait (daEnOnewayGate_c::StateID_CloseWait) */
static void owg_initializeState_CloseWait(GM_CTX) {
    int skip_80A7C7DC = 0;
    R(4) = gm_u32(R(3) + 1360);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A7C7DC = 1;
    }
    if (!skip_80A7C7DC) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
        if (!CR_BIT(ctx, 2)) return;
        R(0) = gm_u8(R(3) + 840);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) return;
    }
    R(0) = gm_u32(R(3) + 1576);
    R(0) = R(0) & 0xF7FFFFFFu;
    R(0) = R(0) | 0x10000000u;
    gm_set_u32(R(3) + 1576, R(0));
}

/* 0x80A7C7F0: finalizeState_CloseWait (daEnOnewayGate_c::StateID_CloseWait) */
static void owg_finalizeState_CloseWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1576);
    R(0) = R(0) | 0x8000000u;
    R(0) = R(0) & 0xEFFFFFFFu;
    gm_set_u32(R(3) + 1576, R(0));
}

/* 0x80A7C810: executeState_CloseWait (daEnOnewayGate_c::StateID_CloseWait) */
static void owg_executeState_CloseWait(GM_CTX) {
}

/* 0x80A7C820: initializeState_Open (daEnOnewayGate_c::StateID_Open) */
static void owg_initializeState_Open(GM_CTX) {
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(0) = 0;
    gm_set_u16(R(3) + 1364, R(4));
    gm_set_u16(R(3) + 1366, R(0));
}

/* 0x80A7C840: finalizeState_Open (daEnOnewayGate_c::StateID_Open) */
static void owg_finalizeState_Open(GM_CTX) {
}

/* 0x80A7C850: executeState_Open (daEnOnewayGate_c::StateID_Open) */
static void owg_executeState_Open(GM_CTX) {
    I2_FN(0x80A7C850u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(5) = OWG_RO_3718;
    R(4) = OWG_RO_371C;
    NV_R(29, 0);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(6) = (uint32_t)gm_s16(R(3) + 1366);
    R(7) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(5) + R(7));
    NV_R(30, (uint32_t)gm_s16(R(4) + R(7)));
    R(0) = R(6) + R(0);
    gm_set_u16(R(3) + 1366, R(0));
    R(3) = R(30);
    BL(0x80A7C8A8u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (uint32_t)gm_s16(R(28) + 1366);
    BL(0x80A7C8B4u, abs_802DE514);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(31));
    if (!CR_BIT(ctx, 0)) {
        gm_set_u16(R(28) + 1366, R(30));
        NV_R(29, 1);
    }
    R(3) = (uint32_t)gm_s16(R(28) + 1364);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = (uint32_t)gm_s16(R(28) + 1366);
    R(0) = R(3) + R(0);
    gm_set_u16(R(28) + AC_ANGLE_Z, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OWG_BSS_9828;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7C8F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A7C920: initializeState_OpenWait (daEnOnewayGate_c::StateID_OpenWait) */
static void owg_initializeState_OpenWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1360);
    R(0) = 120;
    gm_set_u16(R(3) + 1280, R(0));
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    if (CR_BIT(ctx, 1)) return;
    R(0) = gm_u32(R(3) + 1576);
    R(0) = R(0) & 0xF7FFFFFFu;
    gm_set_u32(R(3) + 1576, R(0));
}

/* 0x80A7C950: finalizeState_OpenWait (daEnOnewayGate_c::StateID_OpenWait) */
static void owg_finalizeState_OpenWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1576);
    R(0) = R(0) | 0x8000000u;
    gm_set_u32(R(3) + 1576, R(0));
}

/* 0x80A7C960: executeState_OpenWait (daEnOnewayGate_c::StateID_OpenWait) */
static void owg_executeState_OpenWait(GM_CTX) {
    I2_FN(0x80A7C960u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A7C984u, hle_fn_3_D97C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = OWG_BSS_9868;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7C9A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A7C9C0: initializeState_Close (daEnOnewayGate_c::StateID_Close) */
static void owg_initializeState_Close(GM_CTX) {
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(0) = 0;
    gm_set_u16(R(3) + 1364, R(4));
    gm_set_u16(R(3) + 1366, R(0));
}

/* 0x80A7C9E0: finalizeState_Close (daEnOnewayGate_c::StateID_Close) */
static void owg_finalizeState_Close(GM_CTX) {
}

/* 0x80A7C9F0: executeState_Close (daEnOnewayGate_c::StateID_Close) */
static void owg_executeState_Close(GM_CTX) {
    I2_FN(0x80A7C9F0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(5) = OWG_RO_3720;
    R(4) = OWG_RO_3724;
    NV_R(29, 0);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(6) = (uint32_t)gm_s16(R(3) + 1366);
    R(7) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(5) + R(7));
    NV_R(30, (uint32_t)gm_s16(R(4) + R(7)));
    R(0) = R(6) + R(0);
    gm_set_u16(R(3) + 1366, R(0));
    R(3) = R(30);
    BL(0x80A7CA48u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (uint32_t)gm_s16(R(28) + 1366);
    BL(0x80A7CA54u, abs_802DE514);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(31));
    if (!CR_BIT(ctx, 0)) {
        gm_set_u16(R(28) + 1366, R(30));
        NV_R(29, 1);
    }
    R(3) = (uint32_t)gm_s16(R(28) + 1364);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = (uint32_t)gm_s16(R(28) + 1366);
    R(0) = R(3) + R(0);
    gm_set_u16(R(28) + AC_ANGLE_Z, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OWG_BSS_97A8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7CA98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A7CAC0: dtor (vtable + 0x48) */
static void owg_dtor(GM_CTX) {
    I2_FN(0x80A7CAC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1368;
        BL(0x80A7CAF0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A7CAFCu, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A7CB08u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A7CB14u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A7CB24u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A7CB40: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, onewaygate_static_init_7cb40: static initialiser of daEnOnewayGate_c: its state objects CloseWait 0x80B197A8, Open 0x80B197E8, OpenWait 0x80B19828, Close 0x80B19868, each named (0x80B00E30..) and registered for destruction) */
static void owg_staticInit(GM_CTX) {
    I2_FN(0x80A7CB40u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, OWG_PROFILE);
    R(3) = OWG_PTMF;
    NV_R(27, gm_u32(OWG_PTMF));
    R(6) = OWG_PTMF + 12;
    R(5) = OWG_PTMF + 24;
    R(12) = gm_u32(OWG_PTMF + 4);
    NV_R(28, OWG_BSS_9798);
    R(11) = gm_u32(OWG_PTMF + 8);
    R(4) = OWG_STR_CLOSEWAIT;
    R(10) = gm_u32(OWG_PTMF + 12);
    R(3) = OWG_BSS_97A8;
    R(9) = gm_u32(OWG_PTMF + 16);
    R(8) = gm_u32(OWG_PTMF + 20);
    R(7) = gm_u32(OWG_PTMF + 24);
    R(6) = gm_u32(OWG_PTMF + 28);
    R(0) = gm_u32(OWG_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A7CBC4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = OWG_BSS_97A8;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, OWG_DATA_0EB8);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A7CE80;
    R(10) = gm_u32(sp + 128);
    R(5) = OWG_BSS_9798;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(OWG_BSS_97A8, R(30));
    gm_set_u32(OWG_BSS_97B4, R(27));
    gm_set_u32(OWG_BSS_97B8, R(12));
    gm_set_u32(OWG_BSS_97BC, R(11));
    gm_set_u32(OWG_BSS_97C0, R(10));
    gm_set_u32(OWG_BSS_97C4, R(9));
    gm_set_u32(OWG_BSS_97C8, R(8));
    gm_set_u32(OWG_BSS_97CC, R(7));
    gm_set_u32(OWG_BSS_97D0, R(6));
    gm_set_u32(OWG_BSS_97D4, R(0));
    BL(0x80A7CC2Cu, __register_global_object_809A2E40);
    R(3) = OWG_PTMF + 36;
    R(6) = OWG_PTMF + 48;
    R(5) = OWG_PTMF + 60;
    NV_R(27, gm_u32(OWG_PTMF + 36));
    R(12) = gm_u32(OWG_PTMF + 40);
    R(4) = OWG_STR_OPEN;
    R(11) = gm_u32(OWG_PTMF + 44);
    R(3) = OWG_BSS_97E8;
    R(10) = gm_u32(OWG_PTMF + 48);
    R(9) = gm_u32(OWG_PTMF + 52);
    R(8) = gm_u32(OWG_PTMF + 56);
    R(7) = gm_u32(OWG_PTMF + 60);
    R(6) = gm_u32(OWG_PTMF + 64);
    R(0) = gm_u32(OWG_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A7CC8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = OWG_BSS_97E8;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A7CE80;
    R(11) = gm_u32(sp + 112);
    R(5) = OWG_BSS_97D8;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(OWG_BSS_97E8, R(30));
    gm_set_u32(OWG_BSS_97F4, R(27));
    gm_set_u32(OWG_BSS_97F8, R(12));
    gm_set_u32(OWG_BSS_97FC, R(11));
    gm_set_u32(OWG_BSS_9800, R(10));
    gm_set_u32(OWG_BSS_9804, R(9));
    gm_set_u32(OWG_BSS_9808, R(8));
    gm_set_u32(OWG_BSS_980C, R(7));
    gm_set_u32(OWG_BSS_9810, R(6));
    gm_set_u32(OWG_BSS_9814, R(0));
    BL(0x80A7CCE8u, __register_global_object_809A2E40);
    R(3) = OWG_PTMF + 72;
    R(6) = OWG_PTMF + 84;
    R(5) = OWG_PTMF + 96;
    NV_R(27, gm_u32(OWG_PTMF + 72));
    R(12) = gm_u32(OWG_PTMF + 76);
    R(4) = OWG_STR_OPENWAIT;
    R(11) = gm_u32(OWG_PTMF + 80);
    R(3) = OWG_BSS_9828;
    R(10) = gm_u32(OWG_PTMF + 84);
    R(9) = gm_u32(OWG_PTMF + 88);
    R(8) = gm_u32(OWG_PTMF + 92);
    R(7) = gm_u32(OWG_PTMF + 96);
    R(6) = gm_u32(OWG_PTMF + 100);
    R(0) = gm_u32(OWG_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A7CD48u, hle___ct__12dStateBase_cFPCc);
    R(3) = OWG_BSS_9828;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A7CE80;
    R(11) = gm_u32(sp + 76);
    R(5) = OWG_BSS_9818;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(OWG_BSS_9828, R(30));
    gm_set_u32(OWG_BSS_9834, R(27));
    gm_set_u32(OWG_BSS_9838, R(12));
    gm_set_u32(OWG_BSS_983C, R(11));
    gm_set_u32(OWG_BSS_9840, R(10));
    gm_set_u32(OWG_BSS_9844, R(9));
    gm_set_u32(OWG_BSS_9848, R(8));
    gm_set_u32(OWG_BSS_984C, R(7));
    gm_set_u32(OWG_BSS_9850, R(6));
    gm_set_u32(OWG_BSS_9854, R(0));
    BL(0x80A7CDA4u, __register_global_object_809A2E40);
    R(3) = OWG_PTMF + 108;
    R(6) = OWG_PTMF + 120;
    R(5) = OWG_PTMF + 132;
    NV_R(27, gm_u32(OWG_PTMF + 108));
    R(12) = gm_u32(OWG_PTMF + 112);
    R(4) = OWG_STR_CLOSE;
    R(11) = gm_u32(OWG_PTMF + 116);
    R(3) = OWG_BSS_9868;
    R(10) = gm_u32(OWG_PTMF + 120);
    R(9) = gm_u32(OWG_PTMF + 124);
    R(8) = gm_u32(OWG_PTMF + 128);
    R(7) = gm_u32(OWG_PTMF + 132);
    R(6) = gm_u32(OWG_PTMF + 136);
    R(0) = gm_u32(OWG_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A7CE04u, hle___ct__12dStateBase_cFPCc);
    R(3) = OWG_BSS_9868;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A7CE80;
    R(10) = gm_u32(sp + 20);
    R(5) = OWG_BSS_9858;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(OWG_BSS_9868, R(30));
    gm_set_u32(OWG_BSS_9874, R(29));
    gm_set_u32(OWG_BSS_9878, R(12));
    gm_set_u32(OWG_BSS_987C, R(11));
    gm_set_u32(OWG_BSS_9880, R(10));
    gm_set_u32(OWG_BSS_9884, R(9));
    gm_set_u32(OWG_BSS_9888, R(8));
    gm_set_u32(OWG_BSS_988C, R(7));
    gm_set_u32(OWG_BSS_9890, R(6));
    gm_set_u32(OWG_BSS_9894, R(0));
    BL(0x80A7CE60u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnPairObjChild_c (poc, linked 0x80A7D000-0x80A7E22F) */

/* 0x80A7D000: the profile's build (EN_PAIR_OBJ_CHILD): new daEnPairObjChild_c, its constructor inlined */
static void poc_build(GM_CTX) {
    I2_FN(0x80A7D000u);
    R(3) = 19360;
    BL(0x80A7D014u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7D020u, hle_fn_3_DAA90);
    }
}

/* 0x80A7D030: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void poc_fD030(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 19353);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1348);
    LFS(0, POC_RO_3728);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 1;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 9;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A7D08C: (by use) no calls */
static void poc_fD08C(GM_CTX) {
}

/* 0x80A7D090: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void poc_fD090(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 19353);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1348);
    LFS(0, POC_RO_3728);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 2;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 10;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A7D0EC: (by use) no calls */
static void poc_fD0EC(GM_CTX) {
}

/* 0x80A7D0F0: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void poc_fD0F0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 19353);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + 1348);
        LFS(0, POC_RO_3728);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(4);
            R(4) = R(6);
            R(5) = 6;
            hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
        }
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 12;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1348);
    LFS(0, POC_RO_3728);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 5;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 11;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A7D188: (by use) no calls */
static void poc_fD188(GM_CTX) {
}

/* 0x80A7D190: (by use) no calls */
static void poc_fD190(GM_CTX) {
    R(0) = gm_u8(R(3) + 19353);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1348);
    LFS(0, POC_RO_3728);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80A7D1C0: (by use) no calls */
static void poc_fD1C0(GM_CTX) {
    R(0) = gm_u8(R(3) + 19353);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1348);
    LFS(0, POC_RO_3728);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80A7D1F0: (by use) no calls */
static void poc_fD1F0(GM_CTX) {
    int skip_80A7D244 = 0;
    R(0) = gm_u8(R(3) + 19353);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 1348);
        LFS(0, POC_RO_3728);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) skip_80A7D244 = 1;
        if (!skip_80A7D244) {
            R(3) = 1;
            return;
        }
    }
    if (!skip_80A7D244) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 1348);
        LFS(0, POC_RO_3728);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A7D250: (by use) calls search */
static void poc_fD250(GM_CTX) {
    I2_FN(0x80A7D250u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 448;
        BL(0x80A7D290u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u32(R(3) + 4);
        R(4) = gm_u8(R(31) + 19352);
        R(0) = rotl32(R(0), 8) & 0xFFu;
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
}

/* 0x80A7D2B0: (by use) no calls */
static void poc_fD2B0(GM_CTX) {
    R(7) = gm_u32(R(4) + 0);
    LFS(0, R(4) + 1320);
    R(6) = gm_u8(R(4) + 1441);
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(3) + 1316, R(7));
    R(0) = rotl32(R(0), 28) & 0xFu;
    STFS(R(3) + 1348, 0);
    gm_set_u8(R(3) + 19353, R(6));
    gm_set_u32(R(5) + 0, R(0));
}

/* 0x80A7D2E0: (by use) 1 virtual / pointer call */
static void poc_fD2E0(GM_CTX) {
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    R(4) = 0x80AD0000u;
    LFS(2, POC_RO_3728);
    STFS(R(3) + 1332, 2);
    STFS(R(3) + 1336, 2);
    STFS(R(3) + 1340, 1);
    STFS(R(3) + 1344, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A7D310: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void poc_vf280(GM_CTX) {
}

/* 0x80A7D320: (by use) calls set, entry */
static void poc_fD320(GM_CTX) {
    I2_FN(0x80A7D320u);
    R(5) = 0x80A80000u;
    R(6) = 0x80A80000u;
    R(7) = 0x80A80000u;
    R(5) = D_80A7D030;
    R(6) = D_80A7D090;
    NV_R(31, R(3));
    R(4) = R(31);
    R(7) = D_80A7D0F0;
    LFS(1, R(3) + 1332);
    R(8) = 3;
    LFS(3, R(3) + 1340);
    R(9) = 0;
    LFS(2, R(3) + 1336);
    R(10) = 0;
    LFS(4, R(3) + 1344);
    R(3) = R(3) + 1352;
    BL(0x80A7D374u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = 0x80A80000u;
    R(5) = 0x80A80000u;
    R(4) = 0x80A80000u;
    R(0) = 1;
    R(3) = D_80A7D190;
    R(5) = D_80A7D1C0;
    R(4) = D_80A7D1F0;
    gm_set_u32(R(31) + 1428, R(3));
    R(3) = R(31) + 1352;
    gm_set_u32(R(31) + 1432, R(5));
    gm_set_u32(R(31) + 1436, R(4));
    gm_set_u32(R(31) + 1560, R(0));
    BL(0x80A7D3A8u, hle_entry__9dBg_ctr_cFv);
}

/* 0x80A7D3C0: (by use) calls calc */
static void poc_fD3C0(GM_CTX) {
    R(3) = R(3) + 1352;
    hle_calc__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x80A7D3D0: (by use) no calls */
static void poc_fD3D0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(5) = POC_RO_3728;
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    LFS(5, POC_RO_372C);
    R(0) = gm_u8(R(3) + 19353);
    FS(4, F(5) * F(1));
    FS(3, F(5) * F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(0, F(5) * F(2));
    STFS(R(3) + 1580, 4);
    STFS(R(3) + 1584, 3);
    STFS(R(3) + 1588, 4);
    STFS(R(3) + 1592, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        LFS(3, POC_RO_3738);
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = POC_RO_3740; FU(5) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(4) = ld64(base, ea_); }
        LFS(0, POC_RO_373C);
        FS(4, F(4) - F(5));
        LFS(6, POC_RO_3730);
        LFS(5, POC_RO_3734);
        STFS(R(3) + 800, 6);
        FS(0, F(0) * F(4));
        STFS(R(3) + 804, 5);
        FS(0, F(3) + F(0));
        STFS(R(3) + 796, 3);
        STFS(R(3) + 792, 0);
    } else {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        LFS(5, POC_RO_3738);
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = POC_RO_3740; FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(3) = ld64(base, ea_); }
        LFS(0, POC_RO_373C);
        FS(3, F(3) - F(4));
        LFS(6, POC_RO_3730);
        LFS(4, POC_RO_3734);
        STFS(R(3) + 800, 6);
        FS(0, F(0) * F(3));
        STFS(R(3) + 804, 4);
        FS(0, F(5) + F(0));
        STFS(R(3) + 792, 5);
        STFS(R(3) + 796, 0);
    }
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    LFS(3, POC_RO_372C);
    LFS(0, POC_RO_3728);
    FS(1, F(3) * F(1));
    STFS(R(3) + 216, 0);
    FS(0, F(3) * F(2));
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 0);
}

/* 0x80A7D4C0: create (vtable + 0x8) */
static void poc_create(GM_CTX) {
    I2_FN(0x80A7D4C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, POC_RO_3728);
    NV_R(29, R(3));
    LFS(0, POC_RO_3748);
    R(0) = gm_u32(R(3) + 4);
    LFS(1, R(3) + AC_POS_Z);
    R(4) = R(0) & 0xFu;
    LFS(3, R(3) + AC_POS_X);
    R(5) = R(4) + 1;
    LFS(2, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 8) & 0xFFu;
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
    STFS(R(3) + 1320, 3);
    STFS(R(3) + 1324, 2);
    STFS(R(3) + 1328, 1);
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u32(R(3) + 1316, R(4));
    gm_set_u8(R(3) + 19352, R(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = 2;
    }
    R(0) = gm_u32(R(3) + 4);
    gm_set_u8(R(3) + 19354, R(5));
    R(4) = rotl32(R(0), 28) & 0xFu;
    R(6) = R(4) + 1;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 2);
    if (CR_BIT(ctx, 0)) {
        R(6) = 2;
    }
    R(4) = 0x43300000u;
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(5));
    R(0) = R(6) ^ 0x80000000u;
    { uint32_t ea_ = POC_RO_3750; FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(4));
    LFS(2, POC_RO_374C);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(0));
    FS(1, F(0) - F(3));
    gm_set_u32(sp + 24, R(4));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(31, F(2) * F(1));
    gm_set_u8(R(3) + 19355, R(6));
    R(3) = R(29);
    FS(0, F(0) - F(3));
    FU(1) = FU(31);
    FS(30, F(2) * F(0));
    FU(2) = FU(30);
    BL(0x80A7D5A8u, hle_fn_3_DA510);
    R(5) = 0x80B00000u;
    { uint32_t ea_ = POC_DATA_0EFC; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(3) = R(29);
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(29) + 1600, R(0));
    gm_set_u32(R(29) + 1596, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(29) + 1604, R(0));
    BL(0x80A7D5CCu, hle_fn_3_DA480);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POC_BSS_99B0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D5F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(29);
        R(5) = sp + 8;
        BL(0x80A7D604u, hle_fn_3_DA4E0);
        FU(1) = FU(31);
        R(4) = gm_u32(sp + 8);
        FU(2) = FU(30);
        R(3) = R(29);
        BL(0x80A7D618u, hle_fn_3_DA600);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 660);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D62Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        NV_R(31, R(3));
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 656);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D644u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u8(R(29) + 19354);
        R(6) = R(3) & 0xFFFFu;
        R(5) = gm_u8(R(29) + 19355);
        R(7) = R(31);
        LFS(1, POC_RO_3728);
        R(3) = R(29) + 1608;
        R(4) = (uint32_t)(int8_t)R(4);
        R(5) = (uint32_t)(int8_t)R(5);
        BL(0x80A7D668u, fn_800BFC60);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POC_BSS_99F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D684u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A7D6C0: (by use) referenced from 0x80B00F04 (a callback); no calls */
static void poc_callback_D6C0(GM_CTX) {
}

/* 0x80A7D6D0: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void poc_vf290(GM_CTX) {
    R(3) = 0;
}

/* 0x80A7D6E0: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void poc_vf294(GM_CTX) {
    R(3) = 0;
}

/* 0x80A7D6F0: execute (vtable + 0x20) */
static void poc_execute(GM_CTX) {
    I2_FN(0x80A7D6F0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A7D70Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D730u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A7D750: draw (vtable + 0x2C) */
static void poc_draw(GM_CTX) {
    I2_FN(0x80A7D750u);
    R(12) = R(3) + 1596;
    BL(0x80A7D764u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = 1;
}

/* 0x80A7D780: doDelete (vtable + 0x14) */
static void poc_doDelete(GM_CTX) {
    I2_FN(0x80A7D780u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 1352;
        BL(0x80A7D7B0u, hle_release__9dBg_ctr_cFv);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 652);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D7C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A7D7E0: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void poc_vf28C(GM_CTX) {
}

/* 0x80A7D7F0: isOutOfView (vtable + 0x60) (dEn_c's slot: isOutOfView) */
static void poc_isOutOfView(GM_CTX) {
    R(0) = gm_u32(R(3) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(7) = 0x80B20000u;
    R(0) = gm_u8(POC_BSS_9A60);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        R(6) = 0x80B20000u;
        LFS(1, POC_RO_3758);
        R(5) = POC_BSS_9A68;
        LFS(0, POC_RO_375C);
        R(0) = 1;
        STFS(POC_BSS_9A68, 1);
        STFS(POC_BSS_9A6C, 1);
        STFS(POC_BSS_9A70, 0);
        STFS(POC_BSS_9A74, 0);
        gm_set_u8(POC_BSS_9A60, R(0));
    }
    R(5) = 0x80B20000u;
    R(6) = gm_u8(R(3) + 841);
    R(4) = R(3) + 1580;
    R(3) = R(3) + 172;
    R(5) = POC_BSS_9A68;
    screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0(ctx, base); return;
}

/* 0x80A7D85C: (by use) no calls */
static void poc_fD85C(GM_CTX) {
}

/* 0x80A7D860: (by use) calls __ct, __construct_array */
static void poc_fD860(GM_CTX) {
    I2_FN(0x80A7D860u);
    NV_R(30, R(3));
    BL(0x80A7D87Cu, hle___ct__5dEn_cFv);
    R(4) = 0x80B00000u;
    R(3) = R(30) + 1352;
    R(4) = POC_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80A7D890u, hle___ct__9dBg_ctr_cFv);
    NV_R(31, R(30) + 1608);
    R(3) = R(31);
    BL(0x80A7D89Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(4) = 0x80A70000u;
    R(5) = 0x80A70000u;
    R(3) = R(31) + 28;
    R(6) = 8848;
    R(4) = D_80A77D30;
    R(5) = D_80A77EA0;
    R(7) = 2;
    BL(0x80A7D8BCu, __construct_array_802DC9A0);
    R(0) = 0;
    gm_set_u32(R(30) + 1316, R(0));
    R(3) = R(30);
}

/* 0x80A7D8E0: initializeState_Searchparent (daEnPairObjChild_c::StateID_Searchparent) */
static void poc_initializeState_Searchparent(GM_CTX) {
}

/* 0x80A7D8F0: finalizeState_Searchparent (daEnPairObjChild_c::StateID_Searchparent) */
static void poc_finalizeState_Searchparent(GM_CTX) {
}

/* 0x80A7D900: executeState_Searchparent (daEnPairObjChild_c::StateID_Searchparent) */
static void poc_executeState_Searchparent(GM_CTX) {
    I2_FN(0x80A7D900u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80A7D91Cu, hle_fn_3_DA480);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(5) = sp + 8;
        BL(0x80A7D934u, hle_fn_3_DA4E0);
        R(3) = gm_u8(R(30) + 19354);
        R(5) = 0x43300000u;
        R(0) = gm_u8(R(30) + 19355);
        R(6) = 0x80AD0000u;
        R(4) = (uint32_t)(int8_t)R(3);
        R(3) = 0x80AD0000u;
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(4));
        R(0) = (uint32_t)(int8_t)R(0);
        LFS(2, POC_RO_374C);
        gm_set_u32(sp + 16, R(5));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = POC_RO_3750; FU(3) = ld64(base, ea_); }
        R(3) = R(30);
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 28, R(0));
        FS(1, F(0) - F(3));
        R(4) = gm_u32(sp + 8);
        gm_set_u32(sp + 24, R(5));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        FS(0, F(0) - F(3));
        FS(2, F(2) * F(0));
        BL(0x80A7D994u, hle_fn_3_DA600);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 660);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D9A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        NV_R(31, R(3));
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 656);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7D9C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u8(R(30) + 19354);
        R(7) = 0x80AD0000u;
        R(5) = gm_u8(R(30) + 19355);
        R(6) = R(3) & 0xFFFFu;
        LFS(1, POC_RO_3728);
        R(7) = R(31);
        R(3) = R(30) + 1608;
        R(4) = (uint32_t)(int8_t)R(4);
        R(5) = (uint32_t)(int8_t)R(5);
        BL(0x80A7D9E8u, fn_800BFC60);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POC_BSS_99F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7DA04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80A7DA0Cu, hle_fn_3_DA5F0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7DA20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(30) + AC_POS_X);
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + AC_POS_Z);
        STFS(R(30) + 19332, 2);
        STFS(R(30) + 19336, 1);
        STFS(R(30) + 19340, 0);
    }
}

/* 0x80A7DA50: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void poc_vf288(GM_CTX) {
}

/* 0x80A7DA60: initializeState_Move (daEnPairObjChild_c::StateID_Move) */
static void poc_initializeState_Move(GM_CTX) {
    I2_FN(0x80A7DA60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A7DA78u, hle_fn_3_DA550);
    R(3) = gm_u8(R(31) + 19354);
    R(5) = 0x43300000u;
    R(0) = gm_u8(R(31) + 19355);
    R(7) = 0x80AD0000u;
    R(3) = (uint32_t)(int8_t)R(3);
    R(4) = 0x80AD0000u;
    R(6) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 8, R(5));
    R(0) = (uint32_t)(int8_t)R(0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    gm_set_u32(sp + 12, R(6));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = POC_RO_3750; FU(3) = ld64(base, ea_); }
    R(3) = R(31);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    FS(1, F(0) - F(3));
    LFS(2, POC_RO_374C);
    gm_set_u32(sp + 16, R(5));
    R(12) = gm_u32(R(12) + 644);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(1, F(2) * F(1));
    FS(0, F(0) - F(3));
    FS(2, F(2) * F(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DAE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B00000u;
    { uint32_t ea_ = POC_DATA_0F08; R(3) = gm_u32(ea_); R(4) = ea_; }
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(31) + 1600, R(0));
    gm_set_u32(R(31) + 1596, R(3));
    R(0) = gm_u32(R(4) + 8);
    gm_set_u32(R(31) + 1604, R(0));
}

/* 0x80A7DB10: vf284 (vtable + 0x284) (past dEn_c's slots: the class's own) */
static void poc_vf284(GM_CTX) {
}

/* 0x80A7DB20: (by use) referenced from 0x80B00F10 (a callback); calls fn_800BFD80 */
static void poc_callback_DB20(GM_CTX) {
    R(3) = R(3) + 1608;
    fn_800BFD80(ctx, base); return;
}

/* 0x80A7DB30: finalizeState_Move (daEnPairObjChild_c::StateID_Move) */
static void poc_finalizeState_Move(GM_CTX) {
}

/* 0x80A7DB40: executeState_Move (daEnPairObjChild_c::StateID_Move) */
static void poc_executeState_Move(GM_CTX) {
    I2_FN(0x80A7DB40u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1316);
    BL(0x80A7DB5Cu, hle_search__7fBase_cFUi);
    R(0) = gm_u8(R(31) + 19353);
    LFS(1, R(3) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 1320);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_X, 0);
    } else {
        LFS(0, R(31) + 1324);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
    }
    LFS(0, R(3) + 1320);
    STFS(R(31) + 1348, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DBA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = POC_BSS_9AC8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DBB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POC_BSS_9A30;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7DBE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A7DBECu, hle_fn_3_DA5F0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DC00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + AC_POS_X);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_POS_Z);
    STFS(R(31) + 19332, 2);
    STFS(R(31) + 19336, 1);
    STFS(R(31) + 19340, 0);
}

/* 0x80A7DC30: initializeState_Vanish (daEnPairObjChild_c::StateID_Vanish) */
static void poc_initializeState_Vanish(GM_CTX) {
    I2_FN(0x80A7DC30u);
    R(5) = 0x80B00000u;
    NV_R(31, R(3));
    { uint32_t ea_ = POC_DATA_0F14; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1600, R(0));
    gm_set_u32(R(3) + 1596, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1604, R(0));
    R(3) = R(3) + 1352;
    BL(0x80A7DC68u, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DC7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A7DC90: finalizeState_Vanish (daEnPairObjChild_c::StateID_Vanish) */
static void poc_finalizeState_Vanish(GM_CTX) {
}

/* 0x80A7DCA0: executeState_Vanish (daEnPairObjChild_c::StateID_Vanish) */
static void poc_executeState_Vanish(GM_CTX) {
    I2_FN(0x80A7DCA0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1316);
    BL(0x80A7DCBCu, hle_search__7fBase_cFUi);
    R(0) = gm_u8(R(31) + 19353);
    LFS(1, R(3) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 1320);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_X, 0);
    } else {
        LFS(0, R(31) + 1324);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
    }
    LFS(0, R(3) + 1320);
    STFS(R(31) + 1348, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DD00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = POC_BSS_9AC8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DD18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POC_BSS_99F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7DD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A7DD4Cu, hle_fn_3_DA5F0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7DD60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + AC_POS_X);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_POS_Z);
    STFS(R(31) + 19332, 2);
    STFS(R(31) + 19336, 1);
    STFS(R(31) + 19340, 0);
}

/* 0x80A7DD90: dtor (vtable + 0x48) */
static void poc_dtor(GM_CTX) {
    I2_FN(0x80A7DD90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x648u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80A70000u;
            R(3) = R(31) + 28;
            R(4) = D_80A77EA0;
            R(5) = 8848;
            R(6) = 2;
            BL(0x80A7DDD8u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x80A7DDE4u, __dt__16dHeapAllocator_cFv_80069060);
        }
        R(3) = R(29) + 1352;
        R(4) = -1;
        BL(0x80A7DDF0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A7DDFCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7DE0Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A7DE30: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, pairobjchild_static_init_7de30: static initialiser of daEnPairObjChild_c: its state objects Searchparent 0x80B199B0, Move 0x80B199F0, Vanish 0x80B19A30, each named (0x80B01224..) and registered for destruction) */
static void poc_staticInit(GM_CTX) {
    I2_FN(0x80A7DE30u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, POC_PROFILE);
    R(3) = POC_PTMF;
    NV_R(27, gm_u32(POC_PTMF));
    R(6) = POC_PTMF + 12;
    R(5) = POC_PTMF + 24;
    R(12) = gm_u32(POC_PTMF + 4);
    NV_R(28, POC_BSS_99A0);
    R(11) = gm_u32(POC_PTMF + 8);
    R(4) = POC_STR_SEARCHPARENT;
    R(10) = gm_u32(POC_PTMF + 12);
    R(3) = POC_BSS_99B0;
    R(9) = gm_u32(POC_PTMF + 16);
    R(8) = gm_u32(POC_PTMF + 20);
    R(7) = gm_u32(POC_PTMF + 24);
    R(6) = gm_u32(POC_PTMF + 28);
    R(0) = gm_u32(POC_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A7DEB4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = POC_BSS_99B0;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, POC_DATA_1298);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A7E0B0;
    R(10) = gm_u32(sp + 92);
    R(5) = POC_BSS_99A0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(POC_BSS_99B0, R(30));
    gm_set_u32(POC_BSS_99BC, R(27));
    gm_set_u32(POC_BSS_99C0, R(12));
    gm_set_u32(POC_BSS_99C4, R(11));
    gm_set_u32(POC_BSS_99C8, R(10));
    gm_set_u32(POC_BSS_99CC, R(9));
    gm_set_u32(POC_BSS_99D0, R(8));
    gm_set_u32(POC_BSS_99D4, R(7));
    gm_set_u32(POC_BSS_99D8, R(6));
    gm_set_u32(POC_BSS_99DC, R(0));
    BL(0x80A7DF1Cu, __register_global_object_809A2E40);
    R(3) = POC_PTMF + 36;
    R(6) = POC_PTMF + 48;
    R(5) = POC_PTMF + 60;
    NV_R(27, gm_u32(POC_PTMF + 36));
    R(12) = gm_u32(POC_PTMF + 40);
    R(4) = POC_STR_MOVE;
    R(11) = gm_u32(POC_PTMF + 44);
    R(3) = POC_BSS_99F0;
    R(10) = gm_u32(POC_PTMF + 48);
    R(9) = gm_u32(POC_PTMF + 52);
    R(8) = gm_u32(POC_PTMF + 56);
    R(7) = gm_u32(POC_PTMF + 60);
    R(6) = gm_u32(POC_PTMF + 64);
    R(0) = gm_u32(POC_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A7DF7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = POC_BSS_99F0;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A7E0B0;
    R(11) = gm_u32(sp + 76);
    R(5) = POC_BSS_99E0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(POC_BSS_99F0, R(30));
    gm_set_u32(POC_BSS_99FC, R(27));
    gm_set_u32(POC_BSS_9A00, R(12));
    gm_set_u32(POC_BSS_9A04, R(11));
    gm_set_u32(POC_BSS_9A08, R(10));
    gm_set_u32(POC_BSS_9A0C, R(9));
    gm_set_u32(POC_BSS_9A10, R(8));
    gm_set_u32(POC_BSS_9A14, R(7));
    gm_set_u32(POC_BSS_9A18, R(6));
    gm_set_u32(POC_BSS_9A1C, R(0));
    BL(0x80A7DFD8u, __register_global_object_809A2E40);
    R(3) = POC_PTMF + 72;
    R(6) = POC_PTMF + 84;
    R(5) = POC_PTMF + 96;
    NV_R(27, gm_u32(POC_PTMF + 72));
    R(12) = gm_u32(POC_PTMF + 76);
    R(4) = POC_STR_VANISH;
    R(11) = gm_u32(POC_PTMF + 80);
    R(3) = POC_BSS_9A30;
    R(10) = gm_u32(POC_PTMF + 84);
    R(9) = gm_u32(POC_PTMF + 88);
    R(8) = gm_u32(POC_PTMF + 92);
    R(7) = gm_u32(POC_PTMF + 96);
    R(6) = gm_u32(POC_PTMF + 100);
    R(0) = gm_u32(POC_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A7E038u, hle___ct__12dStateBase_cFPCc);
    R(3) = POC_BSS_9A30;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A7E0B0;
    R(10) = gm_u32(sp + 20);
    R(5) = POC_BSS_9A20;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(POC_BSS_9A30, R(30));
    gm_set_u32(POC_BSS_9A3C, R(29));
    gm_set_u32(POC_BSS_9A40, R(12));
    gm_set_u32(POC_BSS_9A44, R(11));
    gm_set_u32(POC_BSS_9A48, R(10));
    gm_set_u32(POC_BSS_9A4C, R(9));
    gm_set_u32(POC_BSS_9A50, R(8));
    gm_set_u32(POC_BSS_9A54, R(7));
    gm_set_u32(POC_BSS_9A58, R(6));
    gm_set_u32(POC_BSS_9A5C, R(0));
    BL(0x80A7E094u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnPairObjChildToride_c (pot, linked 0x80A7E230-0x80A7E32F) */

/* 0x80A7E230: the profile's build (EN_PAIR_OBJ_CHILD_TORIDE): new daEnPairObjChildToride_c, its constructor inlined */
static void pot_build(GM_CTX) {
    I2_FN(0x80A7E230u);
    R(3) = 19360;
    BL(0x80A7E248u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7E258u, hle_fn_3_DAA90);
        R(3) = POT_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A7E280: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void pot_vf294(GM_CTX) {
    R(3) = 1;
}

/* 0x80A7E290: dtor (vtable + 0x48) */
static void pot_dtor(GM_CTX) {
    I2_FN(0x80A7E290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x648u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80A70000u;
                R(3) = R(31) + 28;
                R(4) = D_80A77EA0;
                R(5) = 8848;
                R(6) = 2;
                BL(0x80A7E2DCu, __destroy_arr_802DCA98);
                R(3) = R(31);
                R(4) = -1;
                BL(0x80A7E2E8u, __dt__16dHeapAllocator_cFv_80069060);
            }
            R(3) = R(29) + 1352;
            R(4) = -1;
            BL(0x80A7E2F4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A7E300u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7E310u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== daEnPairObjParent_c (pop, linked 0x80A7E330-0x80A7EDCF) */

/* 0x80A7E330: the profile's build (EN_PAIR_OBJ_PARENT): new daEnPairObjParent_c, its constructor inlined */
static void pop_build(GM_CTX) {
    I2_FN(0x80A7E330u);
    R(3) = 1448;
    BL(0x80A7E350u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7E360u, hle___ct__5dEn_cFv);
        R(3) = 0x80B00000u;
        R(4) = 0x80AD0000u;
        R(3) = POP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        LFS(0, POP_RO_3760);
        NV_R(29, R(30) + 1324);
        STFS(R(30) + 1316, 0);
        R(3) = POP_DATA_A298;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1324, R(3));
        R(6) = POP_DATA_9B28;
        R(7) = 0x80B00000u;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1328, R(6));
        R(7) = POP_DATA_A2C8;
        R(6) = 0x80370000u;
        R(3) = POP_DATA_A2E0;
        gm_set_u32(R(30) + 1332, R(7));
        NV_R(31, 0);
        R(4) = R(29) + 4;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1336, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1344, R(31));
        BL(0x80A7E3D0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(3) = POP_DATA_A268;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u8(R(30) + 1444, R(31));
    }
    R(3) = R(30);
}

/* 0x80A7E400: (by use) calls fn_800D7980, fn_800D7880; 3 virtual / pointer calls */
static void pop_fE400(GM_CTX) {
    I2_FN(0x80A7E400u);
    int skip_80A7E478 = 0;
    int skip_80A7E480 = 0;
    int skip_R0000 = 0;
    NV_R(31, POP_BSS_9A78);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(4), 29) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 28) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_R0000 = 1;
        if (!skip_R0000) {
            R(0) = rotl32(R(4), 13) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80A7E478 = 1;
            if (!skip_80A7E478) {
                R(3) = R(3) + 1324;
                BL(0x80A7E474u, fn_800D7980);
                skip_80A7E480 = 1;
            }
        }
    }
    if (!skip_80A7E478 && !skip_80A7E480 && !skip_R0000) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = POP_BSS_9B08;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7E440u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (!skip_80A7E478 && !skip_80A7E480) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = POP_BSS_9A88;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7E460u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (!skip_80A7E480) {
        R(3) = R(3) + 1324;
        BL(0x80A7E480u, hle_fn_800D7880);
    }
    LFS(0, R(30) + 1416);
    R(3) = R(30);
    LFS(1, R(30) + 1420);
    R(4) = POP_BSS_9B48;
    STFS(R(30) + 1316, 0);
    STFS(R(30) + 1320, 1);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7E4A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A7E4C0: create (vtable + 0x8) */
static void pop_create(GM_CTX) {
    I2_FN(0x80A7E4C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(3) + 1324;
    R(4) = rotl32(R(0), 28) & 0xFu;
    R(5) = rotl32(R(0), 16) & 0x3u;
    R(6) = rotl32(R(0), 24) & 0xFu;
    R(7) = rotl32(R(0), 20) & 0xFu;
    R(8) = R(0) & 0x3u;
    BL(0x80A7E4F4u, hle_fn_800D77D0);
    LFS(0, R(31) + 1416);
    R(3) = 1;
    LFS(1, R(31) + 1420);
    STFS(R(31) + 1316, 0);
    STFS(R(31) + 1320, 1);
}

/* 0x80A7E520: execute (vtable + 0x20) */
static void pop_execute(GM_CTX) {
    I2_FN(0x80A7E520u);
    int skip_80A7E598 = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1444);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 12) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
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
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + FB_VTABLE);
                R(4) = POP_BSS_9AC8;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7E58Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A7E598 = 1;
            }
        }
        if (!skip_80A7E598) {
            R(3) = R(31);
            BL(0x80A7E598u, hle_fn_3_DB630);
        }
        R(0) = 1;
        gm_set_u8(R(31) + 1444, R(0));
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7E5B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A7E5D0: initializeState_Still (daEnPairObjParent_c::StateID_Still) */
static void pop_initializeState_Still(GM_CTX) {
}

/* 0x80A7E5E0: finalizeState_Still (daEnPairObjParent_c::StateID_Still) */
static void pop_finalizeState_Still(GM_CTX) {
}

/* 0x80A7E5F0: executeState_Still (daEnPairObjParent_c::StateID_Still) */
static void pop_executeState_Still(GM_CTX) {
}

/* 0x80A7E600: initializeState_Vanish (daEnPairObjParent_c::StateID_Vanish) */
static void pop_initializeState_Vanish(GM_CTX) {
}

/* 0x80A7E610: finalizeState_Vanish (daEnPairObjParent_c::StateID_Vanish) */
static void pop_finalizeState_Vanish(GM_CTX) {
}

/* 0x80A7E620: executeState_Vanish (daEnPairObjParent_c::StateID_Vanish) */
static void pop_executeState_Vanish(GM_CTX) {
    I2_FN(0x80A7E620u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(D_8042A078);
    R(5) = gm_u32(R(3) + 856);
    R(0) = gm_u32(R(4) + 0);
    R(6) = gm_u32(R(3) + 860);
    R(4) = gm_u32(R(4) + 4);
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(4), 28) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + FB_VTABLE);
            R(4) = POP_BSS_9A88;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7E680u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = rotl32(R(4), 13) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(3) + 1324;
                BL(0x80A7E694u, fn_800D7980);
                LFS(0, R(31) + 1416);
                R(4) = 0x80B20000u;
                LFS(1, R(31) + 1420);
                R(3) = R(31);
                STFS(R(31) + 1316, 0);
                R(4) = POP_BSS_9B48;
                STFS(R(31) + 1320, 1);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7E6C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = R(3) + 1324;
                BL(0x80A7E6CCu, hle_fn_800D79B0);
                LFS(0, R(31) + 1416);
                R(4) = 0x80B20000u;
                LFS(1, R(31) + 1420);
                R(3) = R(31);
                STFS(R(31) + 1316, 0);
                R(4) = POP_BSS_9B48;
                STFS(R(31) + 1320, 1);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7E6F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A7E710: initializeState_MoveForever (daEnPairObjParent_c::StateID_MoveForever) */
static void pop_initializeState_MoveForever(GM_CTX) {
    int skip_80A7E748 = 0;
    R(6) = gm_u32(R(3) + 4);
    R(4) = 0x802F0000u;
    R(5) = 0x80AD0000u;
    R(0) = rotl32(R(6), 2) & 0xCu;
    R(4) = D_802F2C48;
    LFS(1, R(4) + R(0));
    R(0) = rotl32(R(6), 16) & 0x3u;
    LFS(0, POP_RO_3760);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(3) + 1316, 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) skip_80A7E748 = 1;
    }
    if (!skip_80A7E748) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    STFS(R(3) + 1320, 1);
}

/* 0x80A7E750: finalizeState_MoveForever (daEnPairObjParent_c::StateID_MoveForever) */
static void pop_finalizeState_MoveForever(GM_CTX) {
}

/* 0x80A7E760: executeState_MoveForever (daEnPairObjParent_c::StateID_MoveForever) */
static void pop_executeState_MoveForever(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 11) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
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
        if (!CR_BIT(ctx, 2)) return;
    }
    R(5) = 0x80430000u;
    LFS(2, R(3) + 1316);
    R(5) = gm_u32(D_80429DD0);
    R(4) = 0x80AD0000u;
    LFS(0, R(3) + 1320);
    R(5) = R(5) + 0x90000u;
    FS(2, F(2) + F(0));
    LFS(1, R(5) - 352);
    LFS(0, POP_RO_3760);
    for (;;) {                                  /* (entered at its test) */
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        FS(2, F(2) + F(1));
    }
    for (;;) {                                  /* (entered at its test) */
        cr_fcmp(ctx, 0, F(2), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
        FS(2, F(2) - F(1));
    }
    STFS(R(3) + 1316, 2);
}

/* 0x80A7E7F0: initializeState_MoveNormal (daEnPairObjParent_c::StateID_MoveNormal) */
static void pop_initializeState_MoveNormal(GM_CTX) {
}

/* 0x80A7E800: finalizeState_MoveNormal (daEnPairObjParent_c::StateID_MoveNormal) */
static void pop_finalizeState_MoveNormal(GM_CTX) {
}

/* 0x80A7E810: executeState_MoveNormal (daEnPairObjParent_c::StateID_MoveNormal) */
static void pop_executeState_MoveNormal(GM_CTX) {
    I2_FN(0x80A7E810u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 11) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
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
            return;
        }
    }
    R(3) = R(3) + 1324;
    BL(0x80A7E860u, hle_fn_800D7820);
    LFS(0, R(31) + 1416);
    LFS(1, R(31) + 1420);
    STFS(R(31) + 1316, 0);
    STFS(R(31) + 1320, 1);
}

/* 0x80A7E890: dtor (vtable + 0x48) */
static void pop_dtor(GM_CTX) {
    I2_FN(0x80A7E890u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x52Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80A7E8D4u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A7E8E0u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A7E8F0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A7E910: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, pairobjparent_static_init_7e910: static initialiser of daEnPairObjParent_c: its state objects Still 0x80B19A88, Vanish 0x80B19AC8, MoveForever 0x80B19B08, MoveNormal 0x80B19B48, each named (0x80B019A8..) and registered for destruction) */
static void pop_staticInit(GM_CTX) {
    I2_FN(0x80A7E910u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B00000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, POP_PROFILE);
    R(3) = POP_PTMF;
    NV_R(27, gm_u32(POP_PTMF));
    R(6) = POP_PTMF + 12;
    R(5) = POP_PTMF + 24;
    R(12) = gm_u32(POP_PTMF + 4);
    NV_R(29, POP_BSS_9A78);
    R(11) = gm_u32(POP_PTMF + 8);
    R(4) = POP_STR_STILL;
    R(10) = gm_u32(POP_PTMF + 12);
    R(3) = POP_BSS_9A88;
    R(9) = gm_u32(POP_PTMF + 16);
    R(8) = gm_u32(POP_PTMF + 20);
    R(7) = gm_u32(POP_PTMF + 24);
    R(6) = gm_u32(POP_PTMF + 28);
    R(0) = gm_u32(POP_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A7E994u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = POP_BSS_9A88;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, POP_DATA_1A48);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A7EC50;
    R(10) = gm_u32(sp + 128);
    R(5) = POP_BSS_9A78;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(POP_BSS_9A88, R(30));
    gm_set_u32(POP_BSS_9A94, R(27));
    gm_set_u32(POP_BSS_9A98, R(12));
    gm_set_u32(POP_BSS_9A9C, R(11));
    gm_set_u32(POP_BSS_9AA0, R(10));
    gm_set_u32(POP_BSS_9AA4, R(9));
    gm_set_u32(POP_BSS_9AA8, R(8));
    gm_set_u32(POP_BSS_9AAC, R(7));
    gm_set_u32(POP_BSS_9AB0, R(6));
    gm_set_u32(POP_BSS_9AB4, R(0));
    BL(0x80A7E9FCu, __register_global_object_809A2E40);
    R(3) = POP_PTMF + 36;
    R(6) = POP_PTMF + 48;
    R(5) = POP_PTMF + 60;
    NV_R(27, gm_u32(POP_PTMF + 36));
    R(12) = gm_u32(POP_PTMF + 40);
    R(4) = POP_STR_VANISH;
    R(11) = gm_u32(POP_PTMF + 44);
    R(3) = POP_BSS_9AC8;
    R(10) = gm_u32(POP_PTMF + 48);
    R(9) = gm_u32(POP_PTMF + 52);
    R(8) = gm_u32(POP_PTMF + 56);
    R(7) = gm_u32(POP_PTMF + 60);
    R(6) = gm_u32(POP_PTMF + 64);
    R(0) = gm_u32(POP_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A7EA5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = POP_BSS_9AC8;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A7EC50;
    R(11) = gm_u32(sp + 112);
    R(5) = POP_BSS_9AB8;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(POP_BSS_9AC8, R(30));
    gm_set_u32(POP_BSS_9AD4, R(27));
    gm_set_u32(POP_BSS_9AD8, R(12));
    gm_set_u32(POP_BSS_9ADC, R(11));
    gm_set_u32(POP_BSS_9AE0, R(10));
    gm_set_u32(POP_BSS_9AE4, R(9));
    gm_set_u32(POP_BSS_9AE8, R(8));
    gm_set_u32(POP_BSS_9AEC, R(7));
    gm_set_u32(POP_BSS_9AF0, R(6));
    gm_set_u32(POP_BSS_9AF4, R(0));
    BL(0x80A7EAB8u, __register_global_object_809A2E40);
    R(3) = POP_PTMF + 72;
    R(6) = POP_PTMF + 84;
    R(5) = POP_PTMF + 96;
    NV_R(27, gm_u32(POP_PTMF + 72));
    R(12) = gm_u32(POP_PTMF + 76);
    R(4) = POP_STR_MOVEFOREVER;
    R(11) = gm_u32(POP_PTMF + 80);
    R(3) = POP_BSS_9B08;
    R(10) = gm_u32(POP_PTMF + 84);
    R(9) = gm_u32(POP_PTMF + 88);
    R(8) = gm_u32(POP_PTMF + 92);
    R(7) = gm_u32(POP_PTMF + 96);
    R(6) = gm_u32(POP_PTMF + 100);
    R(0) = gm_u32(POP_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A7EB18u, hle___ct__12dStateBase_cFPCc);
    R(3) = POP_BSS_9B08;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A7EC50;
    R(11) = gm_u32(sp + 76);
    R(5) = POP_BSS_9AF8;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(POP_BSS_9B08, R(30));
    gm_set_u32(POP_BSS_9B14, R(27));
    gm_set_u32(POP_BSS_9B18, R(12));
    gm_set_u32(POP_BSS_9B1C, R(11));
    gm_set_u32(POP_BSS_9B20, R(10));
    gm_set_u32(POP_BSS_9B24, R(9));
    gm_set_u32(POP_BSS_9B28, R(8));
    gm_set_u32(POP_BSS_9B2C, R(7));
    gm_set_u32(POP_BSS_9B30, R(6));
    gm_set_u32(POP_BSS_9B34, R(0));
    BL(0x80A7EB74u, __register_global_object_809A2E40);
    R(3) = POP_PTMF + 108;
    R(6) = POP_PTMF + 120;
    R(5) = POP_PTMF + 132;
    NV_R(27, gm_u32(POP_PTMF + 108));
    R(12) = gm_u32(POP_PTMF + 112);
    R(4) = POP_STR_MOVENORMAL;
    R(11) = gm_u32(POP_PTMF + 116);
    R(3) = POP_BSS_9B48;
    R(10) = gm_u32(POP_PTMF + 120);
    R(9) = gm_u32(POP_PTMF + 124);
    R(8) = gm_u32(POP_PTMF + 128);
    R(7) = gm_u32(POP_PTMF + 132);
    R(6) = gm_u32(POP_PTMF + 136);
    R(0) = gm_u32(POP_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A7EBD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = POP_BSS_9B48;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A7EC50;
    R(10) = gm_u32(sp + 20);
    R(5) = POP_BSS_9B38;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(POP_BSS_9B48, R(30));
    gm_set_u32(POP_BSS_9B54, R(28));
    gm_set_u32(POP_BSS_9B58, R(12));
    gm_set_u32(POP_BSS_9B5C, R(11));
    gm_set_u32(POP_BSS_9B60, R(10));
    gm_set_u32(POP_BSS_9B64, R(9));
    gm_set_u32(POP_BSS_9B68, R(8));
    gm_set_u32(POP_BSS_9B6C, R(7));
    gm_set_u32(POP_BSS_9B70, R(6));
    gm_set_u32(POP_BSS_9B74, R(0));
    BL(0x80A7EC30u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnParaBomhei_c (pbh, linked 0x80A7EDD0-0x80A7FF3F) */

/* 0x80A7EDD0: the profile's build (EN_PARA_BOMHEI): new daEnParaBomhei_c, its constructor inlined */
static void pbh_build(GM_CTX) {
    I2_FN(0x80A7EDD0u);
    R(3) = 2112;
    BL(0x80A7EDF4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7EE04u, hle___ct__5dEn_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(29) + 1320;
        R(4) = PBH_DATA_DBD8;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A7EE18u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1348, R(30));
        R(3) = R(29) + 1352;
        BL(0x80A7EE28u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1416);
        R(3) = R(28);
        BL(0x80A7EE34u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(31, 0x80AD0000u);
        R(3) = 0x80330000u;
        NV_R(31, PBH_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1472, R(3));
        R(3) = R(29) + 1484;
        gm_set_u32(R(29) + 1476, R(30));
        gm_set_u32(R(29) + 1480, R(30));
        BL(0x80A7EE5Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        R(4) = -1;
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1472, R(3));
        NV_R(28, R(29) + 1592);
        R(0) = 3;
        gm_set_u32(R(29) + 1512, R(30));
        R(3) = R(28);
        gm_set_u32(R(29) + 1516, R(4));
        gm_set_u32(R(29) + 1520, R(4));
        gm_set_u32(R(29) + 1568, R(0));
        BL(0x80A7EE8Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80330000u;
        R(4) = 0x80B00000u;
        R(3) = D_80329958;
        gm_set_u32(R(28) + 0, R(3));
        R(4) = PBH_VTABLE;
        gm_set_u32(R(28) + 276, R(30));
        R(3) = R(29) + 1892;
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        gm_set_u32(R(29) + 1888, R(30));
        BL(0x80A7EEC8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(29) + 1956);
        R(3) = R(30);
        BL(0x80A7EED4u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(30) + 0, R(31));
        R(0) = 1;
        gm_set_u32(R(29) + 2012, R(0));
    }
    R(3) = R(29);
}

/* 0x80A7EF10: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void pbh_vf294(GM_CTX) {
    I2_FN(0x80A7EF10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, PBH_PROFILE);
    NV_R(29, R(3));
    R(5) = PBH_DATA_1A8C;
    R(6) = gm_u32(D_8042A038);
    R(4) = PBH_DATA_1AA0;
    R(3) = R(6) + 4;
    BL(0x80A7EF4Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1888, R(3));
    R(3) = R(29) + 1888;
    R(4) = PBH_DATA_1AA8;
    BL(0x80A7EF5Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1892;
    R(4) = sp + 16;
    R(5) = R(29) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A7EF80u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1892;
    BL(0x80A7EF88u, hle_sub_80064BD0);
    R(3) = R(29) + 1888;
    R(4) = PBH_DATA_1AB4;
    BL(0x80A7EF94u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1956;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x80A7EFB4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80A7EFD0: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void pbh_vf298(GM_CTX) {
    R(4) = 0x80430000u;
    R(6) = 0x80AD0000u;
    R(7) = gm_u32(D_80429E00);
    R(4) = 0x80B20000u;
    LFS(0, PBH_RO_377C);
    R(5) = 0x80AD0000u;
    LFS(1, R(7) + 60);
    R(6) = 4096;
    LFS(2, R(3) + AC_POS_X);
    R(4) = PBH_BSS_9B88;
    FS(3, F(0) + F(1));
    LFS(1, R(3) + AC_POS_Z);
    LFS(0, PBH_RO_3780);
    STFS(R(3) + AC_POS_Y, 3);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    STFS(R(3) + 2084, 2);
    STFS(R(3) + 2088, 3);
    STFS(R(3) + 2092, 1);
    gm_set_u16(R(3) + 2020, R(6));
    STFS(R(3) + 2068, 0);
    gm_set_u16(R(3) + 2028, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2030, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2032, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2034, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2036, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2038, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2040, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2042, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2044, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2046, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2048, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2050, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2052, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2054, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2056, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2058, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2060, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2062, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2064, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(3) + 2066, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A7F0D0: draw (vtable + 0x2C) */
static void pbh_draw(GM_CTX) {
    I2_FN(0x80A7F0D0u);
    NV_R(31, R(3));
    BL(0x80A7F0E8u, fn_3_26650_809C9420);
    R(0) = gm_u32(R(31) + 2012);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1892);
        R(3) = R(31) + 1892;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7F108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A7F120: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void pbh_vf290(GM_CTX) {
    I2_FN(0x80A7F120u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A7F138u, fn_3_26680_809C9450);
    R(0) = gm_u32(R(31) + 2012);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = sp + 20;
        BL(0x80A7F150u, hle_fn_3_DC480);
        LFS(1, sp + 24);
        R(3) = sp + 32;
        LFS(0, R(31) + 2068);
        LFS(3, sp + 28);
        FS(2, F(1) - F(0));
        LFS(1, sp + 20);
        BL(0x80A7F16Cu, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(R(31) + 2026);
        R(3) = sp + 32;
        gm_set_u16(sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80A7F180u, hle_applyRotationZ__4mMtxFPs);
        R(0) = gm_u16(R(31) + 2024);
        R(3) = sp + 32;
        gm_set_u16(sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80A7F194u, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(R(31) + 2022);
        R(3) = sp + 32;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A7F1A8u, hle_applyRotationX__4mMtxFPs);
        R(3) = R(31) + 1892;
        R(4) = sp + 32;
        BL(0x80A7F1B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1892;
        R(4) = R(31) + 2072;
        BL(0x80A7F1C0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1892;
        R(4) = 0;
        BL(0x80A7F1CCu, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x80A7F1E0: (by use) calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void pbh_fF1E0(GM_CTX) {
    I2_FN(0x80A7F1E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1352;
    BL(0x80A7F204u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B00000u;
    R(3) = sp + 8;
    R(4) = PBH_DATA_1AC0;
    BL(0x80A7F218u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1352;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(30);
    BL(0x80A7F238u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x80A7F250: (by use) calls fn_8016F130; 1 call to the row's own */
static void pbh_fF250(GM_CTX) {
    I2_FN(0x80A7F250u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    BL(0x80A7F26Cu, hle_fn_3_DC410);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80A7F278u, hle_fn_8016F130);
}

/* 0x80A7F290: hitCallback_Ice (vtable + 0x134) */
static void pbh_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A7F290u);
    R(0) = 0;
    gm_set_u32(R(3) + 2012, R(0));
    BL(0x80A7F2A8u, fn_3_279F0_809CA7C0);
    R(3) = 1;
}

/* 0x80A7F2C0: vf238 (vtable + 0x238) (dEn_c's slot: _vf238) */
static void pbh_vf238(GM_CTX) {
    fn_3_27B20_809CA8F0(ctx, base); return;
}

/* 0x80A7F2D0: (by use) calls abs */
static void pbh_fF2D0(GM_CTX) {
    I2_FN(0x80A7F2D0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(5) = PBH_RO_3784;
    R(4) = PBH_RO_3788;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2016);
    R(7) = (uint32_t)gm_s16(R(3) + 2018);
    R(0) = (uint32_t)(int8_t)R(0);
    R(6) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(5) + R(6));
    NV_R(29, (uint32_t)gm_s16(R(4) + R(6)));
    R(0) = R(7) + R(0);
    gm_set_u16(R(3) + 2018, R(0));
    R(3) = R(29);
    BL(0x80A7F324u, abs_802DE514);
    NV_R(30, R(3));
    R(3) = (uint32_t)gm_s16(R(31) + 2018);
    BL(0x80A7F330u, abs_802DE514);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(30));
    if (!CR_BIT(ctx, 0)) {
        gm_set_u16(R(31) + 2018, R(29));
    }
    R(4) = gm_u8(R(31) + 2016);
    R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    R(0) = (uint32_t)(int8_t)R(4);
    CR0(ctx, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + 2018);
    R(3) = R(3) + R(0);
    gm_set_u16(R(31) + AC_ANGLE_Z, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(31) + 2020);
        R(3) = (uint32_t)(int16_t)R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(4) ^ 0x1u;
            gm_set_u8(R(31) + 2016, R(0));
        }
    } else {
        R(0) = (uint32_t)gm_s16(R(31) + 2020);
        R(3) = (uint32_t)(int16_t)R(3);
        R(0) = (uint32_t)-(int32_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
        if (!CR_BIT(ctx, 1)) {
            R(0) = R(4) ^ 0x1u;
            gm_set_u8(R(31) + 2016, R(0));
        }
    }
    R(0) = gm_u8(R(31) + 2016);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(0) = R(3) + 192;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2730);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 2730;
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        }
    } else {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(0) = R(3) - 192;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -2730);
        if (!CR_BIT(ctx, 1)) {
            R(0) = -2730;
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        }
    }
}

/* 0x80A7F400: (by use) no calls */
static void pbh_fF400(GM_CTX) {
    FU(1) = FU(1) & ~0x8000000000000000ull;
    R(4) = PBH_RO_3768;
    LFS(0, PBH_RO_378C);
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(2, R(3) + AC_SPEED_Y);
        LFS(1, PBH_RO_3790);
        LFS(0, PBH_RO_3794);
        FS(1, F(2) - F(1));
        STFS(R(3) + AC_SPEED_Y, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) return;
        STFS(R(3) + AC_SPEED_Y, 0);
        return;
    }
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, PBH_RO_3798);
    LFS(0, PBH_RO_379C);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) return;
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A7F470: (by use) no calls */
static void pbh_fF470(GM_CTX) {
    R(0) = (uint32_t)gm_s16(R(3) + 2064);
    gm_set_u16(R(3) + 2066, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2062);
    gm_set_u16(R(3) + 2064, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2060);
    gm_set_u16(R(3) + 2062, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2058);
    gm_set_u16(R(3) + 2060, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2056);
    gm_set_u16(R(3) + 2058, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2054);
    gm_set_u16(R(3) + 2056, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2052);
    gm_set_u16(R(3) + 2054, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2050);
    gm_set_u16(R(3) + 2052, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2048);
    gm_set_u16(R(3) + 2050, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2046);
    gm_set_u16(R(3) + 2048, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2044);
    gm_set_u16(R(3) + 2046, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2042);
    gm_set_u16(R(3) + 2044, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2040);
    gm_set_u16(R(3) + 2042, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2038);
    gm_set_u16(R(3) + 2040, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2036);
    gm_set_u16(R(3) + 2038, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2034);
    gm_set_u16(R(3) + 2036, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2032);
    gm_set_u16(R(3) + 2034, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2030);
    gm_set_u16(R(3) + 2032, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + 2028);
    gm_set_u16(R(3) + 2030, R(0));
    gm_set_u16(R(3) + 2028, R(4));
}

/* 0x80A7F510: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void pbh_vf28C(GM_CTX) {
    I2_FN(0x80A7F510u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 2012, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7F53Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PBH_BSS_9B88;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7F554u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = -1;
        gm_set_u8(R(31) + 909, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(31);
        gm_set_u8(R(31) + 644, R(0));
        R(4) = PBH_BSS_9C08;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7F58Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(31) + 1516);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 0)) {
            R(3) = 0x80AD0000u;
            R(5) = 0x80AD0000u;
            R(0) = gm_u32(PBH_RO_E558);
            R(3) = R(31) + 1472;
            gm_set_u32(R(31) + 1516, R(0));
            R(4) = 0;
            LFS(1, PBH_RO_3780);
            BL(0x80A7F5BCu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PBH_BSS_2AC8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A7F5D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A7F5F0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void pbh_CreateIceActors(GM_CTX) {
    fn_3_27D60_809CAB30(ctx, base); return;
}

/* 0x80A7F600: initializeState_Fall (daEnParaBomhei_c::StateID_Fall) */
static void pbh_initializeState_Fall(GM_CTX) {
    I2_FN(0x80A7F600u);
    gptr sp = gm_frame_sp;
    R(4) = PBH_DATA_1AB4;
    NV_R(31, PBH_RO_3768);
    NV_R(30, R(3));
    R(3) = R(3) + 1888;
    BL(0x80A7F630u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1956;
    R(4) = R(30) + 1892;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A7F648u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, PBH_RO_3780);
    R(3) = R(30) + 1892;
    R(4) = R(30) + 1956;
    BL(0x80A7F658u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, PBH_RO_378C);
    R(3) = R(30) + 1956;
    BL(0x80A7F664u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, PBH_RO_378C);
    R(3) = 0;
    LFS(2, PBH_RO_3780);
    R(0) = 272;
    LFS(1, PBH_RO_379C);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + 2072, 0);
    STFS(R(30) + 2076, 0);
    STFS(R(30) + 2080, 0);
    gm_set_u8(R(30) + 2016, R(3));
    gm_set_u16(R(30) + 2018, R(0));
    gm_set_u16(R(30) + AC_ANGLE_Y, R(3));
}

/* 0x80A7F6C0: finalizeState_Fall (daEnParaBomhei_c::StateID_Fall) */
static void pbh_finalizeState_Fall(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
    gm_set_u32(R(3) + 2012, R(0));
}

/* 0x80A7F6E0: executeState_Fall (daEnParaBomhei_c::StateID_Fall) */
static void pbh_executeState_Fall(GM_CTX) {
    I2_FN(0x80A7F6E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, PBH_RO_3768);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1892);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1892;
    { ctx->lr = 0x80A7F714u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A7F71Cu, hle_fn_3_DC500);
    R(4) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    R(3) = R(30);
    BL(0x80A7F728u, hle_fn_3_DC6A0);
    R(4) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30);
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = PBH_RO_37B0; FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    LFS(1, PBH_RO_37A8);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(2, PBH_RO_37AC);
    FS(3, F(0) - F(3));
    LFS(0, R(30) + 2084);
    FS(1, F(3) / F(1));
    FS(2, F(2) * F(1));
    FS(0, F(0) + F(2));
    STFS(R(30) + AC_POS_X, 0);
    BL(0x80A7F76Cu, hle_fn_3_DC630);
    R(3) = R(30);
    BL(0x80A7F774u, hle_doSpriteMovement);
    R(5) = (uint32_t)gm_s16(R(30) + 2048);
    R(3) = R(30);
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
    R(4) = R(30) + 172;
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(5) = (uint32_t)(v_ >> 2); }
    gm_set_u16(R(30) + 2024, R(0));
    R(0) = (uint32_t)-(int32_t)R(5);
    LFS(1, PBH_RO_378C);
    gm_set_u16(R(30) + 2026, R(0));
    BL(0x80A7F79Cu, hle_DoStuffAndMarkDead);
    R(3) = R(30) + 492;
    BL(0x80A7F7A4u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PBH_BSS_9BC8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7F7C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A7F7E0: initializeState_ParaEnd (daEnParaBomhei_c::StateID_ParaEnd) */
static void pbh_initializeState_ParaEnd(GM_CTX) {
    I2_FN(0x80A7F7E0u);
    gptr sp = gm_frame_sp;
    R(4) = PBH_DATA_1AD0;
    NV_R(30, R(3));
    R(3) = R(3) + 1888;
    BL(0x80A7F808u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1956;
    R(4) = R(30) + 1892;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A7F820u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1892;
    LFS(1, PBH_RO_3780);
    R(4) = R(30) + 1956;
    BL(0x80A7F834u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1956;
    LFS(1, PBH_RO_378C);
    BL(0x80A7F844u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, PBH_RO_3780);
    R(3) = 0;
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(3));
    gm_set_u16(R(30) + AC_ANGLE_Z, R(3));
    gm_set_u16(R(30) + 2024, R(3));
    gm_set_u16(R(30) + 2026, R(3));
    gm_set_u32(R(30) + 2012, R(0));
}

/* 0x80A7F890: finalizeState_ParaEnd (daEnParaBomhei_c::StateID_ParaEnd) */
static void pbh_finalizeState_ParaEnd(GM_CTX) {
}

/* 0x80A7F8A0: executeState_ParaEnd (daEnParaBomhei_c::StateID_ParaEnd) */
static void pbh_executeState_ParaEnd(GM_CTX) {
    I2_FN(0x80A7F8A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1892);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1892;
    { ctx->lr = 0x80A7F8C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A7F8D0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A7F8D8u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A7F8E0u, hle_fn_80096F60);
    R(3) = R(31) + 492;
    BL(0x80A7F8E8u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, PBH_RO_3780);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, PBH_RO_378C);
    R(4) = R(31) + 172;
    BL(0x80A7F910u, hle_DoStuffAndMarkDead);
    R(3) = R(31) + 1956;
    BL(0x80A7F918u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + 2012, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = PBH_BSS_9C08;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7F944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A7F960: initializeState_LandOn (daEnParaBomhei_c::StateID_LandOn) */
static void pbh_initializeState_LandOn(GM_CTX) {
    I2_FN(0x80A7F960u);
    gptr sp = gm_frame_sp;
    R(4) = PBH_DATA_1AE0;
    NV_R(30, PBH_RO_3768);
    NV_R(29, R(3));
    R(3) = R(3) + 1888;
    BL(0x80A7F994u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1416;
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A7F9ACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, PBH_RO_37B8);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 1416;
    BL(0x80A7F9BCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, PBH_RO_378C);
    R(3) = R(29) + 1416;
    BL(0x80A7F9C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    NV_R(31, 0);
    gm_set_u32(R(29) + 2012, R(31));
    R(3) = R(29);
    R(4) = R(29) + 172;
    BL(0x80A7F9DCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(0, PBH_RO_3780);
    gm_set_u8(R(29) + 840, R(3));
    gm_set_u16(R(29) + AC_ANGLE_Z, R(31));
    STFS(R(29) + AC_SPEED_X, 0);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
}

/* 0x80A7FA10: finalizeState_LandOn (daEnParaBomhei_c::StateID_LandOn) */
static void pbh_finalizeState_LandOn(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2012, R(0));
}

/* 0x80A7FA20: executeState_LandOn (daEnParaBomhei_c::StateID_LandOn) */
static void pbh_executeState_LandOn(GM_CTX) {
    fn_3_28770_809CB540(ctx, base); return;
}

/* 0x80A7FA30: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void pbh_vf29C(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2012, R(0));
}

/* 0x80A7FA40: dtor (vtable + 0x48) */
static void pbh_dtor(GM_CTX) {
    I2_FN(0x80A7FA40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x7A4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A7FA78u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1892;
        R(4) = -1;
        BL(0x80A7FA84u, hle___dt__Q23m3d5mdl_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(29); R(31) = a_ + 0x638u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A7FAA8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A7FABCu, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1472;
            R(4) = -1;
            BL(0x80A7FAC8u, hle___dt__Q23m3d8anmClr_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A7FAD8u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1352;
            R(4) = -1;
            BL(0x80A7FAE4u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1320;
            R(4) = -1;
            BL(0x80A7FAF0u, __dt__16dHeapAllocator_cFv_80069060);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = 0;
                BL(0x80A7FB04u, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7FB14u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A7FB40: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, parabomhei_static_init_7fb40: static initialiser of daEnParaBomhei_c: its state objects Fall 0x80B19B88, ParaEnd 0x80B19BC8, LandOn 0x80B19C08, each named (0x80B01E0C..) and registered for destruction) */
static void pbh_staticInit(GM_CTX) {
    I2_FN(0x80A7FB40u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, PBH_PROFILE);
    R(3) = PBH_PTMF;
    NV_R(27, gm_u32(PBH_PTMF));
    R(6) = PBH_PTMF + 12;
    R(5) = PBH_PTMF + 24;
    R(12) = gm_u32(PBH_PTMF + 4);
    NV_R(28, PBH_BSS_9B78);
    R(11) = gm_u32(PBH_PTMF + 8);
    R(4) = PBH_STR_FALL;
    R(10) = gm_u32(PBH_PTMF + 12);
    R(3) = PBH_BSS_9B88;
    R(9) = gm_u32(PBH_PTMF + 16);
    R(8) = gm_u32(PBH_PTMF + 20);
    R(7) = gm_u32(PBH_PTMF + 24);
    R(6) = gm_u32(PBH_PTMF + 28);
    R(0) = gm_u32(PBH_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A7FBC4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = PBH_BSS_9B88;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, PBH_DATA_1E74);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A7FDC0;
    R(10) = gm_u32(sp + 92);
    R(5) = PBH_BSS_9B78;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(PBH_BSS_9B88, R(30));
    gm_set_u32(PBH_BSS_9B94, R(27));
    gm_set_u32(PBH_BSS_9B98, R(12));
    gm_set_u32(PBH_BSS_9B9C, R(11));
    gm_set_u32(PBH_BSS_9BA0, R(10));
    gm_set_u32(PBH_BSS_9BA4, R(9));
    gm_set_u32(PBH_BSS_9BA8, R(8));
    gm_set_u32(PBH_BSS_9BAC, R(7));
    gm_set_u32(PBH_BSS_9BB0, R(6));
    gm_set_u32(PBH_BSS_9BB4, R(0));
    BL(0x80A7FC2Cu, __register_global_object_809A2E40);
    R(3) = PBH_PTMF + 36;
    R(6) = PBH_PTMF + 48;
    R(5) = PBH_PTMF + 60;
    NV_R(27, gm_u32(PBH_PTMF + 36));
    R(12) = gm_u32(PBH_PTMF + 40);
    R(4) = PBH_STR_PARAEND;
    R(11) = gm_u32(PBH_PTMF + 44);
    R(3) = PBH_BSS_9BC8;
    R(10) = gm_u32(PBH_PTMF + 48);
    R(9) = gm_u32(PBH_PTMF + 52);
    R(8) = gm_u32(PBH_PTMF + 56);
    R(7) = gm_u32(PBH_PTMF + 60);
    R(6) = gm_u32(PBH_PTMF + 64);
    R(0) = gm_u32(PBH_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A7FC8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = PBH_BSS_9BC8;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A7FDC0;
    R(11) = gm_u32(sp + 76);
    R(5) = PBH_BSS_9BB8;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(PBH_BSS_9BC8, R(30));
    gm_set_u32(PBH_BSS_9BD4, R(27));
    gm_set_u32(PBH_BSS_9BD8, R(12));
    gm_set_u32(PBH_BSS_9BDC, R(11));
    gm_set_u32(PBH_BSS_9BE0, R(10));
    gm_set_u32(PBH_BSS_9BE4, R(9));
    gm_set_u32(PBH_BSS_9BE8, R(8));
    gm_set_u32(PBH_BSS_9BEC, R(7));
    gm_set_u32(PBH_BSS_9BF0, R(6));
    gm_set_u32(PBH_BSS_9BF4, R(0));
    BL(0x80A7FCE8u, __register_global_object_809A2E40);
    R(3) = PBH_PTMF + 72;
    R(6) = PBH_PTMF + 84;
    R(5) = PBH_PTMF + 96;
    NV_R(27, gm_u32(PBH_PTMF + 72));
    R(12) = gm_u32(PBH_PTMF + 76);
    R(4) = PBH_STR_LANDON;
    R(11) = gm_u32(PBH_PTMF + 80);
    R(3) = PBH_BSS_9C08;
    R(10) = gm_u32(PBH_PTMF + 84);
    R(9) = gm_u32(PBH_PTMF + 88);
    R(8) = gm_u32(PBH_PTMF + 92);
    R(7) = gm_u32(PBH_PTMF + 96);
    R(6) = gm_u32(PBH_PTMF + 100);
    R(0) = gm_u32(PBH_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A7FD48u, hle___ct__12dStateBase_cFPCc);
    R(3) = PBH_BSS_9C08;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A7FDC0;
    R(10) = gm_u32(sp + 20);
    R(5) = PBH_BSS_9BF8;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(PBH_BSS_9C08, R(30));
    gm_set_u32(PBH_BSS_9C14, R(29));
    gm_set_u32(PBH_BSS_9C18, R(12));
    gm_set_u32(PBH_BSS_9C1C, R(11));
    gm_set_u32(PBH_BSS_9C20, R(10));
    gm_set_u32(PBH_BSS_9C24, R(9));
    gm_set_u32(PBH_BSS_9C28, R(8));
    gm_set_u32(PBH_BSS_9C2C, R(7));
    gm_set_u32(PBH_BSS_9C30, R(6));
    gm_set_u32(PBH_BSS_9C34, R(0));
    BL(0x80A7FDA4u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnPataBlock_c (ptb, linked 0x80A7FF40-0x80A817CF) */

/* 0x80A7FF40: the profile's build (EN_PATABLOCK): new daEnPataBlock_c, its constructor inlined */
static void ptb_build(GM_CTX) {
    I2_FN(0x80A7FF40u);
    R(3) = 2200;
    BL(0x80A7FF60u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A7FF70u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A7FF84u, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1688;
        R(4) = PTB_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A7FF98u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1716, R(31));
        R(3) = R(30) + 1720;
        BL(0x80A7FFA8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1784);
        R(3) = R(29);
        BL(0x80A7FFB4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = PTB_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1840, R(31));
        R(3) = R(30) + 1856;
        gm_set_u32(R(30) + 1844, R(4));
        gm_set_u32(R(30) + 1848, R(31));
        gm_set_u32(R(30) + 1852, R(31));
        BL(0x80A7FFE0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1844, R(3));
        R(3) = R(30) + 1888;
        gm_set_u32(R(30) + 1884, R(31));
        BL(0x80A7FFF8u, __ct__12TileRendererFv_800145B0);
        gm_set_u32(R(30) + 1924, R(31));
        R(3) = R(30) + 1936;
        gm_set_u32(R(30) + 1928, R(31));
        gm_set_u16(R(30) + 1932, R(31));
        BL(0x80A8000Cu, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 2164, R(31));
    }
    R(3) = R(30);
}

/* 0x80A80030: create (vtable + 0x8) */
static void ptb_create(GM_CTX) {
    I2_FN(0x80A80030u);
    gptr sp = gm_frame_sp;
    int skip_80A801B4 = 0;
    int skip_80A801C8 = 0;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(31, PTB_RO_37C0);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(3) = gm_u32(D_80429DD0);
    FU(1) = fctiw_bits(F(1), 1);
    R(6) = gm_u8(D_80429D28);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    R(4) = R(0) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x80A80090u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, PTB_RO_3810);
        R(3) = R(30);
        STFS(R(30) + AC_POS_Z, 0);
        BL(0x80A800B8u, hle_fn_3_DD480);
        LFS(1, PTB_RO_3820);
        R(4) = 0x80430000u;
        LFS(2, PTB_RO_3824);
        R(3) = 0x80430000u;
        LFS(11, PTB_RO_3814);
        FU(4) = FU(1);
        LFS(10, PTB_RO_3818);
        R(5) = 0x80A80000u;
        LFS(6, R(30) + AC_POS_X);
        R(6) = 0x80A80000u;
        LFS(5, R(30) + AC_POS_Y);
        LFS(0, R(30) + AC_POS_Z);
        R(7) = 0x80A80000u;
        LFS(8, D_8042BB08);
        FU(3) = FU(2);
        LFS(7, D_8042BB0C);
        R(4) = R(30);
        R(0) = gm_u32(R(30) + 4);
        R(3) = R(30) + 1936;
        LFS(9, PTB_RO_381C);
        R(11) = rotl32(R(0), 24) & 0x1u;
        R(0) = R(0) & 0xFu;
        STFS(R(30) + AC_SCALE_X, 11);
        R(5) = D_80A80820;
        R(6) = D_80A808B0;
        R(7) = D_80A809F0;
        STFS(R(30) + AC_SCALE_Y, 11);
        R(8) = 1;
        R(9) = 0;
        R(10) = 0;
        STFS(R(30) + AC_SCALE_Z, 11);
        STFS(R(30) + 800, 10);
        STFS(R(30) + 804, 9);
        STFS(R(30) + 792, 10);
        STFS(R(30) + 796, 10);
        STFS(R(30) + 808, 8);
        STFS(R(30) + 812, 7);
        gm_set_u8(R(30) + 840, R(11));
        gm_set_u32(R(30) + 2168, R(0));
        STFS(R(30) + 2184, 6);
        STFS(R(30) + 2188, 5);
        STFS(R(30) + 2192, 0);
        STFS(R(30) + 2172, 6);
        STFS(R(30) + 2176, 5);
        STFS(R(30) + 2180, 0);
        BL(0x80A80170u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
        R(0) = 608;
        gm_set_u32(R(30) + 2144, R(0));
        R(3) = R(30) + 1936;
        BL(0x80A80180u, hle_entry__9dBg_ctr_cFv);
        LFS(1, R(30) + AC_POS_X);
        R(4) = 0;
        LFS(2, R(30) + AC_POS_Y);
        R(3) = gm_u8(R(30) + 911);
        BL(0x80A80194u, checkWater__5dBc_cFffUcPf_80075270);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80A801B4 = 1;
        if (!skip_80A801B4) {
            R(4) = 0x80B00000u;
            LFS(1, PTB_RO_3818);
            R(3) = R(30);
            R(4) = PTB_DATA_1EB8;
            BL(0x80A801B0u, hle_fn_3_DE150);
            skip_80A801C8 = 1;
        }
    }
    if (!skip_80A801B4 && !skip_80A801C8) {
        R(3) = R(30);
        BL(0x80A800A0u, hle_Delete__7fBase_cFv);
        R(3) = 0;
        return;
    }
    if (!skip_80A801C8) {
        R(4) = 0x80B00000u;
        LFS(1, PTB_RO_3818);
        R(3) = R(30);
        R(4) = PTB_DATA_1EC0;
        BL(0x80A801C8u, hle_fn_3_DE150);
    }
    R(3) = R(30) + 1844;
    R(4) = 1;
    R(5) = 0;
    BL(0x80A801D8u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, PTB_RO_3818);
    R(3) = R(30) + 1720;
    R(4) = R(30) + 1844;
    BL(0x80A801E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = gm_u32(R(30) + 4);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(3) = R(30) + 1844;
    R(0) = rotl32(R(4), 20) & 0x3u;
    { uint32_t ea_ = PTB_RO_3828; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    R(4) = 0;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80A80214u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, PTB_RO_3818);
    R(3) = R(30) + 1844;
    R(4) = 0;
    BL(0x80A80224u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30);
    BL(0x80A8022Cu, hle_fn_3_DD920);
    R(3) = 1;
}

/* 0x80A80250: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void ptb_f0250(GM_CTX) {
    I2_FN(0x80A80250u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, PTB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A80290u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = PTB_DATA_1ECC;
    R(3) = gm_u32(D_8042A038);
    R(4) = PTB_DATA_1EE4;
    R(3) = R(3) + 4;
    BL(0x80A802A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1716, R(3));
    R(3) = R(29) + 1716;
    R(4) = PTB_DATA_1EE4;
    BL(0x80A802B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1720;
    R(4) = sp + 24;
    R(5) = R(29) + 1688;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A802DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1720;
    BL(0x80A802E4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1716;
    R(4) = PTB_DATA_1EC0;
    BL(0x80A802F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1784;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1688;
    R(7) = 0;
    BL(0x80A80310u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1716;
    R(4) = PTB_DATA_1EE4;
    BL(0x80A8031Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1840, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1688;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1844;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80A80344u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 1688;
    BL(0x80A8034Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A80370: execute (vtable + 0x20) */
static void ptb_execute(GM_CTX) {
    I2_FN(0x80A80370u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A80398u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1936;
    BL(0x80A803A0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A803A8u, hle_fn_3_DD840);
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 4) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A803C0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80A803E0: draw (vtable + 0x2C) */
static void ptb_draw(GM_CTX) {
    I2_FN(0x80A803E0u);
    int skip_80A804B0 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A80408u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80352A34;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A80420u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A80444u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80352A74;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8045Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A80480u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = PTB_BSS_9D08;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A80498u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80A804B0 = 1;
        }
    }
    if (!skip_80A804B0) {
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(31) + 1720);
    R(3) = R(31) + 1720;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A804C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A804E0: deleteReady (vtable + 0x38) */
static void ptb_deleteReady(GM_CTX) {
}

/* 0x80A804F0: doDelete (vtable + 0x14) */
static void ptb_doDelete(GM_CTX) {
    I2_FN(0x80A804F0u);
    int skip_80A805D4 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A80518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80352A34;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A80530u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A80554u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80352A74;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8056Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A80590u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = PTB_BSS_9D08;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A805A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80A805D4 = 1;
        }
    }
    if (!skip_80A805D4) {
        R(3) = gm_u32(R(31) + 1924);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A805CCu, hle_getTileRendererList__7dBgGm_cFi);
            R(4) = R(31) + 1888;
            BL(0x80A805D4u, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
        }
    }
    R(3) = gm_u32(R(31) + 2164);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A805E4u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A805F0u, hle_Delete__7fBase_cFv);
        }
    }
    R(3) = R(31) + 1936;
    BL(0x80A805F8u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A80610: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void ptb_f0610(GM_CTX) {
    I2_FN(0x80A80610u);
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
    BL(0x80A80664u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A80678u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A8068Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A806A0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A806B4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 124;
    BL(0x80A806C0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 220;
    BL(0x80A806CCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1720;
    R(4) = 0;
    BL(0x80A806D8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A806F0: (by use) 1 virtual / pointer call */
static void ptb_f06F0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = 0x80B00000u;
    R(0) = gm_u32(R(3) + 4);
    R(4) = PTB_DATA_1EF0;
    R(12) = gm_u32(R(12) + 212);
    R(0) = rotl32(R(0), 30) & 0xCu;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A80720: (by use) calls SinFIdx__Q24nw4r4mathFf */
static void ptb_f0720(GM_CTX) {
    I2_FN(0x80A80720u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + 1932);
    R(0) = R(4) + 512;
    gm_set_u16(R(3) + 1932, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, PTB_RO_3830);
    FS(1, F(0) * F(1));
    BL(0x80A8075Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80AD0000u;
    LFS(3, R(31) + 2184);
    LFS(0, PTB_RO_381C);
    LFS(2, R(31) + 2192);
    FS(1, F(0) * F(1));
    LFS(0, R(31) + 2188);
    STFS(R(31) + AC_POS_X, 3);
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_Z, 2);
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80A807A0: (by use) calls SinFIdx__Q24nw4r4mathFf; 1 call to the row's own */
static void ptb_f07A0(GM_CTX) {
    I2_FN(0x80A807A0u);
    gptr sp = gm_frame_sp;
    R(6) = sp + 8;
    NV_R(31, R(3));
    R(5) = (uint32_t)gm_s16(R(3) + 1932);
    R(4) = (uint32_t)gm_s16(R(3) + 1934);
    R(0) = R(5) + 512;
    gm_set_u16(R(3) + 1932, R(0));
    R(0) = R(4) + 256;
    gm_set_u16(R(3) + 1934, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(6) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, PTB_RO_3830);
    FS(1, F(0) * F(1));
    BL(0x80A807E8u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + 2172);
    LFS(2, PTB_RO_3834);
    R(3) = R(31);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(31) + 2184, 0);
    BL(0x80A80808u, hle_fn_3_DD950);
}

/* 0x80A80820: (by use) calls testFlag; 1 call to the row's own; 1 virtual / pointer call */
static void ptb_f0820(GM_CTX) {
    I2_FN(0x80A80820u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, R(4));
        R(4) = 28;
        R(3) = R(30);
        BL(0x80A80854u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 31;
            BL(0x80A80868u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A80884u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(31);
        gm_set_u8(R(31) + 909, R(0));
        R(4) = 1;
        BL(0x80A80898u, hle_fn_3_DDD20);
    }
}

/* 0x80A808B0: (by use) calls testFlag, fn_8013AAA0; 1 call to the row's own; 4 virtual / pointer calls */
static void ptb_f08B0(GM_CTX) {
    I2_FN(0x80A808B0u);
    NV_R(31, R(3));
    NV_R(28, R(4));
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, -1);
        R(3) = R(28);
        R(4) = 69;
        BL(0x80A808F0u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80A80900u, hle_fn_8013AAA0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (CR_BIT(ctx, 2)) {
                return;
            }
            R(4) = 0x80AD0000u;
            LFS(1, R(3) + AC_SPEED_Y);
            LFS(0, PTB_RO_3818);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + AC_SCALE_Y);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A80934u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A80970u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(30, gm_u8(R(3) + 0));
                    NV_R(30, (uint32_t)(int8_t)R(30));
                } else {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A80950u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(30, gm_u8(R(3) + 0));
                    NV_R(30, (uint32_t)(int8_t)R(30));
                }
            }
        } else {
            R(3) = 0x80AD0000u;
            LFS(1, R(28) + AC_SPEED_Y);
            LFS(0, PTB_RO_3818);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A809A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                NV_R(30, gm_u8(R(3) + 0));
                NV_R(30, (uint32_t)(int8_t)R(30));
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 0)) {
            gm_set_u8(R(31) + 909, R(30));
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A809C4u, hle_fn_3_DDD20);
        }
    }
}

/* 0x80A809F0: (by use) calls fn_80065FC0; 2 calls to the row's own; 4 virtual / pointer calls */
static void ptb_f09F0(GM_CTX) {
    I2_FN(0x80A809F0u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(0) = gm_u32(R(4) + 288);
    R(0) = R(0) & 0x800u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A80A24u, hle_fn_80065FC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 373);
            cr_cmp_u(ctx, 0, R(0), 0x9u);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A80A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(3) = R(31);
                gm_set_u8(R(31) + 909, R(0));
                R(4) = 0;
                BL(0x80A80A60u, hle_fn_3_DDD20);
                return;
            }
        }
    }
    R(3) = gm_u16(R(30) + FB_PROF_NAME);
    R(0) = R(3) - 54;
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A80A88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80353A64;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A80AA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A80AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(31);
            gm_set_u8(R(31) + 909, R(0));
            R(4) = 0;
            BL(0x80A80AD8u, hle_fn_3_DDD20);
        }
    }
}

/* 0x80A80AF0: (by use) calls CoinGetBitSet, fn_80161800, fn_80161750, getTileRendererList, add__Q212TileRenderer4ListFP12TileRenderer; 1 call to the row's own; 8 virtual / pointer calls */
static void ptb_f0AF0(GM_CTX) {
    I2_FN(0x80A80AF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A80B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80352A34;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A80B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A80B60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80352A74;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A80B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A80B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = PTB_BSS_9D08;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A80BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 2168);
                R(3) = 1;
                gm_set_u8(R(30) + 912, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(30) + 2176);
                    R(3) = 0x80430000u;
                    LFS(1, R(30) + 2172);
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                    R(3) = gm_u32(D_80429DD0);
                    FU(1) = fctiw_bits(F(1), 1);
                    R(6) = gm_u8(R(30) + 911);
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
                    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
                    R(0) = gm_u32(sp + 12);
                    R(5) = gm_u32(sp + 20);
                    R(4) = R(0) & 0xFFFFu;
                    R(5) = R(5) & 0xFFFFu;
                    BL(0x80A80C18u, hle_CoinGetBitSet__5dBg_cFUsUsi);
                }
                R(3) = R(30);
                R(4) = R(31);
                BL(0x80A80C24u, hle_fn_3_DDF70);
                R(3) = 0x80430000u;
                R(4) = gm_u32(R(30) + 1924);
                NV_R(29, gm_u32(D_80429DD0));
                cr_cmp_u(ctx, 0, R(29), R(4));
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                        CR0(ctx, R(5));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = R(5) - 100;
                        }
                        R(3) = R(4) + 100;
                        R(4) = R(30) + 1924;
                        BL(0x80A80C58u, hle_fn_80161800);
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(29); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                        CR0(ctx, R(5));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = R(5) - 100;
                        }
                        R(3) = R(29) + 100;
                        R(4) = R(30) + 1924;
                        BL(0x80A80C78u, hle_fn_80161750);
                    }
                }
                R(3) = gm_u32(R(30) + 1924);
                R(4) = 0;
                BL(0x80A80C84u, hle_getTileRendererList__7dBgGm_cFi);
                R(4) = R(30) + 1888;
                BL(0x80A80C8Cu, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
                R(4) = 0x80AD0000u;
                R(3) = 0x80AD0000u;
                LFS(3, PTB_RO_3824);
                R(0) = 50;
                LFS(1, R(30) + AC_POS_Y);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                LFS(0, PTB_RO_3818);
                FS(2, F(3) + F(1));
                LFS(4, R(30) + AC_POS_X);
                LFS(1, R(30) + AC_POS_Z);
                FS(3, F(4) - F(3));
                gm_set_u16(R(30) + 1896, R(0));
                FU(2) = FU(2) ^ 0x8000000000000000ull;
                STFS(R(30) + 1900, 3);
                STFS(R(30) + 1904, 2);
                STFS(R(30) + 1908, 1);
                STFS(R(30) + AC_SPEED_X, 0);
                STFS(R(30) + AC_SPEED_Y, 0);
                STFS(R(30) + AC_SPEED_Z, 0);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(4) = 0x80350000u;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80352A34;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A80CF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(4) = 0x80350000u;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80352A74;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A80D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x80A80D40: (by use) calls getNumInGame, fn_80022810, fn_80022B10 */
static void ptb_f0D40(GM_CTX) {
    I2_FN(0x80A80D40u);
    gptr sp = gm_frame_sp;
    int skip_80A80E0C = 0;
    NV_R(31, PTB_RO_37C0);
    NV_R(30, R(4));
    LFS(0, PTB_RO_381C);
    NV_R(29, R(3));
    LFS(1, PTB_RO_3824);
    LFS(2, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_Y);
    FS(0, F(2) + F(0));
    LFS(4, R(3) + AC_POS_X);
    FS(1, F(3) - F(1));
    STFS(sp + 8, 4);
    STFS(sp + 16, 0);
    STFS(sp + 12, 1);
    BL(0x80A80D94u, hle_getNumInGame__9daPyMng_cFv);
    R(0) = gm_u32(R(29) + 2168);
    R(4) = R(30) + 2;
    gm_set_u8(R(29) + 1677, R(4));
    R(5) = R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (!CR_BIT(ctx, 0)) skip_80A80E0C = 1;
    }
    if (!skip_80A80E0C) {
        LFS(2, sp + 8);
        R(6) = PTB_RO_37D0;
        LFS(1, sp + 12);
        R(0) = 0;
        LFS(0, sp + 16);
        R(3) = R(29);
        STFS(sp + 48, 2);
        R(4) = sp + 48;
        R(5) = 0;
        STFS(sp + 52, 1);
        STFS(sp + 56, 0);
        R(7) = gm_u8(R(29) + 909);
        gm_set_u8(sp + 60, R(7));
        R(7) = gm_u32(R(29) + 2168);
        R(7) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        gm_set_u8(sp + 68, R(0));
        R(6) = gm_u32(R(6) + R(7));
        gm_set_u32(sp + 64, R(6));
        gm_set_u8(sp + 69, R(0));
        gm_set_u8(sp + 70, R(0));
        BL(0x80A80E08u, fn_80022810);
        return;
    }
    LFS(2, sp + 8);
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, sp + 12);
    R(3) = PTB_RO_37D0;
    LFS(0, sp + 16);
    R(7) = 1;
    STFS(sp + 24, 2);
    R(0) = 0;
    R(8) = gm_u32(R(3) + R(4));
    R(3) = R(29);
    STFS(sp + 28, 1);
    R(4) = sp + 24;
    R(5) = R(5) - 1;
    R(6) = 0;
    STFS(sp + 32, 0);
    R(9) = gm_u8(R(29) + 909);
    gm_set_u8(sp + 36, R(9));
    gm_set_u32(sp + 40, R(8));
    gm_set_u8(sp + 44, R(7));
    gm_set_u8(sp + 45, R(7));
    gm_set_u8(sp + 46, R(0));
    BL(0x80A80E64u, fn_80022B10);
}

/* 0x80A80E80: calledWhenUpMoveExecutes (vtable + 0x288) (daEnBlockMain_c's slot: calledWhenUpMoveExecutes) */
static void ptb_calledWhenUpMoveExecutes(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, PTB_RO_3824);
    R(4) = 0x80430000u;
    LFS(1, R(3) + AC_SPEED_Y);
    FS(2, F(2) + F(0));
    LFS(0, D_8042B290);
    cr_fcmp(ctx, 0, F(1), F(0));
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    STFS(R(3) + 1904, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = PTB_BSS_9D08;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A80EC8: (by use) no calls */
static void ptb_f0EC8(GM_CTX) {
}

/* 0x80A80ED0: calledWhenDownMoveExecutes (vtable + 0x290) (daEnBlockMain_c's slot: calledWhenDownMoveExecutes) */
static void ptb_calledWhenDownMoveExecutes(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, PTB_RO_3824);
    R(4) = 0x80430000u;
    LFS(1, R(3) + AC_SPEED_Y);
    FS(2, F(2) + F(0));
    LFS(0, D_8042B290);
    cr_fcmp(ctx, 0, F(1), F(0));
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    STFS(R(3) + 1904, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = PTB_BSS_9D08;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A80F18: (by use) no calls */
static void ptb_f0F18(GM_CTX) {
}

/* 0x80A80F20: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void ptb_f0F20(GM_CTX) {
    I2_FN(0x80A80F20u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 1716;
    BL(0x80A80F48u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1784;
    R(4) = R(31) + 1720;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A80F60u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 1784;
    BL(0x80A80F70u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1784;
    LFS(1, PTB_RO_3814);
    BL(0x80A80F80u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A80FA0: initializeState_Fly_Normal (daEnPataBlock_c::StateID_Fly_Normal) */
static void ptb_initializeState_Fly_Normal(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = PTB_RO_37C8;
    LFS(0, PTB_RO_3818);
    LFS(1, R(5) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A80FD0: finalizeState_Fly_Normal (daEnPataBlock_c::StateID_Fly_Normal) */
static void ptb_finalizeState_Fly_Normal(GM_CTX) {
}

/* 0x80A80FE0: executeState_Fly_Normal (daEnPataBlock_c::StateID_Fly_Normal) */
static void ptb_executeState_Fly_Normal(GM_CTX) {
    I2_FN(0x80A80FE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1720);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1720;
    { ctx->lr = 0x80A81008u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 2184);
    R(3) = R(31);
    LFS(0, R(31) + AC_SPEED_X);
    LFS(3, R(31) + 2188);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + AC_SPEED_Y);
    LFS(1, R(31) + 2192);
    LFS(0, R(31) + AC_SPEED_Z);
    FS(2, F(3) + F(2));
    STFS(R(31) + 2184, 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + 2188, 2);
    STFS(R(31) + 2192, 0);
    BL(0x80A81040u, hle_fn_3_DD950);
}

/* 0x80A81060: initializeState_Fly_8Loop (daEnPataBlock_c::StateID_Fly_8Loop) */
static void ptb_initializeState_Fly_8Loop(GM_CTX) {
}

/* 0x80A81070: finalizeState_Fly_8Loop (daEnPataBlock_c::StateID_Fly_8Loop) */
static void ptb_finalizeState_Fly_8Loop(GM_CTX) {
}

/* 0x80A81080: executeState_Fly_8Loop (daEnPataBlock_c::StateID_Fly_8Loop) */
static void ptb_executeState_Fly_8Loop(GM_CTX) {
    I2_FN(0x80A81080u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1720);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1720;
    { ctx->lr = 0x80A810B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(31) + AC_POS_X);
    R(3) = R(31);
    BL(0x80A810BCu, hle_fn_3_DD9D0);
    LFS(1, R(31) + AC_POS_X);
    R(3) = 0x80AD0000u;
    LFS(0, PTB_RO_3818);
    FS(1, F(1) - F(31));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, R(0));
    }
}

/* 0x80A81110: initializeState_Fly_UpDown (daEnPataBlock_c::StateID_Fly_UpDown) */
static void ptb_initializeState_Fly_UpDown(GM_CTX) {
}

/* 0x80A81120: finalizeState_Fly_UpDown (daEnPataBlock_c::StateID_Fly_UpDown) */
static void ptb_finalizeState_Fly_UpDown(GM_CTX) {
}

/* 0x80A81130: executeState_Fly_UpDown (daEnPataBlock_c::StateID_Fly_UpDown) */
static void ptb_executeState_Fly_UpDown(GM_CTX) {
    I2_FN(0x80A81130u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1720);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1720;
    { ctx->lr = 0x80A81158u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A81160u, hle_fn_3_DD950);
}

/* 0x80A81180: initializeState_Still (daEnPataBlock_c::StateID_Still) */
static void ptb_initializeState_Still(GM_CTX) {
    GM_FN(0x80A81180u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = PTB_RO_37C0;
    R(5) = 0x80430000u;
    LFS(1, PTB_RO_3824);
    R(4) = 0x80430000u;
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, D_8042BB0C);
    FS(4, F(1) + F(0));
    LFS(2, PTB_RO_3838);
    LFS(0, D_8042BB08);
    LFS(1, PTB_RO_3818);
    FS(2, F(2) + F(0));
    LFS(0, PTB_RO_383C);
    FU(4) = FU(4) ^ 0x8000000000000000ull;
    STFS(sp + 8, 3);
    STFS(R(3) + 1904, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    STFS(R(3) + 824, 3);
    STFS(R(3) + 828, 3);
    STFS(R(3) + 832, 2);
    STFS(R(3) + 836, 2);
}

/* 0x80A81200: finalizeState_Still (daEnPataBlock_c::StateID_Still) */
static void ptb_finalizeState_Still(GM_CTX) {
}

/* 0x80A81210: executeState_Still (daEnPataBlock_c::StateID_Still) */
static void ptb_executeState_Still(GM_CTX) {
}

/* 0x80A81220: dtor (vtable + 0x48) */
static void ptb_dtor(GM_CTX) {
    I2_FN(0x80A81220u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1936;
        BL(0x80A81250u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(0) = a_ + 0x784u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 1924);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(3) + 100;
                R(4) = R(30) + 1924;
                BL(0x80A8127Cu, hle_fn_80161800);
            }
        }
        R(3) = R(30) + 1888;
        R(4) = -1;
        BL(0x80A81288u, __dt__12TileRendererFv_800145F0);
        R(3) = R(30) + 1844;
        R(4) = -1;
        BL(0x80A81294u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x6F8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A812A4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1720;
        R(4) = -1;
        BL(0x80A812B0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x80A812BCu, __dt__16dHeapAllocator_cFv_80069060);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x80A812D0u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A812DCu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A812ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A81310: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, patablock_static_init_81310: static initialiser of daEnPataBlock_c: its state objects Fly_Normal 0x80B19C48, Fly_8Loop 0x80B19C88, Fly_UpDown 0x80B19CC8, Still 0x80B19D08, each named (0x80B02298..) and registered for destruction) */
static void ptb_staticInit(GM_CTX) {
    I2_FN(0x80A81310u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, PTB_PROFILE);
    R(3) = PTB_PTMF;
    NV_R(27, gm_u32(PTB_PTMF));
    R(6) = PTB_PTMF + 12;
    R(5) = PTB_PTMF + 24;
    R(12) = gm_u32(PTB_PTMF + 4);
    NV_R(28, PTB_BSS_9C38);
    R(11) = gm_u32(PTB_PTMF + 8);
    R(4) = PTB_STR_FLY_NORMAL;
    R(10) = gm_u32(PTB_PTMF + 12);
    R(3) = PTB_BSS_9C48;
    R(9) = gm_u32(PTB_PTMF + 16);
    R(8) = gm_u32(PTB_PTMF + 20);
    R(7) = gm_u32(PTB_PTMF + 24);
    R(6) = gm_u32(PTB_PTMF + 28);
    R(0) = gm_u32(PTB_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A81394u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = PTB_BSS_9C48;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, PTB_DATA_2324);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A81650;
    R(10) = gm_u32(sp + 128);
    R(5) = PTB_BSS_9C38;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(PTB_BSS_9C48, R(30));
    gm_set_u32(PTB_BSS_9C54, R(27));
    gm_set_u32(PTB_BSS_9C58, R(12));
    gm_set_u32(PTB_BSS_9C5C, R(11));
    gm_set_u32(PTB_BSS_9C60, R(10));
    gm_set_u32(PTB_BSS_9C64, R(9));
    gm_set_u32(PTB_BSS_9C68, R(8));
    gm_set_u32(PTB_BSS_9C6C, R(7));
    gm_set_u32(PTB_BSS_9C70, R(6));
    gm_set_u32(PTB_BSS_9C74, R(0));
    BL(0x80A813FCu, __register_global_object_809A2E40);
    R(3) = PTB_PTMF + 36;
    R(6) = PTB_PTMF + 48;
    R(5) = PTB_PTMF + 60;
    NV_R(27, gm_u32(PTB_PTMF + 36));
    R(12) = gm_u32(PTB_PTMF + 40);
    R(4) = PTB_STR_FLY_8LOOP;
    R(11) = gm_u32(PTB_PTMF + 44);
    R(3) = PTB_BSS_9C88;
    R(10) = gm_u32(PTB_PTMF + 48);
    R(9) = gm_u32(PTB_PTMF + 52);
    R(8) = gm_u32(PTB_PTMF + 56);
    R(7) = gm_u32(PTB_PTMF + 60);
    R(6) = gm_u32(PTB_PTMF + 64);
    R(0) = gm_u32(PTB_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A8145Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = PTB_BSS_9C88;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A81650;
    R(11) = gm_u32(sp + 112);
    R(5) = PTB_BSS_9C78;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(PTB_BSS_9C88, R(30));
    gm_set_u32(PTB_BSS_9C94, R(27));
    gm_set_u32(PTB_BSS_9C98, R(12));
    gm_set_u32(PTB_BSS_9C9C, R(11));
    gm_set_u32(PTB_BSS_9CA0, R(10));
    gm_set_u32(PTB_BSS_9CA4, R(9));
    gm_set_u32(PTB_BSS_9CA8, R(8));
    gm_set_u32(PTB_BSS_9CAC, R(7));
    gm_set_u32(PTB_BSS_9CB0, R(6));
    gm_set_u32(PTB_BSS_9CB4, R(0));
    BL(0x80A814B8u, __register_global_object_809A2E40);
    R(3) = PTB_PTMF + 72;
    R(6) = PTB_PTMF + 84;
    R(5) = PTB_PTMF + 96;
    NV_R(27, gm_u32(PTB_PTMF + 72));
    R(12) = gm_u32(PTB_PTMF + 76);
    R(4) = PTB_STR_FLY_UPDOWN;
    R(11) = gm_u32(PTB_PTMF + 80);
    R(3) = PTB_BSS_9CC8;
    R(10) = gm_u32(PTB_PTMF + 84);
    R(9) = gm_u32(PTB_PTMF + 88);
    R(8) = gm_u32(PTB_PTMF + 92);
    R(7) = gm_u32(PTB_PTMF + 96);
    R(6) = gm_u32(PTB_PTMF + 100);
    R(0) = gm_u32(PTB_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A81518u, hle___ct__12dStateBase_cFPCc);
    R(3) = PTB_BSS_9CC8;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A81650;
    R(11) = gm_u32(sp + 76);
    R(5) = PTB_BSS_9CB8;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(PTB_BSS_9CC8, R(30));
    gm_set_u32(PTB_BSS_9CD4, R(27));
    gm_set_u32(PTB_BSS_9CD8, R(12));
    gm_set_u32(PTB_BSS_9CDC, R(11));
    gm_set_u32(PTB_BSS_9CE0, R(10));
    gm_set_u32(PTB_BSS_9CE4, R(9));
    gm_set_u32(PTB_BSS_9CE8, R(8));
    gm_set_u32(PTB_BSS_9CEC, R(7));
    gm_set_u32(PTB_BSS_9CF0, R(6));
    gm_set_u32(PTB_BSS_9CF4, R(0));
    BL(0x80A81574u, __register_global_object_809A2E40);
    R(3) = PTB_PTMF + 108;
    R(6) = PTB_PTMF + 120;
    R(5) = PTB_PTMF + 132;
    NV_R(27, gm_u32(PTB_PTMF + 108));
    R(12) = gm_u32(PTB_PTMF + 112);
    R(4) = PTB_STR_STILL;
    R(11) = gm_u32(PTB_PTMF + 116);
    R(3) = PTB_BSS_9D08;
    R(10) = gm_u32(PTB_PTMF + 120);
    R(9) = gm_u32(PTB_PTMF + 124);
    R(8) = gm_u32(PTB_PTMF + 128);
    R(7) = gm_u32(PTB_PTMF + 132);
    R(6) = gm_u32(PTB_PTMF + 136);
    R(0) = gm_u32(PTB_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A815D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = PTB_BSS_9D08;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A81650;
    R(10) = gm_u32(sp + 20);
    R(5) = PTB_BSS_9CF8;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(PTB_BSS_9D08, R(30));
    gm_set_u32(PTB_BSS_9D14, R(29));
    gm_set_u32(PTB_BSS_9D18, R(12));
    gm_set_u32(PTB_BSS_9D1C, R(11));
    gm_set_u32(PTB_BSS_9D20, R(10));
    gm_set_u32(PTB_BSS_9D24, R(9));
    gm_set_u32(PTB_BSS_9D28, R(8));
    gm_set_u32(PTB_BSS_9D2C, R(7));
    gm_set_u32(PTB_BSS_9D30, R(6));
    gm_set_u32(PTB_BSS_9D34, R(0));
    BL(0x80A81630u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnPataKuribo_c (pku, linked 0x80A817D0-0x80A82AAF) */

/* 0x80A817D0: the profile's build (EN_PATA_KURIBO): new daEnPataKuribo_c, its constructor inlined */
static void pku_build(GM_CTX) {
    I2_FN(0x80A817D0u);
    gptr sp = gm_frame_sp;
    R(3) = 2280;
    BL(0x80A817ECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A817FCu, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(29) + 1316;
        R(4) = D_80304938;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A81810u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A81820u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80A8182Cu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(31, 0x80AD0000u);
        R(4) = 0x80330000u;
        NV_R(31, PKU_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(4) = D_803295D8;
        R(3) = R(29) + 1484;
        gm_set_u32(R(29) + 1468, R(30));
        gm_set_u32(R(29) + 1472, R(4));
        gm_set_u32(R(29) + 1476, R(30));
        gm_set_u32(R(29) + 1480, R(30));
        BL(0x80A81858u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(28, R(29) + 1528);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1472, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1512, R(30));
        BL(0x80A81874u, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80330000u;
        NV_R(27, R(29) + 1824);
        R(3) = D_80329958;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80A818A4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 276, R(30));
        R(4) = D_8032989C;
        R(3) = R(27);
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(4));
        R(12) = gm_u32(R(27) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A818DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = PKU_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(3));
        R(3) = R(29) + 2144;
        gm_set_u32(R(29) + 2140, R(30));
        BL(0x80A818F4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 2208);
        R(3) = R(28);
        BL(0x80A81900u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(28) + 0, R(31));
        R(0) = 1;
        gm_set_u16(R(29) + 2264, R(30));
        gm_set_u16(R(29) + 2266, R(30));
        gm_set_u32(R(29) + 2272, R(0));
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A81930: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) */
static void pku_vf2C8(GM_CTX) {
    I2_FN(0x80A81930u);
    NV_R(31, PKU_RO_3840);
    NV_R(30, R(3));
    LFS(0, PKU_RO_3880);
    R(4) = R(30);
    STFS(R(3) + AC_SCALE_X, 0);
    R(5) = PKU_RO_3848;
    R(6) = PKU_RO_3858;
    R(7) = PKU_RO_3864;
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 492;
    BL(0x80A81978u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = gm_u8(R(30) + 913);
    R(5) = 0x80430000u;
    LFS(3, PKU_RO_3884);
    R(0) = 2;
    R(6) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8042BB20;
    LFS(2, PKU_RO_3888);
    R(4) = 0x80B20000u;
    LFS(0, PKU_RO_388C);
    R(3) = R(30);
    LFS(1, R(5) + R(6));
    R(4) = PKU_BSS_9D48;
    STFS(R(30) + 208, 3);
    STFS(R(30) + 212, 2);
    STFS(R(30) + 216, 3);
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    gm_set_u8(R(30) + 877, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A819DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A81A00: vf2C0 (vtable + 0x2C0) (past dEn_c's slots: the class's own) */
static void pku_vf2C0(GM_CTX) {
    I2_FN(0x80A81A00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, PKU_PROFILE);
    NV_R(29, R(3));
    R(5) = PKU_DATA_2364;
    R(6) = gm_u32(D_8042A038);
    R(4) = PKU_DATA_2374;
    R(3) = R(6) + 4;
    BL(0x80A81A3Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 2140, R(3));
    R(3) = R(29) + 2140;
    R(4) = PKU_DATA_2374;
    BL(0x80A81A4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 2144;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A81A70u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 2144;
    BL(0x80A81A78u, hle_sub_80064BD0);
    R(3) = R(29) + 2140;
    R(4) = PKU_DATA_237C;
    BL(0x80A81A84u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 2208;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A81AA4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80A81AC0: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void pku_vf2A4(GM_CTX) {
    I2_FN(0x80A81AC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A81AD8u, fn_800315F0);
    R(0) = gm_u32(R(31) + 2272);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = sp + 24;
        BL(0x80A81AF0u, hle_fn_3_DED70);
        R(3) = R(31) + 2144;
        R(4) = sp + 24;
        BL(0x80A81AFCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 2144;
        LFS(0, PKU_RO_3880);
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x80A81B1Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 2144;
        R(4) = 0;
        BL(0x80A81B28u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x80A81B40: (by use) calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void pku_f1B40(GM_CTX) {
    I2_FN(0x80A81B40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A81B64u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B00000u;
    R(3) = sp + 8;
    R(4) = PKU_DATA_2388;
    BL(0x80A81B78u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(30) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(31);
    BL(0x80A81B98u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x80A81BB0: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void pku_vf2CC(GM_CTX) {
    I2_FN(0x80A81BB0u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2272);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 420);
        LFS(0, R(3) + AC_POS_X);
        FS(0, F(0) + F(1));
        STFS(R(3) + AC_POS_X, 0);
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81BF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x80B20000u);
        R(4) = PKU_BSS_9D88;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = PKU_BSS_9D88;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A81C34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x80350000u);
        R(4) = D_8035352C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81C60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = D_8035352C;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A81C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A81CA0: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void pku_vf2A8(GM_CTX) {
    I2_FN(0x80A81CA0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2272);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 2272, R(0));
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 724);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81CD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803534EC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        BL(0x80A81CFCu, fn_80031950);
    }
}

/* 0x80A81D10: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void pku_vf2D0(GM_CTX) {
    I2_FN(0x80A81D10u);
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + 208);
    LFS(1, R(4) + AC_POS_X);
    LFS(0, R(4) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80A81D40u, hle_fn_80064A30);
    R(0) = gm_u32(R(31) + 2272);
    R(6) = 0x80AD0000u;
    R(4) = 0x80430000u;
    R(7) = rotl32(R(3), 2) & 0x3FCu;
    R(6) = PKU_RO_3870;
    R(5) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    LFS(0, R(6) + R(7));
    R(4) = (uint32_t)gm_s16(R(4) + R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(31) + 840, R(3));
    STFS(R(31) + AC_SPEED_X, 0);
    gm_set_u16(R(31) + AC_ANGLE_Y, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = PKU_BSS_9D88;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81DA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PKU_BSS_9D48;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A81DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81DE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_8035352C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80350000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_803534EC;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A81E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A81E40: hitCallback_Ice (vtable + 0x134) */
static void pku_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A81E40u);
    R(0) = gm_u32(R(3) + 1168);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(5) + 4);
        R(4) = 0x80AD0000u;
        LFS(0, PKU_RO_3884);
        LFS(1, R(5) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(3) + 1152, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 1152, R(0));
        }
        R(0) = 0;
        gm_set_u32(R(3) + 2272, R(0));
        R(4) = 0x80360000u;
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 48);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A81EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A81EC0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void pku_CreateIceActors(GM_CTX) {
    I2_FN(0x80A81EC0u);
    gptr sp = gm_frame_sp;
    R(6) = PKU_RO_3840;
    R(0) = gm_u32(R(3) + 2272);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        LFS(2, PKU_RO_3890);
        LFS(1, PKU_RO_3894);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        LFS(0, PKU_RO_3898);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(3, R(3) + AC_POS_Y);
            LFS(2, PKU_RO_389C);
            LFS(1, R(3) + AC_POS_X);
            FS(2, F(3) - F(2));
            LFS(0, PKU_RO_38A0);
            LFS(3, R(3) + AC_POS_Z);
            FS(0, F(1) - F(0));
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            STFS(sp + 16, 3);
        } else {
            LFS(3, R(3) + AC_POS_Y);
            LFS(2, PKU_RO_389C);
            LFS(1, PKU_RO_38A0);
            FS(2, F(3) - F(2));
            LFS(0, R(3) + AC_POS_X);
            LFS(3, R(3) + AC_POS_Z);
            FS(0, F(1) + F(0));
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            STFS(sp + 16, 3);
        }
    } else {
        LFS(1, R(3) + AC_POS_Y);
        LFS(0, PKU_RO_389C);
        LFS(2, PKU_RO_3898);
        FS(1, F(1) - F(0));
        LFS(3, R(3) + AC_POS_Z);
        LFS(0, R(3) + AC_POS_X);
        STFS(sp + 20, 2);
        STFS(sp + 24, 2);
        STFS(sp + 28, 2);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 3);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 8);
    R(4) = sp + 32;
    gm_set_u32(sp + 40, R(0));
    R(5) = 1;
    LFS(2, sp + 12);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 44, R(0));
    LFS(1, sp + 16);
    gm_set_u32(sp + 48, R(0));
    LFS(6, sp + 20);
    gm_set_u32(sp + 52, R(0));
    LFS(5, sp + 24);
    gm_set_u32(sp + 56, R(0));
    LFS(4, sp + 28);
    gm_set_u32(sp + 60, R(0));
    LFS(0, PKU_RO_3884);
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
    BL(0x80A82034u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A82050u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A82070: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) */
static void pku_vf2D4(GM_CTX) {
    R(0) = gm_u32(R(3) + 2272);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        R(4) = PKU_RO_3870;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        STFS(R(3) + AC_SPEED_X, 0);
        return;
    }
    R(0) = gm_u8(R(3) + 840);
    R(4) = PKU_RO_3878;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A820C0: vf238 (vtable + 0x238) (dEn_c's slot: _vf238) */
static void pku_vf238(GM_CTX) {
    I2_FN(0x80A820C0u);
    int skip_80A8215C = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 60);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A820E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PKU_BSS_9D48;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A82100u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8211Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = PKU_BSS_9D88;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A82134u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80A8215C = 1;
    }
    if (!skip_80A8215C) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803534EC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A82158u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A82170u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A82190: initializeState_Pata_Walk (daEnPataKuribo_c::StateID_Pata_Walk) */
static void pku_initializeState_Pata_Walk(GM_CTX) {
    I2_FN(0x80A82190u);
    gptr sp = gm_frame_sp;
    R(4) = PKU_DATA_2394;
    NV_R(31, PKU_RO_3840);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A821C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80A821D8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, PKU_RO_389C);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A821E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, PKU_RO_3880);
    R(3) = R(30) + 1412;
    BL(0x80A821F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80B00000u;
    R(3) = R(30) + 2140;
    R(4) = PKU_DATA_237C;
    BL(0x80A82204u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2208;
    R(4) = R(30) + 2144;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A8221Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, PKU_RO_3880);
    R(3) = R(30) + 2144;
    R(4) = R(30) + 2208;
    BL(0x80A8222Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, PKU_RO_3884);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1472;
    BL(0x80A8223Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, PKU_RO_3880);
    R(3) = R(30) + 1472;
    R(4) = 0;
    BL(0x80A8224Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 1472;
    R(4) = 0;
    R(5) = 0;
    BL(0x80A8225Cu, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    R(3) = 180;
    BL(0x80A82264u, rndInt__8dGameComFUl_800B2EE0);
    gm_set_u32(sp + 20, R(3));
    R(0) = 0x43300000u;
    { uint32_t ea_ = PKU_RO_38A8; FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 1472;
    gm_set_u32(sp + 16, R(0));
    R(4) = 0;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80A82288u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = gm_u8(R(30) + 840);
    R(6) = 0;
    LFS(1, PKU_RO_3884);
    R(3) = 0x80430000u;
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = PKU_RO_3870;
    LFS(2, PKU_RO_38A4);
    R(0) = 64;
    LFS(3, R(4) + R(5));
    LFS(0, D_8042B4D0);
    gm_set_u16(R(30) + 1280, R(6));
    STFS(R(30) + 276, 2);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + 248, 0);
    gm_set_u32(R(30) + 2268, R(6));
    gm_set_u16(R(30) + 2264, R(0));
}

/* 0x80A822F0: finalizeState_Pata_Walk (daEnPataKuribo_c::StateID_Pata_Walk) */
static void pku_finalizeState_Pata_Walk(GM_CTX) {
}

/* 0x80A82300: executeState_Pata_Walk (daEnPataKuribo_c::StateID_Pata_Walk) */
static void pku_executeState_Pata_Walk(GM_CTX) {
    I2_FN(0x80A82300u);
    NV_R(30, PKU_RO_3840);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A82338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 2144);
    R(3) = R(29) + 2144;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8234Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A82360u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A82368u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A82370u, hle_doSpriteMovement);
    R(3) = gm_u16(R(29) + 2264);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u16(R(29) + 2264, R(0));
    }
    R(3) = R(29);
    BL(0x80A8238Cu, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 1116);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(29) + 2264);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = R(29) + 172;
                BL(0x80A823BCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                R(0) = gm_u8(R(29) + 840);
                cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(4) = 0x80B20000u;
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = PKU_BSS_9D88;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A823E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            R(0) = gm_u16(R(29) + 1280);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29);
                BL(0x80A823FCu, fn_80031FA0);
                LFS(1, PKU_RO_3880);
                R(3) = R(29) + 2208;
                BL(0x80A82408u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(3) = gm_u16(R(29) + 2266);
                R(0) = R(3) + 1;
                R(0) = R(0) & 0x3u;
                CR0(ctx, R(0));
                gm_set_u16(R(29) + 2266, R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, PKU_RO_38B0);
                    STFS(R(29) + AC_SPEED_Y, 0);
                } else {
                    LFS(0, PKU_RO_38B4);
                    STFS(R(29) + AC_SPEED_Y, 0);
                }
                R(0) = gm_u16(R(29) + 2266);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 80;
                    gm_set_u16(R(29) + 1280, R(0));
                }
            } else {
                LFS(0, PKU_RO_3884);
                R(3) = R(29) + 2208;
                STFS(R(29) + AC_SPEED_Y, 0);
                LFS(1, PKU_RO_38B8);
                BL(0x80A8245Cu, hle_querySomething__Q23m3d6fanm_cFv);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, PKU_RO_3884);
                    R(3) = R(29) + 2208;
                    BL(0x80A82470u, hle_setUpdateRate__Q23m3d6banm_cFf);
                }
            }
        }
    }
    R(0) = R(31) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + AC_SPEED_Y);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(0) = R(31) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PKU_BSS_9D88;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A824A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, PKU_RO_3880);
    R(3) = R(29);
    R(4) = R(29) + 172;
    BL(0x80A824B8u, hle_DoStuffAndMarkDead);
}

/* 0x80A824E0: initializeState_Pata_Turn (daEnPataKuribo_c::StateID_Pata_Turn) */
static void pku_initializeState_Pata_Turn(GM_CTX) {
    LFS(0, R(3) + AC_SPEED_X);
    R(6) = 0x80430000u;
    R(0) = gm_u8(R(3) + 840);
    R(5) = 0x80430000u;
    FU(3) = FU(0) ^ 0x8000000000000000ull;
    R(4) = 0x80AD0000u;
    LFS(2, D_8042B4CC);
    R(0) = R(0) ^ 0x1u;
    LFS(1, D_8042B4D0);
    LFS(0, PKU_RO_3884);
    gm_set_u8(R(3) + 840, R(0));
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + 244, 2);
    STFS(R(3) + 248, 1);
    STFS(R(3) + 252, 0);
}

/* 0x80A82520: finalizeState_Pata_Turn (daEnPataKuribo_c::StateID_Pata_Turn) */
static void pku_finalizeState_Pata_Turn(GM_CTX) {
}

/* 0x80A82530: executeState_Pata_Turn (daEnPataKuribo_c::StateID_Pata_Turn) */
static void pku_executeState_Pata_Turn(GM_CTX) {
    I2_FN(0x80A82530u);
    NV_R(31, R(3));
    BL(0x80A82548u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A82550u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A82564u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A8256Cu, hle_SomeStrangeModification);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, PKU_RO_3880);
    R(4) = R(31) + 172;
    BL(0x80A82580u, hle_DoStuffAndMarkDead);
    R(4) = 0x80430000u;
    R(6) = gm_u8(R(31) + 840);
    R(0) = (uint32_t)gm_s16(D_8042B4C8);
    R(5) = 0x80430000u;
    R(4) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + 258;
    R(5) = D_8042C1A4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = (uint32_t)gm_s16(R(5) + R(4));
    R(5) = (uint32_t)(int16_t)R(0);
    BL(0x80A825ACu, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PKU_BSS_9D48;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A825D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A825F0: vf2C4 (vtable + 0x2C4) (past dEn_c's slots: the class's own) */
static void pku_vf2C4(GM_CTX) {
    I2_FN(0x80A825F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A82618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2272);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 2144);
        R(3) = R(31) + 2144;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A82638u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A82650: dtor (vtable + 0x48) */
static void pku_dtor(GM_CTX) {
    I2_FN(0x80A82650u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x8A0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A82688u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 2144;
        R(4) = -1;
        BL(0x80A82694u, hle___dt__Q23m3d5mdl_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(29); R(31) = a_ + 0x720u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80330000u;
                    R(3) = R(31);
                    R(4) = D_80329958;
                    gm_set_u32(R(31) + 0, R(4));
                    BL(0x80A826BCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = 0;
                        BL(0x80A826D0u, hle___dt__Q23EGG6EffectFv);
                    }
                }
            }
            { uint32_t a_ = R(29); R(31) = a_ + 0x5F8u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A826ECu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A82700u, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1472;
            R(4) = -1;
            BL(0x80A8270Cu, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A8271Cu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A82728u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A82734u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A82740u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A82750u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A82770: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, patakuribo_static_init_82770: static initialiser of daEnPataKuribo_c: its state objects Pata_Walk 0x80B19D48 and Pata_Turn 0x80B19D88, named (0x80B026F0, 0x80B02714) and registered for destruction) */
static void pku_staticInit(GM_CTX) {
    I2_FN(0x80A82770u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, PKU_PROFILE);
    R(3) = PKU_PTMF;
    NV_R(27, gm_u32(PKU_PTMF));
    R(6) = PKU_PTMF + 12;
    R(5) = PKU_PTMF + 24;
    R(12) = gm_u32(PKU_PTMF + 4);
    NV_R(28, PKU_BSS_9D38);
    R(11) = gm_u32(PKU_PTMF + 8);
    R(4) = PKU_STR_PATA_WALK;
    R(10) = gm_u32(PKU_PTMF + 12);
    R(3) = PKU_BSS_9D48;
    R(9) = gm_u32(PKU_PTMF + 16);
    R(8) = gm_u32(PKU_PTMF + 20);
    R(7) = gm_u32(PKU_PTMF + 24);
    R(6) = gm_u32(PKU_PTMF + 28);
    R(0) = gm_u32(PKU_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A827F4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = PKU_BSS_9D48;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, PKU_DATA_2738);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80A82930;
    R(10) = gm_u32(sp + 56);
    R(5) = PKU_BSS_9D38;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(PKU_BSS_9D48, R(30));
    gm_set_u32(PKU_BSS_9D54, R(27));
    gm_set_u32(PKU_BSS_9D58, R(12));
    gm_set_u32(PKU_BSS_9D5C, R(11));
    gm_set_u32(PKU_BSS_9D60, R(10));
    gm_set_u32(PKU_BSS_9D64, R(9));
    gm_set_u32(PKU_BSS_9D68, R(8));
    gm_set_u32(PKU_BSS_9D6C, R(7));
    gm_set_u32(PKU_BSS_9D70, R(6));
    gm_set_u32(PKU_BSS_9D74, R(0));
    BL(0x80A8285Cu, __register_global_object_809A2E40);
    R(3) = PKU_PTMF + 36;
    R(6) = PKU_PTMF + 48;
    R(5) = PKU_PTMF + 60;
    NV_R(27, gm_u32(PKU_PTMF + 36));
    R(12) = gm_u32(PKU_PTMF + 40);
    R(4) = PKU_STR_PATA_TURN;
    R(11) = gm_u32(PKU_PTMF + 44);
    R(3) = PKU_BSS_9D88;
    R(10) = gm_u32(PKU_PTMF + 48);
    R(9) = gm_u32(PKU_PTMF + 52);
    R(8) = gm_u32(PKU_PTMF + 56);
    R(7) = gm_u32(PKU_PTMF + 60);
    R(6) = gm_u32(PKU_PTMF + 64);
    R(0) = gm_u32(PKU_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A828BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = PKU_BSS_9D88;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A82930;
    R(10) = gm_u32(sp + 20);
    R(5) = PKU_BSS_9D78;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(PKU_BSS_9D88, R(30));
    gm_set_u32(PKU_BSS_9D94, R(29));
    gm_set_u32(PKU_BSS_9D98, R(12));
    gm_set_u32(PKU_BSS_9D9C, R(11));
    gm_set_u32(PKU_BSS_9DA0, R(10));
    gm_set_u32(PKU_BSS_9DA4, R(9));
    gm_set_u32(PKU_BSS_9DA8, R(8));
    gm_set_u32(PKU_BSS_9DAC, R(7));
    gm_set_u32(PKU_BSS_9DB0, R(6));
    gm_set_u32(PKU_BSS_9DB4, R(0));
    BL(0x80A82918u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnPataMet_c (pm, linked 0x80A82AB0-0x80A8428F) */

/* 0x80A82AB0: the profile's build (EN_PATAMET): new daEnPataMet_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, patamet_build_82ab0: build function in a profile of daEnPataMet_c (vtable 0x80B02828): allocates 2104 bytes, dEn_c constructor, that vtable, heap allocator +1320, model +1352, anim +1416, three RideableActorColliders +1472/+1564/+1656 and a level effect +1748; returns the object or 0) */
static void pm_build(GM_CTX) {
    I2_FN(0x80A82AB0u);
    R(3) = 2104;
    BL(0x80A82AD0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A82AE0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1320;
        R(4) = PM_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A82AF4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A82B04u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x80A82B10u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(30) + 1472;
        R(4) = PM_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A82B24u, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(30) + 1564;
        BL(0x80A82B2Cu, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(30) + 1656;
        BL(0x80A82B34u, __ct__21RideableActorColliderFv_800DB450);
        NV_R(29, R(30) + 1748);
        R(3) = R(29);
        BL(0x80A82B40u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80A82B90: the profile's build (EN_BIG_PATAMET): new daEnPataMet_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, patamet_build2_82b90: a second build function identical to 0x80A82AB0, constants included: 2104 bytes, the same members and vtable 0x80B02828) */
static void pm_buildBig(GM_CTX) {
    I2_FN(0x80A82B90u);
    R(3) = 2104;
    BL(0x80A82BB0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A82BC0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1320;
        R(4) = PM_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A82BD4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A82BE4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x80A82BF0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(30) + 1472;
        R(4) = PM_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A82C04u, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(30) + 1564;
        BL(0x80A82C0Cu, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(30) + 1656;
        BL(0x80A82C14u, __ct__21RideableActorColliderFv_800DB450);
        NV_R(29, R(30) + 1748);
        R(3) = R(29);
        BL(0x80A82C20u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80A82C70: create (vtable + 0x8) - (gm_en_enemies.c, patamet_create_82c70: daEnPataMet_c create: profile 0x21C is the small one (+2072 = 0) and others the big one (+2072 = 1), each with its scale and +2060; direction +840 = settings nybble 0, +2064 = nybble 4-7, a speed +2100 from nybble 24-27 (negated when +2064 is set), home y +2056, rot.y from 0x80AD3988, model setup fn_3_E0470; the riding colliders (one for small, three placed by direction for big) and the collision +328 from its table, all added to their lists; then the state 0x80B19DC8 (Move); returns 1) */
static void pm_create(GM_CTX) {
    I2_FN(0x80A82C70u);
    gptr sp = gm_frame_sp;
    int skip_80A82E2C = 0;
    int skip_80A82E90 = 0;
    int skip_80A82EC0 = 0;
    NV_R(31, PM_RO_38C0);
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x21Cu);
    if (CR_BIT(ctx, 2)) {
        LFS(0, PM_RO_3990);
        R(0) = 0;
        LFS(1, PM_RO_398C);
        gm_set_u32(R(3) + 2072, R(0));
        STFS(R(3) + 2060, 1);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        STFS(R(3) + AC_SCALE_Z, 0);
    } else {
        LFS(0, PM_RO_3998);
        R(0) = 1;
        LFS(1, PM_RO_3994);
        gm_set_u32(R(3) + 2072, R(0));
        STFS(R(3) + 2060, 1);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        STFS(R(3) + AC_SCALE_Z, 0);
    }
    R(5) = gm_u32(R(3) + 4);
    R(0) = 0x43300000u;
    LFS(3, R(3) + AC_POS_Y);
    R(4) = rotl32(R(5), 24) & 0xFu;
    gm_set_u32(sp + 12, R(4));
    R(4) = rotl32(R(5), 28) & 0xFu;
    CR0(ctx, R(4));
    R(5) = R(5) & 0xFu;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = PM_RO_39C8; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(0, PM_RO_399C);
    FS(1, F(1) - F(2));
    gm_set_u8(R(3) + 840, R(5));
    gm_set_u32(R(3) + 2064, R(4));
    FS(0, F(0) * F(1));
    STFS(R(3) + 2056, 3);
    STFS(R(3) + 2100, 0);
    if (!CR_BIT(ctx, 2)) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(3) + 2100, 0);
    }
    R(0) = gm_u8(R(3) + 840);
    R(5) = 0;
    LFS(0, PM_RO_39A0);
    R(4) = PM_RO_3988;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(1, R(3) + 2100);
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u8(R(3) + 877, R(5));
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    R(3) = R(30);
    BL(0x80A82D68u, hle_fn_3_E0470);
    R(0) = gm_u32(R(30) + 2072);
    R(3) = 0x80430000u;
    R(4) = gm_u8(D_80429D28);
    R(3) = 3;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(30) + 1546, R(4));
    gm_set_u8(R(30) + 1541, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80A82E2C = 1;
        if (!skip_80A82E2C) {
            LFS(1, PM_RO_39B0);
            R(4) = R(30);
            LFS(2, PM_RO_3994);
            R(3) = R(30) + 1564;
            LFS(3, PM_RO_39B4);
            LFS(4, PM_RO_39B8);
            BL(0x80A82DE0u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
            LFS(1, PM_RO_39BC);
            R(4) = R(30);
            LFS(2, PM_RO_39B8);
            R(3) = R(30) + 1656;
            LFS(3, PM_RO_39C0);
            LFS(4, PM_RO_3994);
            BL(0x80A82DFCu, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
            LFS(2, PM_RO_39B8);
            R(4) = R(30);
            LFS(1, PM_RO_39B4);
            R(3) = R(30) + 1472;
            FU(4) = FU(2);
            LFS(3, PM_RO_39BC);
            BL(0x80A82E18u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
            R(4) = R(30);
            R(3) = R(30) + 328;
            R(5) = PM_RO_3940;
            BL(0x80A82E28u, hle_ActivePhysics_InitWithStruct);
            skip_80A82E90 = 1;
        }
    }
    if (!skip_80A82E2C && !skip_80A82E90) {
        LFS(2, PM_RO_39A8);
        R(4) = R(30);
        LFS(1, PM_RO_39A4);
        R(3) = R(30) + 1472;
        FU(4) = FU(2);
        LFS(3, PM_RO_39AC);
        BL(0x80A82DA4u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = PM_RO_391C;
        BL(0x80A82DB4u, hle_ActivePhysics_InitWithStruct);
        skip_80A82EC0 = 1;
    }
    if (!skip_80A82E90 && !skip_80A82EC0) {
        LFS(1, PM_RO_39C0);
        R(4) = R(30);
        LFS(2, PM_RO_3994);
        R(3) = R(30) + 1564;
        LFS(3, PM_RO_39BC);
        LFS(4, PM_RO_39B8);
        BL(0x80A82E48u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
        LFS(1, PM_RO_39B4);
        R(4) = R(30);
        LFS(2, PM_RO_39B8);
        R(3) = R(30) + 1656;
        LFS(3, PM_RO_39B0);
        LFS(4, PM_RO_3994);
        BL(0x80A82E64u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
        LFS(2, PM_RO_39B8);
        R(4) = R(30);
        LFS(1, PM_RO_39BC);
        R(3) = R(30) + 1472;
        FU(4) = FU(2);
        LFS(3, PM_RO_39B4);
        BL(0x80A82E80u, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = PM_RO_3964;
        BL(0x80A82E90u, hle_ActivePhysics_InitWithStruct);
    }
    if (!skip_80A82EC0) {
        R(5) = 0x80430000u;
        R(4) = 3;
        R(0) = gm_u8(D_80429D28);
        R(3) = R(30) + 1656;
        gm_set_u8(R(30) + 1638, R(0));
        gm_set_u8(R(30) + 1633, R(4));
        R(0) = gm_u8(D_80429D28);
        gm_set_u8(R(30) + 1730, R(0));
        gm_set_u8(R(30) + 1725, R(4));
        BL(0x80A82EB8u, addToList__13BasicColliderFv_800DAE80);
        R(3) = R(30) + 1564;
        BL(0x80A82EC0u, addToList__13BasicColliderFv_800DAE80);
    }
    R(3) = R(30) + 1472;
    BL(0x80A82EC8u, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(30) + 328;
    BL(0x80A82ED0u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = PM_BSS_9DC8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A82EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A82F10: execute (vtable + 0x20) - (gm_en_enemies.c, patamet_execute_82f10: daEnPataMet_c execute: does nothing (returns 1) when the flag byte +0x90000+198 of the global 0x80429DD0 is set and the actor is left of the view edge (0x80429E00 +56) by a margin; else counts +2068 down, sets rot.y to 0x80AD3988[direction] plus or minus 1860, fn_3_E0930, runs the state manager, updates the riding colliders (+1472, and +1564/+1656 for the big one), and deletes itself (+912) when checkZoneBoundaries(6) says so; returns 1) */
static void pm_execute(GM_CTX) {
    I2_FN(0x80A82F10u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(D_80429DD0);
    R(5) = gm_u32(D_80429E00);
    R(4) = R(4) + 0x90000u;
    R(0) = gm_u8(R(4) + 198);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(2, R(5) + 56);
        LFS(0, PM_RO_3994);
        LFS(1, R(3) + AC_POS_X);
        FS(0, F(2) - F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(4) = gm_u32(R(3) + 2068);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2068, R(0));
    }
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(0) = rotl32(R(0), 1) & 0x1FEu;
        R(4) = PM_RO_3988;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
        R(0) = R(4) + 1860;
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    } else {
        R(4) = 0x80AD0000u;
        R(0) = rotl32(R(0), 1) & 0x1FEu;
        R(4) = PM_RO_3988;
        R(4) = (uint32_t)gm_s16(R(4) + R(0));
        R(0) = R(4) - 1860;
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    }
    R(3) = R(31);
    BL(0x80A82FC4u, hle_fn_3_E0930);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A82FD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A82FECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2072);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1564);
        R(3) = R(31) + 1564;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8300Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1656);
        R(3) = R(31) + 1656;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A83020u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    R(4) = 6;
    BL(0x80A8302Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(31) + 912);
        R(3) = R(31);
        BL(0x80A83040u, hle_Delete__13dStageActor_cFUc);
    }
    R(3) = 1;
}

/* 0x80A83060: draw (vtable + 0x2C) - (gm_en_enemies.c, patamet_draw_83060: daEnPataMet_c draw: skipped (returns 1) under the same flag when outside the view range; else the matrix +124 from changePosAngle, the position raised by +2060 and rotations Y, X, Z, given to the model +1352 with the scale +220 and calcWorld; the big one keeps node 0's translation at +2044..+2052; then the model's vfunc +20; returns 1) */
static void pm_draw(GM_CTX) {
    I2_FN(0x80A83060u);
    gptr sp = gm_frame_sp;
    int skip_80A830CC = 0;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(D_80429DD0);
    R(5) = gm_u32(D_80429E00);
    R(4) = R(4) + 0x90000u;
    R(0) = gm_u8(R(4) + 198);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(3, R(5) + 56);
        LFS(1, PM_RO_3994);
        LFS(2, R(3) + AC_POS_X);
        FS(0, F(3) - F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, R(5) + 64);
            FS(0, F(3) + F(0));
            FS(0, F(1) + F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            if (!CR_BIT(ctx, 1)) skip_80A830CC = 1;
        }
        if (!skip_80A830CC) {
            R(3) = 1;
            return;
        }
    }
    LFS(0, R(3) + AC_POS_Z);
    R(4) = sp + 20;
    LFS(1, R(3) + AC_POS_Y);
    R(5) = 1;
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
    BL(0x80A8310Cu, hle_fn_80064AF0);
    LFS(1, sp + 32);
    R(3) = R(31) + 124;
    LFS(0, R(31) + 2060);
    LFS(3, sp + 36);
    FS(2, F(1) + F(0));
    LFS(1, sp + 28);
    BL(0x80A83128u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A8313Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A83150u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A83164u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 124;
    BL(0x80A83170u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 220;
    BL(0x80A8317Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80A83188u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = gm_u32(R(31) + 2072);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1352;
        R(5) = sp + 40;
        R(4) = 0;
        BL(0x80A831A4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(2, sp + 84);
        LFS(1, sp + 68);
        LFS(0, sp + 52);
        STFS(R(31) + 2044, 0);
        STFS(R(31) + 2048, 1);
        STFS(R(31) + 2052, 2);
    }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A831D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A831F0: doDelete (vtable + 0x14) */
static void pm_doDelete(GM_CTX) {
    I2_FN(0x80A831F0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1472;
    BL(0x80A8320Cu, fn_800DAED0);
    R(0) = gm_u32(R(31) + 2072);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1564;
        BL(0x80A83220u, fn_800DAED0);
        R(3) = R(31) + 1656;
        BL(0x80A83228u, fn_800DAED0);
    }
    R(3) = 1;
}

/* 0x80A83240: (gm_en_enemies.c, patamet_model_setup_83240: daEnPataMet_c model setup: frame heap on +1320, the archive and brres chosen by the size +2072 (met_pata or met_pataBig, tables 0x80B027A0 / 0x80B027D8), model +1352 (setup, fn_80064BD0), the anim chr "wait" +1416 bound and set to a random frame of its length; the heap adjusted) */
static void pm_modelSetup(GM_CTX) {
    I2_FN(0x80A83240u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, PM_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A83280u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(29) + 2072);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = PM_DATA_27A0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = PM_DATA_27D8;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x80A832A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 2072);
    R(4) = PM_DATA_27E0;
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A832C4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 16;
    R(5) = R(29) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A832E8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x80A832F0u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = PM_DATA_27E8;
    BL(0x80A832FCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x80A83320u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1416;
    R(4) = R(29) + 1352;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80A83338u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1352;
    LFS(1, PM_RO_3998);
    R(4) = R(29) + 1416;
    BL(0x80A8334Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(0, R(29) + 1456);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 28);
    BL(0x80A83360u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(3));
    R(4) = 0x80AD0000u;
    { uint32_t ea_ = PM_RO_39D0; FU(1) = ld64(base, ea_); }
    R(3) = R(29) + 1416;
    gm_set_u32(sp + 32, R(0));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80A83388u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(29) + 1320;
    BL(0x80A83390u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A833B0: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void pm_f33B0(GM_CTX) {
    I2_FN(0x80A833B0u);
    gptr sp = gm_frame_sp;
    R(5) = PM_DATA_2808;
    FU(31) = FU(1);
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    R(4) = gm_u32(R(5) + R(31));
    NV_R(29, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A833F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(3));
    R(4) = PM_RO_39D8;
    R(3) = R(29) + 1416;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    BL(0x80A83414u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 1416;
    BL(0x80A83424u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1416;
    LFS(1, PM_RO_3998);
    BL(0x80A83434u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 2076, R(30));
}

/* 0x80A83460: (by use) calls getPlayer, testFlag, create */
static void pm_f3460(GM_CTX) {
    I2_FN(0x80A83460u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(30, PM_RO_39E4);
    NV_R(28, 0);
    LFS(31, PM_RO_39A0);
    NV_R(31, 0x80430000u);
    NV_R(29, 0x80430000u);
    NV_R(30, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x80A834ACu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(28) & 0xFFu;
            R(4) = gm_u8(D_80429CA8);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 83;
                BL(0x80A834D4u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(4) = gm_u32(D_80429E00);
                    R(5) = sp + 8;
                    LFS(0, R(27) + AC_POS_Z);
                    R(3) = 60;
                    LFS(3, R(4) + 60);
                    R(4) = 135;
                    LFS(1, R(27) + AC_POS_Y);
                    R(6) = 0;
                    LFS(2, R(27) + AC_POS_X);
                    FS(3, F(30) + F(3));
                    STFS(sp + 20, 2);
                    R(7) = 0;
                    STFS(sp + 24, 1);
                    STFS(sp + 28, 0);
                    STFS(sp + 8, 2);
                    STFS(sp + 12, 3);
                    STFS(sp + 16, 31);
                    BL(0x80A83524u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                }
            }
        }
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80A83560: (by use) calls cvtSndObjctPos, fn_80198290; 1 call to the row's own */
static void pm_f3560(GM_CTX) {
    I2_FN(0x80A83560u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)(int8_t)R(5);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, 0x80B20000u);
            R(0) = gm_u8(PM_BSS_9E1C);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(29, 0x80B20000u);
                NV_R(31, 551);
                R(12) = PM_BSS_9DF8;
                R(11) = 552;
                R(10) = 553;
                R(9) = 554;
                R(8) = 555;
                R(7) = 556;
                R(6) = 557;
                R(4) = 558;
                R(0) = 1;
                gm_set_u32(PM_BSS_9DF8, R(31));
                gm_set_u32(PM_BSS_9DFC, R(31));
                gm_set_u32(PM_BSS_9E00, R(11));
                gm_set_u32(PM_BSS_9E04, R(10));
                gm_set_u32(PM_BSS_9E08, R(9));
                gm_set_u32(PM_BSS_9E0C, R(8));
                gm_set_u32(PM_BSS_9E10, R(7));
                gm_set_u32(PM_BSS_9E14, R(6));
                gm_set_u32(PM_BSS_9E18, R(4));
                gm_set_u8(PM_BSS_9E1C, R(0));
            }
            R(0) = (uint32_t)(int8_t)R(5);
            NV_R(31, 0);
            R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(29, R(3) + R(8));
            R(0) = gm_u32(R(29) + 2080);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(5) = 0x80430000u;
                R(0) = gm_u32(D_80429F10);
                R(4) = R(0) + R(8);
                R(6) = gm_u32(R(4) + AC_ANGLE_X);
                R(0) = R(6) + 1;
                gm_set_u32(R(4) + AC_ANGLE_X, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                gm_set_u32(R(29) + 2080, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(31, 1);
                } else {
                    R(0) = gm_u32(D_80429F10);
                    R(7) = 0;
                    R(5) = 0x80430000u;
                    R(4) = R(30) + 172;
                    R(6) = R(0) + R(8);
                    gm_set_u32(R(6) + AC_ANGLE_X, R(7));
                    R(0) = gm_u32(R(3) + 2072);
                    R(3) = sp + 16;
                    NV_R(27, gm_u32(D_80429D5C));
                    NV_R(28, (uint32_t)(int16_t)R(0));
                    BL(0x80A83660u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(27);
                    R(6) = R(28);
                    R(5) = sp + 16;
                    R(4) = 559;
                    R(7) = 0;
                    BL(0x80A83678u, fn_80198290);
                    R(3) = R(30);
                    BL(0x80A83680u, hle_fn_3_E0690);
                }
            } else {
                NV_R(31, 1);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 2080);
                R(4) = 0x80B20000u;
                R(5) = gm_u32(R(30) + 2072);
                R(3) = 0x80430000u;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = PM_BSS_9DF8;
                NV_R(27, gm_u32(R(4) + R(0)));
                NV_R(28, (uint32_t)(int16_t)R(5));
                NV_R(29, gm_u32(D_80429D5C));
                R(3) = sp + 8;
                R(4) = R(30) + 172;
                BL(0x80A836C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(4) = R(27);
                R(6) = R(28);
                R(5) = sp + 8;
                R(7) = 0;
                BL(0x80A836E0u, fn_80198290);
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A83700: (gm_en_enemies.c, patamet_drop_riders_83700: daEnPataMet_c: for each of the 4 players whose word +2080[i] is set, when the player is missing or has flag 4, 58 or 83, or the +628 bits 0x2000, 0x10000 or 0x4000 without 0x8000, clears +2080[i] and the word +256 of the entry i of the array the global 0x80429F10 points to) */
static void pm_dropRiders(GM_CTX) {
    I2_FN(0x80A83700u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(29) + 2080);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            NV_R(27, 0);
            BL(0x80A8373Cu, hle_getCtrlPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(26, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 4;
                BL(0x80A83750u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, 1);
                }
                R(3) = R(26);
                R(4) = 58;
                BL(0x80A83768u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, 1);
                }
                R(3) = gm_u32(R(26) + 628);
                R(0) = R(3) & 0x2000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, 1);
                }
                R(0) = R(3) & 0x4000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(3) & 0x8000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        NV_R(27, 1);
                    }
                }
                R(0) = R(3) & 0x10000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, 1);
                }
                R(3) = R(26);
                R(4) = 83;
                BL(0x80A837B0u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, 1);
                }
            } else {
                NV_R(27, 1);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(29) + 2080, R(30));
                R(0) = (uint32_t)(int8_t)R(28);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(D_80429F10);
                R(3) = R(3) + R(0);
                gm_set_u32(R(3) + AC_ANGLE_X, R(30));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80A83810: (by use) calls testFlag, isAnimationDone__Q23m3d6fanm_cFv, setFlag; 4 calls to the row's own; 2 virtual / pointer calls */
static void pm_f3810(GM_CTX) {
    I2_FN(0x80A83810u);
    int skip_80A838F4 = 0;
    int skip_80A83904 = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = 128;
    NV_R(29, PM_RO_38C0);
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8385Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = PM_RO_39E8;
        R(0) = (uint32_t)(int8_t)R(0);
        R(3) = gm_u8(R(3) + R(0));
    }
    R(0) = gm_u8(R(30) + 2096);
    R(0) = R(0) &R(3);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 28;
        BL(0x80A83884u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 31;
            BL(0x80A83898u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 2072);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) skip_80A838F4 = 1;
                if (!skip_80A838F4) {
                    LFS(1, PM_RO_39F8);
                    LFS(0, PM_RO_3998);
                    STFS(R(30) + AC_SPEED_Y, 1);
                    STFS(R(30) + 248, 0);
                    skip_80A83904 = 1;
                }
            }
        }
        if (!skip_80A838F4 && !skip_80A83904) {
            R(0) = gm_u32(R(30) + 2072);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, PM_RO_39F0);
                LFS(0, PM_RO_39F4);
                STFS(R(30) + AC_SPEED_Y, 1);
                STFS(R(30) + 248, 0);
                skip_80A83904 = 1;
            }
            if (!skip_80A83904) {
                LFS(1, PM_RO_39EC);
                LFS(0, PM_RO_3998);
                STFS(R(30) + AC_SPEED_Y, 1);
                STFS(R(30) + 248, 0);
                skip_80A83904 = 1;
            }
        }
        if (!skip_80A83904) {
            LFS(1, PM_RO_39FC);
            LFS(0, PM_RO_39F4);
            STFS(R(30) + AC_SPEED_Y, 1);
            STFS(R(30) + 248, 0);
        }
        LFS(0, PM_RO_3A00);
        R(3) = R(31);
        STFS(R(30) + 276, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A83920u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = R(30);
        R(0) = gm_u8(R(4) + 0);
        R(4) = R(31);
        R(5) = (uint32_t)(int8_t)R(0);
        BL(0x80A83938u, hle_fn_3_E0790);
        R(0) = gm_u32(R(30) + 2076);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = PM_RO_3910;
            R(3) = R(30);
            LFS(1, PM_RO_3914);
            R(4) = 1;
            BL(0x80A83958u, hle_fn_3_E05E0);
        }
    }
    R(0) = gm_u32(R(30) + 2076);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1416;
        BL(0x80A8396Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 2072);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(30) + AC_SPEED_Y);
                LFS(0, PM_RO_39A0);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, PM_RO_3998);
                    R(3) = R(30);
                    R(4) = 2;
                    BL(0x80A839A4u, hle_fn_3_E05E0);
                }
            } else {
                LFS(1, R(30) + AC_SPEED_Y);
                LFS(0, PM_RO_39A0);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, PM_RO_3998);
                    R(3) = R(30);
                    R(4) = 2;
                    BL(0x80A839CCu, hle_fn_3_E05E0);
                }
            }
        }
    }
    R(3) = R(31);
    R(4) = 137;
    BL(0x80A839D8u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = 131;
    BL(0x80A839E4u, hle_setFlag__10daPlBase_cFi);
    R(0) = 60;
    gm_set_u32(R(30) + 2068, R(0));
}

/* 0x80A83A10: (by use) 4 calls to the row's own; 4 virtual / pointer calls - (gm_en_enemies.c, patamet_rider_check_83a10: daEnPataMet_c: walks the rider lists of its riding colliders (+1488, also +1580 / +1672 for the big one), calling fn_3_E0A40 for riders of kind +908 1 or 2 and building a mask (0x80 for kind 2, else a bit from 0x80AD39E8 by player); with no riders it stops or returns the vertical speed toward the home y +2056 (fn_3_E05E0 when +2076, flag +2097); with riders the big one plays "Wm_en_patametsweat" at +2044; the mask kept at +2096) */
static void pm_riderCheck(GM_CTX) {
    I2_FN(0x80A83A10u);
    gptr sp = gm_frame_sp;
    int skip_80A83AA0 = 0;
    int skip_80A83B24 = 0;
    int skip_80A83B9C = 0;
    NV_R(31, 0x80AD0000u);
    NV_R(26, gm_u32(R(3) + 1488));
    NV_R(31, PM_RO_38C0);
    NV_R(29, R(3));
    NV_R(28, PM_RO_39E8);
    NV_R(30, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        NV_R(27, gm_u32(R(26) + 4));
        R(0) = gm_u8(R(27) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) skip_80A83AA0 = 1;
        }
        if (!skip_80A83AA0) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(0) = R(30) | 0x80u;
                NV_R(30, R(0) & 0xFFu);
            } else {
                R(12) = gm_u32(R(27) + FB_VTABLE);
                R(3) = R(27);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A83A80u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = gm_u8(R(28) + R(0));
                R(0) = R(30) | R(0);
                NV_R(30, R(0) & 0xFFu);
            }
            R(3) = R(29);
            R(4) = R(27);
            BL(0x80A83AA0u, hle_fn_3_E0A40);
        }
        skip_80A83AA0 = 0;
        NV_R(26, gm_u32(R(26) + 12));
    }
    R(0) = gm_u32(R(29) + 2072);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        NV_R(26, gm_u32(R(29) + 1580));
        NV_R(28, PM_RO_39E8);
        for (;;) {                                  /* (entered at its test) */
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(27, gm_u32(R(26) + 4));
            R(0) = gm_u8(R(27) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 2)) skip_80A83B24 = 1;
            }
            if (!skip_80A83B24) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(30) | 0x80u;
                    NV_R(30, R(0) & 0xFFu);
                } else {
                    R(12) = gm_u32(R(27) + FB_VTABLE);
                    R(3) = R(27);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A83B04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = gm_u8(R(28) + R(0));
                    R(0) = R(30) | R(0);
                    NV_R(30, R(0) & 0xFFu);
                }
                R(3) = R(29);
                R(4) = R(27);
                BL(0x80A83B24u, hle_fn_3_E0A40);
            }
            skip_80A83B24 = 0;
            NV_R(26, gm_u32(R(26) + 12));
        }
        NV_R(26, gm_u32(R(29) + 1672));
        NV_R(28, PM_RO_39E8);
        for (;;) {                                  /* (entered at its test) */
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(27, gm_u32(R(26) + 4));
            R(0) = gm_u8(R(27) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 2)) skip_80A83B9C = 1;
            }
            if (!skip_80A83B9C) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(30) | 0x80u;
                    NV_R(30, R(0) & 0xFFu);
                } else {
                    R(12) = gm_u32(R(27) + FB_VTABLE);
                    R(3) = R(27);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A83B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = gm_u8(R(28) + R(0));
                    R(0) = R(30) | R(0);
                    NV_R(30, R(0) & 0xFFu);
                }
                R(3) = R(29);
                R(4) = R(27);
                BL(0x80A83B9Cu, hle_fn_3_E0A40);
            }
            skip_80A83B9C = 0;
            NV_R(26, gm_u32(R(26) + 12));
        }
    }
    R(3) = R(30) & 0xFFu;
    CR0(ctx, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 2096);
        cr_cmp_u(ctx, 0, R(0), R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 2076);
            R(3) = 0;
            LFS(0, PM_RO_39A0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u8(R(29) + 2097, R(3));
            STFS(R(29) + AC_SPEED_Y, 0);
            STFS(R(29) + 276, 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = PM_RO_3910;
                R(3) = R(29);
                LFS(1, PM_RO_3918);
                R(4) = 0;
                BL(0x80A83BF0u, hle_fn_3_E05E0);
            }
            R(0) = gm_u32(R(29) + 2072);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(29) + 2056);
                LFS(0, R(29) + AC_POS_Y);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(29) + 2097, R(0));
                }
            } else {
                LFS(1, R(29) + 2056);
                LFS(0, R(29) + AC_POS_Y);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(29) + 2097, R(0));
                }
            }
        } else {
            R(0) = gm_u8(R(29) + 2097);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 2072);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(29) + 2068);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, PM_RO_39F4);
                        LFS(0, PM_RO_3A04);
                        STFS(R(29) + 248, 1);
                        STFS(R(29) + 276, 0);
                    }
                    LFS(1, R(29) + 2056);
                    LFS(0, R(29) + AC_POS_Y);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, PM_RO_39A0);
                        STFS(R(29) + AC_POS_Y, 1);
                        STFS(R(29) + AC_SPEED_Y, 0);
                        STFS(R(29) + 276, 0);
                    }
                } else {
                    R(0) = gm_u32(R(29) + 2068);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, PM_RO_3A08);
                        LFS(0, PM_RO_3A00);
                        STFS(R(29) + 248, 1);
                        STFS(R(29) + 276, 0);
                    }
                    LFS(1, R(29) + 2056);
                    LFS(0, R(29) + AC_POS_Y);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, PM_RO_39A0);
                        STFS(R(29) + AC_POS_Y, 1);
                        STFS(R(29) + AC_SPEED_Y, 0);
                        STFS(R(29) + 276, 0);
                    }
                }
            }
        }
    } else {
        R(0) = gm_u32(R(29) + 2072);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 1748);
            R(4) = 0x80B00000u;
            R(3) = R(29) + 1748;
            R(6) = R(29) + 2044;
            R(12) = gm_u32(R(12) + 160);
            R(4) = PM_DATA_2814;
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A83D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    gm_set_u8(R(29) + 2096, R(30));
    R(11) = sp + 32;
}

/* 0x80A83D30: initializeState_Move (daEnPataMet_c::StateID_Move) - (gm_en_enemies.c, patamet_set_vspeed_83d30: daEnPataMet_c: the floats +248 and +276 = the constant 0x80AD39A0) */
static void pm_initializeState_Move(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, PM_RO_39A0);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 276, 0);
}

/* 0x80A83D50: finalizeState_Move (daEnPataMet_c::StateID_Move) */
static void pm_finalizeState_Move(GM_CTX) {
}

/* 0x80A83D60: executeState_Move (daEnPataMet_c::StateID_Move) - (gm_en_enemies.c, patamet_move_83d60: daEnPataMet_c: speed.y +236 += the step +276, clamped at the limit +248 on the side the step goes, moves by the speeds (UpdateObjectPosBasedOnSpeedValues_real), the rider check fn_3_E0C40, then the model +1352 vfunc +28) */
static void pm_executeState_Move(GM_CTX) {
    I2_FN(0x80A83D60u);
    R(4) = 0x80AD0000u;
    LFS(0, PM_RO_39A0);
    NV_R(31, R(3));
    LFS(1, R(3) + 276);
    LFS(2, R(3) + AC_SPEED_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(1, F(2) + F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 248);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(1) = FU(0);
        }
    } else {
        LFS(0, R(3) + 248);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(1) = FU(0);
        }
    }
    STFS(R(3) + AC_SPEED_Y, 1);
    R(3) = R(31);
    BL(0x80A83DC4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80A83DCCu, hle_fn_3_E0C40);
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A83DE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A83E00: hitCallback_Ice (vtable + 0x134) */
static void pm_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A83E00u);
    BL(0x80A83E10u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80A83E30: hitCallback_Fire (vtable + 0x130) */
static void pm_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A83E30u);
    BL(0x80A83E40u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A83E60: hitCallback_Shell (vtable + 0x12C) */
static void pm_hitCallback_Shell(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83E70: kill (vtable + 0x64) (dEn_c's slot: kill) */
static void pm_kill(GM_CTX) {
}

/* 0x80A83E80: hitCallback_PenguinSlide (vtable + 0x124) */
static void pm_hitCallback_PenguinSlide(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83E90: hitCallback_Screw (vtable + 0x120) */
static void pm_hitCallback_Screw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83EA0: hitCallback_HipAttk (vtable + 0x118) */
static void pm_hitCallback_HipAttk(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83EB0: hitCallback_WireNet (vtable + 0x114) */
static void pm_hitCallback_WireNet(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83EC0: hitCallback_Rolling (vtable + 0x110) */
static void pm_hitCallback_Rolling(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83ED0: hitCallback_Spin (vtable + 0x10C) */
static void pm_hitCallback_Spin(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83EE0: hitCallback_Large (vtable + 0x108) */
static void pm_hitCallback_Large(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83EF0: hitCallback_Slip (vtable + 0x104) */
static void pm_hitCallback_Slip(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83F00: hitCallback_Star (vtable + 0x100) */
static void pm_hitCallback_Star(GM_CTX) {
    R(3) = 1;
}

/* 0x80A83F10: dtor (vtable + 0x48) */
static void pm_dtor(GM_CTX) {
    I2_FN(0x80A83F10u);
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
            BL(0x80A83F54u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A83F68u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x678u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A83F78u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x61Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A83F88u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x5C0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A83F98u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A83FA8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1352;
        R(4) = -1;
        BL(0x80A83FB4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1320;
        R(4) = -1;
        BL(0x80A83FC0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A83FCCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A83FDCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A84000: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, patamet_static_init_84000: static initialiser of daEnPataMet_c: its state object Move 0x80B19DC8 (vtable 0x80B02B00, the function table 0x80B02AC0, the name 0x80B02AE4) registered for destruction with 0x80A84110) */
static void pm_staticInit(GM_CTX) {
    I2_FN(0x80A84000u);
    gptr sp = gm_frame_sp;
    R(7) = PM_PROFILE;
    R(3) = PM_PTMF;
    R(6) = PM_PTMF + 12;
    R(5) = PM_PTMF + 24;
    R(4) = PM_STR_MOVE;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(PM_PTMF));
    R(10) = gm_u32(PM_PTMF + 12);
    R(12) = gm_u32(PM_PTMF + 4);
    R(11) = gm_u32(PM_PTMF + 8);
    R(3) = PM_BSS_9DC8;
    R(9) = gm_u32(PM_PTMF + 16);
    R(8) = gm_u32(PM_PTMF + 20);
    R(7) = gm_u32(PM_PTMF + 24);
    R(6) = gm_u32(PM_PTMF + 28);
    R(0) = gm_u32(PM_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A84084u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = PM_BSS_9DC8;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, PM_DATA_2B00);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80A80000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A84110;
    R(9) = gm_u32(sp + 24);
    R(5) = PM_BSS_9DB8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(PM_BSS_9DC8, R(30));
    gm_set_u32(PM_BSS_9DD4, R(31));
    gm_set_u32(PM_BSS_9DD8, R(12));
    gm_set_u32(PM_BSS_9DDC, R(11));
    gm_set_u32(PM_BSS_9DE0, R(10));
    gm_set_u32(PM_BSS_9DE4, R(9));
    gm_set_u32(PM_BSS_9DE8, R(8));
    gm_set_u32(PM_BSS_9DEC, R(7));
    gm_set_u32(PM_BSS_9DF0, R(6));
    gm_set_u32(PM_BSS_9DF4, R(0));
    BL(0x80A840F0u, __register_global_object_809A2E40);
}

/* ================================================================== daEnPata_c (pp, linked 0x80A84290-0x80A8621F) */

/* 0x80A84290: the profile's build (EN_PATAPATA): new daEnPata_c, its constructor inlined - (gm_en_enemies.c, pata_build_84290: build function of daEnPata_c: allocates 2736 bytes, the daEnNoko_c base built (fn_80037EF0 and its members: heap allocator +2012, model +2044, anim +2108, allocator +2180, effect +2264, the shell-tail record +2576), then the vtable 0x80B02BB4 and the wing model +2588 and anim +2652, +2720..+2728 cleared; returns the object or 0) */
static void pp_build(GM_CTX) {
    I2_FN(0x80A84290u);
    R(3) = 2736;
    BL(0x80A842B4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A842C4u, fn_80037EF0);
        R(4) = 0x80B00000u;
        R(3) = R(29) + 2012;
        R(4) = PP_DATA_DDEC;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A842D8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 2040, R(30));
        R(3) = R(29) + 2044;
        BL(0x80A842E8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 2108);
        R(3) = R(28);
        BL(0x80A842F4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(31, 0x80AD0000u);
        R(4) = 0x80330000u;
        NV_R(31, PP_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(4) = D_803295D8;
        R(3) = R(29) + 2180;
        gm_set_u32(R(29) + 2164, R(30));
        gm_set_u32(R(29) + 2168, R(4));
        gm_set_u32(R(29) + 2172, R(30));
        gm_set_u32(R(29) + 2176, R(30));
        BL(0x80A84320u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(28, R(29) + 2264);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 2168, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 2208, R(30));
        BL(0x80A8433Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        R(4) = D_8032989C;
        R(3) = R(28);
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(4));
        R(12) = gm_u32(R(28) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84374u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80B00000u;
        R(4) = 0x80B00000u;
        R(3) = PP_DATA_E120;
        gm_set_u32(R(29) + 2576, R(3));
        R(4) = PP_VTABLE;
        gm_set_u32(R(29) + 2580, R(29));
        R(3) = R(29) + 2588;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        gm_set_u32(R(29) + 2584, R(30));
        BL(0x80A8439Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 2652);
        R(3) = R(28);
        BL(0x80A843A8u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(28) + 0, R(31));
        gm_set_u32(R(29) + 2720, R(30));
        gm_set_u32(R(29) + 2724, R(30));
        gm_set_u16(R(29) + 2728, R(30));
    }
    R(3) = R(29);
}

/* 0x80A843E0: vf320 (vtable + 0x320) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_init_by_settings_843e0: daEnPata_c slot +800: +364 and +1304 = 1, +2244 = a constant times (settings byte 24-31 minus 1) when set; by the settings bits 4-5: 0 = direction from bits 12-13 or toward the furthest player, rot.y from the table 0x80AD34FC, +1568..+1580 = 1, -8192, 8192, 0, state PataJ 0x80B19EB0; 1 = direction kept also at +2708, state LRfly 0x80B19E70; 2 = +2708 from bits 12-13, pos.y raised, direction toward the player, state UDfly 0x80B19E30) */
static void pp_vf320(GM_CTX) {
    I2_FN(0x80A843E0u);
    gptr sp = gm_frame_sp;
    int skip_80A84484 = 0;
    int skip_80A84494 = 0;
    int skip_80A844FC = 0;
    int skip_80A8450C = 0;
    int skip_80A84558 = 0;
    int skip_80A84560 = 0;
    R(5) = PP_RO_3A30;
    LFS(0, PP_RO_3A60);
    NV_R(31, PP_BSS_9E20);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    STFS(R(3) + 364, 0);
    R(4) = rotl32(R(0), 8) & 0xFFu;
    CR0(ctx, R(4));
    R(0) = 1;
    gm_set_u32(R(3) + 1304, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) - 1;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        { uint32_t ea_ = PP_RO_3A70; FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, PP_RO_3A64);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        STFS(R(3) + 2244, 0);
    }
    R(0) = gm_u32(R(3) + 4);
    R(6) = rotl32(R(0), 28) & 0x3u;
    CR0(ctx, R(6));
    R(4) = rotl32(R(0), 20) & 0x3u;
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) skip_80A84484 = 1;
        if (!skip_80A84484) {
            R(0) = R(4) - 1;
            gm_set_u8(R(3) + 840, R(0));
            skip_80A84494 = 1;
        }
    }
    if (!skip_80A84484 && !skip_80A84494) {
        cr_cmp_u(ctx, 0, R(6), 0x1u);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) skip_80A844FC = 1;
            if (!skip_80A844FC) {
                R(0) = R(4) - 1;
                gm_set_u8(R(3) + 840, R(0));
                skip_80A8450C = 1;
            }
        }
        if (!skip_80A844FC && !skip_80A8450C) {
            cr_cmp_u(ctx, 0, R(6), 0x2u);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (CR_BIT(ctx, 2)) skip_80A84558 = 1;
                if (!skip_80A84558) {
                    R(0) = R(4) - 1;
                    gm_set_u8(R(3) + 2708, R(0));
                    skip_80A84560 = 1;
                }
            }
            if (!skip_80A84558 && !skip_80A84560) {
                return;
            }
        }
    }
    if (!skip_80A84494 && !skip_80A844FC && !skip_80A8450C && !skip_80A84558 && !skip_80A84560) {
        R(3) = R(30);
        R(4) = R(30) + 172;
        BL(0x80A84490u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, R(3));
    }
    if (!skip_80A844FC && !skip_80A8450C && !skip_80A84558 && !skip_80A84560) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = 0x80AD0000u;
        R(7) = 1;
        R(6) = -8192;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = PP_RO_34FC;
        R(3) = (uint32_t)gm_s16(R(3) + R(0));
        R(5) = 8192;
        R(0) = 0;
        gm_set_u16(R(30) + AC_ANGLE_Y, R(3));
        R(3) = R(30);
        R(4) = PP_BSS_9EB0;
        gm_set_u32(R(30) + 1568, R(7));
        gm_set_u32(R(30) + 1572, R(6));
        gm_set_u32(R(30) + 1576, R(5));
        gm_set_u32(R(30) + 1580, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A844E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (!skip_80A8450C && !skip_80A84558 && !skip_80A84560) {
        R(3) = R(30);
        R(4) = R(30) + 172;
        BL(0x80A84508u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, R(3));
    }
    if (!skip_80A84558 && !skip_80A84560) {
        R(0) = gm_u8(R(30) + 840);
        R(4) = 0x80AD0000u;
        gm_set_u8(R(30) + 2708, R(0));
        R(4) = PP_RO_34FC;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(30);
        R(0) = (uint32_t)gm_s16(R(4) + R(0));
        R(4) = PP_BSS_9E70;
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84540u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (!skip_80A84560) {
        R(0) = 0;
        gm_set_u8(R(3) + 2708, R(0));
    }
    LFS(1, R(3) + AC_POS_Y);
    R(4) = R(30) + 172;
    LFS(0, R(5) + 56);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
    R(3) = R(30);
    BL(0x80A8457Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = PP_RO_34FC;
    gm_set_u8(R(30) + 840, R(3));
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(3) = R(30);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    R(4) = PP_BSS_9E30;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A845ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A845D0: vf324 (vtable + 0x324) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_wing_model_setup_845d0: daEnPata_c slot +804, after the model setup: the wing file "g3d/wing.brres" as +2584, its model (0x80B02B54) set up at +2588 on the heap +2012 (fn_80064BD0), the anim chr "wing_pata" set up at +2652) */
static void pp_vf324(GM_CTX) {
    I2_FN(0x80A845D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, PP_PROFILE);
    NV_R(29, R(3));
    R(5) = PP_DATA_2B44;
    R(6) = gm_u32(D_8042A038);
    R(4) = PP_DATA_2B54;
    R(3) = R(6) + 4;
    BL(0x80A8460Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 2584, R(3));
    R(3) = R(29) + 2584;
    R(4) = PP_DATA_2B54;
    BL(0x80A8461Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 2588;
    R(4) = sp + 16;
    R(5) = R(29) + 2012;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A84640u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 2588;
    BL(0x80A84648u, hle_sub_80064BD0);
    R(3) = R(29) + 2584;
    R(4) = PP_DATA_2B5C;
    BL(0x80A84654u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 2652;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 2012;
    R(7) = 0;
    BL(0x80A84674u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80A84690: draw (vtable + 0x2C) - (gm_en_enemies.c, pata_draw_84690: daEnPata_c draw: the daEnNoko_c draw fn_3_CFF80, then the wing model +2588 vfunc +20 when +1916 is 2 or more; returns 1) */
static void pp_draw(GM_CTX) {
    I2_FN(0x80A84690u);
    NV_R(31, R(3));
    BL(0x80A846A8u, hle_fn_3_CFF80);
    R(0) = gm_u32(R(31) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + 2588);
        R(3) = R(31) + 2588;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A846C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A846E0: vf32C (vtable + 0x32C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_play_anims_846e0: daEnPata_c slot +812: the vfunc +16 of the wing anim +2652, then of the wing model +2588) */
static void pp_vf32C(GM_CTX) {
    I2_FN(0x80A846E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2652);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 2652;
    { ctx->lr = 0x80A84708u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 2588);
    R(3) = R(31) + 2588;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8471Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A84730: vf310 (vtable + 0x310) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_calc_model_84730: daEnPata_c slot +784: the daEnNoko_c model matrix fn_3_D0350; when +1916 is 2 or more the wing model +2588 gets the matrix of the shell node (fn_3_E1BD0), a unit scale and calcWorld) */
static void pp_vf310(GM_CTX) {
    I2_FN(0x80A84730u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A84748u, hle_fn_3_D0350);
    R(0) = gm_u32(R(31) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 0)) {
        R(4) = 0x80AD0000u;
        R(3) = R(31);
        LFS(0, PP_RO_3A78);
        R(4) = sp + 24;
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x80A84774u, hle_fn_3_E1BD0);
        R(3) = R(31) + 2588;
        R(4) = sp + 24;
        BL(0x80A84780u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 2588;
        R(4) = sp + 8;
        BL(0x80A8478Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 2588;
        R(4) = 0;
        BL(0x80A84798u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x80A847B0: Normal_VsEnHitCheck (vtable + 0xF4) */
static void pp_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A847B0u);
    int skip_80A84968 = 0;
    NV_R(31, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(12) = gm_u32(R(3) + 916);
    NV_R(30, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A847F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80352DB4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A84808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 52);
        R(0) = R(0) & 0x200u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(30) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0xDDu);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(4) = R(28);
                R(5) = R(29);
                R(12) = gm_u32(R(12) + 300);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A8484Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(29) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(29) + 161, R(0));
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A84878u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353A64;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A84890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 56);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = R(28);
            R(5) = R(29);
            R(12) = gm_u32(R(12) + 300);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A848C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(28) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(28) + 161, R(0));
                return;
            }
        }
    }
    R(0) = gm_u16(R(30) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x1F5u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1916);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 0)) {
            return;
        }
        R(0) = gm_u32(R(31) + 1916);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, PP_RO_3A7C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(31);
        BL(0x80A84920u, hle_fn_3_D0F20);
        R(3) = 0x80AD0000u;
        LFS(0, PP_RO_3A80);
        STFS(R(31) + AC_SPEED_Y, 0);
        return;
    }
    R(0) = gm_u8(R(31) + 840);
    LFS(1, R(31) + 420);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, PP_RO_3A7C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) skip_80A84968 = 1;
    }
    if (!skip_80A84968) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(0, PP_RO_3A7C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8497Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A849A0: (gm_en_enemies.c, pata_shell_node_mtx_849a0: daEnPata_c: the matrix of the node "skl_root_shell" of the model +2044 (node 0 when not found) into r4) */
static void pp_shellNodeMtx(GM_CTX) {
    I2_FN(0x80A849A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 2044;
    BL(0x80A849C4u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B00000u;
    R(3) = sp + 8;
    R(4) = PP_DATA_2B68;
    BL(0x80A849D8u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(30) + 2044;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(31);
    BL(0x80A849F8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x80A84A10: vf30C (vtable + 0x30C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_wall_turn_84a10: daEnPata_c slot +780: in PataJTurn 0x80B19EF0 changes to PataJ 0x80B19EB0, otherwise the daEnNoko_c wall turn fn_3_D06E0) */
static void pp_vf30C(GM_CTX) {
    I2_FN(0x80A84A10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A84A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PP_BSS_9EF0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A84A50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PP_BSS_9EB0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x80A84A88u, hle_fn_3_D06E0);
    }
}

/* 0x80A84AA0: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void pp_vf2D0(GM_CTX) {
    I2_FN(0x80A84AA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A84AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PP_BSS_9EB0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A84AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PP_BSS_9EF0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84B0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = PP_BSS_9310;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PP_BSS_9350;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A84B68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A84B80: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_vcall_2d4_84b80: daEnPata_c slot +724: when +1916 is 2 or more, rot.y +258 from the table 0x80AD34FC by the direction +840 and the state Walk 0x80B19310 (of daEnNoko_c); returns 1, else 0) */
static void pp_vf2D4(GM_CTX) {
    I2_FN(0x80A84B80u);
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 840);
        R(5) = 0x80AD0000u;
        R(4) = 0x80B20000u;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = PP_RO_34FC;
        R(0) = (uint32_t)gm_s16(R(5) + R(0));
        R(4) = PP_BSS_9310;
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A84BF0: vf304 (vtable + 0x304) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_turn_params_84bf0: daEnPata_c slot +772: in UDfly 0x80B19E30 or LRfly 0x80B19E70, *r4 = the byte +2708 and *r5 = the s16 0x80AD3A48[+2708]; otherwise the daEnNoko_c version fn_3_D0810) */
static void pp_vf304(GM_CTX) {
    I2_FN(0x80A84BF0u);
    int skip_80A84CAC = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A84C28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PP_BSS_9E30;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A84C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = PP_BSS_9E70;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A84CAC = 1;
    }
    if (!skip_80A84CAC) {
        R(0) = gm_u8(R(29) + 2708);
        R(3) = 0x80AD0000u;
        gm_set_u32(R(30) + 0, R(0));
        R(3) = PP_RO_3A48;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(31) + 0, R(0));
        return;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A84CBCu, hle_fn_3_D0810);
}

/* 0x80A84CE0: hitCallback_Ice (vtable + 0x134) */
static void pp_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A84CE0u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1168);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(0) = gm_u32(R(3) + 1916);
        R(4) = 0x80AD0000u;
        gm_set_u32(R(3) + 2716, R(0));
        LFS(0, PP_RO_3A7C);
        NV_R(31, gm_u32(R(5) + 4));
        LFS(1, R(31) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(3) + 1152, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 1152, R(0));
        }
        NV_R(30, 0);
        for (;;) {
            R(3) = R(30);
            BL(0x80A84D58u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 10872);
                BL(0x80A84D6Cu, hle_search__7fBase_cFUi);
                cr_cmp_u(ctx, 0, R(3), R(28));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = R(28);
                    BL(0x80A84D80u, hle_fn_8012E510);
                    break;
                }
            }
            NV_R(30, R(30) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(0) = gm_u32(R(28) + 1916);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(4) = 0x80360000u;
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80358004;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A84DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = -1;
            gm_set_u8(R(28) + 909, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u8(R(28) + 840);
                R(3) = 0x80AD0000u;
                R(4) = 1;
                gm_set_u32(R(28) + 1916, R(4));
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = PP_RO_34FC;
                R(0) = (uint32_t)gm_s16(R(3) + R(0));
                gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A84E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(4) = 0x80360000u;
            R(3) = R(28) + 916;
            R(0) = (uint32_t)(int8_t)R(0);
            gm_set_u32(R(28) + 1204, R(0));
            R(4) = D_80358004;
            R(12) = gm_u32(R(28) + 916);
            R(12) = gm_u32(R(12) + 48);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A84E28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
    }
}

/* 0x80A84E50: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void pp_vf230(GM_CTX) {
    R(0) = gm_u32(R(3) + 2716);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 0)) return;
    R(5) = 0x80AD0000u;
    R(4) = 0x80B00000u;
    LFS(1, PP_RO_3A7C);
    R(4) = PP_DATA_2B78;
    R(5) = 0;
    hle_fn_3_D0D50(ctx, base); return;
}

/* 0x80A84E74: (by use) no calls */
static void pp_f4E74(GM_CTX) {
}

/* 0x80A84E80: vf238 (vtable + 0x238) (dEn_c's slot: _vf238) */
static void pp_vf238(GM_CTX) {
    I2_FN(0x80A84E80u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(0) = -1;
        LFS(0, PP_RO_3A7C);
        R(4) = 0x80350000u;
        gm_set_u8(R(3) + 909, R(0));
        R(4) = D_803539E4;
        STFS(R(3) + AC_SPEED_X, 0);
        STFS(R(3) + AC_SPEED_Y, 0);
        STFS(R(3) + AC_SPEED_Z, 0);
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A84EE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 2716);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PP_BSS_9310;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A84F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A84F30: (by use) calls SinFIdx__Q24nw4r4mathFf */
static void pp_f4F30(GM_CTX) {
    I2_FN(0x80A84F30u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(0) = (uint32_t)gm_s16(R(3) + 2728);
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, PP_RO_3A84);
    FS(1, F(0) * F(1));
    BL(0x80A84F64u, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x80AD0000u;
    R(3) = (uint32_t)gm_s16(R(31) + 2728);
    LFS(2, PP_RO_3A88);
    R(0) = R(3) + 3072;
    LFS(0, R(31) + 2224);
    FS(1, F(2) * F(1));
    gm_set_u16(R(31) + 2728, R(0));
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80A84FA0: (by use) no calls */
static void pp_f4FA0(GM_CTX) {
    R(0) = gm_u8(R(3) + 2708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        LFS(2, R(3) + AC_SPEED_X);
        LFS(1, PP_RO_3A8C);
        LFS(0, PP_RO_3A40);
        FS(1, F(2) + F(1));
        STFS(R(3) + AC_SPEED_X, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) return;
        STFS(R(3) + AC_SPEED_X, 0);
        return;
    }
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SPEED_X);
    R(4) = PP_RO_3A40;
    LFS(1, PP_RO_3A8C);
    LFS(0, PP_RO_3A44);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SPEED_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) return;
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A85010: (by use) no calls */
static void pp_f5010(GM_CTX) {
    R(0) = gm_u8(R(3) + 2708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        LFS(2, R(3) + AC_SPEED_X);
        LFS(1, PP_RO_3A8C);
        LFS(0, PP_RO_3A7C);
        FS(1, F(2) - F(1));
        STFS(R(3) + AC_SPEED_X, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) return;
        STFS(R(3) + AC_SPEED_X, 0);
        return;
    }
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SPEED_X);
    LFS(1, PP_RO_3A8C);
    LFS(0, PP_RO_3A7C);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) return;
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A85080: (by use) no calls */
static void pp_f5080(GM_CTX) {
    R(0) = gm_u8(R(3) + 2708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        LFS(2, R(3) + AC_SPEED_Y);
        LFS(1, PP_RO_3A8C);
        LFS(0, PP_RO_3A40);
        FS(1, F(2) + F(1));
        STFS(R(3) + AC_SPEED_Y, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) return;
        STFS(R(3) + AC_SPEED_Y, 0);
        return;
    }
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SPEED_Y);
    R(4) = PP_RO_3A40;
    LFS(1, PP_RO_3A8C);
    LFS(0, PP_RO_3A44);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) return;
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A850F0: (by use) no calls */
static void pp_f50F0(GM_CTX) {
    R(0) = gm_u8(R(3) + 2708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        LFS(2, R(3) + AC_SPEED_Y);
        LFS(1, PP_RO_3A8C);
        LFS(0, PP_RO_3A7C);
        FS(1, F(2) - F(1));
        STFS(R(3) + AC_SPEED_Y, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) return;
        STFS(R(3) + AC_SPEED_Y, 0);
        return;
    }
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, PP_RO_3A8C);
    LFS(0, PP_RO_3A7C);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) return;
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A85160: vf314 (vtable + 0x314) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_can_dance_85160: daEnPata_c slot +788: 1 when +1916 is 2 or more, else a tail call to the daEnNoko_c version fn_3_D01D0) */
static void pp_vf314(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    hle_fn_3_D01D0(ctx, base); return;
}

/* 0x80A85178: (by use) no calls */
static void pp_f5178(GM_CTX) {
}

/* 0x80A85180: vf318 (vtable + 0x318) (past dEn_c's slots: the class's own) */
static void pp_vf318(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 0)) {
        R(5) = 0x80B00000u;
        R(7) = 1;
        R(6) = 0x80AD0000u;
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(5) = PP_DATA_2BA0;
        gm_set_u32(R(3) + 2260, R(4));
        R(4) = gm_u32(R(5) + R(0));
        R(5) = 1;
        gm_set_u32(R(3) + 2720, R(7));
        LFS(1, PP_RO_3A78);
        gm_set_u32(R(3) + 2724, R(7));
        hle_fn_3_D0D50(ctx, base); return;
    }
    R(0) = 0;
    gm_set_u32(R(3) + 2720, R(0));
    hle_fn_3_D0330(ctx, base); return;
}

/* 0x80A851D0: vf31C (vtable + 0x31C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_turn_dance_angle_851d0: daEnPata_c slot +796: when +2720 is set and +1916 is 2 or more, SmoothRotation of the s16 +2216 toward 0x80AD3A90[direction +840] with step 4096, clearing +2720 once reached; otherwise the daEnNoko_c version fn_3_D09A0) */
static void pp_vf31C(GM_CTX) {
    I2_FN(0x80A851D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2720);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1916);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(3) + 840);
            R(4) = PP_RO_3A90;
            R(5) = 4096;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(3) = R(3) + 2216;
            R(4) = (uint32_t)gm_s16(R(4) + R(0));
            BL(0x80A8521Cu, hle_SmoothRotation__FPsss);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
            R(0) = 0;
            gm_set_u32(R(31) + 2720, R(0));
            return;
        }
    }
    R(3) = R(31);
    BL(0x80A85238u, hle_fn_3_D09A0);
}

/* 0x80A85250: (gm_en_enemies.c, pata_wing_set_anim_85250: daEnPata_c: the anmChr named r4 from the wing file +2584 bound to the wing model +2588 through +2652 with the mode r5, and bindAnim at the rate f1) */
static void pp_wingSetAnim(GM_CTX) {
    I2_FN(0x80A85250u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 2584;
    BL(0x80A8527Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 2652;
    R(4) = R(30) + 2588;
    R(5) = sp + 8;
    BL(0x80A85294u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 2588;
    R(4) = R(30) + 2652;
    BL(0x80A852A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A852C0: initializeState_UDfly (daEnPata_c::StateID_UDfly) */
static void pp_initializeState_UDfly(GM_CTX) {
    I2_FN(0x80A852C0u);
    R(4) = 0x80B00000u;
    R(5) = 0;
    R(4) = PP_DATA_2BAC;
    NV_R(31, PP_RO_3A30);
    NV_R(30, R(3));
    LFS(1, PP_RO_3A78);
    BL(0x80A852F4u, hle_fn_3_D0D50);
    R(4) = 0x80B00000u;
    LFS(1, PP_RO_3A78);
    R(3) = R(30);
    R(5) = 0;
    R(4) = PP_DATA_2B5C;
    BL(0x80A8530Cu, hle_fn_3_E2480);
    R(0) = gm_u32(R(30) + 4);
    R(3) = 4;
    gm_set_u32(R(30) + 1916, R(3));
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(30) + 2708);
        R(5) = 128;
        LFS(1, PP_RO_3A7C);
        R(0) = 1;
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = PP_RO_3A40;
        LFS(0, R(3) + R(4));
        gm_set_u16(R(30) + 2710, R(5));
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + 280, 0);
        gm_set_u32(R(30) + 864, R(0));
    } else {
        R(4) = gm_u8(R(30) + 2708);
        R(5) = 32;
        R(0) = 1;
        R(3) = PP_RO_3A40;
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        gm_set_u16(R(30) + 2710, R(5));
        LFS(0, R(3) + R(4));
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + 280, 0);
        gm_set_u32(R(30) + 864, R(0));
    }
}

/* 0x80A85390: finalizeState_UDfly (daEnPata_c::StateID_UDfly) */
static void pp_finalizeState_UDfly(GM_CTX) {
}

/* 0x80A853A0: executeState_UDfly (daEnPata_c::StateID_UDfly) */
static void pp_executeState_UDfly(GM_CTX) {
    I2_FN(0x80A853A0u);
    int skip_80A8546C = 0;
    int skip_80A854A4 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A853C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 2588);
    R(3) = R(31) + 2588;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A853DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2724);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2108;
        BL(0x80A853F0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            R(4) = 0x80B00000u;
            LFS(1, PP_RO_3A78);
            R(3) = R(31);
            R(4) = PP_DATA_2BAC;
            R(5) = 0;
            BL(0x80A85414u, hle_fn_3_D0D50);
            R(0) = 0;
            gm_set_u32(R(31) + 2724, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A8546C = 1;
        if (!skip_80A8546C) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80A854A4 = 1;
            if (!skip_80A854A4) {
                return;
            }
        }
    }
    if (!skip_80A8546C && !skip_80A854A4) {
        R(3) = R(31);
        BL(0x80A85444u, hle_fn_3_E22B0);
        R(3) = R(31);
        BL(0x80A8544Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = (uint32_t)gm_s16(R(31) + 2710);
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 2710, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    if (!skip_80A854A4) {
        R(3) = R(31);
        BL(0x80A85474u, hle_fn_3_E2320);
        R(3) = R(31);
        BL(0x80A8547Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = 0x80AD0000u;
        LFS(0, R(31) + AC_SPEED_Y);
        LFS(1, PP_RO_3A7C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 30;
        R(0) = 3;
        gm_set_u16(R(31) + 1280, R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(0) = gm_u16(R(31) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(31) + 2708);
        R(3) = 128;
        R(0) = 1;
        gm_set_u16(R(31) + 2710, R(3));
        R(3) = R(4) ^ 0x1u;
        gm_set_u8(R(31) + 2708, R(3));
        gm_set_u32(R(31) + 864, R(0));
    }
}

/* 0x80A854E0: initializeState_LRfly (daEnPata_c::StateID_LRfly) */
static void pp_initializeState_LRfly(GM_CTX) {
    I2_FN(0x80A854E0u);
    R(4) = 0x80B00000u;
    R(5) = 0;
    R(4) = PP_DATA_2BAC;
    NV_R(31, PP_RO_3A30);
    NV_R(30, R(3));
    LFS(1, PP_RO_3A78);
    BL(0x80A85514u, hle_fn_3_D0D50);
    R(4) = 0x80B00000u;
    LFS(1, PP_RO_3A78);
    R(3) = R(30);
    R(5) = 0;
    R(4) = PP_DATA_2B5C;
    BL(0x80A8552Cu, hle_fn_3_E2480);
    R(0) = gm_u32(R(30) + 4);
    R(3) = 3;
    gm_set_u32(R(30) + 1916, R(3));
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(30) + 2708);
        R(5) = 128;
        LFS(1, PP_RO_3A7C);
        R(0) = 1;
        R(6) = R(3) ^ 0x1u;
        R(3) = PP_RO_3A40;
        R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        gm_set_u8(R(30) + 2708, R(6));
        LFS(0, R(3) + R(4));
        gm_set_u8(R(30) + 840, R(6));
        gm_set_u16(R(30) + 2710, R(5));
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + 244, 0);
        gm_set_u32(R(30) + 864, R(0));
    } else {
        R(4) = gm_u8(R(30) + 2708);
        R(5) = 32;
        R(0) = 1;
        R(3) = PP_RO_3A40;
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        gm_set_u16(R(30) + 2710, R(5));
        LFS(0, R(3) + R(4));
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + 244, 0);
        gm_set_u32(R(30) + 864, R(0));
    }
    R(0) = gm_u8(R(30) + 2708);
    R(3) = 0x80AD0000u;
    LFS(0, PP_RO_3A7C);
    R(3) = PP_RO_34FC;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    STFS(R(30) + AC_SPEED_Y, 0);
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80A855E0: finalizeState_LRfly (daEnPata_c::StateID_LRfly) */
static void pp_finalizeState_LRfly(GM_CTX) {
}

/* 0x80A855F0: executeState_LRfly (daEnPata_c::StateID_LRfly) */
static void pp_executeState_LRfly(GM_CTX) {
    I2_FN(0x80A855F0u);
    int skip_80A856C4 = 0;
    int skip_80A85704 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A85618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 2588);
    R(3) = R(31) + 2588;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8562Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A85634u, hle_fn_3_E2160);
    R(0) = gm_u32(R(31) + 2724);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2108;
        BL(0x80A85648u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            R(4) = 0x80B00000u;
            LFS(1, PP_RO_3A78);
            R(3) = R(31);
            R(4) = PP_DATA_2BAC;
            R(5) = 0;
            BL(0x80A8566Cu, hle_fn_3_D0D50);
            R(0) = 0;
            gm_set_u32(R(31) + 2724, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A856C4 = 1;
        if (!skip_80A856C4) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80A85704 = 1;
            if (!skip_80A85704) {
                return;
            }
        }
    }
    if (!skip_80A856C4 && !skip_80A85704) {
        R(3) = R(31);
        BL(0x80A8569Cu, hle_fn_3_E21D0);
        R(3) = R(31);
        BL(0x80A856A4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = (uint32_t)gm_s16(R(31) + 2710);
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 2710, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    if (!skip_80A85704) {
        R(3) = R(31);
        BL(0x80A856CCu, hle_fn_3_E2240);
        R(3) = R(31);
        BL(0x80A856D4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = 0x80AD0000u;
        LFS(0, R(31) + AC_SPEED_X);
        LFS(1, PP_RO_3A7C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u8(R(31) + 2708);
        R(0) = 3;
        gm_set_u32(R(31) + 864, R(0));
        R(0) = R(3) ^ 0x1u;
        gm_set_u8(R(31) + 2708, R(0));
        gm_set_u8(R(31) + 840, R(0));
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A85718u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 128;
        R(0) = 1;
        gm_set_u16(R(31) + 2710, R(3));
        gm_set_u32(R(31) + 864, R(0));
    }
}

/* 0x80A85750: initializeState_PataJ (daEnPata_c::StateID_PataJ) - (gm_en_enemies.c, pata_state_pataj_init_85750: daEnPata_c StateID_PataJ initialise: unless coming from PataJTurn 0x80B19EF0 (old state, manager vfunc +44), the body animation "flyA" (fn_3_D0D50) and the wing animation "wing_pata" (fn_3_E2480); +1916 = 2, the step +276, speed.x +232 from 0x80AD3A98[direction], the limit +248 and +360 from constants) */
static void pp_initializeState_PataJ(GM_CTX) {
    I2_FN(0x80A85750u);
    NV_R(31, PP_RO_3A30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A85784u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PP_BSS_9EF0;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8579Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80B00000u;
        LFS(1, PP_RO_3A78);
        R(3) = R(30);
        R(5) = 0;
        R(4) = PP_DATA_2BAC;
        BL(0x80A857BCu, hle_fn_3_D0D50);
        R(4) = 0x80B00000u;
        LFS(1, PP_RO_3A78);
        R(3) = R(30);
        R(5) = 0;
        R(4) = PP_DATA_2B5C;
        BL(0x80A857D4u, hle_fn_3_E2480);
    }
    R(0) = gm_u8(R(30) + 840);
    R(4) = 2;
    LFS(3, PP_RO_3AA0);
    R(3) = PP_RO_3A98;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, PP_RO_3AA4);
    LFS(2, R(3) + R(0));
    LFS(0, PP_RO_3A68);
    gm_set_u32(R(30) + 1916, R(4));
    STFS(R(30) + 276, 3);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + 248, 1);
    STFS(R(30) + 360, 0);
}

/* 0x80A85820: finalizeState_PataJ (daEnPata_c::StateID_PataJ) - (gm_en_enemies.c, pata_state_pataj_final_85820: daEnPata_c StateID_PataJ finalise: empty) */
static void pp_finalizeState_PataJ(GM_CTX) {
}

/* 0x80A85830: executeState_PataJ (daEnPata_c::StateID_PataJ) - (gm_en_enemies.c, pata_state_pataj_exec_85830: daEnPata_c StateID_PataJ execute: plays the body and wing models (vfunc +28), HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead, the background checks (fn_80096F60, checkHead, fn_80097050); on the ground the land effect fn_3_D0F20 and a jump speed.y; "flyA" again when +2724 is set and the anim +2108 has ended; a head hit (bits 0x3C000000 of +628) sets another speed.y; a wall on the facing side (21 << direction) puts x back to +184 while the s16 +2714 is positive, else changes to PataJTurn 0x80B19EF0) */
static void pp_executeState_PataJ(GM_CTX) {
    I2_FN(0x80A85830u);
    NV_R(31, PP_RO_3A30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A85864u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 2588);
    R(3) = R(30) + 2588;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A85878u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A85880u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A85888u, hle_doSpriteMovement);
    LFS(1, PP_RO_3A78);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80A85898u, hle_DoStuffAndMarkDead);
    R(3) = R(30);
    BL(0x80A858A0u, hle_fn_80096F60);
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x80A858ACu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(30);
    BL(0x80A858B4u, hle_fn_80097050);
    R(3) = R(30) + 492;
    BL(0x80A858BCu, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A858CCu, hle_fn_3_D0F20);
        LFS(0, PP_RO_3A80);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 2724);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 2108;
        BL(0x80A858E8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80B00000u;
            LFS(1, PP_RO_3A78);
            R(3) = R(30);
            R(5) = 0;
            R(4) = PP_DATA_2BAC;
            BL(0x80A85908u, hle_fn_3_D0D50);
            R(0) = 0;
            gm_set_u32(R(30) + 2724, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, PP_RO_3A7C);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(30) + 2714);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(30) + 184);
            STFS(R(30) + AC_POS_X, 0);
        } else {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PP_BSS_9EF0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A85970u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A85984u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A859A0: initializeState_PataJTurn (daEnPata_c::StateID_PataJTurn) - (gm_en_enemies.c, pata_state_patajturn_init_859a0: daEnPata_c StateID_PataJTurn initialise: speed.x +232 negated, the direction +840 flipped, +360 = a constant) */
static void pp_initializeState_PataJTurn(GM_CTX) {
    LFS(0, R(3) + AC_SPEED_X);
    R(4) = 0x80AD0000u;
    R(0) = gm_u8(R(3) + 840);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, PP_RO_3A68);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + 360, 0);
}

/* 0x80A859D0: finalizeState_PataJTurn (daEnPata_c::StateID_PataJTurn) - (gm_en_enemies.c, pata_state_patajturn_final_859d0: daEnPata_c StateID_PataJTurn finalise: empty) */
static void pp_finalizeState_PataJTurn(GM_CTX) {
}

/* 0x80A859E0: executeState_PataJTurn (daEnPata_c::StateID_PataJTurn) - (gm_en_enemies.c, pata_state_patajturn_exec_859e0: daEnPata_c StateID_PataJTurn execute: plays the body and wing models, "flyA" again when +2724 is set and the anim +2108 has ended, HandleXSpeed, HandleYSpeed, doSpriteMovement and the background checks; ground and head hits set speed.y; a wall on the facing side flips the direction and speed.x, otherwise once the vfunc +740 says so changes back to PataJ 0x80B19EB0) */
static void pp_executeState_PataJTurn(GM_CTX) {
    I2_FN(0x80A859E0u);
    NV_R(31, PP_RO_3A30);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A85A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 2588);
    R(3) = R(30) + 2588;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A85A28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 2724);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 2108;
        BL(0x80A85A3Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80B00000u;
            LFS(1, PP_RO_3A78);
            R(3) = R(30);
            R(5) = 0;
            R(4) = PP_DATA_2BAC;
            BL(0x80A85A5Cu, hle_fn_3_D0D50);
            R(0) = 0;
            gm_set_u32(R(30) + 2724, R(0));
        }
    }
    R(3) = R(30);
    BL(0x80A85A6Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A85A74u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A85A7Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A85A84u, hle_fn_80096F60);
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x80A85A90u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(30);
    BL(0x80A85A98u, hle_fn_80097050);
    R(3) = R(30) + 492;
    BL(0x80A85AA0u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, PP_RO_3A80);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, PP_RO_3A7C);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = gm_u8(R(30) + 840);
    R(0) = 21;
    R(4) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_SPEED_X);
        R(0) = R(3) ^ 0x1u;
        gm_set_u8(R(30) + 840, R(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 740);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A85B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PP_BSS_9EB0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A85B2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A85B40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A85B60: eatIn (vtable + 0x80) (dEn_c's slot: eatIn) */
static void pp_eatIn(GM_CTX) {
    I2_FN(0x80A85B60u);
    NV_R(31, R(3));
    BL(0x80A85B78u, fn_8003A570);
    R(3) = R(31);
    BL(0x80A85B80u, fn_3_D0650_80A73420);
}

/* 0x80A85BA0: vf308 (vtable + 0x308) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, pata_not_flying_85ba0: daEnPata_c slot +776: 0 in UDfly 0x80B19E30 or LRfly 0x80B19E70, else 1) */
static void pp_vf308(GM_CTX) {
    I2_FN(0x80A85BA0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A85BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PP_BSS_9E30;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A85BE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A85C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = PP_BSS_9E70;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A85C24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    R(0) = cntlzw(R(31));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A85C60: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void pp_vf2CC(GM_CTX) {
    fn_8003AA60(ctx, base); return;
}

/* 0x80A85C70: dtor (vtable + 0x48) - (gm_en_enemies.c, pata_dtor_85c70: daEnPata_c destructor: the wing anim +2652 and model +2588, then the daEnNoko_c members (level effect +2264, anmTexPat_c +2168, anim +2108, model +2044, heap allocator +2012) and the base destructor fn_80038080; freed when r4 > 0) */
static void pp_dtor(GM_CTX) {
    I2_FN(0x80A85C70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0xA5Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A85CA8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 2588;
        R(4) = -1;
        BL(0x80A85CB4u, hle___dt__Q23m3d5mdl_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(29); R(31) = a_ + 0x8D8u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80330000u;
                    R(3) = R(31);
                    R(4) = D_80329958;
                    gm_set_u32(R(31) + 0, R(4));
                    BL(0x80A85CDCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = 0;
                        BL(0x80A85CF0u, hle___dt__Q23EGG6EffectFv);
                    }
                }
            }
            R(3) = R(29) + 2168;
            R(4) = -1;
            BL(0x80A85CFCu, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x83Cu; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A85D0Cu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 2044;
            R(4) = -1;
            BL(0x80A85D18u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 2012;
            R(4) = -1;
            BL(0x80A85D24u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A85D30u, fn_80038080);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A85D40u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A85D60: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, pata_static_init_85d60: static initialiser of daEnPata_c: its state objects UDfly 0x80B19E30, LRfly 0x80B19E70, PataJ 0x80B19EB0, PataJTurn 0x80B19EF0 (vtable 0x80B0301C) from the function table 0x80B02F18, each named (0x80B02FA8..) and registered for destruction) */
static void pp_staticInit(GM_CTX) {
    I2_FN(0x80A85D60u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B00000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, PP_PROFILE);
    R(3) = PP_PTMF;
    NV_R(27, gm_u32(PP_PTMF));
    R(6) = PP_PTMF + 12;
    R(5) = PP_PTMF + 24;
    R(12) = gm_u32(PP_PTMF + 4);
    NV_R(29, PP_BSS_9E20);
    R(11) = gm_u32(PP_PTMF + 8);
    R(4) = PP_STR_UDFLY;
    R(10) = gm_u32(PP_PTMF + 12);
    R(3) = PP_BSS_9E30;
    R(9) = gm_u32(PP_PTMF + 16);
    R(8) = gm_u32(PP_PTMF + 20);
    R(7) = gm_u32(PP_PTMF + 24);
    R(6) = gm_u32(PP_PTMF + 28);
    R(0) = gm_u32(PP_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A85DE4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = PP_BSS_9E30;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, PP_DATA_301C);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A860A0;
    R(10) = gm_u32(sp + 128);
    R(5) = PP_BSS_9E20;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(PP_BSS_9E30, R(30));
    gm_set_u32(PP_BSS_9E3C, R(27));
    gm_set_u32(PP_BSS_9E40, R(12));
    gm_set_u32(PP_BSS_9E44, R(11));
    gm_set_u32(PP_BSS_9E48, R(10));
    gm_set_u32(PP_BSS_9E4C, R(9));
    gm_set_u32(PP_BSS_9E50, R(8));
    gm_set_u32(PP_BSS_9E54, R(7));
    gm_set_u32(PP_BSS_9E58, R(6));
    gm_set_u32(PP_BSS_9E5C, R(0));
    BL(0x80A85E4Cu, __register_global_object_809A2E40);
    R(3) = PP_PTMF + 36;
    R(6) = PP_PTMF + 48;
    R(5) = PP_PTMF + 60;
    NV_R(27, gm_u32(PP_PTMF + 36));
    R(12) = gm_u32(PP_PTMF + 40);
    R(4) = PP_STR_LRFLY;
    R(11) = gm_u32(PP_PTMF + 44);
    R(3) = PP_BSS_9E70;
    R(10) = gm_u32(PP_PTMF + 48);
    R(9) = gm_u32(PP_PTMF + 52);
    R(8) = gm_u32(PP_PTMF + 56);
    R(7) = gm_u32(PP_PTMF + 60);
    R(6) = gm_u32(PP_PTMF + 64);
    R(0) = gm_u32(PP_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A85EACu, hle___ct__12dStateBase_cFPCc);
    R(3) = PP_BSS_9E70;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A860A0;
    R(11) = gm_u32(sp + 112);
    R(5) = PP_BSS_9E60;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(PP_BSS_9E70, R(30));
    gm_set_u32(PP_BSS_9E7C, R(27));
    gm_set_u32(PP_BSS_9E80, R(12));
    gm_set_u32(PP_BSS_9E84, R(11));
    gm_set_u32(PP_BSS_9E88, R(10));
    gm_set_u32(PP_BSS_9E8C, R(9));
    gm_set_u32(PP_BSS_9E90, R(8));
    gm_set_u32(PP_BSS_9E94, R(7));
    gm_set_u32(PP_BSS_9E98, R(6));
    gm_set_u32(PP_BSS_9E9C, R(0));
    BL(0x80A85F08u, __register_global_object_809A2E40);
    R(3) = PP_PTMF + 72;
    R(6) = PP_PTMF + 84;
    R(5) = PP_PTMF + 96;
    NV_R(27, gm_u32(PP_PTMF + 72));
    R(12) = gm_u32(PP_PTMF + 76);
    R(4) = PP_STR_PATAJ;
    R(11) = gm_u32(PP_PTMF + 80);
    R(3) = PP_BSS_9EB0;
    R(10) = gm_u32(PP_PTMF + 84);
    R(9) = gm_u32(PP_PTMF + 88);
    R(8) = gm_u32(PP_PTMF + 92);
    R(7) = gm_u32(PP_PTMF + 96);
    R(6) = gm_u32(PP_PTMF + 100);
    R(0) = gm_u32(PP_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A85F68u, hle___ct__12dStateBase_cFPCc);
    R(3) = PP_BSS_9EB0;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A860A0;
    R(11) = gm_u32(sp + 76);
    R(5) = PP_BSS_9EA0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(PP_BSS_9EB0, R(30));
    gm_set_u32(PP_BSS_9EBC, R(27));
    gm_set_u32(PP_BSS_9EC0, R(12));
    gm_set_u32(PP_BSS_9EC4, R(11));
    gm_set_u32(PP_BSS_9EC8, R(10));
    gm_set_u32(PP_BSS_9ECC, R(9));
    gm_set_u32(PP_BSS_9ED0, R(8));
    gm_set_u32(PP_BSS_9ED4, R(7));
    gm_set_u32(PP_BSS_9ED8, R(6));
    gm_set_u32(PP_BSS_9EDC, R(0));
    BL(0x80A85FC4u, __register_global_object_809A2E40);
    R(3) = PP_PTMF + 108;
    R(6) = PP_PTMF + 120;
    R(5) = PP_PTMF + 132;
    NV_R(27, gm_u32(PP_PTMF + 108));
    R(12) = gm_u32(PP_PTMF + 112);
    R(4) = PP_STR_PATAJTURN;
    R(11) = gm_u32(PP_PTMF + 116);
    R(3) = PP_BSS_9EF0;
    R(10) = gm_u32(PP_PTMF + 120);
    R(9) = gm_u32(PP_PTMF + 124);
    R(8) = gm_u32(PP_PTMF + 128);
    R(7) = gm_u32(PP_PTMF + 132);
    R(6) = gm_u32(PP_PTMF + 136);
    R(0) = gm_u32(PP_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A86024u, hle___ct__12dStateBase_cFPCc);
    R(3) = PP_BSS_9EF0;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A860A0;
    R(10) = gm_u32(sp + 20);
    R(5) = PP_BSS_9EE0;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(PP_BSS_9EF0, R(30));
    gm_set_u32(PP_BSS_9EFC, R(28));
    gm_set_u32(PP_BSS_9F00, R(12));
    gm_set_u32(PP_BSS_9F04, R(11));
    gm_set_u32(PP_BSS_9F08, R(10));
    gm_set_u32(PP_BSS_9F0C, R(9));
    gm_set_u32(PP_BSS_9F10, R(8));
    gm_set_u32(PP_BSS_9F14, R(7));
    gm_set_u32(PP_BSS_9F18, R(6));
    gm_set_u32(PP_BSS_9F1C, R(0));
    BL(0x80A86080u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnPolter_c (pol, linked 0x80A86220-0x80A8865F) */

/* 0x80A86220: the profile's build (EN_POLTER): new daEnPolter_c, its constructor inlined */
static void pol_build(GM_CTX) {
    I2_FN(0x80A86220u);
    R(3) = 1736;
    BL(0x80A86244u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A86254u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(28) + 1320;
        R(4) = POL_VTABLE;
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80A86268u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1348, R(29));
        R(3) = R(28) + 1352;
        BL(0x80A86278u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1416;
        BL(0x80A86280u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(28) + 1480);
        R(3) = R(31);
        BL(0x80A8628Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(30, 0x80330000u);
        R(3) = POL_DATA_5DC0;
        gm_set_u32(R(31) + 0, R(3));
        NV_R(30, D_803295D8);
        gm_set_u32(R(28) + 1536, R(30));
        R(3) = R(28) + 1548;
        gm_set_u32(R(28) + 1540, R(29));
        gm_set_u32(R(28) + 1544, R(29));
        BL(0x80A862B4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(28) + 1536, R(3));
        R(3) = R(28) + 1592;
        gm_set_u32(R(28) + 1576, R(29));
        gm_set_u32(R(28) + 1580, R(30));
        gm_set_u32(R(28) + 1584, R(29));
        gm_set_u32(R(28) + 1588, R(29));
        BL(0x80A862D8u, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x80330000u);
        R(3) = R(28) + 1636;
        NV_R(31, D_80329518);
        gm_set_u32(R(28) + 1580, R(31));
        gm_set_u32(R(28) + 1620, R(29));
        gm_set_u32(R(28) + 1624, R(30));
        gm_set_u32(R(28) + 1628, R(29));
        gm_set_u32(R(28) + 1632, R(29));
        BL(0x80A862FCu, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1624, R(31));
        gm_set_u32(R(28) + 1664, R(29));
    }
    R(3) = R(28);
}

/* 0x80A86330: create (vtable + 0x8) */
static void pol_create(GM_CTX) {
    I2_FN(0x80A86330u);
    NV_R(31, POL_RO_3AA8);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 4);
    R(0) = R(5) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1712, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1712, R(0));
    }
    LFS(0, POL_RO_3B50);
    R(4) = rotl32(R(5), 20) & 0xFFu;
    R(0) = rotl32(R(5), 22) & 0x3FCu;
    R(5) = rotl32(R(5), 28) & 0xFFu;
    R(0) = R(0) + R(4);
    gm_set_u32(R(3) + 1716, R(5));
    gm_set_u16(R(3) + 1728, R(0));
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(30);
    BL(0x80A86398u, hle_fn_3_E3B70);
    R(0) = gm_u32(R(30) + 1712);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_POS_Y);
        R(4) = R(30);
        LFS(0, POL_RO_3B54);
        R(3) = R(30) + 328;
        R(5) = POL_RO_3B08;
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_Y, 0);
        BL(0x80A863C4u, hle_ActivePhysics_InitWithStruct);
    } else {
        LFS(1, R(30) + AC_POS_X);
        R(4) = R(30);
        LFS(0, POL_RO_3B54);
        R(3) = R(30) + 328;
        R(5) = POL_RO_3B2C;
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 0);
        BL(0x80A863E8u, hle_ActivePhysics_InitWithStruct);
    }
    R(3) = 0x80430000u;
    R(4) = 0x80B20000u;
    R(0) = gm_u8(D_80429D28);
    R(3) = R(30);
    gm_set_u8(R(30) + 488, R(0));
    R(4) = POL_BSS_9F30;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A86410u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A86430: execute (vtable + 0x20) */
static void pol_execute(GM_CTX) {
    I2_FN(0x80A86430u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80A86450u, hle_fn_3_E43D0);
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A86464u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A86478u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = POL_BSS_9F30;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A86490u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A864B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = POL_BSS_9F70;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A864CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            NV_R(31, gm_u32(R(29) + 0));
            NV_R(30, gm_u32(D_80429D60));
            R(3) = sp + 8;
            R(4) = R(29) + 172;
            BL(0x80A864F4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = R(31);
            R(6) = sp + 8;
            R(4) = 750;
            R(7) = 0;
            BL(0x80A8650Cu, fn_80199390);
        }
    }
    R(3) = R(29);
    BL(0x80A86514u, hle_fn_3_E37E0);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80A86520u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A86540: draw (vtable + 0x2C) */
static void pol_draw(GM_CTX) {
    I2_FN(0x80A86540u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A86568u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1416);
    R(3) = R(31) + 1416;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8657Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A865A0: doDelete (vtable + 0x14) */
static void pol_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A865B0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationX, applyRotationY, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void pol_f65B0(GM_CTX) {
    I2_FN(0x80A865B0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 32;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 32, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 34, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 40;
    gm_set_u16(sp + 36, R(0));
    BL(0x80A86604u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A86618u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 32);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x80A8662Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 34);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80A86640u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80A86654u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 124;
    BL(0x80A86660u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 220;
    BL(0x80A8666Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80A86678u, hle_calcWorld__Q23m3d5mdl_cFb);
    LFS(0, R(31) + AC_POS_X);
    R(3) = 0x80AD0000u;
    STFS(sp + 40, 0);
    R(0) = 0;
    LFS(0, POL_RO_3B58);
    R(3) = sp + 40;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 32;
    STFS(sp + 44, 1);
    R(5) = 1;
    LFS(1, R(31) + AC_POS_Z);
    FS(0, F(1) - F(0));
    gm_set_u16(sp + 32, R(0));
    STFS(sp + 48, 0);
    gm_set_u16(sp + 34, R(0));
    gm_set_u16(sp + 36, R(0));
    BL(0x80A866BCu, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A866D0u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 32);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A866E4u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 34);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A866F8u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A8670Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1416;
    R(4) = R(31) + 124;
    BL(0x80A86718u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1416;
    R(4) = R(31) + 220;
    BL(0x80A86724u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1416;
    R(4) = 0;
    BL(0x80A86730u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A86750: Normal_VsPlHitCheck (vtable + 0xF8) */
static void pol_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A86750u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A86780u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A867A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A867C0: hitCallback_HipAttk (vtable + 0x118) */
static void pol_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A867C0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A867F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80A8681Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A86840: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void pol_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A86840u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A86870u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80A8689Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A868C0: hitCallback_Spin (vtable + 0x10C) */
static void pol_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80A868C0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A868F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80A8691Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A86940: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void pol_f6940(GM_CTX) {
    I2_FN(0x80A86940u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80B00000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(30, R(3));
    NV_R(31, POL_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1320;
    BL(0x80A8697Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = POL_DATA_3108;
    R(3) = gm_u32(D_8042A038);
    R(4) = POL_DATA_3120;
    R(3) = R(3) + 4;
    BL(0x80A86994u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1712);
    R(4) = POL_DATA_30C0;
    gm_set_u32(R(30) + 1348, R(3));
    R(3) = R(30) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A869B0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(27, R(3));
    R(3) = R(30) + 1352;
    R(4) = sp + 44;
    R(5) = R(30) + 1320;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A869D4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1352;
    BL(0x80A869DCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(30) + 1712);
    R(4) = POL_DATA_30C8;
    R(3) = R(30) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A869F4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(30) + 1580;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(27));
    R(6) = R(30) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A86A18u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(30) + 1348;
    R(4) = POL_DATA_312C;
    BL(0x80A86A24u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(27, R(3));
    R(3) = R(30) + 1416;
    R(4) = sp + 32;
    R(5) = R(30) + 1320;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A86A48u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1416;
    BL(0x80A86A50u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(30) + 1712);
    R(4) = POL_DATA_30F8;
    R(3) = R(30) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A86A68u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(28, R(3));
    R(3) = R(30) + 1480;
    R(4) = sp + 28;
    gm_set_u32(sp + 28, R(27));
    R(5) = sp + 24;
    R(6) = R(30) + 1320;
    R(7) = 0;
    BL(0x80A86A8Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 52, R(28));
    R(3) = R(30) + 1480;
    R(4) = R(30) + 1416;
    R(5) = sp + 52;
    R(6) = 0;
    BL(0x80A86AA4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(28, 0x80AD0000u);
    R(3) = R(30) + 1416;
    LFS(1, POL_RO_3B50);
    R(4) = R(30) + 1480;
    BL(0x80A86AB8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(30) + 1712);
    R(4) = POL_DATA_3100;
    R(3) = R(30) + 1348;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A86AD0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(29, R(3));
    R(3) = R(30) + 1536;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(27));
    R(5) = sp + 16;
    R(6) = R(30) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A86AF8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 48, R(29));
    R(3) = R(30) + 1536;
    R(4) = R(30) + 1416;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A86B14u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, POL_RO_3B50);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1536;
    BL(0x80A86B24u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30) + 1348;
    R(4) = POL_DATA_3138;
    BL(0x80A86B30u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1624;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(27));
    R(6) = R(30) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A86B54u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(30) + 1416);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1624;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A86B6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1624;
    R(4) = 1;
    R(5) = 0;
    BL(0x80A86B7Cu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1624;
    LFS(1, POL_RO_3B64);
    R(4) = 0;
    BL(0x80A86B90u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(30) + 1320;
    BL(0x80A86B98u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x80A86BB0: (by use) calls getRectByID, getPlayer */
static void pol_f6BB0(GM_CTX) {
    I2_FN(0x80A86BB0u);
    gptr sp = gm_frame_sp;
    int skip_80A86D2C = 0;
    R(0) = gm_u32(R(3) + 1716);
    R(4) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    NV_R(27, R(3));
    NV_R(29, R(0) & 0xFFu);
    CR0(ctx, R(29));
    NV_R(30, 1);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 4622);
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_80429E98);
        R(0) = (uint32_t)((int32_t)R(0) * 944);
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 44);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        }
        R(4) = R(29);
        R(5) = sp + 16;
        BL(0x80A86C1Cu, hle_getRectByID__9dCourse_cFUcP5mRect);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        }
    }
    R(3) = 0x80AD0000u;
    NV_R(28, 0);
    LFS(31, POL_RO_3B6C);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u8(D_80429CA8);
        R(0) = R(30) &R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80A86C4Cu, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(3) + 911);
                R(0) = gm_u8(R(27) + 911);
                cr_cmp_u(ctx, 0, R(4), R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(3, R(3) + AC_POS_X);
                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                    LFS(2, R(3) + AC_POS_Y);
                    LFS(0, R(3) + AC_POS_Z);
                    STFS(sp + 32, 3);
                    STFS(sp + 36, 2);
                    STFS(sp + 40, 0);
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, R(27) + AC_POS_Y);
                        LFS(1, R(27) + AC_POS_X);
                        FS(4, F(2) - F(0));
                        FS(1, F(3) - F(1));
                        cr_fcmp(ctx, 0, F(0), F(2));
                        FU(3) = FU(4) & ~0x8000000000000000ull;
                        FU(1) = FU(1) & ~0x8000000000000000ull;
                        F(3) = frsp(F(3));
                        F(1) = frsp(F(1));
                        STFS(sp + 12, 3);
                        STFS(sp + 8, 1);
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (!CR_BIT(ctx, 2)) skip_80A86D2C = 1;
                        if (!skip_80A86D2C) {
                            FS(0, F(0) - F(31));
                            cr_fcmp(ctx, 0, F(0), F(2));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (!CR_BIT(ctx, 2)) skip_80A86D2C = 1;
                            if (!skip_80A86D2C) {
                                cr_fcmp(ctx, 0, F(1), F(31));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (!CR_BIT(ctx, 2)) skip_80A86D2C = 1;
                                if (!skip_80A86D2C) {
                                    R(3) = 1;
                                    R(11) = sp + 80;
                                    return;
                                }
                            }
                        }
                    }
                    if (!skip_80A86D2C) {
                        LFS(4, sp + 16);
                        LFS(1, sp + 24);
                        LFS(5, sp + 20);
                        cr_fcmp(ctx, 0, F(4), F(3));
                        LFS(0, sp + 28);
                        FS(1, F(4) + F(1));
                        FS(0, F(5) - F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            cr_fcmp(ctx, 0, F(1), F(3));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                cr_fcmp(ctx, 0, F(5), F(2));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    cr_fcmp(ctx, 0, F(0), F(2));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 1;
                                        R(11) = sp + 80;
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        skip_80A86D2C = 0;
        NV_R(28, R(28) + 1);
        NV_R(30, rotl32(R(30), 1) & 0xFEu);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
    R(11) = sp + 80;
}

/* 0x80A86D60: (by use) calls getPlayer */
static void pol_f6D60(GM_CTX) {
    I2_FN(0x80A86D60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(30, POL_RO_3AC4);
    NV_R(31, 0x80430000u);
    NV_R(30, 1);
    NV_R(29, 0);
    NV_R(28, R(3));
    R(3) = POL_RO_3AC4;
    LFS(31, POL_RO_3AC8);
    for (;;) {
        R(0) = gm_u8(D_80429CA8);
        R(0) = R(30) &R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80A86DC0u, hle_getPlayer__9daPyMng_cFi);
            R(4) = gm_u8(R(3) + 911);
            R(0) = gm_u8(R(28) + 911);
            cr_cmp_u(ctx, 0, R(4), R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(28) + AC_POS_X);
                LFS(5, R(3) + AC_POS_X);
                LFS(1, R(3) + 208);
                FS(7, F(0) - F(30));
                LFS(3, R(3) + AC_POS_Z);
                FS(9, F(0) + F(30));
                FS(6, F(5) + F(1));
                LFS(4, R(3) + AC_POS_Y);
                LFS(2, R(3) + 216);
                LFS(1, R(3) + 212);
                LFS(0, R(28) + AC_POS_Y);
                FS(2, F(3) + F(2));
                FS(1, F(4) + F(1));
                STFS(sp + 44, 5);
                FS(8, F(0) + F(31));
                cr_fcmp(ctx, 0, F(7), F(6));
                STFS(sp + 12, 4);
                FS(0, F(0) - F(31));
                STFS(sp + 28, 3);
                STFS(sp + 32, 6);
                STFS(sp + 36, 1);
                STFS(sp + 40, 2);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(9), F(6));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        cr_fcmp(ctx, 0, F(8), F(1));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            cr_fcmp(ctx, 0, F(0), F(1));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 1;
                                return;
                            }
                        }
                    }
                }
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, rotl32(R(30), 1) & 0xFEu);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80A86EA0: (by use) calls checkFootEnm, fn_80092830, spawnTile, cvtSndObjctPos, startSound, createUpCoin .. */
static void pol_f6EA0(GM_CTX) {
    I2_FN(0x80A86EA0u);
    gptr sp = gm_frame_sp;
    int skip_80A86F00 = 0;
    int skip_80A86F0C = 0;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(3) + 492;
        BL(0x80A86EECu, checkFootEnm__5dBc_cFv_80072BC0);
        R(0) = R(3) & 0x8000u;
        CR0(ctx, R(0));
        R(0) = 0;
        if (CR_BIT(ctx, 2)) skip_80A86F00 = 1;
        if (!skip_80A86F00) {
            R(0) = 1;
            skip_80A86F0C = 1;
        }
    }
    if (!skip_80A86F00 && !skip_80A86F0C) {
        R(0) = gm_u32(R(3) + 628);
        R(0) = R(0) & 0x1FE000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 1;
        gm_set_u32(R(3) + 1708, R(0));
        return;
    }
    if (!skip_80A86F0C) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_POS_Z);
        LFS(1, R(30) + AC_POS_Y);
        LFS(2, R(30) + AC_POS_X);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        R(0) = gm_u32(R(30) + 1712);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(4) = sp + 16;
            R(3) = gm_u32(D_80429EE8);
            R(5) = 6;
            R(6) = -1;
            BL(0x80A86F50u, fn_80092830);
        } else {
            R(3) = 0x80430000u;
            R(4) = sp + 16;
            R(3) = gm_u32(D_80429EE8);
            R(5) = 770;
            R(6) = 0;
            BL(0x80A86F6Cu, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
        }
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D60));
        R(4) = R(30) + 172;
        BL(0x80A86F80u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 751;
        R(6) = 0;
        BL(0x80A86F94u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = 0x80430000u;
        R(4) = sp + 16;
        R(3) = gm_u32(D_80429D40);
        R(5) = 0;
        R(6) = 1;
        R(7) = 0;
        BL(0x80A86FB0u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
        R(3) = R(30);
        R(4) = 1;
        BL(0x80A86FBCu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A86FE0: (by use) no calls */
static void pol_f6FE0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 0)) {
            R(4) = 1;
        }
    } else {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -256);
        if (!CR_BIT(ctx, 1)) {
            R(4) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + 1730);
        R(0) = R(0) - R(6);
        gm_set_u16(R(3) + 1730, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) return;
        R(0) = 0;
        gm_set_u16(R(3) + 1730, R(0));
        return;
    }
    R(0) = (uint32_t)gm_s16(R(3) + 1730);
    R(0) = R(0) + R(6);
    gm_set_u16(R(3) + 1730, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(5));
    if (CR_BIT(ctx, 0)) return;
    gm_set_u16(R(3) + 1730, R(5));
}

/* 0x80A87060: (by use) 1 call to the row's own */
static void pol_f7060(GM_CTX) {
    I2_FN(0x80A87060u);
    R(5) = 256;
    R(6) = 16;
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 1732);
    BL(0x80A87084u, hle_fn_3_E4210);
    R(0) = gm_u8(R(31) + 1732);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(31) + 1730);
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(3) + R(0);
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + 1732, R(0));
        }
    } else {
        R(3) = (uint32_t)gm_s16(R(31) + 1730);
        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = R(0) - R(3);
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + 1732, R(0));
        }
    }
}

/* 0x80A870F0: (by use) calls fn_801611C0, SmoothRotation */
static void pol_f70F0(GM_CTX) {
    I2_FN(0x80A870F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(4) + 0);
        LFS(0, R(4) + 4);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80A87130u, hle_fn_801611C0);
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        NV_R(31, (uint32_t)(int16_t)R(0));
    } else {
        LFS(0, R(4) + 0);
        LFS(2, R(4) + 4);
        FU(1) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80A87150u, hle_fn_801611C0);
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        NV_R(31, (uint32_t)(int16_t)R(0));
    }
    R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Z);
    R(4) = R(31);
    gm_set_u16(sp + 8, R(0));
    R(5) = R(30);
    R(3) = sp + 8;
    BL(0x80A87174u, hle_SmoothRotation__FPsss);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    R(3) = R(31);
    gm_set_u16(R(29) + AC_ANGLE_Z, R(0));
}

/* 0x80A871A0: (by use) 2 virtual / pointer calls */
static void pol_f71A0(GM_CTX) {
    I2_FN(0x80A871A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1416);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1416;
    { ctx->lr = 0x80A871C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1536);
    R(3) = R(31) + 1536;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A871DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A871F0: initializeState_Wait (daEnPolter_c::StateID_Wait) */
static void pol_initializeState_Wait(GM_CTX) {
}

/* 0x80A87200: finalizeState_Wait (daEnPolter_c::StateID_Wait) */
static void pol_finalizeState_Wait(GM_CTX) {
}

/* 0x80A87210: executeState_Wait (daEnPolter_c::StateID_Wait) */
static void pol_executeState_Wait(GM_CTX) {
    I2_FN(0x80A87210u);
    NV_R(31, R(3));
    BL(0x80A87228u, hle_fn_3_E3F90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POL_BSS_9FB0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8724Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x80A87258u, hle_fn_3_E3DE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(31) + 1728);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = POL_BSS_9F70;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A87288u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = POL_BSS_9FB0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A872A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A872C0: initializeState_WaitTime (daEnPolter_c::StateID_WaitTime) */
static void pol_initializeState_WaitTime(GM_CTX) {
    R(0) = gm_u16(R(3) + 1728);
    gm_set_u16(R(3) + 1280, R(0));
}

/* 0x80A872D0: finalizeState_WaitTime (daEnPolter_c::StateID_WaitTime) */
static void pol_finalizeState_WaitTime(GM_CTX) {
}

/* 0x80A872E0: executeState_WaitTime (daEnPolter_c::StateID_WaitTime) */
static void pol_executeState_WaitTime(GM_CTX) {
    I2_FN(0x80A872E0u);
    NV_R(31, R(3));
    BL(0x80A872F8u, hle_fn_3_E3F90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POL_BSS_9FB0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8731Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u16(R(31) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = POL_BSS_9FB0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A87348u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A87360: initializeState_UpMove (daEnPolter_c::StateID_UpMove) */
static void pol_initializeState_UpMove(GM_CTX) {
    I2_FN(0x80A87360u);
    R(5) = 0x80430000u;
    R(0) = 0;
    NV_R(31, POL_RO_3AA8);
    NV_R(30, R(3));
    LFS(4, POL_RO_3B64);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    LFS(3, POL_RO_3B5C);
    STFS(R(3) + 1668, 2);
    LFS(2, R(3) + AC_POS_X);
    STFS(R(3) + 1672, 1);
    LFS(1, R(3) + AC_POS_Y);
    STFS(R(3) + 1676, 0);
    LFS(0, POL_RO_3B70);
    STFS(R(3) + AC_SPEED_X, 4);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_Z, 4);
    R(4) = gm_u32(D_80429E00);
    LFS(3, R(4) + 56);
    FS(2, F(2) - F(3));
    STFS(R(3) + 1668, 2);
    R(4) = gm_u32(D_80429E00);
    LFS(3, R(4) + 60);
    FS(1, F(3) - F(1));
    STFS(R(3) + 1672, 1);
    R(4) = gm_u32(D_80429E00);
    LFS(1, R(4) + 64);
    FS(0, F(0) * F(1));
    gm_set_u8(R(3) + 1726, R(0));
    cr_fcmp(ctx, 0, F(0), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 1726, R(0));
    }
    R(3) = R(3) + 328;
    BL(0x80A8740Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1580;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A87424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1580;
    R(4) = 0;
    R(5) = 0;
    BL(0x80A87434u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    LFS(1, POL_RO_3B64);
    R(3) = R(30) + 1580;
    R(4) = 0;
    BL(0x80A87444u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
}

/* 0x80A87460: finalizeState_UpMove (daEnPolter_c::StateID_UpMove) */
static void pol_finalizeState_UpMove(GM_CTX) {
}

/* 0x80A87470: executeState_UpMove (daEnPolter_c::StateID_UpMove) */
static void pol_executeState_UpMove(GM_CTX) {
    I2_FN(0x80A87470u);
    int skip_80A87504 = 0;
    int skip_80A8751C = 0;
    int skip_80A87528 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1580);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1580;
    { ctx->lr = 0x80A87498u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 1672);
    LFS(0, R(31) + AC_SPEED_Y);
    R(0) = gm_u32(R(31) + 1712);
    FS(0, F(1) - F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + 1672, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1726);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A87504 = 1;
        if (!skip_80A87504) {
            R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
            R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
            R(0) = R(4) + 512;
            gm_set_u16(R(31) + AC_ANGLE_X, R(0));
            R(0) = R(3) + 256;
            gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
            skip_80A8751C = 1;
        }
    }
    if (!skip_80A87504 && !skip_80A8751C) {
        R(5) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(3) = 0x80AD0000u;
        R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(6) = 1;
        R(0) = R(5) + 1024;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = R(4) + 128;
        LFS(1, POL_RO_3B54);
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
        skip_80A87528 = 1;
    }
    if (!skip_80A8751C && !skip_80A87528) {
        R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(0) = R(4) - 512;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        R(0) = R(3) - 256;
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    }
    if (!skip_80A87528) {
        R(3) = 0x80AD0000u;
        R(6) = 1;
        LFS(1, POL_RO_3B74);
    }
    LFS(0, R(31) + 1672);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (!CR_BIT(ctx, 2)) {
            STFS(R(31) + 1672, 1);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = POL_BSS_A030;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A87560u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 0x80430000u;
    LFS(0, R(31) + 1672);
    R(4) = gm_u32(D_80429E00);
    R(3) = R(31) + 1624;
    LFS(1, R(4) + 60);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_POS_Y, 0);
    R(12) = gm_u32(R(31) + 1624);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8758Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A875A0: initializeState_StandAngleReset (daEnPolter_c::StateID_StandAngleReset) */
static void pol_initializeState_StandAngleReset(GM_CTX) {
}

/* 0x80A875B0: finalizeState_StandAngleReset (daEnPolter_c::StateID_StandAngleReset) */
static void pol_finalizeState_StandAngleReset(GM_CTX) {
}

/* 0x80A875C0: executeState_StandAngleReset (daEnPolter_c::StateID_StandAngleReset) */
static void pol_executeState_StandAngleReset(GM_CTX) {
    I2_FN(0x80A875C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1580);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1580;
    { ctx->lr = 0x80A875ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    NV_R(31, 0);
    R(4) = 0;
    R(5) = 2048;
    BL(0x80A87608u, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 1);
    }
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    R(3) = sp + 8;
    gm_set_u16(R(30) + AC_ANGLE_X, R(0));
    R(4) = 0;
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    R(5) = 2048;
    gm_set_u16(sp + 8, R(0));
    BL(0x80A87634u, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(31) + 1;
        NV_R(31, R(0) & 0xFFFFu);
    }
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    cr_cmp_u(ctx, 0, R(31), 0x2u);
    gm_set_u16(R(30) + AC_ANGLE_Z, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POL_BSS_A030;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A87670u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A87690: initializeState_UpSwing (daEnPolter_c::StateID_UpSwing) */
static void pol_initializeState_UpSwing(GM_CTX) {
    GM_FN(0x80A87690u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = POL_RO_3AA8;
    R(5) = -16384;
    LFS(1, POL_RO_3B54);
    R(4) = 0;
    LFS(0, R(3) + 1672);
    R(0) = gm_u32(R(3) + 1712);
    FS(0, F(1) + F(0));
    gm_set_u16(R(3) + 1722, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u16(R(3) + 1724, R(4));
    STFS(R(3) + 1696, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + AC_POS_X);
        R(0) = 120;
        LFS(0, POL_RO_3B78);
        gm_set_u16(R(3) + 1280, R(0));
        FS(0, F(1) - F(0));
        STFS(R(3) + 1692, 0);
    } else {
        R(4) = POL_RO_3AC4;
        LFS(1, R(3) + AC_POS_X);
        LFS(2, POL_RO_3AE4);
        LFS(0, POL_RO_3AE8);
        FU(2) = fctiw_bits(F(2), 1);
        FS(0, F(1) - F(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(2)); }
        R(0) = gm_u32(sp + 12);
        gm_set_u16(R(3) + 1280, R(0));
        STFS(R(3) + 1692, 0);
    }
}

/* 0x80A87720: finalizeState_UpSwing (daEnPolter_c::StateID_UpSwing) */
static void pol_finalizeState_UpSwing(GM_CTX) {
}

/* 0x80A87730: executeState_UpSwing (daEnPolter_c::StateID_UpSwing) */
static void pol_executeState_UpSwing(GM_CTX) {
    I2_FN(0x80A87730u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, POL_RO_3AA8);
    R(12) = gm_u32(R(3) + 1580);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1580;
    { ctx->lr = 0x80A87768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (uint32_t)gm_s16(R(31) + 1722);
    R(4) = sp + 12;
    R(0) = R(3) + 576;
    gm_set_u16(R(31) + 1722, R(0));
    gm_set_u16(sp + 12, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, POL_RO_3B68);
    FS(1, F(0) * F(1));
    BL(0x80A8778Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, POL_RO_3B54);
    R(5) = 0x80430000u;
    LFS(0, R(31) + 1696);
    R(3) = R(31);
    FS(1, F(2) * F(1));
    R(4) = sp + 16;
    FS(0, F(0) + F(1));
    STFS(R(31) + 1672, 0);
    R(5) = gm_u32(D_80429E00);
    LFS(1, R(5) + 60);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x80A877C0u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1712);
        LFS(0, R(3) + AC_POS_Z);
        LFS(1, R(3) + AC_POS_Y);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(2, R(3) + AC_POS_X);
        STFS(sp + 48, 2);
        STFS(sp + 52, 1);
        STFS(sp + 56, 0);
        if (CR_BIT(ctx, 2)) {
            LFS(4, POL_RO_3B7C);
        } else {
            R(3) = POL_RO_3AC4;
            LFS(4, POL_RO_3AEC);
        }
        LFS(2, R(31) + 1692);
        LFS(1, sp + 48);
        LFS(0, POL_RO_3B54);
        FS(3, F(2) - F(1));
        FU(3) = FU(3) & ~0x8000000000000000ull;
        F(3) = frsp(F(3));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 1)) {
            cr_fcmp(ctx, 0, F(1), F(2));
            if (CR_BIT(ctx, 0)) {
                FS(0, F(2) - F(4));
                STFS(R(31) + 1692, 0);
            } else {
                FS(0, F(2) + F(4));
                STFS(R(31) + 1692, 0);
            }
        }
        R(0) = gm_u32(R(31) + 1712);
        R(3) = (uint32_t)gm_s16(R(31) + 1724);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(3) + 768;
        gm_set_u16(R(31) + 1724, R(0));
        if (CR_BIT(ctx, 2)) {
            gm_set_u16(sp + 10, R(0));
            R(3) = sp + 10;
            { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, POL_RO_3B68);
            FS(1, F(0) * F(1));
            BL(0x80A8786Cu, hle_CosFIdx__Q24nw4r4mathFf);
            LFS(0, POL_RO_3B78);
            FS(1, F(0) * F(1));
        } else {
            gm_set_u16(sp + 8, R(0));
            R(3) = sp + 8;
            { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, POL_RO_3B68);
            FS(1, F(0) * F(1));
            BL(0x80A87890u, hle_CosFIdx__Q24nw4r4mathFf);
            R(3) = POL_RO_3AC4;
            LFS(0, POL_RO_3AE8);
            FS(1, F(0) * F(1));
        }
        LFS(0, R(31) + 1692);
        R(0) = gm_u32(R(31) + 1712);
        FS(3, F(0) + F(1));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + AC_POS_X, 3);
        if (CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
            R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
            R(0) = R(4) + 1024;
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
            R(0) = R(3) + 128;
            gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
        } else {
            LFS(1, R(30) + AC_POS_Y);
            R(3) = R(31);
            LFS(0, R(31) + 212);
            R(4) = sp + 36;
            LFS(2, R(30) + AC_POS_X);
            R(5) = 512;
            FS(4, F(1) + F(0));
            LFS(1, R(31) + 208);
            LFS(0, R(31) + AC_POS_Y);
            FS(5, F(2) + F(1));
            LFS(2, R(30) + AC_POS_Z);
            LFS(1, R(31) + 216);
            FS(6, F(4) - F(0));
            LFS(0, POL_RO_3B64);
            FS(1, F(2) + F(1));
            FS(2, F(5) - F(3));
            STFS(sp + 24, 5);
            STFS(sp + 28, 4);
            STFS(sp + 32, 1);
            STFS(sp + 48, 5);
            STFS(sp + 52, 4);
            STFS(sp + 56, 1);
            STFS(sp + 36, 2);
            STFS(sp + 40, 6);
            STFS(sp + 44, 0);
            BL(0x80A87938u, hle_fn_3_E4320);
            R(3) = R(31);
            BL(0x80A87940u, hle_fn_3_E4290);
        }
        R(0) = gm_u16(R(31) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1712);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = POL_BSS_A070;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A87974u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = POL_BSS_A0B0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A87994u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(12) = gm_u32(R(31) + 1624);
        R(3) = R(31) + 1624;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A879A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A879D0: initializeState_BlockUpWait (daEnPolter_c::StateID_BlockUpWait) */
static void pol_initializeState_BlockUpWait(GM_CTX) {
    R(4) = 60;
    R(0) = 512;
    gm_set_u16(R(3) + 1280, R(4));
    gm_set_u16(R(3) + 1720, R(0));
}

/* 0x80A879F0: finalizeState_BlockUpWait (daEnPolter_c::StateID_BlockUpWait) */
static void pol_finalizeState_BlockUpWait(GM_CTX) {
}

/* 0x80A87A00: executeState_BlockUpWait (daEnPolter_c::StateID_BlockUpWait) */
static void pol_executeState_BlockUpWait(GM_CTX) {
    I2_FN(0x80A87A00u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1580;
    BL(0x80A87A20u, hle_getFrameForEntry__Q23m3d8anmClrFv);
    R(3) = 0x80AD0000u;
    LFS(0, POL_RO_3B80);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1580);
        R(3) = R(31) + 1580;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A87A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(5) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(3) = 0x80430000u;
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    R(0) = R(5) + 6144;
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    R(4) = R(4) + 4096;
    R(0) = gm_u16(R(31) + 1280);
    gm_set_u16(R(31) + AC_ANGLE_Z, R(4));
    LFS(0, R(31) + 1672);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = gm_u32(D_80429E00);
    LFS(1, R(3) + 60);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POL_BSS_A0F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A87A9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1624);
    R(3) = R(31) + 1624;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A87AB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A87AD0: initializeState_UpWait (daEnPolter_c::StateID_UpWait) */
static void pol_initializeState_UpWait(GM_CTX) {
    R(4) = 0;
    R(0) = 30;
    gm_set_u32(R(3) + 1704, R(4));
    gm_set_u16(R(3) + 1280, R(0));
}

/* 0x80A87AF0: finalizeState_UpWait (daEnPolter_c::StateID_UpWait) */
static void pol_finalizeState_UpWait(GM_CTX) {
}

/* 0x80A87B00: executeState_UpWait (daEnPolter_c::StateID_UpWait) */
static void pol_executeState_UpWait(GM_CTX) {
    I2_FN(0x80A87B00u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1580;
    BL(0x80A87B20u, hle_getFrameForEntry__Q23m3d8anmClrFv);
    R(3) = 0x80AD0000u;
    LFS(0, POL_RO_3B80);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1580);
        R(3) = R(31) + 1580;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A87B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(31) + 1726);
    R(3) = gm_u32(D_80429E00);
    LFS(0, R(31) + 1672);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(3) + 60);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(0) = R(4) - 64;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        R(0) = R(3) - 6144;
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    } else {
        R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(0) = R(4) + 64;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        R(0) = R(3) + 6144;
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    }
    R(0) = gm_u16(R(31) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = POL_BSS_A0F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A87BC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1624);
    R(3) = R(31) + 1624;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A87BD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A87BF0: initializeState_SearchMove (daEnPolter_c::StateID_SearchMove) */
static void pol_initializeState_SearchMove(GM_CTX) {
    I2_FN(0x80A87BF0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, POL_RO_3AA8);
    NV_R(30, R(3));
    BL(0x80A87C18u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(3) + AC_POS_Z);
        LFS(4, R(3) + AC_POS_Y);
        LFS(5, R(3) + AC_POS_X);
        R(3) = sp + 16;
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + AC_POS_X);
        LFS(2, R(30) + AC_POS_Z);
        FS(1, F(4) - F(1));
        FS(6, F(5) - F(0));
        STFS(R(30) + 1680, 5);
        LFS(0, POL_RO_3B64);
        STFS(R(30) + 1684, 4);
        STFS(R(30) + 1688, 2);
        STFS(sp + 28, 5);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(sp + 16, 6);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x80A87C70u, hle_fn_80170A00);
        LFS(2, sp + 16);
        R(4) = R(30);
        LFS(4, POL_RO_3B84);
        R(3) = R(30) + 492;
        LFS(1, sp + 24);
        R(5) = POL_RO_3AF0;
        FS(3, F(2) * F(4));
        LFS(0, sp + 20);
        FS(1, F(1) * F(4));
        R(7) = POL_RO_3AFC;
        FS(2, F(0) * F(4));
        STFS(sp + 16, 3);
        STFS(sp + 20, 2);
        R(6) = 0;
        LFS(0, POL_RO_3B64);
        STFS(sp + 24, 1);
        STFS(R(30) + AC_SPEED_X, 3);
        STFS(R(30) + AC_SPEED_Y, 2);
        STFS(R(30) + AC_SPEED_Z, 0);
        BL(0x80A87CC0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(3) = 0;
        R(0) = 10;
        gm_set_u32(R(30) + 1708, R(3));
        gm_set_u16(R(30) + 1282, R(0));
    }
}

/* 0x80A87CF0: finalizeState_SearchMove (daEnPolter_c::StateID_SearchMove) */
static void pol_finalizeState_SearchMove(GM_CTX) {
}

/* 0x80A87D00: executeState_SearchMove (daEnPolter_c::StateID_SearchMove) */
static void pol_executeState_SearchMove(GM_CTX) {
    I2_FN(0x80A87D00u);
    int skip_80A87D94 = 0;
    int skip_80A87DAC = 0;
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1580;
    BL(0x80A87D20u, hle_getFrameForEntry__Q23m3d8anmClrFv);
    R(3) = 0x80AD0000u;
    LFS(0, POL_RO_3B80);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1580);
        R(3) = R(31) + 1580;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A87D44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 1712);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1726);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A87D94 = 1;
        if (!skip_80A87D94) {
            R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
            R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
            R(0) = R(4) - 64;
            gm_set_u16(R(31) + AC_ANGLE_X, R(0));
            R(0) = R(3) - 6144;
            gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
            skip_80A87DAC = 1;
        }
    }
    if (!skip_80A87D94 && !skip_80A87DAC) {
        R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(0) = R(4) + 6144;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = R(3) + 4096;
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
        skip_80A87DAC = 1;
    }
    if (!skip_80A87DAC) {
        R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(0) = R(4) + 64;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        R(0) = R(3) + 6144;
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    }
    R(3) = R(31);
    BL(0x80A87DB4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u16(R(31) + 1282);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A87DC8u, hle_fn_3_E40D0);
    }
    R(12) = gm_u32(R(31) + 1624);
    R(3) = R(31) + 1624;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A87DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A87DF0: dtor (vtable + 0x48) */
static void pol_dtor(GM_CTX) {
    I2_FN(0x80A87DF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1624;
        BL(0x80A87E20u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1580;
        R(4) = -1;
        BL(0x80A87E2Cu, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1536;
        R(4) = -1;
        BL(0x80A87E38u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x5C8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A87E48u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1416;
        R(4) = -1;
        BL(0x80A87E54u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80A87E60u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x80A87E6Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A87E78u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A87E88u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A87EB0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, polter_static_init_87eb0: static initialiser of daEnPolter_c: its eight state objects Wait 0x80B19F30, WaitTime 0x80B19F70, UpMove 0x80B19FB0, StandAngleReset 0x80B19FF0, UpSwing 0x80B1A030, BlockUpWait 0x80B1A070, UpWait 0x80B1A0B0, SearchMove 0x80B1A0F0 (vtable 0x80B0360C) from the function table 0x80B033E0, each named (0x80B03500..) and registered for destruction with 0x80A884E0) */
static void pol_staticInit(GM_CTX) {
    I2_FN(0x80A87EB0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, POL_PROFILE);
    R(3) = POL_PTMF;
    NV_R(27, gm_u32(POL_PTMF));
    R(6) = POL_PTMF + 12;
    R(5) = POL_PTMF + 24;
    R(12) = gm_u32(POL_PTMF + 4);
    NV_R(28, POL_BSS_9F20);
    R(11) = gm_u32(POL_PTMF + 8);
    R(4) = POL_STR_WAIT;
    R(10) = gm_u32(POL_PTMF + 12);
    R(3) = POL_BSS_9F30;
    R(9) = gm_u32(POL_PTMF + 16);
    R(8) = gm_u32(POL_PTMF + 20);
    R(7) = gm_u32(POL_PTMF + 24);
    R(6) = gm_u32(POL_PTMF + 28);
    R(0) = gm_u32(POL_PTMF + 32);
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A87F34u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = POL_BSS_9F30;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, POL_DATA_360C);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80A90000u);
    R(11) = gm_u32(sp + 292);
    R(4) = D_80A884E0;
    R(10) = gm_u32(sp + 272);
    R(5) = POL_BSS_9F20;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(POL_BSS_9F30, R(30));
    gm_set_u32(POL_BSS_9F3C, R(27));
    gm_set_u32(POL_BSS_9F40, R(12));
    gm_set_u32(POL_BSS_9F44, R(11));
    gm_set_u32(POL_BSS_9F48, R(10));
    gm_set_u32(POL_BSS_9F4C, R(9));
    gm_set_u32(POL_BSS_9F50, R(8));
    gm_set_u32(POL_BSS_9F54, R(7));
    gm_set_u32(POL_BSS_9F58, R(6));
    gm_set_u32(POL_BSS_9F5C, R(0));
    BL(0x80A87F9Cu, __register_global_object_809A2E40);
    R(3) = POL_PTMF + 36;
    R(6) = POL_PTMF + 48;
    R(5) = POL_PTMF + 60;
    NV_R(27, gm_u32(POL_PTMF + 36));
    R(12) = gm_u32(POL_PTMF + 40);
    R(4) = POL_STR_WAITTIME;
    R(11) = gm_u32(POL_PTMF + 44);
    R(3) = POL_BSS_9F70;
    R(10) = gm_u32(POL_PTMF + 48);
    R(9) = gm_u32(POL_PTMF + 52);
    R(8) = gm_u32(POL_PTMF + 56);
    R(7) = gm_u32(POL_PTMF + 60);
    R(6) = gm_u32(POL_PTMF + 64);
    R(0) = gm_u32(POL_PTMF + 68);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A87FFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = POL_BSS_9F70;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A884E0;
    R(11) = gm_u32(sp + 256);
    R(5) = POL_BSS_9F60;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(POL_BSS_9F70, R(30));
    gm_set_u32(POL_BSS_9F7C, R(27));
    gm_set_u32(POL_BSS_9F80, R(12));
    gm_set_u32(POL_BSS_9F84, R(11));
    gm_set_u32(POL_BSS_9F88, R(10));
    gm_set_u32(POL_BSS_9F8C, R(9));
    gm_set_u32(POL_BSS_9F90, R(8));
    gm_set_u32(POL_BSS_9F94, R(7));
    gm_set_u32(POL_BSS_9F98, R(6));
    gm_set_u32(POL_BSS_9F9C, R(0));
    BL(0x80A88058u, __register_global_object_809A2E40);
    R(3) = POL_PTMF + 72;
    R(6) = POL_PTMF + 84;
    R(5) = POL_PTMF + 96;
    NV_R(27, gm_u32(POL_PTMF + 72));
    R(12) = gm_u32(POL_PTMF + 76);
    R(4) = POL_STR_UPMOVE;
    R(11) = gm_u32(POL_PTMF + 80);
    R(3) = POL_BSS_9FB0;
    R(10) = gm_u32(POL_PTMF + 84);
    R(9) = gm_u32(POL_PTMF + 88);
    R(8) = gm_u32(POL_PTMF + 92);
    R(7) = gm_u32(POL_PTMF + 96);
    R(6) = gm_u32(POL_PTMF + 100);
    R(0) = gm_u32(POL_PTMF + 104);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A880B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = POL_BSS_9FB0;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A884E0;
    R(11) = gm_u32(sp + 220);
    R(5) = POL_BSS_9FA0;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(POL_BSS_9FB0, R(30));
    gm_set_u32(POL_BSS_9FBC, R(27));
    gm_set_u32(POL_BSS_9FC0, R(12));
    gm_set_u32(POL_BSS_9FC4, R(11));
    gm_set_u32(POL_BSS_9FC8, R(10));
    gm_set_u32(POL_BSS_9FCC, R(9));
    gm_set_u32(POL_BSS_9FD0, R(8));
    gm_set_u32(POL_BSS_9FD4, R(7));
    gm_set_u32(POL_BSS_9FD8, R(6));
    gm_set_u32(POL_BSS_9FDC, R(0));
    BL(0x80A88114u, __register_global_object_809A2E40);
    R(3) = POL_PTMF + 108;
    R(6) = POL_PTMF + 120;
    R(5) = POL_PTMF + 132;
    NV_R(27, gm_u32(POL_PTMF + 108));
    R(12) = gm_u32(POL_PTMF + 112);
    R(4) = POL_STR_STANDANGLERESET;
    R(11) = gm_u32(POL_PTMF + 116);
    R(3) = POL_BSS_9FF0;
    R(10) = gm_u32(POL_PTMF + 120);
    R(9) = gm_u32(POL_PTMF + 124);
    R(8) = gm_u32(POL_PTMF + 128);
    R(7) = gm_u32(POL_PTMF + 132);
    R(6) = gm_u32(POL_PTMF + 136);
    R(0) = gm_u32(POL_PTMF + 140);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A88174u, hle___ct__12dStateBase_cFPCc);
    R(3) = POL_BSS_9FF0;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A884E0;
    R(11) = gm_u32(sp + 184);
    R(5) = POL_BSS_9FE0;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(POL_BSS_9FF0, R(30));
    gm_set_u32(POL_BSS_9FFC, R(27));
    gm_set_u32(POL_BSS_A000, R(12));
    gm_set_u32(POL_BSS_A004, R(11));
    gm_set_u32(POL_BSS_A008, R(10));
    gm_set_u32(POL_BSS_A00C, R(9));
    gm_set_u32(POL_BSS_A010, R(8));
    gm_set_u32(POL_BSS_A014, R(7));
    gm_set_u32(POL_BSS_A018, R(6));
    gm_set_u32(POL_BSS_A01C, R(0));
    BL(0x80A881D0u, __register_global_object_809A2E40);
    R(3) = POL_PTMF + 144;
    R(6) = POL_PTMF + 156;
    R(5) = POL_PTMF + 168;
    NV_R(27, gm_u32(POL_PTMF + 144));
    R(12) = gm_u32(POL_PTMF + 148);
    R(4) = POL_STR_UPSWING;
    R(11) = gm_u32(POL_PTMF + 152);
    R(3) = POL_BSS_A030;
    R(10) = gm_u32(POL_PTMF + 156);
    R(9) = gm_u32(POL_PTMF + 160);
    R(8) = gm_u32(POL_PTMF + 164);
    R(7) = gm_u32(POL_PTMF + 168);
    R(6) = gm_u32(POL_PTMF + 172);
    R(0) = gm_u32(POL_PTMF + 176);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A88230u, hle___ct__12dStateBase_cFPCc);
    R(3) = POL_BSS_A030;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A884E0;
    R(11) = gm_u32(sp + 148);
    R(5) = POL_BSS_A020;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(POL_BSS_A030, R(30));
    gm_set_u32(POL_BSS_A03C, R(27));
    gm_set_u32(POL_BSS_A040, R(12));
    gm_set_u32(POL_BSS_A044, R(11));
    gm_set_u32(POL_BSS_A048, R(10));
    gm_set_u32(POL_BSS_A04C, R(9));
    gm_set_u32(POL_BSS_A050, R(8));
    gm_set_u32(POL_BSS_A054, R(7));
    gm_set_u32(POL_BSS_A058, R(6));
    gm_set_u32(POL_BSS_A05C, R(0));
    BL(0x80A8828Cu, __register_global_object_809A2E40);
    R(3) = POL_PTMF + 180;
    R(6) = POL_PTMF + 192;
    R(5) = POL_PTMF + 204;
    NV_R(27, gm_u32(POL_PTMF + 180));
    R(12) = gm_u32(POL_PTMF + 184);
    R(4) = POL_STR_BLOCKUPWAIT;
    R(11) = gm_u32(POL_PTMF + 188);
    R(3) = POL_BSS_A070;
    R(10) = gm_u32(POL_PTMF + 192);
    R(9) = gm_u32(POL_PTMF + 196);
    R(8) = gm_u32(POL_PTMF + 200);
    R(7) = gm_u32(POL_PTMF + 204);
    R(6) = gm_u32(POL_PTMF + 208);
    R(0) = gm_u32(POL_PTMF + 212);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A882ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = POL_BSS_A070;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A884E0;
    R(11) = gm_u32(sp + 112);
    R(5) = POL_BSS_A060;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(POL_BSS_A070, R(30));
    gm_set_u32(POL_BSS_A07C, R(27));
    gm_set_u32(POL_BSS_A080, R(12));
    gm_set_u32(POL_BSS_A084, R(11));
    gm_set_u32(POL_BSS_A088, R(10));
    gm_set_u32(POL_BSS_A08C, R(9));
    gm_set_u32(POL_BSS_A090, R(8));
    gm_set_u32(POL_BSS_A094, R(7));
    gm_set_u32(POL_BSS_A098, R(6));
    gm_set_u32(POL_BSS_A09C, R(0));
    BL(0x80A88348u, __register_global_object_809A2E40);
    R(3) = POL_PTMF + 216;
    R(6) = POL_PTMF + 228;
    R(5) = POL_PTMF + 240;
    NV_R(27, gm_u32(POL_PTMF + 216));
    R(12) = gm_u32(POL_PTMF + 220);
    R(4) = POL_STR_UPWAIT;
    R(11) = gm_u32(POL_PTMF + 224);
    R(3) = POL_BSS_A0B0;
    R(10) = gm_u32(POL_PTMF + 228);
    R(9) = gm_u32(POL_PTMF + 232);
    R(8) = gm_u32(POL_PTMF + 236);
    R(7) = gm_u32(POL_PTMF + 240);
    R(6) = gm_u32(POL_PTMF + 244);
    R(0) = gm_u32(POL_PTMF + 248);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A883A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = POL_BSS_A0B0;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A884E0;
    R(11) = gm_u32(sp + 76);
    R(5) = POL_BSS_A0A0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(POL_BSS_A0B0, R(30));
    gm_set_u32(POL_BSS_A0BC, R(27));
    gm_set_u32(POL_BSS_A0C0, R(12));
    gm_set_u32(POL_BSS_A0C4, R(11));
    gm_set_u32(POL_BSS_A0C8, R(10));
    gm_set_u32(POL_BSS_A0CC, R(9));
    gm_set_u32(POL_BSS_A0D0, R(8));
    gm_set_u32(POL_BSS_A0D4, R(7));
    gm_set_u32(POL_BSS_A0D8, R(6));
    gm_set_u32(POL_BSS_A0DC, R(0));
    BL(0x80A88404u, __register_global_object_809A2E40);
    R(3) = POL_PTMF + 252;
    R(6) = POL_PTMF + 264;
    R(5) = POL_PTMF + 276;
    NV_R(27, gm_u32(POL_PTMF + 252));
    R(12) = gm_u32(POL_PTMF + 256);
    R(4) = POL_STR_SEARCHMOVE;
    R(11) = gm_u32(POL_PTMF + 260);
    R(3) = POL_BSS_A0F0;
    R(10) = gm_u32(POL_PTMF + 264);
    R(9) = gm_u32(POL_PTMF + 268);
    R(8) = gm_u32(POL_PTMF + 272);
    R(7) = gm_u32(POL_PTMF + 276);
    R(6) = gm_u32(POL_PTMF + 280);
    R(0) = gm_u32(POL_PTMF + 284);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A88464u, hle___ct__12dStateBase_cFPCc);
    R(3) = POL_BSS_A0F0;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A884E0;
    R(10) = gm_u32(sp + 20);
    R(5) = POL_BSS_A0E0;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(POL_BSS_A0F0, R(30));
    gm_set_u32(POL_BSS_A0FC, R(29));
    gm_set_u32(POL_BSS_A100, R(12));
    gm_set_u32(POL_BSS_A104, R(11));
    gm_set_u32(POL_BSS_A108, R(10));
    gm_set_u32(POL_BSS_A10C, R(9));
    gm_set_u32(POL_BSS_A110, R(8));
    gm_set_u32(POL_BSS_A114, R(7));
    gm_set_u32(POL_BSS_A118, R(6));
    gm_set_u32(POL_BSS_A11C, R(0));
    BL(0x80A884C0u, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* ================================================================== daEnPuku_c (pk, linked 0x80A88660-0x80A8D5EF) */

/* 0x80A88660: the profile's build (EN_PUKUPUKU): new daEnPuku_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, puku_build_88660: build function of daEnPuku_c: allocates 3784 bytes, dEn_c's constructor, the vtable 0x80B036C0, heap allocator +1316, model +1348, anim +1412, the anmTexPat_c +1472 with its allocator +1484, +1344 / +1468 / +1512 cleared; returns the object or 0) */
static void pk_build(GM_CTX) {
    I2_FN(0x80A88660u);
    R(3) = 3784;
    BL(0x80A88680u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A88690u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = PK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A886A4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A886B4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A886C0u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = PK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A886ECu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A88720: the profile's build (EN_MIDDLE_PUKU): new daEnPuku_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, puku_build2_88720: a second build function of daEnPuku_c, identical to 0x80A88660 constants included: 3784 bytes, the same members and vtable 0x80B036C0) */
static void pk_buildMiddle(GM_CTX) {
    I2_FN(0x80A88720u);
    R(3) = 3784;
    BL(0x80A88740u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A88750u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = PK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A88764u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A88774u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A88780u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = PK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A887ACu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A887E0: the profile's build (EN_PUKUCOIN): new daEnPuku_c (the unit's one class), its constructor inlined */
static void pk_buildCoin(GM_CTX) {
    I2_FN(0x80A887E0u);
    R(3) = 3784;
    BL(0x80A88800u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A88810u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = PK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A88824u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A88834u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A88840u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = PK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A8886Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A888A0: the profile's build (EN_TOGEPUKU): new daEnPuku_c (the unit's one class), its constructor inlined */
static void pk_buildToge(GM_CTX) {
    I2_FN(0x80A888A0u);
    R(3) = 3784;
    BL(0x80A888C0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A888D0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = PK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A888E4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A888F4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A88900u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = PK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A8892Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A88960: create (vtable + 0x8) - (gm_en_enemies.c, puku_create_88960: daEnPuku_c create: settings into +3688 (mode, bits 0-3), +3692, +3708..+3724; type +3716 by profile (0xA1 = 1; 0xA0 = 2, returning 2 when fn_3_E7DA0 refuses; others 0); model setup (fn_3_E7380 or fn_3_E7230), scale and collider +328, the 256-point trail +1580 / +2604 filled with the position, the 5-entry tables +1516.., the visible box, direction, rot.y and fn_3_E70B0; the first state by mode (Swim 0x80B1A130, SrcSwim, ReverseSrcSwim, LrSwim, WaterWait); the texture-pattern frame +3742 unless type 2; returns 1) */
static void pk_create(GM_CTX) {
    I2_FN(0x80A88960u);
    gptr sp = gm_frame_sp;
    int skip_80A88C6C = 0;
    int skip_80A88C90 = 0;
    int skip_80A88CC4 = 0;
    int skip_80A88CE4 = 0;
    int skip_80A88DDC = 0;
    int skip_80A88F44 = 0;
    R(9) = gm_u16(R(3) + FB_PROF_NAME);
    NV_R(30, 0x80B20000u);
    NV_R(29, gm_u32(R(3) + 4));
    NV_R(31, 0x80AD0000u);
    cr_cmp_u(ctx, 0, R(9), 0xA1u);
    R(0) = 0;
    NV_R(27, R(29) & 0xFu);
    R(8) = rotl32(R(29), 20) & 0xFu;
    R(7) = rotl32(R(29), 4) & 0x1u;
    R(6) = rotl32(R(29), 3) & 0x1u;
    R(5) = rotl32(R(29), 8) & 0xFu;
    R(4) = rotl32(R(29), 2) & 0x1u;
    gm_set_u32(R(3) + 3688, R(27));
    NV_R(28, R(3));
    NV_R(30, PK_BSS_A120);
    NV_R(31, PK_RO_3B90);
    gm_set_u32(R(3) + 3692, R(8));
    gm_set_u32(R(3) + 3708, R(7));
    gm_set_u32(R(3) + 3712, R(6));
    gm_set_u8(R(3) + 3724, R(5));
    gm_set_u32(R(3) + 3720, R(4));
    gm_set_u32(R(3) + 3716, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, PK_RO_3CB8);
        R(0) = 1;
        LFS(0, PK_RO_3CBC);
        gm_set_u32(R(3) + 3716, R(0));
        STFS(R(3) + 208, 1);
        STFS(R(3) + 212, 0);
        STFS(R(3) + 216, 1);
    } else {
        cr_cmp_u(ctx, 0, R(9), 0xA0u);
        if (CR_BIT(ctx, 2)) {
            R(4) = D_80429D18;
            R(4) = gm_u8(D_80429D19);
            BL(0x80A88A08u, hle_fn_3_E7DA0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 2;
                R(11) = sp + 64;
                return;
            }
            LFS(1, PK_RO_3CB8);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            LFS(0, PK_RO_3CC0);
            R(0) = 2;
            gm_set_u32(R(28) + 3716, R(0));
            STFS(R(28) + 208, 1);
            STFS(R(28) + 212, 0);
            STFS(R(28) + 216, 1);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u32(R(28) + 3688, R(0));
            } else {
                R(0) = 3;
                gm_set_u32(R(28) + 3688, R(0));
            }
            R(3) = R(28) + 1156;
            R(4) = 2;
            R(5) = 0;
            R(6) = 5;
            BL(0x80A88A64u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
        } else {
            LFS(1, PK_RO_3CB8);
            cr_cmp_u(ctx, 0, R(9), 0x9Fu);
            LFS(0, PK_RO_3CC0);
            STFS(R(3) + 208, 1);
            STFS(R(3) + 212, 0);
            STFS(R(3) + 216, 1);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 5;
                    gm_set_u32(R(3) + 3688, R(0));
                } else {
                    R(0) = 4;
                    gm_set_u32(R(3) + 3688, R(0));
                }
            }
        }
    }
    R(0) = gm_u32(R(28) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80A88AB4u, hle_fn_3_E7380);
    } else {
        R(3) = R(28);
        BL(0x80A88AC0u, hle_fn_3_E7230);
    }
    R(0) = gm_u32(R(28) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(0, PK_RO_3CC4);
        R(4) = R(28);
        STFS(R(28) + AC_SCALE_X, 0);
        R(3) = R(28) + 328;
        R(5) = PK_RO_3C88;
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
        BL(0x80A88AECu, hle_ActivePhysics_InitWithStruct);
    } else {
        LFS(0, PK_RO_3CC8);
        R(4) = R(28);
        STFS(R(28) + AC_SCALE_X, 0);
        R(3) = R(28) + 328;
        R(5) = PK_RO_3C64;
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
        BL(0x80A88B10u, hle_ActivePhysics_InitWithStruct);
    }
    R(3) = R(28) + 328;
    BL(0x80A88B18u, hle_ActivePhysics_AddToList);
    LFS(0, R(28) + AC_POS_Y);
    R(0) = 32;
    STFS(R(28) + 1572, 0);
    R(9) = 0;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = rotl32(R(4), 2) & 0x3FFFCu;
        LFS(0, R(28) + AC_POS_X);
        R(3) = R(28) + R(0);
        R(4) = R(4) + 8;
        STFS(R(3) + 1580, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2604, 0);
        LFS(0, R(28) + AC_POS_X);
        STFS(R(3) + 1584, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2608, 0);
        LFS(0, R(28) + AC_POS_X);
        STFS(R(3) + 1588, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2612, 0);
        LFS(0, R(28) + AC_POS_X);
        STFS(R(3) + 1592, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2616, 0);
        LFS(0, R(28) + AC_POS_X);
        STFS(R(3) + 1596, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2620, 0);
        LFS(0, R(28) + AC_POS_X);
        STFS(R(3) + 1600, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2624, 0);
        LFS(0, R(28) + AC_POS_X);
        STFS(R(3) + 1604, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2628, 0);
        LFS(0, R(28) + AC_POS_X);
        STFS(R(3) + 1608, 0);
        LFS(0, R(28) + AC_POS_Y);
        STFS(R(3) + 2632, 0);
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = 5;
    R(5) = PK_RO_3CAC;
    LFS(2, PK_RO_3CB8);
    R(8) = 0;
    LFS(0, PK_RO_3CD0);
    R(6) = 0;
    LFS(1, PK_RO_3CCC);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = rotl32(R(8), 2) & 0x3FFFCu;
        R(4) = rotl32(R(8), 1) & 0x1FFFEu;
        R(7) = R(28) + R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(9), 0);
        gm_set_u32(R(7) + 1516, R(6));
        R(3) = R(28) + R(4);
        R(4) = gm_u16(R(5) + R(4));
        R(0) = R(8) & 0xFFFFu;
        gm_set_u16(R(3) + 3728, R(4));
        R(3) = R(28) + R(0);
        STFS(R(7) + 3628, 2);
        gm_set_u8(R(3) + 3752, R(9));
        if (!CR_BIT(ctx, 2)) {
            STFS(R(7) + 3648, 1);
        } else {
            STFS(R(7) + 3648, 0);
        }
        R(9) = R(9) ^ 0x1u;
        R(8) = R(8) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(28) + 3708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 3720);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A88C6C = 1;
    }
    if (!skip_80A88C6C) {
        R(3) = PK_RO_3C48;
        LFS(3, PK_RO_3C48);
        LFS(2, PK_RO_3C4C);
        LFS(0, PK_RO_3C54);
        LFS(1, PK_RO_3C50);
        STFS(R(28) + 800, 3);
        STFS(R(28) + 804, 2);
        STFS(R(28) + 792, 1);
        STFS(R(28) + 796, 0);
        skip_80A88C90 = 1;
    }
    if (!skip_80A88C90) {
        R(3) = PK_RO_3C38;
        LFS(3, PK_RO_3C38);
        LFS(2, PK_RO_3C3C);
        LFS(0, PK_RO_3C44);
        LFS(1, PK_RO_3C40);
        STFS(R(28) + 800, 3);
        STFS(R(28) + 804, 2);
        STFS(R(28) + 792, 1);
        STFS(R(28) + 796, 0);
    }
    R(4) = gm_u32(R(28) + 3688);
    R(3) = 1;
    gm_set_u8(R(28) + 1117, R(3));
    cr_cmp_u(ctx, 0, R(4), 0x6u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(4), 0x7u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) - 3;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 1)) skip_80A88CC4 = 1;
        }
    }
    if (!skip_80A88CC4) {
        R(0) = rotl32(R(29), 1) & 0x1u;
        gm_set_u8(R(28) + 840, R(0));
        skip_80A88CE4 = 1;
    }
    if (!skip_80A88CE4) {
        R(0) = rotl32(R(29), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u8(R(28) + 840, R(3));
        } else {
            R(3) = R(28);
            R(4) = R(28) + 172;
            BL(0x80A88CE0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            gm_set_u8(R(28) + 840, R(3));
        }
    }
    R(0) = gm_u8(R(28) + 840);
    R(5) = PK_RO_3BF0;
    gm_set_u8(R(28) + 3761, R(0));
    R(3) = R(28);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = 0;
    R(0) = (uint32_t)gm_s16(R(5) + R(0));
    gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
    BL(0x80A88D08u, hle_fn_3_E70B0);
    R(0) = gm_u32(R(28) + 3688);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = PK_BSS_A130;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A88D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x8u);
            if (!CR_BIT(ctx, 2)) skip_80A88DDC = 1;
        }
        if (!skip_80A88DDC) {
            R(0) = gm_u32(R(28) + 3688);
            R(4) = 1;
            R(3) = 0;
            gm_set_u16(R(28) + 3742, R(4));
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            gm_set_u32(R(28) + 3692, R(3));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(28) + 840);
                R(4) = PK_RO_3BF8;
                LFS(0, PK_RO_3CB8);
                R(3) = R(28);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                STFS(R(28) + AC_SPEED_Y, 0);
                LFS(1, R(4) + R(0));
                R(4) = PK_BSS_A170;
                STFS(R(28) + AC_SPEED_X, 1);
                STFS(R(28) + AC_SPEED_Z, 0);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A88D94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A88F44 = 1;
            }
            if (!skip_80A88F44) {
                R(0) = gm_u8(R(28) + 840);
                R(4) = 2;
                LFS(0, PK_RO_3CB8);
                R(3) = PK_RO_3C28;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u16(R(28) + 3742, R(4));
                LFS(1, R(3) + R(0));
                R(3) = R(28);
                STFS(R(28) + AC_SPEED_X, 1);
                R(4) = PK_BSS_A230;
                STFS(R(28) + AC_SPEED_Y, 0);
                STFS(R(28) + AC_SPEED_Z, 0);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A88DD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A88F44 = 1;
            }
        }
        if (!skip_80A88F44) {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(3) = rotl32(R(29), 16) & 0xFu;
                R(0) = 0x43300000u;
                R(5) = R(3) + 1;
                gm_set_u32(sp + 20, R(5));
                LFS(0, R(28) + AC_POS_X);
                R(3) = R(28);
                gm_set_u32(sp + 16, R(0));
                R(4) = PK_BSS_A2F0;
                { uint32_t ea_ = PK_RO_3CD8; FU(4) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
                gm_set_u32(sp + 28, R(5));
                FS(3, F(1) - F(4));
                LFS(2, PK_RO_3CD4);
                gm_set_u32(sp + 24, R(0));
                { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
                FU(3) = FU(3) ^ 0x8000000000000000ull;
                STFS(R(28) + 1568, 0);
                FS(0, F(1) - F(4));
                FS(1, F(2) * F(3));
                FS(0, F(2) * F(0));
                STFS(R(28) + 1560, 1);
                STFS(R(28) + 1564, 0);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A88E4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(28) + 840);
                    R(4) = 5;
                    LFS(0, PK_RO_3CB8);
                    R(5) = 1;
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = PK_RO_3BF8;
                    LFS(1, R(3) + R(0));
                    R(3) = R(28);
                    gm_set_u8(R(28) + 3757, R(4));
                    R(4) = PK_BSS_A130;
                    gm_set_u8(R(28) + 3751, R(5));
                    STFS(R(28) + AC_SPEED_X, 1);
                    STFS(R(28) + AC_SPEED_Y, 0);
                    STFS(R(28) + AC_SPEED_Z, 0);
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A88EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0x5u);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        R(0) = 5;
                        gm_set_u8(R(28) + 3751, R(3));
                        R(3) = R(28);
                        R(4) = PK_BSS_A270;
                        gm_set_u8(R(28) + 3757, R(0));
                        R(12) = gm_u32(R(28) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A88ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x7u);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(28) + 840);
                            R(4) = 1;
                            LFS(0, PK_RO_3CB8);
                            R(5) = 0;
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(3) = PK_RO_3BF8;
                            LFS(1, R(3) + R(0));
                            R(3) = R(28);
                            gm_set_u16(R(28) + 3742, R(4));
                            R(4) = PK_BSS_A170;
                            gm_set_u32(R(28) + 3692, R(5));
                            STFS(R(28) + AC_SPEED_X, 1);
                            STFS(R(28) + AC_SPEED_Y, 0);
                            STFS(R(28) + AC_SPEED_Z, 0);
                            R(12) = gm_u32(R(28) + FB_VTABLE);
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A88F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            R(12) = gm_u32(R(28) + FB_VTABLE);
                            R(3) = R(28);
                            R(4) = PK_BSS_A130;
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A88F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                }
            }
        }
    }
    R(0) = gm_u32(R(28) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 1468);
        R(3) = R(28) + 1472;
        gm_set_u32(sp + 8, R(0));
        R(4) = R(28) + 1348;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 1;
        BL(0x80A88F70u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(28) + 1348);
        R(3) = R(28) + 1348;
        R(4) = R(28) + 1472;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A88F88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u16(R(28) + 3742);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 28, R(3));
        R(3) = R(28) + 1472;
        { uint32_t ea_ = PK_RO_3CD8; FU(1) = ld64(base, ea_); }
        R(4) = 0;
        gm_set_u32(sp + 24, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(1, F(0) - F(1));
        BL(0x80A88FB0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, PK_RO_3CB8);
        R(3) = R(28) + 1472;
        R(4) = 0;
        BL(0x80A88FC0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80A88FE0: execute (vtable + 0x20) - (gm_en_enemies.c, puku_execute_88fe0: daEnPuku_c execute: runs the state manager +916 (vfunc +16), fn_3_E7630, fn_3_E7530, the model matrix fn_3_E62E0; when checkZoneBoundaries(0) says so and the mode +3688 is 4 or 5, fn_3_E75C0; the s16 +3744 cleared; returns 1) */
static void pk_execute(GM_CTX) {
    I2_FN(0x80A88FE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A89008u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A89010u, hle_fn_3_E7630);
    R(3) = R(31);
    BL(0x80A89018u, hle_fn_3_E7530);
    R(3) = R(31);
    BL(0x80A89020u, hle_fn_3_E62E0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A8902Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 3688);
        R(0) = R(3) - 4;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(31);
            BL(0x80A8904Cu, hle_fn_3_E75C0);
        }
    }
    R(0) = 0;
    gm_set_u16(R(31) + 3744, R(0));
    R(3) = 1;
}

/* 0x80A89070: draw (vtable + 0x2C) - (gm_en_enemies.c, puku_draw_89070: daEnPuku_c draw: the model +1348 vfunc +20; returns 1) */
static void pk_draw(GM_CTX) {
    I2_FN(0x80A89070u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8908Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A890A0: doDelete (vtable + 0x14) - (gm_en_enemies.c, puku_ret1_890a0: daEnPuku_c slot +20 (doDelete): returns 1) */
static void pk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A890B0: (gm_en_enemies.c, puku_calc_model_890b0: daEnPuku_c model matrix: the position through fn_80064AF0, the matrix +124 = translation, rotation Y, then rotation X about a point offset by the float +3668, rotation Z; given to the model +1348 with the scale +1124..+1132, calcWorld, fn_8016A0F0(2, 1); the translation of node 3 kept at +1548..+1556) */
static void pk_calcModel(GM_CTX) {
    I2_FN(0x80A890B0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(30, R(3));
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
    BL(0x80A89108u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A8911Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A89130u, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 3668);
    LFS(1, PK_RO_3CB8);
    R(3) = sp + 104;
    FU(3) = FU(1);
    BL(0x80A89148u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80A89158u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A8916Cu, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(30) + 3668);
    R(3) = sp + 56;
    LFS(1, PK_RO_3CB8);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x80A89184u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80A89194u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A891A8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80A891B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1348;
    LFS(1, R(30) + 1128);
    R(4) = sp + 28;
    LFS(0, R(30) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A891D8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80A891E4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1348;
    R(4) = 2;
    R(5) = 1;
    BL(0x80A891F4u, hle_fn_8016A0F0);
    R(3) = R(30) + 1348;
    R(5) = sp + 152;
    R(4) = 3;
    BL(0x80A89204u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 196);
    LFS(1, sp + 180);
    LFS(0, sp + 164);
    STFS(R(30) + 1548, 0);
    STFS(R(30) + 1552, 1);
    STFS(R(30) + 1556, 2);
}

/* 0x80A89240: (gm_en_enemies.c, puku_bubble_timer_89240: daEnPuku_c: counts +3680 down; when it is 0 it is reset to 64 and fn_80078470 is called on dBg_c::m_bg_p with 2 for type +3716 = 1 (else 1), 1 and the point +1548/+1552; a tail call) */
static void pk_bubbleTimer(GM_CTX) {
    R(4) = gm_u32(R(3) + 3680);
    R(5) = R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3680, R(0));
    }
    R(0) = gm_u32(R(3) + 3680);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u32(R(3) + 3716);
    R(4) = 64;
    gm_set_u32(R(3) + 3680, R(4));
    R(4) = 1;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 2;
    }
    R(3) = 0x80430000u;
    LFS(1, R(5) + 1548);
    LFS(2, R(5) + 1552);
    R(5) = 1;
    R(3) = gm_u32(D_80429DD0);
    fn_80078470(ctx, base); return;
}

/* 0x80A89298: (by use) no calls */
static void pk_f9298(GM_CTX) {
}

/* 0x80A892A0: (by use) no calls */
static void pk_f92A0(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(5) = gm_u32(D_80429DD0);
    LFS(0, PK_RO_3CD4);
    R(4) = R(5) + 0x90000u;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(4) - 316);
    FS(0, F(2) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + AC_POS_Y, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A892E0: (by use) no calls */
static void pk_f92E0(GM_CTX) {
    cr_cmp_u(ctx, 0, R(4), R(6));
    R(3) = 0;
    if (!CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(5), R(7));
    if (!CR_BIT(ctx, 2)) return;
    R(3) = 1;
}

/* 0x80A89300: Normal_VsPlHitCheck (vtable + 0xF8) */
static void pk_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A89300u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A89340u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(28);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A89364u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 4);
            R(4) = gm_u32(R(29) + 4);
            LFS(1, R(3) + AC_POS_X);
            LFS(0, R(3) + 208);
            LFS(3, R(4) + AC_POS_X);
            LFS(2, R(4) + 208);
            FS(1, F(1) + F(0));
            FS(2, F(3) + F(2));
            BL(0x80A89390u, hle_fn_80064A30);
            R(4) = 0x80AD0000u;
            R(0) = rotl32(R(3), 1) & 0x1FEu;
            R(4) = PK_RO_3BF0;
            R(0) = (uint32_t)gm_s16(R(4) + R(0));
            gm_set_u16(R(28) + 3748, R(0));
        }
    }
}

/* 0x80A893D0: Normal_VsEnHitCheck (vtable + 0xF4) */
static void pk_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A893D0u);
    gptr sp = gm_frame_sp;
    R(12) = gm_u32(R(3) + 916);
    NV_R(29, 0x80AD0000u);
    NV_R(21, R(3));
    NV_R(22, R(4));
    R(12) = gm_u32(R(12) + 40);
    NV_R(23, R(5));
    NV_R(29, PK_RO_3B90);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A8940Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358104;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A89424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(23) + 4);
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A89448u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = gm_u8(R(21) + 840);
        R(6) = PK_RO_3BF8;
        R(4) = gm_u8(R(3) + 0);
        R(3) = R(21);
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        LFS(2, PK_RO_3CBC);
        LFS(1, R(6) + R(0));
        LFS(3, PK_RO_3CE8);
        LFS(4, PK_RO_3CEC);
        BL(0x80A89470u, hle_fn_3_E6790);
    } else {
        NV_R(28, gm_u32(R(22) + 4));
        NV_R(27, PK_RO_3CE0);
        R(3) = gm_u32(R(23) + 4);
        NV_R(25, 0);
        NV_R(30, gm_u16(R(28) + FB_PROF_NAME));
        NV_R(24, 0);
        NV_R(31, gm_u16(R(3) + FB_PROF_NAME));
        for (;;) {
            NV_R(26, PK_RO_3CE0);
            NV_R(23, 0);
            for (;;) {
                R(6) = gm_u16(R(27) + 0);
                R(3) = R(21);
                R(7) = gm_u16(R(26) + 0);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x80A894B0u, hle_fn_3_E6510);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(25, 1);
                    break;
                }
                NV_R(23, R(23) + 1);
                NV_R(26, R(26) + 2);
                cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            if (!CR_BIT(ctx, 2)) break;
            NV_R(24, R(24) + 1);
            NV_R(27, R(27) + 2);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(2, R(22) + 92);
            LFS(3, R(22) + 124);
            FU(1) = FU(2) & ~0x8000000000000000ull;
            FU(0) = FU(3) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            F(0) = frsp(F(0));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, PK_RO_3CF0);
                LFS(0, R(28) + AC_POS_X);
                FS(1, F(1) * F(2));
                FS(0, F(0) + F(1));
                STFS(R(28) + AC_POS_X, 0);
            } else {
                LFS(1, PK_RO_3CF0);
                LFS(0, R(28) + AC_POS_Y);
                FS(1, F(1) * F(3));
                FS(0, F(0) + F(1));
                STFS(R(28) + AC_POS_Y, 0);
            }
        }
    }
    R(11) = sp + 64;
}

/* 0x80A89560: (by use) no calls */
static void pk_f9560(GM_CTX) {
    GM_FN(0x80A89560u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    F(6) = frsp(F(2));
    R(0) = 1;
    F(7) = frsp(F(1));
    { uint32_t ea_ = PK_RO_3CF8; R(31) = gm_u32(ea_); R(6) = ea_; }
    F(5) = frsp(F(3));
    R(9) = gm_u32(R(6) + 16);
    F(0) = frsp(F(4));
    R(8) = gm_u32(R(6) + 20);
    R(7) = gm_u32(R(6) + 24);
    R(12) = gm_u32(R(6) + 4);
    R(11) = gm_u32(R(6) + 8);
    R(10) = gm_u32(R(6) + 12);
    R(6) = gm_u32(R(6) + 28);
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 8, R(31));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u8(R(3) + 1074, R(0));
    STFS(R(3) + 1044, 7);
    STFS(R(3) + 1048, 6);
    STFS(R(3) + 1052, 5);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(9));
    gm_set_u32(R(3) + 1064, R(8));
    gm_set_u32(R(3) + 1068, R(7));
    gm_set_u8(R(3) + 1072, R(5));
    gm_set_u8(R(3) + 1073, R(4));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    STFS(sp + 20, 4);
    gm_set_u8(sp + 36, R(5));
    gm_set_u8(sp + 37, R(4));
}

/* 0x80A89610: kill (vtable + 0x64) (dEn_c's slot: kill) */
static void pk_kill(GM_CTX) {
    I2_FN(0x80A89610u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(30) + 172;
    BL(0x80A8963Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A89650u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = R(30) + 328;
    BL(0x80A89658u, hle_removeFromList__13ActivePhysicsFv);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8966Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 1112);
    R(8) = 0x80AD0000u;
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(8) = PK_RO_3BF8;
    R(4) = gm_u8(R(3) + 0);
    LFS(4, D_8042C1B8);
    R(3) = R(30);
    LFS(1, R(8) + R(0));
    LFS(2, D_8042C1BC);
    LFS(3, D_8042C1C0);
    R(5) = gm_u8(R(30) + 840);
    BL(0x80A896A8u, hle_fn_3_E6790);
}

/* 0x80A896C0: hitCallback_Star (vtable + 0x100) */
static void pk_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A896C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, gm_u32(R(5) + 4));
    NV_R(24, 0x80AD0000u);
    LFS(1, R(3) + AC_POS_X);
    NV_R(28, R(3));
    LFS(0, R(3) + 208);
    NV_R(25, R(4));
    LFS(3, R(31) + AC_POS_X);
    NV_R(29, R(5));
    LFS(2, R(31) + 208);
    FS(1, F(1) + F(0));
    NV_R(24, PK_RO_3B90);
    FS(2, F(3) + F(2));
    BL(0x80A89708u, hle_fn_80064A30);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A89720u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(25) + 148);
    R(3) = R(28);
    LFS(2, R(25) + 144);
    R(4) = sp + 16;
    LFS(0, PK_RO_3D38);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A8974Cu, hle_fn_800954D0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A89760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (uint32_t)(int8_t)R(3);
    R(3) = R(31);
    R(5) = 0;
    BL(0x80A89770u, hle_fn_80065B80);
    R(8) = PK_RO_3D18;
    NV_R(25, gm_u32(PK_RO_3D18));
    NV_R(26, gm_u32(PK_RO_3D1C));
    R(6) = 0x80430000u;
    NV_R(27, gm_u32(PK_RO_3D20));
    R(5) = 0x80430000u;
    R(12) = gm_u32(PK_RO_3D24);
    R(4) = 0x80430000u;
    R(11) = gm_u32(PK_RO_3D28);
    R(0) = rotl32(R(30), 2) & 0x3FCu;
    R(7) = PK_RO_3BF8;
    R(10) = gm_u32(PK_RO_3D2C);
    R(9) = gm_u32(PK_RO_3D30);
    R(3) = R(31);
    R(8) = gm_u32(PK_RO_3D34);
    gm_set_u32(sp + 32, R(25));
    LFS(3, R(7) + R(0));
    gm_set_u32(sp + 36, R(26));
    LFS(2, D_8042C1BC);
    gm_set_u32(sp + 40, R(27));
    LFS(1, D_8042C1C0);
    gm_set_u32(sp + 44, R(12));
    LFS(0, D_8042C1B8);
    gm_set_u32(sp + 48, R(11));
    gm_set_u32(sp + 52, R(10));
    gm_set_u32(sp + 56, R(9));
    gm_set_u32(sp + 60, R(8));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    BL(0x80A897F0u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    gm_set_u32(sp + 52, R(3));
    R(3) = gm_u32(R(29) + 4);
    gm_set_u8(sp + 60, R(30));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8980Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = gm_u8(R(3) + 0);
    R(7) = 1;
    LFS(2, sp + 36);
    R(0) = R(30) & 0xFFu;
    LFS(3, sp + 32);
    LFS(1, sp + 40);
    R(3) = 1;
    LFS(0, sp + 44);
    R(6) = gm_u32(sp + 48);
    R(5) = gm_u32(sp + 52);
    R(4) = gm_u32(sp + 56);
    gm_set_u8(R(28) + 1074, R(7));
    STFS(R(28) + 1044, 3);
    STFS(R(28) + 1048, 2);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(6));
    gm_set_u32(R(28) + 1064, R(5));
    gm_set_u32(R(28) + 1068, R(4));
    gm_set_u8(R(28) + 1072, R(0));
    gm_set_u8(R(28) + 1073, R(8));
    gm_set_u8(sp + 61, R(8));
    R(11) = sp + 96;
}

/* 0x80A89880: hitCallback_Shell (vtable + 0x12C) */
static void pk_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A89880u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    NV_R(27, R(3));
    NV_R(26, R(4));
    NV_R(25, R(5));
    NV_R(31, PK_RO_3B90);
    R(3) = R(3) + 328;
    BL(0x80A898B0u, hle_removeFromList__13ActivePhysicsFv);
    NV_R(25, gm_u32(R(25) + 4));
    LFS(0, PK_RO_3CB8);
    LFS(1, R(25) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(25) + FB_VTABLE);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 108);
    R(0) = cntlzw(R(0));
    NV_R(30, rotl32(R(0), 27) & 0xFFu);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A898E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, gm_u8(R(3) + 0));
    R(3) = R(27);
    LFS(1, R(26) + 148);
    R(4) = sp + 24;
    LFS(2, R(26) + 144);
    LFS(0, PK_RO_3D38);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80A89918u, hle_fn_800954D0);
    cr_cmp_u(ctx, 0, R(29), 0x3u);
    NV_R(28, -1);
    if (!CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(25) + 308);
        R(3) = R(25);
        R(5) = 0;
        BL(0x80A89934u, hle_fn_80065B80);
        R(3) = gm_u32(R(25) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(25) + 308, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 8;
            gm_set_u32(R(25) + 308, R(0));
        }
        R(4) = gm_u32(R(25) + 308);
        R(3) = R(27) + 1296;
        BL(0x80A8995Cu, getComboScore__10dEnCombo_cFi_8009F710);
        NV_R(28, R(3));
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(25, gm_u32(D_80429D5C));
        R(4) = R(27) + 172;
        BL(0x80A89978u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(25);
        R(5) = sp + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x80A8998Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = PK_RO_3D40;
    R(6) = 0x80430000u;
    R(10) = gm_u32(PK_RO_3D50);
    R(5) = 0x80430000u;
    R(9) = gm_u32(PK_RO_3D58);
    R(4) = 0x80430000u;
    NV_R(25, gm_u32(PK_RO_3D40));
    R(0) = 1;
    NV_R(26, gm_u32(PK_RO_3D44));
    R(8) = rotl32(R(30), 2) & 0x3FCu;
    R(7) = PK_RO_3BF8;
    R(12) = gm_u32(PK_RO_3D48);
    R(11) = gm_u32(PK_RO_3D4C);
    R(3) = gm_u32(PK_RO_3D5C);
    gm_set_u32(sp + 68, R(3));
    R(3) = 1;
    LFS(3, R(7) + R(8));
    LFS(2, D_8042C1BC);
    LFS(1, D_8042C1C0);
    LFS(0, D_8042C1B8);
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 40, R(25));
    gm_set_u32(sp + 44, R(26));
    gm_set_u32(sp + 48, R(12));
    gm_set_u8(R(27) + 1074, R(0));
    STFS(R(27) + 1044, 3);
    STFS(R(27) + 1048, 2);
    STFS(R(27) + 1052, 1);
    STFS(R(27) + 1056, 0);
    gm_set_u32(R(27) + 1060, R(10));
    gm_set_u32(R(27) + 1064, R(28));
    gm_set_u32(R(27) + 1068, R(9));
    gm_set_u8(R(27) + 1072, R(30));
    gm_set_u8(R(27) + 1073, R(29));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 64, R(9));
    STFS(sp + 40, 3);
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    gm_set_u32(sp + 60, R(28));
    gm_set_u8(sp + 68, R(30));
    gm_set_u8(sp + 69, R(29));
    R(11) = sp + 112;
}

/* 0x80A89A50: hitCallback_Fire (vtable + 0x130) */
static void pk_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A89A50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    NV_R(28, R(5));
    BL(0x80A89A7Cu, hle_removeFromList__13ActivePhysicsFv);
    R(4) = gm_u32(R(28) + 4);
    R(3) = 0x80AD0000u;
    LFS(0, PK_RO_3CB8);
    LFS(1, R(4) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = 0x80430000u;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = gm_u32(D_80429D40);
    R(0) = cntlzw(R(0));
    R(4) = R(31) + 172;
    NV_R(29, rotl32(R(0), 27) & 0xFFu);
    R(6) = 1;
    R(5) = R(29) ^ 0x1u;
    R(7) = 0;
    BL(0x80A89AC0u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(3) = gm_u32(R(28) + 4);
    R(4) = 0x80430000u;
    NV_R(30, gm_u32(D_8042A050));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A89ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(1, D_8042CC88);
    LFS(2, D_8042CC8C);
    R(3) = R(30);
    R(4) = R(31);
    R(6) = (uint32_t)(int8_t)R(0);
    R(5) = 1;
    BL(0x80A89B04u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(31) + 172;
    BL(0x80A89B18u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A89B2Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = gm_u32(R(28) + 4);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A89B40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = 0x80AD0000u;
    R(7) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = 0x80430000u;
    R(4) = gm_u8(R(3) + 0);
    R(0) = rotl32(R(29), 2) & 0x3FCu;
    R(8) = PK_RO_3BF8;
    LFS(3, D_8042C1C0);
    LFS(2, D_8042C1BC);
    R(3) = R(31);
    LFS(1, R(8) + R(0));
    R(5) = R(29);
    LFS(4, D_8042C1B8);
    BL(0x80A89B78u, hle_fn_3_E6790);
    R(3) = 1;
}

/* 0x80A89BA0: vf8C (vtable + 0x8C) (dEn_c's slot: _vf8C) */
static void pk_vf8C(GM_CTX) {
    I2_FN(0x80A89BA0u);
    NV_R(31, R(3));
    BL(0x80A89BB8u, _vf8C__5dEn_cFPv_80097D30);
    R(4) = 0x80AD0000u;
    R(3) = 1;
    LFS(0, PK_RO_3CC0);
    STFS(R(31) + 3668, 0);
}

/* 0x80A89BE0: (by use) no calls */
static void pk_f9BE0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, PK_RO_3CB8);
    STFS(R(3) + 3668, 0);
}

/* 0x80A89BF0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void pk_CreateIceActors(GM_CTX) {
    I2_FN(0x80A89BF0u);
    gptr sp = gm_frame_sp;
    int skip_80A89C84 = 0;
    int skip_80A89CB4 = 0;
    int skip_80A89CC0 = 0;
    R(6) = PK_RO_3B90;
    R(0) = gm_u32(R(3) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) skip_80A89C84 = 1;
        if (!skip_80A89C84) {
            LFS(2, R(3) + AC_POS_Y);
            LFS(1, PK_RO_3D68);
            LFS(0, PK_RO_3D6C);
            FS(2, F(2) - F(1));
            LFS(3, R(3) + AC_POS_Z);
            LFS(1, R(3) + AC_POS_X);
            STFS(sp + 32, 1);
            STFS(sp + 36, 2);
            STFS(sp + 40, 3);
            STFS(sp + 20, 0);
            STFS(sp + 24, 0);
            STFS(sp + 28, 0);
            skip_80A89CB4 = 1;
        }
    }
    if (!skip_80A89C84 && !skip_80A89CB4) {
        LFS(2, R(3) + AC_POS_Y);
        LFS(1, PK_RO_3D60);
        LFS(0, PK_RO_3D64);
        FS(2, F(2) - F(1));
        LFS(3, R(3) + AC_POS_Z);
        LFS(1, R(3) + AC_POS_X);
        STFS(sp + 32, 1);
        STFS(sp + 36, 2);
        STFS(sp + 40, 3);
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        STFS(sp + 28, 0);
        skip_80A89CC0 = 1;
    }
    if (!skip_80A89CB4 && !skip_80A89CC0) {
        LFS(2, R(3) + AC_POS_Y);
        LFS(1, PK_RO_3D70);
        LFS(0, PK_RO_3D64);
        FS(2, F(2) - F(1));
        LFS(3, R(3) + AC_POS_Z);
        LFS(1, R(3) + AC_POS_X);
        STFS(sp + 32, 1);
        STFS(sp + 36, 2);
        STFS(sp + 40, 3);
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        STFS(sp + 28, 0);
    }
    if (!skip_80A89CC0) {
        R(0) = 0;
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
        gm_set_u16(R(3) + 3746, R(0));
    }
    R(0) = 0;
    gm_set_u32(sp + 48, R(0));
    LFS(3, sp + 32);
    R(4) = sp + 44;
    LFS(6, sp + 28);
    R(5) = 1;
    gm_set_u32(sp + 68, R(0));
    R(3) = R(3) + 1156;
    LFS(5, sp + 24);
    gm_set_u32(sp + 64, R(0));
    LFS(4, sp + 20);
    gm_set_u32(sp + 60, R(0));
    LFS(1, sp + 40);
    gm_set_u32(sp + 56, R(0));
    LFS(2, sp + 36);
    gm_set_u32(sp + 52, R(0));
    LFS(0, PK_RO_3CB8);
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 96, R(0));
    gm_set_u32(sp + 100, R(0));
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 8, 4);
    STFS(sp + 12, 5);
    STFS(sp + 16, 6);
    STFS(sp + 60, 4);
    STFS(sp + 64, 5);
    STFS(sp + 68, 6);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x80A89D70u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A89D8Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A89DB0: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void pk_vf230(GM_CTX) {
    R(0) = gm_u32(R(3) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u16(R(3) + 3738);
    R(4) = 0;
    R(5) = 0x80AD0000u;
    gm_set_u16(R(3) + AC_ANGLE_X, R(4));
    LFS(0, PK_RO_3CC8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    gm_set_u16(R(3) + AC_ANGLE_Z, R(4));
    if (CR_BIT(ctx, 2)) return;
    R(6) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 1)) {
            R(6) = R(6) ^ 0x1u;
        }
    } else {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 0)) {
            R(6) = R(6) ^ 0x1u;
        }
    }
    R(4) = 0x80AD0000u;
    R(0) = 0;
    R(5) = rotl32(R(6), 1) & 0x1FEu;
    gm_set_u8(R(3) + 840, R(6));
    R(4) = PK_RO_3BF0;
    R(4) = (uint32_t)gm_s16(R(4) + R(5));
    gm_set_u16(R(3) + AC_ANGLE_Y, R(4));
    gm_set_u16(R(3) + 3738, R(0));
}

/* 0x80A89E40: (by use) calls checkWater */
static void pk_f9E40(GM_CTX) {
    I2_FN(0x80A89E40u);
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    R(4) = 0;
    R(3) = gm_u8(R(3) + 911);
    BL(0x80A89E60u, checkWater__5dBc_cFffUcPf_80075270);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A89E80: (gm_en_enemies.c, puku_set_speed_x_89e80: daEnPuku_c: a speed from the table chosen by +3692 (0x80AD3BF8, 0x80AD3C00, 0x80AD3C08, else 0x80AD3C10) indexed by the direction +840; with r4 = 0 it becomes speed.x +232 and +236 / +240 are zeroed, else it is the target +244) */
static void pk_setSpeedX(GM_CTX) {
    int skip_80A89EE0 = 0;
    int skip_80A89EF0 = 0;
    R(0) = gm_u32(R(3) + 3692);
    R(6) = PK_RO_3B90;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) skip_80A89EE0 = 1;
            if (!skip_80A89EE0) {
                R(0) = gm_u8(R(3) + 840);
                R(5) = PK_RO_3C08;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(5) + R(0));
                skip_80A89EF0 = 1;
            }
        }
        if (!skip_80A89EE0 && !skip_80A89EF0) {
            R(0) = gm_u8(R(3) + 840);
            R(5) = PK_RO_3C00;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(1, R(5) + R(0));
            skip_80A89EF0 = 1;
        }
    }
    if (!skip_80A89EE0 && !skip_80A89EF0) {
        R(0) = gm_u8(R(3) + 840);
        R(5) = PK_RO_3BF8;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(5) + R(0));
        skip_80A89EF0 = 1;
    }
    if (!skip_80A89EF0) {
        R(0) = gm_u8(R(3) + 840);
        R(5) = PK_RO_3C10;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(5) + R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, PK_RO_3CB8);
        STFS(R(3) + AC_SPEED_Y, 0);
        STFS(R(3) + AC_SPEED_Z, 0);
        STFS(R(3) + AC_SPEED_X, 1);
        return;
    }
    STFS(R(3) + 244, 1);
}

/* 0x80A89F20: (by use) calls fn_80097B30 */
static void pk_f9F20(GM_CTX) {
    I2_FN(0x80A89F20u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 3738);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        R(4) = PK_RO_3BF0;
        R(5) = PK_RO_3BF4;
        BL(0x80A89F54u, hle_fn_80097B30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u16(R(31) + 3738, R(0));
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A89F90: (gm_en_enemies.c, puku_check_flag_3738_89f90: daEnPuku_c: when the u16 +3738 is set and fn_80097B30(this, 0x80AD3BF0, 0x80AD3D74) answers, clears +3738 and returns 1; else 0) */
static void pk_checkFlag3738(GM_CTX) {
    I2_FN(0x80A89F90u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 3738);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        R(4) = PK_RO_3BF0;
        R(5) = PK_RO_3D74;
        BL(0x80A89FC4u, hle_fn_80097B30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u16(R(31) + 3738, R(0));
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A8A000: (gm_en_enemies.c, puku_model_setup_8a000: daEnPuku_c model setup: frame heap on +1316, "g3d/pukupuku.brres" as +1344, the model "pukupuku" at +1348 (fn_80064BD0), the anim chr "swim" +1412 bound at a constant rate, the texture pattern "pukupuku" (+1468) set up at +1472; the heap adjusted) */
static void pk_modelSetup(GM_CTX) {
    I2_FN(0x80A8A000u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, PK_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A8A044u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = PK_DATA_3670;
    R(3) = gm_u32(D_8042A038);
    R(4) = PK_DATA_3684;
    R(3) = R(3) + 4;
    BL(0x80A8A05Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = PK_DATA_3684;
    BL(0x80A8A06Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A8A090u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A8A098u, hle_sub_80064BD0);
    R(3) = R(28) + 1344;
    R(4) = PK_DATA_3690;
    BL(0x80A8A0A4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A8A0C8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    BL(0x80A8A0E0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1348;
    LFS(1, PK_RO_3CC8);
    R(4) = R(28) + 1412;
    BL(0x80A8A0F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = PK_DATA_3684;
    BL(0x80A8A100u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80A8A128u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(28) + 1316;
    BL(0x80A8A130u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A8A150: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void pk_fA150(GM_CTX) {
    I2_FN(0x80A8A150u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, PK_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A8A194u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = PK_DATA_3698;
    R(3) = gm_u32(D_8042A038);
    R(4) = PK_DATA_36B0;
    R(3) = R(3) + 4;
    BL(0x80A8A1ACu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = PK_DATA_36B0;
    BL(0x80A8A1BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A8A1E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A8A1E8u, hle_sub_80064BD0);
    R(3) = R(28) + 1344;
    R(4) = PK_DATA_3690;
    BL(0x80A8A1F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A8A218u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x80A8A230u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1348;
    LFS(1, PK_RO_3CC8);
    R(4) = R(28) + 1412;
    BL(0x80A8A244u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = PK_DATA_36B0;
    BL(0x80A8A250u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80A8A278u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1468);
    R(3) = R(28) + 1472;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A8A298u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8A2B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80AD0000u);
    R(3) = R(28) + 1472;
    LFS(1, PK_RO_3CB8);
    R(4) = 0;
    BL(0x80A8A2C4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, PK_RO_3CB8);
    R(3) = R(28) + 1472;
    R(4) = 0;
    BL(0x80A8A2D4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1316;
    BL(0x80A8A2DCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A8A300: (gm_en_enemies.c, puku_record_trail_8a300: daEnPuku_c: counts the byte +3757 down; for mode +3688 4 or 5 stores pos.x / pos.y at the index u16 +3726 of the 256-entry trail +1580 / +2604 and advances it, wrapping at 256) */
static void pk_recordTrail(GM_CTX) {
    GM_FN(0x80A8A300u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = gm_u8(R(3) + 3757);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + AC_POS_X);
        R(0) = R(4) - 1;
        LFS(1, R(3) + AC_POS_Y);
        LFS(0, R(3) + AC_POS_Z);
        STFS(sp + 32, 2);
        STFS(sp + 12, 1);
        STFS(sp + 28, 0);
        gm_set_u8(R(3) + 3757, R(0));
    }
    R(4) = gm_u32(R(3) + 3688);
    R(0) = R(4) - 4;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u16(R(3) + 3726);
        LFS(0, R(3) + AC_POS_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        STFS(R(4) + 1580, 0);
        R(0) = gm_u16(R(3) + 3726);
        LFS(0, R(3) + AC_POS_Y);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        STFS(R(4) + 2604, 0);
        R(4) = gm_u16(R(3) + 3726);
        R(0) = R(4) + 1;
        gm_set_u16(R(3) + 3726, R(0));
        R(0) = R(0) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x100u);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u16(R(3) + 3726, R(0));
        }
    }
}

/* 0x80A8A390: (by use) no calls */
static void pk_fA390(GM_CTX) {
}

/* 0x80A8A3A0: (gm_en_enemies.c, puku_start_3746_8a3a0: daEnPuku_c: when fn_800665A0(dActorMng_c::m_instance) answers and the u16 +3746 is 0, sets +3746 = 1, +3700 = 0, +3704 = 2048) */
static void pk_start3746(GM_CTX) {
    I2_FN(0x80A8A3A0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(D_80429D40);
    BL(0x80A8A3C0u, fn_800665A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(31) + 3746);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 1;
            R(3) = 0;
            R(0) = 2048;
            gm_set_u16(R(31) + 3746, R(4));
            gm_set_u32(R(31) + 3700, R(3));
            gm_set_u32(R(31) + 3704, R(0));
        }
    }
}

/* 0x80A8A400: (by use) 2 virtual / pointer calls - (gm_en_enemies.c, puku_spin_8a400: daEnPuku_c: in the dEn_c ice state 0x80358004 clears +3746; otherwise while +3746 is set adds the step +3704 to the counter +3700 and to rot.z +260, the step falling by 512 (not below 512) once the counter passes 0xE000, and ends (rot.z, counter, +3746 cleared) at 0x10000) */
static void pk_spin(GM_CTX) {
    I2_FN(0x80A8A400u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A8A428u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8A440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u16(R(31) + 3746, R(0));
    } else {
        R(0) = gm_u16(R(31) + 3746);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 3700);
            cr_cmp_u(ctx, 0, R(0), 0xE000u);
            if (!CR_BIT(ctx, 0)) {
                R(3) = gm_u32(R(31) + 3704);
                R(0) = R(3) - 512;
                gm_set_u32(R(31) + 3704, R(0));
                R(0) = (uint32_t)(int16_t)R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 512);
                if (!CR_BIT(ctx, 1)) {
                    R(0) = 512;
                    gm_set_u32(R(31) + 3704, R(0));
                }
            }
            R(5) = gm_u32(R(31) + 3704);
            R(0) = 0x10000u;
            R(3) = gm_u32(R(31) + 3700);
            R(6) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
            R(4) = (uint32_t)(int16_t)R(5);
            R(3) = R(3) + R(5);
            gm_set_u32(R(31) + 3700, R(3));
            R(4) = R(6) + R(4);
            cr_cmp_u(ctx, 0, R(3), R(0));
            gm_set_u16(R(31) + AC_ANGLE_Z, R(4));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
                gm_set_u32(R(31) + 3700, R(0));
                gm_set_u16(R(31) + 3746, R(0));
            }
        }
    }
}

/* 0x80A8A4F0: (by use) calls fn_801611C0, SmoothRotation */
static void pk_fA4F0(GM_CTX) {
    I2_FN(0x80A8A4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80A8A528u, hle_fn_801611C0);
        R(0) = R(3) + 16384;
        R(4) = (uint32_t)(int16_t)R(0);
    } else {
        LFS(1, R(4) + 0);
        LFS(2, R(4) + 4);
        BL(0x80A8A540u, hle_fn_801611C0);
        R(0) = R(3) - 16384;
        R(4) = (uint32_t)(int16_t)R(0);
    }
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
    R(5) = R(31);
    gm_set_u16(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x80A8A55Cu, hle_SmoothRotation__FPsss);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    gm_set_u16(R(30) + AC_ANGLE_X, R(0));
}

/* 0x80A8A580: (by use) calls Actor_GetVec3WithValuesAdded */
static void pk_fA580(GM_CTX) {
    I2_FN(0x80A8A580u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(7) = gm_u32(R(3) + 3676);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(7) - 1;
        gm_set_u32(R(3) + 3676, R(0));
    }
    R(3) = sp + 32;
    BL(0x80A8A5C0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(2, R(29) + AC_POS_Y);
    R(3) = 0x80AD0000u;
    LFS(1, R(30) + 4);
    R(0) = gm_u8(R(29) + 840);
    LFS(0, PK_RO_3CB8);
    FS(3, F(2) - F(1));
    FS(1, F(2) + F(1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 3);
    STFS(sp + 28, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(0), 2) & 0x3FCu;
        LFS(2, R(29) + AC_POS_X);
        LFS(1, R(31) + R(0));
        LFS(0, R(30) + 0);
        FS(1, F(2) + F(1));
        FS(0, F(2) + F(0));
        STFS(sp + 20, 1);
        STFS(sp + 8, 0);
    } else {
        R(0) = rotl32(R(0), 2) & 0x3FCu;
        LFS(2, R(29) + AC_POS_X);
        LFS(1, R(31) + R(0));
        LFS(0, R(30) + 0);
        FS(1, F(2) + F(1));
        FS(0, F(2) - F(0));
        STFS(sp + 8, 1);
        STFS(sp + 20, 0);
    }
    LFS(0, sp + 20);
    LFS(1, sp + 32);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, sp + 8);
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, sp + 24);
            LFS(1, sp + 36);
            cr_fcmp(ctx, 0, F(0), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, sp + 12);
                cr_fcmp(ctx, 0, F(0), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(29) + 3676);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x80A8A6C0: (by use) calls fn_80170A00; 1 call to the row's own */
static void pk_fA6C0(GM_CTX) {
    I2_FN(0x80A8A6C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, PK_RO_3CB8);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(2, R(3) + AC_SPEED_X);
    R(3) = sp + 8;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80A8A6F8u, hle_fn_80170A00);
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 256;
    BL(0x80A8A708u, hle_fn_3_E7720);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A8A730: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer, Actor_GetVec3WithValuesAdded, sqrt__Q23EGG7Math_f_Ff */
static void pk_fA730(GM_CTX) {
    I2_FN(0x80A8A730u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(31, R(3));
    BL(0x80A8A74Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = R(3);
        R(3) = sp + 24;
        BL(0x80A8A768u, hle_Actor_GetVec3WithValuesAdded);
        LFS(3, sp + 28);
        LFS(2, R(31) + AC_POS_Y);
        LFS(1, sp + 24);
        LFS(0, R(31) + AC_POS_X);
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        FU(1) = FU(2) & ~0x8000000000000000ull;
        FU(2) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(1));
        F(1) = frsp(F(2));
        STFS(sp + 12, 0);
        FS(0, F(0) * F(0));
        STFS(sp + 8, 1);
        FS(1, F(1) * F(1));
        FS(1, F(1) + F(0));
        BL(0x80A8A7A8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        R(3) = 0x80AD0000u;
        LFS(0, PK_RO_3D7C);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 3) & 0x1u;
    }
}

/* 0x80A8A7E0: (by use) no calls */
static void pk_fA7E0(GM_CTX) {
    R(0) = gm_u32(R(3) + 3764);
    R(5) = PK_RO_3B90;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 3768);
        R(0) = R(4) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(2, R(3) + AC_SCALE_X);
            LFS(1, PK_RO_3CD0);
            LFS(0, PK_RO_3CC0);
            FS(1, F(2) + F(1));
            STFS(R(3) + AC_SCALE_X, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) + 1;
                STFS(R(3) + AC_SCALE_X, 0);
                gm_set_u32(R(3) + 3768, R(0));
            }
        } else {
            LFS(2, R(3) + AC_SCALE_X);
            LFS(1, PK_RO_3CD0);
            LFS(0, PK_RO_3CC4);
            FS(1, F(2) - F(1));
            STFS(R(3) + AC_SCALE_X, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) + 1;
                STFS(R(3) + AC_SCALE_X, 0);
                gm_set_u32(R(3) + 3768, R(0));
            }
        }
        R(0) = gm_u32(R(3) + 3768);
        LFS(2, R(3) + AC_SCALE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
        STFS(R(3) + AC_SCALE_Y, 2);
        STFS(R(3) + AC_SCALE_Z, 2);
        if (!CR_BIT(ctx, 0)) {
            LFS(1, PK_RO_3D80);
            R(0) = 0;
            LFS(0, PK_RO_3D84);
            FS(1, F(1) * F(2));
            gm_set_u32(R(3) + 3764, R(0));
            FS(0, F(0) * F(2));
            STFS(R(3) + 368, 1);
            STFS(R(3) + 364, 0);
            R(3) = 0;
            return;
        }
        LFS(1, PK_RO_3D80);
        LFS(0, PK_RO_3D84);
        FS(1, F(1) * F(2));
        FS(0, F(0) * F(2));
        STFS(R(3) + 368, 1);
        STFS(R(3) + 364, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A8A8D0: (by use) 1 call to the row's own */
static void pk_fA8D0(GM_CTX) {
    I2_FN(0x80A8A8D0u);
    NV_R(31, PK_RO_3B90);
    NV_R(30, R(3));
    BL(0x80A8A8F4u, hle_fn_3_E7A10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(2, PK_RO_3CC8);
        LFS(1, R(30) + AC_SCALE_X);
        cr_fcmp(ctx, 0, F(2), F(1));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, PK_RO_3D88);
            FS(0, F(1) - F(0));
            STFS(R(30) + AC_SCALE_X, 0);
            cr_fcmp(ctx, 0, F(0), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                STFS(R(30) + AC_SCALE_X, 2);
            }
            LFS(0, R(30) + AC_SCALE_X);
            STFS(R(30) + AC_SCALE_Y, 0);
            STFS(R(30) + AC_SCALE_Z, 0);
        }
    }
    LFS(3, PK_RO_3D80);
    LFS(0, R(30) + AC_SCALE_Y);
    LFS(2, PK_RO_3D84);
    FS(3, F(3) * F(0));
    LFS(1, R(30) + AC_SCALE_X);
    LFS(0, PK_RO_3CC8);
    FS(2, F(2) * F(1));
    STFS(R(30) + 368, 3);
    cr_fcmp(ctx, 0, F(0), F(1));
    STFS(R(30) + 364, 2);
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x80A8A980: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_80170A00, UpdateObjectPosBasedOnSpeedValues_real; 1 call to the row's own */
static void pk_fA980(GM_CTX) {
    I2_FN(0x80A8A980u);
    gptr sp = gm_frame_sp;
    int skip_80A8AA68 = 0;
    int skip_80A8AA74 = 0;
    R(4) = sp + 8;
    FU(31) = FU(1);
    NV_R(30, R(3));
    BL(0x80A8A9ACu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(30) + 212);
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + AC_POS_Y);
        R(4) = R(30) + 172;
        LFS(2, R(30) + 208);
        FS(6, F(1) + F(3));
        LFS(0, R(3) + AC_POS_X);
        LFS(5, R(3) + AC_POS_Z);
        R(3) = R(30);
        FS(7, F(0) + F(2));
        LFS(4, R(30) + 216);
        LFS(1, R(30) + AC_POS_Y);
        FS(5, F(5) + F(4));
        LFS(0, R(30) + AC_POS_X);
        FS(8, F(6) - F(1));
        LFS(1, R(30) + AC_POS_Z);
        FS(9, F(7) - F(0));
        LFS(0, PK_RO_3CB8);
        FS(1, F(5) - F(1));
        STFS(sp + 52, 7);
        FS(10, F(8) + F(3));
        STFS(sp + 56, 6);
        FS(11, F(9) + F(2));
        STFS(sp + 60, 5);
        STFS(sp + 40, 2);
        STFS(sp + 44, 3);
        STFS(sp + 48, 4);
        STFS(sp + 16, 9);
        STFS(sp + 20, 8);
        STFS(sp + 24, 1);
        STFS(sp + 28, 11);
        STFS(sp + 32, 10);
        STFS(sp + 36, 0);
        BL(0x80A8AA44u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(3) & 0xFFu;
        cr_cmp_u(ctx, 0, R(0), R(3));
        if (!CR_BIT(ctx, 2)) skip_80A8AA68 = 1;
        if (!skip_80A8AA68) {
            R(3) = R(30);
            R(4) = sp + 28;
            R(5) = 512;
            BL(0x80A8AA64u, hle_fn_3_E7720);
            skip_80A8AA74 = 1;
        }
    }
    if (!skip_80A8AA68 && !skip_80A8AA74) {
        return;
    }
    if (!skip_80A8AA74) {
        R(0) = 1;
        gm_set_u8(R(30) + 840, R(3));
        gm_set_u16(R(30) + 3738, R(0));
    }
    R(3) = sp + 28;
    BL(0x80A8AA7Cu, hle_fn_80170A00);
    LFS(2, sp + 28);
    R(4) = 0x80AD0000u;
    LFS(1, sp + 36);
    R(3) = R(30);
    FS(3, F(2) * F(31));
    LFS(0, sp + 32);
    FS(1, F(1) * F(31));
    FS(2, F(0) * F(31));
    STFS(sp + 28, 3);
    LFS(0, PK_RO_3CB8);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x80A8AABCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
}

/* 0x80A8AAE0: (by use) calls Actor_GetVec3WithValuesAdded, sqrt__Q23EGG7Math_f_Ff */
static void pk_fAAE0(GM_CTX) {
    I2_FN(0x80A8AAE0u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = sp + 16;
    BL(0x80A8AB08u, hle_Actor_GetVec3WithValuesAdded);
    LFS(2, sp + 20);
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, sp + 16);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + AC_POS_X);
    FS(1, F(1) - F(0));
    STFS(sp + 12, 2);
    FS(0, F(2) * F(2));
    STFS(sp + 8, 1);
    FS(1, F(1) * F(1));
    FS(1, F(1) + F(0));
    BL(0x80A8AB38u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    cr_fcmp(ctx, 0, F(1), F(31));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x80A8AB70: (by use) calls __shl2i */
static void pk_fAB70(GM_CTX) {
    I2_FN(0x80A8AB70u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(4) - 1;
        R(4) = 1;
        R(3) = 0;
        BL(0x80A8AB94u, hle___shl2i);
        R(5) = 0x80430000u;
        R(5) = gm_u32(D_8042A078);
        R(0) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(0) &R(3);
        R(3) = R(5) &R(4);
        R(0) = R(3) | R(0);
        { uint32_t a_ = R(0); R(3) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(3) < a_; }
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(3)) + (uint32_t)(R(0)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    } else {
        R(3) = 0;
    }
}

/* 0x80A8ABD0: initializeState_Swim (daEnPuku_c::StateID_Swim) */
static void pk_initializeState_Swim(GM_CTX) {
}

/* 0x80A8ABE0: finalizeState_Swim (daEnPuku_c::StateID_Swim) */
static void pk_finalizeState_Swim(GM_CTX) {
}

/* 0x80A8ABF0: executeState_Swim (daEnPuku_c::StateID_Swim) */
static void pk_executeState_Swim(GM_CTX) {
    I2_FN(0x80A8ABF0u);
    gptr sp = gm_frame_sp;
    int skip_80A8ACE8 = 0;
    int skip_80A8AD18 = 0;
    R(4) = 0x80430000u;
    NV_R(31, PK_RO_3B90);
    NV_R(30, R(3));
    R(0) = gm_u32(D_8042A200);
    R(0) = R(0) & 0x7u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 3751);
        R(6) = gm_u8(R(3) + 3759);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(5) = R(6) & 0x1u;
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(5), 2) & 0x3FCu;
            R(4) = PK_RO_3DA0;
            LFS(1, R(3) + AC_SPEED_Y);
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            LFS(0, R(4) + R(0));
            FS(1, F(1) + F(0));
            STFS(R(3) + AC_SPEED_Y, 1);
            if (!CR_BIT(ctx, 2)) {
                R(4) = PK_RO_3DA8;
                LFS(0, R(4) + R(0));
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(6) + 1;
                    STFS(R(3) + AC_SPEED_Y, 0);
                    gm_set_u8(R(3) + 3759, R(0));
                }
            } else {
                R(4) = PK_RO_3DA8;
                LFS(0, R(4) + R(0));
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(6) + 1;
                    STFS(R(3) + AC_SPEED_Y, 0);
                    gm_set_u8(R(3) + 3759, R(0));
                }
            }
        } else {
            R(0) = gm_u32(R(3) + 3692);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (!CR_BIT(ctx, 2)) skip_80A8ACE8 = 1;
            }
            if (!skip_80A8ACE8) {
                R(0) = rotl32(R(5), 2) & 0x3FCu;
                R(5) = PK_RO_3DB0;
                LFS(2, R(3) + AC_SPEED_Y);
                R(4) = PK_RO_3DB8;
                LFS(1, R(5) + R(0));
                LFS(0, R(4) + R(0));
                FS(1, F(2) + F(1));
                STFS(R(3) + AC_SPEED_Y, 1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 2)) skip_80A8AD18 = 1;
                if (!skip_80A8AD18) {
                    R(4) = gm_u8(R(3) + 3759);
                    R(0) = R(4) + 1;
                    gm_set_u8(R(3) + 3759, R(0));
                    skip_80A8AD18 = 1;
                }
            }
            if (!skip_80A8AD18) {
                R(0) = rotl32(R(5), 2) & 0x3FCu;
                R(5) = PK_RO_3D90;
                LFS(2, R(3) + AC_SPEED_Y);
                R(4) = PK_RO_3D98;
                LFS(1, R(5) + R(0));
                LFS(0, R(4) + R(0));
                FS(1, F(2) + F(1));
                STFS(R(3) + AC_SPEED_Y, 1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(6) + 1;
                    gm_set_u8(R(3) + 3759, R(0));
                }
            }
        }
    }
    R(0) = gm_u16(R(3) + 3742);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 3751);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, PK_RO_3CB8);
            STFS(R(3) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u8(R(3) + 3758);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + AC_SPEED_Y);
        LFS(2, R(3) + AC_SPEED_X);
        R(3) = sp + 8;
        LFS(0, PK_RO_3CB8);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x80A8AD64u, hle_fn_80170A00);
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = 256;
        BL(0x80A8AD74u, hle_fn_3_E7720);
        R(3) = R(30);
        BL(0x80A8AD7Cu, hle_fn_3_E75D0);
    }
    R(0) = gm_u32(R(30) + 3708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 3712);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, PK_RO_3CB8);
            R(3) = R(30);
            STFS(R(30) + AC_SPEED_Y, 0);
            BL(0x80A8ADA4u, hle_GetObjectParent);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 3724);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                LFS(0, R(3) + 2000);
                STFS(R(30) + AC_POS_Y, 0);
            }
        }
    }
    R(3) = R(30);
    BL(0x80A8ADC8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8ADDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A8ADE4u, hle_fn_3_E6470);
}

/* 0x80A8AE00: initializeState_SrcSwim (daEnPuku_c::StateID_SrcSwim) */
static void pk_initializeState_SrcSwim(GM_CTX) {
}

/* 0x80A8AE10: finalizeState_SrcSwim (daEnPuku_c::StateID_SrcSwim) */
static void pk_finalizeState_SrcSwim(GM_CTX) {
}

/* 0x80A8AE20: executeState_SrcSwim (daEnPuku_c::StateID_SrcSwim) */
static void pk_executeState_SrcSwim(GM_CTX) {
    I2_FN(0x80A8AE20u);
    gptr sp = gm_frame_sp;
    int skip_80A8AF24 = 0;
    int skip_80A8B0C4 = 0;
    R(4) = sp + 24;
    NV_R(31, R(3));
    NV_R(30, PK_RO_3B90);
    BL(0x80A8AE50u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    NV_R(28, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 3758);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(31) + 840);
                R(0) = 0;
                LFS(0, PK_RO_3CB8);
                R(3) = PK_RO_3BF8;
                R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                STFS(R(31) + AC_SPEED_Y, 0);
                LFS(1, R(3) + R(4));
                STFS(R(31) + AC_SPEED_X, 1);
                STFS(R(31) + AC_SPEED_Z, 0);
                gm_set_u8(R(31) + 3759, R(0));
            }
            R(0) = 2;
            gm_set_u8(R(31) + 3758, R(0));
        }
        NV_R(28, 1);
    }
    R(0) = gm_u8(R(31) + 3758);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80A8AF24 = 1;
        if (!skip_80A8AF24) {
            R(3) = R(31);
            BL(0x80A8AEC4u, hle_fn_3_E78F0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(31) + 3758, R(0));
            }
        }
    }
    if (!skip_80A8AF24) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, PK_RO_3DC8);
            R(3) = R(31);
            LFS(0, PK_RO_3D7C);
            R(4) = R(29);
            STFS(sp + 16, 1);
            R(5) = sp + 16;
            R(6) = PK_RO_3DC0;
            STFS(sp + 20, 0);
            BL(0x80A8AF00u, hle_fn_3_E77B0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 3758, R(0));
            }
        }
        R(3) = R(31);
        BL(0x80A8AF18u, hle_fn_3_E7E20);
        R(3) = R(31);
        BL(0x80A8AF20u, hle_fn_3_E64D0);
        skip_80A8B0C4 = 1;
    }
    if (!skip_80A8B0C4) {
        R(4) = R(29);
        R(3) = sp + 32;
        BL(0x80A8AF30u, hle_Actor_GetVec3WithValuesAdded);
        LFS(5, sp + 32);
        R(3) = R(31);
        LFS(4, sp + 36);
        R(4) = sp + 44;
        LFS(3, sp + 40);
        R(5) = 256;
        LFS(2, R(31) + AC_POS_Z);
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(31) + AC_POS_X);
        FS(2, F(3) - F(2));
        FS(1, F(4) - F(1));
        STFS(sp + 56, 5);
        FS(0, F(5) - F(0));
        STFS(sp + 60, 4);
        STFS(sp + 64, 3);
        STFS(sp + 44, 0);
        STFS(sp + 48, 1);
        STFS(sp + 52, 2);
        BL(0x80A8AF7Cu, hle_fn_3_E7720);
        LFS(0, PK_RO_3CB8);
        R(3) = sp + 44;
        STFS(sp + 52, 0);
        BL(0x80A8AF8Cu, hle_fn_80170A00);
        LFS(2, sp + 44);
        R(3) = R(31);
        LFS(4, PK_RO_3DCC);
        LFS(1, sp + 52);
        FS(3, F(2) * F(4));
        LFS(0, sp + 48);
        FS(1, F(1) * F(4));
        FS(2, F(0) * F(4));
        STFS(sp + 44, 3);
        LFS(0, PK_RO_3CB8);
        STFS(sp + 48, 2);
        STFS(sp + 52, 1);
        STFS(R(31) + AC_SPEED_X, 3);
        STFS(R(31) + AC_SPEED_Y, 2);
        STFS(R(31) + AC_SPEED_Z, 0);
        BL(0x80A8AFCCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        LFS(1, sp + 56);
        LFS(0, R(31) + AC_POS_X);
        LFS(2, sp + 60);
        FS(3, F(1) - F(0));
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, PK_RO_3CC0);
        FS(1, F(2) - F(1));
        FU(2) = FU(3) & ~0x8000000000000000ull;
        FU(3) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(2));
        F(2) = frsp(F(3));
        STFS(sp + 8, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        STFS(sp + 12, 2);
        if (CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = 8;
                R(0) = 2;
                gm_set_u32(R(31) + 3676, R(3));
                gm_set_u8(R(31) + 3758, R(0));
            }
        }
        R(3) = R(31);
        BL(0x80A8B028u, hle_fn_3_E64D0);
        R(0) = gm_u8(R(31) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(2, PK_RO_3DC8);
            LFS(1, R(31) + AC_POS_X);
            LFS(0, sp + 56);
            FS(1, F(2) + F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = 2;
                gm_set_u8(R(31) + 3758, R(0));
            }
        } else {
            LFS(2, R(31) + AC_POS_X);
            LFS(1, PK_RO_3DC8);
            LFS(0, sp + 56);
            FS(1, F(2) - F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 2;
                gm_set_u8(R(31) + 3758, R(0));
            }
        }
        R(0) = gm_u8(R(31) + 3758);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(31) + 840);
            R(0) = 0;
            LFS(0, PK_RO_3CB8);
            R(3) = PK_RO_3BF8;
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            STFS(R(31) + AC_SPEED_Y, 0);
            LFS(1, R(3) + R(4));
            STFS(R(31) + AC_SPEED_X, 1);
            STFS(R(31) + AC_SPEED_Z, 0);
            gm_set_u8(R(31) + 3759, R(0));
        }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8B0C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A8B0CCu, hle_fn_3_E6470);
}

/* 0x80A8B0F0: initializeState_HellSrcSwim (daEnPuku_c::StateID_HellSrcSwim) */
static void pk_initializeState_HellSrcSwim(GM_CTX) {
    R(5) = 8;
    R(4) = 0;
    R(0) = 180;
    gm_set_u32(R(3) + 3776, R(5));
    gm_set_u32(R(3) + 3676, R(4));
    gm_set_u32(R(3) + 3780, R(0));
}

/* 0x80A8B110: finalizeState_HellSrcSwim (daEnPuku_c::StateID_HellSrcSwim) */
static void pk_finalizeState_HellSrcSwim(GM_CTX) {
}

/* 0x80A8B120: executeState_HellSrcSwim (daEnPuku_c::StateID_HellSrcSwim) */
static void pk_executeState_HellSrcSwim(GM_CTX) {
    I2_FN(0x80A8B120u);
    int skip_80A8B228 = 0;
    int skip_80A8B244 = 0;
    NV_R(31, PK_RO_3B90);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 3776);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3776, R(0));
    }
    R(4) = gm_u32(R(3) + 3780);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3780, R(0));
    }
    R(0) = gm_u32(R(3) + 3776);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, PK_RO_3CC0);
        R(3) = R(3) + 1412;
        BL(0x80A8B18Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = R(30);
        BL(0x80A8B194u, hle_fn_3_E7B00);
        R(3) = R(30);
        BL(0x80A8B19Cu, hle_fn_3_E7150);
        R(4) = gm_u8(R(30) + 853);
        R(3) = R(30);
        BL(0x80A8B1A8u, hle_fn_3_E7DA0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) skip_80A8B228 = 1;
        if (!skip_80A8B228) {
            LFS(1, PK_RO_3DD0);
            R(3) = R(30);
            BL(0x80A8B1BCu, hle_fn_3_E7BB0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = R(3);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = PK_BSS_A3B0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A8B224u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A8B244 = 1;
            }
            if (!skip_80A8B244) {
                R(0) = gm_u32(R(30) + 3780);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) skip_80A8B244 = 1;
                if (!skip_80A8B244) {
                    LFS(1, PK_RO_3DD4);
                    R(3) = R(30);
                    BL(0x80A8B1E0u, hle_fn_3_E7D10);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) skip_80A8B244 = 1;
                    if (!skip_80A8B244) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(4) = 0x80B20000u;
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = PK_BSS_A1F0;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A8B204u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A8B244 = 1;
                    }
                }
            }
        }
    }
    if (!skip_80A8B228 && !skip_80A8B244) {
        R(3) = R(30);
        BL(0x80A8B17Cu, hle_fn_3_E7A10);
        return;
    }
    if (!skip_80A8B244) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PK_BSS_A3B0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8B244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x80A8B24Cu, hle_fn_3_E64D0);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8B260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A8B268u, hle_fn_3_E6470);
}

/* 0x80A8B280: initializeState_HellSrcReturn (daEnPuku_c::StateID_HellSrcReturn) */
static void pk_initializeState_HellSrcReturn(GM_CTX) {
    I2_FN(0x80A8B280u);
    R(4) = 0x80AD0000u;
    R(5) = 1;
    LFS(1, PK_RO_3CC8);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3761);
    gm_set_u16(R(3) + 3738, R(5));
    gm_set_u8(R(3) + 840, R(0));
    R(3) = R(3) + 1412;
    BL(0x80A8B2B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1472;
    LFS(1, PK_RO_3CB8);
    R(4) = 0;
    BL(0x80A8B2C8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80A8B2E0: finalizeState_HellSrcReturn (daEnPuku_c::StateID_HellSrcReturn) */
static void pk_finalizeState_HellSrcReturn(GM_CTX) {
}

/* 0x80A8B2F0: executeState_HellSrcReturn (daEnPuku_c::StateID_HellSrcReturn) */
static void pk_executeState_HellSrcReturn(GM_CTX) {
    I2_FN(0x80A8B2F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, PK_RO_3B90);
    NV_R(30, 0);
    NV_R(29, R(3));
    BL(0x80A8B31Cu, hle_fn_3_E7150);
    R(0) = gm_u16(R(29) + 3738);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 1);
    }
    R(0) = gm_u8(R(29) + 3761);
    R(4) = PK_RO_3DD8;
    LFS(0, PK_RO_3CB8);
    R(3) = R(29);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(sp + 12, 0);
    LFS(1, R(4) + R(0));
    R(4) = sp + 8;
    STFS(sp + 8, 1);
    R(5) = 256;
    STFS(sp + 16, 0);
    BL(0x80A8B35Cu, hle_fn_3_E7720);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, R(30) + 1);
    }
    R(3) = R(29);
    BL(0x80A8B370u, hle_fn_3_E7B00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, R(30) + 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(29) + 840);
        R(3) = 0;
        R(0) = gm_u32(R(29) + 3688);
        R(4) = PK_RO_3BF8;
        R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        LFS(0, PK_RO_3CB8);
        LFS(1, R(4) + R(5));
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        STFS(R(29) + AC_SPEED_Z, 0);
        gm_set_u32(R(29) + 3692, R(3));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PK_BSS_A170;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8B3D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PK_BSS_A2F0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8B3F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(29) + AC_POS_X);
            STFS(R(29) + 1568, 0);
        }
    }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8B410u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A8B418u, hle_fn_3_E6470);
}

/* 0x80A8B440: initializeState_ReverseSrcSwim (daEnPuku_c::StateID_ReverseSrcSwim) */
static void pk_initializeState_ReverseSrcSwim(GM_CTX) {
}

/* 0x80A8B450: finalizeState_ReverseSrcSwim (daEnPuku_c::StateID_ReverseSrcSwim) */
static void pk_finalizeState_ReverseSrcSwim(GM_CTX) {
}

/* 0x80A8B460: executeState_ReverseSrcSwim (daEnPuku_c::StateID_ReverseSrcSwim) */
static void pk_executeState_ReverseSrcSwim(GM_CTX) {
    I2_FN(0x80A8B460u);
    gptr sp = gm_frame_sp;
    int skip_80A8B5C4 = 0;
    int skip_80A8B5D0 = 0;
    int skip_80A8B694 = 0;
    R(4) = sp + 24;
    NV_R(31, R(3));
    NV_R(30, PK_RO_3B90);
    BL(0x80A8B490u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    NV_R(28, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 3758);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(31) + 840);
                R(5) = 8;
                LFS(0, PK_RO_3CB8);
                R(0) = 0;
                R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = PK_RO_3C28;
                LFS(1, R(3) + R(4));
                gm_set_u32(R(31) + 3676, R(5));
                STFS(R(31) + AC_SPEED_X, 1);
                STFS(R(31) + AC_SPEED_Y, 0);
                STFS(R(31) + AC_SPEED_Z, 0);
                gm_set_u8(R(31) + 3759, R(0));
            }
            R(0) = 2;
            gm_set_u8(R(31) + 3758, R(0));
        }
        NV_R(28, 1);
    }
    R(0) = gm_u8(R(31) + 3758);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(29);
            R(3) = sp + 32;
            BL(0x80A8B570u, hle_Actor_GetVec3WithValuesAdded);
            LFS(4, sp + 32);
            LFS(0, R(31) + AC_POS_X);
            LFS(1, PK_RO_3CB8);
            FS(0, F(4) - F(0));
            LFS(3, sp + 36);
            STFS(sp + 48, 1);
            LFS(2, sp + 40);
            STFS(sp + 44, 0);
            STFS(sp + 52, 1);
            LFS(0, R(31) + AC_POS_Y);
            STFS(sp + 56, 4);
            FS(4, F(0) - F(3));
            STFS(sp + 60, 3);
            cr_fcmp(ctx, 0, F(4), F(1));
            STFS(sp + 64, 2);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) skip_80A8B5C4 = 1;
            if (!skip_80A8B5C4) {
                LFS(0, PK_RO_3DE8);
                FS(0, F(0) - F(4));
                STFS(sp + 48, 0);
                skip_80A8B5D0 = 1;
            }
        }
        if (!skip_80A8B5C4 && !skip_80A8B5D0) {
            R(3) = R(31);
            BL(0x80A8B50Cu, hle_fn_3_E78F0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(31) + 3758, R(0));
            }
        }
    }
    if (!skip_80A8B5C4 && !skip_80A8B5D0) {
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, PK_RO_3DC8);
            R(3) = R(31);
            LFS(0, PK_RO_3DE8);
            R(4) = R(29);
            STFS(sp + 16, 1);
            R(5) = sp + 16;
            R(6) = PK_RO_3DE0;
            STFS(sp + 20, 0);
            BL(0x80A8B548u, hle_fn_3_E77B0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 3758, R(0));
            }
        }
        R(3) = R(31);
        BL(0x80A8B560u, hle_fn_3_E7E20);
        skip_80A8B694 = 1;
    }
    if (!skip_80A8B5D0 && !skip_80A8B694) {
        LFS(0, PK_RO_3DEC);
        FS(0, F(0) - F(4));
        STFS(sp + 48, 0);
    }
    if (!skip_80A8B694) {
        R(3) = R(31);
        R(4) = sp + 44;
        R(5) = 256;
        BL(0x80A8B5E0u, hle_fn_3_E7720);
        R(3) = sp + 44;
        BL(0x80A8B5E8u, hle_fn_80170A00);
        LFS(0, sp + 44);
        R(3) = R(31);
        LFS(3, PK_RO_3CF0);
        LFS(1, sp + 48);
        FS(2, F(0) * F(3));
        LFS(0, PK_RO_3CB8);
        FS(1, F(1) * F(3));
        STFS(sp + 44, 2);
        STFS(sp + 48, 1);
        STFS(R(31) + AC_SPEED_X, 2);
        STFS(R(31) + AC_SPEED_Y, 1);
        STFS(R(31) + AC_SPEED_Z, 0);
        BL(0x80A8B61Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        LFS(1, PK_RO_3DC8);
        R(3) = R(31);
        LFS(0, PK_RO_3DE8);
        R(4) = R(29);
        STFS(sp + 8, 1);
        R(5) = sp + 8;
        R(6) = PK_RO_3DE0;
        STFS(sp + 12, 0);
        BL(0x80A8B640u, hle_fn_3_E77B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 840);
            R(5) = 2;
            LFS(0, PK_RO_3CB8);
            R(4) = 8;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = PK_RO_3C28;
            LFS(1, R(3) + R(0));
            R(0) = 0;
            gm_set_u8(R(31) + 3758, R(5));
            gm_set_u32(R(31) + 3676, R(4));
            STFS(R(31) + AC_SPEED_X, 1);
            STFS(R(31) + AC_SPEED_Y, 0);
            STFS(R(31) + AC_SPEED_Z, 0);
            gm_set_u8(R(31) + 3759, R(0));
        }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8B694u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A8B69Cu, hle_fn_3_E64D0);
    R(3) = R(31);
    BL(0x80A8B6A4u, hle_fn_3_E75D0);
    R(3) = R(31);
    BL(0x80A8B6ACu, hle_fn_3_E6470);
}

/* 0x80A8B6D0: initializeState_WaterWait (daEnPuku_c::StateID_WaterWait) */
static void pk_initializeState_WaterWait(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    gm_set_u16(R(3) + 3738, R(0));
}

/* 0x80A8B6E0: finalizeState_WaterWait (daEnPuku_c::StateID_WaterWait) */
static void pk_finalizeState_WaterWait(GM_CTX) {
}

/* 0x80A8B6F0: executeState_WaterWait (daEnPuku_c::StateID_WaterWait) */
static void pk_executeState_WaterWait(GM_CTX) {
    I2_FN(0x80A8B6F0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, PK_RO_3B90);
    NV_R(30, R(3));
    LFS(0, PK_RO_3CB8);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    BL(0x80A8B724u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    LFS(4, sp + 8);
    LFS(0, PK_RO_3DF0);
    cr_fcmp(ctx, 0, F(4), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(0) = 0x43300000u;
    R(3) = rotl32(R(3), 3) & 0x1u;
    gm_set_u32(sp + 20, R(3));
    { uint32_t ea_ = PK_RO_3CD8; FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = PK_RO_3DF8; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    F(0) = F(0) - F(3);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, sp + 12);
        LFS(0, PK_RO_3D7C);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(3) = ctx->cr;
        gm_set_u32(sp + 16, R(0));
        R(3) = rotl32(R(3), 3) & 0x1u;
        gm_set_u32(sp + 20, R(3));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        F(0) = F(0) - F(3);
        FU(0) = FU(0) & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, PK_RO_3CB8);
            cr_fcmp(ctx, 0, F(4), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u8(R(30) + 840, R(0));
            } else {
                R(0) = 1;
                gm_set_u8(R(30) + 840, R(0));
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PK_BSS_A2B0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8B7D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8B7E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A8B7F0u, hle_fn_3_E6470);
}

/* 0x80A8B810: initializeState_WaterMove (daEnPuku_c::StateID_WaterMove) */
static void pk_initializeState_WaterMove(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(6) = PK_RO_3B90;
    R(5) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, PK_RO_3CB8);
    R(4) = PK_RO_3C20;
    LFS(0, PK_RO_3E00);
    LFS(1, R(4) + R(0));
    gm_set_u16(R(3) + 3738, R(5));
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 284, 0);
}

/* 0x80A8B850: finalizeState_WaterMove (daEnPuku_c::StateID_WaterMove) */
static void pk_finalizeState_WaterMove(GM_CTX) {
}

/* 0x80A8B860: executeState_WaterMove (daEnPuku_c::StateID_WaterMove) */
static void pk_executeState_WaterMove(GM_CTX) {
    I2_FN(0x80A8B860u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(4) = 0x80430000u;
    R(6) = PK_RO_3B90;
    NV_R(31, R(3));
    R(0) = gm_u32(D_8042A200);
    R(0) = R(0) & 0x7u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(3) + 3759);
        R(4) = PK_RO_3DA0;
        LFS(1, R(3) + AC_SPEED_Y);
        R(7) = rotl32(R(5), 2) & 0x4u;
        R(0) = R(5) & 0x1u;
        CR0(ctx, R(0));
        LFS(0, R(4) + R(7));
        FS(1, F(1) + F(0));
        STFS(R(3) + AC_SPEED_Y, 1);
        if (CR_BIT(ctx, 2)) {
            R(4) = PK_RO_3DA8;
            LFS(0, R(4) + R(7));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(5) + 1;
                STFS(R(3) + AC_SPEED_Y, 0);
                gm_set_u8(R(3) + 3759, R(0));
            }
        } else {
            R(4) = PK_RO_3DA8;
            LFS(0, R(4) + R(7));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(5) + 1;
                STFS(R(3) + AC_SPEED_Y, 0);
                gm_set_u8(R(3) + 3759, R(0));
            }
        }
    }
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(2, R(3) + AC_SPEED_X);
    R(3) = sp + 8;
    LFS(0, PK_RO_3CB8);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80A8B914u, hle_fn_80170A00);
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 256;
    BL(0x80A8B924u, hle_fn_3_E7720);
    R(3) = R(31);
    BL(0x80A8B92Cu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A8B934u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80A8B93Cu, hle_fn_3_E7150);
    R(3) = R(31);
    BL(0x80A8B944u, hle_fn_3_E64D0);
    R(3) = R(31);
    BL(0x80A8B94Cu, hle_fn_3_E75D0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8B960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A8B968u, hle_fn_3_E6470);
}

/* 0x80A8B980: initializeState_LrSwim (daEnPuku_c::StateID_LrSwim) - (gm_en_enemies.c, puku_state_lrswim_init_8b980: daEnPuku_c StateID_LrSwim initialise: speed.x from fn_3_E70B0(this, 0), the u16 +3738 cleared) */
static void pk_initializeState_LrSwim(GM_CTX) {
    I2_FN(0x80A8B980u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A8B99Cu, hle_fn_3_E70B0);
    R(0) = 0;
    gm_set_u16(R(31) + 3738, R(0));
}

/* 0x80A8B9C0: finalizeState_LrSwim (daEnPuku_c::StateID_LrSwim) - (gm_en_enemies.c, puku_state_lrswim_final_8b9c0: daEnPuku_c StateID_LrSwim finalise: empty) */
static void pk_finalizeState_LrSwim(GM_CTX) {
}

/* 0x80A8B9D0: executeState_LrSwim (daEnPuku_c::StateID_LrSwim) - (gm_en_enemies.c, puku_state_lrswim_exec_8b9d0: daEnPuku_c StateID_LrSwim execute: doSpriteMovement; for type +3716 = 2, when fn_3_E7960 answers and fn_3_E7DA0(this, byte +853) is 0, changes to LrSrcSwim 0x80B1A370; otherwise past the limit +1568 + +1560 (facing left) or +1568 + +1564 (facing right) changes to LrTurnSwim 0x80B1A330; then fn_3_E75D0, the model +1348 vfunc +28 and the bubble timer fn_3_E6470) */
static void pk_executeState_LrSwim(GM_CTX) {
    I2_FN(0x80A8B9D0u);
    int skip_80A8BAA8 = 0;
    NV_R(30, R(3));
    BL(0x80A8B9ECu, hle_doSpriteMovement);
    R(0) = gm_u8(R(30) + 840);
    NV_R(31, 0);
    LFS(2, R(30) + 1568);
    LFS(1, R(30) + 1560);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(30) + 1564);
    FS(1, F(2) + F(1));
    FS(2, F(2) + F(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            NV_R(31, 1);
        }
    } else {
        LFS(0, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 1)) {
            NV_R(31, 1);
        }
    }
    R(0) = gm_u32(R(30) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A8BA48u, hle_fn_3_E7960);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(30) + 853);
            R(3) = R(30);
            BL(0x80A8BA5Cu, hle_fn_3_E7DA0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) skip_80A8BAA8 = 1;
            if (!skip_80A8BAA8) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = PK_BSS_A370;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A8BA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A8BAA8 = 1;
            }
        }
    }
    if (!skip_80A8BAA8) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PK_BSS_A330;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8BAA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    BL(0x80A8BAB0u, hle_fn_3_E75D0);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8BAC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A8BACCu, hle_fn_3_E6470);
}

/* 0x80A8BAF0: initializeState_LrTurnSwim (daEnPuku_c::StateID_LrTurnSwim) - (gm_en_enemies.c, puku_state_lrturnswim_init_8baf0: daEnPuku_c StateID_LrTurnSwim initialise: the u16 +3738 = 1, the direction +840 flipped) */
static void pk_initializeState_LrTurnSwim(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 1;
    gm_set_u16(R(3) + 3738, R(4));
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80A8BB10: finalizeState_LrTurnSwim (daEnPuku_c::StateID_LrTurnSwim) - (gm_en_enemies.c, puku_state_lrturnswim_final_8bb10: daEnPuku_c StateID_LrTurnSwim finalise: empty) */
static void pk_finalizeState_LrTurnSwim(GM_CTX) {
}

/* 0x80A8BB20: executeState_LrTurnSwim (daEnPuku_c::StateID_LrTurnSwim) - (gm_en_enemies.c, puku_state_lrturnswim_exec_8bb20: daEnPuku_c StateID_LrTurnSwim execute: back to LrSwim 0x80B1A2F0 once the turn fn_3_E71C0 is done; speed.x = a constant times the sine of rot.y +258 (SinFIdx); doSpriteMovement, fn_3_E75D0, the model +1348 vfunc +28, the bubble timer fn_3_E6470) */
static void pk_executeState_LrTurnSwim(GM_CTX) {
    I2_FN(0x80A8BB20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A8BB38u, hle_fn_3_E71C0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PK_BSS_A2F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8BB5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, PK_RO_3E04);
    FS(1, F(0) * F(1));
    BL(0x80A8BB7Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(0, PK_RO_3CF0);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SPEED_X, 0);
    BL(0x80A8BB94u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A8BB9Cu, hle_fn_3_E75D0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8BBB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A8BBB8u, hle_fn_3_E6470);
}

/* 0x80A8BBD0: initializeState_LrSrcSwim (daEnPuku_c::StateID_LrSrcSwim) */
static void pk_initializeState_LrSrcSwim(GM_CTX) {
    I2_FN(0x80A8BBD0u);
    R(4) = 0x80AD0000u;
    LFS(1, PK_RO_3CC0);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A8BBF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 180;
    gm_set_u32(R(31) + 3780, R(0));
}

/* 0x80A8BC10: finalizeState_LrSrcSwim (daEnPuku_c::StateID_LrSrcSwim) */
static void pk_finalizeState_LrSrcSwim(GM_CTX) {
}

/* 0x80A8BC20: executeState_LrSrcSwim (daEnPuku_c::StateID_LrSrcSwim) */
static void pk_executeState_LrSrcSwim(GM_CTX) {
    I2_FN(0x80A8BC20u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 3780);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3780, R(0));
    }
    R(3) = R(31);
    BL(0x80A8BC50u, hle_fn_3_E7150);
    R(4) = gm_u8(R(31) + 853);
    R(3) = R(31);
    BL(0x80A8BC5Cu, hle_fn_3_E7DA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = R(31);
        LFS(1, PK_RO_3DD0);
        BL(0x80A8BC74u, hle_fn_3_E7BB0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PK_BSS_A3B0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8BCE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u32(R(31) + 3780);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(5) = 0x80AD0000u;
                R(3) = R(31);
                LFS(1, PK_RO_3DD4);
                BL(0x80A8BC9Cu, hle_fn_3_E7D10);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(4) = 0x80B20000u;
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = PK_BSS_A1F0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A8BCC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PK_BSS_A3B0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8BD00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A8BD08u, hle_fn_3_E64D0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8BD1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A8BD24u, hle_fn_3_E6470);
}

/* 0x80A8BD40: initializeState_EscapeSwim (daEnPuku_c::StateID_EscapeSwim) */
static void pk_initializeState_EscapeSwim(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = PK_RO_3B90;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 840, R(0));
        gm_set_u16(R(3) + 3738, R(0));
    }
    R(0) = gm_u8(R(3) + 840);
    R(4) = PK_RO_3C30;
    LFS(2, PK_RO_3E08);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, PK_RO_3CB8);
    LFS(1, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    LFS(1, PK_RO_3CBC);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = R(3) + 1412;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base); return;
}

/* 0x80A8BD90: finalizeState_EscapeSwim (daEnPuku_c::StateID_EscapeSwim) */
static void pk_finalizeState_EscapeSwim(GM_CTX) {
}

/* 0x80A8BDA0: executeState_EscapeSwim (daEnPuku_c::StateID_EscapeSwim) */
static void pk_executeState_EscapeSwim(GM_CTX) {
    I2_FN(0x80A8BDA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, PK_RO_3CB8);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(2, R(3) + AC_SPEED_X);
    R(3) = sp + 8;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80A8BDD8u, hle_fn_80170A00);
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 512;
    BL(0x80A8BDE8u, hle_fn_3_E7720);
    R(3) = R(31);
    BL(0x80A8BDF0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A8BDF8u, hle_fn_3_E7150);
    R(3) = R(31);
    BL(0x80A8BE00u, hle_fn_3_E75D0);
    R(3) = R(31);
    BL(0x80A8BE08u, hle_fn_3_E64D0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8BE1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A8BE24u, hle_fn_3_E6470);
}

/* 0x80A8BE40: initializeState_DieFall (vtable + 0x178) */
static void pk_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A8BE40u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, PK_RO_3CC8);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        STFS(R(3) + AC_SCALE_Z, 0);
    }
    R(3) = R(31);
    BL(0x80A8BE7Cu, hle_dieFall_Begin__5dEn_cFv);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(3) = 0x80430000u;
    LFS(1, PK_RO_3CB8);
    LFS(3, D_8042C1B8);
    LFS(4, R(31) + 1044);
    LFS(2, D_8042C1BC);
    LFS(0, D_8042C1C0);
    STFS(R(31) + AC_SPEED_X, 4);
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 1);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 248, 0);
    STFS(R(31) + 252, 1);
    STFS(R(31) + 276, 3);
}

/* 0x80A8BED0: finalizeState_DieFall (vtable + 0x180) */
static void pk_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A8BEE0: executeState_DieFall (vtable + 0x17C) */
static void pk_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A8BEE0u);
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
    R(4) = PK_RO_3E0C;
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = R(5) + R(0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    R(3) = R(31);
    BL(0x80A8BF48u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A8BF50u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8BF64u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A8BF80: initializeState_DieOther (vtable + 0x1C0) */
static void pk_initializeState_DieOther(GM_CTX) {
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A8BF90: finalizeState_DieOther (vtable + 0x1C8) */
static void pk_finalizeState_DieOther(GM_CTX) {
    hle_dieOther_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A8BFA0: executeState_DieOther (vtable + 0x1C4) */
static void pk_executeState_DieOther(GM_CTX) {
    hle_fn_3_E9110(ctx, base); return;
}

/* 0x80A8BFB0: initializeState_EatOut (vtable + 0x1E4) */
static void pk_initializeState_EatOut(GM_CTX) {
    I2_FN(0x80A8BFB0u);
    NV_R(31, PK_RO_3B90);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 872);
    BL(0x80A8BFDCu, hle_search__7fBase_cFUi);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(30, R(3));
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8BFF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(29);
    gm_set_u8(R(29) + 909, R(0));
    R(4) = R(29) + 172;
    BL(0x80A8C004u, hle_fn_3_E7070);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 840);
        R(3) = PK_RO_3E10;
        LFS(0, R(30) + AC_SPEED_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, PK_RO_3CC8);
        LFS(3, R(3) + R(0));
        LFS(1, PK_RO_3CB8);
        FS(4, F(3) + F(0));
        STFS(R(29) + AC_SPEED_Y, 2);
        LFS(0, PK_RO_3E10);
        STFS(R(29) + AC_SPEED_Z, 1);
        FU(2) = FU(4) & ~0x8000000000000000ull;
        STFS(R(29) + AC_SPEED_X, 4);
        F(1) = frsp(F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + AC_SPEED_X, 3);
        }
    } else {
        R(0) = gm_u8(R(29) + 840);
        R(3) = PK_RO_3E18;
        LFS(2, R(30) + AC_SPEED_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, PK_RO_3CB8);
        LFS(3, R(3) + R(0));
        STFS(R(29) + AC_SPEED_Y, 1);
        FS(2, F(3) + F(2));
        LFS(0, PK_RO_3E18);
        STFS(R(29) + AC_SPEED_Z, 1);
        STFS(R(29) + AC_SPEED_X, 2);
        FU(2) = FU(2) & ~0x8000000000000000ull;
        F(1) = frsp(F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + AC_SPEED_X, 3);
        }
    }
    R(0) = gm_u8(R(29) + 840);
    R(3) = 0x80430000u;
    R(6) = 5;
    R(8) = 0;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = D_8042C1A4;
    R(3) = (uint32_t)gm_s16(R(3) + R(0));
    R(0) = 60;
    gm_set_u16(R(29) + AC_ANGLE_Y, R(3));
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = PK_RO_3C58;
    gm_set_u16(R(29) + 1120, R(6));
    R(6) = 0;
    R(7) = 0;
    gm_set_u8(R(29) + 1122, R(8));
    gm_set_u32(R(29) + 3672, R(0));
    BL(0x80A8C0DCu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x80A8C100: finalizeState_EatOut (vtable + 0x1EC) */
static void pk_finalizeState_EatOut(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 876, R(0));
}

/* 0x80A8C110: executeState_EatOut (vtable + 0x1E8) */
static void pk_executeState_EatOut(GM_CTX) {
    I2_FN(0x80A8C110u);
    int skip_80A8C2A8 = 0;
    R(4) = R(3) + 172;
    NV_R(31, PK_RO_3B90);
    NV_R(30, PK_BSS_A120);
    NV_R(29, 0);
    NV_R(28, R(3));
    BL(0x80A8C14Cu, hle_fn_3_E7070);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, 1);
    }
    R(3) = gm_u32(R(28) + 3672);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(28) + 3672, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80A8C17Cu, hle_HandleYSpeed);
        R(0) = gm_u8(R(28) + 1122);
        R(3) = PK_RO_3E20;
        R(4) = (uint32_t)gm_s16(R(28) + AC_ANGLE_X);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        R(0) = R(4) + R(0);
        gm_set_u16(R(28) + AC_ANGLE_X, R(0));
    } else {
        R(0) = gm_u8(R(28) + 1122);
        R(3) = PK_RO_3E24;
        R(4) = (uint32_t)gm_s16(R(28) + AC_ANGLE_X);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        R(0) = R(4) + R(0);
        gm_set_u16(R(28) + AC_ANGLE_X, R(0));
    }
    R(3) = R(28);
    BL(0x80A8C1C0u, hle_doSpriteMovement);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28) + 492;
        BL(0x80A8C1D0u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80A8C1E0u, hle_fn_3_E6E10);
            R(5) = gm_u8(R(28) + 840);
            R(4) = PK_RO_3BF8;
            LFS(2, PK_RO_3CBC);
            R(3) = R(28);
            R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
            LFS(3, PK_RO_3CE8);
            LFS(1, R(4) + R(0));
            LFS(4, PK_RO_3CEC);
            R(4) = gm_u8(R(28) + 909);
            BL(0x80A8C208u, hle_fn_3_E6790);
        }
    } else {
        R(0) = gm_u32(R(28) + 3672);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80A8C220u, hle_fn_3_E6E10);
            R(0) = 0;
            gm_set_u16(R(28) + AC_ANGLE_X, R(0));
            R(3) = R(28);
            R(4) = 0;
            BL(0x80A8C234u, hle_fn_3_E70B0);
            R(0) = gm_u32(R(28) + 3688);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(3) = R(28);
                R(4) = PK_BSS_A130;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A8C258u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x8u);
                    if (!CR_BIT(ctx, 2)) skip_80A8C2A8 = 1;
                }
                if (!skip_80A8C2A8) {
                    R(0) = gm_u8(R(28) + 840);
                    R(4) = PK_RO_3BF8;
                    LFS(0, PK_RO_3CB8);
                    R(3) = R(28);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    STFS(R(28) + AC_SPEED_Y, 0);
                    LFS(1, R(4) + R(0));
                    R(4) = PK_BSS_A170;
                    STFS(R(28) + AC_SPEED_X, 1);
                    STFS(R(28) + AC_SPEED_Z, 0);
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A8C2A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(28) + AC_POS_X);
                    R(3) = R(28);
                    STFS(R(28) + 1568, 0);
                    R(4) = PK_BSS_A2F0;
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A8C2D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0x4u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(28) + 840);
                        R(4) = PK_RO_3BF8;
                        LFS(0, PK_RO_3CB8);
                        R(3) = R(28);
                        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        STFS(R(28) + AC_SPEED_Y, 0);
                        LFS(1, R(4) + R(0));
                        R(4) = PK_BSS_A130;
                        STFS(R(28) + AC_SPEED_X, 1);
                        STFS(R(28) + AC_SPEED_Z, 0);
                        R(12) = gm_u32(R(28) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A8C314u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x5u);
                        if (CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(28) + FB_VTABLE);
                            R(3) = R(28);
                            R(4) = PK_BSS_A270;
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A8C338u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            cr_cmp_u(ctx, 0, R(0), 0x7u);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(R(28) + 840);
                                R(4) = PK_RO_3BF8;
                                LFS(0, PK_RO_3CB8);
                                R(3) = R(28);
                                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                STFS(R(28) + AC_SPEED_Y, 0);
                                LFS(1, R(4) + R(0));
                                R(4) = PK_BSS_A170;
                                STFS(R(28) + AC_SPEED_X, 1);
                                STFS(R(28) + AC_SPEED_Z, 0);
                                R(12) = gm_u32(R(28) + FB_VTABLE);
                                R(12) = gm_u32(R(12) + 212);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A8C37Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            } else {
                                R(12) = gm_u32(R(28) + FB_VTABLE);
                                R(3) = R(28);
                                R(4) = PK_BSS_A130;
                                R(12) = gm_u32(R(12) + 212);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A8C398u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x80A8C3C0: initializeState_Ice (vtable + 0x1FC) */
static void pk_initializeState_Ice(GM_CTX) {
    I2_FN(0x80A8C3C0u);
    NV_R(31, R(3));
    BL(0x80A8C3D8u, hle_ice_Begin__5dEn_cFv);
    R(0) = 0;
    gm_set_u32(R(31) + 3768, R(0));
    gm_set_u32(R(31) + 3764, R(0));
}

/* 0x80A8C400: finalizeState_Ice (vtable + 0x204) */
static void pk_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A8C410: executeState_Ice (vtable + 0x200) */
static void pk_executeState_Ice(GM_CTX) {
    I2_FN(0x80A8C410u);
    gptr sp = gm_frame_sp;
    int skip_80A8C564 = 0;
    int skip_80A8C578 = 0;
    NV_R(29, R(3));
    R(3) = R(3) + 1156;
    BL(0x80A8C434u, manageProc__9dIceMng_cFv_800B8EE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 564);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8C464u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(29) + 3716);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 156);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8C4B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 568);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8C4CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 568);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8C484u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = PK_BSS_A1B0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8C4A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 3716);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u32(R(29) + 3764, R(0));
                R(3) = R(29);
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 156);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A8C4F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(30, gm_u32(R(29) + 1180));
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                if (CR_BIT(ctx, 2)) skip_80A8C578 = 1;
                if (!skip_80A8C578) {
                    R(3) = R(29) + 1156;
                    BL(0x80A8C510u, breakEffect__9dIceMng_cFv_800B8BB0);
                    R(4) = 0x80430000u;
                    R(3) = sp + 8;
                    NV_R(31, gm_u32(D_80429D60));
                    R(4) = R(29) + 172;
                    BL(0x80A8C524u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(31);
                    R(5) = sp + 8;
                    R(4) = 620;
                    R(6) = 0;
                    BL(0x80A8C538u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(29) + FB_VTABLE);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 328);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A8C560u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A8C578 = 1;
                    }
                    if (!skip_80A8C578) {
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
                        if (CR_BIT(ctx, 2)) skip_80A8C564 = 1;
                        if (!skip_80A8C564) {
                            skip_80A8C578 = 1;
                        }
                    }
                }
            }
            if (!skip_80A8C564 && !skip_80A8C578) {
                skip_80A8C578 = 1;
            }
            if (!skip_80A8C578) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 332);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A8C578u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(0) = gm_u32(R(29) + 3716);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 1160);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 3768);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80AD0000u;
                R(0) = 1;
                LFS(1, PK_RO_3CC8);
                R(3) = R(29) + 1472;
                gm_set_u32(R(29) + 3764, R(0));
                R(4) = 0;
                BL(0x80A8C5B8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
            }
        }
    }
    R(3) = R(29);
    BL(0x80A8C5C0u, hle_fn_3_E7A10);
}

/* 0x80A8C5E0: dtor (vtable + 0x48) - (gm_en_enemies.c, puku_dtor_8c5e0: daEnPuku_c destructor: the anmTexPat_c +1472, anim +1412, model +1348 and heap allocator +1316 destroyed, then dEn_c's destructor; freed when r4 > 0; returns this) */
static void pk_dtor(GM_CTX) {
    I2_FN(0x80A8C5E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1472;
        BL(0x80A8C610u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A8C620u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A8C62Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A8C638u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A8C644u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8C654u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A8C670: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, puku_static_init_8c670: static initialiser of daEnPuku_c: the sFStateID_c states (vtable 0x80B03D7C, functions from 0x80B03958) Swim 0x80B1A130, SrcSwim, HellSrcSwim, HellSrcReturn, ReverseSrcSwim, WaterWait, WaterMove, LrSwim 0x80B1A2F0, LrTurnSwim, LrSrcSwim, EscapeSwim 0x80B1A3B0 (64 bytes apart), then the sFStateVirtualID_c states (vtable 0x80B03D48) DieFall 0x80B1A3EC, DieOther 0x80B1A42C, EatOut 0x80B1A46C, Ice 0x80B1A4AC with their dEn_c bases from fn_3_EA530..fn_3_EA500, each named (0x80B03B74..) and registered for destruction) */
static void pk_staticInit(GM_CTX) {
    I2_FN(0x80A8C670u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B00000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, PK_PROFILE);
    R(3) = PK_PTMF;
    NV_R(25, gm_u32(PK_PTMF));
    R(6) = PK_PTMF + 12;
    R(5) = PK_PTMF + 24;
    R(12) = gm_u32(PK_PTMF + 4);
    NV_R(29, PK_BSS_A120);
    R(11) = gm_u32(PK_PTMF + 8);
    R(4) = PK_STR_SWIM;
    R(10) = gm_u32(PK_PTMF + 12);
    R(3) = PK_BSS_A130;
    R(9) = gm_u32(PK_PTMF + 16);
    R(8) = gm_u32(PK_PTMF + 20);
    R(7) = gm_u32(PK_PTMF + 24);
    R(6) = gm_u32(PK_PTMF + 28);
    R(0) = gm_u32(PK_PTMF + 32);
    gm_set_u32(sp + 512, R(25));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x80A8C6F4u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B00000u);
    R(3) = PK_BSS_A130;
    NV_R(25, gm_u32(sp + 536));
    NV_R(31, PK_DATA_3D7C);
    R(12) = gm_u32(sp + 540);
    NV_R(30, 0x80A90000u);
    R(11) = gm_u32(sp + 544);
    R(4) = D_80A8D210;
    R(10) = gm_u32(sp + 524);
    R(5) = PK_BSS_A120;
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(PK_BSS_A130, R(31));
    gm_set_u32(PK_BSS_A13C, R(25));
    gm_set_u32(PK_BSS_A140, R(12));
    gm_set_u32(PK_BSS_A144, R(11));
    gm_set_u32(PK_BSS_A148, R(10));
    gm_set_u32(PK_BSS_A14C, R(9));
    gm_set_u32(PK_BSS_A150, R(8));
    gm_set_u32(PK_BSS_A154, R(7));
    gm_set_u32(PK_BSS_A158, R(6));
    gm_set_u32(PK_BSS_A15C, R(0));
    BL(0x80A8C75Cu, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 36;
    R(6) = PK_PTMF + 48;
    R(5) = PK_PTMF + 60;
    NV_R(25, gm_u32(PK_PTMF + 36));
    R(12) = gm_u32(PK_PTMF + 40);
    R(4) = PK_STR_SRCSWIM;
    R(11) = gm_u32(PK_PTMF + 44);
    R(3) = PK_BSS_A170;
    R(10) = gm_u32(PK_PTMF + 48);
    R(9) = gm_u32(PK_PTMF + 52);
    R(8) = gm_u32(PK_PTMF + 56);
    R(7) = gm_u32(PK_PTMF + 60);
    R(6) = gm_u32(PK_PTMF + 64);
    R(0) = gm_u32(PK_PTMF + 68);
    gm_set_u32(sp + 476, R(25));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x80A8C7BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A170;
    NV_R(25, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 508);
    R(5) = PK_BSS_A160;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(PK_BSS_A170, R(31));
    gm_set_u32(PK_BSS_A17C, R(25));
    gm_set_u32(PK_BSS_A180, R(12));
    gm_set_u32(PK_BSS_A184, R(11));
    gm_set_u32(PK_BSS_A188, R(10));
    gm_set_u32(PK_BSS_A18C, R(9));
    gm_set_u32(PK_BSS_A190, R(8));
    gm_set_u32(PK_BSS_A194, R(7));
    gm_set_u32(PK_BSS_A198, R(6));
    gm_set_u32(PK_BSS_A19C, R(0));
    BL(0x80A8C818u, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 72;
    R(6) = PK_PTMF + 84;
    R(5) = PK_PTMF + 96;
    NV_R(25, gm_u32(PK_PTMF + 72));
    R(12) = gm_u32(PK_PTMF + 76);
    R(4) = PK_STR_HELLSRCSWIM;
    R(11) = gm_u32(PK_PTMF + 80);
    R(3) = PK_BSS_A1B0;
    R(10) = gm_u32(PK_PTMF + 84);
    R(9) = gm_u32(PK_PTMF + 88);
    R(8) = gm_u32(PK_PTMF + 92);
    R(7) = gm_u32(PK_PTMF + 96);
    R(6) = gm_u32(PK_PTMF + 100);
    R(0) = gm_u32(PK_PTMF + 104);
    gm_set_u32(sp + 440, R(25));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x80A8C878u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A1B0;
    NV_R(25, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 472);
    R(5) = PK_BSS_A1A0;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(PK_BSS_A1B0, R(31));
    gm_set_u32(PK_BSS_A1BC, R(25));
    gm_set_u32(PK_BSS_A1C0, R(12));
    gm_set_u32(PK_BSS_A1C4, R(11));
    gm_set_u32(PK_BSS_A1C8, R(10));
    gm_set_u32(PK_BSS_A1CC, R(9));
    gm_set_u32(PK_BSS_A1D0, R(8));
    gm_set_u32(PK_BSS_A1D4, R(7));
    gm_set_u32(PK_BSS_A1D8, R(6));
    gm_set_u32(PK_BSS_A1DC, R(0));
    BL(0x80A8C8D4u, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 108;
    R(6) = PK_PTMF + 120;
    R(5) = PK_PTMF + 132;
    NV_R(25, gm_u32(PK_PTMF + 108));
    R(12) = gm_u32(PK_PTMF + 112);
    R(4) = PK_STR_HELLSRCRETURN;
    R(11) = gm_u32(PK_PTMF + 116);
    R(3) = PK_BSS_A1F0;
    R(10) = gm_u32(PK_PTMF + 120);
    R(9) = gm_u32(PK_PTMF + 124);
    R(8) = gm_u32(PK_PTMF + 128);
    R(7) = gm_u32(PK_PTMF + 132);
    R(6) = gm_u32(PK_PTMF + 136);
    R(0) = gm_u32(PK_PTMF + 140);
    gm_set_u32(sp + 404, R(25));
    gm_set_u32(sp + 408, R(12));
    gm_set_u32(sp + 412, R(11));
    gm_set_u32(sp + 416, R(10));
    gm_set_u32(sp + 420, R(9));
    gm_set_u32(sp + 424, R(8));
    gm_set_u32(sp + 428, R(7));
    gm_set_u32(sp + 432, R(6));
    gm_set_u32(sp + 436, R(0));
    BL(0x80A8C934u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A1F0;
    NV_R(25, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 436);
    R(5) = PK_BSS_A1E0;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(PK_BSS_A1F0, R(31));
    gm_set_u32(PK_BSS_A1FC, R(25));
    gm_set_u32(PK_BSS_A200, R(12));
    gm_set_u32(PK_BSS_A204, R(11));
    gm_set_u32(PK_BSS_A208, R(10));
    gm_set_u32(PK_BSS_A20C, R(9));
    gm_set_u32(PK_BSS_A210, R(8));
    gm_set_u32(PK_BSS_A214, R(7));
    gm_set_u32(PK_BSS_A218, R(6));
    gm_set_u32(PK_BSS_A21C, R(0));
    BL(0x80A8C990u, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 144;
    R(6) = PK_PTMF + 156;
    R(5) = PK_PTMF + 168;
    NV_R(25, gm_u32(PK_PTMF + 144));
    R(12) = gm_u32(PK_PTMF + 148);
    R(4) = PK_STR_REVERSESRCSWIM;
    R(11) = gm_u32(PK_PTMF + 152);
    R(3) = PK_BSS_A230;
    R(10) = gm_u32(PK_PTMF + 156);
    R(9) = gm_u32(PK_PTMF + 160);
    R(8) = gm_u32(PK_PTMF + 164);
    R(7) = gm_u32(PK_PTMF + 168);
    R(6) = gm_u32(PK_PTMF + 172);
    R(0) = gm_u32(PK_PTMF + 176);
    gm_set_u32(sp + 368, R(25));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x80A8C9F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A230;
    NV_R(25, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 400);
    R(5) = PK_BSS_A220;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(PK_BSS_A230, R(31));
    gm_set_u32(PK_BSS_A23C, R(25));
    gm_set_u32(PK_BSS_A240, R(12));
    gm_set_u32(PK_BSS_A244, R(11));
    gm_set_u32(PK_BSS_A248, R(10));
    gm_set_u32(PK_BSS_A24C, R(9));
    gm_set_u32(PK_BSS_A250, R(8));
    gm_set_u32(PK_BSS_A254, R(7));
    gm_set_u32(PK_BSS_A258, R(6));
    gm_set_u32(PK_BSS_A25C, R(0));
    BL(0x80A8CA4Cu, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 180;
    R(6) = PK_PTMF + 192;
    R(5) = PK_PTMF + 204;
    NV_R(25, gm_u32(PK_PTMF + 180));
    R(12) = gm_u32(PK_PTMF + 184);
    R(4) = PK_STR_WATERWAIT;
    R(11) = gm_u32(PK_PTMF + 188);
    R(3) = PK_BSS_A270;
    R(10) = gm_u32(PK_PTMF + 192);
    R(9) = gm_u32(PK_PTMF + 196);
    R(8) = gm_u32(PK_PTMF + 200);
    R(7) = gm_u32(PK_PTMF + 204);
    R(6) = gm_u32(PK_PTMF + 208);
    R(0) = gm_u32(PK_PTMF + 212);
    gm_set_u32(sp + 332, R(25));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x80A8CAACu, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A270;
    NV_R(25, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 364);
    R(5) = PK_BSS_A260;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(PK_BSS_A270, R(31));
    gm_set_u32(PK_BSS_A27C, R(25));
    gm_set_u32(PK_BSS_A280, R(12));
    gm_set_u32(PK_BSS_A284, R(11));
    gm_set_u32(PK_BSS_A288, R(10));
    gm_set_u32(PK_BSS_A28C, R(9));
    gm_set_u32(PK_BSS_A290, R(8));
    gm_set_u32(PK_BSS_A294, R(7));
    gm_set_u32(PK_BSS_A298, R(6));
    gm_set_u32(PK_BSS_A29C, R(0));
    BL(0x80A8CB08u, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 216;
    R(6) = PK_PTMF + 228;
    R(5) = PK_PTMF + 240;
    NV_R(25, gm_u32(PK_PTMF + 216));
    R(12) = gm_u32(PK_PTMF + 220);
    R(4) = PK_STR_WATERMOVE;
    R(11) = gm_u32(PK_PTMF + 224);
    R(3) = PK_BSS_A2B0;
    R(10) = gm_u32(PK_PTMF + 228);
    R(9) = gm_u32(PK_PTMF + 232);
    R(8) = gm_u32(PK_PTMF + 236);
    R(7) = gm_u32(PK_PTMF + 240);
    R(6) = gm_u32(PK_PTMF + 244);
    R(0) = gm_u32(PK_PTMF + 248);
    gm_set_u32(sp + 296, R(25));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80A8CB68u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A2B0;
    NV_R(25, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 328);
    R(5) = PK_BSS_A2A0;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(PK_BSS_A2B0, R(31));
    gm_set_u32(PK_BSS_A2BC, R(25));
    gm_set_u32(PK_BSS_A2C0, R(12));
    gm_set_u32(PK_BSS_A2C4, R(11));
    gm_set_u32(PK_BSS_A2C8, R(10));
    gm_set_u32(PK_BSS_A2CC, R(9));
    gm_set_u32(PK_BSS_A2D0, R(8));
    gm_set_u32(PK_BSS_A2D4, R(7));
    gm_set_u32(PK_BSS_A2D8, R(6));
    gm_set_u32(PK_BSS_A2DC, R(0));
    BL(0x80A8CBC4u, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 252;
    R(6) = PK_PTMF + 264;
    R(5) = PK_PTMF + 276;
    NV_R(25, gm_u32(PK_PTMF + 252));
    R(12) = gm_u32(PK_PTMF + 256);
    R(4) = PK_STR_LRSWIM;
    R(11) = gm_u32(PK_PTMF + 260);
    R(3) = PK_BSS_A2F0;
    R(10) = gm_u32(PK_PTMF + 264);
    R(9) = gm_u32(PK_PTMF + 268);
    R(8) = gm_u32(PK_PTMF + 272);
    R(7) = gm_u32(PK_PTMF + 276);
    R(6) = gm_u32(PK_PTMF + 280);
    R(0) = gm_u32(PK_PTMF + 284);
    gm_set_u32(sp + 260, R(25));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A8CC24u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A2F0;
    NV_R(25, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 292);
    R(5) = PK_BSS_A2E0;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(PK_BSS_A2F0, R(31));
    gm_set_u32(PK_BSS_A2FC, R(25));
    gm_set_u32(PK_BSS_A300, R(12));
    gm_set_u32(PK_BSS_A304, R(11));
    gm_set_u32(PK_BSS_A308, R(10));
    gm_set_u32(PK_BSS_A30C, R(9));
    gm_set_u32(PK_BSS_A310, R(8));
    gm_set_u32(PK_BSS_A314, R(7));
    gm_set_u32(PK_BSS_A318, R(6));
    gm_set_u32(PK_BSS_A31C, R(0));
    BL(0x80A8CC80u, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 288;
    R(6) = PK_PTMF + 300;
    R(5) = PK_PTMF + 312;
    NV_R(25, gm_u32(PK_PTMF + 288));
    R(12) = gm_u32(PK_PTMF + 292);
    R(4) = PK_STR_LRTURNSWIM;
    R(11) = gm_u32(PK_PTMF + 296);
    R(3) = PK_BSS_A330;
    R(10) = gm_u32(PK_PTMF + 300);
    R(9) = gm_u32(PK_PTMF + 304);
    R(8) = gm_u32(PK_PTMF + 308);
    R(7) = gm_u32(PK_PTMF + 312);
    R(6) = gm_u32(PK_PTMF + 316);
    R(0) = gm_u32(PK_PTMF + 320);
    gm_set_u32(sp + 224, R(25));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A8CCE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A330;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 256);
    R(5) = PK_BSS_A320;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(PK_BSS_A330, R(31));
    gm_set_u32(PK_BSS_A33C, R(25));
    gm_set_u32(PK_BSS_A340, R(12));
    gm_set_u32(PK_BSS_A344, R(11));
    gm_set_u32(PK_BSS_A348, R(10));
    gm_set_u32(PK_BSS_A34C, R(9));
    gm_set_u32(PK_BSS_A350, R(8));
    gm_set_u32(PK_BSS_A354, R(7));
    gm_set_u32(PK_BSS_A358, R(6));
    gm_set_u32(PK_BSS_A35C, R(0));
    BL(0x80A8CD3Cu, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 324;
    R(6) = PK_PTMF + 336;
    R(5) = PK_PTMF + 348;
    NV_R(25, gm_u32(PK_PTMF + 324));
    R(12) = gm_u32(PK_PTMF + 328);
    R(4) = PK_STR_LRSRCSWIM;
    R(11) = gm_u32(PK_PTMF + 332);
    R(3) = PK_BSS_A370;
    R(10) = gm_u32(PK_PTMF + 336);
    R(9) = gm_u32(PK_PTMF + 340);
    R(8) = gm_u32(PK_PTMF + 344);
    R(7) = gm_u32(PK_PTMF + 348);
    R(6) = gm_u32(PK_PTMF + 352);
    R(0) = gm_u32(PK_PTMF + 356);
    gm_set_u32(sp + 188, R(25));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A8CD9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A370;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 220);
    R(5) = PK_BSS_A360;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(PK_BSS_A370, R(31));
    gm_set_u32(PK_BSS_A37C, R(25));
    gm_set_u32(PK_BSS_A380, R(12));
    gm_set_u32(PK_BSS_A384, R(11));
    gm_set_u32(PK_BSS_A388, R(10));
    gm_set_u32(PK_BSS_A38C, R(9));
    gm_set_u32(PK_BSS_A390, R(8));
    gm_set_u32(PK_BSS_A394, R(7));
    gm_set_u32(PK_BSS_A398, R(6));
    gm_set_u32(PK_BSS_A39C, R(0));
    BL(0x80A8CDF8u, __register_global_object_809A2E40);
    R(3) = PK_PTMF + 360;
    R(6) = PK_PTMF + 372;
    R(5) = PK_PTMF + 384;
    NV_R(25, gm_u32(PK_PTMF + 360));
    R(12) = gm_u32(PK_PTMF + 364);
    R(4) = PK_STR_ESCAPESWIM;
    R(11) = gm_u32(PK_PTMF + 368);
    R(3) = PK_BSS_A3B0;
    R(10) = gm_u32(PK_PTMF + 372);
    R(9) = gm_u32(PK_PTMF + 376);
    R(8) = gm_u32(PK_PTMF + 380);
    R(7) = gm_u32(PK_PTMF + 384);
    R(6) = gm_u32(PK_PTMF + 388);
    R(0) = gm_u32(PK_PTMF + 392);
    gm_set_u32(sp + 152, R(25));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A8CE58u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A3B0;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A8D210;
    R(11) = gm_u32(sp + 184);
    R(5) = PK_BSS_A3A0;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(PK_BSS_A3B0, R(31));
    gm_set_u32(PK_BSS_A3BC, R(25));
    gm_set_u32(PK_BSS_A3C0, R(12));
    gm_set_u32(PK_BSS_A3C4, R(11));
    gm_set_u32(PK_BSS_A3C8, R(10));
    gm_set_u32(PK_BSS_A3CC, R(9));
    gm_set_u32(PK_BSS_A3D0, R(8));
    gm_set_u32(PK_BSS_A3D4, R(7));
    gm_set_u32(PK_BSS_A3D8, R(6));
    gm_set_u32(PK_BSS_A3DC, R(0));
    BL(0x80A8CEB4u, __register_global_object_809A2E40);
    R(5) = PK_DATA_3AE4;
    R(4) = PK_DATA_3AF0;
    R(3) = PK_DATA_3AFC;
    R(11) = gm_u32(PK_DATA_3AE4);
    R(10) = gm_u32(PK_DATA_3AE8);
    NV_R(25, PK_STR_DIEFALL);
    R(9) = gm_u32(PK_DATA_3AEC);
    R(8) = gm_u32(PK_DATA_3AF0);
    R(7) = gm_u32(PK_DATA_3AF4);
    R(6) = gm_u32(PK_DATA_3AF8);
    R(5) = gm_u32(PK_DATA_3AFC);
    R(4) = gm_u32(PK_DATA_3B00);
    R(0) = gm_u32(PK_DATA_3B04);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A8CF10u, hle_fn_3_EA530);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = PK_BSS_A3EC;
    BL(0x80A8CF20u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A3EC;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    NV_R(30, 0x80B00000u);
    R(11) = gm_u32(sp + 148);
    NV_R(30, PK_DATA_3D48);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80A90000u);
    R(9) = gm_u32(sp + 132);
    R(4) = D_80A8D270;
    R(8) = gm_u32(sp + 136);
    R(5) = PK_BSS_A3E0;
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(PK_BSS_A3F8, R(25));
    gm_set_u32(PK_BSS_A3FC, R(12));
    gm_set_u32(PK_BSS_A400, R(11));
    gm_set_u32(PK_BSS_A404, R(10));
    gm_set_u32(PK_BSS_A408, R(9));
    gm_set_u32(PK_BSS_A40C, R(8));
    gm_set_u32(PK_BSS_A410, R(7));
    gm_set_u32(PK_BSS_A414, R(6));
    gm_set_u32(PK_BSS_A418, R(0));
    gm_set_u32(PK_BSS_A3EC, R(30));
    gm_set_u32(PK_BSS_A41C, R(26));
    BL(0x80A8CF8Cu, __register_global_object_809A2E40);
    R(5) = PK_DATA_3B08;
    R(4) = PK_DATA_3B14;
    R(3) = PK_DATA_3B20;
    R(11) = gm_u32(PK_DATA_3B08);
    R(10) = gm_u32(PK_DATA_3B0C);
    NV_R(27, PK_STR_DIEOTHER);
    R(9) = gm_u32(PK_DATA_3B10);
    R(8) = gm_u32(PK_DATA_3B14);
    R(7) = gm_u32(PK_DATA_3B18);
    R(6) = gm_u32(PK_DATA_3B1C);
    R(5) = gm_u32(PK_DATA_3B20);
    R(4) = gm_u32(PK_DATA_3B24);
    R(0) = gm_u32(PK_DATA_3B28);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A8CFE8u, hle_fn_3_EA520);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = PK_BSS_A42C;
    BL(0x80A8CFF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A42C;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A8D270;
    R(11) = gm_u32(sp + 112);
    R(5) = PK_BSS_A420;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(PK_BSS_A438, R(26));
    gm_set_u32(PK_BSS_A43C, R(12));
    gm_set_u32(PK_BSS_A440, R(11));
    gm_set_u32(PK_BSS_A444, R(10));
    gm_set_u32(PK_BSS_A448, R(9));
    gm_set_u32(PK_BSS_A44C, R(8));
    gm_set_u32(PK_BSS_A450, R(7));
    gm_set_u32(PK_BSS_A454, R(6));
    gm_set_u32(PK_BSS_A458, R(0));
    gm_set_u32(PK_BSS_A42C, R(30));
    gm_set_u32(PK_BSS_A45C, R(25));
    BL(0x80A8D058u, __register_global_object_809A2E40);
    R(5) = PK_DATA_3B2C;
    R(4) = PK_DATA_3B38;
    R(3) = PK_DATA_3B44;
    R(11) = gm_u32(PK_DATA_3B2C);
    R(10) = gm_u32(PK_DATA_3B30);
    NV_R(27, PK_STR_EATOUT);
    R(9) = gm_u32(PK_DATA_3B34);
    R(8) = gm_u32(PK_DATA_3B38);
    R(7) = gm_u32(PK_DATA_3B3C);
    R(6) = gm_u32(PK_DATA_3B40);
    R(5) = gm_u32(PK_DATA_3B44);
    R(4) = gm_u32(PK_DATA_3B48);
    R(0) = gm_u32(PK_DATA_3B4C);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A8D0B4u, hle_fn_3_EA510);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = PK_BSS_A46C;
    BL(0x80A8D0C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A46C;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A8D270;
    R(11) = gm_u32(sp + 76);
    R(5) = PK_BSS_A460;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(PK_BSS_A478, R(27));
    gm_set_u32(PK_BSS_A47C, R(12));
    gm_set_u32(PK_BSS_A480, R(11));
    gm_set_u32(PK_BSS_A484, R(10));
    gm_set_u32(PK_BSS_A488, R(9));
    gm_set_u32(PK_BSS_A48C, R(8));
    gm_set_u32(PK_BSS_A490, R(7));
    gm_set_u32(PK_BSS_A494, R(6));
    gm_set_u32(PK_BSS_A498, R(0));
    gm_set_u32(PK_BSS_A46C, R(30));
    gm_set_u32(PK_BSS_A49C, R(26));
    BL(0x80A8D124u, __register_global_object_809A2E40);
    R(5) = PK_DATA_3B50;
    R(4) = PK_DATA_3B5C;
    R(3) = PK_DATA_3B68;
    R(11) = gm_u32(PK_DATA_3B50);
    R(10) = gm_u32(PK_DATA_3B54);
    NV_R(27, PK_STR_ICE);
    R(9) = gm_u32(PK_DATA_3B58);
    R(8) = gm_u32(PK_DATA_3B5C);
    R(7) = gm_u32(PK_DATA_3B60);
    R(6) = gm_u32(PK_DATA_3B64);
    R(5) = gm_u32(PK_DATA_3B68);
    R(4) = gm_u32(PK_DATA_3B6C);
    R(0) = gm_u32(PK_DATA_3B70);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A8D180u, hle_fn_3_EA500);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = PK_BSS_A4AC;
    BL(0x80A8D190u, hle___ct__12dStateBase_cFPCc);
    R(3) = PK_BSS_A4AC;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A8D270;
    R(11) = gm_u32(sp + 40);
    R(5) = PK_BSS_A4A0;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(PK_BSS_A4B8, R(27));
    gm_set_u32(PK_BSS_A4BC, R(12));
    gm_set_u32(PK_BSS_A4C0, R(11));
    gm_set_u32(PK_BSS_A4C4, R(10));
    gm_set_u32(PK_BSS_A4C8, R(9));
    gm_set_u32(PK_BSS_A4CC, R(8));
    gm_set_u32(PK_BSS_A4D0, R(7));
    gm_set_u32(PK_BSS_A4D4, R(6));
    gm_set_u32(PK_BSS_A4D8, R(0));
    gm_set_u32(PK_BSS_A4AC, R(30));
    gm_set_u32(PK_BSS_A4DC, R(28));
    BL(0x80A8D1F0u, __register_global_object_809A2E40);
    R(11) = sp + 592;
}

/* 0x80A8D2D0: a state's base StateID (sFStateVirtualID_c: returns lbl_80358004, 0x80358004) - (gm_en_enemies.c, puku_base_state_ice_8d2d0: returns the state at 0x80358004 (dEn_c's ice state), the base of daEnPuku_c::StateID_Ice) */
static void pk_superID_Ice(GM_CTX) {
    R(3) = D_80358004;
}

/* 0x80A8D2E0: a state's base StateID (sFStateVirtualID_c: returns lbl_80358104, 0x80358104) - (gm_en_enemies.c, puku_base_state_eatout_8d2e0: returns the state at 0x80358104, the base of daEnPuku_c::StateID_EatOut) */
static void pk_superID_EatOut(GM_CTX) {
    R(3) = D_80358104;
}

/* 0x80A8D2F0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieOther__5dEn_c, 0x80357D74) - (gm_en_enemies.c, puku_base_state_dieother_8d2f0: returns dEn_c::StateID_DieOther 0x80357D74, the base of daEnPuku_c::StateID_DieOther) */
static void pk_superID_DieOther(GM_CTX) {
    R(3) = D_80357D74;
}

/* 0x80A8D300: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, puku_base_state_diefall_8d300: returns dEn_c::StateID_DieFall 0x80357BF4, the base of daEnPuku_c::StateID_DieFall) */
static void pk_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en14_test_hook(GM_CTX);   /* (below: RT_TEST_EN14, RT_GM_SELFTEST=en14) */
GM_HLE_INT (fn_3_D7DB0, A(0), OPT_SIZE) { opt_build(GM_PASS); }
GM_HLE_VOID(fn_3_D7ED0, A(0), OPT_SIZE) { opt_vf290(GM_PASS); }
GM_HLE_INT (fn_3_D7EE0, A(0), OPT_SIZE) { opt_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D7FC0, A(0), RTB_SIZE) { rtb_build(GM_PASS); }
GM_HLE_INT (fn_3_D8040, A(0), RTB_SIZE) { rtb_create(GM_PASS); }
GM_HLE_INT (fn_3_D82B0, A(0), RTB_SIZE) { rtb_execute(GM_PASS); }
GM_HLE_INT (fn_3_D83C0, A(0), RTB_SIZE) { rtb_draw(GM_PASS); }
GM_HLE_INT (fn_3_D83D0, A(0), RTB_SIZE) { rtb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_D8430, A(0), RTB_SIZE) { rtb_fB200(GM_PASS); }
GM_HLE_VOID(fn_3_D8540, A(0), RTB_SIZE) { rtb_fB310(GM_PASS); }
GM_HLE_VOID(fn_3_D8610, A(0), RTB_SIZE) { rtb_calledWhenUpMoveDiffExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_D8620, A(0), RTB_SIZE) { rtb_calledWhenDownMoveDiffExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_D8630, A(0), RTB_SIZE) { rtb_fB400(GM_PASS); }
GM_HLE_VOID(fn_3_D86A0, A(0), RTB_SIZE) { rtb_fB470(GM_PASS); }
GM_HLE_VOID(fn_3_D8730, A(0), RTB_SIZE) { rtb_fB500(GM_PASS); }
GM_HLE_VOID(fn_3_D8810, A(0), RTB_SIZE) { rtb_fB5E0(GM_PASS); }
GM_HLE_VOID(fn_3_D8950, A(0), RTB_SIZE) { rtb_initializeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_D8960, A(0), RTB_SIZE) { rtb_finalizeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_D8970, A(0), RTB_SIZE) { rtb_executeState_SearchID(GM_PASS); }
GM_HLE_VOID(fn_3_D89D0, A(0), RTB_SIZE) { rtb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_D89E0, A(0), RTB_SIZE) { rtb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_D89F0, A(0), RTB_SIZE) { rtb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_D8A34, A(0), RTB_SIZE) { rtb_fB804(GM_PASS); }
GM_HLE_VOID(fn_3_D8A40, A(0), RTB_SIZE) { rtb_initializeState_MoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_D8A50, A(0), RTB_SIZE) { rtb_finalizeState_MoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_D8A60, A(0), RTB_SIZE) { rtb_executeState_MoveEnd(GM_PASS); }
GM_HLE_INT (fn_3_D8A70, A(0), RTB_SIZE) { rtb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_D8B20, RTB_SID_BASE, RTB_SID_LEN) { rtb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_D8F20, A(0), OWG_SIZE) { owg_build(GM_PASS); }
GM_HLE_INT (fn_3_D8F90, A(0), OWG_SIZE) { owg_create(GM_PASS); }
GM_HLE_VOID(fn_3_D9040, A(0), OWG_SIZE) { owg_fBE10(GM_PASS); }
GM_HLE_INT (fn_3_D9100, A(0), OWG_SIZE) { owg_execute(GM_PASS); }
GM_HLE_INT (fn_3_D9160, A(0), OWG_SIZE) { owg_draw(GM_PASS); }
GM_HLE_VOID(fn_3_D9260, A(0), OWG_SIZE) { owg_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_D9270, A(0), OWG_SIZE) { owg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_D92D0, A(0), OWG_SIZE) { owg_fC0A0(GM_PASS); }
GM_HLE_VOID(fn_3_D9360, A(0), OWG_SIZE) { owg_fC130(GM_PASS); }
GM_HLE_VOID(fn_3_D9380, A(0), OWG_SIZE) { owg_fC150(GM_PASS); }
GM_HLE_VOID(fn_3_D9490, A(0), OWG_SIZE) { owg_fC260(GM_PASS); }
GM_HLE_VOID(fn_3_D9570, A(0), OWG_SIZE) { owg_fC340(GM_PASS); }
GM_HLE_VOID(fn_3_D9650, A(0), OWG_SIZE) { owg_fC420(GM_PASS); }
GM_HLE_VOID(fn_3_D97C0, A(0), OWG_SIZE) { owg_fC590(GM_PASS); }
GM_HLE_VOID(fn_3_D99E0, A(0), OWG_SIZE) { owg_initializeState_CloseWait(GM_PASS); }
GM_HLE_VOID(fn_3_D9A20, A(0), OWG_SIZE) { owg_finalizeState_CloseWait(GM_PASS); }
GM_HLE_VOID(fn_3_D9A40, A(0), OWG_SIZE) { owg_executeState_CloseWait(GM_PASS); }
GM_HLE_VOID(fn_3_D9A50, A(0), OWG_SIZE) { owg_initializeState_Open(GM_PASS); }
GM_HLE_VOID(fn_3_D9A70, A(0), OWG_SIZE) { owg_finalizeState_Open(GM_PASS); }
GM_HLE_VOID(fn_3_D9A80, A(0), OWG_SIZE) { owg_executeState_Open(GM_PASS); }
GM_HLE_VOID(fn_3_D9B50, A(0), OWG_SIZE) { owg_initializeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_3_D9B80, A(0), OWG_SIZE) { owg_finalizeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_3_D9B90, A(0), OWG_SIZE) { owg_executeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_3_D9BF0, A(0), OWG_SIZE) { owg_initializeState_Close(GM_PASS); }
GM_HLE_VOID(fn_3_D9C10, A(0), OWG_SIZE) { owg_finalizeState_Close(GM_PASS); }
GM_HLE_VOID(fn_3_D9C20, A(0), OWG_SIZE) { owg_executeState_Close(GM_PASS); }
GM_HLE_INT (fn_3_D9CF0, A(0), OWG_SIZE) { owg_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_D9D70, OWG_SID_BASE, OWG_SID_LEN) { owg_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_DA230, A(0), POC_SIZE) { poc_build(GM_PASS); }
GM_HLE_VOID(fn_3_DA260, A(0), POC_SIZE) { poc_fD030(GM_PASS); }
GM_HLE_VOID(fn_3_DA2BC, A(0), POC_SIZE) { poc_fD08C(GM_PASS); }
GM_HLE_VOID(fn_3_DA2C0, A(0), POC_SIZE) { poc_fD090(GM_PASS); }
GM_HLE_VOID(fn_3_DA31C, A(0), POC_SIZE) { poc_fD0EC(GM_PASS); }
GM_HLE_VOID(fn_3_DA320, A(0), POC_SIZE) { poc_fD0F0(GM_PASS); }
GM_HLE_VOID(fn_3_DA3B8, A(0), POC_SIZE) { poc_fD188(GM_PASS); }
GM_HLE_VOID(fn_3_DA3C0, A(0), POC_SIZE) { poc_fD190(GM_PASS); }
GM_HLE_VOID(fn_3_DA3F0, A(0), POC_SIZE) { poc_fD1C0(GM_PASS); }
GM_HLE_VOID(fn_3_DA420, A(0), POC_SIZE) { poc_fD1F0(GM_PASS); }
GM_HLE_VOID(fn_3_DA480, A(0), POC_SIZE) { poc_fD250(GM_PASS); }
GM_HLE_VOID(fn_3_DA4E0, A(0), POC_SIZE) { poc_fD2B0(GM_PASS); }
GM_HLE_VOID(fn_3_DA510, A(0), POC_SIZE) { poc_fD2E0(GM_PASS); }
GM_HLE_VOID(fn_3_DA540, A(0), POC_SIZE) { poc_vf280(GM_PASS); }
GM_HLE_VOID(fn_3_DA550, A(0), POC_SIZE) { poc_fD320(GM_PASS); }
GM_HLE_VOID(fn_3_DA5F0, A(0), POC_SIZE) { poc_fD3C0(GM_PASS); }
GM_HLE_VOID(fn_3_DA600, A(0), POC_SIZE) { poc_fD3D0(GM_PASS); }
GM_HLE_INT (fn_3_DA6F0, A(0), POC_SIZE) { poc_create(GM_PASS); }
GM_HLE_VOID(fn_3_DA8F0, A(0), POC_SIZE) { poc_callback_D6C0(GM_PASS); }
GM_HLE_VOID(fn_3_DA900, A(0), POC_SIZE) { poc_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_DA910, A(0), POC_SIZE) { poc_vf294(GM_PASS); }
GM_HLE_INT (fn_3_DA920, A(0), POC_SIZE) { poc_execute(GM_PASS); }
GM_HLE_INT (fn_3_DA980, A(0), POC_SIZE) { poc_draw(GM_PASS); }
GM_HLE_INT (fn_3_DA9B0, A(0), POC_SIZE) { poc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_DAA10, A(0), POC_SIZE) { poc_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_DAA20, A(0), POC_SIZE) { poc_isOutOfView(GM_PASS); }
GM_HLE_VOID(fn_3_DAA8C, A(0), POC_SIZE) { poc_fD85C(GM_PASS); }
GM_HLE_VOID(fn_3_DAA90, A(0), POC_SIZE) { poc_fD860(GM_PASS); }
GM_HLE_VOID(fn_3_DAB10, A(0), POC_SIZE) { poc_initializeState_Searchparent(GM_PASS); }
GM_HLE_VOID(fn_3_DAB20, A(0), POC_SIZE) { poc_finalizeState_Searchparent(GM_PASS); }
GM_HLE_VOID(fn_3_DAB30, A(0), POC_SIZE) { poc_executeState_Searchparent(GM_PASS); }
GM_HLE_VOID(fn_3_DAC80, A(0), POC_SIZE) { poc_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_DAC90, A(0), POC_SIZE) { poc_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_DAD40, A(0), POC_SIZE) { poc_vf284(GM_PASS); }
GM_HLE_VOID(fn_3_DAD50, A(0), POC_SIZE) { poc_callback_DB20(GM_PASS); }
GM_HLE_VOID(fn_3_DAD60, A(0), POC_SIZE) { poc_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_DAD70, A(0), POC_SIZE) { poc_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_DAE60, A(0), POC_SIZE) { poc_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_DAEC0, A(0), POC_SIZE) { poc_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_DAED0, A(0), POC_SIZE) { poc_executeState_Vanish(GM_PASS); }
GM_HLE_INT (fn_3_DAFC0, A(0), POC_SIZE) { poc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_DB060, POC_SID_BASE, POC_SID_LEN) { poc_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_DB460, A(0), POT_SIZE) { pot_build(GM_PASS); }
GM_HLE_VOID(fn_3_DB4B0, A(0), POT_SIZE) { pot_vf294(GM_PASS); }
GM_HLE_INT (fn_3_DB4C0, A(0), POT_SIZE) { pot_dtor(GM_PASS); }
GM_HLE_INT (fn_3_DB560, A(0), POP_SIZE) { pop_build(GM_PASS); }
GM_HLE_VOID(fn_3_DB630, A(0), POP_SIZE) { pop_fE400(GM_PASS); }
GM_HLE_INT (fn_3_DB6F0, A(0), POP_SIZE) { pop_create(GM_PASS); }
GM_HLE_INT (fn_3_DB750, A(0), POP_SIZE) { pop_execute(GM_PASS); }
GM_HLE_VOID(fn_3_DB800, A(0), POP_SIZE) { pop_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_DB810, A(0), POP_SIZE) { pop_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_DB820, A(0), POP_SIZE) { pop_executeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_DB830, A(0), POP_SIZE) { pop_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_DB840, A(0), POP_SIZE) { pop_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_DB850, A(0), POP_SIZE) { pop_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_DB940, A(0), POP_SIZE) { pop_initializeState_MoveForever(GM_PASS); }
GM_HLE_VOID(fn_3_DB980, A(0), POP_SIZE) { pop_finalizeState_MoveForever(GM_PASS); }
GM_HLE_VOID(fn_3_DB990, A(0), POP_SIZE) { pop_executeState_MoveForever(GM_PASS); }
GM_HLE_VOID(fn_3_DBA20, A(0), POP_SIZE) { pop_initializeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_3_DBA30, A(0), POP_SIZE) { pop_finalizeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_3_DBA40, A(0), POP_SIZE) { pop_executeState_MoveNormal(GM_PASS); }
GM_HLE_INT (fn_3_DBAC0, A(0), POP_SIZE) { pop_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_DBB40, POP_SID_BASE, POP_SID_LEN) { pop_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_DC000, A(0), PBH_SIZE) { pbh_build(GM_PASS); }
GM_HLE_VOID(fn_3_DC140, A(0), PBH_SIZE) { pbh_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_DC200, A(0), PBH_SIZE) { pbh_vf298(GM_PASS); }
GM_HLE_INT (fn_3_DC300, A(0), PBH_SIZE) { pbh_draw(GM_PASS); }
GM_HLE_VOID(fn_3_DC350, A(0), PBH_SIZE) { pbh_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_DC410, A(0), PBH_SIZE) { pbh_fF1E0(GM_PASS); }
GM_HLE_VOID(fn_3_DC480, A(0), PBH_SIZE) { pbh_fF250(GM_PASS); }
GM_HLE_INT (fn_3_DC4C0, A(0), PBH_SIZE) { pbh_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_DC4F0, A(0), PBH_SIZE) { pbh_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_DC500, A(0), PBH_SIZE) { pbh_fF2D0(GM_PASS); }
GM_HLE_VOID(fn_3_DC630, A(0), PBH_SIZE) { pbh_fF400(GM_PASS); }
GM_HLE_VOID(fn_3_DC6A0, A(0), PBH_SIZE) { pbh_fF470(GM_PASS); }
GM_HLE_VOID(fn_3_DC740, A(0), PBH_SIZE) { pbh_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_DC820, A(0), PBH_SIZE) { pbh_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_DC830, A(0), PBH_SIZE) { pbh_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_DC8F0, A(0), PBH_SIZE) { pbh_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_DC910, A(0), PBH_SIZE) { pbh_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_DCA10, A(0), PBH_SIZE) { pbh_initializeState_ParaEnd(GM_PASS); }
GM_HLE_VOID(fn_3_DCAC0, A(0), PBH_SIZE) { pbh_finalizeState_ParaEnd(GM_PASS); }
GM_HLE_VOID(fn_3_DCAD0, A(0), PBH_SIZE) { pbh_executeState_ParaEnd(GM_PASS); }
GM_HLE_VOID(fn_3_DCB90, A(0), PBH_SIZE) { pbh_initializeState_LandOn(GM_PASS); }
GM_HLE_VOID(fn_3_DCC40, A(0), PBH_SIZE) { pbh_finalizeState_LandOn(GM_PASS); }
GM_HLE_VOID(fn_3_DCC50, A(0), PBH_SIZE) { pbh_executeState_LandOn(GM_PASS); }
GM_HLE_VOID(fn_3_DCC60, A(0), PBH_SIZE) { pbh_vf29C(GM_PASS); }
GM_HLE_INT (fn_3_DCC70, A(0), PBH_SIZE) { pbh_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_DCD70, PBH_SID_BASE, PBH_SID_LEN) { pbh_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_DD170, A(0), PTB_SIZE) { ptb_build(GM_PASS); }
GM_HLE_INT (fn_3_DD260, A(0), PTB_SIZE) { ptb_create(GM_PASS); }
GM_HLE_VOID(fn_3_DD480, A(0), PTB_SIZE) { ptb_f0250(GM_PASS); }
GM_HLE_INT (fn_3_DD5A0, A(0), PTB_SIZE) { ptb_execute(GM_PASS); }
GM_HLE_INT (fn_3_DD610, A(0), PTB_SIZE) { ptb_draw(GM_PASS); }
GM_HLE_VOID(fn_3_DD710, A(0), PTB_SIZE) { ptb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_DD720, A(0), PTB_SIZE) { ptb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_DD840, A(0), PTB_SIZE) { ptb_f0610(GM_PASS); }
GM_HLE_VOID(fn_3_DD920, A(0), PTB_SIZE) { ptb_f06F0(GM_PASS); }
GM_HLE_VOID(fn_3_DD950, A(0), PTB_SIZE) { ptb_f0720(GM_PASS); }
GM_HLE_VOID(fn_3_DD9D0, A(0), PTB_SIZE) { ptb_f07A0(GM_PASS); }
GM_HLE_VOID(fn_3_DDA50, A(0), PTB_SIZE) { ptb_f0820(GM_PASS); }
GM_HLE_VOID(fn_3_DDAE0, A(0), PTB_SIZE) { ptb_f08B0(GM_PASS); }
GM_HLE_VOID(fn_3_DDC20, A(0), PTB_SIZE) { ptb_f09F0(GM_PASS); }
GM_HLE_VOID(fn_3_DDD20, A(0), PTB_SIZE) { ptb_f0AF0(GM_PASS); }
GM_HLE_VOID(fn_3_DDF70, A(0), PTB_SIZE) { ptb_f0D40(GM_PASS); }
GM_HLE_VOID(fn_3_DE0B0, A(0), PTB_SIZE) { ptb_calledWhenUpMoveExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_DE0F8, A(0), PTB_SIZE) { ptb_f0EC8(GM_PASS); }
GM_HLE_VOID(fn_3_DE100, A(0), PTB_SIZE) { ptb_calledWhenDownMoveExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_DE148, A(0), PTB_SIZE) { ptb_f0F18(GM_PASS); }
GM_HLE_VOID(fn_3_DE150, A(0), PTB_SIZE) { ptb_f0F20(GM_PASS); }
GM_HLE_VOID(fn_3_DE1D0, A(0), PTB_SIZE) { ptb_initializeState_Fly_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_DE200, A(0), PTB_SIZE) { ptb_finalizeState_Fly_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_DE210, A(0), PTB_SIZE) { ptb_executeState_Fly_Normal(GM_PASS); }
GM_HLE_VOID(fn_3_DE290, A(0), PTB_SIZE) { ptb_initializeState_Fly_8Loop(GM_PASS); }
GM_HLE_VOID(fn_3_DE2A0, A(0), PTB_SIZE) { ptb_finalizeState_Fly_8Loop(GM_PASS); }
GM_HLE_VOID(fn_3_DE2B0, A(0), PTB_SIZE) { ptb_executeState_Fly_8Loop(GM_PASS); }
GM_HLE_VOID(fn_3_DE340, A(0), PTB_SIZE) { ptb_initializeState_Fly_UpDown(GM_PASS); }
GM_HLE_VOID(fn_3_DE350, A(0), PTB_SIZE) { ptb_finalizeState_Fly_UpDown(GM_PASS); }
GM_HLE_VOID(fn_3_DE360, A(0), PTB_SIZE) { ptb_executeState_Fly_UpDown(GM_PASS); }
GM_HLE_VOID(fn_3_DE3B0, A(0), PTB_SIZE) { ptb_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_DE430, A(0), PTB_SIZE) { ptb_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_DE440, A(0), PTB_SIZE) { ptb_executeState_Still(GM_PASS); }
GM_HLE_INT (fn_3_DE450, A(0), PTB_SIZE) { ptb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_DE540, PTB_SID_BASE, PTB_SID_LEN) { ptb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_DEA00, A(0), PKU_SIZE) { pku_build(GM_PASS); }
GM_HLE_VOID(fn_3_DEB60, A(0), PKU_SIZE) { pku_vf2C8(GM_PASS); }
GM_HLE_VOID(fn_3_DEC30, A(0), PKU_SIZE) { pku_vf2C0(GM_PASS); }
GM_HLE_VOID(fn_3_DECF0, A(0), PKU_SIZE) { pku_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_DED70, A(0), PKU_SIZE) { pku_f1B40(GM_PASS); }
GM_HLE_VOID(fn_3_DEDE0, A(0), PKU_SIZE) { pku_vf2CC(GM_PASS); }
GM_HLE_VOID(fn_3_DEED0, A(0), PKU_SIZE) { pku_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_DEF40, A(0), PKU_SIZE) { pku_vf2D0(GM_PASS); }
GM_HLE_INT (fn_3_DF070, A(0), PKU_SIZE) { pku_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_DF0F0, A(0), PKU_SIZE) { pku_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_DF2A0, A(0), PKU_SIZE) { pku_vf2D4(GM_PASS); }
GM_HLE_VOID(fn_3_DF2F0, A(0), PKU_SIZE) { pku_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_DF3C0, A(0), PKU_SIZE) { pku_initializeState_Pata_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_DF520, A(0), PKU_SIZE) { pku_finalizeState_Pata_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_DF530, A(0), PKU_SIZE) { pku_executeState_Pata_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_DF710, A(0), PKU_SIZE) { pku_initializeState_Pata_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_DF750, A(0), PKU_SIZE) { pku_finalizeState_Pata_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_DF760, A(0), PKU_SIZE) { pku_executeState_Pata_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_DF820, A(0), PKU_SIZE) { pku_vf2C4(GM_PASS); }
GM_HLE_INT (fn_3_DF880, A(0), PKU_SIZE) { pku_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_DF9A0, PKU_SID_BASE, PKU_SID_LEN) { pku_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_DFCE0, A(0), PM_SIZE) { pm_build(GM_PASS); }
GM_HLE_INT (fn_3_DFDC0, A(0), PM_SIZE) { pm_buildBig(GM_PASS); }
GM_HLE_INT (fn_3_DFEA0, A(0), PM_SIZE) { pm_create(GM_PASS); }
GM_HLE_INT (fn_3_E0140, A(0), PM_SIZE) { pm_execute(GM_PASS); }
GM_HLE_INT (fn_3_E0290, A(0), PM_SIZE) { pm_draw(GM_PASS); }
GM_HLE_INT (fn_3_E0420, A(0), PM_SIZE) { pm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_E0470, A(0), PM_SIZE) { pm_modelSetup(GM_PASS); }
GM_HLE_VOID(fn_3_E05E0, A(0), PM_SIZE) { pm_f33B0(GM_PASS); }
GM_HLE_VOID(fn_3_E0690, A(0), PM_SIZE) { pm_f3460(GM_PASS); }
GM_HLE_VOID(fn_3_E0790, A(0), PM_SIZE) { pm_f3560(GM_PASS); }
GM_HLE_VOID(fn_3_E0930, A(0), PM_SIZE) { pm_dropRiders(GM_PASS); }
GM_HLE_VOID(fn_3_E0A40, A(0), PM_SIZE) { pm_f3810(GM_PASS); }
GM_HLE_VOID(fn_3_E0C40, A(0), PM_SIZE) { pm_riderCheck(GM_PASS); }
GM_HLE_VOID(fn_3_E0F60, A(0), PM_SIZE) { pm_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_E0F80, A(0), PM_SIZE) { pm_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_E0F90, A(0), PM_SIZE) { pm_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_E1030, A(0), PM_SIZE) { pm_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_E1060, A(0), PM_SIZE) { pm_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_E1090, A(0), PM_SIZE) { pm_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_E10A0, A(0), PM_SIZE) { pm_kill(GM_PASS); }
GM_HLE_INT (fn_3_E10B0, A(0), PM_SIZE) { pm_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_3_E10C0, A(0), PM_SIZE) { pm_hitCallback_Screw(GM_PASS); }
GM_HLE_INT (fn_3_E10D0, A(0), PM_SIZE) { pm_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_E10E0, A(0), PM_SIZE) { pm_hitCallback_WireNet(GM_PASS); }
GM_HLE_INT (fn_3_E10F0, A(0), PM_SIZE) { pm_hitCallback_Rolling(GM_PASS); }
GM_HLE_INT (fn_3_E1100, A(0), PM_SIZE) { pm_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_E1110, A(0), PM_SIZE) { pm_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_E1120, A(0), PM_SIZE) { pm_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_E1130, A(0), PM_SIZE) { pm_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_E1140, A(0), PM_SIZE) { pm_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_E1230, PM_SID_BASE, PM_SID_LEN) { pm_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_E14C0, A(0), PP_SIZE) { pp_build(GM_PASS); }
GM_HLE_VOID(fn_3_E1610, A(0), PP_SIZE) { pp_vf320(GM_PASS); }
GM_HLE_VOID(fn_3_E1800, A(0), PP_SIZE) { pp_vf324(GM_PASS); }
GM_HLE_INT (fn_3_E18C0, A(0), PP_SIZE) { pp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_E1910, A(0), PP_SIZE) { pp_vf32C(GM_PASS); }
GM_HLE_VOID(fn_3_E1960, A(0), PP_SIZE) { pp_vf310(GM_PASS); }
GM_HLE_VOID(fn_3_E19E0, A(0), PP_SIZE) { pp_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_E1BD0, A(0), PP_SIZE) { pp_shellNodeMtx(GM_PASS); }
GM_HLE_VOID(fn_3_E1C40, A(0), PP_SIZE) { pp_vf30C(GM_PASS); }
GM_HLE_VOID(fn_3_E1CD0, A(0), PP_SIZE) { pp_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_E1DB0, A(0), PP_SIZE) { pp_vf2D4(GM_PASS); }
GM_HLE_VOID(fn_3_E1E20, A(0), PP_SIZE) { pp_vf304(GM_PASS); }
GM_HLE_INT (fn_3_E1F10, A(0), PP_SIZE) { pp_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_E2080, A(0), PP_SIZE) { pp_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_E20A4, A(0), PP_SIZE) { pp_f4E74(GM_PASS); }
GM_HLE_VOID(fn_3_E20B0, A(0), PP_SIZE) { pp_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_E2160, A(0), PP_SIZE) { pp_f4F30(GM_PASS); }
GM_HLE_VOID(fn_3_E21D0, A(0), PP_SIZE) { pp_f4FA0(GM_PASS); }
GM_HLE_VOID(fn_3_E2240, A(0), PP_SIZE) { pp_f5010(GM_PASS); }
GM_HLE_VOID(fn_3_E22B0, A(0), PP_SIZE) { pp_f5080(GM_PASS); }
GM_HLE_VOID(fn_3_E2320, A(0), PP_SIZE) { pp_f50F0(GM_PASS); }
GM_HLE_VOID(fn_3_E2390, A(0), PP_SIZE) { pp_vf314(GM_PASS); }
GM_HLE_VOID(fn_3_E23A8, A(0), PP_SIZE) { pp_f5178(GM_PASS); }
GM_HLE_VOID(fn_3_E23B0, A(0), PP_SIZE) { pp_vf318(GM_PASS); }
GM_HLE_VOID(fn_3_E2400, A(0), PP_SIZE) { pp_vf31C(GM_PASS); }
GM_HLE_VOID(fn_3_E2480, A(0), PP_SIZE) { pp_wingSetAnim(GM_PASS); }
GM_HLE_VOID(fn_3_E24F0, A(0), PP_SIZE) { pp_initializeState_UDfly(GM_PASS); }
GM_HLE_VOID(fn_3_E25C0, A(0), PP_SIZE) { pp_finalizeState_UDfly(GM_PASS); }
GM_HLE_VOID(fn_3_E25D0, A(0), PP_SIZE) { pp_executeState_UDfly(GM_PASS); }
GM_HLE_VOID(fn_3_E2710, A(0), PP_SIZE) { pp_initializeState_LRfly(GM_PASS); }
GM_HLE_VOID(fn_3_E2810, A(0), PP_SIZE) { pp_finalizeState_LRfly(GM_PASS); }
GM_HLE_VOID(fn_3_E2820, A(0), PP_SIZE) { pp_executeState_LRfly(GM_PASS); }
GM_HLE_VOID(fn_3_E2980, A(0), PP_SIZE) { pp_initializeState_PataJ(GM_PASS); }
GM_HLE_VOID(fn_3_E2A50, A(0), PP_SIZE) { pp_finalizeState_PataJ(GM_PASS); }
GM_HLE_VOID(fn_3_E2A60, A(0), PP_SIZE) { pp_executeState_PataJ(GM_PASS); }
GM_HLE_VOID(fn_3_E2BD0, A(0), PP_SIZE) { pp_initializeState_PataJTurn(GM_PASS); }
GM_HLE_VOID(fn_3_E2C00, A(0), PP_SIZE) { pp_finalizeState_PataJTurn(GM_PASS); }
GM_HLE_VOID(fn_3_E2C10, A(0), PP_SIZE) { pp_executeState_PataJTurn(GM_PASS); }
GM_HLE_VOID(fn_3_E2D90, A(0), PP_SIZE) { pp_eatIn(GM_PASS); }
GM_HLE_VOID(fn_3_E2DD0, A(0), PP_SIZE) { pp_vf308(GM_PASS); }
GM_HLE_VOID(fn_3_E2E90, A(0), PP_SIZE) { pp_vf2CC(GM_PASS); }
GM_HLE_INT (fn_3_E2EA0, A(0), PP_SIZE) { pp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_E2F90, PP_SID_BASE, PP_SID_LEN) { pp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_E3450, A(0), POL_SIZE) { pol_build(GM_PASS); }
GM_HLE_INT (fn_3_E3560, A(0), POL_SIZE) { pol_create(GM_PASS); }
GM_HLE_INT (fn_3_E3660, A(0), POL_SIZE) { pol_execute(GM_PASS); }
GM_HLE_INT (fn_3_E3770, A(0), POL_SIZE) { pol_draw(GM_PASS); }
GM_HLE_INT (fn_3_E37D0, A(0), POL_SIZE) { pol_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_E37E0, A(0), POL_SIZE) { pol_f65B0(GM_PASS); }
GM_HLE_VOID(fn_3_E3980, A(0), POL_SIZE) { pol_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_E39F0, A(0), POL_SIZE) { pol_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_E3A70, A(0), POL_SIZE) { pol_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_E3AF0, A(0), POL_SIZE) { pol_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_3_E3B70, A(0), POL_SIZE) { pol_f6940(GM_PASS); }
GM_HLE_VOID(fn_3_E3DE0, A(0), POL_SIZE) { pol_f6BB0(GM_PASS); }
GM_HLE_VOID(fn_3_E3F90, A(0), POL_SIZE) { pol_f6D60(GM_PASS); }
GM_HLE_VOID(fn_3_E40D0, A(0), POL_SIZE) { pol_f6EA0(GM_PASS); }
GM_HLE_VOID(fn_3_E4210, A(0), POL_SIZE) { pol_f6FE0(GM_PASS); }
GM_HLE_VOID(fn_3_E4290, A(0), POL_SIZE) { pol_f7060(GM_PASS); }
GM_HLE_VOID(fn_3_E4320, A(0), POL_SIZE) { pol_f70F0(GM_PASS); }
GM_HLE_VOID(fn_3_E43D0, A(0), POL_SIZE) { pol_f71A0(GM_PASS); }
GM_HLE_VOID(fn_3_E4420, A(0), POL_SIZE) { pol_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_E4430, A(0), POL_SIZE) { pol_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_E4440, A(0), POL_SIZE) { pol_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_E44F0, A(0), POL_SIZE) { pol_initializeState_WaitTime(GM_PASS); }
GM_HLE_VOID(fn_3_E4500, A(0), POL_SIZE) { pol_finalizeState_WaitTime(GM_PASS); }
GM_HLE_VOID(fn_3_E4510, A(0), POL_SIZE) { pol_executeState_WaitTime(GM_PASS); }
GM_HLE_VOID(fn_3_E4590, A(0), POL_SIZE) { pol_initializeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_E4690, A(0), POL_SIZE) { pol_finalizeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_E46A0, A(0), POL_SIZE) { pol_executeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_E47D0, A(0), POL_SIZE) { pol_initializeState_StandAngleReset(GM_PASS); }
GM_HLE_VOID(fn_3_E47E0, A(0), POL_SIZE) { pol_finalizeState_StandAngleReset(GM_PASS); }
GM_HLE_VOID(fn_3_E47F0, A(0), POL_SIZE) { pol_executeState_StandAngleReset(GM_PASS); }
GM_HLE_VOID(fn_3_E48C0, A(0), POL_SIZE) { pol_initializeState_UpSwing(GM_PASS); }
GM_HLE_VOID(fn_3_E4950, A(0), POL_SIZE) { pol_finalizeState_UpSwing(GM_PASS); }
GM_HLE_VOID(fn_3_E4960, A(0), POL_SIZE) { pol_executeState_UpSwing(GM_PASS); }
GM_HLE_VOID(fn_3_E4C00, A(0), POL_SIZE) { pol_initializeState_BlockUpWait(GM_PASS); }
GM_HLE_VOID(fn_3_E4C20, A(0), POL_SIZE) { pol_finalizeState_BlockUpWait(GM_PASS); }
GM_HLE_VOID(fn_3_E4C30, A(0), POL_SIZE) { pol_executeState_BlockUpWait(GM_PASS); }
GM_HLE_VOID(fn_3_E4D00, A(0), POL_SIZE) { pol_initializeState_UpWait(GM_PASS); }
GM_HLE_VOID(fn_3_E4D20, A(0), POL_SIZE) { pol_finalizeState_UpWait(GM_PASS); }
GM_HLE_VOID(fn_3_E4D30, A(0), POL_SIZE) { pol_executeState_UpWait(GM_PASS); }
GM_HLE_VOID(fn_3_E4E20, A(0), POL_SIZE) { pol_initializeState_SearchMove(GM_PASS); }
GM_HLE_VOID(fn_3_E4F20, A(0), POL_SIZE) { pol_finalizeState_SearchMove(GM_PASS); }
GM_HLE_VOID(fn_3_E4F30, A(0), POL_SIZE) { pol_executeState_SearchMove(GM_PASS); }
GM_HLE_INT (fn_3_E5020, A(0), POL_SIZE) { pol_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_E50E0, POL_SID_BASE, POL_SID_LEN) { pol_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_E5890, A(0), PK_SIZE) { pk_build(GM_PASS); }
GM_HLE_INT (fn_3_E5950, A(0), PK_SIZE) { pk_buildMiddle(GM_PASS); }
GM_HLE_INT (fn_3_E5A10, A(0), PK_SIZE) { pk_buildCoin(GM_PASS); }
GM_HLE_INT (fn_3_E5AD0, A(0), PK_SIZE) { pk_buildToge(GM_PASS); }
GM_HLE_INT (fn_3_E5B90, A(0), PK_SIZE) { pk_create(GM_PASS); }
GM_HLE_INT (fn_3_E6210, A(0), PK_SIZE) { en14_test_hook(GM_PASS); pk_execute(GM_PASS); }
GM_HLE_INT (fn_3_E62A0, A(0), PK_SIZE) { pk_draw(GM_PASS); }
GM_HLE_INT (fn_3_E62D0, A(0), PK_SIZE) { pk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_E62E0, A(0), PK_SIZE) { pk_calcModel(GM_PASS); }
GM_HLE_VOID(fn_3_E6470, A(0), PK_SIZE) { pk_bubbleTimer(GM_PASS); }
GM_HLE_VOID(fn_3_E64C8, A(0), PK_SIZE) { pk_f9298(GM_PASS); }
GM_HLE_VOID(fn_3_E64D0, A(0), PK_SIZE) { pk_f92A0(GM_PASS); }
GM_HLE_VOID(fn_3_E6510, A(0), PK_SIZE) { pk_f92E0(GM_PASS); }
GM_HLE_VOID(fn_3_E6530, A(0), PK_SIZE) { pk_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_E6600, A(0), PK_SIZE) { pk_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_E6790, A(0), PK_SIZE) { pk_f9560(GM_PASS); }
GM_HLE_VOID(fn_3_E6840, A(0), PK_SIZE) { pk_kill(GM_PASS); }
GM_HLE_INT (fn_3_E68F0, A(0), PK_SIZE) { pk_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_E6AB0, A(0), PK_SIZE) { pk_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_E6C80, A(0), PK_SIZE) { pk_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_E6DD0, A(0), PK_SIZE) { pk_vf8C(GM_PASS); }
GM_HLE_VOID(fn_3_E6E10, A(0), PK_SIZE) { pk_f9BE0(GM_PASS); }
GM_HLE_VOID(fn_3_E6E20, A(0), PK_SIZE) { pk_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_E6FE0, A(0), PK_SIZE) { pk_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_E7070, A(0), PK_SIZE) { pk_f9E40(GM_PASS); }
GM_HLE_VOID(fn_3_E70B0, A(0), PK_SIZE) { pk_setSpeedX(GM_PASS); }
GM_HLE_VOID(fn_3_E7150, A(0), PK_SIZE) { pk_f9F20(GM_PASS); }
GM_HLE_VOID(fn_3_E71C0, A(0), PK_SIZE) { pk_checkFlag3738(GM_PASS); }
GM_HLE_VOID(fn_3_E7230, A(0), PK_SIZE) { pk_modelSetup(GM_PASS); }
GM_HLE_VOID(fn_3_E7380, A(0), PK_SIZE) { pk_fA150(GM_PASS); }
GM_HLE_VOID(fn_3_E7530, A(0), PK_SIZE) { pk_recordTrail(GM_PASS); }
GM_HLE_VOID(fn_3_E75C0, A(0), PK_SIZE) { pk_fA390(GM_PASS); }
GM_HLE_VOID(fn_3_E75D0, A(0), PK_SIZE) { pk_start3746(GM_PASS); }
GM_HLE_VOID(fn_3_E7630, A(0), PK_SIZE) { pk_spin(GM_PASS); }
GM_HLE_VOID(fn_3_E7720, A(0), PK_SIZE) { pk_fA4F0(GM_PASS); }
GM_HLE_VOID(fn_3_E77B0, A(0), PK_SIZE) { pk_fA580(GM_PASS); }
GM_HLE_VOID(fn_3_E78F0, A(0), PK_SIZE) { pk_fA6C0(GM_PASS); }
GM_HLE_VOID(fn_3_E7960, A(0), PK_SIZE) { pk_fA730(GM_PASS); }
GM_HLE_VOID(fn_3_E7A10, A(0), PK_SIZE) { pk_fA7E0(GM_PASS); }
GM_HLE_VOID(fn_3_E7B00, A(0), PK_SIZE) { pk_fA8D0(GM_PASS); }
GM_HLE_VOID(fn_3_E7BB0, A(0), PK_SIZE) { pk_fA980(GM_PASS); }
GM_HLE_VOID(fn_3_E7D10, A(0), PK_SIZE) { pk_fAAE0(GM_PASS); }
GM_HLE_VOID(fn_3_E7DA0, A(0), PK_SIZE) { pk_fAB70(GM_PASS); }
GM_HLE_VOID(fn_3_E7E00, A(0), PK_SIZE) { pk_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_E7E10, A(0), PK_SIZE) { pk_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_E7E20, A(0), PK_SIZE) { pk_executeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_E8030, A(0), PK_SIZE) { pk_initializeState_SrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8040, A(0), PK_SIZE) { pk_finalizeState_SrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8050, A(0), PK_SIZE) { pk_executeState_SrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8320, A(0), PK_SIZE) { pk_initializeState_HellSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8340, A(0), PK_SIZE) { pk_finalizeState_HellSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8350, A(0), PK_SIZE) { pk_executeState_HellSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E84B0, A(0), PK_SIZE) { pk_initializeState_HellSrcReturn(GM_PASS); }
GM_HLE_VOID(fn_3_E8510, A(0), PK_SIZE) { pk_finalizeState_HellSrcReturn(GM_PASS); }
GM_HLE_VOID(fn_3_E8520, A(0), PK_SIZE) { pk_executeState_HellSrcReturn(GM_PASS); }
GM_HLE_VOID(fn_3_E8670, A(0), PK_SIZE) { pk_initializeState_ReverseSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8680, A(0), PK_SIZE) { pk_finalizeState_ReverseSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8690, A(0), PK_SIZE) { pk_executeState_ReverseSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8900, A(0), PK_SIZE) { pk_initializeState_WaterWait(GM_PASS); }
GM_HLE_VOID(fn_3_E8910, A(0), PK_SIZE) { pk_finalizeState_WaterWait(GM_PASS); }
GM_HLE_VOID(fn_3_E8920, A(0), PK_SIZE) { pk_executeState_WaterWait(GM_PASS); }
GM_HLE_VOID(fn_3_E8A40, A(0), PK_SIZE) { pk_initializeState_WaterMove(GM_PASS); }
GM_HLE_VOID(fn_3_E8A80, A(0), PK_SIZE) { pk_finalizeState_WaterMove(GM_PASS); }
GM_HLE_VOID(fn_3_E8A90, A(0), PK_SIZE) { pk_executeState_WaterMove(GM_PASS); }
GM_HLE_VOID(fn_3_E8BB0, A(0), PK_SIZE) { pk_initializeState_LrSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8BF0, A(0), PK_SIZE) { pk_finalizeState_LrSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8C00, A(0), PK_SIZE) { pk_executeState_LrSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8D20, A(0), PK_SIZE) { pk_initializeState_LrTurnSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8D40, A(0), PK_SIZE) { pk_finalizeState_LrTurnSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8D50, A(0), PK_SIZE) { pk_executeState_LrTurnSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8E00, A(0), PK_SIZE) { pk_initializeState_LrSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8E40, A(0), PK_SIZE) { pk_finalizeState_LrSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8E50, A(0), PK_SIZE) { pk_executeState_LrSrcSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8F70, A(0), PK_SIZE) { pk_initializeState_EscapeSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8FC0, A(0), PK_SIZE) { pk_finalizeState_EscapeSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E8FD0, A(0), PK_SIZE) { pk_executeState_EscapeSwim(GM_PASS); }
GM_HLE_VOID(fn_3_E9070, A(0), PK_SIZE) { pk_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_E9100, A(0), PK_SIZE) { pk_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_E9110, A(0), PK_SIZE) { pk_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_E91B0, A(0), PK_SIZE) { pk_initializeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_E91C0, A(0), PK_SIZE) { pk_finalizeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_E91D0, A(0), PK_SIZE) { pk_executeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_E91E0, A(0), PK_SIZE) { pk_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_E9330, A(0), PK_SIZE) { pk_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_E9340, A(0), PK_SIZE) { pk_executeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_E95F0, A(0), PK_SIZE) { pk_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_E9630, A(0), PK_SIZE) { pk_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_E9640, A(0), PK_SIZE) { pk_executeState_Ice(GM_PASS); }
GM_HLE_INT (fn_3_E9810, A(0), PK_SIZE) { pk_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_E98A0, PK_SID_BASE, PK_SID_LEN) { pk_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_EA500, A(0), PK_SIZE) { pk_superID_Ice(GM_PASS); }
GM_HLE_INT (fn_3_EA510, A(0), PK_SIZE) { pk_superID_EatOut(GM_PASS); }
GM_HLE_INT (fn_3_EA520, A(0), PK_SIZE) { pk_superID_DieOther(GM_PASS); }
GM_HLE_INT (fn_3_EA530, A(0), PK_SIZE) { pk_superID_DieFall(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en14)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   the cheep cheep's execute (1-4: RT_WARP=0,3,0,0, from the start). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E14_SCRATCH         0x80380000u
#define E14_SCRATCH_LEN     0x5000      /* (EN_OBJ_POL_TORIDE's class is 0x4C30 bytes) */
#define E14_S_PTR           (E14_SCRATCH + 0x1000)
#define E14_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E14_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E14_LOWMEM_LEN      0x20000
#define E14_ROUNDS          300
static const gm_test_t e14_tests[] = {
    GM_TEST(fn_3_D7ED0, 0, ""), GM_TEST(fn_3_D83C0, GMV_RET, ""), GM_TEST(fn_3_D8950, 0, ""), GM_TEST(fn_3_D8960, 0, ""),
    GM_TEST(fn_3_D89D0, 0, ""), GM_TEST(fn_3_D89E0, 0, ""), GM_TEST(fn_3_D8A34, 0, ""), GM_TEST(fn_3_D8A40, 0, ""),
    GM_TEST(fn_3_D8A50, 0, ""), GM_TEST(fn_3_D8A60, 0, ""), GM_TEST(fn_3_D9260, 0, ""), GM_TEST(fn_3_D99E0, 0, ""),
    GM_TEST(fn_3_D9A20, 0, ""), GM_TEST(fn_3_D9A40, 0, ""), GM_TEST(fn_3_D9A50, 0, ""), GM_TEST(fn_3_D9A70, 0, ""),
    GM_TEST(fn_3_D9B50, 0, ""), GM_TEST(fn_3_D9B80, 0, ""), GM_TEST(fn_3_D9BF0, 0, ""), GM_TEST(fn_3_D9C10, 0, ""),
    GM_TEST(fn_3_DA2BC, 0, ""), GM_TEST(fn_3_DA31C, 0, ""), GM_TEST(fn_3_DA3B8, 0, ""), GM_TEST(fn_3_DA4E0, 0, "PP"),
    GM_TEST(fn_3_DA540, 0, ""), GM_TEST(fn_3_DA8F0, 0, ""), GM_TEST(fn_3_DA900, 0, ""), GM_TEST(fn_3_DA910, 0, ""),
    GM_TEST(fn_3_DAA10, 0, ""), GM_TEST(fn_3_DAA8C, 0, ""), GM_TEST(fn_3_DAB10, 0, ""), GM_TEST(fn_3_DAB20, 0, ""),
    GM_TEST(fn_3_DAC80, 0, ""), GM_TEST(fn_3_DAD40, 0, ""), GM_TEST(fn_3_DAD60, 0, ""), GM_TEST(fn_3_DAEC0, 0, ""),
    GM_TEST(fn_3_DB4B0, 0, ""), GM_TEST(fn_3_DB800, 0, ""), GM_TEST(fn_3_DB810, 0, ""), GM_TEST(fn_3_DB820, 0, ""),
    GM_TEST(fn_3_DB830, 0, ""), GM_TEST(fn_3_DB840, 0, ""), GM_TEST(fn_3_DB980, 0, ""), GM_TEST(fn_3_DBA20, 0, ""),
    GM_TEST(fn_3_DBA30, 0, ""), GM_TEST(fn_3_DC6A0, 0, "P"), GM_TEST(fn_3_DC8F0, 0, ""), GM_TEST(fn_3_DCAC0, 0, ""),
    GM_TEST(fn_3_DCC40, 0, ""), GM_TEST(fn_3_DCC60, 0, ""), GM_TEST(fn_3_DD710, 0, ""), GM_TEST(fn_3_DE0F8, 0, ""),
    GM_TEST(fn_3_DE148, 0, ""), GM_TEST(fn_3_DE200, 0, ""), GM_TEST(fn_3_DE290, 0, ""), GM_TEST(fn_3_DE2A0, 0, ""),
    GM_TEST(fn_3_DE340, 0, ""), GM_TEST(fn_3_DE350, 0, ""), GM_TEST(fn_3_DE430, 0, ""), GM_TEST(fn_3_DE440, 0, ""),
    GM_TEST(fn_3_DF520, 0, ""), GM_TEST(fn_3_DF750, 0, ""), GM_TEST(fn_3_E0F80, 0, ""), GM_TEST(fn_3_E1090, GMV_RET, ""),
    GM_TEST(fn_3_E10A0, 0, ""), GM_TEST(fn_3_E10B0, GMV_RET, ""), GM_TEST(fn_3_E10C0, GMV_RET, ""), GM_TEST(fn_3_E10D0, GMV_RET, ""),
    GM_TEST(fn_3_E10E0, GMV_RET, ""), GM_TEST(fn_3_E10F0, GMV_RET, ""), GM_TEST(fn_3_E1100, GMV_RET, ""), GM_TEST(fn_3_E1110, GMV_RET, ""),
    GM_TEST(fn_3_E1120, GMV_RET, ""), GM_TEST(fn_3_E1130, GMV_RET, ""), GM_TEST(fn_3_E20A4, 0, ""), GM_TEST(fn_3_E23A8, 0, ""),
    GM_TEST(fn_3_E25C0, 0, ""), GM_TEST(fn_3_E2810, 0, ""), GM_TEST(fn_3_E2A50, 0, ""), GM_TEST(fn_3_E2C00, 0, ""),
    GM_TEST(fn_3_E37D0, GMV_RET, ""), GM_TEST(fn_3_E4210, 0, "PPP"), GM_TEST(fn_3_E4420, 0, ""), GM_TEST(fn_3_E4430, 0, ""),
    GM_TEST(fn_3_E44F0, 0, ""), GM_TEST(fn_3_E4500, 0, ""), GM_TEST(fn_3_E4690, 0, ""), GM_TEST(fn_3_E47D0, 0, ""),
    GM_TEST(fn_3_E47E0, 0, ""), GM_TEST(fn_3_E4950, 0, ""), GM_TEST(fn_3_E4C00, 0, ""), GM_TEST(fn_3_E4C20, 0, ""),
    GM_TEST(fn_3_E4D00, 0, ""), GM_TEST(fn_3_E4D20, 0, ""), GM_TEST(fn_3_E4F20, 0, ""), GM_TEST(fn_3_E62D0, GMV_RET, ""),
    GM_TEST(fn_3_E64C8, 0, ""), GM_TEST(fn_3_E6510, 0, "PPPP"), GM_TEST(fn_3_E75C0, 0, ""), GM_TEST(fn_3_E7E00, 0, ""),
    GM_TEST(fn_3_E7E10, 0, ""), GM_TEST(fn_3_E8030, 0, ""), GM_TEST(fn_3_E8040, 0, ""), GM_TEST(fn_3_E8320, 0, ""),
    GM_TEST(fn_3_E8340, 0, ""), GM_TEST(fn_3_E8510, 0, ""), GM_TEST(fn_3_E8670, 0, ""), GM_TEST(fn_3_E8680, 0, ""),
    GM_TEST(fn_3_E8900, 0, ""), GM_TEST(fn_3_E8910, 0, ""), GM_TEST(fn_3_E8A80, 0, ""), GM_TEST(fn_3_E8BF0, 0, ""),
    GM_TEST(fn_3_E8D20, 0, ""), GM_TEST(fn_3_E8D40, 0, ""), GM_TEST(fn_3_E8E40, 0, ""), GM_TEST(fn_3_E8FC0, 0, ""),
    GM_TEST(fn_3_E9330, 0, ""),
};
static void e14_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E14_SCRATCH_LEN; a += 4)
        gm_set_u32(E14_SCRATCH + a, gm_rand() % 2 ? E14_SCRATCH + (gm_rand() % E14_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e14_arg(char k) {
    if (k == 'P') return E14_S_PTR;
    return 0xDEADBEEFu;
}
static void e14_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en14")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E14_SCRATCH, E14_SCRATCH_LEN, E14_LOWMEM, E14_LOWMEM_LEN };
    const gm_selftest_t t = { "en14", e14_tests, (int)(sizeof e14_tests / sizeof *e14_tests), E14_ROUNDS, r, 2, e14_randomize, e14_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN14)
   RT_TEST_EN14="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   the cheep cheep's execute (EN_PUKUPUKU / EN_TOGEPUKU ...: so in 1-4, RT_WARP=0,3,0,0, every frame
   from the start, once per cheep cheep alive) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is the cheep cheep's execute: leave fn_3_E6210 out of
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
static void e14_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN14");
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
            rt_log("test", "RT_TEST_EN14: the archive %s queued", s->arc);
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
        rt_log("test", "RT_TEST_EN14: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (the cheep cheep's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en14_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e14_selftest(GM_PASS);
    e14_spawn(GM_PASS);
    *ctx = keep;
}
