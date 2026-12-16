/* gm_en_09.c - d_enemiesNP's enemy units (linked 0x80A26AC0-0x80A38A3F), the profiles built at
 * 0x80A26AC0-0x80A367F0: daEnItem_c (EN_ITEM), daEnItemIvy_c (EN_ITEM_IVY), daEnIwao_c (EN_IWAO),
 * daEnJellyFish_c (EN_JELLY_FISH), daEnJimenBigFpakkun_c (EN_JIMEN_BIG_FPAKKUN),
 * daEnJimenBigPakkun_c (EN_JIMEN_BIG_PAKKUN), daEnJimenFPakkun_c (EN_JIMEN_FPAKKUN),
 * daEnJimenPakkun_c (EN_JIMEN_PAKKUN), daEnJugem_c (EN_JUGEM, EN_JUGEM_COIN), daEnJugemBody_c
 * (EN_JUGEM_BODY): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_en-09.md). Functions that were in gm_en_enemies.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daEnIwao_c, daEnJimenBigFpakkun_c, daEnJimenBigPakkun_c); the virtuals by their vtable
 * slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's from its d_enemy.hpp); the rest by
 * use (a name whose comment starts "probably" is a reading of its calls and fields, not of every
 * branch; "not read further" lists what a function calls and reads). Not here: the StateID
 * template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EI_SIZE             3688        /* daEnItem_c */
#define EII_SIZE            1792        /* daEnItemIvy_c */
#define EN_SIZE             1320        /* daEnIwao_c */
#define EJF_SIZE            2256        /* daEnJellyFish_c */
#define EJBF_SIZE           1920        /* daEnJimenBigFpakkun_c */
#define EJBP_SIZE           1920        /* daEnJimenBigPakkun_c */
#define ENJF_SIZE           1920        /* daEnJimenFPakkun_c */
#define EJP_SIZE            1912        /* daEnJimenPakkun_c */
#define EJ_SIZE             1832        /* daEnJugem_c */
#define EJB_SIZE            2096        /* daEnJugemBody_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
#define AC_SCALE_X          220         /* dBaseActor_c: mVec3_c mScale (NSMBW-Decomp's member order) */
#define AC_SCALE_Y          224         /* dBaseActor_c: mScale.y (NSMBW-Decomp's member order) */
#define AC_SCALE_Z          228         /* dBaseActor_c: mScale.z (NSMBW-Decomp's member order) */
#define AC_SPEED_X          232         /* dBaseActor_c: mVec3_c mSpeed (NSMBW-Decomp's member order) */
#define AC_SPEED_Y          236         /* dBaseActor_c: mSpeed.y (NSMBW-Decomp's member order) */
#define AC_SPEED_Z          240         /* dBaseActor_c: mSpeed.z (NSMBW-Decomp's member order) */
#define AC_SPEED_MAX_X      244         /* dBaseActor_c: mVec3_c mSpeedMax (NSMBW-Decomp's member order) */
#define AC_SPEED_MAX_Y      248         /* dBaseActor_c: mSpeedMax.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) (NSMBW-Decomp's member order) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z (NSMBW-Decomp's member order) */
#define AC_MAX_SPEED_F      272         /* dBaseActor_c: float mMaxSpeedF (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DEN_C_STATEID_DIEFALL 0x80357BF4u /* dEn_c::StateID_DieFall */
#define DEN_C_STATEID_DIEFUMI 0x80357BB4u /* dEn_c::StateID_DieFumi */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSCSTAGE_C_M_ISSTAFFCREDIT 0x8042A21Fu /* dScStage_c::m_isStaffCredit */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_8030448C          0x8030448Cu /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_8035346C          0x8035346Cu /* (by use) */
#define D_803534AC          0x803534ACu /* (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_803580C4          0x803580C4u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_809AE280          0x809AE280u /* (by use) */
#define D_80A2D300          0x80A2D300u /* (by use) */
#define EII_BSS_6B48        0x80B16B48u /* (daEnItemIvy_c's bss, by use) */
#define EII_DATA_1BE8       0x80AF1BE8u /* (daEnItemIvy_c's data, by use) */
#define EII_DATA_1F88       0x80AF1F88u /* (daEnItemIvy_c's data, by use) */
#define EII_DATA_5DC0       0x80AD5DC0u /* (daEnItemIvy_c's data, by use) */
#define EII_MEMBER_VT_1E78  0x80AF1E78u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define EII_PROFILE         0x80AF1BA8u /* the profile EN_ITEM_IVY (its build first) and the unit's data after it */
#define EII_RO_1420         0x80AD1420u /* (daEnItemIvy_c's rodata, by use) */
#define EII_SID_DEMOWAIT    0x80B16BD8u /* daEnItemIvy_c StateID_DemoWait (sFStateID_c, its static init) */
#define EII_SID_MOVE        0x80B16B58u /* daEnItemIvy_c StateID_Move (sFStateID_c, its static init) */
#define EII_SID_WAIT        0x80B16B98u /* daEnItemIvy_c StateID_Wait (sFStateID_c, its static init) */
#define EII_VTABLE          0x80AF1BF8u /* daEnItemIvy_c's vtable */
#define EI_BSS_6608         0x80B16608u /* (daEnItem_c's bss, by use) */
#define EI_DATA_0E54        0x80AF0E54u /* (daEnItem_c's data, by use) */
#define EI_DATA_1098        0x80AF1098u /* (daEnItem_c's data, by use) */
#define EI_DATA_10A8        0x80AF10A8u /* (daEnItem_c's data, by use) */
#define EI_DATA_10BC        0x80AF10BCu /* (daEnItem_c's data, by use) */
#define EI_DATA_1114        0x80AF1114u /* (daEnItem_c's data, by use) */
#define EI_DATA_1120        0x80AF1120u /* (daEnItem_c's data, by use) */
#define EI_DATA_1130        0x80AF1130u /* (daEnItem_c's data, by use) */
#define EI_DATA_1144        0x80AF1144u /* (daEnItem_c's data, by use) */
#define EI_DATA_115C        0x80AF115Cu /* (daEnItem_c's data, by use) */
#define EI_DATA_1190        0x80AF1190u /* (daEnItem_c's data, by use) */
#define EI_DATA_11A4        0x80AF11A4u /* (daEnItem_c's data, by use) */
#define EI_DATA_1B40        0x80AF1B40u /* (daEnItem_c's data, by use) */
#define EI_DATA_1B74        0x80AF1B74u /* (daEnItem_c's data, by use) */
#define EI_DATA_5DC0        0x80AD5DC0u /* (daEnItem_c's data, by use) */
#define EI_DATA_EFF0        0x80AEEFF0u /* (daEnItem_c's data, by use) */
#define EI_PROFILE          0x80AF0E48u /* the profile EN_ITEM (its build first) and the unit's data after it */
#define EI_RO_1100          0x80AD1100u /* (daEnItem_c's rodata, by use) */
#define EI_RO_1198          0x80AD1198u /* (daEnItem_c's rodata, by use) */
#define EI_RO_11A0          0x80AD11A0u /* (daEnItem_c's rodata, by use) */
#define EI_RO_1210          0x80AD1210u /* (daEnItem_c's rodata, by use) */
#define EI_RO_130C          0x80AD130Cu /* (daEnItem_c's rodata, by use) */
#define EI_SID_BIGCOINBREAK 0x80B16A58u /* daEnItem_c StateID_BigCoinBreak (sFStateID_c, its static init) */
#define EI_SID_DROPMOVE     0x80B16698u /* daEnItem_c StateID_DropMove (sFStateID_c, its static init) */
#define EI_SID_KINOKOMOVE   0x80B16718u /* daEnItem_c StateID_KinokoMove (sFStateID_c, its static init) */
#define EI_VTABLE           0x80AF1210u /* daEnItem_c's vtable */
#define EJBF_DATA_5DC0      0x80AD5DC0u /* (daEnJimenBigFpakkun_c's data, by use) */
#define EJBF_RO_1578        0x80AD1578u /* (daEnJimenBigFpakkun_c's rodata, by use) */
#define EJBF_VTABLE         0x80AF27F8u /* daEnJimenBigFpakkun_c's vtable */
#define EJBP_DATA_5DC0      0x80AD5DC0u /* (daEnJimenBigPakkun_c's data, by use) */
#define EJBP_RO_15E0        0x80AD15E0u /* (daEnJimenBigPakkun_c's rodata, by use) */
#define EJBP_VTABLE         0x80AF2AD0u /* daEnJimenBigPakkun_c's vtable */
#define EJB_BSS_7008        0x80B17008u /* (daEnJugemBody_c's bss, by use) */
#define EJB_DATA_3AD8       0x80AF3AD8u /* (daEnJugemBody_c's data, by use) */
#define EJB_DATA_3EA4       0x80AF3EA4u /* (daEnJugemBody_c's data, by use) */
#define EJB_DATA_3ED8       0x80AF3ED8u /* (daEnJugemBody_c's data, by use) */
#define EJB_DATA_5DC0       0x80AD5DC0u /* (daEnJugemBody_c's data, by use) */
#define EJB_PROFILE         0x80AF3A78u /* the profile EN_JUGEM_BODY (its build first) and the unit's data after it */
#define EJB_RO_1840         0x80AD1840u /* (daEnJugemBody_c's rodata, by use) */
#define EJB_RO_1918         0x80AD1918u /* (daEnJugemBody_c's rodata, by use) */
#define EJB_RO_1964         0x80AD1964u /* (daEnJugemBody_c's rodata, by use) */
#define EJB_SID_DIEFALL     0x80B170D4u /* daEnJugemBody_c StateID_DieFall (sFStateID_c, its static init) */
#define EJB_SID_DIEFUMI     0x80B17094u /* daEnJugemBody_c StateID_DieFumi (sFStateID_c, its static init) */
#define EJB_SID_MOVE        0x80B17018u /* daEnJugemBody_c StateID_Move (sFStateID_c, its static init) */
#define EJB_SID_THROWACTOR  0x80B17058u /* daEnJugemBody_c StateID_ThrowActor (sFStateID_c, its static init) */
#define EJB_VTABLE          0x80AF3AF0u /* daEnJugemBody_c's vtable */
#define EJF_BSS_6C08        0x80B16C08u /* (daEnJellyFish_c's bss, by use) */
#define EJF_DATA_22F0       0x80AF22F0u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_22F8       0x80AF22F8u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2304       0x80AF2304u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2310       0x80AF2310u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_231C       0x80AF231Cu /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2328       0x80AF2328u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2330       0x80AF2330u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2340       0x80AF2340u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2350       0x80AF2350u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2360       0x80AF2360u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_2780       0x80AF2780u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_27B4       0x80AF27B4u /* (daEnJellyFish_c's data, by use) */
#define EJF_DATA_5DC0       0x80AD5DC0u /* (daEnJellyFish_c's data, by use) */
#define EJF_PROFILE         0x80AF2250u /* the profile EN_JELLY_FISH (its build first) and the unit's data after it */
#define EJF_RO_1448         0x80AD1448u /* (daEnJellyFish_c's rodata, by use) */
#define EJF_SID_ICE         0x80B16D14u /* daEnJellyFish_c StateID_Ice (sFStateID_c, its static init) */
#define EJF_SID_MOVEDOWN    0x80B16C98u /* daEnJellyFish_c StateID_MoveDown (sFStateID_c, its static init) */
#define EJF_SID_MOVEUP      0x80B16C58u /* daEnJellyFish_c StateID_MoveUp (sFStateID_c, its static init) */
#define EJF_SID_WAIT        0x80B16C18u /* daEnJellyFish_c StateID_Wait (sFStateID_c, its static init) */
#define EJF_VTABLE          0x80AF2370u /* daEnJellyFish_c's vtable */
#define EJP_BSS_6E08        0x80B16E08u /* (daEnJimenPakkun_c's bss, by use) */
#define EJP_DATA_31CC       0x80AF31CCu /* (daEnJimenPakkun_c's data, by use) */
#define EJP_DATA_3548       0x80AF3548u /* (daEnJimenPakkun_c's data, by use) */
#define EJP_DATA_5DC0       0x80AD5DC0u /* (daEnJimenPakkun_c's data, by use) */
#define EJP_PROFILE         0x80AF31C0u /* the profile EN_JIMEN_PAKKUN (its build first) and the unit's data after it */
#define EJP_RO_1688         0x80AD1688u /* (daEnJimenPakkun_c's rodata, by use) */
#define EJP_RO_16A0         0x80AD16A0u /* (daEnJimenPakkun_c's rodata, by use) */
#define EJP_VTABLE          0x80AF31D8u /* daEnJimenPakkun_c's vtable */
#define EJ_BSS_6E88         0x80B16E88u /* (daEnJugem_c's bss, by use) */
#define EJ_DATA_35C8        0x80AF35C8u /* (daEnJugem_c's data, by use) */
#define EJ_DATA_35D8        0x80AF35D8u /* (daEnJugem_c's data, by use) */
#define EJ_DATA_3A40        0x80AF3A40u /* (daEnJugem_c's data, by use) */
#define EJ_DATA_5DC0        0x80AD5DC0u /* (daEnJugem_c's data, by use) */
#define EJ_PROFILE          0x80AF35B0u /* the profile EN_JUGEM (its build first) and the unit's data after it */
#define EJ_RO_1728          0x80AD1728u /* (daEnJugem_c's rodata, by use) */
#define EJ_RO_1760          0x80AD1760u /* (daEnJugem_c's rodata, by use) */
#define EJ_RO_1784          0x80AD1784u /* (daEnJugem_c's rodata, by use) */
#define EJ_RO_1790          0x80AD1790u /* (daEnJugem_c's rodata, by use) */
#define EJ_SID_CLOUDMOVE    0x80B16FD8u /* daEnJugem_c StateID_CloudMove (sFStateID_c, its static init) */
#define EJ_SID_CLOUDWAIT    0x80B16F98u /* daEnJugem_c StateID_CloudWait (sFStateID_c, its static init) */
#define EJ_SID_ENTRYBLOCK   0x80B16E98u /* daEnJugem_c StateID_EntryBlock (sFStateID_c, its static init) */
#define EJ_SID_ENTRYJUGEM   0x80B16ED8u /* daEnJugem_c StateID_EntryJugem (sFStateID_c, its static init) */
#define EJ_SID_ESCAPE       0x80B16F58u /* daEnJugem_c StateID_Escape (sFStateID_c, its static init) */
#define EJ_SID_MOVE         0x80B16F18u /* daEnJugem_c StateID_Move (sFStateID_c, its static init) */
#define EJ_VTABLE           0x80AF3618u /* daEnJugem_c's vtable */
#define ENJF_BSS_6D48       0x80B16D48u /* (daEnJimenFPakkun_c's bss, by use) */
#define ENJF_DATA_2D9C      0x80AF2D9Cu /* (daEnJimenFPakkun_c's data, by use) */
#define ENJF_DATA_2DAC      0x80AF2DACu /* (daEnJimenFPakkun_c's data, by use) */
#define ENJF_DATA_2DC0      0x80AF2DC0u /* (daEnJimenFPakkun_c's data, by use) */
#define ENJF_DATA_318C      0x80AF318Cu /* (daEnJimenFPakkun_c's data, by use) */
#define ENJF_DATA_5DC0      0x80AD5DC0u /* (daEnJimenFPakkun_c's data, by use) */
#define ENJF_PROFILE        0x80AF2D90u /* the profile EN_JIMEN_FPAKKUN (its build first) and the unit's data after it */
#define ENJF_RO_1630        0x80AD1630u /* (daEnJimenFPakkun_c's rodata, by use) */
#define ENJF_RO_1634        0x80AD1634u /* (daEnJimenFPakkun_c's rodata, by use) */
#define ENJF_SID_ATTACK     0x80B16DD8u /* daEnJimenFPakkun_c StateID_Attack (sFStateID_c, its static init) */
#define ENJF_SID_ATTACKREADY 0x80B16D98u /* daEnJimenFPakkun_c StateID_AttackReady (sFStateID_c, its static init) */
#define ENJF_SID_WAIT       0x80B16D58u /* daEnJimenFPakkun_c StateID_Wait (sFStateID_c, its static init) */
#define ENJF_VTABLE         0x80AF2DD0u /* daEnJimenFPakkun_c's vtable */
#define EN_VTABLE           0x80AF1FD0u /* daEnIwao_c's vtable */
#define F_0                 0x80AD1194u /* 0f */
#define F_0_0234375         0x80AD17F8u /* 0.0234375f */
#define F_0_142C            0x80AD142Cu /* 0f */
#define F_0_1448            0x80AD1448u /* 0f */
#define F_0_157C            0x80AD157Cu /* 0f */
#define F_0_15E4            0x80AD15E4u /* 0f */
#define F_0_1654            0x80AD1654u /* 0f */
#define F_0_1758            0x80AD1758u /* 0f */
#define F_0_17B0            0x80AD17B0u /* 0f */
#define F_0_1850            0x80AD1850u /* 0f */
#define F_0_188C            0x80AD188Cu /* 0f */
#define F_0_2               0x80AD14D4u /* 0.2f */
#define F_0_5               0x80AD127Cu /* 0.5f */
#define F_0_5_1894          0x80AD1894u /* 0.5f */
#define F_1                 0x80AD1270u /* 1f */
#define F_12                0x80AD12B0u /* 12f */
#define F_14                0x80AD1950u /* 14f */
#define F_16                0x80AD128Cu /* 16f */
#define F_16_15C4           0x80AD15C4u /* 16f */
#define F_16_1614           0x80AD1614u /* 16f */
#define F_16_194C           0x80AD194Cu /* 16f */
#define F_1_1428            0x80AD1428u /* 1f */
#define F_1_1460            0x80AD1460u /* 1f */
#define F_1_15BC            0x80AD15BCu /* 1f */
#define F_1_160C            0x80AD160Cu /* 1f */
#define F_1_1700            0x80AD1700u /* 1f */
#define F_1_17C0            0x80AD17C0u /* 1f */
#define F_1_1914            0x80AD1914u /* 1f */
#define F_1_5               0x8042C1BCu /* 1.5f */
#define F_1_5_166C          0x80AD166Cu /* 1.5f */
#define F_2                 0x80AD12C0u /* 2f */
#define F_200               0x80AD14A8u /* 200f */
#define F_224               0x80AD1668u /* 224f */
#define F_24                0x80AD17C4u /* 24f */
#define F_26                0x80AD1370u /* 26f */
#define F_2_14DC            0x80AD14DCu /* 2f */
#define F_2_17D0            0x80AD17D0u /* 2f */
#define F_2_5               0x80AD12C4u /* 2.5f */
#define F_33                0x80AD1664u /* 33f */
#define F_3_9               0x8042C2D4u /* 3.9f */
#define F_4                 0x80AD12A0u /* 4f */
#define F_4500              0x80AD1958u /* 4500f */
#define F_48                0x80AD1380u /* 48f */
#define F_5                 0x80AD14D0u /* 5f */
#define F_50                0x80AD14B4u /* 50f */
#define F_5500              0x80AD1300u /* 5500f */
#define F_5500_18B8         0x80AD18B8u /* 5500f */
#define F_5_15C0            0x80AD15C0u /* 5f */
#define F_5_1610            0x80AD1610u /* 5f */
#define F_600               0x80AD1298u /* 600f */
#define F_8                 0x80AD126Cu /* 8f */
#define F_80                0x80AD1308u /* 80f */
#define F_8_1658            0x80AD1658u /* 8f */
#define F_M0_0625           0x8042C1B8u /* -0.0625f */
#define F_M0_1875           0x80AD1294u /* -0.1875f */
#define F_M0_24375          0x8042C2D0u /* -0.24375f */
#define F_M1                0x80AD12C8u /* -1f */
#define F_M1_5              0x8042C1C0u /* -1.5f */
#define F_M1_5_1808         0x80AD1808u /* -1.5f */
#define F_M4                0x8042C2D8u /* -4f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define PY_COIN             0x80354EA0u /* daPyMng_c::mCoin[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define SCOREMNG_P          0x8042A050u /* dScoreMng_c::m_instance */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */

/* 0x80A26AC0: the profile's build (EN_ITEM): new daEnItem_c, its constructor inlined (the vtable 0x80AF1210) */
static void ei_build(GM_CTX) {
    I2_FN(0x80A26AC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 3688;
    BL(0x80A26ADCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A26AECu, hle___ct__5dEn_cFv);
        R(3) = R(28) + 1316;
        R(4) = EI_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x80A26B00u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        BL(0x80A26B10u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1412;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 10;
        BL(0x80A26B30u, __construct_array_802DC9A0);
        NV_R(27, R(28) + 2052);
        R(3) = R(27);
        BL(0x80A26B3Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EI_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(28) + 2108, R(29));
        R(3) = R(28) + 2124;
        gm_set_u32(R(28) + 2112, R(4));
        gm_set_u32(R(28) + 2116, R(29));
        gm_set_u32(R(28) + 2120, R(29));
        BL(0x80A26B68u, hle___ct__12mAllocator_cFv);
        NV_R(27, R(28) + 2156);
        R(3) = D_80329548;
        gm_set_u32(R(28) + 2112, R(3));
        R(3) = R(27);
        gm_set_u32(R(28) + 2152, R(29));
        BL(0x80A26B84u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, R(28) + 2452);
        NV_R(30, LEVEL_EFFECT_VT);
        gm_set_u32(R(27) + 0, R(30));
        R(3) = R(31);
        gm_set_u32(R(27) + 276, R(29));
        gm_set_u32(R(27) + 280, R(29));
        gm_set_u8(R(27) + 284, (uint8_t)R(29));
        gm_set_u8(R(27) + 285, (uint8_t)R(29));
        gm_set_u32(R(27) + 288, R(29));
        gm_set_u32(R(27) + 292, R(29));
        BL(0x80A26BB4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(31) + 0, R(30));
        NV_R(27, R(28) + 2748);
        R(3) = R(27);
        gm_set_u32(R(31) + 276, R(29));
        gm_set_u32(R(31) + 280, R(29));
        gm_set_u8(R(31) + 284, (uint8_t)R(29));
        gm_set_u8(R(31) + 285, (uint8_t)R(29));
        gm_set_u32(R(31) + 288, R(29));
        gm_set_u32(R(31) + 292, R(29));
        BL(0x80A26BDCu, hle___ct__Q23EGG6EffectFv);
        NV_R(30, 0x809D0000u);
        R(3) = EI_DATA_EFF0;
        NV_R(31, 0x809A0000u);
        gm_set_u32(R(27) + 0, R(3));
        R(3) = R(28) + 3108;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(6) = 12;
        R(7) = 10;
        BL(0x80A26C08u, __construct_array_802DC9A0);
        R(3) = R(28) + 3228;
        R(4) = R(30) + 10544;
        R(5) = R(31) + 12000;
        R(6) = 12;
        R(7) = 10;
        BL(0x80A26C20u, __construct_array_802DC9A0);
        R(3) = R(28) + 3628;
        BL(0x80A26C28u, hle_fn_8016A740);
        R(3) = 0x80AD0000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(28) + 3656, R(4));
        LFS(0, F_0);
        STFS(R(28) + 3672, 0);
        gm_set_u32(R(28) + 3676, R(29));
        gm_set_u32(R(28) + 3680, R(29));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x80A26C70: daEnItem_c::create (vtable 0x80AF1210 + 0x8) */
static void ei_create(GM_CTX) {
    I2_FN(0x80A26C70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(26, R(3));
    NV_R(31, EI_RO_1100);
    NV_R(29, gm_u32(R(3) + FB_PARAM));
    R(4) = R(26);
    NV_R(30, EI_BSS_6608);
    R(5) = R(31) + 304;
    R(6) = 3;
    R(3) = R(3) + 328;
    BL(0x80A26CB0u, hle_fn_8008C440);
    R(0) = gm_u8(R(26) + 911);
    R(4) = 8;
    R(3) = 0;
    st16(base, (R(26) + 868), R(4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u8(R(26) + 3579, (uint8_t)R(3));
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 352);
        STFS(R(26) + AC_POS_Z, 0);
        skip_1 = 1;
    }
    if (!skip_1) {
        R(0) = rotl32(R(29), 21) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 356);
            STFS(R(26) + AC_POS_Z, 0);
            skip_1 = 1;
        }
        if (!skip_1) {
            LFS(0, R(31) + 360);
            STFS(R(26) + AC_POS_Z, 0);
        }
    }
    NV_R(24, rotl32(R(29), 8) & 0x7Fu);
    LFS(1, R(31) + 372);
    R(3) = R(31) + 168;
    LFS(0, R(31) + 376);
    LFS(2, R(31) + 368);
    R(0) = R(24) - 11;
    LFS(4, R(31) + 148);
    NV_R(20, 1);
    R(5) = 0;
    LFS(7, R(26) + AC_POS_X);
    LFS(6, R(26) + AC_POS_Y);
    NV_R(27, rotl32(R(29), 27) & 0x3u);
    LFS(5, R(26) + AC_POS_Z);
    NV_R(21, R(29) & 0x1Fu);
    LFS(3, R(31) + 364);
    NV_R(22, rotl32(R(29), 1) & 0x1u);
    LFS(10, R(3) + 4);
    NV_R(23, rotl32(R(29), 23) & 0x1u);
    LFS(11, R(31) + 168);
    NV_R(25, rotl32(R(29), 16) & 0x3u);
    LFS(8, R(3) + 12);
    R(12) = rotl32(R(29), 14) & 0x3u;
    LFS(9, R(3) + 8);
    R(11) = rotl32(R(29), 20) & 0x1u;
    R(10) = rotl32(R(29), 18) & 0x1u;
    R(9) = rotl32(R(29), 19) & 0x1u;
    R(8) = rotl32(R(29), 12) & 0x3u;
    R(7) = rotl32(R(29), 10) & 0x3u;
    R(6) = 2;
    R(4) = -1;
    R(3) = 100;
    NV_R(28, rotl32(R(29), 25) & 0x1u);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(26) + 3072, 7);
    NV_R(29, rotl32(R(29), 22) & 0x1u);
    STFS(R(26) + 3076, 6);
    STFS(R(26) + 3080, 5);
    STFS(R(26) + 208, 4);
    STFS(R(26) + 212, 3);
    STFS(R(26) + 216, 4);
    STFS(R(26) + AC_SCALE_X, 2);
    STFS(R(26) + AC_SCALE_Y, 2);
    STFS(R(26) + AC_SCALE_Z, 2);
    STFS(R(26) + 800, 11);
    STFS(R(26) + 804, 10);
    STFS(R(26) + 792, 9);
    STFS(R(26) + 796, 8);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(26) + 824, 1);
    STFS(R(26) + 828, 1);
    STFS(R(26) + 832, 0);
    STFS(R(26) + 836, 0);
    gm_set_u8(R(26) + 877, (uint8_t)R(20));
    gm_set_u32(R(26) + 3468, R(21));
    gm_set_u8(R(26) + 840, (uint8_t)R(22));
    gm_set_u32(R(26) + 3484, R(23));
    gm_set_u32(R(26) + 3476, R(24));
    gm_set_u32(R(26) + 3472, R(25));
    gm_set_u32(R(26) + 3480, R(12));
    gm_set_u32(R(26) + 3432, R(11));
    gm_set_u32(R(26) + 3488, R(10));
    gm_set_u32(R(26) + 3504, R(9));
    gm_set_u32(R(26) + 3492, R(8));
    gm_set_u32(R(26) + 3496, R(7));
    gm_set_u32(R(26) + 3448, R(6));
    st16(base, (R(26) + 3534), R(27));
    gm_set_u32(R(26) + 3052, R(5));
    gm_set_u8(R(26) + 3583, (uint8_t)R(4));
    gm_set_u8(R(26) + 3573, (uint8_t)R(20));
    st16(base, (R(26) + 3524), R(3));
    gm_set_u8(R(26) + 3576, (uint8_t)R(5));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(26);
        BL(0x80A26E28u, hle_fn_3_892A0);
    } else {
        R(3) = R(26);
        R(4) = R(28);
        BL(0x80A26E38u, hle_fn_3_89150);
    }
    R(3) = R(26);
    BL(0x80A26E40u, hle_fn_3_89370);
    R(0) = ld16(base, (R(26) + 3530));
    if (CMPU(R(0), 0xEu) == 0) {
        R(4) = R(26);
        R(3) = R(26) + 492;
        R(5) = R(31) + 232;
        R(6) = R(31) + 260;
        R(7) = R(31) + 288;
        BL(0x80A26E64u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    } else {
        R(4) = R(26);
        R(3) = R(26) + 492;
        R(5) = R(31) + 216;
        R(6) = R(31) + 260;
        R(7) = R(31) + 272;
        BL(0x80A26E80u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
    R(4) = ld16(base, (R(26) + 3530));
    LFS(0, R(26) + AC_POS_X);
    cr_cmp_u(ctx, 0, R(4), 0xDu);
    STFS(R(26) + 568, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(4, R(31) + 380);
        LFS(2, R(31) + 384);
        LFS(3, R(31) + 368);
        LFS(1, R(31) + 148);
        LFS(0, R(31) + 388);
        STFS(R(26) + AC_SCALE_X, 4);
        STFS(R(26) + AC_SCALE_Y, 4);
        STFS(R(26) + AC_SCALE_Z, 4);
        STFS(R(26) + 208, 3);
        STFS(R(26) + 212, 2);
        STFS(R(26) + 216, 1);
        STFS(R(26) + 356, 3);
        STFS(R(26) + 360, 2);
        STFS(R(26) + 364, 0);
        STFS(R(26) + 368, 2);
    } else {
        if (CMPU(R(4), 0x10u) == 0) {
            LFS(0, R(31) + 392);
            R(3) = R(26);
            STFS(R(26) + AC_SCALE_X, 0);
            STFS(R(26) + AC_SCALE_Y, 0);
            STFS(R(26) + AC_SCALE_Z, 0);
            BL(0x80A26EF4u, hle_fn_3_84E20);
            LFS(1, R(31) + 396);
            R(3) = R(26);
            LFS(0, R(26) + AC_POS_Y);
            R(4) = R(30) + 1040;
            FS(0, F(1) + F(0));
            STFS(R(26) + 3408, 0);
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A26F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        if (CMPU(R(4), 0x3u) == 0) {
            R(3) = R(26);
            BL(0x80A26F34u, hle_fn_3_84E20);
            LFS(0, R(26) + AC_POS_Y);
            R(3) = R(26);
            LFS(1, R(31) + 396);
            R(4) = R(30) + 656;
            FS(0, F(0) + F(1));
            STFS(R(26) + AC_POS_Y, 0);
            FS(0, F(1) + F(0));
            STFS(R(26) + 3408, 0);
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A26F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
    }
    R(4) = ld16(base, (R(26) + 3530));
    R(3) = R(26);
    BL(0x80A26F78u, hle_fn_3_84E20);
    R(0) = ld16(base, (R(26) + 3530));
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(26) + 3656);
        R(3) = R(26) + 3656;
        R(4) = R(26) + 3628;
        R(5) = 2;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A26FA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(26);
    BL(0x80A26FA8u, hle_fn_3_89340);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(26) + 3580, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(26) + 3488);
    if (CMPS(R(0), 0) != 0) {
        LFS(3, R(31) + 368);
        R(3) = R(26) + 328;
        LFS(2, R(31) + 400);
        LFS(1, R(31) + 148);
        LFS(0, R(31) + 404);
        STFS(R(26) + AC_SPEED_MAX_X, 3);
        STFS(R(26) + AC_SPEED_MAX_Y, 2);
        STFS(R(26) + 252, 1);
        STFS(R(26) + AC_ACCEL_Y, 0);
        BL(0x80A26FECu, hle_ActivePhysics_AddToList);
        LFS(1, R(31) + 148);
        R(3) = R(26);
        LFS(0, R(31) + 408);
        R(4) = R(30) + 208;
        STFS(R(26) + AC_SPEED_Y, 1);
        STFS(R(26) + AC_POS_Z, 0);
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27014u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(11) = sp + 80;
        return;
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(3) = R(26);
        R(4) = R(30) + 592;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2703Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 408);
        R(3) = 1;
        STFS(R(26) + AC_POS_Z, 0);
        R(11) = sp + 80;
        return;
    }
    R(0) = gm_u32(R(26) + 3504);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(3) = R(26);
        R(4) = R(30) + 1232;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27070u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 412);
        R(3) = 1;
        STFS(R(26) + AC_POS_Z, 0);
        R(11) = sp + 80;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(3) = R(26);
        R(4) = R(30) + 144;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A270A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + 408);
        R(3) = 1;
        STFS(R(26) + AC_POS_Z, 0);
        R(11) = sp + 80;
        return;
    }
    R(0) = gm_u32(R(26) + 3476);
    if (CMPU(R(0), 0xFu) <= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = EI_DATA_0E54;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x80A270D4u: {
            R(3) = R(26);
            R(4) = R(26) + AC_POS_X;
            BL(0x80A270E0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            R(0) = R(3) ^ 0x1u;
            gm_set_u8(R(26) + 840, (uint8_t)R(0));
            R(3) = R(26);
            R(4) = R(30) + 784;
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A27100u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(26);
            BL(0x80A27108u, hle_fn_3_85E00);
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A27110u: {
            R(3) = R(26);
            BL(0x80A27118u, hle_fn_3_85D20);
            R(3) = R(26);
            BL(0x80A27120u, hle_fn_3_85E00);
            R(0) = gm_u8(R(26) + 840);
            R(4) = R(31) + 152;
            LFS(0, R(31) + 392);
            R(3) = 1;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            STFS(R(26) + AC_SPEED_Y, 0);
            LFS(0, R(4) + R(0));
            STFS(R(26) + AC_SPEED_X, 0);
            R(11) = sp + 80;
            return;
        }
        case 0x80A27144u: {
            R(0) = ld16(base, (R(26) + 3530));
            LFS(0, R(31) + 360);
            cr_cmp_u(ctx, 0, R(0), 0xDu);
            STFS(R(26) + AC_POS_Z, 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(26) + AC_POS_Y);
                LFS(0, R(31) + 416);
                FS(0, F(1) + F(0));
                STFS(R(26) + AC_POS_Y, 0);
            }
            if (CMPU(R(27), 0x3u) == 0) {
                R(0) = 1;
                gm_set_u8(R(26) + 3579, (uint8_t)R(0));
            }
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 720;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A27190u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A27198u: {
            R(3) = R(26);
            BL(0x80A271A0u, hle_fn_3_85D20);
            R(0) = gm_u32(R(26) + 3484);
            if (CMPS(R(0), 0) != 0) {
                LFS(0, R(31) + 148);
                R(0) = 9;
                STFS(R(26) + AC_SPEED_Y, 0);
                STFS(R(26) + AC_SPEED_X, 0);
                st16(base, (R(26) + 3532), R(0));
            } else {
                R(0) = gm_u8(R(26) + 840);
                R(3) = R(31) + 152;
                LFS(0, R(31) + 416);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                STFS(R(26) + AC_SPEED_Y, 0);
                LFS(0, R(3) + R(0));
                STFS(R(26) + AC_SPEED_X, 0);
            }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A271E8u: {
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 464;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A27200u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A27208u: {
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 528;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A27220u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A27228u: {
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 528;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A27240u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A27248u: {
            R(0) = ld16(base, (R(26) + 3530));
            LFS(1, R(31) + 416);
            if (CMPU(R(0), 0xBu) == 0) {
                LFS(0, R(31) + 424);
                STFS(R(26) + AC_POS_Z, 0);
                LFS(1, R(31) + 420);
            }
            R(0) = gm_u32(R(26) + 3496);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(26) + 840);
                R(3) = R(31) + 344;
                LFS(0, R(31) + 148);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                STFS(R(26) + AC_SPEED_Y, 1);
                LFS(1, R(3) + R(0));
                STFS(R(26) + AC_SPEED_X, 1);
                STFS(R(26) + AC_SPEED_Z, 0);
            } else {
                R(0) = gm_u8(R(26) + 840);
                R(3) = R(31) + 152;
                LFS(0, R(31) + 148);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                STFS(R(26) + AC_SPEED_Y, 1);
                LFS(1, R(3) + R(0));
                STFS(R(26) + AC_SPEED_X, 1);
                STFS(R(26) + AC_SPEED_Z, 0);
            }
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 848;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A272CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A272D4u: {
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 912;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A272ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A272F4u: {
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 976;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A2730Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A27314u: {
            R(3) = 0x80430000u;
            R(5) = 0x80430000u;
            R(4) = gm_u32(SCSTAGE_P);
            R(3) = gm_u32(D_80429F30);
            R(4) = gm_u8(R(4) + 4622);
            LFS(1, R(26) + 3072);
            LFS(2, R(26) + 3076);
            BL(0x80A27334u, RestoreObjectState_800B0FD0);
            R(0) = R(3) & 0xFFFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 2;
                R(11) = sp + 80;
                return;
            }
            R(3) = R(26);
            BL(0x80A2734Cu, hle_fn_3_85E00);
            R(12) = gm_u32(R(26) + FB_VTABLE);
            R(3) = R(26);
            R(4) = R(30) + 1168;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A27364u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            R(11) = sp + 80;
            return;
        }
        case 0x80A2736Cu: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = gm_u32(R(26) + 3468);
    BL(0x80A27374u, hle_fn_3_1C6A0);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(26) + 3480);
        if (CMPU(R(0), 0x3u) == 0) {
            NV_R(27, 3);
        }
    }
    R(3) = ld16(base, (R(26) + 3530));
    if (CMPU(R(3), 0xBu) == 0) {
        LFS(0, R(31) + 424);
        R(0) = 0;
        STFS(R(26) + AC_POS_Z, 0);
        R(3) = R(26);
        R(4) = R(30) + 400;
        gm_set_u32(R(26) + 3500, R(27));
        gm_set_u32(R(26) + 3520, R(0));
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A273C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(11) = sp + 80;
        return;
    }
    if (CMPU(R(27), 0x3u) == 0) {
        LFS(2, R(26) + AC_POS_Y);
        R(0) = 1;
        LFS(1, R(31) + 396);
        cr_cmp_u(ctx, 0, R(3), 0xDu);
        LFS(0, R(31) + 428);
        FS(1, F(2) - F(1));
        STFS(R(26) + AC_SPEED_Y, 0);
        STFS(R(26) + 3408, 1);
        gm_set_u8(R(26) + 3579, (uint8_t)R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 432);
            FS(0, F(2) - F(0));
            STFS(R(26) + 3408, 0);
        }
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(3) = R(26);
        R(4) = R(30) + 80;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27420u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 396);
        R(3) = R(26);
        LFS(0, R(26) + AC_POS_Y);
        R(4) = R(30) + 16;
        FS(0, F(1) + F(0));
        STFS(R(26) + 3408, 0);
        R(12) = gm_u32(R(26) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2744Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x80A27470: daEnItem_c::postCreate (vtable 0x80AF1210 + 0x10) */
static void ei_postCreate(GM_CTX) {
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 3616, 2);
    STFS(R(3) + 3620, 1);
    STFS(R(3) + 3624, 0);
    hle_PClownCarAfterCreate(ctx, base); return;
}

/* 0x80A27490: daEnItem_c::execute (vtable 0x80AF1210 + 0x20) */
static void ei_execute(GM_CTX) {
    I2_FN(0x80A27490u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(4) = gm_u8(R(3) + 3581);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 3581, (uint8_t)R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A274D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 3468);
    if (CMPU(R(0), 0xAu) != 0) {
        if (CMPU(R(0), 0x12u) != 0) {
            R(0) = gm_u8(R(30) + 3585);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80A27500u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            }
        }
    }
    R(0) = gm_u8(R(30) + 3575);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(30) + AC_POS_Z);
        LFS(1, R(30) + AC_POS_Y);
        LFS(2, R(30) + AC_POS_X);
        STFS(sp + 36, 2);
        STFS(sp + 40, 1);
        STFS(sp + 44, 0);
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
        st16(base, sp + 16, R(0));
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        st16(base, sp + 18, R(0));
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
        st16(base, sp + 20, R(0));
        R(0) = ld16(base, (R(30) + 3530));
        if (CMPU(R(0), 0x3u) == 0) {
            LFS(0, R(31) + 364);
            FS(0, F(1) + F(0));
            STFS(sp + 40, 0);
        } else {
            if (CMPU(R(0), 0x10u) == 0) {
                LFS(0, R(31) + 436);
                FS(0, F(1) + F(0));
                STFS(sp + 40, 0);
            }
        }
        R(3) = sp + 36;
        R(4) = sp + 16;
        R(5) = 1;
        BL(0x80A2757Cu, hle_fn_80064AF0);
        LFS(3, sp + 44);
        R(3) = R(30) + 124;
        LFS(2, sp + 40);
        LFS(1, sp + 36);
        BL(0x80A27590u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 18);
        R(3) = R(30) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A275A4u, hle_applyRotationY__4mMtxFPs);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 124;
        BL(0x80A275B0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 1348;
        R(4) = R(30) + AC_SCALE_X;
        BL(0x80A275BCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 1348;
        R(4) = 0;
        BL(0x80A275C8u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(0) = ld16(base, (R(30) + 3530));
        if (CMPU(R(0), 0x2u) == 0) {
            R(3) = R(30) + 1348;
            BL(0x80A275DCu, hle_fn_80168400);
            gm_set_u32(sp + 12, R(3));
            R(3) = sp + 12;
            R(4) = 0;
            BL(0x80A275ECu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            R(3) = R(30) + 1348;
            R(5) = sp + 96;
            R(4) = 0;
            BL(0x80A275FCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(1, R(30) + AC_POS_Y);
            R(3) = R(30) + 3656;
            LFS(0, R(31) + 364);
            LFS(4, sp + 140);
            FS(1, F(1) + F(0));
            LFS(5, R(30) + AC_POS_Z);
            LFS(6, R(30) + AC_POS_X);
            LFS(3, sp + 124);
            LFS(2, sp + 108);
            LFS(0, R(31) + 440);
            STFS(R(30) + 3084, 2);
            STFS(R(30) + 3088, 3);
            STFS(R(30) + 3092, 4);
            STFS(R(30) + 3660, 6);
            STFS(R(30) + 3664, 1);
            STFS(R(30) + 3668, 5);
            STFS(R(30) + 3672, 0);
            R(12) = gm_u32(R(30) + 3656);
            STFS(sp + 24, 6);
            R(12) = gm_u32(R(12) + 12);
            STFS(sp + 32, 5);
            STFS(sp + 28, 1);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A2765Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = ld16(base, (R(30) + 3530));
        if (CMPU(R(0), 0xBu) == 0) {
            R(3) = R(30) + 1348;
            R(5) = sp + 48;
            R(4) = 0;
            BL(0x80A27678u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(2, sp + 92);
            LFS(1, sp + 76);
            LFS(0, sp + 60);
            STFS(R(30) + 3096, 0);
            STFS(R(30) + 3100, 1);
            STFS(R(30) + 3104, 2);
        }
    }
    R(3) = R(30);
    BL(0x80A27698u, hle_fn_3_860F0);
    R(3) = R(30);
    BL(0x80A276A0u, hle_fn_3_86190);
    LFS(2, R(30) + AC_POS_X);
    R(0) = 0;
    LFS(1, R(30) + AC_POS_Y);
    R(3) = 1;
    LFS(0, R(30) + AC_POS_Z);
    gm_set_u8(R(30) + 3577, (uint8_t)R(0));
    gm_set_u32(R(30) + 3052, R(0));
    STFS(R(30) + 3616, 2);
    STFS(R(30) + 3620, 1);
    STFS(R(30) + 3624, 0);
}

/* 0x80A276E0: daEnItem_c::draw (vtable 0x80AF1210 + 0x2C) */
static void ei_draw(GM_CTX) {
    I2_FN(0x80A276E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = gm_u8(R(3) + 3584);
    NV_R(25, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        R(11) = sp + 112;
        return;
    }
    R(0) = gm_u8(R(3) + 3575);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27728u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = ld16(base, (R(25) + 3530));
        if (CMPU(R(0), 0x2u) != 0) {
            R(3) = 1;
            R(11) = sp + 112;
            return;
        }
        R(12) = gm_u32(R(25) + 3656);
        R(3) = R(25) + 3656;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27748u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(11) = sp + 112;
        return;
    }
    LFS(0, R(3) + 180);
    NV_R(31, R(25));
    LFS(1, R(3) + 176);
    NV_R(29, R(25));
    LFS(2, R(3) + 172);
    NV_R(30, R(3) + 3348);
    STFS(sp + 20, 2);
    NV_R(28, R(3) + 1412);
    NV_R(27, R(3) + 3228);
    NV_R(26, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, sp + 12, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, sp + 14, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, sp + 16, R(0));
    for (;;) {
        LFS(0, R(31) + 3108);
        R(3) = sp + 20;
        STFS(sp + 20, 0);
        R(4) = sp + 12;
        R(5) = 1;
        LFS(0, R(31) + 3112);
        STFS(sp + 24, 0);
        LFS(0, R(31) + 3116);
        STFS(sp + 28, 0);
        R(0) = (int16_t)ld16(base, (R(30) + 0));
        st16(base, sp + 12, R(0));
        R(0) = (int16_t)ld16(base, (R(29) + 3350));
        st16(base, sp + 14, R(0));
        R(0) = (int16_t)ld16(base, (R(29) + 3352));
        st16(base, sp + 16, R(0));
        BL(0x80A277D4u, hle_fn_80064AF0);
        LFS(3, sp + 28);
        R(3) = sp + 32;
        LFS(2, sp + 24);
        LFS(1, sp + 20);
        BL(0x80A277E8u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 14);
        R(3) = R(25) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A277FCu, hle_applyRotationY__4mMtxFPs);
        R(3) = R(28);
        R(4) = sp + 32;
        BL(0x80A27808u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(28);
        R(4) = R(27);
        BL(0x80A27814u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(28);
        R(4) = 0;
        BL(0x80A27820u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27834u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(26, R(26) + 1);
        NV_R(30, R(30) + 6);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 10);
        NV_R(29, R(29) + 6);
        NV_R(28, R(28) + 64);
        NV_R(27, R(27) + 12);
        NV_R(31, R(31) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 1;
    R(11) = sp + 112;
}

/* 0x80A27870: daEnItem_c::doDelete (vtable 0x80AF1210 + 0x14) */
static void ei_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A27880: not read further (by use): no calls; fields + 4, + 100, + 132 */
static void ei_27880(GM_CTX) {
    I2_FN(0x80A27880u);
    R(6) = EI_RO_1100;
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(5) = gm_u8(R(30) + 908);
    if (CMPU(R(5), 0x3u) == 0) {
        R(4) = ld16(base, (R(30) + 8));
        if (CMPU(R(4), 0x3Cu) == 0) {
            R(0) = ld16(base, (R(31) + 3530));
            if (CMPU(R(0), 0xBu) == 0) {
                return;
            }
            R(0) = ld16(base, (R(30) + 3530));
            if (CMPU(R(0), 0xBu) == 0) {
                return;
            }
            R(0) = gm_u8(R(31) + 3572);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(30) + 3572);
                if (CMPS(R(0), 0) == 0) {
                    LFS(1, R(3) + 132);
                    LFS(0, R(6) + 148);
                    LFS(2, R(3) + 100);
                    if (wm_fge(GM_PASS, 1, 0)) {
                        LFS(1, R(6) + 444);
                        LFS(0, R(31) + 172);
                        FS(1, F(1) * F(2));
                        FS(0, F(0) + F(1));
                        STFS(R(31) + 172, 0);
                    }
                }
            }
        }
        if (CMPU(R(4), 0x3Bu) != 0) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(31) + 3577, (uint8_t)R(0));
        LFS(0, R(6) + 148);
        LFS(1, R(31) + 452);
        LFS(2, R(31) + 420);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        LFS(1, R(6) + 448);
        LFS(0, R(31) + 172);
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(31) + 172, 0);
        LFS(0, R(31) + 232);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(31) + 232, 0);
        return;
    }
    if (CMPU(R(5), 0x1u) != 0) {
        if (CMPU(R(5), 0x2u) != 0) {
            return;
        }
    }
    if (CMPU(R(5), 0x2u) == 0) {
        R(0) = gm_u8(R(4) + 45);
        if (CMPU(R(0), 0xFu) == 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 3052, R(0));
            return;
        }
    }
    gm_set_u8(R(31) + 3573, (uint8_t)R(5));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A279ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(31) + 3583, (uint8_t)R(0));
    gm_set_u32(R(31) + 3052, R(30));
}

/* 0x80A279D0: daEnItem_c::setDeathInfo_Quake (vtable 0x80AF1210 + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_setDeathInfo_Quake(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, F_2_5);
    gm_set_u8(R(3) + 1074, (uint8_t)R(0));
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A279F0: daEnItem_c::block_hit_init (vtable 0x80AF1210 + 0x64) */
static void ei_block_hit_init(GM_CTX) {
    I2_FN(0x80A279F0u);
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 3542));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    LFS(0, R(31) + 452);
    STFS(R(3) + 236, 0);
    BL(0x80A27A28u, hle_fn_3_89340);
    if (CMPS(R(3), 0) == 0) {
        R(0) = ld16(base, (R(30) + 3530));
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0xEu) == 0) {
                R(0) = gm_u8(R(30) + 1112);
                R(3) = R(31) + 160;
                gm_set_u8(R(30) + 840, (uint8_t)R(0));
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(0, R(3) + R(0));
                STFS(R(30) + AC_SPEED_X, 0);
            }
            return;
        }
    }
    R(0) = gm_u8(R(30) + 1112);
    R(3) = R(31) + 152;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80A27A90: not read further (by use): calls ei_2c110; fields + 96, + 3530 */
static void ei_27a90(GM_CTX) {
    I2_FN(0x80A27A90u);
    NV_R(31, EI_BSS_6608);
    NV_R(30, R(3));
    BL(0x80A27AB4u, hle_fn_3_89340);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 3579, (uint8_t)R(0));
        R(3) = R(30);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(30) + 3530));
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27B04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPU(R(0), 0xBu) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 400;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A27B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31) + 208;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A27B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A27B60: daEnItem_c::setEatMouth (vtable 0x80AF1210 + 0x88) */
static void ei_setEatMouth(GM_CTX) {
    return;
}

/* 0x80A27B70: daEnItem_c::beginFunsui (vtable 0x80AF1210 + 0x23C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_beginFunsui(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_X);
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(0, F_0);
    STFS(R(3) + 3064, 2);
    STFS(R(3) + 3068, 1);
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A27B90: daEnItem_c::endFunsui (vtable 0x80AF1210 + 0x240; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_endFunsui(GM_CTX) {
    LFS(1, R(3) + 3064);
    LFS(0, R(3) + 3068);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A27BB0: not read further (by use): no calls; fields + 840, + 3530 */
static void ei_27bb0(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xEu) == 0) {
        R(0) = gm_u8(R(3) + 840);
        R(3) = EI_RO_11A0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(3) + R(0));
        return;
    }
    R(0) = gm_u8(R(3) + 840);
    R(3) = EI_RO_1198;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + R(0));
}

/* 0x80A27BF0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, oneSetupType__Q23m3d5mdl_cFv ..; fields + 1348, + 2108, + 3530 (by use) */
static void ei_createModel_7bf0(GM_CTX) {
    I2_FN(0x80A27BF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(5) = 0x80370000u;
    R(5) = gm_u32(R(5) + 31816);
    NV_R(31, R(3));
    NV_R(29, R(4));
    NV_R(27, EI_PROFILE);
    NV_R(28, EI_RO_1100);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x80A27C40u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(5) = 0x80430000u;
    NV_R(29, rotl32(R(29), 2) & 0x3FFFCu);
    R(4) = R(27) + 176;
    R(3) = R(27) + 396;
    R(6) = gm_u32(D_8042A038);
    R(5) = gm_u32(R(3) + R(29));
    R(4) = gm_u32(R(4) + R(29));
    R(3) = R(6) + 4;
    BL(0x80A27C64u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 1344, R(3));
    R(4) = R(27) + 484;
    R(3) = R(31) + 1344;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x80A27C78u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = ld16(base, (R(31) + 3530));
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0xDu) != 0) {
            if (CMPU(R(0), 0x6u) != 0) skip_2 = 1;
        }
    }
    if (!skip_2) {
        gm_set_u32(sp + 32, R(3));
        R(3) = R(31) + 1348;
        R(4) = sp + 32;
        R(5) = R(31) + 1316;
        R(6) = 35;
        R(7) = 1;
        R(8) = 0;
        BL(0x80A27CB8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    } else {
        gm_set_u32(sp + 28, R(3));
        R(3) = R(31) + 1348;
        R(4) = sp + 28;
        R(5) = R(31) + 1316;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80A27CDCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    }
    R(0) = ld16(base, (R(31) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x10u) != 0) skip_3 = 1;
    }
    if (!skip_3) {
        R(3) = R(31) + 1348;
        BL(0x80A27CF8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    } else {
        R(3) = R(31) + 1348;
        BL(0x80A27D04u, hle_oneSetupType__Q23m3d5mdl_cFv);
    }
    R(4) = ld16(base, (R(31) + 3530));
    if (CMPU(R(4), 0x2u) > 0) {
        R(3) = R(4) + 0x10000u;
        R(0) = R(3) - 13;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPU(R(4), 0x6u) != 0) {
                if (CMPU(R(4), 0x4u) != 0) {
                    if (CMPU(R(4), 0xBu) != 0) {
                        if (CMPU(R(4), 0x10u) == 0) {
                            NV_R(27, R(31) + 1412);
                            NV_R(28, 0);
                            for (;;) {
                                gm_set_u32(sp + 8, R(29));
                                R(3) = R(27);
                                R(4) = sp + 8;
                                R(5) = R(31) + 1316;
                                R(6) = 32;
                                R(7) = 1;
                                R(8) = 0;
                                BL(0x80A27E98u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
                                R(3) = R(27);
                                BL(0x80A27EA0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
                                NV_R(28, R(28) + 1);
                                NV_R(27, R(27) + 64);
                                if (CMPS(R(28), 10) >= 0) break;
                                GM_LOOP();
                            }
                            R(3) = R(31) + 1316;
                            BL(0x80A27EB8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
                            R(11) = sp + 80;
                            return;
                        }
                        R(3) = R(31) + 1316;
                        BL(0x80A27EB8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
                        R(11) = sp + 80;
                        return;
                    }
                }
            }
        }
    }
    R(3) = R(31) + 1344;
    R(4) = R(27) + 552;
    BL(0x80A27D54u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(31) + 2052;
    R(4) = sp + 24;
    gm_set_u32(sp + 24, R(29));
    R(5) = sp + 20;
    R(6) = R(31) + 1316;
    R(7) = 0;
    BL(0x80A27D78u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 40, R(30));
    R(3) = R(31) + 2052;
    R(4) = R(31) + 1348;
    R(5) = sp + 40;
    R(6) = 0;
    BL(0x80A27D90u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(28) + 368);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 2052;
    BL(0x80A27DA0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = ld16(base, (R(31) + 3530));
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0xDu) != 0) {
            if (CMPU(R(0), 0x6u) != 0) {
                R(3) = R(31) + 1316;
                BL(0x80A27EB8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
                R(11) = sp + 80;
                return;
            }
        }
    }
    R(3) = R(31) + 1344;
    R(4) = R(27) + 560;
    BL(0x80A27DC8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + 2108, R(3));
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = R(31) + 1316;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(31) + 2112;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 16, R(29));
    BL(0x80A27DF0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = ld16(base, (R(31) + 3530));
    LFS(31, R(28) + 148);
    if (CMPU(R(0), 0x6u) == 0) {
        LFS(31, R(28) + 368);
    } else {
        if (CMPU(R(0), 0xDu) == 0) {
            LFS(31, R(28) + 448);
        }
    }
    R(0) = gm_u32(R(31) + 2108);
    R(3) = R(31) + 2112;
    gm_set_u32(sp + 36, R(0));
    R(4) = R(31) + 1348;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A27E34u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 2112;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A27E4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(3) = R(31) + 2112;
    R(4) = 0;
    BL(0x80A27E5Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(28) + 148);
    R(3) = R(31) + 2112;
    R(4) = 0;
    BL(0x80A27E6Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31) + 1316;
    BL(0x80A27EB8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x80A27EE0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ei_27ee0(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(4) = 0x80000000u;
        R(0) = R(4) + 2048;
        gm_set_u32(R(3) + 3028, R(0));
        gm_set_u32(R(3) + 3040, R(0));
    } else {
        R(0) = 2048;
        gm_set_u32(R(3) + 3028, R(0));
        gm_set_u32(R(3) + 3040, R(0));
    }
    R(8) = 0;
    R(0) = 0x10000u;
    gm_set_u32(R(3) + 3032, R(8));
    R(4) = R(3);
    R(5) = R(3) + 3028;
    gm_set_u32(R(3) + 3036, R(8));
    R(6) = R(3) + 3040;
    R(7) = EI_RO_1210;
    gm_set_u32(R(3) + 3044, R(8));
    gm_set_u32(R(3) + 3048, R(0));
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80A27F40: not read further (by use): calls checkFootEnm__5dBc_cFv, fn_800976B0, checkHead__5dBc_cFUl, ei_28d50, ei_292c0, ei_28a40; fields + 176, + 3572, + 3578 */
static void ei_27f40(GM_CTX) {
    I2_FN(0x80A27F40u);
    NV_R(31, R(3));
    NV_R(29, EI_RO_1100);
    NV_R(28, R(4));
    R(0) = gm_u8(R(3) + 3578);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        LFS(1, R(3) + 176);
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, R(29) + 364);
        LFS(2, R(4) + 60);
        FS(1, F(1) - F(0));
        FU(0) = FU(2) ^ 0x8000000000000000ull;
        if (!wm_fle(GM_PASS, 1, 0)) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(3) + 3578, (uint8_t)R(0));
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(3) + 492;
        BL(0x80A27FBCu, checkFootEnm__5dBc_cFv_80072BC0);
        NV_R(30, R(3));
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x80A27FCCu, hle_fn_800976B0);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, R(29) + 400);
            STFS(R(31) + AC_SPEED_MAX_Y, 0);
        }
        R(0) = R(30) & 0x8000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, 0);
        } else {
            R(0) = cntlzw(R(30));
            NV_R(29, rotl32(R(0), 27) & 0xFFu);
        }
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(31) + 492;
            R(4) = 0;
            BL(0x80A28008u, checkHead__5dBc_cFUl_8006EF40);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 0);
            }
        }
        if (CMPS(R(29), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            R(3) = 3;
            R(0) = 2048;
            gm_set_u8(R(31) + 3578, (uint8_t)R(3));
            gm_set_u32(R(31) + 3028, R(0));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(31) + 3040, R(0));
            }
            R(0) = 0;
            gm_set_u8(R(31) + 3572, (uint8_t)R(0));
            return;
        }
        R(0) = 2;
        gm_set_u8(R(31) + 3578, (uint8_t)R(0));
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = R(3) + 492;
        BL(0x80A28060u, checkFootEnm__5dBc_cFv_80072BC0);
        NV_R(30, R(3));
        R(3) = R(31);
        R(4) = R(31) + AC_POS_X;
        BL(0x80A28070u, hle_fn_800976B0);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, R(29) + 400);
            STFS(R(31) + AC_SPEED_MAX_Y, 0);
        }
        R(0) = R(30) & 0x8000u;
        CR0(ctx, R(0));
        NV_R(29, 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, 1);
        }
        if (CMPS(R(30), 0) == 0) {
            NV_R(29, 1);
        }
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(31) + 492;
            R(4) = 0;
            BL(0x80A280B0u, checkHead__5dBc_cFUl_8006EF40);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 0);
            }
        }
        if (CMPS(R(29), 0) == 0) {
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        R(3) = 3;
        R(0) = 2048;
        gm_set_u8(R(31) + 3578, (uint8_t)R(3));
        gm_set_u32(R(31) + 3028, R(0));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(31) + 3040, R(0));
        }
        R(0) = 0;
        gm_set_u8(R(31) + 3572, (uint8_t)R(0));
        return;
    }
    R(3) = R(3) + 492;
    BL(0x80A280F4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 3572);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 3572, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x80A28118u, hle_fn_3_85F80);
        }
        LFS(0, R(29) + 148);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        BL(0x80A28128u, hle_fn_3_864F0);
        R(3) = R(31);
        BL(0x80A28130u, hle_fn_3_85C70);
    }
}

/* 0x80A28150: not read further (by use): calls checkWallEnm__5dBc_cFPf; fields + 628, + 842, + 3578 */
static void ei_28150(GM_CTX) {
    I2_FN(0x80A28150u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 3578);
    if (CMPU(R(0), 0x3u) == 0) {
        R(4) = 0x80AD0000u;
        R(3) = R(3) + 492;
        LFS(0, F_M1);
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        BL(0x80A28190u, checkWallEnm__5dBc_cFPf_80072CB0);
        R(4) = 0x80AD0000u;
        NV_R(31, R(3));
        LFS(0, F_1);
        R(3) = R(29) + 492;
        STFS(sp + 8, 0);
        R(4) = sp + 8;
        BL(0x80A281ACu, checkWallEnm__5dBc_cFPf_80072CB0);
        R(0) = gm_u8(R(29) + 842);
        NV_R(30, R(3));
        R(0) = R(0) & 0x3u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29) + 492;
            R(4) = sp + 8;
            BL(0x80A281C8u, checkWallEnm__5dBc_cFPf_80072CB0);
            NV_R(30, R(30) | R(3));
        }
        R(3) = gm_u32(R(29) + 628);
        R(0) = R(31) | R(30);
        R(0) = R(3) | R(0);
        gm_set_u32(R(29) + 628, R(0));
    }
}

/* 0x80A28200: not read further (by use): calls fn_800665A0; fields + 628, + 1117 */
static void ei_28200(GM_CTX) {
    I2_FN(0x80A28200u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 628);
    R(0) = R(0) & 0x1FE000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25280);
        BL(0x80A2822Cu, fn_800665A0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 1117);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80AD0000u;
                LFS(0, F_2);
                STFS(R(31) + AC_SPEED_Y, 0);
            } else {
                R(3) = 0x80AD0000u;
                LFS(0, F_1);
                STFS(R(31) + AC_SPEED_Y, 0);
            }
        }
    }
}

/* 0x80A28270: not read further (by use): no calls */
static void ei_28270(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A28280: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 208, + 212, + 216 (by use) */
static void ei_effect_8280(GM_CTX) {
    I2_FN(0x80A28280u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AF0000u;
    R(4) = 0;
    R(5) = sp + 8;
    R(6) = 0;
    LFS(1, R(3) + AC_POS_Z);
    LFS(0, R(3) + 216);
    LFS(3, R(3) + AC_POS_Y);
    FS(4, F(1) + F(0));
    LFS(2, R(3) + 212);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    R(3) = R(7) + 4232;
    FS(0, F(1) + F(0));
    STFS(sp + 12, 2);
    R(7) = 0;
    STFS(sp + 8, 0);
    STFS(sp + 16, 4);
    BL(0x80A282D8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A282F0: not read further (by use): no calls; fields + 3052, + 3583, + 3587 */
static void ei_282f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 3052);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 3583);
        R(4) = (int8_t)R(0);
        if (CMPS(R(4), -1) != 0) {
            R(0) = gm_u8(R(3) + 3587);
            R(0) = (int8_t)R(0);
            R(3) = R(0) - R(4);
            R(0) = R(4) - R(0);
            R(0) = R(3) | R(0);
            R(3) = rotl32(R(0), 1) & 0x1u;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80A28330: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_8004DD00, ei_290b0, fn_800e25a0__11dScoreMng_cFUlii, ei_effect_8280, Delete__7fBase_cFv ..; fields + 3052, + 3530, + 3583 */
static void ei_28330(GM_CTX) {
    I2_FN(0x80A28330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3052);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_4 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 3583);
        R(3) = (int8_t)R(0);
        if (CMPS(R(3), -1) != 0) skip_4 = 1;
    }
    if (!skip_4) {
        R(3) = 0;
        return;
    }
    BL(0x80A28378u, hle_getPlayer__9daPyMng_cFi);
    NV_R(30, R(3));
    NV_R(29, 0);
    BL(0x80A28384u, hle_fn_8004DD00);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, 1);
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = 0;
        R(0) = -1;
        gm_set_u32(R(31) + 3052, R(3));
        R(3) = 0;
        gm_set_u8(R(31) + 3583, (uint8_t)R(0));
        return;
    }
    R(0) = ld16(base, (R(31) + 3530));
    if (CMPU(R(0), 0x6u) == 0) {
        R(3) = R(31);
        BL(0x80A283C4u, hle_fn_3_862E0);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1048);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A283D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = gm_u8(R(31) + 3583);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24496);
        R(4) = 8;
        R(5) = (int8_t)R(5);
        R(6) = 1;
        BL(0x80A283F4u, fn_800e25a0__11dScoreMng_cFUlii_800E24B0);
        R(3) = R(31);
        BL(0x80A283FCu, hle_fn_3_854B0);
        R(3) = R(31);
        BL(0x80A28404u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A28420u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        R(0) = -1;
        gm_set_u32(R(31) + 3052, R(3));
        R(3) = 0;
        gm_set_u8(R(31) + 3583, (uint8_t)R(0));
        return;
    }
    R(3) = ld16(base, (R(31) + 3530));
    if (CMPU(R(3), 0x2u) == 0) {
        R(3) = R(31);
        BL(0x80A28454u, hle_fn_3_862E0);
        R(3) = gm_u8(R(31) + 3583);
        R(3) = (int8_t)R(3);
        BL(0x80A28460u, hle_getCtrlPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 96);
            R(4) = 0;
            R(5) = 660;
            R(12) = gm_u32(R(12) + 984);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A28480u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(5) = gm_u8(R(31) + 3583);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24496);
        R(4) = 4;
        R(5) = (int8_t)R(5);
        R(6) = 1;
        BL(0x80A2849Cu, fn_800e25a0__11dScoreMng_cFUlii_800E24B0);
        R(4) = gm_u8(R(31) + 3583);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24816);
        R(4) = (int8_t)R(4);
        BL(0x80A284B0u, fn_800A7860);
        R(3) = R(31);
        BL(0x80A284B8u, hle_fn_3_854B0);
        R(3) = R(31);
        BL(0x80A284C0u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(30) + 5344);
    cr_cmp_u(ctx, 0, R(3), 0xBu);
    NV_R(29, 0);
    NV_R(28, 6);
    R(4) = (int8_t)R(0);
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_6 = 1;
    }
    int skip_11 = 0;
    if (!skip_6) {
        if (CMPS(R(4), 4) == 0) {
            NV_R(28, 2);
            NV_R(29, 2);
            skip_11 = 1;
        }
        if (!skip_11) {
            R(3) = R(30);
            R(4) = 4;
            BL(0x80A28500u, hle_dAcPy_c__ChangePowerupWithAnimation);
            if (CMPS(R(3), 0) == 0) {
                skip_11 = 1;
            }
            if (!skip_11) {
                NV_R(29, 1);
                skip_11 = 1;
            }
        }
    }
    if (!skip_11) {
        if (CMPU(R(3), 0xEu) == 0) {
            if (CMPS(R(4), 5) == 0) {
                NV_R(28, 3);
                NV_R(29, 2);
                skip_11 = 1;
            }
            if (!skip_11) {
                R(3) = R(30);
                R(4) = 5;
                BL(0x80A28538u, hle_dAcPy_c__ChangePowerupWithAnimation);
                if (CMPS(R(3), 0) == 0) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    NV_R(29, 1);
                    skip_11 = 1;
                }
            }
        }
        if (!skip_11) {
            if (CMPU(R(3), 0x1u) == 0) {
                if (CMPS(R(4), 2) == 0) {
                    NV_R(28, 1);
                    NV_R(29, 2);
                    skip_11 = 1;
                }
                if (!skip_11) {
                    R(3) = R(30);
                    R(4) = 2;
                    BL(0x80A28570u, hle_dAcPy_c__ChangePowerupWithAnimation);
                    if (CMPS(R(3), 0) == 0) {
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        NV_R(29, 1);
                        skip_11 = 1;
                    }
                }
            }
            if (!skip_11) {
                if (CMPU(R(3), 0x4u) == 0) {
                    if (CMPS(R(4), 6) == 0) {
                        NV_R(28, 5);
                        NV_R(29, 2);
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        R(3) = R(30);
                        R(4) = 6;
                        BL(0x80A285A8u, hle_dAcPy_c__ChangePowerupWithAnimation);
                        if (CMPS(R(3), 0) == 0) {
                            skip_11 = 1;
                        }
                        if (!skip_11) {
                            NV_R(29, 1);
                            skip_11 = 1;
                        }
                    }
                }
                if (!skip_11) {
                    if (CMPS(R(3), 0) == 0) {
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                        int skip_5 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            if (CMPS(R(4), 1) != 0) {
                                R(0) = R(4) - 4;
                                R(0) = R(0) & 0xFFu;
                                if (CMPU(R(0), 0x2u) > 0) skip_5 = 1;
                            }
                        }
                        if (!skip_5) {
                            NV_R(28, 0);
                            NV_R(29, 2);
                            skip_11 = 1;
                        }
                        if (!skip_11) {
                            R(3) = R(30);
                            R(4) = 1;
                            BL(0x80A285F8u, hle_dAcPy_c__ChangePowerupWithAnimation);
                            if (CMPS(R(3), 0) == 0) {
                                skip_11 = 1;
                            }
                            if (!skip_11) {
                                NV_R(29, 1);
                                skip_11 = 1;
                            }
                        }
                    }
                    if (!skip_11) {
                        if (CMPU(R(3), 0xDu) == 0) {
                            if (CMPS(R(4), 3) == 0) {
                                NV_R(28, 4);
                                NV_R(29, 2);
                            } else {
                                R(3) = R(30);
                                R(4) = 3;
                                BL(0x80A28630u, hle_dAcPy_c__ChangePowerupWithAnimation);
                                if (CMPS(R(3), 0) != 0) {
                                    NV_R(29, 1);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        if (CMPU(R(29), 0x2u) == 0) {
            if (CMPS(R(28), 6) != 0) {
                R(3) = R(31);
                BL(0x80A2865Cu, hle_fn_3_862E0);
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(31) + AC_POS_X;
                BL(0x80A28670u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(4) = 278;
                R(6) = 0;
                BL(0x80A28684u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
        if (CMPU(R(29), 0x1u) == 0) {
            R(3) = R(31);
            BL(0x80A28694u, hle_fn_3_86310);
            R(4) = gm_u8(R(31) + 3583);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24816);
            R(4) = (int8_t)R(4);
            BL(0x80A286A8u, fn_800A7860);
        }
        R(5) = gm_u8(R(31) + 3583);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24496);
        R(4) = 4;
        R(5) = (int8_t)R(5);
        R(6) = 1;
        BL(0x80A286C4u, fn_800e25a0__11dScoreMng_cFUlii_800E24B0);
        R(3) = R(31);
        BL(0x80A286CCu, hle_fn_3_854B0);
        R(3) = R(31);
        BL(0x80A286D4u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A28700: probably a sound at a position (startSound / holdSound); calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, Delete__7fBase_cFv; fields + 172, + 176 (by use) */
static void ei_playSound_8700(GM_CTX) {
    I2_FN(0x80A28700u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AF0000u;
    LFS(0, F_8);
    R(6) = 0;
    R(7) = 0;
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = R(4) + 4248;
    FS(1, F(1) + F(0));
    LFS(0, F_5500);
    STFS(sp + 16, 2);
    R(5) = sp + 16;
    R(4) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A2875Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x80A28770u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 601;
    R(6) = 0;
    BL(0x80A28784u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    BL(0x80A2878Cu, hle_Delete__7fBase_cFv);
}

/* 0x80A287B0: probably an effect created; calls fn_80070B10, removeFromList__13ActivePhysicsFv, getPlayer__9daPyMng_cFi, search__7fBase_cFUi, fn_8012E510, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c ..; fields + 172, + 176, + 180, + 208, + 212, + 216, + 911 (by use) */
static void ei_effect_87b0(GM_CTX) {
    I2_FN(0x80A287B0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + 212);
    LFS(1, R(3) + AC_POS_X);
    FS(2, F(2) + F(0));
    LFS(0, R(3) + 208);
    LFS(3, R(3) + AC_POS_Z);
    FS(1, F(1) + F(0));
    LFS(0, R(3) + 216);
    STFS(sp + 32, 2);
    FS(0, F(3) + F(0));
    R(3) = gm_u8(R(3) + 911);
    STFS(sp + 28, 1);
    STFS(sp + 36, 0);
    BL(0x80A28804u, fn_80070B10);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29) + 328;
        BL(0x80A28814u, hle_removeFromList__13ActivePhysicsFv);
        R(0) = 1;
        gm_set_u8(R(29) + 912, (uint8_t)R(0));
        NV_R(31, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x80A28828u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 10872);
                BL(0x80A2883Cu, hle_search__7fBase_cFUi);
                if (CMPU(R(3), R(29)) == 0) {
                    R(3) = R(30);
                    R(4) = R(29);
                    BL(0x80A28850u, hle_fn_8012E510);
                }
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
        LFS(1, R(29) + AC_POS_Z);
        LFS(2, R(29) + AC_POS_Y);
        R(3) = EI_DATA_1098;
        LFS(3, R(29) + AC_POS_X);
        R(5) = sp + 16;
        STFS(sp + 16, 3);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        LFS(0, R(29) + 208);
        FS(0, F(3) + F(0));
        STFS(sp + 16, 0);
        LFS(0, R(29) + 212);
        FS(0, F(2) + F(0));
        STFS(sp + 20, 0);
        LFS(0, R(29) + 216);
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
        BL(0x80A288B4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(29) + AC_POS_X;
        BL(0x80A288C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 601;
        R(6) = 0;
        BL(0x80A288DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(29);
        R(4) = 1;
        BL(0x80A288E8u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A28910: not read further (by use): no calls; fields + 3540, + 3542 */
static void ei_28910(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3542));
    if (CMPS(R(0), 0) == 0) return;
    R(4) = ld16(base, (R(3) + 3540));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 3540), R(0));
    }
    R(0) = ld16(base, (R(3) + 3540));
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 0;
    st16(base, (R(3) + 3542), R(0));
}

/* 0x80A28950: not read further (by use): calls search__7fBase_cFUi; fields + 176, + 3024, + 3408 */
static void ei_28950(GM_CTX) {
    I2_FN(0x80A28950u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 3024);
    BL(0x80A2896Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(3) + 2108);
        LFS(1, R(31) + AC_POS_Y);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 3408);
        FS(1, F(1) + F(2));
        FS(0, F(0) + F(2));
        STFS(R(31) + AC_POS_Y, 1);
        STFS(R(31) + 3408, 0);
    }
}

/* 0x80A289B0: not read further (by use): calls search__7fBase_cFUi; fields + 172, + 3024 */
static void ei_289b0(GM_CTX) {
    I2_FN(0x80A289B0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 3024);
    BL(0x80A289CCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 2104);
        LFS(0, R(31) + AC_POS_X);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_X, 0);
    }
}

/* 0x80A28A00: not read further (by use): no calls; fields + 911, + 3530 */
static void ei_28a00(GM_CTX) {
    R(0) = gm_u8(R(3) + 911);
    R(4) = EI_RO_1100;
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(4) + 352);
        return;
    }
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        LFS(1, R(4) + 424);
        return;
    }
    LFS(1, R(4) + 408);
}

/* 0x80A28A40: not read further (by use): calls ei_2c110; fields + 96, + 3530 */
static void ei_28a40(GM_CTX) {
    I2_FN(0x80A28A40u);
    R(4) = 0x80AD0000u;
    LFS(0, F_M0_1875);
    NV_R(31, EI_BSS_6608);
    NV_R(30, R(3));
    STFS(R(3) + AC_ACCEL_Y, 0);
    BL(0x80A28A70u, hle_fn_3_89340);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A28A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(30) + 3530));
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A28AB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31) + 208;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A28AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A28AF0: not read further (by use): calls ei_28a00, ei_2c110; fields + 96, + 3530 */
static void ei_28af0(GM_CTX) {
    I2_FN(0x80A28AF0u);
    R(4) = EI_RO_1100;
    LFS(1, R(4) + 148);
    LFS(3, R(4) + 368);
    NV_R(31, EI_BSS_6608);
    NV_R(30, R(3));
    LFS(2, R(4) + 400);
    LFS(0, R(4) + 404);
    STFS(R(3) + AC_SPEED_MAX_X, 3);
    STFS(R(3) + AC_SPEED_MAX_Y, 2);
    STFS(R(3) + 252, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    BL(0x80A28B40u, hle_fn_3_85C30);
    STFS(R(30) + AC_POS_Z, 1);
    R(3) = R(30);
    BL(0x80A28B4Cu, hle_fn_3_89340);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A28B6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = ld16(base, (R(30) + 3530));
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A28B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31) + 208;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A28BB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A28BD0: not read further (by use): calls ActivePhysics_AddToList; fields + 380 */
static void ei_28bd0(GM_CTX) {
    R(0) = gm_u32(R(3) + 380);
    R(0) = R(0) | 0x8000u;
    gm_set_u32(R(3) + 380, R(0));
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x80A28BF0: not read further (by use): no calls; fields + 172, + 176, + 180, + 2748, + 3448, + 3530, + 3586 */
static void ei_28bf0(GM_CTX) {
    I2_FN(0x80A28BF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3448);
    if (CMPS(R(0), 2) == 0) {
        return;
    }
    R(4) = gm_u8(R(3) + 3586);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 3586, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 3586);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xDu) == 0) {
        R(4) = 0x80AD0000u;
        LFS(0, F_4);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    } else {
        R(4) = 0x80AD0000u;
        LFS(0, F_8);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    R(0) = gm_u32(R(3) + 3448);
    if (CMPS(R(0), 0) == 0) {
        R(0) = ld16(base, (R(3) + 3530));
        R(4) = 1;
        gm_set_u32(R(3) + 3448, R(4));
        if (CMPU(R(0), 0xDu) == 0) {
            R(12) = gm_u32(R(3) + 2748);
            R(4) = EI_DATA_10A8;
            R(6) = sp + 8;
            R(12) = gm_u32(R(12) + 160);
            R(8) = R(3) + 220;
            R(5) = 0;
            R(7) = 0;
            ctx->ctr = R(12);
            R(3) = R(3) + 2748;
            { ctx->lr = 0x80A28CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(3) + 2748);
        R(4) = EI_DATA_10BC;
        R(6) = sp + 8;
        R(12) = gm_u32(R(12) + 160);
        R(8) = R(3) + 220;
        R(5) = 0;
        R(7) = 0;
        ctx->ctr = R(12);
        R(3) = R(3) + 2748;
        { ctx->lr = 0x80A28CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(3) + 2748);
        R(4) = sp + 8;
        R(6) = R(3) + 220;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 176);
        ctx->ctr = R(12);
        R(3) = R(3) + 2748;
        { ctx->lr = 0x80A28D20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(0) = 2;
            gm_set_u32(R(31) + 3448, R(0));
        }
    }
}

/* 0x80A28D50: probably an effect created; calls getFootAttr__5dBc_cFv, checkWater__5dBc_cFffUcPf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180, + 208, + 212, + 216, + 911 (by use) */
static void ei_effect_8d50(GM_CTX) {
    I2_FN(0x80A28D50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_80);
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 20, 3);
    R(3) = R(3) + 492;
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    BL(0x80A28D98u, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    int skip_12 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0xCu) != 0) {
            if (CMPU(R(0), 0xFu) != 0) skip_12 = 1;
        }
    }
    if (!skip_12) {
        NV_R(31, 1);
    }
    LFS(2, R(30) + AC_POS_Y);
    R(4) = 0;
    LFS(0, R(30) + 212);
    LFS(1, R(30) + AC_POS_X);
    FS(2, F(2) + F(0));
    LFS(0, R(30) + 208);
    LFS(3, R(30) + AC_POS_Z);
    FS(1, F(1) + F(0));
    LFS(0, R(30) + 216);
    STFS(sp + 12, 2);
    FS(0, F(3) + F(0));
    R(3) = gm_u8(R(30) + 911);
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    BL(0x80A28DF4u, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 2);
    }
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = EI_DATA_1114;
    R(5) = sp + 20;
    R(3) = gm_u32(R(3) + R(0));
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A28E24u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A28E40: not read further (by use): calls Actor_GetVec3WithValuesAdded, getUnitType__5dBc_cFffUc, getUnitKind__5dBc_cFffUc, fn_800943F0; fields + 911 */
static void ei_28e40(GM_CTX) {
    I2_FN(0x80A28E40u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(4) = R(30);
    BL(0x80A28E64u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x80A28E74u, hle_getUnitType__5dBc_cFffUc);
    NV_R(31, R(3));
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(30) + 911);
    BL(0x80A28E88u, hle_getUnitKind__5dBc_cFffUc);
    R(0) = rotl32(R(3), 16) & 0xFFu;
    if (CMPU(R(0), 0x3u) == 0) {
        R(0) = R(31) & 0x8000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = sp + 8;
            BL(0x80A28EA4u, fn_800943F0);
        }
    }
}

/* 0x80A28EC0: not read further (by use): no calls; fields + 0, + 2156, + 3530 */
static void ei_28ec0(GM_CTX) {
    I2_FN(0x80A28EC0u);
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0x2u) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A28EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A28F08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 2156);
            R(3) = R(31) + 2156;
            R(6) = R(31) + 3084;
            R(12) = gm_u32(R(12) + 160);
            R(4) = EI_DATA_1120;
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A28F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A28F60: not read further (by use): no calls; fields + 0, + 2156, + 3530, + 3584 */
static void ei_28f60(GM_CTX) {
    I2_FN(0x80A28F60u);
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        R(0) = gm_u8(R(3) + 3584);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A28F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_803580C4;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A28FB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 2156);
                R(3) = R(31) + 2156;
                R(6) = R(31) + 3096;
                R(12) = gm_u32(R(12) + 160);
                R(4) = EI_DATA_1130;
                R(5) = 0;
                R(7) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A28FF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A29010: not read further (by use): no calls; fields + 172, + 176, + 180, + 3504 */
static void ei_29010(GM_CTX) {
    I2_FN(0x80A29010u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_8);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 3);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    R(0) = gm_u32(R(3) + 3504);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 2452; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = EI_DATA_1144;
        R(6) = sp + 8;
        R(12) = gm_u32(R(12) + 160);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A29074u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        { uint32_t ea_ = R(3) + 2452; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = EI_DATA_115C;
        R(6) = sp + 8;
        R(12) = gm_u32(R(12) + 160);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A290A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A290B0: not read further (by use): calls fn_800D8B00; fields + 3583 */
static void ei_290b0(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 3583);
    R(3) = gm_u32(QUAKE_P);
    R(5) = 7;
    R(6) = 2;
    R(4) = (int8_t)R(0);
    R(7) = 0;
    R(8) = 0;
    hle_fn_800D8B00(ctx, base); return;
}

/* 0x80A290E0: not read further (by use): calls fn_800D8D30; fields + 3583 */
static void ei_290e0(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 3583);
    R(3) = gm_u32(QUAKE_P);
    R(5) = 0;
    R(6) = 0;
    R(4) = (int8_t)R(0);
    R(7) = 0;
    hle_fn_800D8D30(ctx, base); return;
}

/* 0x80A29100: not read further (by use): calls fn_80097700 */
static void ei_29100(GM_CTX) {
    I2_FN(0x80A29100u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x80A2911Cu, hle_fn_80097700);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 1117, (uint8_t)R(0));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A29150: not read further (by use): calls DoStuffAndMarkDead; fields + 248, + 1117 */
static void ei_29150(GM_CTX) {
    I2_FN(0x80A29150u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, EI_RO_1100);
    LFS(1, R(31) + 368);
    NV_R(29, R(3));
    NV_R(30, gm_u8(R(3) + 1117));
    BL(0x80A29184u, hle_DoStuffAndMarkDead);
    R(0) = gm_u8(R(29) + 1117);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(30), 0) != 0) {
            return;
        }
        R(3) = 0x80430000u;
        LFS(1, R(29) + AC_SPEED_MAX_Y);
        LFS(2, R(31) + 380);
        LFS(0, F_M0_0625);
        FS(1, F(1) * F(2));
        FS(0, F(2) * F(0));
        STFS(R(29) + AC_SPEED_MAX_Y, 1);
        STFS(R(29) + AC_ACCEL_Y, 0);
        return;
    }
    LFS(1, R(31) + 400);
    LFS(0, R(31) + 404);
    STFS(R(29) + AC_SPEED_MAX_Y, 1);
    STFS(R(29) + AC_ACCEL_Y, 0);
}

/* 0x80A291F0: not read further (by use): calls getNumInGame__9daPyMng_cFv */
static void ei_291f0(GM_CTX) {
    I2_FN(0x80A291F0u);
    BL(0x80A29200u, hle_getNumInGame__9daPyMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
    }
    R(3) = R(3) - 1;
}

/* 0x80A29220: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ei_setAnim_9220(GM_CTX) {
    I2_FN(0x80A29220u);
    gptr sp = gm_frame_sp;
    R(5) = EI_DATA_1190;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x80A29258u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(4) = EI_RO_130C;
    R(3) = R(29) + 2052;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    BL(0x80A29278u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1348;
    LFS(1, F_1);
    R(4) = R(29) + 2052;
    BL(0x80A2928Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 4720);
    R(3) = R(29) + 2052;
    BL(0x80A29298u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 3464, R(30));
}

/* 0x80A292C0: not read further (by use): calls ei_setAnim_9220; fields + 3464 */
static void ei_292c0(GM_CTX) {
    R(0) = gm_u32(R(3) + 3464);
    if (CMPS(R(0), 3) == 0) return;
    R(4) = 3;
    hle_fn_3_86450(ctx, base); return;
}

/* 0x80A292D4: (empty; no StateID or vtable here refers to it) (by use) */
static void ei_noop_292d4(GM_CTX) {
    return;
}

/* 0x80A292E0: not read further (by use): calls ei_setAnim_9220 */
static void ei_292e0(GM_CTX) {
    R(4) = 1;
    hle_fn_3_86450(ctx, base); return;
}

/* 0x80A292F0: not read further (by use): no calls; fields + 236, + 248, + 276 */
static void ei_292f0(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_Y);
    R(0) = 0;
    LFS(1, R(3) + AC_SPEED_MAX_Y);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 276);
        FS(2, F(2) + F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        if (!CR_BIT(ctx, 1)) {
            STFS(R(3) + 236, 2);
            R(3) = R(0);
            return;
        }
        FU(2) = FU(1);
        R(0) = 1;
        STFS(R(3) + 236, 2);
        R(3) = R(0);
        return;
    }
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(3) + 276);
        FS(2, F(2) - F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        if (!CR_BIT(ctx, 0)) {
            STFS(R(3) + 236, 2);
            R(3) = R(0);
            return;
        }
        FU(2) = FU(1);
        R(0) = 1;
        STFS(R(3) + 236, 2);
        R(3) = R(0);
        return;
    }
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
    }
    STFS(R(3) + 236, 2);
    R(3) = R(0);
}

/* 0x80A29360: not read further (by use): calls ei_291f0; fields + 3528, + 3570 */
static void ei_29360(GM_CTX) {
    I2_FN(0x80A29360u);
    R(7) = 5;
    R(6) = 1;
    R(0) = 0;
    NV_R(31, EI_RO_1100);
    R(5) = R(31) + 544;
    LFS(3, R(31) + 148);
    R(4) = R(31) + 568;
    LFS(2, R(5) + 0);
    NV_R(30, R(3));
    LFS(1, R(4) + 0);
    LFS(0, R(31) + 472);
    st16(base, (R(3) + 3528), R(7));
    gm_set_u32(R(3) + 3516, R(6));
    gm_set_u32(R(3) + 3456, R(0));
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_MAX_Y, 2);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_ACCEL_F, 0);
    BL(0x80A293C8u, hle_fn_3_86420);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 3570);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(31) + 592);
            STFS(R(30) + AC_SPEED_MAX_X, 0);
            return;
        }
        LFS(0, R(31) + 380);
        STFS(R(30) + AC_SPEED_MAX_X, 0);
        return;
    }
    R(0) = gm_u8(R(30) + 3570);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 596);
        STFS(R(30) + AC_SPEED_MAX_X, 0);
        return;
    }
    LFS(0, R(31) + 600);
    STFS(R(30) + AC_SPEED_MAX_X, 0);
}

/* 0x80A29430: not read further (by use): calls ei_28a00, HandleXSpeed, HandleYSpeed, doSpriteMovement, ei_29360, ei_292f0 ..; fields + 0, + 232, + 236, + 1348, + 3452, + 3456, + 3500, + 3528 */
static void ei_29430(GM_CTX) {
    I2_FN(0x80A29430u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 3528));
    if (CMPS(R(0), 0) == 0) {
        BL(0x80A29464u, hle_fn_3_85C30);
        R(0) = gm_u32(R(30) + 3500);
        R(3) = 32;
        STFS(R(30) + AC_POS_Z, 1);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        gm_set_u32(R(30) + 3452, R(3));
        if (CR_BIT(ctx, 2)) {
            LFS(2, R(31) + 148);
            R(3) = 1;
            LFS(4, R(31) + 604);
            R(0) = 2;
            LFS(3, R(31) + 452);
            LFS(1, R(31) + 608);
            LFS(0, R(31) + 612);
            STFS(R(30) + AC_ACCEL_Y, 4);
            STFS(R(30) + AC_SPEED_X, 3);
            STFS(R(30) + AC_SPEED_Y, 2);
            STFS(R(30) + AC_SPEED_Z, 2);
            STFS(R(30) + AC_SPEED_MAX_X, 2);
            STFS(R(30) + AC_SPEED_MAX_Y, 1);
            STFS(R(30) + 252, 2);
            STFS(R(30) + AC_ACCEL_F, 0);
            gm_set_u32(R(30) + 3516, R(3));
            st16(base, (R(30) + 3528), R(0));
        } else {
            LFS(3, R(31) + 148);
            R(3) = 0;
            LFS(4, R(31) + 616);
            R(0) = 1;
            LFS(2, R(31) + 420);
            LFS(1, R(31) + 368);
            LFS(0, R(31) + 592);
            STFS(R(30) + AC_ACCEL_Y, 4);
            STFS(R(30) + AC_SPEED_X, 3);
            STFS(R(30) + AC_SPEED_Y, 2);
            STFS(R(30) + AC_SPEED_Z, 3);
            STFS(R(30) + AC_SPEED_MAX_X, 1);
            STFS(R(30) + AC_SPEED_MAX_Y, 0);
            STFS(R(30) + 252, 3);
            gm_set_u32(R(30) + 3516, R(3));
            st16(base, (R(30) + 3528), R(0));
        }
    }
    R(0) = ld16(base, (R(30) + 3528));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A29518u, hle_HandleXSpeed);
        R(3) = R(30);
        BL(0x80A29520u, hle_HandleYSpeed);
        R(3) = R(30);
        BL(0x80A29528u, hle_doSpriteMovement);
        LFS(1, R(30) + AC_SPEED_X);
        LFS(0, R(31) + 148);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            skip_13 = 1;
        }
        if (!skip_13) {
            R(0) = 3;
            st16(base, (R(30) + 3528), R(0));
            STFS(R(30) + AC_SPEED_X, 0);
            STFS(R(30) + AC_SPEED_Y, 0);
            skip_13 = 1;
        }
    }
    if (!skip_13) {
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(0, R(30) + AC_SPEED_Y);
            LFS(1, R(31) + 148);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 0)) {
                skip_13 = 1;
            }
            if (!skip_13) {
                LFS(0, R(30) + AC_SPEED_X);
                R(0) = 0;
                gm_set_u8(R(30) + 3570, (uint8_t)R(0));
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 1;
                    gm_set_u8(R(30) + 3570, (uint8_t)R(0));
                }
                LFS(0, R(31) + 148);
                R(3) = 1;
                R(0) = 3;
                gm_set_u32(R(30) + 3516, R(3));
                STFS(R(30) + AC_SPEED_Y, 0);
                STFS(R(30) + AC_SPEED_X, 0);
                st16(base, (R(30) + 3528), R(0));
                skip_13 = 1;
            }
        }
        if (!skip_13) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = gm_u32(R(30) + 3452);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = R(3) - 1;
                    gm_set_u32(R(30) + 3452, R(0));
                }
                R(0) = gm_u32(R(30) + 3452);
                if (CMPS(R(0), 0) != 0) {
                    skip_13 = 1;
                }
                if (!skip_13) {
                    R(3) = R(30);
                    BL(0x80A295D0u, hle_fn_3_86590);
                    skip_13 = 1;
                }
            }
            if (!skip_13) {
                R(3) = R(30);
                BL(0x80A295DCu, hle_fn_3_86520);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(30) + 3456);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 3456, R(0));
                    if (CMPS(R(0), 6) < 0) {
                        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(4) = R(31) + 544;
                        R(3) = R(31) + 568;
                        LFS(1, R(4) + R(0));
                        LFS(0, R(3) + R(0));
                        STFS(R(30) + AC_SPEED_MAX_Y, 1);
                        STFS(R(30) + AC_ACCEL_Y, 0);
                    } else {
                        R(0) = 6;
                        gm_set_u32(R(30) + 3456, R(0));
                    }
                }
                R(0) = gm_u32(R(30) + 3456);
                if (CMPS(R(0), 5) == 0) {
                    LFS(1, R(30) + AC_SPEED_Y);
                    LFS(0, R(31) + 148);
                    if (wm_fge(GM_PASS, 1, 0)) {
                        LFS(0, R(31) + 620);
                        R(3) = R(30) + 2052;
                        STFS(R(30) + AC_ACCEL_Y, 0);
                        LFS(1, R(31) + 448);
                        BL(0x80A29654u, hle_setUpdateRate__Q23m3d6banm_cFf);
                    }
                }
                R(3) = R(30);
                BL(0x80A2965Cu, hle_HandleXSpeed);
                R(3) = R(30);
                BL(0x80A29664u, hle_doSpriteMovement);
                R(3) = 0x80430000u;
                NV_R(31, gm_u32(R(30) + 0));
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 8;
                R(4) = R(30) + AC_POS_X;
                BL(0x80A2967Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(5) = R(31);
                R(6) = sp + 8;
                R(4) = 603;
                R(7) = 0;
                BL(0x80A29694u, fn_80199390);
            }
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A296A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A296D0: daEnItem_c::initializeState_UpMove (its StateID's, sinit) */
static void ei_initializeState_UpMove(GM_CTX) {
    I2_FN(0x80A296D0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A296ECu, hle_fn_3_86450);
    LFS(0, R(31) + 3408);
    R(3) = 26;
    R(0) = 0;
    gm_set_u8(R(31) + 3586, (uint8_t)R(3));
    gm_set_u32(R(31) + 3448, R(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80A29720: daEnItem_c::finalizeState_UpMove (its StateID's, sinit) */
static void ei_finalizeState_UpMove(GM_CTX) {
    return;
}

/* 0x80A29730: daEnItem_c::executeState_UpMove (its StateID's, sinit) */
static void ei_executeState_UpMove(GM_CTX) {
    I2_FN(0x80A29730u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3492);
    if (CMPU(R(0), 0x1u) == 0) {
        BL(0x80A29754u, hle_fn_3_85B80);
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            BL(0x80A29764u, hle_fn_3_85BE0);
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A29778u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A29780u, hle_fn_3_85E20);
    R(3) = R(31) + 2052;
    BL(0x80A29788u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, F_26);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(3) = R(31);
        BL(0x80A297A4u, hle_fn_3_85E00);
        R(3) = R(31);
        BL(0x80A297ACu, hle_fn_3_85560);
    }
    R(3) = R(31) + 2052;
    BL(0x80A297B4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A297C4u, hle_fn_3_864F0);
        R(3) = R(31);
        BL(0x80A297CCu, hle_fn_3_85D20);
    }
}

/* 0x80A297E0: daEnItem_c::initializeState_DownMove (its StateID's, sinit) */
static void ei_initializeState_DownMove(GM_CTX) {
    I2_FN(0x80A297E0u);
    R(4) = 2;
    NV_R(31, R(3));
    BL(0x80A297FCu, hle_fn_3_86450);
    LFS(0, R(31) + 3408);
    R(3) = 26;
    R(0) = 0;
    gm_set_u8(R(31) + 3586, (uint8_t)R(3));
    gm_set_u32(R(31) + 3448, R(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80A29830: daEnItem_c::finalizeState_DownMove (its StateID's, sinit) */
static void ei_finalizeState_DownMove(GM_CTX) {
    return;
}

/* 0x80A29840: daEnItem_c::executeState_DownMove (its StateID's, sinit) */
static void ei_executeState_DownMove(GM_CTX) {
    I2_FN(0x80A29840u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3492);
    if (CMPU(R(0), 0x1u) == 0) {
        BL(0x80A29864u, hle_fn_3_85B80);
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            BL(0x80A29874u, hle_fn_3_85BE0);
        }
    }
    R(3) = R(31);
    BL(0x80A2987Cu, hle_fn_3_854A0);
    R(3) = R(31);
    BL(0x80A29884u, hle_fn_3_85E20);
    R(3) = R(31) + 2052;
    BL(0x80A2988Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A2989Cu, hle_fn_3_85D20);
        R(0) = gm_u32(R(31) + 3476);
        if (CMPU(R(0), 0x3u) != 0) {
            R(3) = R(31);
            BL(0x80A298B0u, hle_fn_3_85E00);
        }
    }
}

/* 0x80A298D0: daEnItem_c::initializeState_DropMove (its StateID's, sinit) */
static void ei_initializeState_DropMove(GM_CTX) {
    I2_FN(0x80A298D0u);
    NV_R(31, R(3));
    NV_R(30, EI_RO_1100);
    R(0) = ld16(base, (R(3) + 3530));
    LFS(2, R(30) + 148);
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 400);
        R(6) = 0;
        LFS(0, R(30) + 636);
        R(5) = 64;
        R(0) = 1;
        STFS(R(3) + 244, 2);
        R(4) = 1;
        STFS(R(3) + 248, 1);
        STFS(R(3) + 252, 2);
        STFS(R(3) + 276, 0);
        st16(base, (R(3) + 3528), R(6));
        st16(base, (R(3) + 3536), R(5));
        st16(base, (R(3) + 3538), R(6));
        gm_set_u8(R(3) + 3578, (uint8_t)R(0));
        gm_set_u8(R(3) + 3572, (uint8_t)R(6));
        BL(0x80A29A08u, hle_fn_3_85110);
        LFS(0, R(31) + AC_POS_X);
        R(3) = R(31);
        STFS(R(31) + 568, 0);
        BL(0x80A29A18u, hle_fn_3_86510);
        R(3) = R(31);
        BL(0x80A29A20u, hle_fn_3_86330);
        return;
    }
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(5) = gm_u32(R(5) - 25088);
    R(4) = R(4) + 0x90000u;
    R(0) = gm_u8(R(4) + 121);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_14 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) != 0) skip_14 = 1;
    }
    int skip_15 = 0;
    if (!skip_14) {
        LFS(1, R(5) + 64);
        LFS(0, R(30) + 380);
        LFS(2, R(5) + 56);
        FS(0, F(1) * F(0));
        LFS(1, R(3) + 172);
        FS(0, F(2) + F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 1;
            gm_set_u8(R(3) + 3570, (uint8_t)R(0));
            skip_15 = 1;
        }
        if (!skip_15) {
            R(0) = 0;
            gm_set_u8(R(3) + 3570, (uint8_t)R(0));
            skip_15 = 1;
        }
    }
    if (!skip_15) {
        R(0) = 0;
        gm_set_u8(R(3) + 3570, (uint8_t)R(0));
    }
    R(3) = R(31);
    BL(0x80A2997Cu, hle_fn_3_86590);
    R(0) = gm_u32(R(31) + 3504);
    LFS(0, R(30) + 424);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + AC_POS_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 628);
        STFS(R(31) + AC_SPEED_MAX_Y, 0);
    } else {
        LFS(0, R(30) + 632);
        STFS(R(31) + AC_SPEED_MAX_Y, 0);
    }
    LFS(0, R(30) + 472);
    R(4) = 2;
    R(0) = 0;
    STFS(R(31) + AC_ACCEL_Y, 0);
    R(3) = R(31);
    gm_set_u8(R(31) + 3586, (uint8_t)R(4));
    gm_set_u32(R(31) + 3448, R(0));
    BL(0x80A299C4u, hle_fn_3_85E00);
}

/* 0x80A29A40: daEnItem_c::finalizeState_DropMove (its StateID's, sinit) */
static void ei_finalizeState_DropMove(GM_CTX) {
    return;
}

/* 0x80A29A50: daEnItem_c::executeState_DropMove (its StateID's, sinit) */
static void ei_executeState_DropMove(GM_CTX) {
    I2_FN(0x80A29A50u);
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        BL(0x80A29A74u, hle_fn_3_85560);
        R(3) = R(31);
        BL(0x80A29A7Cu, hle_fn_3_86240);
        R(3) = R(31);
        BL(0x80A29A84u, hle_fn_3_86660);
        return;
    }
    BL(0x80A29A8Cu, hle_fn_3_86240);
    R(0) = ld16(base, (R(31) + 3528));
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80AD0000u;
        R(0) = 1;
        LFS(0, F_1);
        R(3) = R(31);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        st16(base, (R(31) + 3528), R(0));
        BL(0x80A29AB8u, hle_fn_3_85E00);
        R(0) = 0;
        gm_set_u8(R(31) + 3586, (uint8_t)R(0));
        gm_set_u32(R(31) + 3448, R(0));
        return;
    }
    R(3) = R(31);
    BL(0x80A29AD0u, hle_fn_3_85560);
    R(3) = R(31);
    BL(0x80A29AD8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A29AE0u, hle_doSpriteMovement);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80A29AECu, hle_fn_3_85170);
    R(3) = R(31);
    BL(0x80A29AF4u, hle_fn_3_85380);
    R(3) = R(31);
    BL(0x80A29AFCu, hle_fn_3_854A0);
    R(3) = R(31);
    BL(0x80A29B04u, hle_fn_3_86380);
}

/* 0x80A29B20: daEnItem_c::initializeState_RedCoinFlash (its StateID's, sinit) */
static void ei_initializeState_RedCoinFlash(GM_CTX) {
    I2_FN(0x80A29B20u);
    R(4) = 0x80AD0000u;
    LFS(0, F_0);
    R(4) = 4;
    NV_R(31, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    BL(0x80A29B50u, hle_fn_3_86450);
    R(0) = 14;
    gm_set_u32(R(31) + 3592, R(0));
    R(3) = gm_u32(R(31) + 3472);
    BL(0x80A29B60u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(3) + 172);
        R(3) = 0x80AD0000u;
        STFS(R(31) + AC_POS_X, 0);
        R(4) = 0x80430000u;
        LFS(0, F_48);
        R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        LFS(1, R(3) + 60);
        FS(0, F(1) - F(0));
        STFS(R(31) + AC_POS_Y, 0);
    }
}

/* 0x80A29BA0: daEnItem_c::finalizeState_RedCoinFlash (its StateID's, sinit) */
static void ei_finalizeState_RedCoinFlash(GM_CTX) {
    return;
}

/* 0x80A29BB0: daEnItem_c::executeState_RedCoinFlash (its StateID's, sinit) */
static void ei_executeState_RedCoinFlash(GM_CTX) {
    I2_FN(0x80A29BB0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 3472);
    BL(0x80A29BCCu, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(3) + 172);
        R(3) = 0x80AD0000u;
        STFS(R(31) + AC_POS_X, 0);
        R(4) = 0x80430000u;
        LFS(0, F_48);
        R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        LFS(1, R(3) + 60);
        FS(0, F(1) - F(0));
        STFS(R(31) + AC_POS_Y, 0);
    }
    R(3) = gm_u32(R(31) + 3592);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 3592, R(0));
    }
    R(0) = gm_u32(R(31) + 3592);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(31) + 3596);
        R(0) = 14;
        gm_set_u32(R(31) + 3592, R(0));
        R(0) = R(3) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
        gm_set_u32(R(31) + 3596, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0x80AD0000u;
            R(0) = 0;
            LFS(0, F_600);
            gm_set_u8(R(31) + 3584, (uint8_t)R(0));
            R(3) = R(31);
            R(4) = EI_SID_DROPMOVE;
            STFS(R(31) + AC_POS_Z, 0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A29C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 3584, (uint8_t)R(0));
            } else {
                R(0) = 0;
                gm_set_u8(R(31) + 3584, (uint8_t)R(0));
            }
        }
    }
    R(0) = ld16(base, (R(31) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A29CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31);
        BL(0x80A29CB0u, hle_fn_3_854A0);
    }
}

/* 0x80A29CD0: daEnItem_c::initializeState_Wait (its StateID's, sinit) */
static void ei_initializeState_Wait(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3530));
    R(5) = 0;
    R(4) = 1;
    st16(base, (R(3) + 3568), R(5));
    cr_cmp_u(ctx, 0, R(0), 0xEu);
    gm_set_u8(R(3) + 3571, (uint8_t)R(5));
    gm_set_u32(R(3) + 3588, R(4));
    gm_set_u8(R(3) + 3572, (uint8_t)R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = 60;
        gm_set_u32(R(3) + 3436, R(0));
    }
    hle_fn_3_86330(ctx, base); return;
}

/* 0x80A29D00: daEnItem_c::finalizeState_Wait (its StateID's, sinit) */
static void ei_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A29D10: daEnItem_c::executeState_Wait (its StateID's, sinit) */
static void ei_executeState_Wait(GM_CTX) {
    I2_FN(0x80A29D10u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_1100);
    NV_R(29, R(3));
    BL(0x80A29D44u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A29D4Cu, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80A29D54u, hle_fn_3_85B40);
    R(3) = R(29);
    BL(0x80A29D5Cu, hle_fn_3_85E20);
    R(0) = ld16(base, (R(29) + 3542));
    NV_R(30, 0);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(29) + 3488);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_17 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            LFS(1, R(31) + 364);
            R(3) = gm_u32(R(3) - 25136);
            LFS(0, R(29) + AC_POS_Y);
            R(3) = R(3) + 0x90000u;
            LFS(2, R(3) - 316);
            FS(2, F(2) - F(1));
            if (!wm_fge(GM_PASS, 2, 0)) {
                skip_17 = 1;
            }
            if (!skip_17) {
                LFS(1, R(31) + 148);
                R(3) = 0x80430000u;
                STFS(R(29) + AC_SPEED_Y, 1);
                R(4) = sp + 8;
                LFS(0, R(31) + 416);
                STFS(R(29) + AC_SPEED_X, 1);
                LFS(1, R(29) + AC_POS_X);
                FS(31, F(2) - F(0));
                R(3) = gm_u32(R(3) - 24320);
                R(0) = (int16_t)ld16(base, (R(29) + 3568));
                LFS(0, R(3) + 2240);
                FS(0, F(1) + F(0));
                STFS(R(29) + AC_POS_X, 0);
                st16(base, sp + 8, R(0));
                { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, R(31) + 644);
                FS(1, F(0) * F(1));
                BL(0x80A29DE8u, hle_SinFIdx__Q24nw4r4mathFf);
                LFS(0, R(31) + 416);
                R(3) = (int16_t)ld16(base, (R(29) + 3568));
                FS(0, F(0) * F(1));
                R(0) = R(3) + 1024;
                st16(base, (R(29) + 3568), R(0));
                FS(0, F(31) + F(0));
                STFS(R(29) + AC_POS_Y, 0);
                skip_17 = 1;
            }
        }
        if (!skip_17) {
            R(3) = R(29);
            BL(0x80A29E10u, hle_SomeStrangeModification);
            NV_R(28, R(3));
            R(3) = R(29);
            BL(0x80A29E1Cu, hle_fn_3_86070);
            R(0) = R(28) & 0x1u;
            CR0(ctx, R(0));
            int skip_16 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 3588);
                R(3) = 1;
                LFS(0, R(31) + 148);
                NV_R(30, 1);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u8(R(29) + 3571, (uint8_t)R(3));
                STFS(R(29) + AC_SPEED_Y, 0);
                STFS(R(29) + AC_SPEED_X, 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(29) + 3572);
                    if (CMPS(R(0), 0) != 0) {
                        skip_16 = 1;
                    }
                }
                if (!skip_16) {
                    R(3) = R(29);
                    BL(0x80A29E5Cu, hle_fn_3_85F80);
                    R(3) = R(29);
                    BL(0x80A29E64u, hle_fn_3_864F0);
                }
            }
            R(0) = R(28) & 0x2u;
            CR0(ctx, R(0));
            R(0) = 0;
            gm_set_u32(R(29) + 3588, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(31) + 456);
                STFS(R(29) + AC_SPEED_Y, 0);
            }
            R(0) = ld16(base, (R(29) + 3530));
            if (CMPU(R(0), 0xEu) == 0) {
                if (CMPU(R(30), 0x1u) == 0) {
                    R(3) = gm_u32(R(29) + 3436);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(29) + 3436, R(0));
                    }
                    R(0) = gm_u32(R(29) + 3436);
                    if (CMPS(R(0), 0) == 0) {
                        R(12) = gm_u32(R(29) + FB_VTABLE);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = EI_SID_KINOKOMOVE;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A29ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
            R(3) = R(29);
            BL(0x80A29ED4u, hle_fn_3_86380);
            R(0) = gm_u8(R(29) + 3571);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(29) + 3492);
                if (CMPU(R(0), 0x2u) == 0) {
                    R(3) = R(29);
                    BL(0x80A29EF4u, hle_fn_3_85BE0);
                }
            }
        }
        R(3) = R(29);
        BL(0x80A29EFCu, hle_fn_80065110);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(29);
            BL(0x80A29F0Cu, hle_fn_3_85930);
            return;
        }
    }
    R(0) = gm_u32(R(29) + 3488);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x80A29F24u, hle_fn_3_85C30);
        STFS(R(29) + AC_POS_Z, 1);
    }
    R(0) = gm_u32(R(29) + 3476);
    if (CMPU(R(0), 0x3u) == 0) {
        R(0) = gm_u32(R(29) + 3484);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(29) + AC_SPEED_Y);
            LFS(0, R(31) + 148);
            if (wm_fle(GM_PASS, 1, 0)) {
                R(3) = R(29);
                BL(0x80A29F5Cu, hle_fn_3_85E00);
                R(0) = 1;
                gm_set_u32(R(29) + 3476, R(0));
            }
        } else {
            R(3) = ld16(base, (R(29) + 3532));
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                st16(base, (R(29) + 3532), R(0));
            }
            R(0) = ld16(base, (R(29) + 3532));
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = R(29);
                BL(0x80A29F90u, hle_fn_3_85E00);
                R(0) = 1;
                gm_set_u32(R(29) + 3476, R(0));
            }
        }
    }
    R(3) = R(29);
    BL(0x80A29FA0u, hle_fn_3_854A0);
    R(3) = R(29);
    BL(0x80A29FA8u, hle_fn_3_85430);
    R(3) = R(29);
    BL(0x80A29FB0u, hle_fn_3_85560);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        BL(0x80A29FC0u, hle_fn_3_859E0);
    }
    gm_set_u8(R(29) + 3572, (uint8_t)R(30));
}

/* 0x80A29FF0: daEnItem_c::initializeState_KinokoMove (its StateID's, sinit) */
static void ei_initializeState_KinokoMove(GM_CTX) {
    I2_FN(0x80A29FF0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3579);
    if (CMPS(R(0), 0) == 0) {
        BL(0x80A2A014u, hle_fn_3_84DE0);
        STFS(R(31) + AC_SPEED_X, 1);
    } else {
        R(4) = 0x80AD0000u;
        LFS(0, F_0);
        STFS(R(3) + 232, 0);
    }
    R(0) = 1;
    gm_set_u8(R(31) + 3572, (uint8_t)R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 3588, R(0));
    BL(0x80A2A03Cu, hle_fn_3_86330);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80AD0000u;
        R(3) = 0x80430000u;
        LFS(1, R(31) + AC_SPEED_MAX_Y);
        LFS(2, F_0_5);
        LFS(0, F_M0_0625);
        FS(1, F(1) * F(2));
        FS(0, F(2) * F(0));
        STFS(R(31) + AC_SPEED_MAX_Y, 1);
        STFS(R(31) + AC_ACCEL_Y, 0);
    }
    R(0) = 1;
    gm_set_u8(R(31) + 3600, (uint8_t)R(0));
}

/* 0x80A2A090: daEnItem_c::finalizeState_KinokoMove (its StateID's, sinit) */
static void ei_finalizeState_KinokoMove(GM_CTX) {
    return;
}

/* 0x80A2A0A0: daEnItem_c::executeState_KinokoMove (its StateID's, sinit) */
static void ei_executeState_KinokoMove(GM_CTX) {
    I2_FN(0x80A2A0A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80A2A0C0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A2A0C8u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A2A0D0u, hle_fn_3_85B40);
    R(3) = R(30);
    BL(0x80A2A0D8u, hle_fn_3_85E20);
    R(0) = ld16(base, (R(30) + 3542));
    NV_R(31, 0);
    LFS(0, R(30) + AC_POS_Z);
    LFS(1, R(30) + AC_POS_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(30) + AC_POS_X);
    STFS(sp + 32, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A2A108u, hle_SomeStrangeModification);
        NV_R(29, R(3));
        R(3) = R(30);
        BL(0x80A2A114u, hle_fn_3_86070);
        R(0) = R(29) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 3476);
            NV_R(31, 1);
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            int skip_18 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(0), 0x7u) != 0) skip_18 = 1;
            }
            if (!skip_18) {
                R(3) = R(30);
                BL(0x80A2A13Cu, hle_fn_3_84DE0);
                STFS(R(30) + AC_SPEED_X, 1);
            }
            R(0) = gm_u8(R(30) + 3579);
            if (CMPU(R(0), 0x1u) == 0) {
                R(3) = R(30);
                BL(0x80A2A154u, hle_fn_3_84DE0);
                R(0) = 2;
                STFS(R(30) + AC_SPEED_X, 1);
                gm_set_u8(R(30) + 3579, (uint8_t)R(0));
            }
            R(0) = gm_u32(R(30) + 3588);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_19 = 0;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 3572);
                if (CMPS(R(0), 0) != 0) skip_19 = 1;
            }
            if (!skip_19) {
                R(3) = R(30);
                BL(0x80A2A180u, hle_fn_3_85F80);
                R(3) = R(30);
                BL(0x80A2A188u, hle_fn_3_864F0);
            }
            R(0) = 1;
            gm_set_u8(R(30) + 3600, (uint8_t)R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(30) + 3600, (uint8_t)R(0));
        }
        R(0) = R(29) & 0x4u;
        CR0(ctx, R(0));
        R(0) = 0;
        gm_set_u32(R(30) + 3588, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(30) + AC_SPEED_X);
            R(0) = gm_u8(R(30) + 840);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
            STFS(R(30) + AC_SPEED_X, 0);
        }
        R(0) = R(29) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(0, F_M1);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
        R(3) = R(30);
        BL(0x80A2A1E0u, hle_fn_3_86380);
        R(3) = R(30);
        BL(0x80A2A1E8u, hle_fn_80065110);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x80A2A1F8u, hle_fn_3_85930);
            return;
        }
    }
    R(3) = R(30);
    BL(0x80A2A204u, hle_fn_3_85C30);
    R(0) = gm_u32(R(30) + 3476);
    STFS(R(30) + AC_POS_Z, 1);
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = 0x80AD0000u;
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, F_0);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(3) = R(30);
            BL(0x80A2A234u, hle_fn_3_85E00);
            R(0) = 1;
            gm_set_u32(R(30) + 3476, R(0));
        }
    }
    R(3) = R(30);
    BL(0x80A2A244u, hle_fn_3_85560);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x80A2A254u, hle_fn_3_859E0);
    }
    R(3) = R(30);
    BL(0x80A2A25Cu, hle_fn_3_85430);
    R(3) = R(30);
    BL(0x80A2A264u, hle_fn_3_854A0);
    gm_set_u8(R(30) + 3572, (uint8_t)R(31));
}

/* 0x80A2A290: daEnItem_c::initializeState_StarMove (its StateID's, sinit) */
static void ei_initializeState_StarMove(GM_CTX) {
    I2_FN(0x80A2A290u);
    R(5) = EI_RO_1100;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3579);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 840);
        R(4) = R(5) + 152;
        LFS(0, R(5) + 416);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        STFS(R(3) + 236, 0);
        LFS(0, R(4) + R(0));
        STFS(R(3) + 232, 0);
    } else {
        LFS(0, R(5) + 148);
        STFS(R(3) + 232, 0);
        STFS(R(3) + 236, 0);
    }
    LFS(1, R(5) + 368);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80A2A2F4u, hle_DoStuffAndMarkDead);
    R(3) = R(31);
    BL(0x80A2A2FCu, hle_fn_3_86330);
}

/* 0x80A2A310: daEnItem_c::finalizeState_StarMove (its StateID's, sinit) */
static void ei_finalizeState_StarMove(GM_CTX) {
    return;
}

/* 0x80A2A320: daEnItem_c::executeState_StarMove (its StateID's, sinit) */
static void ei_executeState_StarMove(GM_CTX) {
    I2_FN(0x80A2A320u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, EI_RO_1100);
    BL(0x80A2A34Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A2A354u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A2A35Cu, hle_fn_3_85B40);
    R(3) = R(31);
    BL(0x80A2A364u, hle_fn_3_85E20);
    R(0) = ld16(base, (R(31) + 3542));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A2A378u, hle_SomeStrangeModification);
        NV_R(30, R(3));
        R(3) = R(31);
        BL(0x80A2A384u, hle_fn_3_86070);
        R(0) = R(30) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 1116);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(31) + 1117);
                if (CMPS(R(0), 0) == 0) {
                    LFS(0, R(29) + 416);
                    STFS(R(31) + AC_SPEED_Y, 0);
                } else {
                    LFS(0, R(29) + 448);
                    STFS(R(31) + AC_SPEED_Y, 0);
                }
                R(3) = R(31);
                BL(0x80A2A3C0u, hle_fn_3_85F80);
                R(3) = R(31);
                BL(0x80A2A3C8u, hle_fn_3_864F0);
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(31) + AC_POS_X;
                BL(0x80A2A3DCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(28);
                R(5) = sp + 8;
                R(4) = 612;
                R(6) = 0;
                BL(0x80A2A3F0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
            R(0) = gm_u8(R(31) + 3579);
            if (CMPU(R(0), 0x1u) == 0) {
                R(4) = gm_u8(R(31) + 840);
                R(0) = 2;
                gm_set_u8(R(31) + 3579, (uint8_t)R(0));
                R(3) = R(29) + 152;
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                LFS(0, R(3) + R(0));
                STFS(R(31) + AC_SPEED_X, 0);
            }
        }
        R(0) = R(30) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(29) + 648);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
        R(0) = R(30) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + AC_SPEED_X);
            R(0) = gm_u8(R(31) + 840);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(31) + 840, (uint8_t)R(0));
            STFS(R(31) + AC_SPEED_X, 0);
        }
        R(3) = R(31);
        BL(0x80A2A450u, hle_fn_3_86380);
        R(3) = R(31);
        BL(0x80A2A458u, hle_fn_80065110);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80A2A468u, hle_fn_3_85930);
            return;
        }
    }
    R(3) = R(31);
    BL(0x80A2A474u, hle_fn_3_85C30);
    STFS(R(31) + AC_POS_Z, 1);
    R(3) = R(31);
    BL(0x80A2A480u, hle_fn_3_85560);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x80A2A490u, hle_fn_3_859E0);
    }
    R(3) = R(31);
    BL(0x80A2A498u, hle_fn_3_854A0);
}

/* 0x80A2A4C0: daEnItem_c::initializeState_PropellerMove (its StateID's, sinit) */
static void ei_initializeState_PropellerMove(GM_CTX) {
    I2_FN(0x80A2A4C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3520);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        st16(base, (R(3) + 3528), R(0));
        BL(0x80A2A4ECu, hle_fn_3_86660);
        R(0) = gm_u32(R(31) + 3500);
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, F_16);
            FS(0, F(1) - F(0));
            STFS(R(31) + AC_POS_Y, 0);
        } else {
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, F_16);
            FS(0, F(1) + F(0));
            STFS(R(31) + AC_POS_Y, 0);
        }
        R(4) = 16;
        R(3) = 2;
        R(0) = 0;
        gm_set_u32(R(31) + 3444, R(4));
        gm_set_u8(R(31) + 3586, (uint8_t)R(3));
        gm_set_u32(R(31) + 3448, R(0));
        return;
    }
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 3570, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 3570, (uint8_t)R(0));
    }
    R(3) = R(31);
    BL(0x80A2A564u, hle_fn_3_85C30);
    R(3) = 0x80AD0000u;
    R(5) = 3;
    LFS(0, F_0);
    R(4) = 32;
    R(0) = 1;
    STFS(R(31) + AC_POS_Z, 1);
    R(3) = R(31);
    st16(base, (R(31) + 3528), R(5));
    gm_set_u32(R(31) + 3452, R(4));
    gm_set_u32(R(31) + 3516, R(0));
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_X, 0);
    BL(0x80A2A598u, hle_fn_3_86660);
}

/* 0x80A2A5B0: daEnItem_c::finalizeState_PropellerMove (its StateID's, sinit) */
static void ei_finalizeState_PropellerMove(GM_CTX) {
    return;
}

/* 0x80A2A5C0: daEnItem_c::executeState_PropellerMove (its StateID's, sinit) */
static void ei_executeState_PropellerMove(GM_CTX) {
    I2_FN(0x80A2A5C0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 3444);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3444, R(0));
    }
    R(0) = gm_u32(R(3) + 3444);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31);
        BL(0x80A2A5FCu, hle_fn_3_85E00);
    }
    R(0) = gm_u32(R(31) + 3444);
    R(3) = 0;
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80A2A620u, hle_fn_3_85560);
    }
    R(0) = gm_u32(R(31) + 3516);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A2A634u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80A2A63Cu, hle_doSpriteMovement);
    }
    R(3) = R(31);
    BL(0x80A2A644u, hle_fn_3_86660);
    R(3) = R(31);
    BL(0x80A2A64Cu, hle_fn_3_85E20);
}

/* 0x80A2A660: daEnItem_c::initializeState_EggCreateUp (its StateID's, sinit) */
static void ei_initializeState_EggCreateUp(GM_CTX) {
    I2_FN(0x80A2A660u);
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        R(4) = 2;
        R(0) = 0;
        gm_set_u32(R(3) + 3500, R(4));
        st16(base, (R(3) + 3528), R(0));
        BL(0x80A2A6A0u, hle_fn_3_86660);
        LFS(0, R(31) + 424);
        STFS(R(30) + AC_POS_Z, 0);
    } else {
        BL(0x80A2A6B0u, hle_fn_3_85C30);
        LFS(2, R(31) + 148);
        LFS(0, R(31) + 416);
        STFS(R(30) + AC_POS_Z, 1);
        STFS(R(30) + AC_SPEED_X, 2);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 2);
    }
    R(3) = 8;
    R(0) = 1;
    st16(base, (R(30) + 3540), R(3));
    R(3) = R(30);
    st16(base, (R(30) + 3542), R(0));
    BL(0x80A2A6E0u, hle_fn_3_85E00);
    R(0) = ld16(base, (R(30) + 3530));
    R(3) = 0;
    R(4) = 2;
    gm_set_u8(R(30) + 3586, (uint8_t)R(4));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    gm_set_u32(R(30) + 3448, R(3));
    gm_set_u32(R(30) + 3516, R(3));
    gm_set_u32(R(30) + 3460, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A2A70Cu, hle_fn_3_86510);
        R(3) = R(30);
        BL(0x80A2A714u, hle_fn_3_86330);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80430000u;
            LFS(2, R(30) + AC_SPEED_MAX_Y);
            LFS(3, R(31) + 380);
            LFS(1, F_M0_0625);
            LFS(0, R(30) + AC_SPEED_Y);
            FS(2, F(2) * F(3));
            FS(1, F(3) * F(1));
            FS(0, F(0) * F(3));
            STFS(R(30) + AC_SPEED_MAX_Y, 2);
            STFS(R(30) + AC_ACCEL_Y, 1);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x80A2A760: daEnItem_c::finalizeState_EggCreateUp (its StateID's, sinit) */
static void ei_finalizeState_EggCreateUp(GM_CTX) {
    return;
}

/* 0x80A2A770: daEnItem_c::executeState_EggCreateUp (its StateID's, sinit) */
static void ei_executeState_EggCreateUp(GM_CTX) {
    I2_FN(0x80A2A770u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 3516);
    if (CMPS(R(0), 0) == 0) {
        BL(0x80A2A798u, hle_HandleYSpeed);
        R(3) = R(30);
        BL(0x80A2A7A0u, hle_doSpriteMovement);
    }
    R(3) = R(30);
    BL(0x80A2A7A8u, hle_fn_3_85B40);
    R(3) = R(30);
    BL(0x80A2A7B0u, hle_fn_3_85E20);
    R(0) = ld16(base, (R(30) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        R(0) = ld16(base, (R(30) + 3542));
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = R(30);
        BL(0x80A2A7D0u, hle_fn_3_85560);
        R(3) = R(30);
        BL(0x80A2A7D8u, hle_fn_3_86660);
        return;
    }
    R(3) = R(30);
    BL(0x80A2A7E4u, hle_SomeStrangeModification);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80A2A7F0u, hle_fn_3_86070);
    R(0) = R(31) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(30) + 3572, (uint8_t)R(0));
        R(3) = R(30);
        BL(0x80A2A808u, hle_fn_3_85F80);
        R(3) = R(30);
        BL(0x80A2A810u, hle_fn_3_864F0);
        R(3) = R(30);
        BL(0x80A2A818u, hle_fn_3_85D20);
    }
    R(3) = R(30);
    BL(0x80A2A820u, hle_fn_3_86380);
    R(3) = R(30);
    BL(0x80A2A828u, hle_fn_80065110);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80A2A838u, hle_fn_3_85930);
        return;
    }
    R(3) = R(30);
    BL(0x80A2A844u, hle_fn_3_85C30);
    R(0) = ld16(base, (R(30) + 3542));
    STFS(R(30) + AC_POS_Z, 1);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x80A2A85Cu, hle_fn_3_85560);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            BL(0x80A2A86Cu, hle_fn_3_859E0);
        }
    }
}

/* 0x80A2A890: daEnItem_c::initializeState_ObliquelyMove (its StateID's, sinit) */
static void ei_initializeState_ObliquelyMove(GM_CTX) {
    I2_FN(0x80A2A890u);
    R(6) = EI_RO_1100;
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 840);
    R(0) = gm_u32(R(3) + 3476);
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(6) + 152;
    LFS(0, R(4) + R(5));
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    STFS(R(3) + AC_SPEED_X, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(6) + 416);
        STFS(R(3) + 236, 0);
    } else {
        LFS(0, R(6) + 652);
        STFS(R(3) + 236, 0);
    }
    R(0) = 8;
    st16(base, (R(3) + 3544), R(0));
    R(3) = R(31);
    BL(0x80A2A8F0u, hle_fn_3_86510);
    R(3) = R(31);
    BL(0x80A2A8F8u, hle_fn_3_86330);
}

/* 0x80A2A910: daEnItem_c::finalizeState_ObliquelyMove (its StateID's, sinit) */
static void ei_finalizeState_ObliquelyMove(GM_CTX) {
    return;
}

/* 0x80A2A920: daEnItem_c::executeState_ObliquelyMove (its StateID's, sinit) */
static void ei_executeState_ObliquelyMove(GM_CTX) {
    I2_FN(0x80A2A920u);
    NV_R(31, R(3));
    BL(0x80A2A938u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A2A940u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A2A948u, hle_fn_3_86380);
    R(3) = R(31);
    BL(0x80A2A950u, hle_fn_3_854A0);
    R(3) = ld16(base, (R(31) + 3544));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 3544), R(0));
    }
    R(0) = ld16(base, (R(31) + 3544));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A2A978u, hle_fn_3_85D20);
        R(3) = R(31);
        BL(0x80A2A980u, hle_fn_3_864F0);
        R(3) = R(31);
        BL(0x80A2A988u, hle_fn_3_85E00);
    }
}

/* 0x80A2A9A0: daEnItem_c::initializeState_MeterDropMove (its StateID's, sinit) */
static void ei_initializeState_MeterDropMove(GM_CTX) {
    I2_FN(0x80A2A9A0u);
    R(5) = 0;
    R(6) = EI_RO_1100;
    LFS(2, R(6) + 148);
    R(0) = 1;
    NV_R(31, R(3));
    LFS(1, R(6) + 400);
    R(4) = 1;
    LFS(0, R(6) + 404);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
    st16(base, (R(3) + 3528), R(5));
    st16(base, (R(3) + 3544), R(5));
    gm_set_u8(R(3) + 3578, (uint8_t)R(0));
    gm_set_u8(R(3) + 3572, (uint8_t)R(5));
    BL(0x80A2A9F8u, hle_fn_3_85110);
    LFS(0, R(31) + AC_POS_X);
    STFS(R(31) + 568, 0);
}

/* 0x80A2AA20: daEnItem_c::finalizeState_MeterDropMove (its StateID's, sinit) */
static void ei_finalizeState_MeterDropMove(GM_CTX) {
    return;
}

/* 0x80A2AA30: daEnItem_c::executeState_MeterDropMove (its StateID's, sinit) */
static void ei_executeState_MeterDropMove(GM_CTX) {
    I2_FN(0x80A2AA30u);
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 3544));
    if (CMPS(R(0), 0) == 0) {
        BL(0x80A2AA54u, hle_fn_3_85560);
    }
    R(3) = R(31);
    BL(0x80A2AA5Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A2AA64u, hle_doSpriteMovement);
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(0) = ld16(base, (R(31) + 3544));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x80A2AA90u, hle_fn_3_85E00);
            R(0) = 1;
            st16(base, (R(31) + 3544), R(0));
        }
        R(3) = R(31);
        R(4) = 1;
        BL(0x80A2AAA4u, hle_fn_3_85170);
        R(3) = R(31);
        BL(0x80A2AAACu, hle_fn_3_86380);
    }
}

/* 0x80A2AAC0: daEnItem_c::initializeState_CoinJump (its StateID's, sinit) */
static void ei_initializeState_CoinJump(GM_CTX) {
    I2_FN(0x80A2AAC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 3480);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(3, R(3) + 176);
        R(4) = R(31) + 184;
        LFS(2, R(31) + 656);
        LFS(1, R(31) + 660);
        LFS(0, R(31) + 664);
        FS(2, F(3) - F(2));
        LFS(3, R(31) + 148);
        LFS(6, R(4) + 4);
        LFS(7, R(31) + 184);
        LFS(4, R(4) + 12);
        LFS(5, R(4) + 8);
        STFS(R(3) + 236, 3);
        STFS(R(3) + 176, 2);
        STFS(R(3) + 800, 7);
        STFS(R(3) + 804, 6);
        STFS(R(3) + 792, 5);
        STFS(R(3) + 796, 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
        STFS(R(3) + 824, 1);
        STFS(R(3) + 828, 1);
        STFS(R(3) + 832, 0);
        STFS(R(3) + 836, 0);
    } else {
        LFS(4, R(31) + 392);
        R(0) = 28;
        LFS(3, R(31) + 404);
        LFS(2, R(31) + 368);
        LFS(1, R(31) + 400);
        LFS(0, R(31) + 148);
        STFS(R(3) + 236, 4);
        st16(base, (R(3) + 3532), R(0));
        STFS(R(3) + 276, 3);
        STFS(R(3) + 244, 2);
        STFS(R(3) + 248, 1);
        STFS(R(3) + 252, 0);
    }
    R(3) = R(30);
    BL(0x80A2AB8Cu, hle_fn_3_86330);
    R(3) = R(30);
    BL(0x80A2AB94u, hle_fn_3_85C30);
    R(0) = gm_u32(R(30) + 3480);
    R(3) = 0;
    STFS(R(30) + AC_POS_Z, 1);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    gm_set_u8(R(30) + 1117, (uint8_t)R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(31) + 668);
        R(0) = 28;
        LFS(2, R(31) + 368);
        LFS(1, R(31) + 648);
        LFS(0, R(31) + 148);
        STFS(R(30) + AC_ACCEL_Y, 3);
        STFS(R(30) + AC_SPEED_MAX_X, 2);
        STFS(R(30) + AC_SPEED_MAX_Y, 1);
        STFS(R(30) + 252, 0);
        st16(base, (R(30) + 3532), R(0));
    }
}

/* 0x80A2ABF0: daEnItem_c::finalizeState_CoinJump (its StateID's, sinit) */
static void ei_finalizeState_CoinJump(GM_CTX) {
    return;
}

/* 0x80A2AC00: daEnItem_c::executeState_CoinJump (its StateID's, sinit) */
static void ei_executeState_CoinJump(GM_CTX) {
    I2_FN(0x80A2AC00u);
    NV_R(31, R(3));
    BL(0x80A2AC18u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A2AC20u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 3480);
    R(4) = 0;
    R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    R(0) = R(3) + 4096;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    int skip_20 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_20 = 1;
    }
    int skip_21 = 0;
    if (!skip_20) {
        R(3) = ld16(base, (R(31) + 3532));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(31) + 3532), R(0));
            skip_21 = 1;
        }
        if (!skip_21) {
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, F_12);
            R(4) = 1;
            FS(0, F(1) + F(0));
            STFS(R(31) + AC_POS_Y, 0);
            skip_21 = 1;
        }
    }
    if (!skip_21) {
        R(3) = ld16(base, (R(31) + 3532));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(31) + 3532), R(0));
            skip_21 = 1;
        }
        if (!skip_21) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCREDIT);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(31) + 3472);
            BL(0x80A2ACACu, StaffCreditsAddCoin_800B5180);
        } else {
            R(0) = gm_u32(R(31) + 3472);
            R(3) = (int8_t)R(0);
            BL(0x80A2ACBCu, hle_fn_80060250);
        }
        R(3) = 0x80AD0000u;
        R(5) = 0x80430000u;
        LFS(1, F_0);
        R(4) = R(31);
        R(3) = gm_u32(SCOREMNG_P);
        R(5) = 0;
        FU(2) = FU(1);
        R(6) = gm_u32(R(31) + 3472);
        BL(0x80A2ACE0u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        R(3) = R(31);
        BL(0x80A2ACE8u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80A2AD00: daEnItem_c::initializeState_ControlMove (its StateID's, sinit) */
static void ei_initializeState_ControlMove(GM_CTX) {
    return;
}

/* 0x80A2AD10: daEnItem_c::finalizeState_ControlMove (its StateID's, sinit) */
static void ei_finalizeState_ControlMove(GM_CTX) {
    return;
}

/* 0x80A2AD20: daEnItem_c::executeState_ControlMove (its StateID's, sinit) */
static void ei_executeState_ControlMove(GM_CTX) {
    I2_FN(0x80A2AD20u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3582);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80A2AD44u, hle_fn_3_864F0);
        R(3) = R(31);
        BL(0x80A2AD4Cu, hle_fn_3_85D20);
        R(3) = R(31);
        BL(0x80A2AD54u, hle_fn_3_85E00);
    }
}

/* 0x80A2AD70: daEnItem_c::initializeState_FreeDrop (its StateID's, sinit) */
static void ei_initializeState_FreeDrop(GM_CTX) {
    I2_FN(0x80A2AD70u);
    R(8) = 3;
    R(7) = EI_RO_1100;
    LFS(2, R(7) + 148);
    R(0) = 2048;
    NV_R(31, 0);
    LFS(1, R(7) + 400);
    R(5) = R(3) + 3028;
    NV_R(30, R(3));
    LFS(0, R(7) + 404);
    R(6) = R(7) + 248;
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    R(4) = R(30);
    R(7) = R(7) + 272;
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
    gm_set_u8(R(3) + 3578, (uint8_t)R(8));
    gm_set_u8(R(3) + 3572, (uint8_t)R(31));
    gm_set_u32(R(3) + 3028, R(0));
    gm_set_u32(R(3) + 3032, R(31));
    gm_set_u32(R(3) + 3036, R(31));
    R(3) = R(3) + 492;
    BL(0x80A2ADF0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(30) + AC_POS_X);
    STFS(R(30) + 568, 0);
    gm_set_u32(R(30) + 3444, R(31));
}

/* 0x80A2AE20: daEnItem_c::finalizeState_FreeDrop (its StateID's, sinit) */
static void ei_finalizeState_FreeDrop(GM_CTX) {
    return;
}

/* 0x80A2AE30: daEnItem_c::executeState_FreeDrop (its StateID's, sinit) */
static void ei_executeState_FreeDrop(GM_CTX) {
    I2_FN(0x80A2AE30u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 3444);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3444, R(0));
    }
    R(0) = gm_u32(R(3) + 3444);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A2AE6Cu, hle_fn_3_85560);
        R(3) = R(31);
        BL(0x80A2AE74u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80A2AE7Cu, hle_doSpriteMovement);
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A2AE88u, hle_fn_3_85170);
        R(3) = R(31);
        BL(0x80A2AE90u, hle_fn_3_86380);
    }
}

/* 0x80A2AEB0: daEnItem_c::initializeState_ObliquelyJumpMove (its StateID's, sinit) */
static void ei_initializeState_ObliquelyJumpMove(GM_CTX) {
    I2_FN(0x80A2AEB0u);
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) != 0) {
        LFS(2, R(31) + 368);
        R(8) = 0;
        LFS(1, R(31) + 400);
        R(0) = 2048;
        LFS(0, R(31) + 148);
        R(4) = R(30);
        STFS(R(3) + 244, 2);
        R(5) = R(3) + 3028;
        R(6) = R(31) + 260;
        R(7) = R(31) + 272;
        STFS(R(3) + 248, 1);
        STFS(R(3) + 252, 0);
        gm_set_u8(R(3) + 3572, (uint8_t)R(8));
        gm_set_u32(R(3) + 3028, R(0));
        gm_set_u32(R(3) + 3032, R(8));
        gm_set_u32(R(3) + 3036, R(8));
        R(3) = R(3) + 492;
        BL(0x80A2AF24u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        LFS(1, R(30) + AC_POS_X);
        R(3) = R(30);
        LFS(0, R(31) + 404);
        STFS(R(30) + 568, 1);
        STFS(R(30) + AC_ACCEL_Y, 0);
        BL(0x80A2AF3Cu, hle_fn_3_86510);
    } else {
        LFS(2, R(31) + 368);
        R(0) = 1;
        LFS(1, R(31) + 592);
        R(4) = R(30);
        LFS(0, R(31) + 148);
        R(6) = R(31) + 260;
        STFS(R(3) + 244, 2);
        R(5) = 0;
        R(7) = 0;
        STFS(R(3) + 248, 1);
        STFS(R(3) + 252, 0);
        st16(base, (R(3) + 3528), R(0));
        R(3) = R(3) + 492;
        BL(0x80A2AF78u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        LFS(2, R(30) + AC_POS_X);
        R(0) = 32;
        LFS(1, R(31) + 616);
        LFS(0, R(31) + 424);
        STFS(R(30) + 568, 2);
        STFS(R(30) + AC_ACCEL_Y, 1);
        gm_set_u32(R(30) + 3452, R(0));
        STFS(R(30) + AC_POS_Z, 0);
    }
    R(3) = 2;
    R(0) = 0;
    R(4) = 8;
    gm_set_u32(R(30) + 3444, R(4));
    gm_set_u8(R(30) + 3586, (uint8_t)R(3));
    gm_set_u32(R(30) + 3448, R(0));
    gm_set_u32(R(30) + 3500, R(3));
    gm_set_u32(R(30) + 3516, R(0));
}

/* 0x80A2AFD0: daEnItem_c::finalizeState_ObliquelyJumpMove (its StateID's, sinit) */
static void ei_finalizeState_ObliquelyJumpMove(GM_CTX) {
    return;
}

/* 0x80A2AFE0: daEnItem_c::executeState_ObliquelyJumpMove (its StateID's, sinit) */
static void ei_executeState_ObliquelyJumpMove(GM_CTX) {
    I2_FN(0x80A2AFE0u);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 3444);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3444, R(0));
    }
    R(0) = gm_u32(R(3) + 3444);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(29);
        BL(0x80A2B024u, hle_fn_3_85E00);
    }
    R(0) = ld16(base, (R(29) + 3530));
    R(3) = 0;
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    int skip_22 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 3444);
        if (CMPS(R(0), 0) != 0) {
            skip_22 = 1;
        }
        if (!skip_22) {
            R(3) = 1;
            skip_22 = 1;
        }
    }
    if (!skip_22) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        BL(0x80A2B05Cu, hle_fn_3_85560);
    }
    R(0) = gm_u32(R(29) + 3516);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x80A2B070u, hle_HandleYSpeed);
        R(3) = R(29);
        BL(0x80A2B078u, hle_doSpriteMovement);
    }
    R(3) = R(29);
    BL(0x80A2B080u, hle_fn_3_85E20);
    R(0) = ld16(base, (R(29) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        R(3) = R(29);
        BL(0x80A2B094u, hle_fn_3_86660);
        return;
    }
    R(0) = gm_u32(R(29) + 3444);
    NV_R(31, 0);
    NV_R(30, 0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A2B0B8u, hle_fn_3_85170);
        R(3) = R(29);
        BL(0x80A2B0C0u, hle_fn_80096F60);
        NV_R(30, R(3));
        R(3) = R(29) + 492;
        BL(0x80A2B0CCu, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            NV_R(31, R(31) | 0x1u);
            LFS(0, F_0);
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(4) = R(30);
    R(3) = R(29) + 492;
    BL(0x80A2B0F0u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x2u);
    }
    R(3) = R(29);
    BL(0x80A2B104u, hle_fn_80097050);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + AC_SPEED_X);
        NV_R(31, R(31) | 0x4u);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(29) + AC_SPEED_X, 0);
    }
    if (CMPS(R(31), 1) == 0) {
        R(3) = R(29);
        BL(0x80A2B12Cu, hle_fn_3_864F0);
        R(3) = R(29);
        BL(0x80A2B134u, hle_fn_3_85C70);
    }
    R(3) = R(29);
    BL(0x80A2B13Cu, hle_fn_3_86380);
    R(3) = R(29);
    BL(0x80A2B144u, hle_fn_3_854A0);
}

/* 0x80A2B160: daEnItem_c::initializeState_BlockAppearMultiJumpUp (its StateID's, sinit) */
static void ei_initializeState_BlockAppearMultiJumpUp(GM_CTX) {
    I2_FN(0x80A2B160u);
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        BL(0x80A2B198u, hle_fn_3_85C30);
        R(0) = gm_u32(R(30) + 3496);
        STFS(R(30) + AC_POS_Z, 1);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(31) + 380);
            BL(0x80A2B1B0u, fn_800B2F10);
            LFS(0, R(31) + 380);
            R(0) = gm_u8(R(30) + 840);
            FS(31, F(0) + F(1));
            if (CMPS(R(0), 0) != 0) {
                FU(31) = FU(31) ^ 0x8000000000000000ull;
            }
            LFS(1, R(31) + 688);
            BL(0x80A2B1D0u, fn_800B2F10);
            LFS(2, R(31) + 420);
            R(3) = R(30);
            LFS(0, R(31) + 148);
            FS(2, F(2) + F(1));
            LFS(1, R(31) + 368);
            STFS(R(30) + AC_SPEED_X, 31);
            FS(1, F(2) - F(1));
            STFS(R(30) + AC_SPEED_Z, 0);
            STFS(R(30) + AC_SPEED_Y, 1);
            BL(0x80A2B1F8u, hle_fn_3_880E0);
            R(0) = 64;
            gm_set_u32(R(30) + 3452, R(0));
            return;
        }
        R(0) = gm_u8(R(30) + 840);
        R(3) = R(31) + 672;
        LFS(1, R(31) + 452);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(31) + 148);
        LFS(2, R(3) + R(0));
        STFS(R(30) + AC_SPEED_X, 2);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
        R(3) = R(30);
        BL(0x80A2B2A8u, hle_fn_3_880E0);
        return;
    }
    R(0) = gm_u32(R(3) + 3496);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 600);
        BL(0x80A2B240u, fn_800B2F10);
        LFS(0, R(31) + 692);
        R(0) = gm_u8(R(30) + 840);
        FS(31, F(0) + F(1));
        if (CMPS(R(0), 0) != 0) {
            FU(31) = FU(31) ^ 0x8000000000000000ull;
        }
        LFS(1, R(31) + 696);
        BL(0x80A2B260u, fn_800B2F10);
        LFS(2, R(31) + 452);
        LFS(0, R(31) + 148);
        FS(1, F(2) + F(1));
        STFS(R(30) + AC_SPEED_X, 31);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
        R(3) = R(30);
        BL(0x80A2B2A8u, hle_fn_3_880E0);
        return;
    }
    R(0) = gm_u8(R(3) + 840);
    R(4) = R(31) + 680;
    LFS(1, R(31) + 700);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 148);
    LFS(2, R(4) + R(0));
    STFS(R(3) + 232, 2);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 240, 0);
    R(3) = R(30);
    BL(0x80A2B2A8u, hle_fn_3_880E0);
}

/* 0x80A2B2D0: daEnItem_c::finalizeState_BlockAppearMultiJumpUp (its StateID's, sinit) */
static void ei_finalizeState_BlockAppearMultiJumpUp(GM_CTX) {
    hle_fn_3_88200(ctx, base); return;
}

/* 0x80A2B2E0: daEnItem_c::executeState_BlockAppearMultiJumpUp (its StateID's, sinit) */
static void ei_executeState_BlockAppearMultiJumpUp(GM_CTX) {
    hle_fn_3_88210(ctx, base); return;
}

/* 0x80A2B2F0: daEnItem_c::initializeState_BlockAppearMultiJumpDown (its StateID's, sinit) */
static void ei_initializeState_BlockAppearMultiJumpDown(GM_CTX) {
    I2_FN(0x80A2B2F0u);
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        LFS(1, R(3) + 176);
        LFS(0, R(31) + 364);
        FS(0, F(1) - F(0));
        STFS(R(3) + 176, 0);
        BL(0x80A2B330u, hle_fn_3_85C30);
        R(0) = gm_u32(R(30) + 3496);
        R(6) = 2;
        LFS(2, R(31) + 604);
        R(7) = 3;
        LFS(0, R(31) + 612);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(3) = gm_u8(R(30) + 840);
        R(5) = 0;
        R(4) = 1;
        R(0) = 16;
        STFS(R(30) + AC_POS_Z, 1);
        gm_set_u32(R(30) + 3500, R(7));
        st16(base, (R(30) + 3528), R(6));
        gm_set_u8(R(30) + 3586, (uint8_t)R(6));
        gm_set_u32(R(30) + 3448, R(5));
        gm_set_u32(R(30) + 3516, R(4));
        STFS(R(30) + AC_ACCEL_Y, 2);
        STFS(R(30) + AC_ACCEL_F, 0);
        gm_set_u8(R(30) + 3570, (uint8_t)R(3));
        gm_set_u32(R(30) + 3444, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(31) + 380);
            BL(0x80A2B38Cu, fn_800B2F10);
            LFS(0, R(31) + 608);
            R(0) = gm_u8(R(30) + 840);
            FS(2, F(0) + F(1));
            if (CMPS(R(0), 0) != 0) {
                FU(2) = FU(2) ^ 0x8000000000000000ull;
            }
            LFS(1, R(31) + 148);
            R(0) = 64;
            LFS(0, R(31) + 448);
            STFS(R(30) + AC_SPEED_X, 2);
            STFS(R(30) + AC_SPEED_Y, 1);
            STFS(R(30) + AC_SPEED_Z, 1);
            STFS(R(30) + AC_SPEED_MAX_X, 1);
            STFS(R(30) + AC_SPEED_MAX_Y, 0);
            STFS(R(30) + 252, 1);
            gm_set_u32(R(30) + 3452, R(0));
            return;
        }
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 704;
        LFS(1, R(31) + 148);
        R(0) = 32;
        LFS(2, R(3) + R(4));
        LFS(0, R(31) + 608);
        STFS(R(30) + AC_SPEED_X, 2);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 1);
        STFS(R(30) + AC_SPEED_MAX_X, 1);
        STFS(R(30) + AC_SPEED_MAX_Y, 0);
        STFS(R(30) + 252, 1);
        gm_set_u32(R(30) + 3452, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 3496);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 600);
        BL(0x80A2B41Cu, fn_800B2F10);
        LFS(0, R(31) + 692);
        R(0) = gm_u8(R(30) + 840);
        FS(2, F(0) + F(1));
        if (CMPS(R(0), 0) != 0) {
            FU(2) = FU(2) ^ 0x8000000000000000ull;
        }
        LFS(1, R(31) + 592);
        LFS(0, R(31) + 148);
        STFS(R(30) + AC_SPEED_X, 2);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
    } else {
        R(0) = gm_u8(R(3) + 840);
        R(4) = R(31) + 712;
        LFS(1, R(31) + 592);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(31) + 148);
        LFS(2, R(4) + R(0));
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 1);
        STFS(R(3) + 240, 0);
    }
    R(3) = R(30);
    BL(0x80A2B478u, hle_fn_3_880E0);
    R(3) = R(30);
    BL(0x80A2B480u, hle_fn_3_86330);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        LFS(2, R(30) + AC_SPEED_MAX_Y);
        LFS(3, R(31) + 380);
        LFS(1, F_M0_0625);
        LFS(0, R(30) + AC_SPEED_Y);
        FS(2, F(2) * F(3));
        FS(1, F(3) * F(1));
        FS(0, F(0) * F(3));
        STFS(R(30) + AC_SPEED_MAX_Y, 2);
        STFS(R(30) + AC_ACCEL_Y, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = 3;
    gm_set_u32(R(30) + 3500, R(0));
}

/* 0x80A2B4E0: daEnItem_c::finalizeState_BlockAppearMultiJumpDown (its StateID's, sinit) */
static void ei_finalizeState_BlockAppearMultiJumpDown(GM_CTX) {
    hle_fn_3_88200(ctx, base); return;
}

/* 0x80A2B4F0: daEnItem_c::executeState_BlockAppearMultiJumpDown (its StateID's, sinit) */
static void ei_executeState_BlockAppearMultiJumpDown(GM_CTX) {
    I2_FN(0x80A2B4F0u);
    NV_R(31, R(3));
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        R(4) = gm_u32(R(3) + 3444);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 3444, R(0));
        }
        R(0) = gm_u32(R(3) + 3444);
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(31);
            BL(0x80A2B538u, hle_fn_3_85E00);
        }
        R(0) = gm_u32(R(31) + 3444);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x80A2B54Cu, hle_fn_3_85560);
        }
        R(0) = gm_u32(R(31) + 3516);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x80A2B560u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80A2B568u, hle_doSpriteMovement);
        }
        R(3) = R(31);
        BL(0x80A2B570u, hle_fn_3_85E20);
        R(3) = R(31);
        BL(0x80A2B578u, hle_fn_3_86660);
    } else {
        BL(0x80A2B580u, hle_fn_3_88210);
    }
}

/* 0x80A2B5A0: daEnItem_c::initializeState_BigCoinJump (its StateID's, sinit) */
static void ei_initializeState_BigCoinJump(GM_CTX) {
    I2_FN(0x80A2B5A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EI_RO_1100);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 3480);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(3, R(3) + 176);
        R(4) = R(31) + 200;
        LFS(2, R(31) + 520);
        LFS(1, R(31) + 660);
        LFS(0, R(31) + 664);
        FS(2, F(3) - F(2));
        LFS(3, R(31) + 148);
        LFS(6, R(4) + 4);
        LFS(7, R(31) + 200);
        LFS(4, R(4) + 12);
        LFS(5, R(4) + 8);
        STFS(R(3) + 236, 3);
        STFS(R(3) + 176, 2);
        STFS(R(3) + 800, 7);
        STFS(R(3) + 804, 6);
        STFS(R(3) + 792, 5);
        STFS(R(3) + 796, 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
        STFS(R(3) + 824, 1);
        STFS(R(3) + 828, 1);
        STFS(R(3) + 832, 0);
        STFS(R(3) + 836, 0);
    } else {
        LFS(1, R(3) + 176);
        R(0) = 28;
        LFS(0, R(31) + 396);
        LFS(5, R(31) + 392);
        FS(0, F(1) + F(0));
        LFS(4, R(31) + 404);
        LFS(3, R(31) + 368);
        LFS(2, R(31) + 400);
        LFS(1, R(31) + 148);
        STFS(R(3) + 236, 5);
        st16(base, (R(3) + 3532), R(0));
        STFS(R(3) + 276, 4);
        STFS(R(3) + 244, 3);
        STFS(R(3) + 248, 2);
        STFS(R(3) + 252, 1);
        STFS(R(3) + 176, 0);
    }
    LFS(1, R(31) + 368);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80A2B684u, hle_DoStuffAndMarkDead);
    R(3) = R(30);
    BL(0x80A2B68Cu, hle_fn_3_85C30);
    R(0) = gm_u32(R(30) + 3480);
    R(3) = 0;
    STFS(R(30) + AC_POS_Z, 1);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    gm_set_u8(R(30) + 1117, (uint8_t)R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(31) + 668);
        R(0) = 28;
        LFS(2, R(31) + 368);
        LFS(1, R(31) + 648);
        LFS(0, R(31) + 148);
        STFS(R(30) + AC_ACCEL_Y, 3);
        STFS(R(30) + AC_SPEED_MAX_X, 2);
        STFS(R(30) + AC_SPEED_MAX_Y, 1);
        STFS(R(30) + 252, 0);
        st16(base, (R(30) + 3532), R(0));
    }
}

/* 0x80A2B6F0: daEnItem_c::finalizeState_BigCoinJump (its StateID's, sinit) */
static void ei_finalizeState_BigCoinJump(GM_CTX) {
    return;
}

/* 0x80A2B700: daEnItem_c::executeState_BigCoinJump (its StateID's, sinit) */
static void ei_executeState_BigCoinJump(GM_CTX) {
    I2_FN(0x80A2B700u);
    NV_R(31, R(3));
    BL(0x80A2B718u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A2B720u, hle_doSpriteMovement);
    R(3) = ld16(base, (R(31) + 3532));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(4) + 4096;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        st16(base, (R(31) + 3532), R(0));
    } else {
        R(0) = gm_u32(R(31) + 3472);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = PY_PLAYER_TYPE;
        R(0) = gm_u32(R(3) + R(0));
        R(6) = PY_COIN;
        R(3) = R(31);
        R(4) = EI_SID_BIGCOINBREAK;
        R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = gm_u32(R(6) + R(7));
        R(0) = R(5) + 10;
        gm_set_u32(R(6) + R(7), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2B78Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A2B7A0: daEnItem_c::initializeState_BigCoinBreak (its StateID's, sinit) */
static void ei_initializeState_BigCoinBreak(GM_CTX) {
    R(0) = 5;
    R(5) = EI_RO_1100;
    R(6) = R(3);
    R(7) = R(3);
    R(8) = R(3);
    LFS(4, R(5) + 720);
    R(9) = 0;
    LFS(2, R(5) + 396);
    R(4) = 0;
    LFS(0, R(5) + 368);
    ctx->ctr = R(0);
    for (;;) {
        LFS(3, R(3) + 180);
        LFS(1, R(3) + 176);
        LFS(5, R(3) + 172);
        FS(3, F(4) + F(3));
        STFS(R(6) + 3108, 5);
        FS(1, F(2) + F(1));
        STFS(R(6) + 3112, 1);
        STFS(R(6) + 3116, 3);
        STFS(R(6) + 3228, 0);
        STFS(R(6) + 3232, 0);
        STFS(R(6) + 3236, 0);
        st16(base, (R(7) + 3348), R(4));
        st16(base, (R(7) + 3350), R(4));
        st16(base, (R(7) + 3352), R(4));
        st16(base, (R(8) + 3548), R(9));
        R(9) = R(9) + 6553;
        LFS(3, R(3) + 180);
        LFS(1, R(3) + 176);
        LFS(5, R(3) + 172);
        FS(3, F(4) + F(3));
        STFS(R(6) + 3120, 5);
        FS(1, F(2) + F(1));
        STFS(R(6) + 3124, 1);
        STFS(R(6) + 3128, 3);
        STFS(R(6) + 3240, 0);
        STFS(R(6) + 3244, 0);
        STFS(R(6) + 3248, 0);
        R(6) = R(6) + 24;
        st16(base, (R(7) + 3354), R(4));
        st16(base, (R(7) + 3356), R(4));
        st16(base, (R(7) + 3358), R(4));
        R(7) = R(7) + 12;
        st16(base, (R(8) + 3550), R(9));
        R(9) = R(9) + 6553;
        R(8) = R(8) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    LFS(1, R(5) + 148);
    R(4) = 1;
    LFS(0, R(5) + 724);
    R(0) = 10;
    STFS(R(3) + 3420, 1);
    STFS(R(3) + 3424, 0);
    gm_set_u8(R(3) + 3575, (uint8_t)R(4));
    st16(base, (R(3) + 3546), R(0));
}

/* 0x80A2B890: daEnItem_c::finalizeState_BigCoinBreak (its StateID's, sinit) */
static void ei_finalizeState_BigCoinBreak(GM_CTX) {
    return;
}

/* 0x80A2B8A0: daEnItem_c::executeState_BigCoinBreak (its StateID's, sinit) */
static void ei_executeState_BigCoinBreak(GM_CTX) {
    I2_FN(0x80A2B8A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(2, R(3) + 3424);
    NV_R(31, EI_RO_1100);
    NV_R(25, R(3));
    LFS(1, R(31) + 444);
    LFS(0, R(31) + 148);
    FS(1, F(2) - F(1));
    STFS(R(3) + 3424, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 3424, 0);
    }
    LFS(1, R(3) + 3420);
    NV_R(28, R(25));
    LFS(0, R(3) + 3424);
    NV_R(27, R(25));
    LFS(29, R(31) + 644);
    NV_R(30, sp + 10);
    FS(0, F(1) + F(0));
    LFS(30, R(31) + 720);
    LFS(31, R(31) + 396);
    NV_R(29, sp + 8);
    STFS(R(3) + 3420, 0);
    NV_R(26, 0);
    for (;;) {
        R(0) = (int16_t)ld16(base, (R(28) + 3548));
        st16(base, sp + 10, R(0));
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(29) * F(0));
        BL(0x80A2B93Cu, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(0, R(25) + 3420);
        R(0) = (int16_t)ld16(base, (R(28) + 3548));
        FS(0, F(0) * F(1));
        st16(base, sp + 8, R(0));
        STFS(sp + 16, 0);
        { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(29) * F(0));
        BL(0x80A2B95Cu, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(25) + 3420);
        NV_R(26, R(26) + 1);
        LFS(0, R(25) + AC_POS_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 10);
        FS(3, F(2) * F(1));
        LFS(2, R(25) + AC_POS_Y);
        FS(4, F(30) + F(0));
        LFS(1, R(25) + AC_POS_X);
        LFS(0, sp + 16);
        NV_R(28, R(28) + 2);
        FS(0, F(1) + F(0));
        STFS(sp + 20, 3);
        FS(2, F(2) + F(3));
        STFS(R(27) + 3108, 0);
        FS(0, F(31) + F(2));
        STFS(R(27) + 3112, 0);
        STFS(R(27) + 3116, 4);
        NV_R(27, R(27) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(25) + 3424);
    LFS(0, R(31) + 148);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = ld16(base, (R(25) + 3546));
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            st16(base, (R(25) + 3546), R(0));
        }
        R(0) = ld16(base, (R(25) + 3546));
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(25);
            BL(0x80A2B9E0u, hle_Delete__7fBase_cFv);
        }
    }
    R(11) = sp + 64;
}

/* 0x80A2BA10: daEnItem_c::initializeState_AkoyaLinkWait (its StateID's, sinit) */
static void ei_initializeState_AkoyaLinkWait(GM_CTX) {
    return;
}

/* 0x80A2BA20: daEnItem_c::finalizeState_AkoyaLinkWait (its StateID's, sinit) */
static void ei_finalizeState_AkoyaLinkWait(GM_CTX) {
    return;
}

/* 0x80A2BA30: daEnItem_c::executeState_AkoyaLinkWait (its StateID's, sinit) */
static void ei_executeState_AkoyaLinkWait(GM_CTX) {
    I2_FN(0x80A2BA30u);
    NV_R(31, R(3));
    BL(0x80A2BA48u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(3) + 2272);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, R(3) + 2276);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, R(3) + 2280);
        STFS(R(31) + AC_POS_Z, 0);
        LFS(0, R(3) + 2296);
        R(3) = R(31);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
        BL(0x80A2BA80u, hle_fn_3_85560);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80430000u;
            R(6) = 0x80430000u;
            R(4) = gm_u32(SCSTAGE_P);
            R(5) = 1;
            R(3) = gm_u32(D_80429F30);
            R(4) = gm_u8(R(4) + 4622);
            LFS(1, R(31) + 3072);
            LFS(2, R(31) + 3076);
            BL(0x80A2BAACu, StoreObjectState_800B1100);
        }
        R(3) = R(31);
        BL(0x80A2BAB4u, hle_fn_3_85430);
        R(3) = R(31);
        BL(0x80A2BABCu, hle_fn_3_854A0);
    }
    R(3) = R(31);
    BL(0x80A2BAC4u, hle_fn_3_85C30);
    R(0) = gm_u8(R(31) + 911);
    STFS(R(31) + AC_POS_Z, 1);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80AD0000u;
        F(1) = frsp(F(1));
        LFS(0, F_80);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_Z, 0);
    }
}

/* 0x80A2BB00: daEnItem_c::initializeState_EatOut (vtable 0x80AF1210 + 0x1E4; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_initializeState_EatOut(GM_CTX) {
    I2_FN(0x80A2BB00u);
    NV_R(30, EI_RO_1100);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 872);
    BL(0x80A2BB3Cu, hle_search__7fBase_cFUi);
    R(12) = gm_u32(R(3) + 96);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2BB50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(3) = R(30) + 728;
    gm_set_u8(R(29) + 3587, (uint8_t)R(4));
    R(0) = gm_u8(R(29) + 840);
    LFS(0, R(31) + 232);
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = ld16(base, (R(29) + 3530));
    LFS(1, R(3) + R(4));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    LFS(30, R(30) + 368);
    FS(31, F(1) + F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(30) + 612);
        LFS(2, R(30) + 148);
        LFS(1, R(30) + 424);
        LFS(0, R(30) + 616);
        STFS(R(29) + AC_ACCEL_F, 3);
        STFS(R(29) + AC_SPEED_MAX_X, 2);
        STFS(R(29) + AC_POS_Z, 1);
        STFS(R(29) + AC_ACCEL_Y, 0);
    } else {
        NV_R(31, 0);
        gm_set_u8(R(29) + 3572, (uint8_t)R(31));
        R(3) = R(29);
        BL(0x80A2BBB4u, hle_fn_3_85C30);
        FU(5) = FU(30);
        LFS(0, R(29) + AC_POS_Y);
        LFS(3, R(30) + 404);
        LFS(2, R(30) + 400);
        FS(4, F(0) + F(5));
        LFS(0, R(30) + 148);
        STFS(R(29) + AC_POS_Z, 1);
        STFS(R(29) + AC_POS_Y, 4);
        STFS(R(29) + AC_ACCEL_Y, 3);
        STFS(R(29) + AC_SPEED_MAX_X, 5);
        STFS(R(29) + AC_SPEED_MAX_Y, 2);
        STFS(R(29) + 252, 0);
        gm_set_u8(R(29) + 1116, (uint8_t)R(31));
        gm_set_u8(R(29) + 1118, (uint8_t)R(31));
    }
    FU(2) = FU(31) & ~0x8000000000000000ull;
    LFS(1, R(30) + 148);
    LFS(0, R(30) + 728);
    STFS(R(29) + AC_SPEED_X, 31);
    F(2) = frsp(F(2));
    STFS(R(29) + AC_SPEED_Y, 30);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(29) + AC_SPEED_Z, 1);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(30) + 728;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(3) = 3;
    NV_R(31, 0);
    R(0) = 4;
    st16(base, (R(29) + 1120), R(3));
    R(3) = R(29);
    gm_set_u8(R(29) + 1122, (uint8_t)R(31));
    gm_set_u32(R(29) + 3440, R(0));
    BL(0x80A2BC44u, hle_fn_3_85E00);
    R(0) = ld16(base, (R(29) + 3530));
    gm_set_u8(R(29) + 1117, (uint8_t)R(31));
    if (CMPU(R(0), 0xBu) != 0) {
        R(3) = R(29);
        BL(0x80A2BC5Cu, hle_fn_3_86330);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80430000u;
            LFS(2, R(29) + AC_SPEED_MAX_Y);
            LFS(3, R(30) + 380);
            LFS(1, F_M0_0625);
            LFS(0, R(29) + AC_SPEED_Y);
            FS(2, F(2) * F(3));
            FS(1, F(3) * F(1));
            FS(0, F(0) * F(3));
            STFS(R(29) + AC_SPEED_MAX_Y, 2);
            STFS(R(29) + AC_ACCEL_Y, 1);
            STFS(R(29) + AC_SPEED_Y, 0);
        }
        R(3) = R(29);
        BL(0x80A2BC98u, hle_fn_3_86510);
    }
}

/* 0x80A2BCD0: daEnItem_c::finalizeState_EatOut (vtable 0x80AF1210 + 0x1EC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_finalizeState_EatOut(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 876, (uint8_t)R(0));
}

/* 0x80A2BCE0: daEnItem_c::executeState_EatOut (vtable 0x80AF1210 + 0x1E8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ei_executeState_EatOut(GM_CTX) {
    I2_FN(0x80A2BCE0u);
    NV_R(31, EI_RO_1100);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 3440);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3440, R(0));
    }
    R(3) = R(29);
    BL(0x80A2BD20u, hle_fn_3_85520);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_23 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80A2BD30u, hle_fn_3_85560);
        skip_23 = 1;
    }
    if (!skip_23) {
        R(0) = gm_u32(R(29) + 3440);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(29);
            BL(0x80A2BD48u, hle_fn_3_85560);
            skip_23 = 1;
        }
        if (!skip_23) {
            R(3) = 0;
            R(0) = -1;
            gm_set_u32(R(29) + 3052, R(3));
            gm_set_u8(R(29) + 3583, (uint8_t)R(0));
        }
    }
    R(0) = ld16(base, (R(29) + 3530));
    if (CMPU(R(0), 0xBu) == 0) {
        R(3) = R(29);
        BL(0x80A2BD70u, hle_HandleXSpeed);
        R(3) = R(29);
        BL(0x80A2BD78u, hle_doSpriteMovement);
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, R(31) + 148);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(29) + 840);
            R(3) = R(29);
            R(0) = R(4) + 1;
            gm_set_u32(R(29) + 3520, R(0));
            BL(0x80A2BD9Cu, hle_fn_3_84CC0);
        }
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2BDB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(29);
    BL(0x80A2BDBCu, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A2BDC4u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    NV_R(30, 0);
    BL(0x80A2BDD0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 3572);
        NV_R(30, 1);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(29);
            BL(0x80A2BDF0u, hle_fn_3_85F80);
        }
        R(3) = (int16_t)ld16(base, (R(29) + 1120));
        R(0) = R(3) - 1;
        st16(base, (R(29) + 1120), R(0));
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            LFS(1, R(29) + AC_SPEED_X);
            LFS(0, R(31) + 740);
            LFS(2, R(31) + 736);
            FS(0, F(1) * F(0));
            STFS(R(29) + AC_SPEED_Y, 2);
            STFS(R(29) + AC_SPEED_X, 0);
        } else {
            LFS(0, R(31) + 148);
            R(3) = R(29);
            STFS(R(29) + AC_SPEED_Y, 0);
            STFS(R(29) + AC_SPEED_X, 0);
            BL(0x80A2BE34u, hle_fn_3_864F0);
            R(3) = R(29);
            BL(0x80A2BE3Cu, hle_fn_3_84CC0);
        }
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80A2BE48u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + AC_SPEED_X);
        R(0) = gm_u8(R(29) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(29) + 840, (uint8_t)R(0));
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(3) = R(29);
    BL(0x80A2BE70u, hle_fn_3_86070);
    gm_set_u8(R(29) + 3572, (uint8_t)R(30));
    R(3) = R(29);
    BL(0x80A2BE7Cu, hle_fn_3_854A0);
}

/* 0x80A2BEA0: daEnItem_c__GetWhetherPlayerCanGetPowerupOrNot (the symbol's name) */
static void ei_daEnItem_c__GetWhetherPlayerCanGetPoweru(GM_CTX) {
    I2_FN(0x80A2BEA0u);
    R(3) = gm_u32(R(3) + 3472);
    BL(0x80A2BEB4u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 4240);
    R(3) = 0;
    R(4) = (int8_t)R(0);
    R(0) = R(4) - 4;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x2u) > 0) {
        R(0) = R(4) - 1;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPS(R(4), 3) == 0) {
                R(3) = 2;
                return;
            }
            return;
        }
    }
    R(3) = 1;
}

/* 0x80A2BF20: not read further (by use): calls daEnItem_c__GetWhetherPlayerCanGetPowerupOrNot; fields + 3468, + 3530 */
static void ei_2bf20(GM_CTX) {
    I2_FN(0x80A2BF20u);
    R(5) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3468);
    st16(base, (R(3) + 3530), R(5));
    if (CMPU(R(0), 0x19u) > 0) {
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = EI_DATA_11A4;
    R(5) = gm_u32(R(5) + R(0));
    ctx->ctr = R(5);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x80A2BF60u: {
        BL(0x80A2BF64u, hle_daEnItem_c__GetWhetherPlayerCanGetPowerupOrNot);
        if (CMPS(R(3), 1) != 0) {
            return;
        }
        R(0) = 1;
        st16(base, (R(31) + 3530), R(0));
        return;
    }
    case 0x80A2BF78u: {
        if (CMPS(R(4), 0) == 0) {
            R(0) = gm_u32(R(3) + 3432);
            if (CMPS(R(0), 0) == 0) {
                BL(0x80A2BF9Cu, hle_daEnItem_c__GetWhetherPlayerCanGetPowerupOrNot);
                if (CMPS(R(3), 1) != 0) {
                    return;
                }
                R(0) = 4;
                st16(base, (R(31) + 3530), R(0));
                return;
            }
        }
        R(0) = 4;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    case 0x80A2BFB0u: {
        if (CMPS(R(4), 0) == 0) {
            R(0) = gm_u32(R(3) + 3432);
            if (CMPS(R(0), 0) == 0) {
                BL(0x80A2BFD4u, hle_daEnItem_c__GetWhetherPlayerCanGetPowerupOrNot);
                if (CMPS(R(3), 1) != 0) {
                    return;
                }
                R(0) = 11;
                st16(base, (R(31) + 3530), R(0));
                return;
            }
        }
        R(0) = 11;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    case 0x80A2BFE8u: {
        if (CMPS(R(4), 0) == 0) {
            R(0) = gm_u32(R(3) + 3432);
            if (CMPS(R(0), 0) == 0) {
                BL(0x80A2C00Cu, hle_daEnItem_c__GetWhetherPlayerCanGetPowerupOrNot);
                if (CMPS(R(3), 1) != 0) {
                    return;
                }
                R(0) = 14;
                st16(base, (R(31) + 3530), R(0));
                return;
            }
        }
        R(0) = 14;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    case 0x80A2C020u: {
        R(0) = 2;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    case 0x80A2C02Cu: {
        R(0) = 6;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    case 0x80A2C038u: {
        R(0) = 1;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    case 0x80A2C044u: {
        R(0) = 13;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    case 0x80A2C050u: {
        R(0) = 3;
        st16(base, (R(3) + 3530), R(0));
    }
    case 0x80A2C058u: {
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x80A2C070: not read further (by use): no calls; fields + 3468, + 3530 */
static void ei_2c070(GM_CTX) {
    R(4) = gm_u32(R(3) + 3468);
    R(0) = 0;
    st16(base, (R(3) + 3530), R(0));
    if (CMPU(R(4), 0x9u) == 0) {
        R(0) = 1;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    if (CMPU(R(4), 0xEu) == 0) {
        R(0) = 4;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    if (CMPU(R(4), 0x15u) == 0) {
        R(0) = 11;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    if (CMPU(R(4), 0x11u) == 0) {
        R(0) = 14;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    if (CMPU(R(4), 0x1u) == 0) {
        R(0) = 2;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    if (CMPU(R(4), 0x7u) == 0) {
        R(0) = 6;
        st16(base, (R(3) + 3530), R(0));
        return;
    }
    if (CMPU(R(4), 0x19u) != 0) return;
    R(0) = 13;
    st16(base, (R(3) + 3530), R(0));
}

/* 0x80A2C110: not read further (by use): no calls; fields + 3530 */
static void ei_2c110(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3530));
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 0x6u) != 0) {
            if (CMPU(R(0), 0xDu) != 0) {
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = 1;
}

/* 0x80A2C140: not read further (by use): no calls; fields + 3530 */
static void ei_2c140(GM_CTX) {
    R(4) = ld16(base, (R(3) + 3530));
    if (CMPU(R(4), 0x3u) != 0) {
        R(4) = R(4) + 0x10000u;
        R(0) = R(4) - 15;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x1u) > 0) return;
    }
    R(0) = 0;
    gm_set_u8(R(3) + 877, (uint8_t)R(0));
}

/* 0x80A2C170: daEnItem_c::dtor (vtable 0x80AF1210 + 0x48) */
static void ei_dtor(GM_CTX) {
    I2_FN(0x80A2C170u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 3628;
    BL(0x80A2C1A4u, hle_fn_8016A780);
    NV_R(31, 0x809A0000u);
    R(3) = R(29) + 3228;
    R(4) = R(31) + 12000;
    R(5) = 12;
    R(6) = 10;
    BL(0x80A2C1BCu, __destroy_arr_802DCA98);
    R(3) = R(29) + 3108;
    R(4) = R(31) + 12000;
    R(5) = 12;
    R(6) = 10;
    BL(0x80A2C1D0u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(3) = a_ + 0xABCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A2C1E4u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x994u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A2C200u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A2C214u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x86Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A2C230u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A2C244u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 2112;
    R(4) = -1;
    BL(0x80A2C250u, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x804u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A2C260u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1412;
    R(4) = D_80169D20;
    R(5) = 64;
    R(6) = 10;
    BL(0x80A2C278u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x80A2C284u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80A2C290u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80A2C29Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A2C2ACu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A2C2D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ei_sinit(GM_CTX) {
    I2_FN(0x80A2C2D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 800;
    NV_R(28, EI_PROFILE);
    R(3) = R(28) + 1840;
    NV_R(27, gm_u32(R(28) + 1840));
    R(6) = R(28) + 1852;
    R(5) = R(28) + 1864;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EI_BSS_6608);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 2596;
    R(10) = gm_u32(R(28) + 1852);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1864);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 728, R(27));
    gm_set_u32(sp + 732, R(12));
    gm_set_u32(sp + 736, R(11));
    gm_set_u32(sp + 740, R(10));
    gm_set_u32(sp + 744, R(9));
    gm_set_u32(sp + 748, R(8));
    gm_set_u32(sp + 752, R(7));
    gm_set_u32(sp + 756, R(6));
    gm_set_u32(sp + 760, R(0));
    BL(0x80A2C354u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 752));
    NV_R(30, EI_DATA_1B74);
    R(12) = gm_u32(sp + 756);
    NV_R(31, 0x80A30000u);
    R(11) = gm_u32(sp + 760);
    R(4) = R(31) - 11616;
    R(10) = gm_u32(sp + 740);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
    gm_set_u32(R(29) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C3BCu, __register_global_object_809A2E40);
    R(3) = R(28) + 1876;
    R(6) = R(28) + 1888;
    R(5) = R(28) + 1900;
    NV_R(27, gm_u32(R(28) + 1876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2624;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 1888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1900);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 692, R(27));
    gm_set_u32(sp + 696, R(12));
    gm_set_u32(sp + 700, R(11));
    gm_set_u32(sp + 704, R(10));
    gm_set_u32(sp + 708, R(9));
    gm_set_u32(sp + 712, R(8));
    gm_set_u32(sp + 716, R(7));
    gm_set_u32(sp + 720, R(6));
    gm_set_u32(sp + 724, R(0));
    BL(0x80A2C41Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 724);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
    gm_set_u32(R(29) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C478u, __register_global_object_809A2E40);
    R(3) = R(28) + 1912;
    R(6) = R(28) + 1924;
    R(5) = R(28) + 1936;
    NV_R(27, gm_u32(R(28) + 1912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2656;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 1924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1936);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 656, R(27));
    gm_set_u32(sp + 660, R(12));
    gm_set_u32(sp + 664, R(11));
    gm_set_u32(sp + 668, R(10));
    gm_set_u32(sp + 672, R(9));
    gm_set_u32(sp + 676, R(8));
    gm_set_u32(sp + 680, R(7));
    gm_set_u32(sp + 684, R(6));
    gm_set_u32(sp + 688, R(0));
    BL(0x80A2C4D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 688);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C534u, __register_global_object_809A2E40);
    R(3) = R(28) + 1948;
    R(6) = R(28) + 1960;
    R(5) = R(28) + 1972;
    NV_R(27, gm_u32(R(28) + 1948));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2688;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 1960);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1972);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 620, R(27));
    gm_set_u32(sp + 624, R(12));
    gm_set_u32(sp + 628, R(11));
    gm_set_u32(sp + 632, R(10));
    gm_set_u32(sp + 636, R(9));
    gm_set_u32(sp + 640, R(8));
    gm_set_u32(sp + 644, R(7));
    gm_set_u32(sp + 648, R(6));
    gm_set_u32(sp + 652, R(0));
    BL(0x80A2C594u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 652);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(29) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C5F0u, __register_global_object_809A2E40);
    R(3) = R(28) + 1984;
    R(6) = R(28) + 1996;
    R(5) = R(28) + 2008;
    NV_R(27, gm_u32(R(28) + 1984));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2716;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 1996);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2008);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 584, R(27));
    gm_set_u32(sp + 588, R(12));
    gm_set_u32(sp + 592, R(11));
    gm_set_u32(sp + 596, R(10));
    gm_set_u32(sp + 600, R(9));
    gm_set_u32(sp + 604, R(8));
    gm_set_u32(sp + 608, R(7));
    gm_set_u32(sp + 612, R(6));
    gm_set_u32(sp + 616, R(0));
    BL(0x80A2C650u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 616);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(29) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C6ACu, __register_global_object_809A2E40);
    R(3) = R(28) + 2020;
    R(6) = R(28) + 2032;
    R(5) = R(28) + 2044;
    NV_R(27, gm_u32(R(28) + 2020));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 2032);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2044);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 548, R(27));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x80A2C70Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 580);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(29) + 336, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C768u, __register_global_object_809A2E40);
    R(3) = R(28) + 2056;
    R(6) = R(28) + 2068;
    R(5) = R(28) + 2080;
    NV_R(27, gm_u32(R(28) + 2056));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2780;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 2068);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2080);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 512, R(27));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x80A2C7C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 544);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(29) + 400, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C824u, __register_global_object_809A2E40);
    R(3) = R(28) + 2092;
    R(6) = R(28) + 2104;
    R(5) = R(28) + 2116;
    NV_R(27, gm_u32(R(28) + 2092));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 2104);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2116);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(27));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x80A2C884u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 508);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(29) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C8E0u, __register_global_object_809A2E40);
    R(3) = R(28) + 2128;
    R(6) = R(28) + 2140;
    R(5) = R(28) + 2152;
    NV_R(27, gm_u32(R(28) + 2128));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 2140);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2152);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 440, R(27));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x80A2C940u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 472);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(29) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2C99Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 2164;
    R(6) = R(28) + 2176;
    R(5) = R(28) + 2188;
    NV_R(27, gm_u32(R(28) + 2164));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2884;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 2176);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2188);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 404, R(27));
    gm_set_u32(sp + 408, R(12));
    gm_set_u32(sp + 412, R(11));
    gm_set_u32(sp + 416, R(10));
    gm_set_u32(sp + 420, R(9));
    gm_set_u32(sp + 424, R(8));
    gm_set_u32(sp + 428, R(7));
    gm_set_u32(sp + 432, R(6));
    gm_set_u32(sp + 436, R(0));
    BL(0x80A2C9FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 436);
    R(5) = R(29) + 576;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(29) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CA58u, __register_global_object_809A2E40);
    R(3) = R(28) + 2200;
    R(6) = R(28) + 2212;
    R(5) = R(28) + 2224;
    NV_R(27, gm_u32(R(28) + 2200));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2920;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 656;
    R(10) = gm_u32(R(28) + 2212);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2224);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(27));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x80A2CAB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 656;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 400);
    R(5) = R(29) + 640;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(29) + 656, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CB14u, __register_global_object_809A2E40);
    R(3) = R(28) + 2236;
    R(6) = R(28) + 2248;
    R(5) = R(28) + 2260;
    NV_R(27, gm_u32(R(28) + 2236));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2952;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 720;
    R(10) = gm_u32(R(28) + 2248);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2260);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(27));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x80A2CB74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 720;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 704;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(29) + 720, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CBD0u, __register_global_object_809A2E40);
    R(3) = R(28) + 2272;
    R(6) = R(28) + 2284;
    R(5) = R(28) + 2296;
    NV_R(27, gm_u32(R(28) + 2272));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 784;
    R(10) = gm_u32(R(28) + 2284);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2296);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(27));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80A2CC30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 784;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 768;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 784, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CC8Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 2308;
    R(6) = R(28) + 2320;
    R(5) = R(28) + 2332;
    NV_R(27, gm_u32(R(28) + 2308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 848;
    R(10) = gm_u32(R(28) + 2320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2332);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A2CCECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 848;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 832;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 848, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CD48u, __register_global_object_809A2E40);
    R(3) = R(28) + 2344;
    R(6) = R(28) + 2356;
    R(5) = R(28) + 2368;
    NV_R(27, gm_u32(R(28) + 2344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3056;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 912;
    R(10) = gm_u32(R(28) + 2356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2368);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A2CDA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 912;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 896;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 912, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CE04u, __register_global_object_809A2E40);
    R(3) = R(28) + 2380;
    R(6) = R(28) + 2392;
    R(5) = R(28) + 2404;
    NV_R(27, gm_u32(R(28) + 2380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3100;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 976;
    R(10) = gm_u32(R(28) + 2392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2404);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A2CE64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 976;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 960;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 976, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CEC0u, __register_global_object_809A2E40);
    R(3) = R(28) + 2416;
    R(6) = R(28) + 2428;
    R(5) = R(28) + 2440;
    NV_R(27, gm_u32(R(28) + 2416));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3152;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1040;
    R(10) = gm_u32(R(28) + 2428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2440);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A2CF20u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1040;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 1024;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 1040, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2CF7Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 2452;
    R(6) = R(28) + 2464;
    R(5) = R(28) + 2476;
    NV_R(27, gm_u32(R(28) + 2452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3184;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1104;
    R(10) = gm_u32(R(28) + 2464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2476);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A2CFDCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1104;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 1088;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 1104, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2D038u, __register_global_object_809A2E40);
    R(3) = R(28) + 2488;
    R(6) = R(28) + 2500;
    R(5) = R(28) + 2512;
    NV_R(27, gm_u32(R(28) + 2488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3220;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1168;
    R(10) = gm_u32(R(28) + 2500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2512);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A2D098u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1168;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 1152;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 1168, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2D0F4u, __register_global_object_809A2E40);
    R(3) = R(28) + 2524;
    R(6) = R(28) + 2536;
    R(5) = R(28) + 2548;
    NV_R(27, gm_u32(R(28) + 2524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1232;
    R(10) = gm_u32(R(28) + 2536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 2548);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A2D154u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1232;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 11616;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 1216;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 1232, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2D1B0u, __register_global_object_809A2E40);
    R(5) = R(28) + 2560;
    R(4) = R(28) + 2572;
    R(3) = R(28) + 2584;
    R(11) = gm_u32(R(28) + 2560);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 3292);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 2572);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 2584);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A2D20Cu, hle_fn_3_8A590);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = R(29) + 1292;
    BL(0x80A2D21Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1292;
    NV_R(30, gm_u32(sp + 32));
    NV_R(28, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = EI_DATA_1B40;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A2D300;
    R(9) = gm_u32(sp + 28);
    R(5) = R(29) + 1280;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(28));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 1292, R(6));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x80A2D288u, __register_global_object_809A2E40);
    R(11) = sp + 800;
}

/* 0x80A2D360: not read further (by use): no calls */
static void ei_2d360(GM_CTX) {
    R(3) = D_80358104;
}

/* 0x80A2D650: the profile's build (EN_ITEM_IVY): new daEnItemIvy_c, its constructor inlined (the vtable 0x80AF1BF8) */
static void eii_build(GM_CTX) {
    I2_FN(0x80A2D650u);
    R(3) = 1792;
    BL(0x80A2D670u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A2D680u, hle___ct__5dEn_cFv);
        R(3) = EII_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(4) = EII_MEMBER_VT_1E78;
        gm_set_u32(R(30) + 1316, R(4));
        R(3) = R(30) + 1324;
        gm_set_u32(R(30) + 1320, R(30));
        BL(0x80A2D6A4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1352, R(31));
        R(3) = R(30) + 1356;
        BL(0x80A2D6B4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1420);
        R(3) = R(29);
        BL(0x80A2D6C0u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EII_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1476, R(31));
        R(3) = R(30) + 1492;
        gm_set_u32(R(30) + 1480, R(4));
        gm_set_u32(R(30) + 1484, R(31));
        gm_set_u32(R(30) + 1488, R(31));
        BL(0x80A2D6ECu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1480, R(3));
        R(3) = R(30) + 1524;
        gm_set_u32(R(30) + 1520, R(31));
        BL(0x80A2D704u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x80A2D730: a member (vtable 0x80AF1E78)'s destructor (this, flags; vtable 0x80AF1E78) (by use) */
static void eii_mvt1E78_dtor(GM_CTX) {
    I2_FN(0x80A2D730u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80A2D758u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A2D770: daEnItemIvy_c::create (vtable 0x80AF1BF8 + 0x8) */
static void eii_create(GM_CTX) {
    I2_FN(0x80A2D770u);
    gptr sp = gm_frame_sp;
    NV_R(30, EII_RO_1420);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    gm_set_u32(R(3) + 1768, R(4));
    gm_set_u32(R(3) + 1772, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 176);
        LFS(0, R(30) + 4);
        FS(0, F(1) + F(0));
        STFS(R(3) + 176, 0);
    }
    LFS(0, R(30) + 8);
    NV_R(31, 0);
    STFS(R(3) + 1764, 0);
    st16(base, (R(3) + 256), R(31));
    st16(base, (R(3) + 258), R(31));
    st16(base, (R(3) + 260), R(31));
    R(3) = R(29);
    BL(0x80A2D7E0u, hle_fn_3_8AD40);
    R(0) = gm_u32(R(29) + 1768);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(29) + 1772);
        LFS(0, R(30) + 12);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        gm_set_u32(R(29) + 1776, R(31));
        STFS(R(29) + 1764, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = -32768;
            st16(base, (R(29) + AC_ANGLE_Z), R(0));
        }
        LFS(0, R(30) + 12);
        R(3) = R(29);
        STFS(sp + 24, 0);
        STFS(sp + 32, 0);
        BL(0x80A2D820u, hle_fn_3_8AC00);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EII_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2D83Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u8(R(29) + 910);
        R(3) = R(29);
        R(0) = R(0) & 0xF7u;
        CR0(ctx, R(0));
        R(4) = EII_SID_DEMOWAIT;
        gm_set_u8(R(29) + 910, (uint8_t)R(0));
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2D868u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29);
        BL(0x80A2D870u, hle_fn_3_8AC00);
        LFS(2, R(29) + 1756);
        LFS(1, R(29) + AC_POS_Y);
        LFS(0, R(30) + 12);
        FS(1, F(2) - F(1));
        STFS(sp + 32, 0);
        STFS(sp + 24, 1);
    }
    LFS(0, R(30) + 8);
    R(0) = 0;
    LFS(2, R(30) + 16);
    R(4) = R(29);
    LFS(1, R(30) + 20);
    R(3) = R(29) + 1524;
    STFS(sp + 20, 2);
    R(5) = sp + 20;
    R(8) = sp + 8;
    R(6) = 1;
    STFS(sp + 28, 1);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(7) = gm_u8(R(29) + 911);
    BL(0x80A2D8D4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = 9;
    R(0) = 0xE0000000u;
    gm_set_u32(R(29) + 1728, R(3));
    R(3) = R(29) + 1524;
    gm_set_u32(R(29) + 1732, R(0));
    BL(0x80A2D8ECu, hle_entry__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80A2D910: daEnItemIvy_c::execute (vtable 0x80AF1BF8 + 0x20) */
static void eii_execute(GM_CTX) {
    I2_FN(0x80A2D910u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A2D938u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A2D940u, hle_fn_3_8AC00);
    R(3) = R(31);
    BL(0x80A2D948u, hle_fn_3_8AFD0);
    R(3) = R(31) + 1524;
    BL(0x80A2D950u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A2D970: daEnItemIvy_c::draw (vtable 0x80AF1BF8 + 0x2C) */
static void eii_draw(GM_CTX) {
    I2_FN(0x80A2D970u);
    { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2D98Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A2D9A0: daEnItemIvy_c::doDelete (vtable 0x80AF1BF8 + 0x14) */
static void eii_doDelete(GM_CTX) {
    I2_FN(0x80A2D9A0u);
    R(3) = R(3) + 1524;
    BL(0x80A2D9B4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A2D9D0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1768, + 1772 (by use) */
static void eii_calcModel_d9d0(GM_CTX) {
    I2_FN(0x80A2D9D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, F_1_1428);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    R(7) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    STFS(sp + 40, 3);
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    R(0) = gm_u32(R(3) + 1768);
    STFS(sp + 44, 2);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 48, 1);
    st16(base, sp + 20, R(7));
    st16(base, sp + 22, R(6));
    st16(base, sp + 24, R(5));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1772);
        if (CMPU(R(0), 0x3u) == 0) {
            FS(0, F(2) + F(0));
            STFS(sp + 44, 0);
        } else {
            FS(0, F(2) - F(0));
            STFS(sp + 44, 0);
        }
    }
    LFS(3, sp + 48);
    R(3) = R(3) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A2DA68u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A2DA7Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A2DA90u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A2DAA4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1356;
    R(4) = R(31) + 124;
    BL(0x80A2DAB0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1356;
    R(4) = sp + 28;
    BL(0x80A2DABCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1356;
    R(4) = 0;
    BL(0x80A2DAC8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1356;
    R(5) = sp + 56;
    R(4) = 29;
    BL(0x80A2DAD8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 100);
    LFS(1, sp + 84);
    LFS(0, sp + 68);
    STFS(R(31) + 1752, 0);
    STFS(R(31) + 1756, 1);
    STFS(R(31) + 1760, 2);
}

/* 0x80A2DB10: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1768 (by use) */
static void eii_createModel_db10(GM_CTX) {
    I2_FN(0x80A2DB10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, EII_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1324;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A2DB54u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 36;
    R(3) = R(3) + 4;
    BL(0x80A2DB6Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1352, R(3));
    R(3) = R(28) + 1352;
    R(4) = R(29) + 36;
    BL(0x80A2DB7Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1356;
    R(4) = sp + 32;
    R(5) = R(28) + 1324;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A2DBA0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1356;
    BL(0x80A2DBA8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(28) + 1768);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(28) + 1356;
        R(4) = R(28) + 1316;
        BL(0x80A2DBC0u, hle_fn_8016A000);
        R(3) = R(28) + 1352;
        R(4) = R(29) + 48;
        BL(0x80A2DBCCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        NV_R(31, R(3));
        R(3) = R(28) + 1420;
        R(4) = sp + 28;
        gm_set_u32(sp + 28, R(30));
        R(5) = sp + 24;
        R(6) = R(28) + 1324;
        R(7) = 0;
        BL(0x80A2DBF0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 44, R(31));
        R(3) = R(28) + 1420;
        R(4) = R(28) + 1356;
        R(5) = sp + 44;
        R(6) = 1;
        BL(0x80A2DC08u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80AD0000u;
        R(3) = R(28) + 1356;
        LFS(1, F_1_1428);
        R(4) = R(28) + 1420;
        BL(0x80A2DC1Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    } else {
        R(3) = R(28) + 1352;
        R(4) = R(29) + 56;
        BL(0x80A2DC2Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(31, R(3));
        R(3) = R(28) + 1420;
        R(4) = sp + 20;
        gm_set_u32(sp + 20, R(30));
        R(5) = sp + 16;
        R(6) = R(28) + 1324;
        R(7) = 0;
        BL(0x80A2DC50u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 40, R(31));
        R(3) = R(28) + 1420;
        R(4) = R(28) + 1356;
        R(5) = sp + 40;
        R(6) = 0;
        BL(0x80A2DC68u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80AD0000u;
        R(3) = R(28) + 1356;
        LFS(1, F_1_1428);
        R(4) = R(28) + 1420;
        BL(0x80A2DC7Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    }
    R(3) = R(28) + 1352;
    R(4) = R(29) + 48;
    BL(0x80A2DC88u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1480;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 1324;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A2DCB0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(31));
    R(3) = R(28) + 1480;
    R(4) = R(28) + 1356;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A2DCCCu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1356;
    LFS(1, F_1_1428);
    R(4) = R(28) + 1480;
    BL(0x80A2DCE0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1324;
    BL(0x80A2DCE8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A2DD10: a member's virtual (its vtable 0x80AF1E78 + 0xC) (by use) */
static void eii_mvt1E78_C(GM_CTX) {
    I2_FN(0x80A2DD10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80A2DD34u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EII_DATA_1BE8;
    BL(0x80A2DD58u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(30) + 4);
        R(3) = R(31);
        R(4) = sp + 8;
        LFS(0, R(5) + 1764);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x80A2DD80u, fn_80241A00);
    }
}

/* 0x80A2DDA0: not read further (by use): calls fn_8007FD10, fn_8007FD10; fields + 176, + 1756, + 1768, + 1772 */
static void eii_2dda0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1768);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 1772);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(2, R(3) + 1756);
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 176);
        LFS(0, F_0_142C);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if ((!CR_BIT(ctx, 0))) return;
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(3) = R(3) + 1524;
        hle_fn_8007FD10(ctx, base); return;
    }
    LFS(2, R(3) + 1756);
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 176);
    LFS(0, F_0_142C);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    R(3) = R(3) + 1524;
    hle_fn_8007FD10(ctx, base); return;
}

/* 0x80A2DE04: (empty; no StateID or vtable here refers to it) (by use) */
static void eii_noop_2de04(GM_CTX) {
    return;
}

/* 0x80A2DE10: not read further (by use): calls fn_8008E770, getUnitType__5dBc_cFffUc, getUnitKind__5dBc_cFffUc; fields + 172, + 180, + 841, + 911, + 1756 */
static void eii_2de10(GM_CTX) {
    I2_FN(0x80A2DE10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(30, 0);
    NV_R(29, R(3));
    LFS(0, R(3) + 1756);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(0) + F(1));
    STFS(sp + 8, 2);
    R(4) = gm_u32(R(4) - 24120);
    STFS(sp + 12, 0);
    R(5) = gm_u32(R(5) - 24936);
    STFS(sp + 16, 3);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(4) = R(5) + R(0);
    R(0) = gm_u32(R(4) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
    }
    NV_R(31, gm_u8(R(3) + 841));
    R(3) = R(4);
    R(4) = sp + 8;
    BL(0x80A2DE8Cu, hle_fn_8008E770);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), R(31)) != 0) {
        NV_R(30, 1);
        R(3) = R(30);
        return;
    }
    LFS(1, sp + 8);
    R(3) = 0;
    LFS(2, sp + 12);
    BL(0x80A2DEB0u, hle_getUnitType__5dBc_cFffUc);
    NV_R(31, R(3));
    LFS(1, sp + 8);
    LFS(2, sp + 12);
    R(3) = gm_u8(R(29) + 911);
    BL(0x80A2DEC4u, hle_getUnitKind__5dBc_cFffUc);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(0) = R(3) & 0xFFu;
    int skip_24 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 0) == 0) {
            skip_24 = 1;
        }
        if (!skip_24) {
            NV_R(30, 1);
            skip_24 = 1;
        }
    }
    if (!skip_24) {
        NV_R(30, 1);
    }
    if (CMPU(R(0), 0x23u) == 0) {
        NV_R(30, 1);
    }
    R(3) = R(30);
}

/* 0x80A2DF10: not read further (by use): calls eii_2de10; fields + 176, + 1756, + 1772 */
static void eii_2df10(GM_CTX) {
    I2_FN(0x80A2DF10u);
    R(4) = 0;
    NV_R(31, EII_RO_1420);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1772);
    LFS(1, R(3) + 1756);
    LFS(0, R(3) + AC_POS_Y);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    R(3) = 0;
    FS(1, F(1) - F(0));
    int skip_25 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 16);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_25 = 1;
        }
        if (!skip_25) {
            R(4) = 1;
            skip_25 = 1;
        }
    }
    if (!skip_25) {
        LFS(0, R(31) + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        if (CMPU(R(0), 0x3u) == 0) {
            LFS(1, R(31) + 24);
            R(3) = R(30);
            BL(0x80A2DF90u, hle_fn_3_8B040);
        } else {
            LFS(1, R(31) + 28);
            R(3) = R(30);
            BL(0x80A2DFA0u, hle_fn_3_8B040);
        }
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(30) + 1776, R(0));
        }
        LFS(1, R(31) + 12);
        R(3) = R(30);
        BL(0x80A2DFBCu, hle_fn_3_8B040);
    }
}

/* 0x80A2DFE0: not read further (by use): no calls; fields + 1764, + 1776 */
static void eii_2dfe0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1776);
    R(4) = EII_RO_1420;
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(3) + 1764);
        LFS(1, R(4) + 32);
        LFS(0, R(4) + 8);
        FS(1, F(2) + F(1));
        STFS(R(3) + 1764, 1);
        if (!wm_fge(GM_PASS, 1, 0)) return;
        STFS(R(3) + 1764, 0);
        return;
    }
    LFS(2, R(3) + 1764);
    LFS(1, R(4) + 32);
    LFS(0, R(4) + 12);
    FS(1, F(2) - F(1));
    STFS(R(3) + 1764, 1);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    STFS(R(3) + 1764, 0);
}

/* 0x80A2E050: daEnItemIvy_c::initializeState_Move (its StateID's, sinit) */
static void eii_initializeState_Move(GM_CTX) {
    I2_FN(0x80A2E050u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x80A2E07Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 635;
    R(6) = 0;
    BL(0x80A2E090u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = 1;
    R(0) = 16;
    gm_set_u32(R(30) + 1780, R(3));
    gm_set_u32(R(30) + 1784, R(0));
}

/* 0x80A2E0C0: daEnItemIvy_c::finalizeState_Move (its StateID's, sinit) */
static void eii_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80A2E0D0: daEnItemIvy_c::executeState_Move (its StateID's, sinit) */
static void eii_executeState_Move(GM_CTX) {
    I2_FN(0x80A2E0D0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1784);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1784, R(0));
    }
    { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2E108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1480);
    R(3) = R(31) + 1480;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2E11Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A2E124u, hle_fn_3_8B210);
    R(0) = gm_u32(R(31) + 1784);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A2E138u, hle_fn_3_8B140);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1780);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EII_SID_WAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A2E168u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 1780, R(0));
        }
    }
}

/* 0x80A2E190: daEnItemIvy_c::initializeState_Wait (its StateID's, sinit) */
static void eii_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80A2E1A0: daEnItemIvy_c::finalizeState_Wait (its StateID's, sinit) */
static void eii_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A2E1B0: daEnItemIvy_c::executeState_Wait (its StateID's, sinit) */
static void eii_executeState_Wait(GM_CTX) {
    I2_FN(0x80A2E1B0u);
    NV_R(31, R(3));
    BL(0x80A2E1C8u, hle_fn_3_8B210);
    R(3) = R(31) + 1420;
    BL(0x80A2E1D0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    BL(0x80A2E1D4u, __cvt_fp2unsigned_802DCC4C);
    R(0) = R(3) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1356);
        R(3) = R(31) + 1356;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2E1F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1480);
    R(3) = R(31) + 1480;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2E204u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A2E220: daEnItemIvy_c::initializeState_DemoWait (its StateID's, sinit) */
static void eii_initializeState_DemoWait(GM_CTX) {
    return;
}

/* 0x80A2E230: daEnItemIvy_c::finalizeState_DemoWait (its StateID's, sinit) */
static void eii_finalizeState_DemoWait(GM_CTX) {
    return;
}

/* 0x80A2E240: daEnItemIvy_c::executeState_DemoWait (its StateID's, sinit) */
static void eii_executeState_DemoWait(GM_CTX) {
    I2_FN(0x80A2E240u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1356);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1356;
    { ctx->lr = 0x80A2E268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1480);
    R(3) = R(31) + 1480;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2E27Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A2E290: daEnItemIvy_c::dtor (vtable 0x80AF1BF8 + 0x48) */
static void eii_dtor(GM_CTX) {
    I2_FN(0x80A2E290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1524;
        BL(0x80A2E2C0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1480;
        R(4) = -1;
        BL(0x80A2E2CCu, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x58Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A2E2DCu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1356;
        R(4) = -1;
        BL(0x80A2E2E8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1324;
        R(4) = -1;
        BL(0x80A2E2F4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A2E300u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A2E310u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A2E330: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eii_sinit(GM_CTX) {
    I2_FN(0x80A2E330u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, EII_PROFILE);
    R(3) = R(29) + 792;
    NV_R(27, gm_u32(R(29) + 792));
    R(6) = R(29) + 804;
    R(5) = R(29) + 816;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EII_BSS_6B48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 900;
    R(10) = gm_u32(R(29) + 804);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 816);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A2E3B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, EII_DATA_1F88);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A30000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 6736;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2E41Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 828;
    R(6) = R(29) + 840;
    R(5) = R(29) + 852;
    NV_R(27, gm_u32(R(29) + 828));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 928;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 840);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 852);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A2E47Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 6736;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2E4D8u, __register_global_object_809A2E40);
    R(3) = R(29) + 864;
    R(6) = R(29) + 876;
    R(5) = R(29) + 888;
    NV_R(27, gm_u32(R(29) + 864));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 876);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 888);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A2E538u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 6736;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A2E594u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x80A2E730: the profile's build (EN_IWAO): new daEnIwao_c, its constructor inlined (the vtable 0x80AF1FD0) */
static void en_build(GM_CTX) {
    I2_FN(0x80A2E730u);
    R(3) = 1320;
    BL(0x80A2E748u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A2E758u, hle___ct__5dEn_cFv);
        R(3) = EN_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80A2E780: daEnIwao_c::create (vtable 0x80AF1FD0 + 0x8) */
static void en_create(GM_CTX) {
    I2_FN(0x80A2E780u);
    BL(0x80A2E790u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80A2E7B0: daEnIwao_c::execute (vtable 0x80AF1FD0 + 0x20) */
static void en_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80A2E7C0: daEnIwao_c::draw (vtable 0x80AF1FD0 + 0x2C) */
static void en_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A2E7D0: daEnIwao_c::deleteReady (vtable 0x80AF1FD0 + 0x38) */
static void en_deleteReady(GM_CTX) {
    return;
}

/* 0x80A2E7E0: daEnIwao_c::doDelete (vtable 0x80AF1FD0 + 0x14) */
static void en_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A2E7F0: daEnIwao_c::dtor (vtable 0x80AF1FD0 + 0x48) */
static void en_dtor(GM_CTX) {
    I2_FN(0x80A2E7F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A2E81Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A2E82Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A2E850: the profile's build (EN_JELLY_FISH): new daEnJellyFish_c, its constructor inlined (the vtable 0x80AF2370) */
static void ejf_build(GM_CTX) {
    I2_FN(0x80A2E850u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2256;
    BL(0x80A2E86Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A2E87Cu, hle___ct__5dEn_cFv);
        R(3) = R(27) + 1316;
        R(4) = EJF_VTABLE;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x80A2E890u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1344, R(28));
        R(3) = R(27) + 1348;
        BL(0x80A2E8A0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(26, R(27) + 1412);
        R(3) = R(26);
        BL(0x80A2E8ACu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = EJF_DATA_5DC0;
        gm_set_u32(R(26) + 0, R(3));
        NV_R(29, D_803295D8);
        gm_set_u32(R(27) + 1468, R(29));
        R(3) = R(27) + 1480;
        gm_set_u32(R(27) + 1472, R(28));
        gm_set_u32(R(27) + 1476, R(28));
        BL(0x80A2E8D4u, hle___ct__12mAllocator_cFv);
        R(3) = R(27) + 1528;
        NV_R(30, D_80329518);
        gm_set_u32(R(27) + 1468, R(30));
        gm_set_u32(R(27) + 1508, R(28));
        gm_set_u32(R(27) + 1512, R(28));
        gm_set_u32(R(27) + 1516, R(29));
        gm_set_u32(R(27) + 1520, R(28));
        gm_set_u32(R(27) + 1524, R(28));
        BL(0x80A2E8FCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(27) + 1516, R(3));
        R(3) = R(27) + 1580;
        gm_set_u32(R(27) + 1556, R(28));
        gm_set_u32(R(27) + 1564, R(28));
        gm_set_u32(R(27) + 1568, R(29));
        gm_set_u32(R(27) + 1572, R(28));
        gm_set_u32(R(27) + 1576, R(28));
        BL(0x80A2E924u, hle___ct__12mAllocator_cFv);
        NV_R(26, R(27) + 1704);
        NV_R(31, D_80329578);
        gm_set_u32(R(27) + 1568, R(31));
        R(3) = R(26);
        gm_set_u32(R(27) + 1608, R(28));
        gm_set_u32(R(27) + 1612, R(28));
        gm_set_u32(R(27) + 1664, R(28));
        BL(0x80A2E948u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(26) + 28, R(28));
        R(3) = R(26) + 32;
        BL(0x80A2E954u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(26) + 96;
        BL(0x80A2E95Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(26) + 160;
        BL(0x80A2E964u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(26) + 224, R(28));
        R(3) = R(26) + 240;
        gm_set_u32(R(26) + 228, R(29));
        gm_set_u32(R(26) + 232, R(28));
        gm_set_u32(R(26) + 236, R(28));
        BL(0x80A2E97Cu, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(26) + 228, R(31));
        R(3) = R(26) + 284;
        gm_set_u32(R(26) + 268, R(28));
        gm_set_u32(R(26) + 272, R(29));
        gm_set_u32(R(26) + 276, R(28));
        gm_set_u32(R(26) + 280, R(28));
        BL(0x80A2E998u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(26) + 272, R(31));
        R(3) = R(26) + 328;
        gm_set_u32(R(26) + 312, R(28));
        gm_set_u32(R(26) + 316, R(29));
        gm_set_u32(R(26) + 320, R(28));
        gm_set_u32(R(26) + 324, R(28));
        BL(0x80A2E9B4u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(26) + 316, R(30));
        R(3) = R(27) + 2112;
        gm_set_u32(R(26) + 356, R(28));
        BL(0x80A2E9C4u, hle_fn_8016A740);
        R(3) = 0x80AD0000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(27) + 2140, R(4));
        LFS(0, F_0_1448);
        STFS(R(27) + 2156, 0);
        gm_set_u32(R(27) + 2160, R(28));
        gm_set_u32(R(27) + 2164, R(28));
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x80A2EA00: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_8016A2A0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii ..; fields + 160, + 224 (by use) */
static void ejf_createModel_ea00(GM_CTX) {
    I2_FN(0x80A2EA00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(5) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    NV_R(26, EJF_PROFILE);
    NV_R(24, R(3));
    NV_R(25, R(4));
    R(5) = R(26) + 12;
    R(4) = R(26) + 32;
    R(3) = R(6) + 4;
    BL(0x80A2EA3Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(24) + 28, R(3));
    R(3) = R(24) + 28;
    R(4) = R(26) + 40;
    BL(0x80A2EA4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(29, R(3));
    R(5) = R(25);
    R(3) = R(24) + 32;
    R(4) = sp + 40;
    R(6) = 804;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A2EA70u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(24) + 28;
    R(4) = R(26) + 60;
    BL(0x80A2EA7Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(27, R(3));
    R(5) = R(25);
    R(3) = R(24) + FB_VTABLE;
    R(4) = sp + 36;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A2EAA0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(24) + 28;
    R(4) = R(26) + 84;
    BL(0x80A2EAACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(28, R(3));
    R(5) = R(25);
    R(3) = R(24) + 160;
    R(4) = sp + 32;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A2EAD0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(24) + 32;
    R(4) = -1;
    R(5) = 136;
    BL(0x80A2EAE0u, hle_fn_8016A2A0);
    R(3) = R(24) + 28;
    R(4) = R(26) + 40;
    BL(0x80A2EAECu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(24) + AC_SCALE_Y, R(3));
    R(6) = R(25);
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(24) + AC_SCALE_Z;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 28, R(29));
    BL(0x80A2EB14u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(24) + AC_SCALE_Y);
    R(3) = R(24) + AC_SCALE_Z;
    gm_set_u32(sp + 52, R(0));
    R(4) = R(24) + 32;
    R(5) = sp + 52;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A2EB34u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(29, 0x80AD0000u);
    R(3) = R(24) + 32;
    LFS(1, F_1_1460);
    R(4) = R(24) + AC_SCALE_Z;
    BL(0x80A2EB48u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(30, 0x80AD0000u);
    R(3) = R(24) + AC_SCALE_Z;
    LFS(1, F_0_1448);
    R(4) = 0;
    BL(0x80A2EB5Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(24) + 28;
    R(4) = R(26) + 84;
    BL(0x80A2EB68u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(6) = R(25);
    R(3) = R(24) + 316;
    gm_set_u32(sp + 20, R(28));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A2EB90u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 48, R(31));
    R(3) = R(24) + 316;
    R(4) = R(24) + 160;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A2EBACu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    LFS(1, R(29) + 5216);
    R(3) = R(24) + 316;
    R(4) = 0;
    BL(0x80A2EBBCu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(12) = gm_u32(R(24) + 160);
    R(3) = R(24) + 160;
    R(4) = R(24) + 316;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2EBD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(24) + 28;
    R(4) = R(26) + 104;
    BL(0x80A2EBE0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(6) = R(25);
    R(3) = R(24) + AC_MAX_SPEED_F;
    gm_set_u32(sp + 12, R(27));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(7) = 0;
    R(8) = 2;
    BL(0x80A2EC08u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 44, R(31));
    R(3) = R(24) + AC_MAX_SPEED_F;
    R(4) = R(24) + FB_VTABLE;
    R(5) = sp + 44;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A2EC24u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(30) + 5192);
    R(3) = R(24) + AC_MAX_SPEED_F;
    R(4) = 0;
    BL(0x80A2EC34u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(24) + 28;
    R(4) = R(26) + 132;
    BL(0x80A2EC40u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    LFS(1, R(29) + 5216);
    R(3) = R(24) + FB_VTABLE;
    R(4) = R(24) + AC_MAX_SPEED_F;
    BL(0x80A2EC50u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(24);
    BL(0x80A2EC58u, hle_fn_3_8C0D0);
    R(3) = 255;
    R(0) = 1;
    gm_set_u32(R(24) + 400, R(3));
    R(11) = sp + 96;
    gm_set_u8(R(24) + 404, (uint8_t)R(0));
}

/* 0x80A2EC80: not read further (by use): calls setFrameForEntry__Q23m3d11anmTexSrt_cFfi; fields + 228, + 272, + 316, + 384 */
static void ejf_2ec80(GM_CTX) {
    I2_FN(0x80A2EC80u);
    R(4) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + 384);
    R(3) = R(3) + AC_SCALE_Z;
    BL(0x80A2ECA4u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) + 384);
    R(3) = R(31) + AC_MAX_SPEED_F;
    R(4) = 0;
    BL(0x80A2ECB4u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(12) = gm_u32(R(31) + AC_SCALE_Z);
    R(3) = R(31) + AC_SCALE_Z;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2ECC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + AC_MAX_SPEED_F);
    R(3) = R(31) + AC_MAX_SPEED_F;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2ECDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 316);
    R(3) = R(31) + 316;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2ECF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A2ED10: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 360, + 364, + 368, + 372, + 376, + 380 (by use) */
static void ejf_calcModel_ed10(GM_CTX) {
    I2_FN(0x80A2ED10u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = 1;
    NV_R(30, R(3));
    LFS(0, R(3) + 368);
    LFS(1, R(3) + 364);
    LFS(2, R(3) + 360);
    R(3) = sp + 44;
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    BL(0x80A2ED50u, hle_fn_80064AF0);
    LFS(3, sp + 52);
    R(3) = sp + 104;
    LFS(2, sp + 48);
    LFS(1, sp + 44);
    BL(0x80A2ED64u, PSMTXTrans_801C0BD0);
    LFS(3, R(30) + 380);
    R(3) = sp + 56;
    LFS(2, R(30) + 376);
    LFS(1, R(30) + 372);
    BL(0x80A2ED78u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 32;
    R(4) = sp + 104;
    BL(0x80A2ED84u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + FB_VTABLE;
    R(4) = sp + 104;
    BL(0x80A2ED90u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 160;
    R(4) = sp + 56;
    BL(0x80A2ED9Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 32;
    LFS(0, F_1_1460);
    R(4) = sp + 32;
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    STFS(sp + 40, 0);
    BL(0x80A2EDBCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    LFS(0, R(31) + 5216);
    R(3) = R(30) + FB_VTABLE;
    STFS(sp + 20, 0);
    R(4) = sp + 20;
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    BL(0x80A2EDD8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    LFS(0, R(31) + 5216);
    R(3) = R(30) + 160;
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80A2EDF4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 32;
    R(4) = 0;
    BL(0x80A2EE00u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + FB_VTABLE;
    R(4) = 0;
    BL(0x80A2EE0Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 160;
    R(4) = 0;
    BL(0x80A2EE18u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A2EE30: not read further (by use): no calls; fields + 96, + 160, + 404 */
static void ejf_2ee30(GM_CTX) {
    I2_FN(0x80A2EE30u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 404);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 32; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2EE60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31) + FB_VTABLE;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2EE74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 160);
        R(3) = R(31) + 160;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2EE88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A2EEA0: not read further (by use): calls setFrameForEntry__Q23m3d11anmTexSrt_cFfi; fields + 384 */
static void ejf_2eea0(GM_CTX) {
    I2_FN(0x80A2EEA0u);
    R(4) = 0x80AD0000u;
    LFS(1, F_0_1448);
    R(4) = 0;
    NV_R(31, R(3));
    STFS(R(3) + 384, 1);
    R(3) = R(3) + AC_SCALE_Z;
    BL(0x80A2EECCu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) + 384);
    R(3) = R(31) + AC_MAX_SPEED_F;
    R(4) = 0;
    BL(0x80A2EEDCu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x80A2EEF0: not read further (by use): calls fn_8000D500, fn_801685E0; fields + 400 */
static void ejf_2eef0(GM_CTX) {
    I2_FN(0x80A2EEF0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = 1;
    NV_R(31, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 32;
    BL(0x80A2EF18u, hle_fn_8000D500);
    R(3) = gm_u32(R(31) + 400);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFD8u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 400, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(31) + 400, R(0));
        gm_set_u8(R(31) + 404, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(31) + 400);
    R(3) = R(31) + 32;
    gm_set_u8(sp + 15, (uint8_t)R(0));
    R(6) = sp + 8;
    R(4) = 0;
    R(5) = 1;
    R(0) = gm_u32(sp + 12);
    R(7) = 0;
    gm_set_u32(sp + 8, R(0));
    BL(0x80A2EF5Cu, hle_fn_801685E0);
}

/* 0x80A2EF70: not read further (by use): calls fn_8000D500, fn_801685E0; fields + 400 */
static void ejf_2ef70(GM_CTX) {
    I2_FN(0x80A2EF70u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = 1;
    NV_R(31, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 32;
    BL(0x80A2EF98u, hle_fn_8000D500);
    R(3) = gm_u32(R(31) + 400);
    R(0) = R(3) - 20;
    gm_set_u32(R(31) + 400, R(0));
    if (CMPS(R(0), 100) < 0) {
        R(0) = 100;
        gm_set_u32(R(31) + 400, R(0));
    }
    R(0) = gm_u32(R(31) + 400);
    R(3) = R(31) + 32;
    gm_set_u8(sp + 15, (uint8_t)R(0));
    R(6) = sp + 8;
    R(4) = 0;
    R(5) = 1;
    R(0) = gm_u32(sp + 12);
    R(7) = 0;
    gm_set_u32(sp + 8, R(0));
    BL(0x80A2EFDCu, hle_fn_801685E0);
}

/* 0x80A2EFF0: not read further (by use): no calls; fields + 384, + 388, + 392, + 396 */
static void ejf_2eff0(GM_CTX) {
    LFS(2, R(3) + 392);
    R(4) = EJF_RO_1448;
    LFS(0, R(4) + 0);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(3) + 384);
        LFS(0, R(3) + 388);
        FS(1, F(1) + F(2));
        STFS(R(3) + 384, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 384, 0);
            return;
        }
        LFS(1, R(3) + 396);
        { uint32_t ea_ = (R(4) + 32); FU(0) = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        STFS(R(3) + 392, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if ((!CR_BIT(ctx, 0))) return;
        LFS(0, R(4) + 40);
        STFS(R(3) + 392, 0);
        return;
    }
    LFS(1, R(3) + 384);
    LFS(0, R(3) + 388);
    FS(1, F(1) + F(2));
    STFS(R(3) + 384, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 384, 0);
        return;
    }
    LFS(1, R(3) + 396);
    LFS(0, R(4) + 44);
    FS(1, F(2) * F(1));
    STFS(R(3) + 392, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 392, 0);
}

/* 0x80A2F090: not read further (by use): no calls */
static void ejf_2f090(GM_CTX) {
    STFS(R(3) + 388, 1);
    STFS(R(3) + 392, 2);
    STFS(R(3) + 396, 3);
}

/* 0x80A2F0A0: daEnJellyFish_c::create (vtable 0x80AF2370 + 0x8) */
static void ejf_create(GM_CTX) {
    I2_FN(0x80A2F0A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EJF_RO_1448);
    NV_R(30, R(3));
    BL(0x80A2F0C4u, hle_fn_3_8C460);
    LFS(0, R(31) + 24);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(30) + AC_POS_X;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80A2F0E0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, R(31) + 0);
    R(4) = R(30);
    LFS(2, R(31) + 84);
    R(5) = R(31) + 48;
    LFS(0, R(31) + 88);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30) + 328;
    STFS(R(30) + AC_POS_Z, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    BL(0x80A2F110u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A2F118u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + FB_PARAM);
    LFS(6, R(31) + 0);
    LFS(5, R(31) + 92);
    R(0) = R(0) & 0x3u;
    CR0(ctx, R(0));
    LFS(4, R(31) + 96);
    LFS(3, R(31) + 100);
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + 800, 6);
    STFS(R(30) + 804, 5);
    STFS(R(30) + 792, 4);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 1668, 2);
    STFS(R(30) + 1672, 1);
    STFS(R(30) + 1676, 0);
    int skip_26 = 0;
    int skip_27 = 0;
    int skip_28 = 0;
    int skip_29 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x1u) == 0) {
            skip_26 = 1;
        }
        if (!skip_26) {
            if (CMPU(R(0), 0x2u) == 0) {
                skip_27 = 1;
            }
            if (!skip_27) {
                if (CMPU(R(0), 0x3u) == 0) {
                    skip_28 = 1;
                }
                if (!skip_28) skip_29 = 1;
            }
        }
    }
    int skip_30 = 0;
    if (!skip_29) {
        if (!skip_28) {
            if (!skip_27) {
                if (!skip_26) {
                    R(0) = 6;
                    skip_30 = 1;
                }
                if (!skip_30) {
                    R(0) = 8;
                    skip_30 = 1;
                }
            }
            if (!skip_30) {
                R(0) = 10;
                skip_30 = 1;
            }
        }
        if (!skip_30) {
            R(0) = 12;
            skip_30 = 1;
        }
    }
    if (!skip_30) {
        R(0) = 6;
    }
    R(0) = R(0) ^ 0x80000000u;
    R(3) = 0x43300000u;
    gm_set_u32(sp + 12, R(0));
    R(4) = 0;
    { uint32_t ea_ = (R(31) + 120); FU(3) = ld64(base, ea_); }
    R(0) = 2;
    gm_set_u32(sp + 8, R(3));
    R(3) = 200;
    LFS(0, R(31) + 108);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(1, R(31) + 104);
    FS(2, F(2) - F(3));
    STFS(R(30) + 2168, 0);
    gm_set_u8(R(30) + 2206, (uint8_t)R(4));
    FS(0, F(1) * F(2));
    gm_set_u32(R(30) + 2208, R(0));
    STFS(R(30) + 2176, 0);
    BL(0x80A2F1E4u, fn_800B2ED0);
    LFS(0, R(31) + 112);
    R(0) = 1;
    gm_set_u32(R(30) + 2236, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 2240, (uint8_t)R(0));
    R(4) = EJF_SID_WAIT;
    STFS(R(30) + 2244, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F214u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A2F230: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1564, + 2140 (by use) */
static void ejf_createModel_f230(GM_CTX) {
    I2_FN(0x80A2F230u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EJF_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A2F274u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x80A2F28Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(31) + 32;
    BL(0x80A2F29Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 48, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 48;
    R(5) = R(28) + 1316;
    R(6) = 39;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A2F2C0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A2F2C8u, hle_sub_80064BD0);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 160;
    BL(0x80A2F2D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 36;
    R(5) = sp + 32;
    gm_set_u32(sp + 36, R(29));
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A2F2F4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 168;
    BL(0x80A2F300u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1512, R(3));
    R(4) = sp + 28;
    R(5) = sp + 24;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(28) + 1516;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 28, R(29));
    BL(0x80A2F328u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    NV_R(30, 0x80AD0000u);
    R(3) = R(28) + 1516;
    LFS(1, F_0_1448);
    R(4) = 0;
    BL(0x80A2F33Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(30) + 5192);
    R(3) = R(28) + 1516;
    R(4) = 0;
    BL(0x80A2F34Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1516;
    R(4) = 0;
    R(5) = 0;
    BL(0x80A2F35Cu, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, R(30) + 5192);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1516;
    BL(0x80A2F36Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(0, R(30) + 5192);
    R(3) = R(28) + 1344;
    STFS(R(28) + 1560, 0);
    R(4) = R(31) + 32;
    BL(0x80A2F380u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1564, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1568;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(29));
    BL(0x80A2F3A8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1564);
    R(3) = R(28) + 1568;
    gm_set_u32(sp + 44, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 44;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A2F3C8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1348;
    LFS(1, F_1_1460);
    R(4) = R(28) + 1568;
    BL(0x80A2F3DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 180;
    BL(0x80A2F3E8u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1468;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A2F410u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F428u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 40, R(31));
    R(3) = R(28) + 1468;
    R(4) = R(28) + 1348;
    R(5) = sp + 40;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A2F444u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    LFS(1, R(30) + 5192);
    R(3) = R(28) + 1468;
    R(4) = 0;
    BL(0x80A2F454u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(1, R(30) + 5192);
    R(3) = R(28) + 1468;
    R(4) = 0;
    BL(0x80A2F464u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + 1704;
    R(4) = R(28) + 1316;
    BL(0x80A2F470u, hle_fn_3_8BC30);
    R(3) = R(28) + 1316;
    BL(0x80A2F478u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(12) = gm_u32(R(28) + 2140);
    R(3) = R(28) + 2140;
    R(4) = R(28) + 2112;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F494u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 2112;
    BL(0x80A2F49Cu, hle_fn_8016A8E0);
}

/* 0x80A2F4C0: daEnJellyFish_c::execute (vtable 0x80AF2370 + 0x20) */
static void ejf_execute(GM_CTX) {
    I2_FN(0x80A2F4C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, EJF_RO_1448);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A2F4F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + AC_POS_Y);
    R(3) = R(29) + 2140;
    LFS(0, R(30) + 8);
    LFS(2, R(29) + AC_POS_Z);
    FS(1, F(1) + F(0));
    LFS(0, R(29) + 2244);
    LFS(3, R(29) + AC_POS_Y);
    LFS(4, R(29) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(5, R(29) + AC_POS_Z);
    LFS(0, R(29) + AC_POS_X);
    LFS(6, R(29) + 2168);
    STFS(R(29) + 2076, 4);
    STFS(R(29) + 2080, 3);
    STFS(R(29) + 2084, 2);
    STFS(R(29) + 2064, 0);
    STFS(R(29) + 2068, 1);
    STFS(R(29) + 2072, 5);
    STFS(R(29) + 2144, 4);
    STFS(R(29) + 2148, 3);
    STFS(R(29) + 2152, 2);
    STFS(R(29) + 2156, 6);
    R(12) = gm_u32(R(29) + 2140);
    STFS(sp + 12, 4);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F56Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 916);
    R(3) = R(29) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F580u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EJF_SID_ICE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F598u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80A2F5B0u, hle_fn_3_8E0A0);
        R(3) = R(29);
        BL(0x80A2F5B8u, hle_fn_3_8DE00);
        BL(0x80A2F5BCu, fn_8006A1F0);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 2206);
            if (CMPS(R(0), 0) == 0) {
                NV_R(31, 1);
                gm_set_u8(R(29) + 2206, (uint8_t)R(31));
                R(3) = R(29) + 1344;
                R(4) = EJF_DATA_2304;
                BL(0x80A2F5E8u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 8, R(3));
                R(3) = R(29) + 1468;
                R(4) = R(29) + 1348;
                R(5) = sp + 8;
                R(6) = 0;
                R(7) = 1;
                BL(0x80A2F604u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
                LFS(1, R(30) + 24);
                R(3) = R(29) + 1468;
                R(4) = 0;
                BL(0x80A2F614u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                R(12) = gm_u32(R(29) + 1348);
                R(3) = R(29) + 1348;
                R(4) = R(29) + 1468;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A2F62Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u8(R(29) + 2172, (uint8_t)R(31));
            }
        }
        R(0) = gm_u8(R(29) + 2240);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29);
            BL(0x80A2F644u, hle_fn_3_8E150);
        }
        R(3) = gm_u32(R(29) + 2236);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(29) + 2236, R(0));
        }
        R(0) = gm_u32(R(29) + 2236);
        if (CMPS(R(0), 0) <= 0) {
            LFS(1, R(29) + AC_POS_Y);
            R(3) = 0x80430000u;
            LFS(0, R(30) + 88);
            R(4) = 2;
            LFS(4, R(29) + AC_POS_X);
            R(5) = 4;
            FS(2, F(1) + F(0));
            LFS(0, R(30) + 128);
            LFS(3, R(29) + AC_POS_Z);
            FS(1, F(4) + F(0));
            STFS(sp + 32, 3);
            R(3) = gm_u32(R(3) - 25136);
            STFS(sp + 24, 1);
            STFS(sp + 28, 2);
            BL(0x80A2F6A0u, hle_fn_80078470);
            R(3) = 200;
            BL(0x80A2F6A8u, fn_800B2ED0);
            gm_set_u32(R(29) + 2236, R(3));
        }
    }
    R(3) = R(29) + 1704;
    BL(0x80A2F6B4u, hle_fn_3_8BEB0);
    R(12) = gm_u32(R(29) + 1568);
    R(3) = R(29) + 1568;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F6C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F6DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1516);
    R(3) = R(29) + 1516;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F6F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1468);
    R(3) = R(29) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F704u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    R(4) = 0;
    BL(0x80A2F710u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80A2F730: daEnJellyFish_c::draw (vtable 0x80AF2370 + 0x2C) */
static void ejf_draw(GM_CTX) {
    I2_FN(0x80A2F730u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A2F758u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1704;
    BL(0x80A2F760u, hle_fn_3_8C060);
    R(12) = gm_u32(R(31) + 2140);
    R(3) = R(31) + 2140;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A2F774u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A2F790: probably the model's matrix (setDrawMatrix / calcWorld); calls ejf_calcModel_ed10, fn_80064AF0, PSMTXTrans, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, applyRotationY__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ejf_calcModel_f790(GM_CTX) {
    I2_FN(0x80A2F790u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1704;
    BL(0x80A2F7ACu, hle_fn_3_8BF40);
    LFS(0, R(31) + AC_POS_Z);
    R(3) = sp + 28;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 20;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    BL(0x80A2F7ECu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A2F800u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A2F814u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A2F828u, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A2F83Cu, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A2F848u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80A2F854u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A2F860u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A2F880: daEnJellyFish_c::finalUpdate (vtable 0x80AF2370 + 0x5C) */
static void ejf_finalUpdate(GM_CTX) {
    hle_fn_3_8C9C0(ctx, base); return;
}

/* 0x80A2F890: daEnJellyFish_c::doDelete (vtable 0x80AF2370 + 0x14) */
static void ejf_doDelete(GM_CTX) {
    I2_FN(0x80A2F890u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A2F8A8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2F8C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A2F8DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A2F900: daEnJellyFish_c::initializeState_MoveUp (its StateID's, sinit) */
static void ejf_initializeState_MoveUp(GM_CTX) {
    I2_FN(0x80A2F900u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    R(4) = EJF_DATA_2310;
    NV_R(31, EJF_RO_1448);
    R(5) = R(31) + 8;
    LFS(1, R(31) + 0);
    NV_R(30, R(3));
    LFS(2, R(5) + 4);
    LFS(0, R(31) + 132);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 1);
    gm_set_u32(R(3) + 864, R(0));
    STFS(R(3) + 2200, 0);
    R(3) = R(3) + 1344;
    BL(0x80A2F958u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A2F970u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A2F980u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A2F9A0: daEnJellyFish_c::finalizeState_MoveUp (its StateID's, sinit) */
static void ejf_finalizeState_MoveUp(GM_CTX) {
    return;
}

/* 0x80A2F9B0: daEnJellyFish_c::executeState_MoveUp (its StateID's, sinit) */
static void ejf_executeState_MoveUp(GM_CTX) {
    I2_FN(0x80A2F9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EJF_RO_1448);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2204);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 2208);
        if (CMPS(R(0), 1) == 0) {
            BL(0x80A2F9F4u, hle_fn_3_8DC90);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x80A2FA04u, hle_fn_3_8DD30);
            }
        }
    }
    LFS(2, R(30) + 2244);
    LFS(1, R(31) + 140);
    LFS(0, R(31) + 112);
    FS(1, F(2) + F(1));
    STFS(R(30) + 2244, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(30) + 2244, 0);
    }
    R(3) = R(30);
    BL(0x80A2FA30u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(4, R(30) + AC_SPEED_Y);
            R(0) = 3;
            LFS(0, R(31) + 96);
            LFS(2, R(31) + 0);
            FS(3, F(4) / F(0));
            LFS(1, R(30) + 1672);
            LFS(0, R(30) + AC_POS_Y);
            gm_set_u32(R(30) + 864, R(0));
            STFS(R(30) + 2180, 4);
            STFS(R(30) + 2188, 2);
            FS(5, F(1) - F(0));
            STFS(R(30) + 2184, 3);
            cr_fcmp(ctx, 0, F(2), F(5));
            if (CR_BIT(ctx, 2)) {
                return;
            }
            LFS(0, R(31) + 148);
            FS(2, F(3) - F(4));
            FS(3, F(0) * F(4));
            FS(1, F(2) * F(2));
            FS(0, F(0) * F(5));
            FS(2, F(3) * F(2));
            FS(1, F(2) + F(1));
            FS(0, F(1) / F(0));
            STFS(R(30) + 2188, 0);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            LFS(0, R(30) + 2184);
            LFS(1, R(30) + AC_SPEED_Y);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            FU(2) = FU(1) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            F(2) = frsp(F(2));
            if (wm_fle(GM_PASS, 2, 0)) {
                LFS(31, R(30) + 1452);
                R(3) = R(30) + 1412;
                BL(0x80A2FB24u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                LFS(0, R(31) + 24);
                FS(0, F(31) - F(0));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 2)) {
                    return;
                }
                R(3) = R(30) + 1344;
                R(4) = EJF_DATA_231C;
                BL(0x80A2FB44u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 12, R(3));
                R(3) = R(30) + 1412;
                R(4) = R(30) + 1348;
                R(5) = sp + 12;
                R(6) = 1;
                BL(0x80A2FB5Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                LFS(1, R(31) + 136);
                R(3) = R(30) + 1348;
                R(4) = R(30) + 1412;
                BL(0x80A2FB6Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                R(3) = 0;
                R(0) = 4;
                gm_set_u8(R(30) + 2196, (uint8_t)R(3));
                gm_set_u32(R(30) + 864, R(0));
                return;
            }
            LFS(0, R(30) + 2188);
            R(3) = R(30) + 1412;
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_SPEED_Y, 0);
            BL(0x80A2FB94u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(0) = gm_u8(R(30) + 2196);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(3) = R(30) + 1344;
            R(4) = EJF_DATA_2328;
            BL(0x80A2FBB8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(30) + 1412;
            R(4) = R(30) + 1348;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80A2FBD0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 136);
            R(3) = R(30) + 1348;
            R(4) = R(30) + 1412;
            BL(0x80A2FBE0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            R(0) = 1;
            gm_set_u8(R(30) + 2196, (uint8_t)R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(30) + 1412;
            BL(0x80A2FBF4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(31) + 0);
                STFS(R(30) + AC_SPEED_Y, 0);
                R(3) = R(30);
                R(4) = EJF_SID_WAIT;
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A2FC20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    LFS(2, R(30) + 2200);
    LFS(0, R(31) + 144);
    LFS(1, R(30) + 2088);
    FS(2, F(2) * F(0));
    LFS(0, R(31) + 0);
    STFS(R(30) + 2200, 2);
    FS(1, F(1) + F(2));
    STFS(R(30) + 2088, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        return;
    }
    R(3) = R(30) + 1704;
    BL(0x80A2FA88u, hle_fn_3_8C0D0);
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A2FC40: daEnJellyFish_c::initializeState_MoveDown (its StateID's, sinit) */
static void ejf_initializeState_MoveDown(GM_CTX) {
    I2_FN(0x80A2FC40u);
    NV_R(31, EJF_RO_1448);
    R(4) = R(31) + 8;
    LFS(2, R(4) + 8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2205);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 152);
        LFS(1, R(31) + 0);
        FS(0, F(0) * F(2));
        STFS(R(3) + 232, 1);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 240, 1);
    } else {
        LFS(0, R(31) + 0);
        STFS(R(3) + 232, 0);
        STFS(R(3) + 236, 2);
        STFS(R(3) + 240, 0);
    }
    R(0) = 1;
    gm_set_u32(R(3) + 864, R(0));
    R(3) = R(3) + 1704;
    BL(0x80A2FCB0u, hle_fn_3_8C0D0);
    R(0) = gm_u8(R(30) + 2205);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(31) + 156);
        R(3) = R(30) + 1704;
        LFS(2, R(31) + 160);
        LFS(3, R(31) + 164);
        BL(0x80A2FCD0u, hle_fn_3_8C2C0);
    } else {
        LFS(1, R(31) + 156);
        R(3) = R(30) + 1704;
        LFS(2, R(31) + 168);
        LFS(3, R(31) + 164);
        BL(0x80A2FCE8u, hle_fn_3_8C2C0);
    }
}

/* 0x80A2FD00: daEnJellyFish_c::executeState_MoveDown (its StateID's, sinit) */
static void ejf_executeState_MoveDown(GM_CTX) {
    I2_FN(0x80A2FD00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EJF_RO_1448);
    R(0) = gm_u8(R(3) + 2205);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80A2FD30u, hle_fn_3_8D880);
    } else {
        R(0) = gm_u32(R(3) + 864);
        if (CMPS(R(0), 1) == 0) {
            BL(0x80A2FD44u, hle_fn_3_8DA80);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            gm_set_u8(R(31) + 2204, (uint8_t)R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30) + 8;
                LFS(0, R(30) + 0);
                LFS(2, R(30) + 152);
                R(0) = 1;
                LFS(1, R(3) + 8);
                gm_set_u8(R(31) + 2205, (uint8_t)R(0));
                FS(1, F(2) * F(1));
                STFS(R(31) + AC_SPEED_X, 0);
                STFS(R(31) + AC_SPEED_Y, 1);
                STFS(R(31) + AC_SPEED_Z, 0);
            }
        }
    }
    R(3) = R(31);
    BL(0x80A2FD88u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(5, R(31) + AC_SPEED_Y);
            LFS(0, R(30) + 184);
            LFS(3, R(30) + 0);
            FS(4, F(5) / F(0));
            LFS(2, R(31) + 1672);
            LFS(1, R(31) + 2176);
            LFS(0, R(31) + AC_POS_Y);
            STFS(R(31) + 2180, 5);
            STFS(R(31) + 2188, 3);
            FS(1, F(2) - F(1));
            STFS(R(31) + 2184, 4);
            FS(6, F(1) - F(0));
            cr_fcmp(ctx, 0, F(3), F(6));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 148);
                FS(2, F(4) - F(5));
                FS(3, F(0) * F(5));
                FS(1, F(2) * F(2));
                FS(0, F(0) * F(6));
                FS(2, F(3) * F(2));
                FS(1, F(2) + F(1));
                FS(0, F(1) / F(0));
                STFS(R(31) + 2188, 0);
            }
            R(3) = R(31) + 1932;
            R(4) = 0;
            BL(0x80A2FEACu, getEntryField28__Q23m3d11anmTexSrt_cFi_80167B80);
            LFS(0, R(30) + 24);
            R(3) = R(31) + 1704;
            LFS(2, R(30) + 188);
            FS(1, F(1) - F(0));
            LFS(3, R(30) + 192);
            BL(0x80A2FEC4u, hle_fn_3_8C2C0);
            R(0) = 3;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            LFS(0, R(31) + 2184);
            LFS(1, R(31) + AC_SPEED_Y);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            FU(2) = FU(1) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            F(2) = frsp(F(2));
            if (wm_fle(GM_PASS, 2, 0)) {
                LFS(1, R(31) + 1672);
                R(3) = 15;
                LFS(0, R(31) + 2176);
                R(0) = 4;
                LFS(2, R(30) + 0);
                FS(0, F(1) - F(0));
                STFS(R(31) + AC_SPEED_Y, 2);
                STFS(R(31) + AC_POS_Y, 0);
                gm_set_u32(R(31) + 2192, R(3));
                gm_set_u32(R(31) + 864, R(0));
                return;
            }
            LFS(0, R(31) + 2188);
            R(3) = R(31) + 1412;
            FS(0, F(1) + F(0));
            STFS(R(31) + AC_SPEED_Y, 0);
            BL(0x80A2FF34u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(31) + 2196);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(31) + 1344;
                    R(4) = EJF_DATA_2340;
                    BL(0x80A2FF58u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 8, R(3));
                    R(3) = R(31) + 1412;
                    R(4) = R(31) + 1348;
                    R(5) = sp + 8;
                    R(6) = 0;
                    BL(0x80A2FF70u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                    LFS(1, R(30) + 136);
                    R(3) = R(31) + 1348;
                    R(4) = R(31) + 1412;
                    BL(0x80A2FF80u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                    LFS(2, R(30) + 196);
                    R(0) = 1;
                    LFS(1, R(30) + 200);
                    LFS(0, R(30) + 180);
                    gm_set_u8(R(31) + 2196, (uint8_t)R(0));
                    STFS(R(31) + 364, 2);
                    STFS(R(31) + 368, 1);
                    STFS(R(31) + 360, 0);
                }
            }
            LFS(2, R(31) + 2244);
            LFS(1, R(30) + 140);
            LFS(0, R(30) + 0);
            FS(1, F(2) - F(1));
            STFS(R(31) + 2244, 1);
            if (wm_fle(GM_PASS, 1, 0)) {
                STFS(R(31) + 2244, 0);
            }
            R(3) = R(31) + 1704;
            BL(0x80A2FFCCu, hle_fn_3_8C220);
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = gm_u32(R(31) + 2192);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 2192, R(0));
            if (!CR_BIT(ctx, 1)) {
                LFS(2, R(30) + 204);
                R(0) = 0;
                LFS(1, R(30) + 208);
                LFS(0, R(30) + 88);
                R(3) = R(31);
                gm_set_u32(R(31) + 2192, R(0));
                R(4) = EJF_SID_MOVEUP;
                gm_set_u8(R(31) + 2196, (uint8_t)R(0));
                gm_set_u8(R(31) + 2204, (uint8_t)R(0));
                gm_set_u8(R(31) + 2205, (uint8_t)R(0));
                STFS(R(31) + 364, 2);
                STFS(R(31) + 368, 1);
                STFS(R(31) + 360, 0);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A30028u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(31) + 1704;
    BL(0x80A2FDB8u, hle_fn_3_8C220);
    LFS(2, R(30) + 172);
    LFS(1, R(31) + 2176);
    LFS(0, R(31) + 1672);
    FS(1, F(2) * F(1));
    LFS(2, R(31) + AC_POS_Y);
    FS(0, F(0) - F(1));
    if (wm_fle(GM_PASS, 2, 0)) {
        R(3) = R(31) + 1344;
        R(4) = EJF_DATA_2330;
        BL(0x80A2FDECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(31) + 1412;
        R(4) = R(31) + 1348;
        R(5) = sp + 12;
        R(6) = 1;
        BL(0x80A2FE04u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(30) + 136);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 1412;
        BL(0x80A2FE14u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
    }
    LFS(2, R(31) + 2244);
    LFS(1, R(30) + 176);
    LFS(0, R(30) + 180);
    FS(1, F(2) - F(1));
    STFS(R(31) + 2244, 1);
    if (!wm_fle(GM_PASS, 1, 0)) {
        return;
    }
    STFS(R(31) + 2244, 0);
}

/* 0x80A30040: daEnJellyFish_c::finalizeState_MoveDown (its StateID's, sinit) */
static void ejf_finalizeState_MoveDown(GM_CTX) {
    return;
}

/* 0x80A30050: daEnJellyFish_c::initializeState_Wait (its StateID's, sinit) */
static void ejf_initializeState_Wait(GM_CTX) {
    I2_FN(0x80A30050u);
    gptr sp = gm_frame_sp;
    R(4) = EJF_DATA_22F0;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A30074u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A3008Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1348;
    LFS(1, F_5);
    R(4) = R(31) + 1412;
    BL(0x80A300A0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = 200;
    BL(0x80A300A8u, fn_800B2ED0);
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(3, R(31) + AC_POS_X);
    R(3) = R(3) + 100;
    LFS(2, R(31) + AC_POS_Y);
    LFS(1, R(31) + AC_POS_Z);
    LFS(0, F_0_2);
    gm_set_u32(R(31) + 2192, R(3));
    STFS(R(31) + 1688, 3);
    STFS(R(31) + 1692, 2);
    STFS(R(31) + 1696, 1);
    gm_set_u8(R(31) + 1680, (uint8_t)R(0));
    STFS(R(31) + 1684, 0);
    gm_set_u32(R(31) + 2208, R(0));
    gm_set_u8(R(31) + 2205, (uint8_t)R(0));
}

/* 0x80A30100: daEnJellyFish_c::finalizeState_Wait (its StateID's, sinit) */
static void ejf_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A30110: daEnJellyFish_c::executeState_Wait (its StateID's, sinit) */
static void ejf_executeState_Wait(GM_CTX) {
    I2_FN(0x80A30110u);
    NV_R(31, EJF_RO_1448);
    NV_R(30, R(3));
    BL(0x80A30134u, hle_fn_3_8D880);
    R(0) = gm_u8(R(30) + 1680);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_31 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 1684);
        { uint32_t ea_ = (R(31) + 216); FU(0) = ld64(base, ea_); }
        LFS(2, R(30) + AC_POS_Y);
        F(3) = F(1) * F(0);
        LFS(1, R(31) + 180);
        LFS(0, R(30) + 1692);
        FS(1, F(1) + F(0));
        F(0) = frsp(F(3));
        STFS(R(30) + 1684, 0);
        FS(0, F(2) + F(0));
        STFS(R(30) + AC_POS_Y, 0);
        if (!wm_fge(GM_PASS, 0, 1)) {
            skip_31 = 1;
        }
        if (!skip_31) {
            LFS(0, R(31) + 140);
            R(0) = 0;
            STFS(R(30) + AC_POS_Y, 1);
            gm_set_u8(R(30) + 1680, (uint8_t)R(0));
            STFS(R(30) + 1684, 0);
            skip_31 = 1;
        }
    }
    if (!skip_31) {
        LFS(3, R(30) + AC_POS_Y);
        LFS(2, R(31) + 224);
        LFS(1, R(30) + 1692);
        LFS(0, R(31) + 180);
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_Y, 2);
        if (wm_fle(GM_PASS, 2, 0)) {
            R(0) = 1;
            STFS(R(30) + AC_POS_Y, 0);
            gm_set_u8(R(30) + 1680, (uint8_t)R(0));
        }
    }
    R(3) = gm_u32(R(30) + 2192);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 2192, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(30) + 2204);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
    }
    R(0) = gm_u8(R(30) + 2204);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(30) + 2205, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(30) + 2205, (uint8_t)R(0));
    }
    LFS(2, R(31) + 180);
    LFS(1, R(30) + 1692);
    LFS(3, R(30) + AC_POS_Y);
    FS(0, F(2) + F(1));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (!CR_BIT(ctx, 2)) {
        FS(0, F(1) - F(2));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(0) = 0;
    gm_set_u32(R(30) + 2192, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = EJF_SID_MOVEDOWN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A30248u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A30260: daEnJellyFish_c::initializeState_DieFall (vtable 0x80AF2370 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejf_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A30260u);
    gptr sp = gm_frame_sp;
    R(4) = EJF_DATA_2310;
    NV_R(31, EJF_RO_1448);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A30290u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A302A8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 1412;
    BL(0x80A302B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 228);
    R(3) = R(30) + 1412;
    BL(0x80A302C0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) + 136);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A302D0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30);
    BL(0x80A302D8u, hle_dieFall_Begin__5dEn_cFv);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(1, R(31) + 0);
    R(4) = 0x80430000u;
    R(3) = 0;
    LFS(3, F_M0_0625);
    LFS(4, R(30) + 1044);
    R(0) = 1;
    LFS(2, F_1_5);
    LFS(0, F_M1_5);
    STFS(R(30) + AC_ACCEL_Y, 3);
    STFS(R(30) + AC_SPEED_X, 4);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 0);
    STFS(R(30) + 252, 1);
    st16(base, (R(30) + AC_ANGLE_X), R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    st16(base, (R(30) + AC_ANGLE_Z), R(3));
    gm_set_u8(R(30) + 1117, (uint8_t)R(0));
    gm_set_u8(R(30) + 2240, (uint8_t)R(3));
}

/* 0x80A30350: daEnJellyFish_c::finalizeState_DieFall (vtable 0x80AF2370 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejf_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A30360: daEnJellyFish_c::executeState_DieFall (vtable 0x80AF2370 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejf_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A30360u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A30388u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1113);
    R(4) = -32767;
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = 32767;
    }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    R(5) = 8;
    R(6) = 512;
    R(7) = 8;
    BL(0x80A303B8u, hle_fn_8015F200);
    R(0) = (int16_t)ld16(base, sp + 8);
    R(3) = R(31);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    BL(0x80A303C8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A303D0u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(0) = R(3) + 728;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(0) = R(3) - 728;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
    R(3) = R(31) + 1704;
    BL(0x80A30400u, hle_fn_3_8C120);
}

/* 0x80A30420: daEnJellyFish_c::createIceActor (vtable 0x80AF2370 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejf_createIceActor(GM_CTX) {
    I2_FN(0x80A30420u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = EJF_RO_1448;
    LFS(3, R(7) + 236);
    R(0) = 2;
    R(4) = sp + 32;
    LFS(2, R(7) + 240);
    R(5) = 1;
    LFS(6, R(3) + AC_POS_Z);
    LFS(4, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    LFS(0, R(7) + 232);
    gm_set_u32(sp + 36, R(6));
    FS(5, F(1) - F(0));
    LFS(1, R(7) + 148);
    gm_set_u32(sp + 40, R(6));
    LFS(0, R(7) + 0);
    gm_set_u32(sp + 44, R(6));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 6);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(sp + 44, 6);
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80A30500u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A3051Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A30540: daEnJellyFish_c::initializeState_Ice (vtable 0x80AF2370 + 0x1FC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejf_initializeState_Ice(GM_CTX) {
    I2_FN(0x80A30540u);
    R(4) = 0;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_1448);
    NV_R(30, R(3));
    R(3) = R(3) + 1516;
    BL(0x80A3056Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) + 5192);
    R(3) = R(30) + 1568;
    R(4) = 0;
    BL(0x80A3057Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) + 5192);
    R(3) = R(30) + 1468;
    R(4) = 0;
    BL(0x80A3058Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(1, R(31) + 5192);
    R(3) = R(30) + 1412;
    BL(0x80A30598u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30);
    BL(0x80A305A0u, hle_ice_Begin__5dEn_cFv);
}

/* 0x80A305C0: daEnJellyFish_c::executeState_Ice (vtable 0x80AF2370 + 0x200; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejf_executeState_Ice(GM_CTX) {
    I2_FN(0x80A305C0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2206);
    if (CMPS(R(0), 0) != 0) {
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        LFS(2, R(3) + 2168);
        LFS(1, F_2_14DC);
        LFS(0, F_50);
        FS(1, F(2) - F(1));
        STFS(R(3) + 2168, 1);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(0) = 0;
            STFS(R(3) + 2168, 0);
            gm_set_u8(R(3) + 2206, (uint8_t)R(0));
        }
    }
    R(3) = R(3) + 1704;
    BL(0x80A3061Cu, hle_fn_3_8C1A0);
    R(3) = R(31);
    BL(0x80A30624u, hle_ice_Execute__5dEn_cFv);
}

/* 0x80A30640: daEnJellyFish_c::finalizeState_Ice (vtable 0x80AF2370 + 0x204; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejf_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A30650: probably an animation bound (bind / bindAnim); calls ejf_30850, ejf_307c0, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, setEntryByte34__Q23m3d11anmTexPat_cFUci, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi ..; fields + 916, + 1560, + 2204, + 2208 (by use) */
static void ejf_setAnim_650(GM_CTX) {
    I2_FN(0x80A30650u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A3067Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EJF_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A30694u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A306ACu, hle_fn_3_8DA80);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(30) + 2204, (uint8_t)R(0));
    } else {
        R(3) = R(30);
        BL(0x80A306C8u, hle_fn_3_8D9F0);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(30) + 2204, (uint8_t)R(0));
    }
    R(3) = gm_u8(R(30) + 2204);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 2208);
        if (CMPS(R(0), 0) == 0) {
            NV_R(31, 0x80AD0000u);
            LFS(1, R(30) + 1560);
            LFS(0, F_0_1448);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = 1;
                gm_set_u32(R(30) + 2208, R(0));
                R(3) = R(30) + 1344;
                R(4) = EJF_DATA_2350;
                BL(0x80A3071Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 8, R(3));
                R(3) = R(30) + 1516;
                R(4) = R(30) + 1348;
                R(5) = sp + 8;
                R(6) = 0;
                R(7) = 4;
                BL(0x80A30738u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
                R(3) = R(30) + 1516;
                R(4) = 1;
                R(5) = 0;
                BL(0x80A30748u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
                LFS(1, R(31) + 5192);
                R(3) = R(30) + 1516;
                R(4) = 0;
                BL(0x80A30758u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
                LFS(1, R(31) + 5192);
                R(3) = R(30) + 1516;
                R(4) = 0;
                BL(0x80A30768u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
                LFS(1, R(31) + 5192);
                R(3) = R(30) + 1348;
                R(4) = R(30) + 1516;
                BL(0x80A30778u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                return;
            }
        }
    }
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(30) + 2208);
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(30);
            BL(0x80A30798u, hle_fn_3_8DC90);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x80A307A8u, hle_fn_3_8DD30);
            }
        }
    }
}

/* 0x80A307C0: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 176, + 2216 */
static void ejf_307c0(GM_CTX) {
    I2_FN(0x80A307C0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2216);
    BL(0x80A307DCu, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(3) + 176);
        R(4) = 0x80AD0000u;
        LFS(0, R(31) + AC_POS_Y);
        LFS(2, F_200);
        FS(0, F(1) - F(0));
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(3) + 172);
            LFS(0, R(31) + AC_POS_X);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 0)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80A30850: not read further (by use): calls getPlayer__9daPyMng_cFi; fields + 172, + 176, + 2216, + 2232 */
static void ejf_30850(GM_CTX) {
    I2_FN(0x80A30850u);
    NV_R(31, EJF_RO_1448);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 2232);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(3) + 2216);
        BL(0x80A308A0u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(29) + AC_POS_Y);
            LFS(0, R(31) + 244);
            LFS(2, R(3) + 176);
            FS(0, F(1) - F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                FS(1, F(2) - F(1));
                LFS(0, R(31) + 248);
                FU(1) = FU(1) & ~0x8000000000000000ull;
                F(1) = frsp(F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(2, R(3) + 172);
                    LFS(1, R(29) + AC_POS_X);
                    LFS(0, R(31) + 252);
                    FS(1, F(2) - F(1));
                    FU(1) = FU(1) & ~0x8000000000000000ull;
                    F(1) = frsp(F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
    }
    LFS(31, R(31) + 252);
    NV_R(30, 0);
    LFS(30, R(31) + 248);
    LFS(29, R(31) + 244);
    for (;;) {
        R(0) = gm_u8(R(29) + 2232);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_32 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 2216);
            if (CMPS(R(0), R(30)) == 0) skip_32 = 1;
        }
        if (!skip_32) {
            R(3) = R(30);
            BL(0x80A30930u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(29) + AC_POS_Y);
                LFS(2, R(3) + 176);
                FS(0, F(1) - F(29));
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    FS(0, F(2) - F(1));
                    FU(0) = FU(0) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    cr_fcmp(ctx, 0, F(0), F(30));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(3) + 172);
                        LFS(0, R(29) + AC_POS_X);
                        FS(0, F(1) - F(0));
                        FU(0) = FU(0) & ~0x8000000000000000ull;
                        F(0) = frsp(F(0));
                        cr_fcmp(ctx, 0, F(0), F(31));
                        if (CR_BIT(ctx, 0)) {
                            R(12) = gm_u32(R(3) + 96);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A3098Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(4) = gm_u8(R(3) + 0);
                            R(0) = 1;
                            R(3) = 1;
                            R(4) = (int8_t)R(4);
                            gm_set_u32(R(29) + 2216, R(4));
                            gm_set_u8(R(29) + 2232, (uint8_t)R(0));
                            return;
                        }
                    }
                }
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u8(R(29) + 2232, (uint8_t)R(0));
    R(3) = 0;
}

/* 0x80A30A00: not read further (by use): calls getPlayer__9daPyMng_cFi */
static void ejf_30a00(GM_CTX) {
    I2_FN(0x80A30A00u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 2216);
    if (CMPS(R(0), 0) >= 0) {
        R(3) = R(0);
        BL(0x80A30A28u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + 172);
            STFS(R(31) + 0, 0);
            LFS(0, R(3) + 176);
            STFS(R(31) + FB_PARAM, 0);
            LFS(0, R(3) + 180);
            STFS(R(31) + FB_PROF_NAME, 0);
        }
    }
}

/* 0x80A30A60: not read further (by use): calls fn_8015F470, ejf_30d80; fields + 2220, + 2224 */
static void ejf_30a60(GM_CTX) {
    I2_FN(0x80A30A60u);
    NV_R(31, R(3));
    R(3) = R(3) + 2220;
    NV_R(30, EJF_RO_1448);
    LFS(1, R(30) + 0);
    LFS(2, R(30) + 256);
    BL(0x80A30A90u, fn_8015F470);
    R(0) = (uint32_t)-(int32_t)R(3);
    LFS(1, R(30) + 0);
    R(0) = R(0) | R(3);
    LFS(2, R(30) + 260);
    NV_R(30, rotl32(R(0), 1) & 0x1u);
    R(3) = R(31) + 2224;
    BL(0x80A30AACu, fn_8015F470);
    R(0) = (uint32_t)-(int32_t)R(3);
    LFS(1, R(31) + 2220);
    R(0) = R(0) | R(3);
    LFS(2, R(31) + 2224);
    R(3) = R(31);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x80A30AC8u, hle_fn_3_8DFB0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) != 0) {
            R(3) = 1;
        }
    }
}

/* 0x80A30B00: probably an animation bound (bind / bindAnim); calls ejf_30d80, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setEntryByte34__Q23m3d11anmTexPat_cFUci .. (by use) */
static void ejf_setAnim_b00(GM_CTX) {
    I2_FN(0x80A30B00u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    LFS(1, F_0_1448);
    NV_R(30, R(3));
    FU(2) = FU(1);
    STFS(R(3) + 2220, 1);
    STFS(R(3) + 2224, 1);
    BL(0x80A30B30u, hle_fn_3_8DFB0);
    LFS(0, R(31) + 5192);
    R(0) = 0;
    STFS(R(30) + 1560, 0);
    R(3) = R(30) + 1344;
    gm_set_u32(R(30) + 2208, R(0));
    R(4) = EJF_DATA_22F8;
    BL(0x80A30B50u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1516;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 4;
    BL(0x80A30B6Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1516;
    LFS(1, F_1_1460);
    R(4) = 0;
    BL(0x80A30B80u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(31) + 5192);
    R(3) = R(30) + 1516;
    R(4) = 0;
    BL(0x80A30B90u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 1516;
    R(4) = 0;
    R(5) = 0;
    BL(0x80A30BA0u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, R(31) + 5192);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1516;
    BL(0x80A30BB0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A30BD0: not read further (by use): calls ejf_30a00, fn_8015F470, ejf_30d80; fields + 172, + 176, + 2204, + 2208, + 2220, + 2224 */
static void ejf_30bd0(GM_CTX) {
    I2_FN(0x80A30BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EJF_RO_1448);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2208);
    if (CMPS(R(0), 1) != 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 2204);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(4) = R(30);
    R(3) = sp + 20;
    BL(0x80A30C24u, hle_fn_3_8DC30);
    LFS(2, sp + 20);
    R(4) = R(30);
    LFS(0, R(30) + AC_POS_X);
    R(3) = sp + 8;
    LFS(1, R(31) + 264);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + 252);
    FS(1, F(1) * F(2));
    FS(31, F(1) / F(0));
    BL(0x80A30C4Cu, hle_fn_3_8DC30);
    LFS(1, sp + 12);
    LFS(0, R(30) + AC_POS_Y);
    LFS(2, R(31) + 140);
    FS(1, F(1) - F(0));
    LFS(0, R(31) + 268);
    FS(1, F(2) * F(1));
    FS(30, F(1) / F(0));
    if (wm_fge(GM_PASS, 30, 2)) {
        FU(30) = FU(2);
    } else {
        LFS(0, R(31) + 272);
        if (wm_fle(GM_PASS, 30, 0)) {
            FU(30) = FU(0);
        }
    }
    LFS(0, R(31) + 264);
    if (wm_fge(GM_PASS, 31, 0)) {
        FU(31) = FU(0);
    } else {
        LFS(0, R(31) + 276);
        if (wm_fle(GM_PASS, 31, 0)) {
            FU(31) = FU(0);
        }
    }
    LFS(0, R(31) + 280);
    cr_fcmp(ctx, 0, F(30), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    int skip_33 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 272);
        if (wm_fge(GM_PASS, 30, 0)) skip_33 = 1;
    }
    int skip_34 = 0;
    if (!skip_33) {
        LFS(0, R(31) + 284);
        if (!wm_fge(GM_PASS, 30, 0)) {
            skip_34 = 1;
        }
        if (!skip_34) {
            LFS(0, R(31) + 140);
            if (!wm_fle(GM_PASS, 30, 0)) {
                skip_34 = 1;
            }
        }
    }
    if (!skip_34) {
        LFS(0, R(31) + 288);
        if (wm_fle(GM_PASS, 31, 0)) {
            FU(31) = FU(0);
            skip_34 = 1;
        }
        if (!skip_34) {
            LFS(0, R(31) + 292);
            if (wm_fge(GM_PASS, 31, 0)) {
                FU(31) = FU(0);
            }
        }
    }
    FU(1) = FU(31);
    LFS(2, R(31) + 256);
    R(3) = R(30) + 2220;
    BL(0x80A30D38u, fn_8015F470);
    FU(1) = FU(30);
    LFS(2, R(31) + 260);
    R(3) = R(30) + 2224;
    BL(0x80A30D48u, fn_8015F470);
    LFS(1, R(30) + 2220);
    R(3) = R(30);
    LFS(2, R(30) + 2224);
    BL(0x80A30D58u, hle_fn_3_8DFB0);
}

/* 0x80A30D80: not read further (by use): calls fn_80168400, GetResMat__Q34nw4r3g3d6ResMdlCFPCc, __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C470; fields + 1352 */
static void ejf_30d80(GM_CTX) {
    I2_FN(0x80A30D80u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    NV_R(29, EJF_DATA_2360);
    BL(0x80A30DBCu, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3));
    NV_R(30, 0);
    NV_R(31, gm_u32(R(31) + 1352));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A30DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    R(4) = R(29);
    R(3) = sp + 12;
    BL(0x80A30E1Cu, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(5) = gm_u32(R(3) + 12);
    R(4) = R(31);
    R(3) = sp + 16;
    BL(0x80A30E2Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x80A30E38u, hle_fn_8025C470);
    R(0) = gm_u32(R(3) + 0);
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + 0, R(0));
    STFS(R(3) + 24, 31);
    STFS(R(3) + 20, 30);
}

/* 0x80A30E70: not read further (by use): calls setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, queryEntrySomething__Q23m3d11anmTexPat_cFv, fn_800B2F10; fields + 1560, + 2208 */
static void ejf_30e70(GM_CTX) {
    I2_FN(0x80A30E70u);
    NV_R(31, EJF_RO_1448);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2208);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + 1560);
        LFS(1, R(31) + 24);
        if (wm_fge(GM_PASS, 0, 1)) {
            LFS(1, R(31) + 0);
            R(4) = 0;
            R(3) = R(3) + 1516;
            BL(0x80A30EC0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            LFS(1, R(30) + 1560);
            LFS(0, R(31) + 24);
            FS(0, F(1) - F(0));
            STFS(R(30) + 1560, 0);
        } else {
            R(4) = 0;
            R(3) = R(3) + 1516;
            BL(0x80A30EE0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            LFS(1, R(31) + 0);
            R(3) = R(30) + 1516;
            R(4) = 0;
            BL(0x80A30EF0u, hle_queryEntrySomething__Q23m3d11anmTexPat_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 296);
                BL(0x80A30F00u, fn_800B2F10);
                STFS(R(30) + 1560, 1);
            }
        }
    }
}

/* 0x80A30F20: not read further (by use): no calls; fields + 2168, + 2172, + 2206 */
static void ejf_30f20(GM_CTX) {
    R(0) = gm_u8(R(3) + 2206);
    R(4) = EJF_RO_1448;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + 2172);
    if (CMPS(R(0), 0) != 0) {
        LFS(2, R(3) + 2168);
        LFS(1, R(4) + 148);
        LFS(0, R(4) + 300);
        FS(1, F(2) + F(1));
        STFS(R(3) + 2168, 1);
        if (!wm_fge(GM_PASS, 1, 0)) return;
        R(0) = 0;
        STFS(R(3) + 2168, 0);
        gm_set_u8(R(3) + 2172, (uint8_t)R(0));
        return;
    }
    LFS(2, R(3) + 2168);
    LFS(1, R(4) + 148);
    LFS(0, R(4) + 108);
    FS(1, F(2) - F(1));
    STFS(R(3) + 2168, 1);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    R(4) = 1;
    R(0) = 0;
    STFS(R(3) + 2168, 0);
    gm_set_u8(R(3) + 2172, (uint8_t)R(4));
    gm_set_u8(R(3) + 2206, (uint8_t)R(0));
}

/* 0x80A30FB0: daEnJellyFish_c::dtor (vtable 0x80AF2370 + 0x48) */
static void ejf_dtor(GM_CTX) {
    I2_FN(0x80A30FB0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2112;
        BL(0x80A30FE4u, hle_fn_8016A780);
        { uint32_t a_ = R(29); R(31) = a_ + 0x6A8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 316;
            R(4) = -1;
            BL(0x80A30FF8u, hle___dt__Q23m3d8anmClr_cFv);
            R(3) = R(31) + 272;
            R(4) = -1;
            BL(0x80A31004u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(31) + 228;
            R(4) = -1;
            BL(0x80A31010u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(31) + 160;
            R(4) = -1;
            BL(0x80A3101Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(31) + 96;
            R(4) = -1;
            BL(0x80A31028u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(31) + 32;
            R(4) = -1;
            BL(0x80A31034u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(31);
            R(4) = -1;
            BL(0x80A31040u, __dt__16dHeapAllocator_cFv_80069060);
        }
        R(3) = R(29) + 1568;
        R(4) = -1;
        BL(0x80A3104Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1516;
        R(4) = -1;
        BL(0x80A31058u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + 1468;
        R(4) = -1;
        BL(0x80A31064u, hle___dt__Q23m3d8anmClr_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A31074u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A31080u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A3108Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A31098u, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80A310A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A310D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ejf_sinit(GM_CTX) {
    I2_FN(0x80A310D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, EJF_PROFILE);
    R(3) = R(29) + 976;
    NV_R(26, gm_u32(R(29) + 976));
    R(6) = R(29) + 988;
    R(5) = R(29) + 1000;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EJF_BSS_6C08);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1156;
    R(10) = gm_u32(R(29) + 988);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1000);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A31154u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 176));
    NV_R(31, EJF_DATA_27B4);
    R(12) = gm_u32(sp + 180);
    NV_R(30, 0x80A30000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(30) + 5360;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 16, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A311BCu, __register_global_object_809A2E40);
    R(3) = R(29) + 1012;
    R(6) = R(29) + 1024;
    R(5) = R(29) + 1036;
    NV_R(26, gm_u32(R(29) + 1012));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1192;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1024);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1036);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A3121Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(30) + 5360;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 80, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A31278u, __register_global_object_809A2E40);
    R(3) = R(29) + 1048;
    R(6) = R(29) + 1060;
    R(5) = R(29) + 1072;
    NV_R(26, gm_u32(R(29) + 1048));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1224;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1060);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1072);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A312D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) + 5360;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 144, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A31334u, __register_global_object_809A2E40);
    R(5) = R(29) + 1084;
    R(4) = R(29) + 1096;
    R(3) = R(29) + 1108;
    R(11) = gm_u32(R(29) + 1084);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1260);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1096);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1108);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A31390u, hle_fn_3_8E7F0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80A313A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EJF_DATA_2780);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A30000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 5456;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 192;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80A3140Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 1120;
    R(4) = R(29) + 1132;
    R(3) = R(29) + 1144;
    R(11) = gm_u32(R(29) + 1120);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1296);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1132);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1144);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A31468u, hle_fn_3_8E7E0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80A31478u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 5456;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80A314D8u, __register_global_object_809A2E40);
    R(11) = sp + 224;
}

/* 0x80A315B0: not read further (by use): no calls */
static void ejf_315b0(GM_CTX) {
    R(3) = D_80358004;
}

/* 0x80A315C0: not read further (by use): no calls */
static void ejf_315c0(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80A318B0: the profile's build (EN_JIMEN_BIG_FPAKKUN): new daEnJimenBigFpakkun_c, its constructor inlined (the vtable 0x80AF27F8) */
static void ejbf_build(GM_CTX) {
    I2_FN(0x80A318B0u);
    R(3) = 1920;
    BL(0x80A318D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A318E0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_8030448C;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A318F4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A31904u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A31910u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EJBF_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x80A31938u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1512;
        gm_set_u32(R(30) + 1508, R(31));
        BL(0x80A31950u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 1676;
        BL(0x80A31958u, hle___ct__13ActivePhysicsFv);
        R(0) = 3;
        R(3) = EJBF_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        st16(base, (R(30) + 1914), R(0));
    }
    R(3) = R(30);
}

/* 0x80A31990: not read further (by use): calls __dt__13ActivePhysicsFv, __dt__Q23m3d8anmClr_cFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv .. */
static void ejbf_31990(GM_CTX) {
    I2_FN(0x80A31990u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1676;
            BL(0x80A319C4u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1512;
            R(4) = -1;
            BL(0x80A319D0u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1468;
            R(4) = -1;
            BL(0x80A319DCu, hle___dt__Q23m3d8anmClr_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A319ECu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A319F8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A31A04u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A31A10u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A31A20u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A31A40: not read further (by use): calls setSomething__11freezeMgr_cFUiUiUi; fields + 1892 */
static void ejbf_31a40(GM_CTX) {
    I2_FN(0x80A31A40u);
    R(4) = 1;
    R(5) = 0;
    R(0) = 0;
    R(6) = 6;
    NV_R(31, EJBF_RO_1578);
    NV_R(30, R(3));
    LFS(5, R(31) + 4);
    LFS(6, R(31) + 0);
    LFS(4, R(31) + 8);
    LFS(3, R(31) + 12);
    LFS(2, R(31) + 16);
    LFS(1, R(31) + 20);
    LFS(0, R(31) + 24);
    gm_set_u8(R(3) + 877, (uint8_t)R(0));
    STFS(R(3) + AC_SCALE_X, 6);
    STFS(R(3) + AC_SCALE_Y, 6);
    STFS(R(3) + AC_SCALE_Z, 6);
    STFS(R(3) + 208, 5);
    STFS(R(3) + 212, 4);
    STFS(R(3) + 216, 5);
    STFS(R(3) + 364, 3);
    STFS(R(3) + 368, 3);
    STFS(R(3) + 1540, 5);
    STFS(R(3) + 1544, 2);
    STFS(R(3) + 1548, 1);
    STFS(R(3) + 1552, 2);
    STFS(R(3) + 800, 5);
    STFS(R(3) + 804, 4);
    STFS(R(3) + 1896, 0);
    R(3) = R(3) + 1156;
    BL(0x80A31AD4u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(0) = gm_u32(R(30) + 1892);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 4);
        LFS(2, R(31) + 28);
        LFS(0, R(31) + 32);
        STFS(R(30) + AC_ACCEL_Y, 2);
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 1);
        STFS(R(30) + AC_SPEED_MAX_X, 1);
        STFS(R(30) + AC_SPEED_MAX_Y, 0);
        STFS(R(30) + 252, 1);
    } else {
        LFS(0, R(31) + 4);
        STFS(R(30) + AC_ACCEL_Y, 0);
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 0);
        STFS(R(30) + AC_SPEED_MAX_X, 0);
        STFS(R(30) + AC_SPEED_MAX_Y, 0);
        STFS(R(30) + 252, 0);
    }
}

/* 0x80A31B50: daEnJimenBigFpakkun_c::createIceActor (vtable 0x80AF27F8 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_createIceActor(GM_CTX) {
    I2_FN(0x80A31B50u);
    gptr sp = gm_frame_sp;
    R(7) = EJBF_RO_1578;
    LFS(0, R(7) + 0);
    LFS(1, R(3) + AC_POS_Y);
    R(0) = gm_u32(R(3) + 1892);
    FS(0, F(1) - F(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    STFS(sp + 28, 3);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(7) + 36);
        FS(0, F(1) - F(0));
        STFS(sp + 24, 0);
    }
    R(6) = 0;
    gm_set_u32(sp + 36, R(6));
    LFS(6, sp + 20);
    R(0) = 20;
    LFS(3, R(7) + 40);
    R(4) = sp + 32;
    gm_set_u32(sp + 48, R(6));
    R(5) = 1;
    LFS(2, R(7) + 44);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 52, R(6));
    LFS(1, R(7) + 48);
    gm_set_u32(sp + 56, R(6));
    LFS(4, sp + 28);
    gm_set_u32(sp + 44, R(6));
    LFS(5, sp + 24);
    gm_set_u32(sp + 40, R(6));
    LFS(0, R(7) + 4);
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 6);
    STFS(sp + 40, 5);
    STFS(sp + 44, 4);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80A31C54u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A31C70u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A31C90: not read further (by use): no calls; fields + 176 */
static void ejbf_31c90(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25088);
    R(5) = EJBF_RO_1578;
    LFS(0, R(5) + 8);
    LFS(1, R(4) + 60);
    LFS(3, R(4) + 68);
    FS(0, F(1) - F(0));
    LFS(2, R(3) + AC_POS_Y);
    FS(3, F(1) - F(3));
    LFS(5, R(4) + 56);
    LFS(1, R(4) + 64);
    cr_fcmp(ctx, 0, F(2), F(0));
    FS(6, F(5) + F(1));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(5) + 52);
    LFS(0, R(5) + 56);
    FS(1, F(1) + F(2));
    FS(0, F(3) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(2, R(5) + 64);
    LFS(4, R(5) + 60);
    LFS(3, R(3) + 172);
    FS(0, F(5) - F(2));
    FS(1, F(4) + F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    FS(1, F(3) - F(4));
    FS(0, F(2) + F(6));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A31D40: daEnJimenBigFpakkun_c::hitCallback_Fire (vtable 0x80AF27F8 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A31D40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = gm_u32(R(3) + 1888);
    NV_R(29, R(3));
    NV_R(26, R(4));
    NV_R(30, R(5));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        R(11) = sp + 80;
        return;
    }
    R(0) = 16;
    st16(base, (R(3) + 1280), R(0));
    R(4) = 0x80AD0000u;
    NV_R(31, 1);
    NV_R(27, gm_u32(R(5) + 4));
    LFS(1, F_0_157C);
    LFS(0, R(27) + 232);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(4) = ld16(base, (R(3) + 1914));
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(5) = cntlzw(R(0));
    R(0) = R(4) - 1;
    st16(base, (R(3) + 1914), R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    NV_R(28, rotl32(R(5), 27) & 0xFFu);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(3) = R(3) + 1468;
        BL(0x80A31DC8u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1468;
        LFS(1, F_1_15BC);
        R(4) = 0;
        BL(0x80A31DDCu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        R(3) = R(29);
        R(4) = R(26);
        R(5) = R(30);
        BL(0x80A31DECu, fn_80097E50);
        R(0) = ld16(base, (R(29) + 1914));
        if (CMPU(R(0), 0x2u) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 24;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(29) + AC_POS_X;
            BL(0x80A31E0Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 24;
            R(4) = 429;
            R(6) = 0;
            BL(0x80A31E20u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        } else {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(29) + AC_POS_X;
            BL(0x80A31E38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 16;
            R(4) = 430;
            R(6) = 0;
            BL(0x80A31E4Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
        NV_R(31, 0);
        R(3) = R(31);
        R(11) = sp + 80;
        return;
    }
    R(4) = R(29);
    R(3) = sp + 32;
    BL(0x80A31E60u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    R(5) = R(28);
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 32;
    R(6) = 3;
    R(7) = 0;
    BL(0x80A31E7Cu, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    BL(0x80A31E90u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A31EA4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(27) + 96);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A31EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(28, gm_u8(R(3) + 0));
    NV_R(28, (int8_t)R(28));
    if (CMPU(R(28), 0x3u) <= 0) {
        R(4) = 0x80430000u;
        R(3) = R(29) + 1296;
        NV_R(27, gm_u32(SCOREMNG_P));
        BL(0x80A31ED8u, hle_getDamageScore__10dEnCombo_cCFv);
        R(5) = 0x80430000u;
        R(4) = 0x80430000u;
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        R(5) = R(3);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        R(3) = R(27);
        R(4) = R(29);
        R(6) = R(28);
        BL(0x80A31EFCu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    }
    R(0) = 1;
    gm_set_u32(R(29) + 1888, R(0));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = gm_u32(R(30) + 4);
    R(12) = gm_u32(R(12) + 320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A31F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(11) = sp + 80;
}

/* 0x80A31F40: daEnJimenBigFpakkun_c::hitCallback_YoshiHipAttk (vtable 0x80AF27F8 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A31F40u);
    R(4) = 0x80AD0000u;
    R(6) = 0;
    LFS(1, F_5_15C0);
    R(4) = 1;
    R(3) = gm_u32(R(5) + 4);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 96);
    LFS(2, R(3) + 232);
    R(12) = gm_u32(R(12) + 1020);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A31F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A31F90: daEnJimenBigFpakkun_c::reviveCc (vtable 0x80AF27F8 + 0x9C) */
static void ejbf_reviveCc(GM_CTX) {
    I2_FN(0x80A31F90u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A31FACu, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1512;
    BL(0x80A31FB4u, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1676;
    BL(0x80A31FBCu, hle_ActivePhysics_AddToList);
}

/* 0x80A31FD0: daEnJimenBigFpakkun_c::removeCc (vtable 0x80AF27F8 + 0x98) */
static void ejbf_removeCc(GM_CTX) {
    I2_FN(0x80A31FD0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A31FECu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1512;
    BL(0x80A31FF4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1676;
    BL(0x80A31FFCu, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80A32010: daEnJimenBigFpakkun_c::finalUpdate (vtable 0x80AF27F8 + 0x5C) */
static void ejbf_finalUpdate(GM_CTX) {
    I2_FN(0x80A32010u);
    NV_R(31, R(3));
    BL(0x80A32028u, fn_8002F3F0);
    R(3) = R(31);
    BL(0x80A32030u, fn_8002F540);
}

/* 0x80A32050: daEnJimenBigFpakkun_c::isQuakeDamage (vtable 0x80AF27F8 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_isQuakeDamage(GM_CTX) {
    I2_FN(0x80A32050u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3206Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A32084u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A320B0: daEnJimenBigFpakkun_c::YoshiFumiScoreSet (vtable 0x80AF27F8 + 0x25C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_YoshiFumiScoreSet(GM_CTX) {
    return;
}

/* 0x80A320C0: daEnJimenBigFpakkun_c::block_hit_init (vtable 0x80AF27F8 + 0x64) */
static void ejbf_block_hit_init(GM_CTX) {
    return;
}

/* 0x80A320D0: daEnJimenBigFpakkun_c::hitCallback_Slip (vtable 0x80AF27F8 + 0x104; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80A320E0: daEnJimenBigFpakkun_c::hitCallback_HipAttk (vtable 0x80AF27F8 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80A320F0: daEnJimenBigFpakkun_c::hitCallback_Spin (vtable 0x80AF27F8 + 0x10C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbf_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80A32100: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ejbf_playSound_2100(GM_CTX) {
    I2_FN(0x80A32100u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A32128u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 432;
    R(6) = 0;
    BL(0x80A3213Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A32150: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ejbf_playSound_2150(GM_CTX) {
    I2_FN(0x80A32150u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A32178u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 428;
    R(6) = 0;
    BL(0x80A3218Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A321A0: not read further (by use): no calls */
static void ejbf_321a0(GM_CTX) {
    R(3) = 1;
}

/* 0x80A321B0: not read further (by use): no calls */
static void ejbf_321b0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_16_15C4);
}

/* 0x80A321C0: daEnJimenBigFpakkun_c::dtor (vtable 0x80AF27F8 + 0x48) */
static void ejbf_dtor(GM_CTX) {
    I2_FN(0x80A321C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1676;
            BL(0x80A321F8u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1512;
            R(4) = -1;
            BL(0x80A32204u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1468;
            R(4) = -1;
            BL(0x80A32210u, hle___dt__Q23m3d8anmClr_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A32220u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A3222Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A32238u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A32244u, hle___dt__5dEn_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80A32254u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80A32270: the profile's build (EN_JIMEN_BIG_PAKKUN): new daEnJimenBigPakkun_c, its constructor inlined (the vtable 0x80AF2AD0) */
static void ejbp_build(GM_CTX) {
    I2_FN(0x80A32270u);
    R(3) = 1920;
    BL(0x80A32290u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A322A0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_8030448C;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A322B4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A322C4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A322D0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EJBP_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x80A322F8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1512;
        gm_set_u32(R(30) + 1508, R(31));
        BL(0x80A32310u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 1676;
        BL(0x80A32318u, hle___ct__13ActivePhysicsFv);
        R(0) = 3;
        R(3) = EJBP_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        st16(base, (R(30) + 1912), R(0));
    }
    R(3) = R(30);
}

/* 0x80A32350: not read further (by use): calls __dt__13ActivePhysicsFv, __dt__Q23m3d8anmClr_cFv, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__5dEn_cFv .. */
static void ejbp_32350(GM_CTX) {
    I2_FN(0x80A32350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1676;
            BL(0x80A32384u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1512;
            R(4) = -1;
            BL(0x80A32390u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1468;
            R(4) = -1;
            BL(0x80A3239Cu, hle___dt__Q23m3d8anmClr_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A323ACu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A323B8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A323C4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A323D0u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80A323E0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A32400: not read further (by use): calls setSomething__11freezeMgr_cFUiUiUi */
static void ejbp_32400(GM_CTX) {
    R(0) = 0;
    R(7) = EJBP_RO_15E0;
    gm_set_u8(R(3) + 877, (uint8_t)R(0));
    LFS(5, R(7) + 4);
    R(4) = 1;
    LFS(6, R(7) + 0);
    R(5) = 0;
    LFS(4, R(7) + 8);
    R(6) = 6;
    LFS(3, R(7) + 12);
    LFS(2, R(7) + 16);
    LFS(1, R(7) + 20);
    LFS(0, R(7) + 24);
    STFS(R(3) + AC_SCALE_X, 6);
    STFS(R(3) + AC_SCALE_Y, 6);
    STFS(R(3) + AC_SCALE_Z, 6);
    STFS(R(3) + 208, 5);
    STFS(R(3) + 212, 4);
    STFS(R(3) + 216, 5);
    STFS(R(3) + 364, 3);
    STFS(R(3) + 368, 3);
    STFS(R(3) + 1540, 5);
    STFS(R(3) + 1544, 2);
    STFS(R(3) + 1548, 1);
    STFS(R(3) + 1552, 2);
    STFS(R(3) + 800, 5);
    STFS(R(3) + 804, 4);
    STFS(R(3) + 1896, 0);
    R(3) = R(3) + 1156;
    setSomething__11freezeMgr_cFUiUiUi_800B86F0(ctx, base); return;
}

/* 0x80A32480: daEnJimenBigPakkun_c::createIceActor (vtable 0x80AF2AD0 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbp_createIceActor(GM_CTX) {
    I2_FN(0x80A32480u);
    gptr sp = gm_frame_sp;
    R(7) = EJBP_RO_15E0;
    LFS(0, R(7) + 0);
    LFS(1, R(3) + AC_POS_Y);
    R(0) = gm_u32(R(3) + 1892);
    FS(0, F(1) - F(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    STFS(sp + 28, 3);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(7) + 28);
        FS(0, F(1) - F(0));
        STFS(sp + 24, 0);
    }
    R(6) = 0;
    gm_set_u32(sp + 36, R(6));
    LFS(6, sp + 20);
    R(0) = 20;
    LFS(3, R(7) + 32);
    R(4) = sp + 32;
    gm_set_u32(sp + 48, R(6));
    R(5) = 1;
    LFS(2, R(7) + 36);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 52, R(6));
    LFS(1, R(7) + 40);
    gm_set_u32(sp + 56, R(6));
    LFS(4, sp + 28);
    gm_set_u32(sp + 44, R(6));
    LFS(5, sp + 24);
    gm_set_u32(sp + 40, R(6));
    LFS(0, R(7) + 4);
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 6);
    STFS(sp + 40, 5);
    STFS(sp + 44, 4);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80A32584u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A325A0u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A325C0: daEnJimenBigPakkun_c::hitCallback_Fire (vtable 0x80AF2AD0 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbp_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A325C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = gm_u32(R(3) + 1888);
    NV_R(29, R(3));
    NV_R(26, R(4));
    NV_R(30, R(5));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        R(11) = sp + 80;
        return;
    }
    R(0) = 16;
    st16(base, (R(3) + 1280), R(0));
    R(4) = 0x80AD0000u;
    NV_R(31, 1);
    NV_R(27, gm_u32(R(5) + 4));
    LFS(1, F_0_15E4);
    LFS(0, R(27) + 232);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(4) = ld16(base, (R(3) + 1912));
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(5) = cntlzw(R(0));
    R(0) = R(4) - 1;
    st16(base, (R(3) + 1912), R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    NV_R(28, rotl32(R(5), 27) & 0xFFu);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(3) = R(3) + 1468;
        BL(0x80A32648u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 1468;
        LFS(1, F_1_160C);
        R(4) = 0;
        BL(0x80A3265Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        R(3) = R(29);
        R(4) = R(26);
        R(5) = R(30);
        BL(0x80A3266Cu, fn_80097E50);
        R(0) = ld16(base, (R(29) + 1912));
        if (CMPU(R(0), 0x2u) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 24;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(29) + AC_POS_X;
            BL(0x80A3268Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 24;
            R(4) = 429;
            R(6) = 0;
            BL(0x80A326A0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        } else {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(29) + AC_POS_X;
            BL(0x80A326B8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 16;
            R(4) = 430;
            R(6) = 0;
            BL(0x80A326CCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
        NV_R(31, 0);
        R(3) = R(31);
        R(11) = sp + 80;
        return;
    }
    R(4) = R(29);
    R(3) = sp + 32;
    BL(0x80A326E0u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    R(5) = R(28);
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 32;
    R(6) = 3;
    R(7) = 0;
    BL(0x80A326FCu, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    BL(0x80A32710u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A32724u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(27) + 96);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A32738u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(28, gm_u8(R(3) + 0));
    NV_R(28, (int8_t)R(28));
    if (CMPU(R(28), 0x3u) <= 0) {
        R(4) = 0x80430000u;
        R(3) = R(29) + 1296;
        NV_R(27, gm_u32(SCOREMNG_P));
        BL(0x80A32758u, hle_getDamageScore__10dEnCombo_cCFv);
        R(5) = 0x80430000u;
        R(4) = 0x80430000u;
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        R(5) = R(3);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        R(3) = R(27);
        R(4) = R(29);
        R(6) = R(28);
        BL(0x80A3277Cu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    }
    R(0) = 1;
    gm_set_u32(R(29) + 1888, R(0));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = gm_u32(R(30) + 4);
    R(12) = gm_u32(R(12) + 320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3279Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(11) = sp + 80;
}

/* 0x80A327C0: daEnJimenBigPakkun_c::hitCallback_YoshiHipAttk (vtable 0x80AF2AD0 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejbp_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A327C0u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    R(6) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(5) = 0x80AD0000u;
    LFS(1, F_5_1610);
    R(5) = 0;
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    LFS(2, R(31) + 232);
    R(12) = gm_u32(R(12) + 1020);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A32808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A32814u, fn_80096CA0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A32830: (empty; no StateID or vtable here refers to it) (by use) */
static void ejbp_noop_32830(GM_CTX) {
    return;
}

/* 0x80A32840: (empty; no StateID or vtable here refers to it) (by use) */
static void ejbp_noop_32840(GM_CTX) {
    return;
}

/* 0x80A32850: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ejbp_playSound_2850(GM_CTX) {
    I2_FN(0x80A32850u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A32878u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 427;
    R(6) = 0;
    BL(0x80A3288Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A328A0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ejbp_playSound_28a0(GM_CTX) {
    I2_FN(0x80A328A0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A328C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 428;
    R(6) = 0;
    BL(0x80A328DCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A328F0: not read further (by use): no calls */
static void ejbp_328f0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_16_1614);
}

/* 0x80A32900: daEnJimenBigPakkun_c::dtor (vtable 0x80AF2AD0 + 0x48) */
static void ejbp_dtor(GM_CTX) {
    I2_FN(0x80A32900u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1676;
            BL(0x80A32938u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1512;
            R(4) = -1;
            BL(0x80A32944u, hle___dt__13ActivePhysicsFv);
            R(3) = R(30) + 1468;
            R(4) = -1;
            BL(0x80A32950u, hle___dt__Q23m3d8anmClr_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A32960u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A3296Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A32978u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A32984u, hle___dt__5dEn_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80A32994u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80A329B0: the profile's build (EN_JIMEN_FPAKKUN): new daEnJimenFPakkun_c, its constructor inlined (the vtable 0x80AF2DD0) */
static void enjf_build(GM_CTX) {
    I2_FN(0x80A329B0u);
    R(3) = 1920;
    BL(0x80A329D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A329E0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_8030448C;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A329F4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A32A04u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A32A10u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = ENJF_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x80A32A38u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1512;
        gm_set_u32(R(30) + 1508, R(31));
        BL(0x80A32A50u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 1676;
        BL(0x80A32A58u, hle___ct__13ActivePhysicsFv);
        R(3) = ENJF_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x80A32A90: not read further (by use): no calls; fields + 176 */
static void enjf_32a90(GM_CTX) {
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25088);
    R(5) = ENJF_RO_1630;
    LFS(2, R(5) + 20);
    LFS(1, R(4) + 60);
    LFS(5, R(4) + 68);
    FS(0, F(1) - F(2));
    LFS(3, R(3) + AC_POS_Y);
    FS(6, F(1) - F(5));
    LFS(4, R(4) + 56);
    LFS(1, R(4) + 64);
    cr_fcmp(ctx, 0, F(3), F(0));
    FS(5, F(4) + F(1));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(5) + 24);
    FS(0, F(6) - F(2));
    FS(1, F(1) + F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(2, R(5) + 28);
    LFS(1, R(3) + 172);
    FS(0, F(2) + F(1));
    cr_fcmp(ctx, 0, F(0), F(4));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    FS(0, F(1) - F(2));
    cr_fcmp(ctx, 0, F(0), F(5));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A32B30: not read further (by use): no calls; fields + 1892 */
static void enjf_32b30(GM_CTX) {
    R(0) = gm_u32(R(3) + 1892);
    R(5) = ENJF_RO_1630;
    R(4) = 4;
    LFS(3, R(5) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(5) + 36);
    LFS(1, R(5) + 20);
    LFS(0, R(5) + 40);
    STFS(R(3) + AC_SCALE_X, 3);
    STFS(R(3) + AC_SCALE_Y, 3);
    STFS(R(3) + AC_SCALE_Z, 3);
    STFS(R(3) + 208, 2);
    STFS(R(3) + 212, 1);
    STFS(R(3) + 216, 2);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 0);
    STFS(R(3) + 800, 2);
    STFS(R(3) + 804, 1);
    gm_set_u8(R(3) + 877, (uint8_t)R(4));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(5) + 44);
        LFS(0, R(5) + 48);
        STFS(R(3) + 276, 1);
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 2);
        STFS(R(3) + 240, 2);
        STFS(R(3) + 244, 2);
        STFS(R(3) + 248, 0);
        STFS(R(3) + 252, 2);
        return;
    }
    STFS(R(3) + 276, 2);
    STFS(R(3) + 232, 2);
    STFS(R(3) + 236, 2);
    STFS(R(3) + 240, 2);
    STFS(R(3) + 244, 2);
    STFS(R(3) + 248, 2);
    STFS(R(3) + 252, 2);
}

/* 0x80A32BD0: not read further (by use): calls enjf_32d10, fn_80030140; fields + 96, + 176, + 258, + 260, + 840, + 1892 */
static void enjf_32bd0(GM_CTX) {
    I2_FN(0x80A32BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1892);
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 676);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A32C00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(31) + AC_POS_Y);
        R(0) = -32768;
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(4) = ENJF_SID_ATTACK;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A32C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x80A32C3Cu, hle_fn_3_8FF40);
    R(3) = 0x80AD0000u;
    LFS(1, sp + 8);
    LFS(0, F_0_1654);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    }
    R(4) = gm_u8(R(31) + 840);
    R(5) = 0x80AD0000u;
    R(0) = 60;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(3) = ENJF_RO_1630;
    R(3) = (int16_t)ld16(base, (R(3) + R(4)));
    st16(base, (R(31) + AC_ANGLE_Y), R(3));
    R(3) = R(31);
    LFS(1, F_0_1654);
    R(4) = ENJF_DATA_2D9C;
    gm_set_u32(R(31) + 1904, R(0));
    R(5) = 0;
    BL(0x80A32CA4u, fn_80030140);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENJF_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A32CC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A32CE0: not read further (by use): no calls */
static void enjf_32ce0(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, F_33);
}

/* 0x80A32CF0: (empty; no StateID or vtable here refers to it) (by use) */
static void enjf_noop_32cf0(GM_CTX) {
    return;
}

/* 0x80A32D00: (empty; no StateID or vtable here refers to it) (by use) */
static void enjf_noop_32d00(GM_CTX) {
    return;
}

/* 0x80A32D10: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer; fields + 172, + 176, + 212, + 1892 */
static void enjf_32d10(GM_CTX) {
    I2_FN(0x80A32D10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A32D28u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        R(3) = -1;
        return;
    }
    LFS(2, R(3) + 172);
    R(4) = 0x80AD0000u;
    LFS(0, R(31) + AC_POS_X);
    LFS(1, R(3) + 180);
    FS(4, F(2) - F(0));
    STFS(sp + 8, 2);
    LFS(3, R(3) + 176);
    LFS(0, F_224);
    FU(2) = FU(4) & ~0x8000000000000000ull;
    STFS(sp + 12, 3);
    STFS(sp + 16, 1);
    F(2) = frsp(F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(31) + 1892);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + 212);
            LFS(2, F_1_5_166C);
            LFS(0, R(31) + AC_POS_Y);
            FS(1, F(2) * F(1));
            FS(0, F(0) + F(1));
            if (!wm_fge(GM_PASS, 3, 0)) {
                R(3) = 0;
                return;
            }
            R(3) = 1;
            return;
        }
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + 212);
        LFS(2, F_1_5_166C);
        LFS(0, R(31) + AC_POS_Y);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        if (wm_fle(GM_PASS, 3, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A32DF0: not read further (by use): calls abs; fields + 258, + 840, + 1892 */
static void enjf_32df0(GM_CTX) {
    I2_FN(0x80A32DF0u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1892);
    R(6) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 1) == 0) {
        R(6) = R(6) ^ 0x1u;
    }
    R(7) = rotl32(R(6), 1) & 0x1FEu;
    R(6) = (int16_t)ld16(base, (R(3) + 258));
    R(5) = ENJF_RO_1634;
    R(4) = ENJF_RO_1630;
    R(0) = (int16_t)ld16(base, (R(5) + R(7)));
    NV_R(30, (int16_t)ld16(base, (R(4) + R(7))));
    R(0) = R(6) + R(0);
    st16(base, (R(3) + 258), R(0));
    R(3) = R(30);
    BL(0x80A32E50u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
    BL(0x80A32E5Cu, abs_802DE514);
    if (CMPS(R(3), R(31)) >= 0) {
        st16(base, (R(29) + AC_ANGLE_Y), R(30));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A32E90: daEnJimenFPakkun_c::returnState_Ice (vtable 0x80AF2DD0 + 0x238; the slot's name from NSMBW-Decomp's dEn_c) */
static void enjf_returnState_Ice(GM_CTX) {
    I2_FN(0x80A32E90u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x80A32EACu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(5) = 0x80AD0000u;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = 120;
    LFS(1, F_8_1658);
    R(3) = R(31);
    gm_set_u32(R(31) + 1904, R(0));
    R(4) = ENJF_DATA_2D9C;
    R(5) = 0;
    BL(0x80A32ED4u, fn_80030140);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = ENJF_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A32EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A32F10: daEnJimenFPakkun_c::initializeState_Wait (its StateID's, sinit) */
static void enjf_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80A32F20: daEnJimenFPakkun_c::finalizeState_Wait (its StateID's, sinit) */
static void enjf_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80A32F30: daEnJimenFPakkun_c::executeState_Wait (its StateID's, sinit) */
static void enjf_executeState_Wait(GM_CTX) {
    I2_FN(0x80A32F30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A32F58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1892);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80A32F6Cu, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80A32F74u, hle_doSpriteMovement);
        R(3) = R(31) + 492;
        BL(0x80A32F7Cu, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            LFS(0, F_0_1654);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80A32F9Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31);
    BL(0x80A32FA8u, hle_fn_3_90020);
    R(3) = gm_u32(R(31) + 1904);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1904, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENJF_SID_ATTACKREADY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A32FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A32FF0: daEnJimenFPakkun_c::initializeState_AttackReady (its StateID's, sinit) */
static void enjf_initializeState_AttackReady(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1464, (uint8_t)R(0));
}

/* 0x80A33000: daEnJimenFPakkun_c::finalizeState_AttackReady (its StateID's, sinit) */
static void enjf_finalizeState_AttackReady(GM_CTX) {
    return;
}

/* 0x80A33010: daEnJimenFPakkun_c::executeState_AttackReady (its StateID's, sinit) */
static void enjf_executeState_AttackReady(GM_CTX) {
    I2_FN(0x80A33010u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A3303Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1892);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x80A33050u, hle_HandleYSpeed);
        R(3) = R(30);
        BL(0x80A33058u, hle_doSpriteMovement);
        R(3) = R(30) + 492;
        BL(0x80A33060u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80AD0000u;
            LFS(0, F_0_1654);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = gm_u32(R(30) + 1904);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 1904, R(0));
    }
    R(3) = R(30);
    R(4) = sp + 8;
    BL(0x80A33094u, hle_fn_3_8FF40);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80A330A0u, hle_fn_3_90020);
    R(3) = R(30) + 1412;
    BL(0x80A330A8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), -1) == 0) {
            NV_R(31, 0);
        }
        R(0) = gm_u32(R(30) + 1892);
        gm_set_u32(R(30) + 1908, R(31));
        if (CMPS(R(0), 1) == 0) {
            R(0) = R(31) ^ 0x1u;
            gm_set_u32(R(30) + 1908, R(0));
        }
        if (CMPS(R(31), 0) == 0) {
            R(3) = 0x80AD0000u;
            LFS(1, F_0_1654);
            R(3) = R(30);
            R(4) = ENJF_DATA_2DAC;
            R(5) = 1;
            BL(0x80A330F8u, fn_80030140);
        } else {
            R(3) = 0x80AD0000u;
            LFS(1, F_0_1654);
            R(3) = R(30);
            R(4) = ENJF_DATA_2DC0;
            R(5) = 1;
            BL(0x80A33118u, fn_80030140);
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENJF_SID_ATTACK;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A33134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A33150: (empty; no StateID or vtable here refers to it) (by use) */
static void enjf_noop_33150(GM_CTX) {
    return;
}

/* 0x80A33160: (empty; no StateID or vtable here refers to it) (by use) */
static void enjf_noop_33160(GM_CTX) {
    return;
}

/* 0x80A33170: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, enjf_32d10, enjf_32df0, isAnimationDone__Q23m3d6fanm_cFv ..; fields + 96, + 840, + 916, + 1348, + 1892, + 1908 */
static void enjf_33170(GM_CTX) {
    I2_FN(0x80A33170u);
    gptr sp = gm_frame_sp;
    NV_R(31, ENJF_RO_1630);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A331A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1892);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x80A331B8u, hle_HandleYSpeed);
        R(3) = R(30);
        BL(0x80A331C0u, hle_doSpriteMovement);
        R(3) = R(30) + 492;
        BL(0x80A331C8u, checkFootEnm__5dBc_cFv_80072BC0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + 36);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30);
    R(4) = sp + 8;
    BL(0x80A331E4u, hle_fn_3_8FF40);
    R(3) = R(30);
    BL(0x80A331ECu, hle_fn_3_90020);
    R(3) = R(30) + 1412;
    BL(0x80A331F4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 120;
        gm_set_u32(R(30) + 1904, R(0));
        R(3) = R(30);
        LFS(1, R(31) + 36);
        R(4) = ENJF_DATA_2D9C;
        R(5) = 0;
        BL(0x80A3321Cu, fn_80030140);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = ENJF_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A33238u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3324Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 64);
    R(3) = R(30) + 1412;
    BL(0x80A3325Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 704);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A33278u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 68);
    R(3) = R(30) + 1412;
    BL(0x80A33288u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(30) + 1892);
    if (CMPS(R(0), 1) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 708);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A332B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(0) = gm_u32(R(30) + 1908);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_35 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_35 = 1;
    }
    int skip_36 = 0;
    if (!skip_35) {
        LFS(1, sp + 8);
        LFS(0, R(31) + 72);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(31, 0);
            skip_36 = 1;
        }
        if (!skip_36) {
            NV_R(31, 2);
            skip_36 = 1;
        }
    }
    if (!skip_36) {
        LFS(1, sp + 8);
        LFS(0, R(31) + 72);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(31, 1);
            skip_36 = 1;
        }
        if (!skip_36) {
            NV_R(31, 3);
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A33324u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(30) + 840);
    R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
    R(5) = R(30) + 1864;
    R(6) = 0;
    R(4) = rotl32(R(4), 8) & 0xFFFFFF00u;
    R(7) = 0;
    R(4) = (rotl32(R(3), 20) & 0xFFF00000u) | (R(4) & ~0xFFF00000u);
    R(3) = 106;
    R(0) = R(0) | R(4);
    R(4) = R(0) | 0x4u;
    BL(0x80A33350u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A33370: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void enjf_playSound_3370(GM_CTX) {
    I2_FN(0x80A33370u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A33398u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 431;
    R(6) = 0;
    BL(0x80A333ACu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A333C0: not read further (by use): no calls */
static void enjf_333c0(GM_CTX) {
    R(3) = 0;
}

/* 0x80A333D0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void enjf_playSound_33d0(GM_CTX) {
    I2_FN(0x80A333D0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A333F8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 424;
    R(6) = 0;
    BL(0x80A3340Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A33420: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void enjf_sinit(GM_CTX) {
    I2_FN(0x80A33420u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, ENJF_PROFILE);
    R(3) = R(29) + 800;
    NV_R(27, gm_u32(R(29) + 800));
    R(6) = R(29) + 812;
    R(5) = R(29) + 824;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ENJF_BSS_6D48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 908;
    R(10) = gm_u32(R(29) + 812);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 824);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A334A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, ENJF_DATA_318C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A30000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 13984;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A3350Cu, __register_global_object_809A2E40);
    R(3) = R(29) + 836;
    R(6) = R(29) + 848;
    R(5) = R(29) + 860;
    NV_R(27, gm_u32(R(29) + 836));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 944;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 848);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 860);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A3356Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 13984;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A335C8u, __register_global_object_809A2E40);
    R(3) = R(29) + 872;
    R(6) = R(29) + 884;
    R(5) = R(29) + 896;
    NV_R(27, gm_u32(R(29) + 872));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 884);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 896);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A33628u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 13984;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A33684u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* 0x80A33820: the profile's build (EN_JIMEN_PAKKUN): new daEnJimenPakkun_c, its constructor inlined (the vtable 0x80AF31D8) */
static void ejp_build(GM_CTX) {
    I2_FN(0x80A33820u);
    R(3) = 1912;
    BL(0x80A33840u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A33850u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = D_8030448C;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A33864u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A33874u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A33880u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EJP_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x80A338A8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1512;
        gm_set_u32(R(30) + 1508, R(31));
        BL(0x80A338C0u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 1676;
        BL(0x80A338C8u, hle___ct__13ActivePhysicsFv);
        R(3) = EJP_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
    }
    R(3) = R(30);
}

/* 0x80A33900: not read further (by use): calls fn_80078470; fields + 1876, + 1880, + 1908 */
static void ejp_33900(GM_CTX) {
    I2_FN(0x80A33900u);
    gptr sp = gm_frame_sp;
    R(4) = EJP_RO_16A0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1908);
    R(0) = ((int32_t)R(0) * 12);
    R(5) = R(4) + R(0);
    R(4) = gm_u32(R(4) + R(0));
    R(3) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(sp + 8, R(4));
    gm_set_u32(sp + 12, R(3));
    gm_set_u32(sp + 16, R(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        R(5) = R(4) & 0xFFu;
        LFS(1, R(31) + 1876);
        R(4) = 0;
        R(3) = gm_u32(R(3) - 25136);
        LFS(2, R(31) + 1880);
        BL(0x80A33964u, hle_fn_80078470);
    }
    R(0) = gm_u32(sp + 12);
    if (CMPS(R(0), 0) > 0) {
        R(3) = 0x80430000u;
        LFS(1, R(31) + 1876);
        R(3) = gm_u32(R(3) - 25136);
        R(5) = R(0) & 0xFFu;
        LFS(2, R(31) + 1880);
        R(4) = 1;
        BL(0x80A3398Cu, hle_fn_80078470);
    }
    R(0) = gm_u32(sp + 16);
    if (CMPS(R(0), 0) > 0) {
        R(3) = 0x80430000u;
        LFS(1, R(31) + 1876);
        R(3) = gm_u32(R(3) - 25136);
        R(5) = R(0) & 0xFFu;
        LFS(2, R(31) + 1880);
        R(4) = 2;
        BL(0x80A339B4u, hle_fn_80078470);
    }
}

/* 0x80A339D0: not read further (by use): calls fn_80030140, rndInt__8dGameComFUl, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 4 */
static void ejp_339d0(GM_CTX) {
    I2_FN(0x80A339D0u);
    R(5) = 0;
    R(4) = EJP_DATA_31CC;
    NV_R(31, EJP_RO_1688);
    NV_R(30, R(3));
    LFS(1, R(31) + 120);
    BL(0x80A33A04u, fn_80030140);
    R(3) = 10;
    BL(0x80A33A0Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 10;
    gm_set_u32(R(30) + 1904, R(0));
    R(3) = 100;
    BL(0x80A33A1Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(3) & 0x7u;
    gm_set_u32(R(30) + 1908, R(3));
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = R(30) + 492;
        R(5) = R(31) + 0;
        R(7) = R(31) + 12;
        R(6) = 0;
        BL(0x80A33A48u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
}

/* 0x80A33A60: (empty; no StateID or vtable here refers to it) (by use) */
static void ejp_noop_33a60(GM_CTX) {
    return;
}

/* 0x80A33A70: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkWall__5dBc_cFPf, fn_80096F60, CalculateDistanceFromActorsNextPosToFurthestPlayer, fn_801611C0 ..; fields + 4, + 96, + 172, + 176, + 911, + 1348, + 1904, + 1908 */
static void ejp_33a70(GM_CTX) {
    I2_FN(0x80A33A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, EJP_RO_1688);
    NV_R(30, R(3));
    BL(0x80A33A94u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A33A9Cu, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 120);
        R(3) = R(30) + 492;
        STFS(sp + 8, 0);
        R(4) = sp + 8;
        BL(0x80A33ABCu, checkWall__5dBc_cFPf_8006FA40);
    }
    R(3) = R(30);
    BL(0x80A33AC4u, hle_fn_80096F60);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 124);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30);
    R(4) = sp + 16;
    BL(0x80A33AE0u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 20);
        LFS(1, sp + 16);
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(2) = frsp(F(0));
        BL(0x80A33AFCu, hle_fn_801611C0);
        R(0) = R(3);
        R(3) = R(30) + AC_ANGLE_Y;
        R(4) = (int16_t)R(0);
        R(5) = 1536;
        BL(0x80A33B10u, hle_SmoothRotation__FPsss);
    }
    LFS(2, R(31) + 128);
    R(4) = 0;
    LFS(0, R(30) + AC_POS_Y);
    LFS(1, R(30) + AC_POS_X);
    FS(2, F(2) + F(0));
    R(3) = gm_u8(R(30) + 911);
    BL(0x80A33B2Cu, checkWater__5dBc_cFffUcPf_80075270);
    if (CMPS(R(3), 1) == 0) {
        R(0) = gm_u32(R(30) + 1904);
        if (CMPS(R(0), 0) > 0) {
            { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 1904, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A33B54u, hle_fn_3_90B30);
                R(4) = gm_u32(R(30) + 1908);
                R(3) = 40;
                R(0) = R(4) + 1;
                R(0) = R(0) & 0x7u;
                gm_set_u32(R(30) + 1908, R(0));
                BL(0x80A33B6Cu, rndInt__8dGameComFUl_800B2EE0);
                R(0) = R(3) + 30;
                gm_set_u32(R(30) + 1904, R(0));
            }
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A33B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 132);
    R(3) = R(30) + 1412;
    BL(0x80A33B94u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + 136);
        R(3) = R(30) + 1412;
        BL(0x80A33BA8u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 140);
            R(3) = R(30) + 1412;
            BL(0x80A33BBCu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(31) + 144);
                R(3) = R(30) + 1412;
                BL(0x80A33BD0u, hle_querySomething__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A33BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A33C10: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void ejp_playSound_3c10(GM_CTX) {
    I2_FN(0x80A33C10u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80A33C38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 423;
    R(6) = 0;
    BL(0x80A33C4Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A33C60: not read further (by use): calls fn_80030140 */
static void ejp_33c60(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, F_1_1700);
    R(4) = EJP_DATA_31CC;
    R(5) = 0;
    fn_80030140(ctx, base); return;
}

/* 0x80A33C80: (empty; no StateID or vtable here refers to it) (by use) */
static void ejp_noop_33c80(GM_CTX) {
    return;
}

/* 0x80A33C90: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer, fn_801611C0, SmoothRotation__FPsss, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348 */
static void ejp_33c90(GM_CTX) {
    I2_FN(0x80A33C90u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, EJP_RO_1688);
    NV_R(30, R(3));
    BL(0x80A33CB8u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 12);
        LFS(1, sp + 8);
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(2) = frsp(F(0));
        BL(0x80A33CD4u, hle_fn_801611C0);
        R(0) = R(3);
        R(3) = R(30) + AC_ANGLE_Y;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(5) = 1536;
        R(4) = (int16_t)R(0);
        BL(0x80A33CECu, hle_SmoothRotation__FPsss);
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A33D00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 132);
    R(3) = R(30) + 1412;
    BL(0x80A33D0Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + 136);
        R(3) = R(30) + 1412;
        BL(0x80A33D20u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 140);
            R(3) = R(30) + 1412;
            BL(0x80A33D34u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(31) + 144);
                R(3) = R(30) + 1412;
                BL(0x80A33D48u, hle_querySomething__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A33D64u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A33D80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ejp_sinit(GM_CTX) {
    I2_FN(0x80A33D80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, EJP_PROFILE);
    R(5) = R(29) + 752;
    R(11) = gm_u32(R(29) + 752);
    R(4) = R(29) + 764;
    R(3) = R(29) + 776;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, EJP_BSS_6E08);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 824);
    R(8) = gm_u32(R(29) + 764);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 776);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A33E00u, hle_fn_3_91260);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x80A33E10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EJP_DATA_3548);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A30000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) + 16320;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80A33E7Cu, __register_global_object_809A2E40);
    R(5) = R(29) + 788;
    R(4) = R(29) + 800;
    R(3) = R(29) + 812;
    R(11) = gm_u32(R(29) + 788);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 864);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 800);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 812);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A33ED8u, hle_fn_3_91250);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80A33EE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 16320;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80A33F48u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80A34020: not read further (by use): no calls */
static void ejp_34020(GM_CTX) {
    R(3) = D_803534AC;
}

/* 0x80A34030: not read further (by use): no calls */
static void ejp_34030(GM_CTX) {
    R(3) = D_8035346C;
}

/* 0x80A34320: the profile's build (EN_JUGEM): new daEnJugem_c, its constructor inlined (the vtable 0x80AF3618) */
static void ej_build(GM_CTX) {
    I2_FN(0x80A34320u);
    R(3) = 1832;
    BL(0x80A34344u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A34354u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1320;
        R(4) = EJ_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A34368u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A34378u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(30) + 1416);
        R(3) = R(28);
        BL(0x80A34384u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, R(30) + 1472);
        R(3) = EJ_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29);
        BL(0x80A3439Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
    }
    R(3) = R(30);
}

/* 0x80A343F0: the profile's build (EN_JUGEM_COIN): new daEnJugem_c, as 0x80A34320's (the same code) */
static void ej_build_coin(GM_CTX) {
    I2_FN(0x80A343F0u);
    R(3) = 1832;
    BL(0x80A34414u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A34424u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1320;
        R(4) = EJ_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80A34438u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A34448u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(30) + 1416);
        R(3) = R(28);
        BL(0x80A34454u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, R(30) + 1472);
        R(3) = EJ_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29);
        BL(0x80A3446Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
    }
    R(3) = R(30);
}

/* 0x80A344C0: daEnJugem_c::create (vtable 0x80AF3618 + 0x8) */
static void ej_create(GM_CTX) {
    I2_FN(0x80A344C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, EJ_RO_1728);
    NV_R(30, EJ_BSS_6E88);
    NV_R(29, R(3));
    R(0) = ld16(base, (R(3) + FB_PROF_NAME));
    gm_set_u32(R(3) + 1796, R(4));
    if (CMPU(R(0), 0x54u) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1796, R(0));
    }
    LFS(0, R(3) + 180);
    STFS(R(3) + 1788, 0);
    R(3) = R(29);
    BL(0x80A34518u, hle_fn_3_91FE0);
    R(3) = R(29);
    R(4) = sp + 8;
    R(5) = 0;
    BL(0x80A34528u, hle_fn_3_92230);
    R(5) = gm_u32(R(29) + FB_PARAM);
    R(3) = R(31) + 120;
    LFS(1, R(31) + 136);
    R(6) = 600;
    R(4) = rotl32(R(5), 16) & 0xFu;
    R(0) = gm_u32(R(29) + 1796);
    R(4) = ((int32_t)R(4) * 600);
    LFS(0, R(31) + 140);
    LFS(4, R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(5, R(31) + 120);
    LFS(2, R(3) + 12);
    LFS(3, R(3) + 8);
    STFS(R(29) + 208, 1);
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 1);
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 1);
    gm_set_u32(R(29) + 1800, R(6));
    gm_set_u32(R(29) + 1812, R(4));
    STFS(R(29) + 800, 5);
    STFS(R(29) + 804, 4);
    STFS(R(29) + 792, 3);
    STFS(R(29) + 796, 2);
    int skip_37 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 144);
        R(3) = R(29);
        STFS(R(29) + AC_SCALE_X, 0);
        R(4) = R(30) + 16;
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A345B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_37 = 1;
    }
    if (!skip_37) {
        R(0) = rotl32(R(5), 24) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = 0x80430000u;
            R(4) = gm_u32(R(4) - 25136);
            R(0) = 0;
            R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(3) = R(29);
            R(4) = R(4) + 0x90000u;
            LFS(0, R(31) + 148);
            LFS(1, R(4) + 12);
            R(4) = R(30) + 80;
            LFS(2, R(5) + 56);
            FS(1, F(0) * F(1));
            LFS(0, R(31) + 144);
            gm_set_u8(R(29) + 840, (uint8_t)R(0));
            FS(1, F(2) + F(1));
            STFS(R(29) + AC_SCALE_X, 0);
            STFS(R(29) + AC_POS_X, 1);
            STFS(R(29) + AC_SCALE_Y, 0);
            STFS(R(29) + AC_SCALE_Z, 0);
            st16(base, (R(29) + AC_ANGLE_Y), R(0));
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A34624u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_37 = 1;
        }
        if (!skip_37) {
            LFS(0, sp + 8);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(0) = 1;
                gm_set_u8(R(29) + 840, (uint8_t)R(0));
            } else {
                R(0) = 0;
                gm_set_u8(R(29) + 840, (uint8_t)R(0));
            }
            R(0) = gm_u8(R(29) + 840);
            R(3) = R(31) + 48;
            LFS(0, R(3) + 4);
            R(3) = R(31) + 112;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            STFS(R(29) + AC_SCALE_X, 0);
            R(0) = (int16_t)ld16(base, (R(3) + R(0)));
            R(3) = R(29);
            STFS(R(29) + AC_SCALE_Y, 0);
            R(4) = R(30) + 144;
            STFS(R(29) + AC_SCALE_Z, 0);
            st16(base, (R(29) + AC_ANGLE_Y), R(0));
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A34688u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = gm_u32(R(29) + 1796);
    R(5) = 0;
    if (CMPS(R(0), 1) == 0) {
        R(5) = 2;
    }
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(4) = R(29);
    R(6) = R(29) + AC_POS_X;
    R(3) = 86;
    R(5) = R(5) | R(0);
    R(7) = 0;
    R(8) = 0;
    BL(0x80A346BCu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80A346E0: daEnJugem_c::preExecute (vtable 0x80AF3618 + 0x24) */
static void ej_preExecute(GM_CTX) {
    I2_FN(0x80A346E0u);
    NV_R(31, R(3));
    BL(0x80A346F8u, beforeExecute__5dEn_cFv_80095240);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + 1804);
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u8(R(31) + 1830);
        R(3) = (int8_t)R(3);
        BL(0x80A34720u, hle_getYoshi__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 5448);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = 1;
}

/* 0x80A34760: daEnJugem_c::execute (vtable 0x80AF3618 + 0x20) */
static void ej_execute(GM_CTX) {
    I2_FN(0x80A34760u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1796);
    if (CMPS(R(0), 1) == 0) {
        R(4) = gm_u32(R(3) + 1812);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 1812, R(0));
        }
        R(0) = gm_u32(R(3) + 1812);
        if (CMPS(R(0), 1) == 0) {
            R(0) = 1;
            st16(base, (R(3) + 1080), R(0));
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A347B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A347C0u, hle_fn_3_91AC0);
    R(3) = R(31);
    BL(0x80A347C8u, hle_fn_3_91C40);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A347D4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A347F0: daEnJugem_c::draw (vtable 0x80AF3618 + 0x2C) */
static void ej_draw(GM_CTX) {
    I2_FN(0x80A347F0u);
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3480Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A34820: daEnJugem_c::doDelete (vtable 0x80AF3618 + 0x14) */
static void ej_doDelete(GM_CTX) {
    I2_FN(0x80A34820u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1768);
        BL(0x80A34848u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = ld16(base, (R(31) + 1080));
            if (CMPS(R(0), 0) == 0) {
                R(0) = 255;
                st16(base, (R(3) + 1280), R(0));
            } else {
                R(0) = 0;
                st16(base, (R(3) + 1280), R(0));
            }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A34890: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916, + 1124 (by use) */
static void ej_calcModel_4890(GM_CTX) {
    I2_FN(0x80A34890u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    LFS(2, R(3) + AC_POS_X);
    R(12) = gm_u32(R(12) + 40);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A348E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EJ_SID_CLOUDMOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A34900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1804);
        if (CMPS(R(0), 1) == 0) {
            R(0) = (int16_t)ld16(base, sp + 22);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
            st16(base, sp + 22, R(0));
        }
    }
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A3493Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A34950u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A34964u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A34978u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 124;
    BL(0x80A34984u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1352;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A349A8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80A349B4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1352;
    R(5) = sp + 56;
    R(4) = 0;
    BL(0x80A349C4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 100);
    LFS(1, sp + 84);
    LFS(0, sp + 68);
    STFS(R(31) + 1772, 0);
    STFS(R(31) + 1776, 1);
    STFS(R(31) + 1780, 2);
}

/* 0x80A349F0: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void ej_effect_49f0(GM_CTX) {
    R(5) = R(3);
    R(3) = EJ_DATA_35C8;
    R(4) = 0;
    R(5) = R(5) + 1772;
    R(6) = 0;
    R(7) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x80A34A10: not read further (by use): no calls; fields + 1472, + 1800 */
static void ej_34a10(GM_CTX) {
    R(0) = gm_u32(R(3) + 1800);
    if (CMPS(R(0), 90) < 0) return;
    R(12) = gm_u32(R(3) + 1472);
    R(4) = EJ_DATA_35D8;
    R(6) = R(3) + AC_POS_X;
    R(12) = gm_u32(R(12) + 160);
    R(8) = R(3) + AC_SCALE_X;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80A34A48: (empty; no StateID or vtable here refers to it) (by use) */
static void ej_noop_34a48(GM_CTX) {
    return;
}

/* 0x80A34A50: not read further (by use): no calls */
static void ej_34a50(GM_CTX) {
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(3) = gm_u32(R(3) - 25088);
    R(4) = R(4) + 0x90000u;
    LFS(0, R(4) - 344);
    LFS(1, R(3) + 56);
    FS(1, F(1) - F(0));
}

/* 0x80A34A80: not read further (by use): calls fn_8004A6A0, ej_effect_49f0; fields + 96, + 916 */
static void ej_34a80(GM_CTX) {
    I2_FN(0x80A34A80u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A34ABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EJ_SID_CLOUDWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A34AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A34AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u8(R(3) + 0));
        R(6) = 0;
        R(3) = R(29);
        R(4) = R(28);
        NV_R(31, (int8_t)R(31));
        R(0) = rotl32(R(31), 1) & 0xFFFFFFFEu;
        R(5) = R(28) + R(0);
        st16(base, (R(5) + 1284), R(6));
        BL(0x80A34B1Cu, hle_fn_8004A6A0);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u8(R(28) + 1830, (uint8_t)R(31));
            R(3) = R(28);
            gm_set_u32(R(28) + 1804, R(30));
            BL(0x80A34B34u, hle_fn_3_91C20);
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EJ_SID_CLOUDMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A34B50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A34B80: daEnJugem_c::Normal_VsPlHitCheck (vtable 0x80AF3618 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ej_Normal_VsPlHitCheck(GM_CTX) {
    R(4) = gm_u32(R(5) + 4);
    if (CMPS(R(4), 0) == 0) return;
    R(5) = 0;
    hle_fn_3_91CB0(ctx, base); return;
}

/* 0x80A34B94: (empty; no StateID or vtable here refers to it) (by use) */
static void ej_noop_34b94(GM_CTX) {
    return;
}

/* 0x80A34BA0: daEnJugem_c::Normal_VsYoshiHitCheck (vtable 0x80AF3618 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ej_Normal_VsYoshiHitCheck(GM_CTX) {
    R(4) = gm_u32(R(5) + 4);
    if (CMPS(R(4), 0) == 0) return;
    R(5) = 1;
    hle_fn_3_91CB0(ctx, base); return;
}

/* 0x80A34BB4: (empty; no StateID or vtable here refers to it) (by use) */
static void ej_noop_34bb4(GM_CTX) {
    return;
}

/* 0x80A34BC0: daEnJugem_c::hitCallback_HipAttk (vtable 0x80AF3618 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ej_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A34BC0u);
    BL(0x80A34BD0u, hle_fn_3_91DB0);
    R(3) = 1;
}

/* 0x80A34BF0: daEnJugem_c::hitCallback_YoshiHipAttk (vtable 0x80AF3618 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ej_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A34BF0u);
    BL(0x80A34C00u, hle_fn_3_91DD0);
    R(3) = 1;
}

/* 0x80A34C20: not read further (by use): calls fn_801625B0, fn_801625D0, ej_34d30 */
static void ej_34c20(GM_CTX) {
    I2_FN(0x80A34C20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    NV_R(29, 0);
    NV_R(28, 0);
    BL(0x80A34C44u, hle_fn_801625B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, 1);
        NV_R(30, 0x80B10000u);
        NV_R(31, 0x80B10000u);
        for (;;) {
            if (CMPS(R(27), 0) == 0) break;
            GM_LOOP();
            R(12) = gm_u32(R(27) + 916);
            R(3) = R(27) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A34C74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(30) + 28884;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A34C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            int skip_38 = 0;
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(27) + 916);
                R(3) = R(27) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A34CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(31) + 28820;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A34CC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 2068);
                    if (CMPS(R(0), 0) == 0) skip_38 = 1;
                }
            }
            if (!skip_38) {
                NV_R(28, 1);
            }
            R(3) = R(27);
            BL(0x80A34CE8u, hle_fn_801625D0);
            NV_R(27, R(3));
        }
    }
    if (CMPS(R(29), 0) != 0) {
        if (CMPS(R(28), 0) == 0) {
            R(11) = sp + 32;
            return;
        }
    }
    R(3) = R(26);
    BL(0x80A34D0Cu, hle_fn_3_91F60);
    R(11) = sp + 32;
}

/* 0x80A34D30: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 96 */
static void ej_34d30(GM_CTX) {
    I2_FN(0x80A34D30u);
    R(5) = EJ_RO_1760;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x80A34D58u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80A34D60u, hle_ActivePhysics_AddToList);
    R(3) = 0x80AD0000u;
    LFS(0, F_0_17B0);
    R(3) = R(31);
    STFS(R(31) + AC_SPEED_X, 0);
    R(4) = EJ_SID_CLOUDWAIT;
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A34D90u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A34DB0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ej_createModel_4db0(GM_CTX) {
    I2_FN(0x80A34DB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EJ_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A34DF0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 56;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 72;
    R(3) = R(3) + 4;
    BL(0x80A34E08u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(31) + 80;
    BL(0x80A34E18u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 16;
    R(5) = R(29) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A34E3Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x80A34E44u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = R(31) + 88;
    BL(0x80A34E50u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x80A34E74u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1416;
    R(4) = R(29) + 1352;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80A34E8Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1352;
    LFS(1, F_1_17C0);
    R(4) = R(29) + 1416;
    BL(0x80A34EA0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1320;
    BL(0x80A34EA8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A34ED0: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_800B30C0; fields + 172 */
static void ej_34ed0(GM_CTX) {
    I2_FN(0x80A34ED0u);
    NV_R(30, R(3));
    R(3) = (int8_t)R(4);
    BL(0x80A34EF0u, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    BL(0x80A34EF8u, fn_800B30C0);
    R(3) = 0x80AD0000u;
    LFS(3, R(31) + 172);
    LFS(0, F_24);
    FS(2, F(1) - F(0));
    cr_fcmp(ctx, 0, F(3), F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    int skip_39 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_39 = 1;
    }
    int skip_41 = 0;
    if (!skip_39) {
        FS(0, F(0) + F(1));
        LFS(1, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 1;
            skip_41 = 1;
        }
        if (!skip_41) {
            R(0) = 0;
            skip_41 = 1;
        }
    }
    if (!skip_41) {
        FS(0, F(0) + F(1));
        if (wm_fge(GM_PASS, 3, 0)) {
            LFS(0, R(30) + AC_POS_X);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 1)) {
                R(0) = 1;
                skip_41 = 1;
            }
            if (!skip_41) {
                R(0) = 0;
                skip_41 = 1;
            }
        }
        if (!skip_41) {
            LFS(0, R(30) + AC_POS_X);
            cr_fcmp(ctx, 0, F(0), F(1));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 2) & 0x1u;
        }
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = EJ_RO_1790;
    LFS(0, R(3) + R(0));
    STFS(R(30) + AC_SPEED_MAX_X, 0);
}

/* 0x80A34FA0: not read further (by use): no calls; fields + 1800, + 1826 */
static void ej_34fa0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1800);
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 1800, R(0));
    if (CMPS(R(0), 90) < 0) {
        R(0) = ld16(base, (R(3) + 1826));
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(3) + 292, (uint8_t)R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(3) + 292, (uint8_t)R(0));
        }
        R(0) = gm_u32(R(3) + 1800);
        R(4) = ld16(base, (R(3) + 1826));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(4) + 1;
        st16(base, (R(3) + 1826), R(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A35000: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void ej_35000(GM_CTX) {
    I2_FN(0x80A35000u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = sp + 8;
    BL(0x80A35024u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) == 0) {
        if (CMPS(R(30), 0) != 0) {
            R(4) = 0x80AD0000u;
            LFS(0, F_0_17B0);
            STFS(R(30) + 0, 0);
        }
        if (CMPS(R(31), 0) == 0) {
            return;
        }
        R(4) = 0x80AD0000u;
        LFS(0, F_0_17B0);
        STFS(R(31) + 0, 0);
        return;
    }
    if (CMPS(R(30), 0) != 0) {
        LFS(0, sp + 8);
        STFS(R(30) + 0, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        LFS(0, sp + 12);
        STFS(R(31) + 0, 0);
    }
}

/* 0x80A35090: not read further (by use): calls SmoothRotation__FPsss, fn_801611C0, fn_8015F2E0; fields + 232, + 258 */
static void ej_35090(GM_CTX) {
    I2_FN(0x80A35090u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(0, F_0_1758);
    LFS(3, F_0_17B0);
    NV_R(31, R(3));
    cr_fcmp(ctx, 0, F(0), F(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 232);
        cr_fcmp(ctx, 0, F(0), F(3));
        if (CR_BIT(ctx, 0)) {
            R(4) = 16384;
        } else {
            R(4) = -16384;
        }
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        R(5) = 256;
        BL(0x80A350E8u, hle_SmoothRotation__FPsss);
        R(0) = (int16_t)ld16(base, sp + 8);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    } else {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
        BL(0x80A350FCu, hle_fn_801611C0);
        R(0) = R(3);
        R(3) = R(31) + AC_ANGLE_Y;
        R(4) = (int16_t)R(0);
        R(5) = 16;
        R(6) = 512;
        BL(0x80A35114u, hle_fn_8015F2E0);
    }
}

/* 0x80A35130: daEnJugem_c::initializeState_EntryBlock (its StateID's, sinit) */
static void ej_initializeState_EntryBlock(GM_CTX) {
    I2_FN(0x80A35130u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, EJ_RO_1728);
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 24120);
    R(5) = gm_u32(R(5) - 24936);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(5) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(30) + 841);
    R(5) = 0;
    BL(0x80A3518Cu, hle_fn_8008E410);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x80A3519Cu, hle_Delete__7fBase_cFv);
        return;
    }
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(4) = rotl32(R(4), 12) & 0xFu;
    { uint32_t ea_ = (R(31) + 176); FU(4) = ld64(base, ea_); }
    R(4) = R(4) + 10;
    gm_set_u32(sp + 20, R(4));
    LFS(1, R(31) + 160);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(0));
    FS(2, F(0) - F(4));
    LFS(0, R(30) + AC_POS_Y);
    gm_set_u32(sp + 32, R(0));
    FS(3, F(1) * F(2));
    STFS(R(30) + 1784, 3);
    R(0) = ld16(base, (R(3) + 2));
    gm_set_u32(sp + 28, R(0));
    R(0) = ld16(base, (R(3) + 6));
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    FS(2, F(1) - F(4));
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    FS(1, F(1) - F(4));
    FS(1, F(2) - F(1));
    FS(1, F(3) + F(1));
    STFS(R(30) + 1784, 1);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u8(R(30) + 1828, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(30) + 1828, (uint8_t)R(0));
    }
    R(3) = R(30);
    R(4) = sp + 12;
    R(5) = sp + 8;
    BL(0x80A35238u, hle_fn_3_92230);
    LFS(1, sp + 12);
    R(3) = R(30);
    LFS(2, sp + 8);
    BL(0x80A35248u, hle_fn_3_922C0);
    R(0) = gm_u8(R(30) + 1828);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 164);
        STFS(R(30) + AC_SPEED_Y, 0);
    } else {
        LFS(0, R(31) + 168);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = 0;
    gm_set_u32(R(30) + 1816, R(0));
}

/* 0x80A35290: daEnJugem_c::finalizeState_EntryBlock (its StateID's, sinit) */
static void ej_finalizeState_EntryBlock(GM_CTX) {
    return;
}

/* 0x80A352A0: daEnJugem_c::executeState_EntryBlock (its StateID's, sinit) */
static void ej_executeState_EntryBlock(GM_CTX) {
    I2_FN(0x80A352A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EJ_RO_1728);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1816);
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(3) + 220);
        R(4) = R(31) + 48;
        LFS(1, R(31) + 184);
        LFS(0, R(4) + 4);
        FS(1, F(2) + F(1));
        STFS(R(3) + 220, 1);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 1;
            STFS(R(3) + 220, 0);
            gm_set_u32(R(3) + 1816, R(0));
        }
        LFS(0, R(3) + 220);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 0);
        return;
    }
    R(4) = sp + 12;
    R(5) = sp + 8;
    BL(0x80A35318u, hle_fn_3_92230);
    R(3) = R(30);
    BL(0x80A35320u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x80A35328u, hle_fn_3_91C80);
    LFS(0, R(30) + AC_POS_X);
    R(3) = R(30);
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_X, 0);
    LFS(1, sp + 12);
    LFS(2, sp + 8);
    BL(0x80A35344u, hle_fn_3_922C0);
    R(0) = gm_u8(R(30) + 1828);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_42 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 1784);
        LFS(0, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            skip_42 = 1;
        }
        if (!skip_42) {
            R(3) = 1;
            skip_42 = 1;
        }
    }
    if (!skip_42) {
        LFS(1, R(30) + 1784);
        LFS(0, R(30) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
        }
    }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 136);
        LFS(0, R(30) + 1784);
        R(3) = R(30);
        STFS(R(30) + AC_SPEED_Y, 1);
        R(4) = EJ_SID_MOVE;
        STFS(R(30) + AC_POS_Y, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A353B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x80A353BCu, hle_fn_3_91E50);
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A353D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A353F0: daEnJugem_c::initializeState_EntryJugem (its StateID's, sinit) */
static void ej_initializeState_EntryJugem(GM_CTX) {
    I2_FN(0x80A353F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = EJ_RO_1728;
    R(0) = 0;
    LFS(0, R(5) + 188);
    gm_set_u8(R(3) + 1831, (uint8_t)R(0));
    R(4) = gm_u32(R(4) - 25088);
    LFS(1, R(4) + 64);
    LFS(2, R(4) + 56);
    FS(0, F(1) * F(0));
    LFS(1, R(3) + AC_POS_X);
    FS(0, F(2) + F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = R(5) + 104;
        LFS(0, R(4) + 4);
        STFS(R(3) + 244, 0);
    } else {
        LFS(0, R(5) + 104);
        STFS(R(3) + 244, 0);
    }
    LFS(1, R(5) + 196);
    R(4) = R(3);
    LFS(0, R(3) + 180);
    LFS(3, R(3) + 244);
    FS(2, F(1) + F(0));
    LFS(1, R(5) + 200);
    FU(4) = FU(3) ^ 0x8000000000000000ull;
    LFS(3, R(5) + 192);
    LFS(0, R(5) + 204);
    FS(1, F(2) * F(1));
    STFS(R(3) + 232, 4);
    STFS(R(3) + 284, 3);
    STFS(R(3) + 1792, 1);
    STFS(R(3) + 180, 0);
    R(3) = sp + 16;
    BL(0x80A35490u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = sp + 16;
    BL(0x80A354A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 440;
    R(6) = 0;
    BL(0x80A354B8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A354D0: daEnJugem_c::finalizeState_EntryJugem (its StateID's, sinit) */
static void ej_finalizeState_EntryJugem(GM_CTX) {
    return;
}

/* 0x80A354E0: daEnJugem_c::executeState_EntryJugem (its StateID's, sinit) */
static void ej_executeState_EntryJugem(GM_CTX) {
    I2_FN(0x80A354E0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    R(5) = sp + 8;
    NV_R(31, EJ_RO_1728);
    NV_R(30, R(3));
    BL(0x80A35514u, hle_fn_3_92230);
    R(3) = R(30);
    BL(0x80A3551Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A35524u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x80A3552Cu, hle_fn_3_91C80);
    LFS(3, R(30) + AC_POS_X);
    LFS(2, R(30) + AC_SPEED_X);
    LFS(0, R(30) + AC_SPEED_MAX_X);
    FS(1, F(3) + F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(30) + AC_POS_X, 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(30) + 1831);
        if (CMPU(R(3), 0x3u) < 0) {
            R(0) = R(3) + 1;
            gm_set_u8(R(30) + 1831, (uint8_t)R(0));
        }
        R(3) = 0x80430000u;
        LFS(0, R(31) + 188);
        R(3) = gm_u32(R(3) - 25088);
        LFS(1, R(30) + AC_POS_X);
        LFS(2, R(3) + 64);
        LFS(3, R(3) + 56);
        FS(0, F(2) * F(0));
        FS(0, F(3) + F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31) + 104;
            LFS(0, R(3) + 4);
            STFS(R(30) + AC_SPEED_MAX_X, 0);
        } else {
            LFS(0, R(31) + 104);
            STFS(R(30) + AC_SPEED_MAX_X, 0);
        }
        LFS(0, R(30) + AC_ACCEL_F);
        LFS(1, R(31) + 208);
        FS(0, F(0) - F(1));
        STFS(R(30) + AC_ACCEL_F, 0);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_ACCEL_F, 1);
        }
    }
    LFS(1, sp + 12);
    R(3) = R(30);
    LFS(2, sp + 8);
    BL(0x80A355C8u, hle_fn_3_922C0);
    LFS(2, R(30) + AC_POS_Z);
    LFS(1, R(30) + 1792);
    LFS(0, R(30) + 1788);
    FS(1, F(2) + F(1));
    LFS(31, R(30) + AC_SCALE_X);
    LFS(2, R(31) + 200);
    STFS(R(30) + AC_POS_Z, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(31, F(31) + F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(30) + AC_POS_Z, 0);
    }
    R(3) = R(31) + 48;
    LFS(0, R(3) + 4);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(30) + 1831);
        FU(31) = FU(0);
        if (CMPU(R(0), 0x3u) == 0) {
            LFS(0, R(30) + 1788);
            STFS(R(30) + AC_POS_Z, 0);
            R(3) = R(30);
            R(4) = EJ_SID_MOVE;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3563Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    BL(0x80A35644u, hle_fn_3_91E50);
    STFS(R(30) + AC_SCALE_X, 31);
    R(3) = R(30) + 1352;
    STFS(R(30) + AC_SCALE_Y, 31);
    STFS(R(30) + AC_SCALE_Z, 31);
    R(12) = gm_u32(R(30) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A35664u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A35690: daEnJugem_c::initializeState_Move (its StateID's, sinit) */
static void ej_initializeState_Move(GM_CTX) {
    I2_FN(0x80A35690u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    R(5) = sp + 8;
    NV_R(30, R(3));
    BL(0x80A356B4u, hle_fn_3_92230);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A356CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u8(R(3) + 0));
        R(4) = R(30);
        R(3) = R(30) + 492;
        R(5) = EJ_RO_1784;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A356ECu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(3) = R(30);
        R(4) = (int8_t)R(31);
        BL(0x80A356F8u, hle_fn_3_92100);
        R(3) = 0x80AD0000u;
        LFS(0, F_0_0234375);
        STFS(R(30) + AC_ACCEL_F, 0);
    }
}

/* 0x80A35720: daEnJugem_c::finalizeState_Move (its StateID's, sinit) */
static void ej_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80A35730: daEnJugem_c::executeState_Move (its StateID's, sinit) */
static void ej_executeState_Move(GM_CTX) {
    I2_FN(0x80A35730u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    R(5) = sp + 8;
    NV_R(30, R(3));
    BL(0x80A35754u, hle_fn_3_92230);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3576Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(30);
    BL(0x80A35778u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A35780u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x80A35788u, hle_fn_3_91C80);
    LFS(0, R(30) + AC_POS_X);
    R(3) = R(30) + 492;
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_X, 0);
    BL(0x80A3579Cu, checkFoot__5dBc_cFv_8006DB30);
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, R(30) + AC_SPEED_MAX_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = (int8_t)R(31);
        BL(0x80A357B8u, hle_fn_3_92100);
    }
    LFS(1, sp + 12);
    R(3) = R(30);
    LFS(2, sp + 8);
    BL(0x80A357C8u, hle_fn_3_922C0);
    R(0) = gm_u32(R(30) + 1796);
    if (CMPS(R(0), 1) == 0) {
        R(0) = ld16(base, (R(30) + 1080));
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EJ_SID_ESCAPE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A357FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = ld16(base, (R(30) + 1080));
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EJ_SID_ESCAPE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A35834u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(30);
    BL(0x80A35840u, hle_fn_3_91E50);
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A35854u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A35870: daEnJugem_c::initializeState_Escape (its StateID's, sinit) */
static void ej_initializeState_Escape(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, F_0_0234375);
    LFS(0, F_2_17D0);
    STFS(R(3) + AC_ACCEL_F, 1);
    STFS(R(3) + AC_SPEED_MAX_X, 0);
}

/* 0x80A35890: daEnJugem_c::finalizeState_Escape (its StateID's, sinit) */
static void ej_finalizeState_Escape(GM_CTX) {
    return;
}

/* 0x80A358A0: daEnJugem_c::executeState_Escape (its StateID's, sinit) */
static void ej_executeState_Escape(GM_CTX) {
    I2_FN(0x80A358A0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    R(5) = sp + 8;
    NV_R(31, R(3));
    BL(0x80A358C0u, hle_fn_3_92230);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A358D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80A358E0u, hle_HandleXSpeed);
        R(3) = R(31);
        BL(0x80A358E8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(31);
        BL(0x80A358F0u, hle_fn_3_91C80);
        LFS(0, R(31) + AC_POS_X);
        R(3) = R(31) + 492;
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_X, 0);
        BL(0x80A35904u, checkFoot__5dBc_cFv_8006DB30);
        LFS(1, sp + 12);
        R(3) = R(31);
        LFS(2, sp + 8);
        BL(0x80A35914u, hle_fn_3_922C0);
        R(3) = R(31);
        BL(0x80A3591Cu, hle_fn_3_91E50);
        R(12) = gm_u32(R(31) + 1352);
        R(3) = R(31) + 1352;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A35930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A35950: daEnJugem_c::initializeState_CloudWait (its StateID's, sinit) */
static void ej_initializeState_CloudWait(GM_CTX) {
    R(4) = -1;
    R(0) = 96;
    gm_set_u8(R(3) + 1830, (uint8_t)R(4));
    st16(base, (R(3) + 1824), R(0));
}

/* 0x80A35970: daEnJugem_c::finalizeState_CloudWait (its StateID's, sinit) */
static void ej_finalizeState_CloudWait(GM_CTX) {
    return;
}

/* 0x80A35980: daEnJugem_c::executeState_CloudWait (its StateID's, sinit) */
static void ej_executeState_CloudWait(GM_CTX) {
    I2_FN(0x80A35980u);
    gptr sp = gm_frame_sp;
    NV_R(31, EJ_RO_1728);
    NV_R(30, R(3));
    BL(0x80A359A4u, hle_fn_3_921D0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A359B8u, hle_Delete__13dStageActor_cFUc);
        return;
    }
    R(3) = R(31) + 48;
    LFS(2, R(30) + AC_SCALE_X);
    LFS(1, R(3) + 4);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 212);
        FS(2, F(2) + F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        if (CR_BIT(ctx, 1)) {
            FU(2) = FU(1);
        }
        STFS(R(30) + AC_SCALE_X, 2);
        STFS(R(30) + AC_SCALE_Y, 2);
        STFS(R(30) + AC_SCALE_Z, 2);
    }
    LFS(1, R(31) + 136);
    LFS(0, R(30) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(31) + 216);
        R(3) = R(30) + AC_SPEED_X;
        BL(0x80A35A0Cu, fn_8015F470);
    }
    LFS(1, R(31) + 136);
    LFS(0, R(30) + AC_SPEED_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(31) + 216);
        R(3) = R(30) + AC_SPEED_Y;
        BL(0x80A35A28u, fn_8015F470);
    }
    R(3) = R(30);
    BL(0x80A35A30u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + 136);
    LFS(0, R(30) + AC_SPEED_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1808);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25280);
            R(0) = gm_u32(R(3) + 56);
            if (CMPS(R(0), 0) != 0) {
                LFS(1, R(30) + AC_POS_Y);
                LFS(0, R(31) + 220);
                FS(0, F(1) - F(0));
                STFS(R(30) + AC_POS_Y, 0);
            } else {
                LFS(1, R(30) + AC_POS_Y);
                LFS(0, R(31) + 220);
                FS(0, F(1) + F(0));
                STFS(R(30) + AC_POS_Y, 0);
            }
        }
    }
    R(3) = ld16(base, (R(30) + 1824));
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        st16(base, (R(30) + 1824), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        R(4) = 0;
        R(5) = 192;
        BL(0x80A35AB4u, hle_SmoothRotation__FPsss);
        R(0) = (int16_t)ld16(base, sp + 8);
        st16(base, (R(30) + AC_ANGLE_Y), R(0));
    }
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A35AD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A35AF0: daEnJugem_c::initializeState_CloudMove (its StateID's, sinit) */
static void ej_initializeState_CloudMove(GM_CTX) {
    I2_FN(0x80A35AF0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1804);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u8(R(3) + 1830);
        R(3) = (int8_t)R(3);
        BL(0x80A35B20u, hle_getPlayer__9daPyMng_cFi);
        NV_R(31, R(3));
    } else {
        R(3) = gm_u8(R(3) + 1830);
        R(3) = (int8_t)R(3);
        BL(0x80A35B34u, hle_getYoshi__9daPyMng_cFi);
        NV_R(31, R(3));
    }
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80A35B44u, hle_fn_8004A7B0);
    LFS(0, sp + 8);
    R(3) = 0x80AD0000u;
    STFS(R(30) + AC_POS_X, 0);
    R(0) = 1;
    LFS(0, F_M1_5_1808);
    LFS(1, sp + 12);
    STFS(R(30) + AC_POS_Y, 1);
    LFS(1, sp + 16);
    STFS(R(30) + AC_POS_Z, 1);
    R(3) = (int16_t)ld16(base, (R(31) + 256));
    st16(base, (R(30) + AC_ANGLE_X), R(3));
    R(3) = (int16_t)ld16(base, (R(31) + 258));
    st16(base, (R(30) + AC_ANGLE_Y), R(3));
    R(3) = (int16_t)ld16(base, (R(31) + 260));
    st16(base, (R(30) + AC_ANGLE_Z), R(3));
    R(3) = gm_u8(R(31) + 840);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    STFS(R(30) + AC_SPEED_Y, 0);
    gm_set_u32(R(30) + 1808, R(0));
}

/* 0x80A35BB0: daEnJugem_c::finalizeState_CloudMove (its StateID's, sinit) */
static void ej_finalizeState_CloudMove(GM_CTX) {
    I2_FN(0x80A35BB0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1804);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u8(R(3) + 1830);
        R(3) = (int8_t)R(3);
        BL(0x80A35BDCu, hle_getPlayer__9daPyMng_cFi);
    } else {
        R(3) = gm_u8(R(3) + 1830);
        R(3) = (int8_t)R(3);
        BL(0x80A35BECu, hle_getYoshi__9daPyMng_cFi);
    }
    if (CMPS(R(3), 0) != 0) {
        BL(0x80A35BF8u, hle_fn_8004A790);
    }
    R(0) = -1;
    gm_set_u8(R(31) + 1830, (uint8_t)R(0));
}

/* 0x80A35C20: daEnJugem_c::executeState_CloudMove (its StateID's, sinit) */
static void ej_executeState_CloudMove(GM_CTX) {
    I2_FN(0x80A35C20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(0) = gm_u32(R(3) + 1804);
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, EJ_RO_1728);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(3) + 1830);
        R(3) = (int8_t)R(3);
        BL(0x80A35C58u, hle_getPlayer__9daPyMng_cFi);
        NV_R(30, R(3));
    } else {
        R(3) = gm_u8(R(3) + 1830);
        R(3) = (int8_t)R(3);
        BL(0x80A35C6Cu, hle_getYoshi__9daPyMng_cFi);
        NV_R(30, R(3));
    }
    if (CMPS(R(30), 0) == 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EJ_SID_CLOUDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A35C94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 96;
        return;
    }
    R(3) = R(29);
    NV_R(28, R(30) + 492);
    BL(0x80A35CA4u, hle_fn_3_921D0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A35CB8u, hle_Delete__13dStageActor_cFUc);
        R(11) = sp + 96;
        return;
    }
    R(3) = gm_u32(R(30) + 4104);
    R(0) = gm_u32(R(29) + 0);
    if (CMPS(R(3), R(0)) != 0) {
        R(3) = R(29);
        BL(0x80A35CD4u, hle_fn_3_91C20);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EJ_SID_CLOUDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A35CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 96;
        return;
    }
    LFS(2, R(29) + AC_SCALE_X);
    LFS(0, R(31) + 152);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(31) + 212);
        R(3) = R(31) + 48;
        LFS(0, R(3) + 4);
        FS(2, F(2) + F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(2) = FU(0);
        }
        STFS(R(29) + AC_SCALE_X, 2);
        STFS(R(29) + AC_SCALE_Y, 2);
        STFS(R(29) + AC_SCALE_Z, 2);
    }
    R(3) = R(28);
    BL(0x80A35D34u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 136);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + AC_SPEED_Y, 0);
            R(3) = R(28);
            BL(0x80A35D58u, getFootAttr__5dBc_cFv_80070720);
            R(0) = R(3) & 0xFFFFu;
            if (CMPU(R(0), 0x3u) == 0) {
                LFS(0, R(30) + 176);
                R(0) = 0x43300000u;
                gm_set_u32(sp + 64, R(0));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (R(31) + 264); FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 60);
                R(0) = R(0) & 0xFFFFFFF0u;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 68, R(0));
                { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
                FS(0, F(0) - F(1));
                STFS(R(29) + AC_POS_Y, 0);
            } else {
                R(4) = R(30);
                R(3) = sp + 44;
                BL(0x80A35DA8u, hle_fn_8004A7B0);
                LFS(0, sp + 48);
                STFS(R(29) + AC_POS_Y, 0);
            }
        }
    }
    R(0) = gm_u32(R(30) + 4308);
    R(0) = R(0) & 0x60u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 136);
        R(4) = R(30);
        STFS(R(29) + AC_SPEED_X, 0);
        R(3) = sp + 32;
        BL(0x80A35DD0u, hle_fn_8004A7B0);
        LFS(0, sp + 32);
        STFS(R(29) + AC_POS_X, 0);
    }
    R(0) = gm_u32(R(30) + 4308);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 136);
        R(4) = R(30);
        STFS(R(29) + AC_SPEED_Y, 0);
        R(3) = sp + 20;
        BL(0x80A35DF8u, hle_fn_8004A7B0);
        LFS(0, sp + 24);
        STFS(R(29) + AC_POS_Y, 0);
    }
    R(0) = ld16(base, (R(30) + 3752));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_45 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_45 = 1;
    }
    int skip_46 = 0;
    if (!skip_45) {
        R(3) = R(30) + 3748;
        BL(0x80A35E14u, hle_fn_8005E4F0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_44 = 0;
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(31) + 236);
            LFS(0, R(31) + 240);
            STFS(R(29) + AC_ACCEL_Y, 1);
            STFS(R(29) + AC_MAX_FALL_SPEED, 0);
            skip_44 = 1;
        }
        if (!skip_44) {
            R(3) = R(30) + 3748;
            BL(0x80A35E38u, hle_fn_8005E500);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 236);
                LFS(0, R(31) + 244);
                STFS(R(29) + AC_ACCEL_Y, 1);
                STFS(R(29) + AC_MAX_FALL_SPEED, 0);
                skip_44 = 1;
            }
            if (!skip_44) {
                LFS(1, R(31) + 248);
                LFS(0, R(31) + 252);
                STFS(R(29) + AC_ACCEL_Y, 1);
                STFS(R(29) + AC_MAX_FALL_SPEED, 0);
            }
        }
        R(3) = R(30) + 3748;
        BL(0x80A35E6Cu, hle_fn_8005E510);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(31) + 256);
            R(0) = 1;
            LFS(0, R(31) + 164);
            gm_set_u8(R(29) + 840, (uint8_t)R(0));
            STFS(R(29) + AC_ACCEL_F, 1);
            STFS(R(29) + AC_SPEED_MAX_X, 0);
            skip_46 = 1;
        }
        if (!skip_46) {
            R(3) = R(30) + 3748;
            BL(0x80A35E98u, hle_fn_8005E520);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 256);
                R(0) = 0;
                LFS(0, R(31) + 168);
                gm_set_u8(R(29) + 840, (uint8_t)R(0));
                STFS(R(29) + AC_ACCEL_F, 1);
                STFS(R(29) + AC_SPEED_MAX_X, 0);
                skip_46 = 1;
            }
            if (!skip_46) {
                LFS(1, R(31) + 216);
                LFS(0, R(31) + 136);
                STFS(R(29) + AC_ACCEL_F, 1);
                STFS(R(29) + AC_SPEED_MAX_X, 0);
                skip_46 = 1;
            }
        }
    }
    if (!skip_46) {
        LFS(3, R(31) + 216);
        LFS(2, R(31) + 248);
        LFS(1, R(31) + 136);
        LFS(0, R(31) + 252);
        STFS(R(29) + AC_ACCEL_F, 3);
        STFS(R(29) + AC_ACCEL_Y, 2);
        STFS(R(29) + AC_SPEED_MAX_X, 1);
        STFS(R(29) + AC_MAX_FALL_SPEED, 0);
    }
    R(0) = gm_u32(R(29) + 1804);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(29) + 840);
        R(4) = R(31) + 228;
        R(3) = R(29) + AC_ANGLE_Y;
        R(5) = 512;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x80A35F18u, hle_fn_8015F340);
    } else {
        NV_R(28, gm_u8(R(29) + 840));
        R(3) = R(30);
        NV_R(27, 1024);
        R(4) = 176;
        BL(0x80A35F30u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, gm_u8(R(30) + 5440));
            NV_R(27, 2048);
        }
        R(0) = rotl32(R(28), 1) & 0x1FEu;
        R(3) = R(31) + 232;
        R(4) = (int16_t)ld16(base, (R(3) + R(0)));
        R(5) = R(27);
        R(3) = R(29) + AC_ANGLE_Y;
        BL(0x80A35F58u, hle_fn_8015F340);
    }
    R(3) = R(29);
    BL(0x80A35F60u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80A35F68u, hle_fn_8006CE70);
    R(3) = R(29);
    BL(0x80A35F70u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    LFS(0, R(29) + AC_POS_X);
    R(3) = gm_u32(R(3) - 25088);
    LFS(2, R(3) + 56);
    cr_fcmp(ctx, 0, F(2), F(0));
    int skip_47 = 0;
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, R(31) + 136);
        STFS(R(29) + AC_POS_X, 2);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_47 = 1;
        }
        if (!skip_47) {
            STFS(R(29) + AC_SPEED_X, 0);
            skip_47 = 1;
        }
    }
    if (!skip_47) {
        LFS(1, R(3) + 64);
        FS(2, F(2) + F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(29) + AC_SPEED_X);
            LFS(0, R(31) + 136);
            STFS(R(29) + AC_POS_X, 2);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                STFS(R(29) + AC_SPEED_X, 0);
            }
        }
    }
    R(3) = gm_u32(R(30) + 4308);
    R(0) = R(3) & 0x80000u;
    CR0(ctx, R(0));
    int skip_43 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x100000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_43 = 1;
    }
    if (!skip_43) {
        LFS(0, R(31) + 136);
        R(4) = R(30);
        STFS(R(29) + AC_SPEED_X, 0);
        R(3) = sp + 8;
        BL(0x80A35FF4u, hle_fn_8004A7B0);
        LFS(0, sp + 8);
        STFS(R(29) + AC_POS_X, 0);
    }
    R(3) = 0x80430000u;
    LFS(1, R(31) + 136);
    R(3) = gm_u32(R(3) - 25280);
    LFS(2, R(3) + 68);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(29) + AC_POS_X);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(29) + AC_SPEED_X);
            STFS(R(29) + AC_POS_X, 2);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 1)) {
                STFS(R(29) + AC_SPEED_X, 1);
            }
        }
    }
    R(3) = 0x80430000u;
    LFS(2, R(31) + 160);
    R(3) = gm_u32(R(3) - 25088);
    LFS(0, R(29) + AC_POS_Y);
    LFS(1, R(3) + 60);
    FS(0, F(2) + F(0));
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80430000u;
        LFS(1, R(29) + AC_SPEED_Y);
        R(3) = gm_u32(R(3) - 25136);
        LFS(0, R(31) + 136);
        R(3) = R(3) + 0x90000u;
        LFS(3, R(3) + 56);
        cr_fcmp(ctx, 0, F(1), F(0));
        FU(1) = FU(3) ^ 0x8000000000000000ull;
        FS(1, F(1) - F(2));
        STFS(R(29) + AC_POS_Y, 1);
        if (CR_BIT(ctx, 1)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(12) = gm_u32(R(29) + 1352);
    R(3) = R(29) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3609Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 96;
}

/* 0x80A360C0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void ej_360c0(GM_CTX) {
    R(6) = R(3);
    R(0) = rotl32(R(5), 16) & 0xFFFF0000u;
    R(4) = rotl32(R(4), 20) & 0xFFF00000u;
    R(3) = 84;
    R(5) = R(6);
    R(6) = 0;
    R(4) = R(4) | R(0);
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80A360F0: daEnJugem_c::hitCallback_Star (vtable 0x80AF3618 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void ej_hitCallback_Star(GM_CTX) {
    R(3) = 0;
}

/* 0x80A36100: daEnJugem_c::dtor (vtable 0x80AF3618 + 0x48) */
static void ej_dtor(GM_CTX) {
    I2_FN(0x80A36100u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5C0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80A36144u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A36158u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A36168u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1352;
    R(4) = -1;
    BL(0x80A36174u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1320;
    R(4) = -1;
    BL(0x80A36180u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80A3618Cu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A3619Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A361C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ej_sinit(GM_CTX) {
    I2_FN(0x80A361C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(28, EJ_PROFILE);
    R(3) = R(28) + 768;
    NV_R(27, gm_u32(R(28) + 768));
    R(6) = R(28) + 780;
    R(5) = R(28) + 792;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, EJ_BSS_6E88);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 984;
    R(10) = gm_u32(R(28) + 780);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 792);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A36244u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, EJ_DATA_3A40);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80A30000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 26224;
    R(10) = gm_u32(sp + 200);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A362ACu, __register_global_object_809A2E40);
    R(3) = R(28) + 804;
    R(6) = R(28) + 816;
    R(5) = R(28) + 828;
    NV_R(27, gm_u32(R(28) + 804));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 816);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 828);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A3630Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 26224;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A36368u, __register_global_object_809A2E40);
    R(3) = R(28) + 840;
    R(6) = R(28) + 852;
    R(5) = R(28) + 864;
    NV_R(27, gm_u32(R(28) + 840));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1048;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 852);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 864);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A363C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 26224;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A36424u, __register_global_object_809A2E40);
    R(3) = R(28) + 876;
    R(6) = R(28) + 888;
    R(5) = R(28) + 900;
    NV_R(27, gm_u32(R(28) + 876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1076;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 900);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A36484u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 26224;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A364E0u, __register_global_object_809A2E40);
    R(3) = R(28) + 912;
    R(6) = R(28) + 924;
    R(5) = R(28) + 936;
    NV_R(27, gm_u32(R(28) + 912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1104;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 936);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A36540u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 26224;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A3659Cu, __register_global_object_809A2E40);
    R(3) = R(28) + 948;
    R(6) = R(28) + 960;
    R(5) = R(28) + 972;
    NV_R(27, gm_u32(R(28) + 948));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1136;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 960);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 972);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A365FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 26224;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 320;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 336, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A36658u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80A367F0: the profile's build (EN_JUGEM_BODY): new daEnJugemBody_c, its constructor inlined (the vtable 0x80AF3AF0) */
static void ejb_build(GM_CTX) {
    I2_FN(0x80A367F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2096;
    BL(0x80A3680Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A3681Cu, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1320;
        R(4) = EJ_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A36830u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1348, R(30));
        R(3) = R(29) + 1352;
        BL(0x80A36840u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1416);
        R(3) = R(28);
        BL(0x80A3684Cu, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 1472);
        NV_R(31, EJB_DATA_5DC0);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        BL(0x80A36864u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(27) + 0, R(3));
        R(4) = EJB_VTABLE;
        gm_set_u32(R(27) + 276, R(30));
        R(3) = R(29) + 1836;
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80A3689Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 1864, R(30));
        R(3) = R(29) + 1868;
        BL(0x80A368A8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(29) + 1932);
        R(3) = R(30);
        BL(0x80A368B4u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(30) + 0, R(31));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x80A368E0: daEnJugemBody_c::create (vtable 0x80AF3AF0 + 0x8) */
static void ejb_create(GM_CTX) {
    I2_FN(0x80A368E0u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, EJB_RO_1840);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 2076, R(0));
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 2076, R(0));
    }
    R(3) = R(30);
    BL(0x80A36924u, hle_fn_3_948C0);
    R(5) = R(31) + 56;
    LFS(3, R(31) + 56);
    LFS(2, R(5) + 4);
    R(4) = R(30);
    LFS(0, R(5) + 12);
    R(3) = R(30) + 328;
    LFS(1, R(5) + 8);
    R(5) = R(31) + 16;
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    BL(0x80A36958u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 1156;
    R(4) = 3;
    R(5) = 0;
    R(6) = 4;
    BL(0x80A3696Cu, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(0) = gm_u32(R(30) + 2076);
    R(3) = gm_u32(R(30) + 1276);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(0) = R(3) | 0x20000u;
    gm_set_u32(R(30) + 1276, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 72);
        STFS(R(30) + 2064, 0);
    }
    LFS(1, R(31) + 76);
    R(0) = 2;
    LFS(0, R(31) + 80);
    R(3) = R(30);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    gm_set_u32(R(30) + 1296, R(0));
    BL(0x80A369BCu, hle_fn_3_94700);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EJB_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A369D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A36A00: daEnJugemBody_c::execute (vtable 0x80AF3AF0 + 0x20) */
static void ejb_execute(GM_CTX) {
    I2_FN(0x80A36A00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A36A28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36A3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EJB_SID_DIEFALL;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36A54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A36A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EJB_SID_DIEFUMI;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A36A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A36AACu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80A36AD0: daEnJugemBody_c::draw (vtable 0x80AF3AF0 + 0x2C) */
static void ejb_draw(GM_CTX) {
    I2_FN(0x80A36AD0u);
    { uint32_t ea_ = R(3) + 1868; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A36B00: daEnJugemBody_c::doDelete (vtable 0x80AF3AF0 + 0x14) */
static void ejb_doDelete(GM_CTX) {
    I2_FN(0x80A36B00u);
    BL(0x80A36B10u, hle_fn_3_94A80);
    R(3) = 1;
}

/* 0x80A36B30: daEnJugemBody_c::finalUpdate (vtable 0x80AF3AF0 + 0x5C) */
static void ejb_finalUpdate(GM_CTX) {
    hle_fn_3_94790(ctx, base); return;
}

/* 0x80A36B40: daEnJugemBody_c::Normal_VsPlHitCheck (vtable 0x80AF3AF0 + 0xF8; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A36B40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    BL(0x80A36B64u, hle_GetObjectParent);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    NV_R(30, 0);
    NV_R(31, gm_u32(R(29) + 4));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EJ_SID_ENTRYJUGEM;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    int skip_48 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 4308);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            skip_48 = 1;
        }
        if (!skip_48) {
            R(3) = 0x80AD0000u;
            LFS(1, R(27) + AC_SCALE_X);
            LFS(0, F_0_5_1894);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                skip_48 = 1;
            }
            if (!skip_48) {
                NV_R(30, 1);
                skip_48 = 1;
            }
        }
    }
    if (!skip_48) {
        NV_R(30, 2);
    }
    if (CMPS(R(30), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = 0;
    BL(0x80A36BECu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) != 0) {
            if (CMPS(R(3), 3) != 0) {
                R(11) = sp + 48;
                return;
            }
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        LFS(0, R(28) + 148);
        R(12) = gm_u32(R(12) + 108);
        LFS(1, R(28) + 144);
        STFS(sp + 16, 1);
        STFS(sp + 12, 0);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A36C28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(27);
        gm_set_u8(R(27) + 909, (uint8_t)R(0));
        BL(0x80A36C38u, hle_fn_3_93EC0);
        R(11) = sp + 48;
        return;
    }
    if (CMPS(R(30), 2) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(27);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A36C60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
}

/* 0x80A36C80: daEnJugemBody_c::Normal_VsYoshiHitCheck (vtable 0x80AF3AF0 + 0xFC; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_Normal_VsYoshiHitCheck(GM_CTX) {
    hle_fn_3_93D70(ctx, base); return;
}

/* 0x80A36C90: not read further (by use): calls ScoreSet__11dScoreMng_cFP8dActor_cUliff, fn_800CEA20; fields + 96, + 909 */
static void ejb_36c90(GM_CTX) {
    I2_FN(0x80A36C90u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 909);
    R(6) = (int8_t)R(0);
    if (CMPS(R(6), -1) != 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(5) = 0x80430000u;
        LFS(1, DSCOREMNG_C_SMC_SCORE_X);
        LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
        R(4) = R(31);
        R(3) = gm_u32(R(3) - 24496);
        R(5) = 4;
        BL(0x80A36CD8u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        R(4) = gm_u8(R(31) + 909);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24656);
        R(4) = (int8_t)R(4);
        BL(0x80A36CECu, fn_800CEA20);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = EJB_SID_DIEFUMI;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36D08u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A36D20: daEnJugemBody_c::hitCallback_HipAttk (vtable 0x80AF3AF0 + 0x118; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A36D20u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = 4;
    NV_R(29, R(3));
    BL(0x80A36D4Cu, hle_fn_3_949E0);
    R(3) = R(29) + 328;
    BL(0x80A36D54u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A36D64u, collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150);
}

/* 0x80A36D80: daEnJugemBody_c::hitCallback_YoshiHipAttk (vtable 0x80AF3AF0 + 0x11C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A36D80u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = 4;
    NV_R(29, R(3));
    BL(0x80A36DACu, hle_fn_3_949E0);
    R(3) = R(29) + 328;
    BL(0x80A36DB4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A36DC4u, collisionCat7_GroundPoundYoshi__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A02D0);
}

/* 0x80A36DE0: daEnJugemBody_c::hitCallback_Shell (vtable 0x80AF3AF0 + 0x12C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A36DE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(26, gm_u32(R(5) + 4));
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(25, R(4));
    LFS(0, R(3) + 208);
    LFS(3, R(26) + 172);
    LFS(2, R(26) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A36E1Cu, hle_fn_80064A30);
    R(12) = gm_u32(R(26) + 96);
    NV_R(31, R(3) & 0xFFu);
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36E34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, gm_u8(R(3) + 0));
    R(5) = 0x80AD0000u;
    LFS(1, R(25) + 148);
    R(3) = R(29);
    LFS(2, R(25) + 144);
    R(4) = sp + 16;
    LFS(0, F_5500_18B8);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A36E68u, hle_fn_800954D0);
    cr_cmp_u(ctx, 0, R(30), 0x3u);
    NV_R(25, -1);
    if (!CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(26) + 308);
        R(3) = R(26);
        R(5) = 0;
        BL(0x80A36E84u, hle_fn_80065B80);
        R(3) = gm_u32(R(26) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(26) + 308, R(0));
        if (CMPS(R(0), 8) >= 0) {
            R(0) = 8;
            gm_set_u32(R(26) + 308, R(0));
        }
        R(4) = gm_u32(R(26) + 308);
        R(3) = R(29) + 1296;
        BL(0x80A36EACu, getComboScore__10dEnCombo_cFi_8009F710);
        NV_R(25, R(3));
    }
    R(9) = 0x80AD0000u;
    { uint32_t ea_ = R(9) + 6296; R(26) = ld32(base, ea_); R(9) = ea_; }
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(9) + 16);
    R(5) = 0x80430000u;
    R(10) = gm_u32(R(9) + 24);
    R(4) = 0x80430000u;
    NV_R(27, gm_u32(R(9) + 4));
    R(0) = 1;
    NV_R(28, gm_u32(R(9) + 8));
    R(8) = rotl32(R(31), 2) & 0x3FCu;
    R(12) = gm_u32(R(9) + 12);
    R(7) = D_8042C1B0;
    R(9) = gm_u32(R(9) + 28);
    R(3) = 1;
    gm_set_u32(sp + 60, R(9));
    LFS(3, R(7) + R(8));
    LFS(2, F_3_9);
    LFS(1, F_M4);
    LFS(0, F_M0_24375);
    gm_set_u32(sp + 32, R(26));
    gm_set_u32(sp + 36, R(27));
    gm_set_u32(sp + 40, R(28));
    gm_set_u32(sp + 44, R(12));
    gm_set_u8(R(29) + 1074, (uint8_t)R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(11));
    gm_set_u32(sp + 48, R(11));
    R(11) = sp + 96;
    gm_set_u32(R(29) + 1064, R(25));
    gm_set_u32(R(29) + 1068, R(10));
    gm_set_u8(R(29) + 1072, (uint8_t)R(31));
    gm_set_u8(R(29) + 1073, (uint8_t)R(30));
    gm_set_u32(sp + 56, R(10));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    gm_set_u32(sp + 52, R(25));
    gm_set_u8(sp + 60, (uint8_t)R(31));
    gm_set_u8(sp + 61, (uint8_t)R(30));
}

/* 0x80A36F80: daEnJugemBody_c::hitCallback_Fire (vtable 0x80AF3AF0 + 0x130; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A36F80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(5) = gm_u32(R(5) + 4);
    R(4) = 0x80AD0000u;
    LFS(0, F_0_188C);
    NV_R(29, R(3));
    LFS(1, R(5) + 232);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(12) = gm_u32(R(5) + 96);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = R(5);
    R(12) = gm_u32(R(12) + 108);
    R(0) = cntlzw(R(0));
    NV_R(31, rotl32(R(0), 27) & 0xFFu);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    NV_R(30, gm_u8(R(3) + 0));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A36FECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(1, DSCOREMNG_C_SMC_SCORE_X);
    LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
    R(4) = R(29);
    R(3) = gm_u32(R(3) - 24496);
    R(6) = (int8_t)R(30);
    R(5) = 4;
    BL(0x80A37014u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(4) = R(29);
    R(3) = sp + 8;
    BL(0x80A37020u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    R(5) = R(31);
    R(3) = gm_u32(R(3) - 25280);
    R(4) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80A3703Cu, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(9) = 0x80AD0000u;
    { uint32_t ea_ = R(9) + 6336; R(25) = ld32(base, ea_); R(9) = ea_; }
    R(6) = 0x80430000u;
    R(12) = gm_u32(R(9) + 16);
    R(5) = 0x80430000u;
    R(11) = gm_u32(R(9) + 20);
    R(4) = 0x80430000u;
    R(10) = gm_u32(R(9) + 24);
    R(0) = 1;
    NV_R(26, gm_u32(R(9) + 4));
    R(8) = rotl32(R(31), 2) & 0x3FCu;
    R(7) = D_8042C1B0;
    NV_R(27, gm_u32(R(9) + 8));
    NV_R(28, gm_u32(R(9) + 12));
    R(3) = 1;
    R(9) = gm_u32(R(9) + 28);
    gm_set_u32(sp + 52, R(9));
    LFS(3, R(7) + R(8));
    LFS(2, F_3_9);
    LFS(1, F_M4);
    LFS(0, F_M0_24375);
    gm_set_u32(sp + 24, R(25));
    gm_set_u32(sp + 28, R(26));
    gm_set_u32(sp + 32, R(27));
    gm_set_u32(sp + 36, R(28));
    gm_set_u8(R(29) + 1074, (uint8_t)R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(12));
    gm_set_u32(R(29) + 1064, R(11));
    gm_set_u32(sp + 44, R(11));
    R(11) = sp + 96;
    gm_set_u32(R(29) + 1068, R(10));
    gm_set_u8(R(29) + 1072, (uint8_t)R(31));
    gm_set_u8(R(29) + 1073, (uint8_t)R(30));
    gm_set_u32(sp + 40, R(12));
    gm_set_u32(sp + 48, R(10));
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u8(sp + 52, (uint8_t)R(31));
    gm_set_u8(sp + 53, (uint8_t)R(30));
}

/* 0x80A37110: daEnJugemBody_c::hitCallback_Star (vtable 0x80AF3AF0 + 0x100; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A37110u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(25, gm_u32(R(5) + 4));
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(26, R(4));
    LFS(0, R(3) + 208);
    LFS(3, R(25) + 172);
    LFS(2, R(25) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A3714Cu, hle_fn_80064A30);
    R(12) = gm_u32(R(25) + 96);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A37164u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(5) = 0x80AD0000u;
    LFS(1, R(26) + 148);
    R(3) = R(29);
    LFS(2, R(26) + 144);
    R(4) = sp + 16;
    LFS(0, F_5500_18B8);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A37198u, hle_fn_800954D0);
    R(12) = gm_u32(R(25) + 96);
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A371ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (int8_t)R(3);
    R(3) = R(25);
    R(5) = 0;
    BL(0x80A371BCu, hle_fn_80065B80);
    R(4) = 0x80430000u;
    R(3) = R(25);
    NV_R(25, gm_u32(SCOREMNG_P));
    BL(0x80A371CCu, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(1, DSCOREMNG_C_SMC_SCORE_X);
    R(5) = R(3);
    LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
    R(3) = R(25);
    R(4) = R(29);
    R(6) = R(31);
    BL(0x80A371F0u, fn_800E22F0);
    R(9) = 0x80AD0000u;
    { uint32_t ea_ = R(9) + 6368; R(25) = ld32(base, ea_); R(9) = ea_; }
    R(6) = 0x80430000u;
    R(12) = gm_u32(R(9) + 16);
    R(5) = 0x80430000u;
    R(11) = gm_u32(R(9) + 20);
    R(4) = 0x80430000u;
    R(10) = gm_u32(R(9) + 24);
    R(0) = 1;
    NV_R(26, gm_u32(R(9) + 4));
    R(8) = rotl32(R(30), 2) & 0x3FCu;
    R(7) = D_8042C1B0;
    NV_R(27, gm_u32(R(9) + 8));
    NV_R(28, gm_u32(R(9) + 12));
    R(3) = 1;
    R(9) = gm_u32(R(9) + 28);
    gm_set_u32(sp + 60, R(9));
    LFS(3, R(7) + R(8));
    LFS(2, F_3_9);
    LFS(1, F_M4);
    LFS(0, F_M0_24375);
    gm_set_u32(sp + 32, R(25));
    gm_set_u32(sp + 36, R(26));
    gm_set_u32(sp + 40, R(27));
    gm_set_u32(sp + 44, R(28));
    gm_set_u8(R(29) + 1074, (uint8_t)R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(12));
    gm_set_u32(R(29) + 1064, R(11));
    gm_set_u32(sp + 52, R(11));
    R(11) = sp + 96;
    gm_set_u32(R(29) + 1068, R(10));
    gm_set_u8(R(29) + 1072, (uint8_t)R(30));
    gm_set_u8(R(29) + 1073, (uint8_t)R(31));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 56, R(10));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    gm_set_u8(sp + 60, (uint8_t)R(30));
    gm_set_u8(sp + 61, (uint8_t)R(31));
}

/* 0x80A372C0: daEnJugemBody_c::block_hit_init (vtable 0x80AF3AF0 + 0x64) */
static void ejb_block_hit_init(GM_CTX) {
    return;
}

/* 0x80A372D0: daEnJugemBody_c::setEatTongue (vtable 0x80AF3AF0 + 0x80) */
static void ejb_setEatTongue(GM_CTX) {
    I2_FN(0x80A372D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 328;
    BL(0x80A372F4u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 1;
    gm_set_u32(R(30) + 892, R(0));
    R(3) = R(30);
    BL(0x80A37304u, hle_fn_3_94A80);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A37310u, hle_eatIn__5dEn_cFv);
}

/* 0x80A37330: daEnJugemBody_c::setIceAnm (vtable 0x80AF3AF0 + 0x230; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_setIceAnm(GM_CTX) {
    I2_FN(0x80A37330u);
    NV_R(31, R(3));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    if (CMPS(R(0), 0) < 0) {
        R(0) = -3640;
        st16(base, (R(3) + 258), R(0));
    } else {
        R(0) = 3640;
        st16(base, (R(3) + 258), R(0));
    }
    R(0) = gm_u32(R(3) + 2072);
    R(4) = 1;
    gm_set_u32(R(3) + 2068, R(4));
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A37384u, hle_fn_3_949E0);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1932;
    LFS(1, F_0_188C);
    BL(0x80A37394u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A373B0: daEnJugemBody_c::createIceActor (vtable 0x80AF3AF0 + 0x22C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_createIceActor(GM_CTX) {
    I2_FN(0x80A373B0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = EJB_RO_1840;
    LFS(3, R(7) + 192);
    R(0) = 1;
    R(4) = sp + 32;
    LFS(0, R(7) + 196);
    R(5) = 1;
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    FS(6, F(3) + F(2));
    LFS(3, R(7) + 200);
    FS(5, F(1) - F(0));
    gm_set_u32(sp + 36, R(6));
    LFS(2, R(7) + 204);
    gm_set_u32(sp + 40, R(6));
    LFS(1, R(7) + 208);
    gm_set_u32(sp + 44, R(6));
    LFS(0, R(7) + 76);
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 6);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(sp + 44, 6);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80A37498u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A374B4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A374D0: not read further (by use): calls GetObjectParent, Delete__7fBase_cFv; fields + 256, + 258, + 260 */
static void ejb_374d0(GM_CTX) {
    I2_FN(0x80A374D0u);
    NV_R(31, R(3));
    BL(0x80A374E8u, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(3) + 1772);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, R(3) + 1776);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, R(3) + 1780);
        STFS(R(31) + AC_POS_Z, 0);
        R(0) = (int16_t)ld16(base, (R(3) + 256));
        st16(base, (R(31) + AC_ANGLE_X), R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        LFS(0, R(3) + 220);
        STFS(R(31) + AC_SCALE_X, 0);
        LFS(0, R(3) + 224);
        STFS(R(31) + AC_SCALE_Y, 0);
        LFS(0, R(3) + 228);
        STFS(R(31) + AC_SCALE_Z, 0);
    } else {
        R(3) = R(31);
        BL(0x80A37544u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80A37560: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1124, + 1128 (by use) */
static void ejb_calcModel_7560(GM_CTX) {
    I2_FN(0x80A37560u);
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
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    LFS(0, R(3) + 2064);
    R(3) = sp + 40;
    FS(0, F(1) + F(0));
    STFS(sp + 44, 0);
    BL(0x80A375C0u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 1988;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A375D4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 1988;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A375E8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 1988;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A375FCu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 1988;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A37610u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1868;
    R(4) = R(31) + 1988;
    BL(0x80A3761Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1868;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A37640u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1868;
    R(4) = 0;
    BL(0x80A3764Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1868;
    R(5) = sp + 56;
    R(4) = 7;
    BL(0x80A3765Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 100);
    LFS(1, sp + 84);
    LFS(0, sp + 68);
    STFS(R(31) + 2040, 0);
    STFS(R(31) + 2044, 1);
    STFS(R(31) + 2048, 2);
}

/* 0x80A37690: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ejb_createModel_7690(GM_CTX) {
    I2_FN(0x80A37690u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, EJB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1836;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80A376D0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x80A376E8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1864, R(3));
    R(3) = R(29) + 1864;
    R(4) = R(31) + 32;
    BL(0x80A376F8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1868;
    R(4) = sp + 16;
    R(5) = R(29) + 1836;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A3771Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1868;
    BL(0x80A37724u, hle_sub_80064BD0);
    R(3) = R(29) + 1864;
    R(4) = R(31) + 40;
    BL(0x80A37730u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1932;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1836;
    R(7) = 0;
    BL(0x80A37754u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1932;
    R(4) = R(29) + 1868;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80A3776Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1868;
    LFS(1, F_1_1914);
    R(4) = R(29) + 1932;
    BL(0x80A37780u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1836;
    BL(0x80A37788u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A377B0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ejb_setAnim_77b0(GM_CTX) {
    I2_FN(0x80A377B0u);
    gptr sp = gm_frame_sp;
    R(5) = EJB_DATA_3AD8;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1864;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x80A377E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(4) = EJB_RO_1918;
    R(3) = R(29) + 1932;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1868;
    R(5) = sp + 8;
    BL(0x80A37808u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1868;
    LFS(1, F_1_1914);
    R(4) = R(29) + 1932;
    BL(0x80A3781Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 6420);
    R(3) = R(29) + 1932;
    BL(0x80A37828u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 2072, R(30));
}

/* 0x80A37850: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv; fields + 2036, + 2076 */
static void ejb_37850(GM_CTX) {
    I2_FN(0x80A37850u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2036);
    if (CMPS(R(4), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(3) + 2076);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(4);
        BL(0x80A37884u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 2036, R(0));
            return;
        }
        BL(0x80A37890u, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) + 2036, R(0));
        return;
    }
    R(3) = R(4);
    BL(0x80A3789Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80A378A8u, hle_Delete__7fBase_cFv);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 2036, R(0));
}

/* 0x80A378D0: not read further (by use): calls GetObjectParent, fn_8006CF10; fields + 4, + 96, + 2076, + 2080 */
static void ejb_378d0(GM_CTX) {
    I2_FN(0x80A378D0u);
    NV_R(30, R(3));
    BL(0x80A378ECu, hle_GetObjectParent);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A37904u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EJ_SID_MOVE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3791Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(3) = gm_u32(R(30) + 2080);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 2080, R(0));
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(30) + 2076);
    NV_R(31, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_49 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 57;
        BL(0x80A37960u, hle_fn_8006CF10);
        if (CMPS(R(3), 4) >= 0) {
            skip_49 = 1;
        }
        if (!skip_49) {
            NV_R(31, 1);
            skip_49 = 1;
        }
    }
    if (!skip_49) {
        R(0) = 45;
        gm_set_u32(R(30) + 2080, R(0));
        NV_R(31, 1);
    }
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EJB_SID_THROWACTOR;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A379A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(30) + 2076);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(30) + FB_PARAM);
        R(0) = rotl32(R(0), 8) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 280;
            gm_set_u32(R(30) + 2080, R(0));
        } else {
            R(0) = 140;
            gm_set_u32(R(30) + 2080, R(0));
        }
    }
    R(3) = 1;
}

/* 0x80A379F0: probably a sound at a position (startSound / holdSound); calls ej_35000, SinFIdx__Q24nw4r4mathFf, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 258 (by use) */
static void ejb_playSound_79f0(GM_CTX) {
    I2_FN(0x80A379F0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 12;
    NV_R(31, EJB_RO_1840);
    LFS(0, R(31) + 76);
    NV_R(29, R(3));
    NV_R(28, R(4));
    R(4) = sp + 16;
    STFS(sp + 16, 0);
    STFS(sp + 12, 0);
    BL(0x80A37A3Cu, hle_fn_3_92230);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    LFS(1, sp + 16);
    LFS(0, R(31) + 76);
    LFS(3, R(31) + 84);
    LFS(2, R(3) + 232);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(31, F(3) * F(2));
    R(0) = ctx->cr;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    LFS(0, R(31) + 248);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(3) = 0;
    F(1) = frsp(F(1));
    if (wm_fge(GM_PASS, 1, 0)) {
        R(3) = 1;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_50 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 240;
        LFS(1, R(3) + R(0));
        LFS(0, R(31) + 252);
        FS(31, F(31) - F(1));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_50 = 1;
        }
        if (!skip_50) {
            FU(31) = FU(0);
            skip_50 = 1;
        }
    }
    if (!skip_50) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + 240;
        LFS(1, R(3) + R(0));
        LFS(0, R(31) + 256);
        FS(31, F(31) + F(1));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(31) = FU(0);
        }
    }
    R(0) = (int16_t)ld16(base, (R(29) + 258));
    R(3) = sp + 8;
    R(0) = (uint32_t)-(int32_t)R(0);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 260);
    FS(1, F(0) * F(1));
    BL(0x80A37AF0u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(31, F(31) * F(1));
    LFS(0, R(31) + 76);
    cr_fcmp(ctx, 0, F(31), F(0));
    R(0) = ctx->cr;
    LFS(0, R(28) + 180);
    R(4) = 0x80430000u;
    LFS(1, R(28) + 176);
    LFS(2, R(28) + 172);
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 24;
    STFS(sp + 32, 2);
    R(4) = sp + 32;
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x80A37B30u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 24;
    R(4) = 441;
    R(6) = 0;
    BL(0x80A37B44u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    LFS(1, R(31) + 264);
    LFS(0, R(31) + 76);
    gm_set_u8(R(28) + 840, (uint8_t)R(29));
    STFS(R(28) + 232, 31);
    STFS(R(28) + 236, 1);
    STFS(R(28) + 240, 0);
}

/* 0x80A37B90: not read further (by use): calls getCurrentFrame__Q23m3d6banm_cFv, fn_3_442B0, fn_3_114C90, isAnimationDone__Q23m3d6fanm_cFv, ejb_setAnim_77b0, search__7fBase_cFUi ..; fields + 0, + 4, + 96, + 2036, + 2072, + 2076, + 2084 */
static void ejb_37b90(GM_CTX) {
    I2_FN(0x80A37B90u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2072);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(3) + 1932;
        BL(0x80A37BB8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80AD0000u;
        LFS(0, F_16_194C);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(31) + 2084);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(31) + 2076);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                int skip_51 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31) + AC_POS_X;
                    BL(0x80A37BECu, hle_fn_3_442B0);
                    if (CMPS(R(3), 0) == 0) {
                        skip_51 = 1;
                    }
                    if (!skip_51) {
                        R(4) = gm_u32(R(31) + 0);
                        R(0) = 1;
                        gm_set_u32(R(3) + 2552, R(4));
                        gm_set_u8(R(3) + 2556, (uint8_t)R(0));
                        R(0) = gm_u32(R(3) + 0);
                        gm_set_u32(R(31) + 2036, R(0));
                        skip_51 = 1;
                    }
                }
                if (!skip_51) {
                    R(0) = gm_u32(R(31) + FB_PARAM);
                    R(3) = R(31) + AC_POS_X;
                    R(0) = rotl32(R(0), 4) & 0x30u;
                    R(4) = R(0) | 0x1u;
                    BL(0x80A37C24u, hle_fn_3_114C90);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = gm_u32(R(31) + 0);
                        R(0) = 1;
                        gm_set_u32(R(3) + 2516, R(4));
                        gm_set_u8(R(3) + 2520, (uint8_t)R(0));
                        R(0) = gm_u32(R(3) + 0);
                        gm_set_u32(R(31) + 2036, R(0));
                    }
                }
                R(0) = 1;
                gm_set_u32(R(31) + 2084, R(0));
            }
        }
        R(3) = R(31) + 1932;
        BL(0x80A37C54u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 1;
            return;
        }
        R(0) = 15;
        gm_set_u32(R(31) + 2088, R(0));
        R(3) = R(31);
        R(4) = 2;
        BL(0x80A37C70u, hle_fn_3_949E0);
        R(3) = 0;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(4) = gm_u32(R(3) + 2088);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 2088, R(0));
        }
        R(0) = gm_u32(R(3) + 2088);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 1;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(3) + 2084, R(0));
        R(3) = R(31);
        R(4) = 3;
        BL(0x80A37CB4u, hle_fn_3_949E0);
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), 3) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = R(3) + 1932;
    BL(0x80A37CC8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, F_14);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = gm_u32(R(31) + 2084);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 2036);
            R(0) = 1;
            gm_set_u32(R(31) + 2084, R(0));
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + 2076);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                int skip_52 = 0;
                if (CR_BIT(ctx, 2)) {
                    BL(0x80A37D0Cu, hle_search__7fBase_cFUi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (CR_BIT(ctx, 2)) {
                        skip_52 = 1;
                    }
                    if (!skip_52) {
                        R(0) = 0;
                        gm_set_u8(R(3) + 2556, (uint8_t)R(0));
                        R(3) = R(31);
                        BL(0x80A37D28u, hle_fn_3_94C20);
                        skip_52 = 1;
                    }
                }
                if (!skip_52) {
                    BL(0x80A37D30u, hle_search__7fBase_cFUi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    R(4) = R(3);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u8(R(3) + 2520, (uint8_t)R(0));
                        R(3) = R(31);
                        BL(0x80A37D4Cu, hle_fn_3_94C20);
                    }
                }
                R(0) = 0;
                gm_set_u32(R(31) + 2036, R(0));
            }
        }
    }
    R(3) = R(31) + 1932;
    BL(0x80A37D5Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EJB_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A37D80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80A37DA0: not read further (by use): no calls; fields + 220, + 224 */
static void ejb_37da0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = R(5) + 6224;
    LFS(3, F_0_1850);
    LFS(1, R(3) + AC_SCALE_X);
    LFS(0, R(4) + 8);
    FS(4, F(3) * F(1));
    LFS(2, R(4) + 4);
    FS(1, F(0) * F(1));
    LFS(3, R(3) + AC_SCALE_Y);
    LFS(0, R(4) + 12);
    FS(2, F(2) * F(3));
    FS(0, F(0) * F(3));
    STFS(sp + 8, 4);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(R(3) + 356, 4);
    STFS(R(3) + 360, 2);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x80A37E00: not read further (by use): no calls; fields + 256 */
static void ejb_37e00(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(0) = R(4) - 1100;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
}

/* 0x80A37E10: daEnJugemBody_c::initializeState_Move (its StateID's, sinit) */
static void ejb_initializeState_Move(GM_CTX) {
    R(4) = 0;
    hle_fn_3_949E0(ctx, base); return;
}

/* 0x80A37E20: daEnJugemBody_c::finalizeState_Move (its StateID's, sinit) */
static void ejb_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80A37E30: daEnJugemBody_c::executeState_Move (its StateID's, sinit) */
static void ejb_executeState_Move(GM_CTX) {
    I2_FN(0x80A37E30u);
    NV_R(31, EJB_RO_1840);
    NV_R(30, R(3));
    BL(0x80A37E54u, hle_fn_3_94700);
    R(3) = R(30);
    BL(0x80A37E5Cu, hle_fn_3_94FD0);
    R(0) = gm_u32(R(30) + 2076);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(30);
        BL(0x80A37E70u, hle_GetObjectParent);
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A37E80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EJ_SID_ENTRYBLOCK;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A37E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 2092);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 1;
                gm_set_u32(R(30) + 2092, R(0));
                R(3) = R(30) + 328;
                BL(0x80A37EC4u, hle_ActivePhysics_AddToList);
            }
        }
        LFS(2, R(30) + 2064);
        LFS(1, R(31) + 76);
        cr_fcmp(ctx, 0, F(2), F(1));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(31) + 212);
            FS(0, F(2) + F(0));
            STFS(R(30) + 2064, 0);
            if (wm_fge(GM_PASS, 0, 1)) {
                STFS(R(30) + 2064, 1);
            }
        }
    }
    LFS(1, R(30) + AC_SCALE_X);
    LFS(0, R(31) + 276);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = gm_u32(R(30) + 2092);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(30) + 2092, R(0));
            R(3) = R(30) + 328;
            BL(0x80A37F20u, hle_ActivePhysics_AddToList);
        }
    }
    R(3) = R(30);
    BL(0x80A37F28u, hle_fn_3_94B00);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1868);
        R(3) = R(30) + 1868;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A37F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A37F60: daEnJugemBody_c::initializeState_ThrowActor (its StateID's, sinit) */
static void ejb_initializeState_ThrowActor(GM_CTX) {
    I2_FN(0x80A37F60u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x80A37F7Cu, hle_fn_3_949E0);
    R(0) = 0;
    gm_set_u32(R(31) + 2084, R(0));
}

/* 0x80A37FA0: daEnJugemBody_c::finalizeState_ThrowActor (its StateID's, sinit) */
static void ejb_finalizeState_ThrowActor(GM_CTX) {
    return;
}

/* 0x80A37FB0: daEnJugemBody_c::executeState_ThrowActor (its StateID's, sinit) */
static void ejb_executeState_ThrowActor(GM_CTX) {
    I2_FN(0x80A37FB0u);
    NV_R(31, R(3));
    BL(0x80A37FC8u, hle_fn_3_94700);
    R(3) = R(31);
    BL(0x80A37FD0u, hle_fn_3_94DC0);
    R(12) = gm_u32(R(31) + 1868);
    R(3) = R(31) + 1868;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A37FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A38000: daEnJugemBody_c::initializeState_DieFumi (vtable 0x80AF3AF0 + 0x16C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A38000u);
    R(4) = 4;
    NV_R(31, EJB_RO_1840);
    NV_R(30, R(3));
    LFS(0, R(31) + 280);
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x80A38030u, hle_fn_3_949E0);
    R(3) = R(30) + 328;
    BL(0x80A38038u, hle_removeFromList__13ActivePhysicsFv);
    LFS(3, R(31) + 76);
    LFS(2, R(31) + 212);
    LFS(1, R(31) + 284);
    LFS(0, R(31) + 288);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + AC_SPEED_MAX_X, 3);
    STFS(R(30) + AC_SPEED_MAX_Y, 1);
    STFS(R(30) + 252, 3);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x80A38080: daEnJugemBody_c::finalizeState_DieFumi (vtable 0x80AF3AF0 + 0x174; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_finalizeState_DieFumi(GM_CTX) {
    return;
}

/* 0x80A38090: daEnJugemBody_c::executeState_DieFumi (vtable 0x80AF3AF0 + 0x170; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A38090u);
    NV_R(31, R(3));
    BL(0x80A380A8u, hle_fn_3_95030);
    R(3) = R(31);
    BL(0x80A380B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A380B8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 1868);
    R(3) = R(31) + 1868;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A380CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_1914);
    R(4) = R(31) + AC_POS_X;
    BL(0x80A380E0u, hle_DoStuffAndMarkDead);
}

/* 0x80A38100: daEnJugemBody_c::initializeState_DieFall (vtable 0x80AF3AF0 + 0x178; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A38100u);
    R(4) = 0x80AD0000u;
    LFS(0, F_4500);
    R(4) = 4;
    NV_R(31, R(3));
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x80A38128u, hle_fn_3_949E0);
    R(3) = R(31) + 328;
    BL(0x80A38130u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31);
    BL(0x80A38138u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80A38150: daEnJugemBody_c::finalizeState_DieFall (vtable 0x80AF3AF0 + 0x180; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_finalizeState_DieFall(GM_CTX) {
    return;
}

/* 0x80A38160: daEnJugemBody_c::executeState_DieFall (vtable 0x80AF3AF0 + 0x17C; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A38160u);
    NV_R(31, R(3));
    BL(0x80A38178u, hle_fn_3_95030);
    R(4) = gm_u8(R(31) + 1113);
    R(0) = gm_u8(R(31) + 840);
    if (CMPU(R(0), R(4)) == 0) {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(3) = EJB_RO_1964;
        R(0) = (int16_t)ld16(base, (R(3) + R(0)));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = (int16_t)R(0);
    } else {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(3) = EJB_RO_1964;
        R(4) = (int16_t)ld16(base, (R(3) + R(0)));
    }
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = R(0) + R(4);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x80A381C8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A381D0u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, F_1_1914);
    R(4) = R(31) + AC_POS_X;
    BL(0x80A381E4u, hle_DoStuffAndMarkDead);
    R(12) = gm_u32(R(31) + 1868);
    R(3) = R(31) + 1868;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A381F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A38210: daEnJugemBody_c::FumiScoreSet (vtable 0x80AF3AF0 + 0x250; the slot's name from NSMBW-Decomp's dEn_c) */
static void ejb_FumiScoreSet(GM_CTX) {
    return;
}

/* 0x80A38220: daEnJugemBody_c::dtor (vtable 0x80AF3AF0 + 0x48) */
static void ejb_dtor(GM_CTX) {
    I2_FN(0x80A38220u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x78Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A38258u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1868;
    R(4) = -1;
    BL(0x80A38264u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1836;
    R(4) = -1;
    BL(0x80A38270u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(29), 0) != 0) {
        { uint32_t a_ = R(29); R(31) = a_ + 0x5C0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A38294u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A382A8u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A382B8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1352;
        R(4) = -1;
        BL(0x80A382C4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1320;
        R(4) = -1;
        BL(0x80A382D0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A382DCu, hle___dt__5dEn_cFv);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80A382ECu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80A38310: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ejb_sinit(GM_CTX) {
    I2_FN(0x80A38310u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, EJB_PROFILE);
    R(3) = R(29) + 784;
    NV_R(26, gm_u32(R(29) + 784));
    R(6) = R(29) + 796;
    R(5) = R(29) + 808;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EJB_BSS_7008);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 928;
    R(10) = gm_u32(R(29) + 796);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 808);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A38394u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(26, gm_u32(sp + 140));
    NV_R(31, EJB_DATA_3ED8);
    R(12) = gm_u32(sp + 144);
    NV_R(30, 0x80A40000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(30) - 31104;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 16, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A383FCu, __register_global_object_809A2E40);
    R(3) = R(29) + 820;
    R(6) = R(29) + 832;
    R(5) = R(29) + 844;
    NV_R(26, gm_u32(R(29) + 820));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 832);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 844);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A3845Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 31104;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 80, R(31));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80A384B8u, __register_global_object_809A2E40);
    R(5) = R(29) + 856;
    R(4) = R(29) + 868;
    R(3) = R(29) + 880;
    R(11) = gm_u32(R(29) + 856);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 996);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 868);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 880);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A38514u, hle_fn_3_95980);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80A38524u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(11) = gm_u32(sp + 76);
    NV_R(30, EJB_DATA_3EA4);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A40000u);
    R(9) = gm_u32(sp + 60);
    R(4) = R(31) - 31008;
    R(8) = gm_u32(sp + 64);
    R(5) = R(28) + 128;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80A38590u, __register_global_object_809A2E40);
    R(5) = R(29) + 892;
    R(4) = R(29) + 904;
    R(3) = R(29) + 916;
    R(11) = gm_u32(R(29) + 892);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1032);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 904);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 916);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A385ECu, hle_fn_3_95970);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80A385FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 31008;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80A3865Cu, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* 0x80A38740: not read further (by use): no calls */
static void ejb_38740(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFALL;
}

/* 0x80A38750: not read further (by use): no calls */
static void ejb_38750(GM_CTX) {
    R(3) = DEN_C_STATEID_DIEFUMI;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void e9_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=en09) */
GM_HLE_INT (fn_3_83CF0, A(0), EI_SIZE) { ei_build(GM_PASS); }
GM_HLE_VOID(fn_3_83EA0, A(0), EI_SIZE) { ei_create(GM_PASS); }
GM_HLE_VOID(fn_3_846A0, A(0), EI_SIZE) { ei_postCreate(GM_PASS); }
GM_HLE_VOID(fn_3_846C0, A(0), EI_SIZE) { ei_execute(GM_PASS); }
GM_HLE_VOID(fn_3_84910, A(0), EI_SIZE) { ei_draw(GM_PASS); }
GM_HLE_INT (fn_3_84AA0, A(0), EI_SIZE) { ei_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_84AB0, A(0), EI_SIZE) { ei_27880(GM_PASS); }
GM_HLE_VOID(fn_3_84C00, A(0), EI_SIZE) { ei_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_84C20, A(0), EI_SIZE) { ei_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_3_84CC0, A(0), EI_SIZE) { ei_27a90(GM_PASS); }
GM_HLE_VOID(fn_3_84D90, A(0), EI_SIZE) { ei_setEatMouth(GM_PASS); }
GM_HLE_VOID(fn_3_84DA0, A(0), EI_SIZE) { ei_beginFunsui(GM_PASS); }
GM_HLE_VOID(fn_3_84DC0, A(0), EI_SIZE) { ei_endFunsui(GM_PASS); }
GM_HLE_VOID(fn_3_84DE0, A(0), EI_SIZE) { ei_27bb0(GM_PASS); }
GM_HLE_VOID(fn_3_84E20, A(0), EI_SIZE) { ei_createModel_7bf0(GM_PASS); }
GM_HLE_VOID(fn_3_85110, A(0), EI_SIZE) { ei_27ee0(GM_PASS); }
GM_HLE_VOID(fn_3_85170, A(0), EI_SIZE) { ei_27f40(GM_PASS); }
GM_HLE_VOID(fn_3_85380, A(0), EI_SIZE) { ei_28150(GM_PASS); }
GM_HLE_VOID(fn_3_85430, A(0), EI_SIZE) { ei_28200(GM_PASS); }
GM_HLE_VOID(fn_3_854A0, A(0), EI_SIZE) { ei_28270(GM_PASS); }
GM_HLE_VOID(fn_3_854B0, A(0), EI_SIZE) { ei_effect_8280(GM_PASS); }
GM_HLE_INT (fn_3_85520, A(0), EI_SIZE) { ei_282f0(GM_PASS); }
GM_HLE_INT (fn_3_85560, A(0), EI_SIZE) { ei_28330(GM_PASS); }
GM_HLE_VOID(fn_3_85930, A(0), EI_SIZE) { ei_playSound_8700(GM_PASS); }
GM_HLE_VOID(fn_3_859E0, A(0), EI_SIZE) { ei_effect_87b0(GM_PASS); }
GM_HLE_VOID(fn_3_85B40, A(0), EI_SIZE) { ei_28910(GM_PASS); }
GM_HLE_VOID(fn_3_85B80, A(0), EI_SIZE) { ei_28950(GM_PASS); }
GM_HLE_VOID(fn_3_85BE0, A(0), EI_SIZE) { ei_289b0(GM_PASS); }
GM_HLE_VOID(fn_3_85C30, A(0), EI_SIZE) { ei_28a00(GM_PASS); }
GM_HLE_VOID(fn_3_85C70, A(0), EI_SIZE) { ei_28a40(GM_PASS); }
GM_HLE_VOID(fn_3_85D20, A(0), EI_SIZE) { ei_28af0(GM_PASS); }
GM_HLE_VOID(fn_3_85E00, A(0), EI_SIZE) { ei_28bd0(GM_PASS); }
GM_HLE_VOID(fn_3_85E20, A(0), EI_SIZE) { ei_28bf0(GM_PASS); }
GM_HLE_VOID(fn_3_85F80, A(0), EI_SIZE) { ei_effect_8d50(GM_PASS); }
GM_HLE_VOID(fn_3_86070, A(0), EI_SIZE) { ei_28e40(GM_PASS); }
GM_HLE_VOID(fn_3_860F0, A(0), EI_SIZE) { ei_28ec0(GM_PASS); }
GM_HLE_VOID(fn_3_86190, A(0), EI_SIZE) { ei_28f60(GM_PASS); }
GM_HLE_VOID(fn_3_86240, A(0), EI_SIZE) { ei_29010(GM_PASS); }
GM_HLE_VOID(fn_3_862E0, A(0), EI_SIZE) { ei_290b0(GM_PASS); }
GM_HLE_VOID(fn_3_86310, A(0), EI_SIZE) { ei_290e0(GM_PASS); }
GM_HLE_INT (fn_3_86330, A(0), EI_SIZE) { ei_29100(GM_PASS); }
GM_HLE_VOID(fn_3_86380, A(0), EI_SIZE) { ei_29150(GM_PASS); }
GM_HLE_INT (fn_3_86420, A(0), EI_SIZE) { ei_291f0(GM_PASS); }
GM_HLE_VOID(fn_3_86450, A(0), EI_SIZE) { ei_setAnim_9220(GM_PASS); }
GM_HLE_VOID(fn_3_864F0, A(0), EI_SIZE) { ei_292c0(GM_PASS); }
GM_HLE_VOID(fn_3_86504, A(0), EI_SIZE) { ei_noop_292d4(GM_PASS); }
GM_HLE_VOID(fn_3_86510, A(0), EI_SIZE) { ei_292e0(GM_PASS); }
GM_HLE_INT (fn_3_86520, A(0), EI_SIZE) { ei_292f0(GM_PASS); }
GM_HLE_VOID(fn_3_86590, A(0), EI_SIZE) { ei_29360(GM_PASS); }
GM_HLE_VOID(fn_3_86660, A(0), EI_SIZE) { ei_29430(GM_PASS); }
GM_HLE_VOID(fn_3_86900, A(0), EI_SIZE) { ei_initializeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_86950, A(0), EI_SIZE) { ei_finalizeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_86960, A(0), EI_SIZE) { ei_executeState_UpMove(GM_PASS); }
GM_HLE_VOID(fn_3_86A10, A(0), EI_SIZE) { ei_initializeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_86A60, A(0), EI_SIZE) { ei_finalizeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_86A70, A(0), EI_SIZE) { ei_executeState_DownMove(GM_PASS); }
GM_HLE_VOID(fn_3_86B00, A(0), EI_SIZE) { ei_initializeState_DropMove(GM_PASS); }
GM_HLE_VOID(fn_3_86C70, A(0), EI_SIZE) { ei_finalizeState_DropMove(GM_PASS); }
GM_HLE_VOID(fn_3_86C80, A(0), EI_SIZE) { ei_executeState_DropMove(GM_PASS); }
GM_HLE_VOID(fn_3_86D50, A(0), EI_SIZE) { ei_initializeState_RedCoinFlash(GM_PASS); }
GM_HLE_VOID(fn_3_86DD0, A(0), EI_SIZE) { ei_finalizeState_RedCoinFlash(GM_PASS); }
GM_HLE_VOID(fn_3_86DE0, A(0), EI_SIZE) { ei_executeState_RedCoinFlash(GM_PASS); }
GM_HLE_VOID(fn_3_86F00, A(0), EI_SIZE) { ei_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_86F30, A(0), EI_SIZE) { ei_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_86F40, A(0), EI_SIZE) { ei_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_87220, A(0), EI_SIZE) { ei_initializeState_KinokoMove(GM_PASS); }
GM_HLE_VOID(fn_3_872C0, A(0), EI_SIZE) { ei_finalizeState_KinokoMove(GM_PASS); }
GM_HLE_VOID(fn_3_872D0, A(0), EI_SIZE) { ei_executeState_KinokoMove(GM_PASS); }
GM_HLE_VOID(fn_3_874C0, A(0), EI_SIZE) { ei_initializeState_StarMove(GM_PASS); }
GM_HLE_VOID(fn_3_87540, A(0), EI_SIZE) { ei_finalizeState_StarMove(GM_PASS); }
GM_HLE_VOID(fn_3_87550, A(0), EI_SIZE) { ei_executeState_StarMove(GM_PASS); }
GM_HLE_VOID(fn_3_876F0, A(0), EI_SIZE) { ei_initializeState_PropellerMove(GM_PASS); }
GM_HLE_VOID(fn_3_877E0, A(0), EI_SIZE) { ei_finalizeState_PropellerMove(GM_PASS); }
GM_HLE_VOID(fn_3_877F0, A(0), EI_SIZE) { ei_executeState_PropellerMove(GM_PASS); }
GM_HLE_VOID(fn_3_87890, A(0), EI_SIZE) { ei_initializeState_EggCreateUp(GM_PASS); }
GM_HLE_VOID(fn_3_87990, A(0), EI_SIZE) { ei_finalizeState_EggCreateUp(GM_PASS); }
GM_HLE_VOID(fn_3_879A0, A(0), EI_SIZE) { ei_executeState_EggCreateUp(GM_PASS); }
GM_HLE_VOID(fn_3_87AC0, A(0), EI_SIZE) { ei_initializeState_ObliquelyMove(GM_PASS); }
GM_HLE_VOID(fn_3_87B40, A(0), EI_SIZE) { ei_finalizeState_ObliquelyMove(GM_PASS); }
GM_HLE_VOID(fn_3_87B50, A(0), EI_SIZE) { ei_executeState_ObliquelyMove(GM_PASS); }
GM_HLE_VOID(fn_3_87BD0, A(0), EI_SIZE) { ei_initializeState_MeterDropMove(GM_PASS); }
GM_HLE_VOID(fn_3_87C50, A(0), EI_SIZE) { ei_finalizeState_MeterDropMove(GM_PASS); }
GM_HLE_VOID(fn_3_87C60, A(0), EI_SIZE) { ei_executeState_MeterDropMove(GM_PASS); }
GM_HLE_VOID(fn_3_87CF0, A(0), EI_SIZE) { ei_initializeState_CoinJump(GM_PASS); }
GM_HLE_VOID(fn_3_87E20, A(0), EI_SIZE) { ei_finalizeState_CoinJump(GM_PASS); }
GM_HLE_VOID(fn_3_87E30, A(0), EI_SIZE) { e9_selftest(GM_PASS); ei_executeState_CoinJump(GM_PASS); }
GM_HLE_VOID(fn_3_87F30, A(0), EI_SIZE) { ei_initializeState_ControlMove(GM_PASS); }
GM_HLE_VOID(fn_3_87F40, A(0), EI_SIZE) { ei_finalizeState_ControlMove(GM_PASS); }
GM_HLE_VOID(fn_3_87F50, A(0), EI_SIZE) { ei_executeState_ControlMove(GM_PASS); }
GM_HLE_VOID(fn_3_87FA0, A(0), EI_SIZE) { ei_initializeState_FreeDrop(GM_PASS); }
GM_HLE_VOID(fn_3_88050, A(0), EI_SIZE) { ei_finalizeState_FreeDrop(GM_PASS); }
GM_HLE_VOID(fn_3_88060, A(0), EI_SIZE) { ei_executeState_FreeDrop(GM_PASS); }
GM_HLE_VOID(fn_3_880E0, A(0), EI_SIZE) { ei_initializeState_ObliquelyJumpMove(GM_PASS); }
GM_HLE_VOID(fn_3_88200, A(0), EI_SIZE) { ei_finalizeState_ObliquelyJumpMove(GM_PASS); }
GM_HLE_VOID(fn_3_88210, A(0), EI_SIZE) { ei_executeState_ObliquelyJumpMove(GM_PASS); }
GM_HLE_VOID(fn_3_88390, A(0), EI_SIZE) { ei_initializeState_BlockAppearMultiJumpUp(GM_PASS); }
GM_HLE_VOID(fn_3_88500, A(0), EI_SIZE) { ei_finalizeState_BlockAppearMultiJumpUp(GM_PASS); }
GM_HLE_VOID(fn_3_88510, A(0), EI_SIZE) { ei_executeState_BlockAppearMultiJumpUp(GM_PASS); }
GM_HLE_VOID(fn_3_88520, A(0), EI_SIZE) { ei_initializeState_BlockAppearMultiJumpDown(GM_PASS); }
GM_HLE_VOID(fn_3_88710, A(0), EI_SIZE) { ei_finalizeState_BlockAppearMultiJumpDown(GM_PASS); }
GM_HLE_VOID(fn_3_88720, A(0), EI_SIZE) { ei_executeState_BlockAppearMultiJumpDown(GM_PASS); }
GM_HLE_VOID(fn_3_887D0, A(0), EI_SIZE) { ei_initializeState_BigCoinJump(GM_PASS); }
GM_HLE_VOID(fn_3_88920, A(0), EI_SIZE) { ei_finalizeState_BigCoinJump(GM_PASS); }
GM_HLE_VOID(fn_3_88930, A(0), EI_SIZE) { ei_executeState_BigCoinJump(GM_PASS); }
GM_HLE_VOID(fn_3_889D0, A(0), EI_SIZE) { ei_initializeState_BigCoinBreak(GM_PASS); }
GM_HLE_VOID(fn_3_88AC0, A(0), EI_SIZE) { ei_finalizeState_BigCoinBreak(GM_PASS); }
GM_HLE_VOID(fn_3_88AD0, A(0), EI_SIZE) { ei_executeState_BigCoinBreak(GM_PASS); }
GM_HLE_VOID(fn_3_88C40, A(0), EI_SIZE) { ei_initializeState_AkoyaLinkWait(GM_PASS); }
GM_HLE_VOID(fn_3_88C50, A(0), EI_SIZE) { ei_finalizeState_AkoyaLinkWait(GM_PASS); }
GM_HLE_VOID(fn_3_88C60, A(0), EI_SIZE) { ei_executeState_AkoyaLinkWait(GM_PASS); }
GM_HLE_VOID(fn_3_88D30, A(0), EI_SIZE) { ei_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_88F00, A(0), EI_SIZE) { ei_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_88F10, A(0), EI_SIZE) { ei_executeState_EatOut(GM_PASS); }
GM_HLE_INT (daEnItem_c__GetWhetherPlayerCanGetPowerupOrNot, A(0), EI_SIZE) { ei_daEnItem_c__GetWhetherPlayerCanGetPoweru(GM_PASS); }
GM_HLE_VOID(fn_3_89150, A(0), EI_SIZE) { ei_2bf20(GM_PASS); }
GM_HLE_VOID(fn_3_892A0, A(0), EI_SIZE) { ei_2c070(GM_PASS); }
GM_HLE_INT (fn_3_89340, A(0), EI_SIZE) { ei_2c110(GM_PASS); }
GM_HLE_VOID(fn_3_89370, A(0), EI_SIZE) { ei_2c140(GM_PASS); }
GM_HLE_INT (fn_3_893A0, A(0), EI_SIZE) { ei_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_89500, A(0), EI_SIZE) { ei_sinit(GM_PASS); }
GM_HLE_INT (fn_3_8A590, A(0), EI_SIZE) { ei_2d360(GM_PASS); }
GM_HLE_INT (fn_3_8A880, A(0), EII_SIZE) { eii_build(GM_PASS); }
GM_HLE_INT (fn_3_8A960, A(0), EII_SIZE) { eii_mvt1E78_dtor(GM_PASS); }
GM_HLE_INT (fn_3_8A9A0, A(0), EII_SIZE) { eii_create(GM_PASS); }
GM_HLE_INT (fn_3_8AB40, A(0), EII_SIZE) { eii_execute(GM_PASS); }
GM_HLE_INT (fn_3_8ABA0, A(0), EII_SIZE) { eii_draw(GM_PASS); }
GM_HLE_INT (fn_3_8ABD0, A(0), EII_SIZE) { eii_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_8AC00, A(0), EII_SIZE) { eii_calcModel_d9d0(GM_PASS); }
GM_HLE_VOID(fn_3_8AD40, A(0), EII_SIZE) { eii_createModel_db10(GM_PASS); }
GM_HLE_VOID(fn_3_8AF40, A(0), EII_SIZE) { eii_mvt1E78_C(GM_PASS); }
GM_HLE_VOID(fn_3_8AFD0, A(0), EII_SIZE) { eii_2dda0(GM_PASS); }
GM_HLE_VOID(fn_3_8B034, A(0), EII_SIZE) { eii_noop_2de04(GM_PASS); }
GM_HLE_INT (fn_3_8B040, A(0), EII_SIZE) { eii_2de10(GM_PASS); }
GM_HLE_VOID(fn_3_8B140, A(0), EII_SIZE) { eii_2df10(GM_PASS); }
GM_HLE_VOID(fn_3_8B210, A(0), EII_SIZE) { eii_2dfe0(GM_PASS); }
GM_HLE_VOID(fn_3_8B280, A(0), EII_SIZE) { eii_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_8B2F0, A(0), EII_SIZE) { eii_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_8B300, A(0), EII_SIZE) { eii_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_8B3C0, A(0), EII_SIZE) { eii_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8B3D0, A(0), EII_SIZE) { eii_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8B3E0, A(0), EII_SIZE) { eii_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8B450, A(0), EII_SIZE) { eii_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_3_8B460, A(0), EII_SIZE) { eii_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_3_8B470, A(0), EII_SIZE) { eii_executeState_DemoWait(GM_PASS); }
GM_HLE_INT (fn_3_8B4C0, A(0), EII_SIZE) { eii_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_8B560, A(0), EII_SIZE) { eii_sinit(GM_PASS); }
GM_HLE_INT (fn_3_8B960, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_3_8B9B0, A(0), EN_SIZE) { en_create(GM_PASS); }
GM_HLE_INT (fn_3_8B9E0, A(0), EN_SIZE) { en_execute(GM_PASS); }
GM_HLE_INT (fn_3_8B9F0, A(0), EN_SIZE) { en_draw(GM_PASS); }
GM_HLE_VOID(fn_3_8BA00, A(0), EN_SIZE) { en_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_8BA10, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_8BA20, A(0), EN_SIZE) { en_dtor(GM_PASS); }
GM_HLE_INT (fn_3_8BA80, A(0), EJF_SIZE) { ejf_build(GM_PASS); }
GM_HLE_VOID(fn_3_8BC30, A(0), EJF_SIZE) { ejf_createModel_ea00(GM_PASS); }
GM_HLE_VOID(fn_3_8BEB0, A(0), EJF_SIZE) { ejf_2ec80(GM_PASS); }
GM_HLE_VOID(fn_3_8BF40, A(0), EJF_SIZE) { ejf_calcModel_ed10(GM_PASS); }
GM_HLE_VOID(fn_3_8C060, A(0), EJF_SIZE) { ejf_2ee30(GM_PASS); }
GM_HLE_VOID(fn_3_8C0D0, A(0), EJF_SIZE) { ejf_2eea0(GM_PASS); }
GM_HLE_VOID(fn_3_8C120, A(0), EJF_SIZE) { ejf_2eef0(GM_PASS); }
GM_HLE_VOID(fn_3_8C1A0, A(0), EJF_SIZE) { ejf_2ef70(GM_PASS); }
GM_HLE_VOID(fn_3_8C220, A(0), EJF_SIZE) { ejf_2eff0(GM_PASS); }
GM_HLE_VOID(fn_3_8C2C0, A(0), EJF_SIZE) { ejf_2f090(GM_PASS); }
GM_HLE_INT (fn_3_8C2D0, A(0), EJF_SIZE) { ejf_create(GM_PASS); }
GM_HLE_VOID(fn_3_8C460, A(0), EJF_SIZE) { ejf_createModel_f230(GM_PASS); }
GM_HLE_INT (fn_3_8C6F0, A(0), EJF_SIZE) { ejf_execute(GM_PASS); }
GM_HLE_INT (fn_3_8C960, A(0), EJF_SIZE) { ejf_draw(GM_PASS); }
GM_HLE_VOID(fn_3_8C9C0, A(0), EJF_SIZE) { ejf_calcModel_f790(GM_PASS); }
GM_HLE_VOID(fn_3_8CAB0, A(0), EJF_SIZE) { ejf_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_3_8CAC0, A(0), EJF_SIZE) { ejf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_8CB30, A(0), EJF_SIZE) { ejf_initializeState_MoveUp(GM_PASS); }
GM_HLE_VOID(fn_3_8CBD0, A(0), EJF_SIZE) { ejf_finalizeState_MoveUp(GM_PASS); }
GM_HLE_VOID(fn_3_8CBE0, A(0), EJF_SIZE) { ejf_executeState_MoveUp(GM_PASS); }
GM_HLE_VOID(fn_3_8CE70, A(0), EJF_SIZE) { ejf_initializeState_MoveDown(GM_PASS); }
GM_HLE_VOID(fn_3_8CF30, A(0), EJF_SIZE) { ejf_executeState_MoveDown(GM_PASS); }
GM_HLE_VOID(fn_3_8D270, A(0), EJF_SIZE) { ejf_finalizeState_MoveDown(GM_PASS); }
GM_HLE_VOID(fn_3_8D280, A(0), EJF_SIZE) { ejf_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8D330, A(0), EJF_SIZE) { ejf_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8D340, A(0), EJF_SIZE) { ejf_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_8D490, A(0), EJF_SIZE) { ejf_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_8D580, A(0), EJF_SIZE) { ejf_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_8D590, A(0), EJF_SIZE) { ejf_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_8D650, A(0), EJF_SIZE) { ejf_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_8D770, A(0), EJF_SIZE) { ejf_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_8D7F0, A(0), EJF_SIZE) { ejf_executeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_8D870, A(0), EJF_SIZE) { ejf_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_8D880, A(0), EJF_SIZE) { ejf_setAnim_650(GM_PASS); }
GM_HLE_INT (fn_3_8D9F0, A(0), EJF_SIZE) { ejf_307c0(GM_PASS); }
GM_HLE_INT (fn_3_8DA80, A(0), EJF_SIZE) { ejf_30850(GM_PASS); }
GM_HLE_VOID(fn_3_8DC30, A(0), EJF_SIZE) { ejf_30a00(GM_PASS); }
GM_HLE_VOID(fn_3_8DC90, A(0), EJF_SIZE) { ejf_30a60(GM_PASS); }
GM_HLE_VOID(fn_3_8DD30, A(0), EJF_SIZE) { ejf_setAnim_b00(GM_PASS); }
GM_HLE_VOID(fn_3_8DE00, A(0), EJF_SIZE) { ejf_30bd0(GM_PASS); }
GM_HLE_VOID(fn_3_8DFB0, A(0), EJF_SIZE) { ejf_30d80(GM_PASS); }
GM_HLE_VOID(fn_3_8E0A0, A(0), EJF_SIZE) { ejf_30e70(GM_PASS); }
GM_HLE_VOID(fn_3_8E150, A(0), EJF_SIZE) { ejf_30f20(GM_PASS); }
GM_HLE_INT (fn_3_8E1E0, A(0), EJF_SIZE) { ejf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_8E300, A(0), EJF_SIZE) { ejf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_8E7E0, A(0), EJF_SIZE) { ejf_315b0(GM_PASS); }
GM_HLE_INT (fn_3_8E7F0, A(0), EJF_SIZE) { ejf_315c0(GM_PASS); }
GM_HLE_INT (fn_3_8EAE0, A(0), EJBF_SIZE) { ejbf_build(GM_PASS); }
GM_HLE_INT (fn_3_8EBC0, A(0), EJBF_SIZE) { ejbf_31990(GM_PASS); }
GM_HLE_VOID(fn_3_8EC70, A(0), EJBF_SIZE) { ejbf_31a40(GM_PASS); }
GM_HLE_INT (fn_3_8ED80, A(0), EJBF_SIZE) { ejbf_createIceActor(GM_PASS); }
GM_HLE_INT (fn_3_8EEC0, A(0), EJBF_SIZE) { ejbf_31c90(GM_PASS); }
GM_HLE_VOID(fn_3_8EF70, A(0), EJBF_SIZE) { ejbf_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_8F170, A(0), EJBF_SIZE) { ejbf_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_8F1C0, A(0), EJBF_SIZE) { ejbf_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_3_8F200, A(0), EJBF_SIZE) { ejbf_removeCc(GM_PASS); }
GM_HLE_VOID(fn_3_8F240, A(0), EJBF_SIZE) { ejbf_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_3_8F280, A(0), EJBF_SIZE) { ejbf_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_3_8F2E0, A(0), EJBF_SIZE) { ejbf_YoshiFumiScoreSet(GM_PASS); }
GM_HLE_VOID(fn_3_8F2F0, A(0), EJBF_SIZE) { ejbf_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_3_8F300, A(0), EJBF_SIZE) { ejbf_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_8F310, A(0), EJBF_SIZE) { ejbf_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_8F320, A(0), EJBF_SIZE) { ejbf_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_3_8F330, A(0), EJBF_SIZE) { ejbf_playSound_2100(GM_PASS); }
GM_HLE_VOID(fn_3_8F380, A(0), EJBF_SIZE) { ejbf_playSound_2150(GM_PASS); }
GM_HLE_INT (fn_3_8F3D0, A(0), EJBF_SIZE) { ejbf_321a0(GM_PASS); }
GM_HLE_VOID(fn_3_8F3E0, A(0), EJBF_SIZE) { ejbf_321b0(GM_PASS); }
GM_HLE_INT (fn_3_8F3F0, A(0), EJBF_SIZE) { ejbf_dtor(GM_PASS); }
GM_HLE_INT (fn_3_8F4A0, A(0), EJBP_SIZE) { ejbp_build(GM_PASS); }
GM_HLE_INT (fn_3_8F580, A(0), EJBP_SIZE) { ejbp_32350(GM_PASS); }
GM_HLE_VOID(fn_3_8F630, A(0), EJBP_SIZE) { ejbp_32400(GM_PASS); }
GM_HLE_INT (fn_3_8F6B0, A(0), EJBP_SIZE) { ejbp_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_8F7F0, A(0), EJBP_SIZE) { ejbp_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_8F9F0, A(0), EJBP_SIZE) { ejbp_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_8FA60, A(0), EJBP_SIZE) { ejbp_noop_32830(GM_PASS); }
GM_HLE_VOID(fn_3_8FA70, A(0), EJBP_SIZE) { ejbp_noop_32840(GM_PASS); }
GM_HLE_VOID(fn_3_8FA80, A(0), EJBP_SIZE) { ejbp_playSound_2850(GM_PASS); }
GM_HLE_VOID(fn_3_8FAD0, A(0), EJBP_SIZE) { ejbp_playSound_28a0(GM_PASS); }
GM_HLE_VOID(fn_3_8FB20, A(0), EJBP_SIZE) { ejbp_328f0(GM_PASS); }
GM_HLE_INT (fn_3_8FB30, A(0), EJBP_SIZE) { ejbp_dtor(GM_PASS); }
GM_HLE_INT (fn_3_8FBE0, A(0), ENJF_SIZE) { enjf_build(GM_PASS); }
GM_HLE_INT (fn_3_8FCC0, A(0), ENJF_SIZE) { enjf_32a90(GM_PASS); }
GM_HLE_VOID(fn_3_8FD60, A(0), ENJF_SIZE) { enjf_32b30(GM_PASS); }
GM_HLE_INT (fn_3_8FE00, A(0), ENJF_SIZE) { enjf_32bd0(GM_PASS); }
GM_HLE_VOID(fn_3_8FF10, A(0), ENJF_SIZE) { enjf_32ce0(GM_PASS); }
GM_HLE_VOID(fn_3_8FF20, A(0), ENJF_SIZE) { enjf_noop_32cf0(GM_PASS); }
GM_HLE_VOID(fn_3_8FF30, A(0), ENJF_SIZE) { enjf_noop_32d00(GM_PASS); }
GM_HLE_INT (fn_3_8FF40, A(0), ENJF_SIZE) { enjf_32d10(GM_PASS); }
GM_HLE_INT (fn_3_90020, A(0), ENJF_SIZE) { enjf_32df0(GM_PASS); }
GM_HLE_VOID(fn_3_900C0, A(0), ENJF_SIZE) { enjf_returnState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_90140, A(0), ENJF_SIZE) { enjf_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_90150, A(0), ENJF_SIZE) { enjf_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_90160, A(0), ENJF_SIZE) { enjf_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_90220, A(0), ENJF_SIZE) { enjf_initializeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_3_90230, A(0), ENJF_SIZE) { enjf_finalizeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_3_90240, A(0), ENJF_SIZE) { enjf_executeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_3_90380, A(0), ENJF_SIZE) { enjf_noop_33150(GM_PASS); }
GM_HLE_VOID(fn_3_90390, A(0), ENJF_SIZE) { enjf_noop_33160(GM_PASS); }
GM_HLE_VOID(fn_3_903A0, A(0), ENJF_SIZE) { enjf_33170(GM_PASS); }
GM_HLE_VOID(fn_3_905A0, A(0), ENJF_SIZE) { enjf_playSound_3370(GM_PASS); }
GM_HLE_INT (fn_3_905F0, A(0), ENJF_SIZE) { enjf_333c0(GM_PASS); }
GM_HLE_VOID(fn_3_90600, A(0), ENJF_SIZE) { enjf_playSound_33d0(GM_PASS); }
GM_HLE_VOID(fn_3_90650, A(0), ENJF_SIZE) { enjf_sinit(GM_PASS); }
GM_HLE_INT (fn_3_90A50, A(0), EJP_SIZE) { ejp_build(GM_PASS); }
GM_HLE_VOID(fn_3_90B30, A(0), EJP_SIZE) { ejp_33900(GM_PASS); }
GM_HLE_VOID(fn_3_90C00, A(0), EJP_SIZE) { ejp_339d0(GM_PASS); }
GM_HLE_VOID(fn_3_90C90, A(0), EJP_SIZE) { ejp_noop_33a60(GM_PASS); }
GM_HLE_VOID(fn_3_90CA0, A(0), EJP_SIZE) { ejp_33a70(GM_PASS); }
GM_HLE_VOID(fn_3_90E40, A(0), EJP_SIZE) { ejp_playSound_3c10(GM_PASS); }
GM_HLE_VOID(fn_3_90E90, A(0), EJP_SIZE) { ejp_33c60(GM_PASS); }
GM_HLE_VOID(fn_3_90EB0, A(0), EJP_SIZE) { ejp_noop_33c80(GM_PASS); }
GM_HLE_VOID(fn_3_90EC0, A(0), EJP_SIZE) { ejp_33c90(GM_PASS); }
GM_HLE_VOID(fn_3_90FB0, A(0), EJP_SIZE) { ejp_sinit(GM_PASS); }
GM_HLE_INT (fn_3_91250, A(0), EJP_SIZE) { ejp_34020(GM_PASS); }
GM_HLE_INT (fn_3_91260, A(0), EJP_SIZE) { ejp_34030(GM_PASS); }
GM_HLE_INT (fn_3_91550, A(0), EJ_SIZE) { ej_build(GM_PASS); }
GM_HLE_INT (fn_3_91620, A(0), EJ_SIZE) { ej_build_coin(GM_PASS); }
GM_HLE_INT (fn_3_916F0, A(0), EJ_SIZE) { ej_create(GM_PASS); }
GM_HLE_INT (fn_3_91910, A(0), EJ_SIZE) { ej_preExecute(GM_PASS); }
GM_HLE_INT (fn_3_91990, A(0), EJ_SIZE) { ej_execute(GM_PASS); }
GM_HLE_INT (fn_3_91A20, A(0), EJ_SIZE) { ej_draw(GM_PASS); }
GM_HLE_INT (fn_3_91A50, A(0), EJ_SIZE) { ej_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_91AC0, A(0), EJ_SIZE) { ej_calcModel_4890(GM_PASS); }
GM_HLE_VOID(fn_3_91C20, A(0), EJ_SIZE) { ej_effect_49f0(GM_PASS); }
GM_HLE_VOID(fn_3_91C40, A(0), EJ_SIZE) { ej_34a10(GM_PASS); }
GM_HLE_VOID(fn_3_91C78, A(0), EJ_SIZE) { ej_noop_34a48(GM_PASS); }
GM_HLE_VOID(fn_3_91C80, A(0), EJ_SIZE) { ej_34a50(GM_PASS); }
GM_HLE_INT (fn_3_91CB0, A(0), EJ_SIZE) { ej_34a80(GM_PASS); }
GM_HLE_VOID(fn_3_91DB0, A(0), EJ_SIZE) { ej_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_91DC4, A(0), EJ_SIZE) { ej_noop_34b94(GM_PASS); }
GM_HLE_VOID(fn_3_91DD0, A(0), EJ_SIZE) { ej_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_91DE4, A(0), EJ_SIZE) { ej_noop_34bb4(GM_PASS); }
GM_HLE_INT (fn_3_91DF0, A(0), EJ_SIZE) { ej_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_91E20, A(0), EJ_SIZE) { ej_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_91E50, A(0), EJ_SIZE) { ej_34c20(GM_PASS); }
GM_HLE_VOID(fn_3_91F60, A(0), EJ_SIZE) { ej_34d30(GM_PASS); }
GM_HLE_VOID(fn_3_91FE0, A(0), EJ_SIZE) { ej_createModel_4db0(GM_PASS); }
GM_HLE_VOID(fn_3_92100, A(0), EJ_SIZE) { ej_34ed0(GM_PASS); }
GM_HLE_INT (fn_3_921D0, A(0), EJ_SIZE) { ej_34fa0(GM_PASS); }
GM_HLE_VOID(fn_3_92230, A(0), EJ_SIZE) { ej_35000(GM_PASS); }
GM_HLE_VOID(fn_3_922C0, A(0), EJ_SIZE) { ej_35090(GM_PASS); }
GM_HLE_VOID(fn_3_92360, A(0), EJ_SIZE) { ej_initializeState_EntryBlock(GM_PASS); }
GM_HLE_VOID(fn_3_924C0, A(0), EJ_SIZE) { ej_finalizeState_EntryBlock(GM_PASS); }
GM_HLE_VOID(fn_3_924D0, A(0), EJ_SIZE) { ej_executeState_EntryBlock(GM_PASS); }
GM_HLE_VOID(fn_3_92620, A(0), EJ_SIZE) { ej_initializeState_EntryJugem(GM_PASS); }
GM_HLE_VOID(fn_3_92700, A(0), EJ_SIZE) { ej_finalizeState_EntryJugem(GM_PASS); }
GM_HLE_VOID(fn_3_92710, A(0), EJ_SIZE) { ej_executeState_EntryJugem(GM_PASS); }
GM_HLE_VOID(fn_3_928C0, A(0), EJ_SIZE) { ej_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_92950, A(0), EJ_SIZE) { ej_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_92960, A(0), EJ_SIZE) { ej_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_92AA0, A(0), EJ_SIZE) { ej_initializeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_92AC0, A(0), EJ_SIZE) { ej_finalizeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_92AD0, A(0), EJ_SIZE) { ej_executeState_Escape(GM_PASS); }
GM_HLE_VOID(fn_3_92B80, A(0), EJ_SIZE) { ej_initializeState_CloudWait(GM_PASS); }
GM_HLE_VOID(fn_3_92BA0, A(0), EJ_SIZE) { ej_finalizeState_CloudWait(GM_PASS); }
GM_HLE_VOID(fn_3_92BB0, A(0), EJ_SIZE) { ej_executeState_CloudWait(GM_PASS); }
GM_HLE_VOID(fn_3_92D20, A(0), EJ_SIZE) { ej_initializeState_CloudMove(GM_PASS); }
GM_HLE_VOID(fn_3_92DE0, A(0), EJ_SIZE) { ej_finalizeState_CloudMove(GM_PASS); }
GM_HLE_VOID(fn_3_92E50, A(0), EJ_SIZE) { ej_executeState_CloudMove(GM_PASS); }
GM_HLE_VOID(fn_3_932F0, A(0), EJ_SIZE) { ej_360c0(GM_PASS); }
GM_HLE_INT (fn_3_93320, A(0), EJ_SIZE) { ej_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_93330, A(0), EJ_SIZE) { ej_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_933F0, A(0), EJ_SIZE) { ej_sinit(GM_PASS); }
GM_HLE_INT (fn_3_93A20, A(0), EJB_SIZE) { ejb_build(GM_PASS); }
GM_HLE_INT (fn_3_93B10, A(0), EJB_SIZE) { ejb_create(GM_PASS); }
GM_HLE_INT (fn_3_93C30, A(0), EJB_SIZE) { ejb_execute(GM_PASS); }
GM_HLE_INT (fn_3_93D00, A(0), EJB_SIZE) { ejb_draw(GM_PASS); }
GM_HLE_INT (fn_3_93D30, A(0), EJB_SIZE) { ejb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_93D60, A(0), EJB_SIZE) { ejb_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_3_93D70, A(0), EJB_SIZE) { ejb_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_93EB0, A(0), EJB_SIZE) { ejb_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_93EC0, A(0), EJB_SIZE) { ejb_36c90(GM_PASS); }
GM_HLE_VOID(fn_3_93F50, A(0), EJB_SIZE) { ejb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_93FB0, A(0), EJB_SIZE) { ejb_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_94010, A(0), EJB_SIZE) { ejb_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_941B0, A(0), EJB_SIZE) { ejb_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_94340, A(0), EJB_SIZE) { ejb_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_3_944F0, A(0), EJB_SIZE) { ejb_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_3_94500, A(0), EJB_SIZE) { ejb_setEatTongue(GM_PASS); }
GM_HLE_VOID(fn_3_94560, A(0), EJB_SIZE) { ejb_setIceAnm(GM_PASS); }
GM_HLE_INT (fn_3_945E0, A(0), EJB_SIZE) { ejb_createIceActor(GM_PASS); }
GM_HLE_VOID(fn_3_94700, A(0), EJB_SIZE) { ejb_374d0(GM_PASS); }
GM_HLE_VOID(fn_3_94790, A(0), EJB_SIZE) { ejb_calcModel_7560(GM_PASS); }
GM_HLE_VOID(fn_3_948C0, A(0), EJB_SIZE) { ejb_createModel_7690(GM_PASS); }
GM_HLE_VOID(fn_3_949E0, A(0), EJB_SIZE) { ejb_setAnim_77b0(GM_PASS); }
GM_HLE_VOID(fn_3_94A80, A(0), EJB_SIZE) { ejb_37850(GM_PASS); }
GM_HLE_INT (fn_3_94B00, A(0), EJB_SIZE) { ejb_378d0(GM_PASS); }
GM_HLE_VOID(fn_3_94C20, A(0), EJB_SIZE) { ejb_playSound_79f0(GM_PASS); }
GM_HLE_INT (fn_3_94DC0, A(0), EJB_SIZE) { ejb_37b90(GM_PASS); }
GM_HLE_VOID(fn_3_94FD0, A(0), EJB_SIZE) { ejb_37da0(GM_PASS); }
GM_HLE_VOID(fn_3_95030, A(0), EJB_SIZE) { ejb_37e00(GM_PASS); }
GM_HLE_VOID(fn_3_95040, A(0), EJB_SIZE) { ejb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_95050, A(0), EJB_SIZE) { ejb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_95060, A(0), EJB_SIZE) { ejb_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_95190, A(0), EJB_SIZE) { ejb_initializeState_ThrowActor(GM_PASS); }
GM_HLE_VOID(fn_3_951D0, A(0), EJB_SIZE) { ejb_finalizeState_ThrowActor(GM_PASS); }
GM_HLE_VOID(fn_3_951E0, A(0), EJB_SIZE) { ejb_executeState_ThrowActor(GM_PASS); }
GM_HLE_VOID(fn_3_95230, A(0), EJB_SIZE) { ejb_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_952B0, A(0), EJB_SIZE) { ejb_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_952C0, A(0), EJB_SIZE) { ejb_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_95330, A(0), EJB_SIZE) { ejb_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_95380, A(0), EJB_SIZE) { ejb_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_95390, A(0), EJB_SIZE) { ejb_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_95440, A(0), EJB_SIZE) { ejb_FumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_3_95450, A(0), EJB_SIZE) { ejb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_95540, A(0), EJB_SIZE) { ejb_sinit(GM_PASS); }
GM_HLE_INT (fn_3_95970, A(0), EJB_SIZE) { ejb_38740(GM_PASS); }
GM_HLE_INT (fn_3_95980, A(0), EJB_SIZE) { ejb_38750(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en09)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_en-09.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define E9_SCRATCH          0x80380000u
#define E9_SCRATCH_LEN      0x2000
#define E9_S_PTR            (E9_SCRATCH + 0x1FF0)
#define E9_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E9_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E9_LOWMEM_LEN       0x20000
static const gm_test_t e9_tests[] = {
    GM_TEST(fn_3_84AA0, 0, ""), GM_TEST(fn_3_84C00, 0, "i"), GM_TEST(fn_3_84D90, 0, ""), GM_TEST(fn_3_84DA0, 0, "i"),
    GM_TEST(fn_3_84DC0, 0, ""), GM_TEST(fn_3_84DE0, 0, ""), GM_TEST(fn_3_85520, 0, "i"), GM_TEST(fn_3_85C30, 0, "P"),
    GM_TEST(fn_3_86504, 0, ""), GM_TEST(fn_3_86520, 0, ""), GM_TEST(fn_3_86950, 0, ""), GM_TEST(fn_3_86A60, 0, ""),
    GM_TEST(fn_3_86C70, 0, ""), GM_TEST(fn_3_86DD0, 0, ""), GM_TEST(fn_3_86F30, 0, ""), GM_TEST(fn_3_872C0, 0, ""),
    GM_TEST(fn_3_87540, 0, ""), GM_TEST(fn_3_877E0, 0, ""), GM_TEST(fn_3_87990, 0, ""), GM_TEST(fn_3_87B40, 0, ""),
    GM_TEST(fn_3_87C50, 0, ""), GM_TEST(fn_3_87E20, 0, ""), GM_TEST(fn_3_87F30, 0, ""), GM_TEST(fn_3_87F40, 0, ""),
    GM_TEST(fn_3_88050, 0, ""), GM_TEST(fn_3_88200, 0, ""), GM_TEST(fn_3_88920, 0, ""), GM_TEST(fn_3_88AC0, 0, ""),
    GM_TEST(fn_3_88C40, 0, ""), GM_TEST(fn_3_88C50, 0, ""), GM_TEST(fn_3_88F00, 0, ""), GM_TEST(fn_3_89340, 0, ""),
    GM_TEST(fn_3_89370, 0, "i"), GM_TEST(fn_3_8A590, 0, ""), GM_TEST(fn_3_8B034, 0, ""), GM_TEST(fn_3_8B210, 0, "P"),
    GM_TEST(fn_3_8B2F0, 0, ""), GM_TEST(fn_3_8B3C0, 0, ""), GM_TEST(fn_3_8B3D0, 0, ""), GM_TEST(fn_3_8B450, 0, ""),
    GM_TEST(fn_3_8B460, 0, ""), GM_TEST(fn_3_8B9E0, 0, ""), GM_TEST(fn_3_8B9F0, 0, ""), GM_TEST(fn_3_8BA00, 0, ""),
    GM_TEST(fn_3_8BA10, 0, ""), GM_TEST(fn_3_8C220, 0, "P"), GM_TEST(fn_3_8C2C0, 0, ""), GM_TEST(fn_3_8CBD0, 0, ""),
    GM_TEST(fn_3_8D270, 0, ""), GM_TEST(fn_3_8D330, 0, ""), GM_TEST(fn_3_8E150, 0, "P"), GM_TEST(fn_3_8E7E0, 0, ""),
    GM_TEST(fn_3_8E7F0, 0, ""), GM_TEST(fn_3_8EEC0, 0, "PP"), GM_TEST(fn_3_8F2E0, 0, ""), GM_TEST(fn_3_8F2F0, 0, ""),
    GM_TEST(fn_3_8F300, 0, ""), GM_TEST(fn_3_8F310, 0, ""), GM_TEST(fn_3_8F320, 0, ""), GM_TEST(fn_3_8F3D0, 0, ""),
    GM_TEST(fn_3_8F3E0, 0, ""), GM_TEST(fn_3_8FA60, 0, ""), GM_TEST(fn_3_8FA70, 0, ""), GM_TEST(fn_3_8FB20, 0, ""),
    GM_TEST(fn_3_8FCC0, 0, "PP"), GM_TEST(fn_3_8FD60, 0, "iP"), GM_TEST(fn_3_8FF10, 0, ""), GM_TEST(fn_3_8FF20, 0, ""),
    GM_TEST(fn_3_8FF30, 0, ""), GM_TEST(fn_3_90140, 0, ""), GM_TEST(fn_3_90150, 0, ""), GM_TEST(fn_3_90220, 0, ""),
    GM_TEST(fn_3_90230, 0, ""), GM_TEST(fn_3_90380, 0, ""), GM_TEST(fn_3_90390, 0, ""), GM_TEST(fn_3_905F0, 0, ""),
    GM_TEST(fn_3_90C90, 0, ""), GM_TEST(fn_3_90EB0, 0, ""), GM_TEST(fn_3_91250, 0, ""), GM_TEST(fn_3_91260, 0, ""),
    GM_TEST(fn_3_91C78, 0, ""), GM_TEST(fn_3_91C80, 0, "i"), GM_TEST(fn_3_91DC4, 0, ""), GM_TEST(fn_3_91DE4, 0, ""),
    GM_TEST(fn_3_924C0, 0, ""), GM_TEST(fn_3_92700, 0, ""), GM_TEST(fn_3_92950, 0, ""), GM_TEST(fn_3_92AA0, 0, "ii"),
    GM_TEST(fn_3_92AC0, 0, ""), GM_TEST(fn_3_92BA0, 0, ""), GM_TEST(fn_3_93320, 0, ""), GM_TEST(fn_3_944F0, 0, ""),
    GM_TEST(fn_3_95050, 0, ""), GM_TEST(fn_3_951D0, 0, ""), GM_TEST(fn_3_952B0, 0, ""), GM_TEST(fn_3_95380, 0, ""),
    GM_TEST(fn_3_95440, 0, ""), GM_TEST(fn_3_95970, 0, ""), GM_TEST(fn_3_95980, 0, ""),
};
static void e9_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E9_SCRATCH_LEN; a += 4)
        gm_set_u32(E9_SCRATCH + a, gm_rand() % 2 ? E9_SCRATCH + (gm_rand() % E9_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e9_arg(char k) {
    if (k == 'P') return E9_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void e9_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en09")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E9_SCRATCH, E9_SCRATCH_LEN, E9_LOWMEM, E9_LOWMEM_LEN };
    const gm_selftest_t t = { "en09", e9_tests, (int)(sizeof e9_tests / sizeof *e9_tests), 300, r, 2, e9_randomize, e9_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
