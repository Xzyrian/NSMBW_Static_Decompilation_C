/* gm_boss_04.c - d_en_bossNP's boss units (linked 0x80B45F20-0x80B59EFF), the profiles built at
 * 0x80B45F20-0x80B54610: daEnBossKoopaDemoCage_c (EN_BOSS_KOOPA_DEMO_CAGE),
 * daEnBossKoopaDemoKameck_c (EN_BOSS_KOOPA_DEMO_KAMECK), daEnBossKoopaDemoPeach_c
 * (EN_BOSS_KOOPA_DEMO_PEACH), daEnBossKoopaJrA_c (EN_BOSS_KOOPA_JR_A), daEnBossKoopaJrB_c
 * (EN_BOSS_KOOPA_JR_B), daEnBossKoopaJrC_c (EN_BOSS_KOOPA_JR_C), daEnBossLarry_c (EN_BOSS_LARRY),
 * daEnBossLemmy_c (EN_BOSS_LEMMY): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6; HANDOFF_boss-04.md). Functions that were in gm_eb_boss.c (the module's transliteration)
 * or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register; the virtuals by their
 * vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's from its d_enemy.hpp); the
 * rest by use (a name whose comment starts "probably" is a reading of its calls and fields, not of
 * every branch; "not read further" lists what a function calls and reads). Not here: the StateID
 * template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define EBKDC_SIZE          1712        /* daEnBossKoopaDemoCage_c */
#define EBKDK_SIZE          1920        /* daEnBossKoopaDemoKameck_c */
#define EBKDP_SIZE          1896        /* daEnBossKoopaDemoPeach_c */
#define EBKJA_SIZE          3480        /* daEnBossKoopaJrA_c */
#define EBKJB_SIZE          3448        /* daEnBossKoopaJrB_c */
#define EBKJC_SIZE          3256        /* daEnBossKoopaJrC_c */
#define EBL_SIZE            3736        /* daEnBossLarry_c */
#define EN_SIZE             4080        /* daEnBossLemmy_c */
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
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DSCOREMNG_C_SMC_SCORE_X 0x8042CC88u /* dScoreMng_c::smc_SCORE_X */
#define DSCOREMNG_C_SMC_SCORE_Y 0x8042CC8Cu /* dScoreMng_c::smc_SCORE_Y */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F04C0          0x802F04C0u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_803576F4          0x803576F4u /* (by use) */
#define D_80357874          0x80357874u /* (by use) */
#define D_803578B4          0x803578B4u /* (by use) */
#define D_803578F4          0x803578F4u /* (by use) */
#define D_80357974          0x80357974u /* (by use) */
#define D_80357AB4          0x80357AB4u /* (by use) */
#define D_80357E1C          0x80357E1Cu /* (by use) */
#define D_80357F9C          0x80357F9Cu /* (by use) */
#define D_803582C4          0x803582C4u /* (by use) */
#define D_80358304          0x80358304u /* (by use) */
#define D_80358344          0x80358344u /* (by use) */
#define D_80358384          0x80358384u /* (by use) */
#define D_80358404          0x80358404u /* (by use) */
#define D_80358584          0x80358584u /* (by use) */
#define D_803585C4          0x803585C4u /* (by use) */
#define D_803586C4          0x803586C4u /* (by use) */
#define D_80358704          0x80358704u /* (by use) */
#define D_80358744          0x80358744u /* (by use) */
#define D_80358784          0x80358784u /* (by use) */
#define D_803587C4          0x803587C4u /* (by use) */
#define D_80358804          0x80358804u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_80999CAC          0x80999CACu /* (by use) */
#define D_8099AB2C          0x8099AB2Cu /* (by use) */
#define D_8099AB6C          0x8099AB6Cu /* (by use) */
#define D_8099ABB0          0x8099ABB0u /* (by use) */
#define D_8099ABF0          0x8099ABF0u /* (by use) */
#define D_8099AC30          0x8099AC30u /* (by use) */
#define D_8099AC70          0x8099AC70u /* (by use) */
#define D_8099ACF0          0x8099ACF0u /* (by use) */
#define D_8099AD2C          0x8099AD2Cu /* (by use) */
#define D_8099AD6C          0x8099AD6Cu /* (by use) */
#define D_8099ADAC          0x8099ADACu /* (by use) */
#define D_8099ADEC          0x8099ADECu /* (by use) */
#define D_8099AE2C          0x8099AE2Cu /* (by use) */
#define D_80B1CF10          0x80B1CF10u /* (by use) */
#define D_80B26BB0          0x80B26BB0u /* (by use) */
#define D_80B391A0          0x80B391A0u /* (by use) */
#define D_80B51250          0x80B51250u /* (by use) */
#define EBKDC_BSS_C198      0x80B8C198u /* (daEnBossKoopaDemoCage_c's bss, by use) */
#define EBKDC_DATA_D2C0     0x80B7D2C0u /* (daEnBossKoopaDemoCage_c's data, by use) */
#define EBKDC_DATA_F220     0x80B7F220u /* (daEnBossKoopaDemoCage_c's data, by use) */
#define EBKDC_DATA_F228     0x80B7F228u /* (daEnBossKoopaDemoCage_c's data, by use) */
#define EBKDC_DATA_F234     0x80B7F234u /* (daEnBossKoopaDemoCage_c's data, by use) */
#define EBKDC_DATA_F604     0x80B7F604u /* (daEnBossKoopaDemoCage_c's data, by use) */
#define EBKDC_PROFILE       0x80B7F1E8u /* the profile EN_BOSS_KOOPA_DEMO_CAGE (its build first) and the unit's data after it */
#define EBKDC_RO_47A8       0x80B747A8u /* (daEnBossKoopaDemoCage_c's rodata, by use) */
#define EBKDC_SID_MAGIC     0x80B8C1E4u /* daEnBossKoopaDemoCage_c StateID_Magic (sFStateID_c, its static init) */
#define EBKDC_SID_OPEN      0x80B8C224u /* daEnBossKoopaDemoCage_c StateID_Open (sFStateID_c, its static init) */
#define EBKDC_SID_WAIT      0x80B8C1A4u /* daEnBossKoopaDemoCage_c StateID_Wait (sFStateID_c, its static init) */
#define EBKDC_VTABLE        0x80B7F260u /* daEnBossKoopaDemoCage_c's vtable */
#define EBKDK_BSS_C260      0x80B8C260u /* (daEnBossKoopaDemoKameck_c's bss, by use) */
#define EBKDK_DATA_D2C0     0x80B7D2C0u /* (daEnBossKoopaDemoKameck_c's data, by use) */
#define EBKDK_DATA_F6A8     0x80B7F6A8u /* (daEnBossKoopaDemoKameck_c's data, by use) */
#define EBKDK_DATA_F7DC     0x80B7F7DCu /* (daEnBossKoopaDemoKameck_c's data, by use) */
#define EBKDK_DATA_F83C     0x80B7F83Cu /* (daEnBossKoopaDemoKameck_c's data, by use) */
#define EBKDK_DATA_FCD0     0x80B7FCD0u /* (daEnBossKoopaDemoKameck_c's data, by use) */
#define EBKDK_DATA_FD38     0x80B7FD38u /* (daEnBossKoopaDemoKameck_c's data, by use) */
#define EBKDK_PROFILE       0x80B7F670u /* the profile EN_BOSS_KOOPA_DEMO_KAMECK (its build first) and the unit's data after it */
#define EBKDK_RO_47D0       0x80B747D0u /* (daEnBossKoopaDemoKameck_c's rodata, by use) */
#define EBKDK_SID_CRY       0x80B8C2ACu /* daEnBossKoopaDemoKameck_c StateID_Cry (sFStateID_c, its static init) */
#define EBKDK_SID_WAIT      0x80B8C26Cu /* daEnBossKoopaDemoKameck_c StateID_Wait (sFStateID_c, its static init) */
#define EBKDK_VTABLE        0x80B7F8D0u /* daEnBossKoopaDemoKameck_c's vtable */
#define EBKDP_BSS_C368      0x80B8C368u /* (daEnBossKoopaDemoPeach_c's bss, by use) */
#define EBKDP_DATA_02F8     0x80B802F8u /* (daEnBossKoopaDemoPeach_c's data, by use) */
#define EBKDP_DATA_D2C0     0x80B7D2C0u /* (daEnBossKoopaDemoPeach_c's data, by use) */
#define EBKDP_DATA_FD38     0x80B7FD38u /* (daEnBossKoopaDemoPeach_c's data, by use) */
#define EBKDP_DATA_FD74     0x80B7FD74u /* (daEnBossKoopaDemoPeach_c's data, by use) */
#define EBKDP_DATA_FD88     0x80B7FD88u /* (daEnBossKoopaDemoPeach_c's data, by use) */
#define EBKDP_DATA_FE04     0x80B7FE04u /* (daEnBossKoopaDemoPeach_c's data, by use) */
#define EBKDP_PROFILE       0x80B7FD40u /* the profile EN_BOSS_KOOPA_DEMO_PEACH (its build first) and the unit's data after it */
#define EBKDP_RO_4820       0x80B74820u /* (daEnBossKoopaDemoPeach_c's rodata, by use) */
#define EBKDP_SID_CALL      0x80B8C3C0u /* daEnBossKoopaDemoPeach_c StateID_Call (sFStateID_c, its static init) */
#define EBKDP_SID_WAIT      0x80B8C380u /* daEnBossKoopaDemoPeach_c StateID_Wait (sFStateID_c, its static init) */
#define EBKDP_VTABLE        0x80B7FE48u /* daEnBossKoopaDemoPeach_c's vtable */
#define EBKJA_BSS_C4F8      0x80B8C4F8u /* (daEnBossKoopaJrA_c's bss, by use) */
#define EBKJA_BSS_C5F8      0x80B8C5F8u /* (daEnBossKoopaJrA_c's bss, by use) */
#define EBKJA_BSS_C600      0x80B8C600u /* (daEnBossKoopaJrA_c's bss, by use) */
#define EBKJA_DATA_0374     0x80B80374u /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_DATA_0398     0x80B80398u /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_DATA_03B0     0x80B803B0u /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_DATA_03BC     0x80B803BCu /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_DATA_03F8     0x80B803F8u /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_DATA_0A0C     0x80B80A0Cu /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_DATA_0A40     0x80B80A40u /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_DATA_7298     0x80B77298u /* (daEnBossKoopaJrA_c's data, by use) */
#define EBKJA_PROFILE       0x80B80368u /* the profile EN_BOSS_KOOPA_JR_A (its build first) and the unit's data after it */
#define EBKJA_RO_4858       0x80B74858u /* (daEnBossKoopaJrA_c's rodata, by use) */
#define EBKJA_RO_4890       0x80B74890u /* (daEnBossKoopaJrA_c's rodata, by use) */
#define EBKJA_SID_DEMOAWAKE 0x80B8C544u /* daEnBossKoopaJrA_c StateID_DemoAwake (sFStateID_c, its static init) */
#define EBKJA_VTABLE        0x80B80404u /* daEnBossKoopaJrA_c's vtable */
#define EBKJB_BSS_C630      0x80B8C630u /* (daEnBossKoopaJrB_c's bss, by use) */
#define EBKJB_DATA_0A84     0x80B80A84u /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_0A9C     0x80B80A9Cu /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_0AA8     0x80B80AA8u /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_0AE0     0x80B80AE0u /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_0AEC     0x80B80AECu /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_0AF8     0x80B80AF8u /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_1250     0x80B81250u /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_1284     0x80B81284u /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_DATA_7298     0x80B77298u /* (daEnBossKoopaJrB_c's data, by use) */
#define EBKJB_PROFILE       0x80B80A78u /* the profile EN_BOSS_KOOPA_JR_B (its build first) and the unit's data after it */
#define EBKJB_RO_4968       0x80B74968u /* (daEnBossKoopaJrB_c's rodata, by use) */
#define EBKJB_RO_49C8       0x80B749C8u /* (daEnBossKoopaJrB_c's rodata, by use) */
#define EBKJB_SID_DEMOAWAKE 0x80B8C67Cu /* daEnBossKoopaJrB_c StateID_DemoAwake (sFStateID_c, its static init) */
#define EBKJB_SID_DIEFALL   0x80B8C7FCu /* daEnBossKoopaJrB_c StateID_DieFall (sFStateID_c, its static init) */
#define EBKJB_SID_NEEDLEHITROTEND 0x80B8C7C0u /* daEnBossKoopaJrB_c StateID_NeedleHitRotEnd (sFStateID_c, its static init) */
#define EBKJB_VTABLE        0x80B80B0Cu /* daEnBossKoopaJrB_c's vtable */
#define EBKJC_BSS_C830      0x80B8C830u /* (daEnBossKoopaJrC_c's bss, by use) */
#define EBKJC_DATA_12C4     0x80B812C4u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_12DC     0x80B812DCu /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_12E8     0x80B812E8u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_12F0     0x80B812F0u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_12F8     0x80B812F8u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_1348     0x80B81348u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_1354     0x80B81354u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_1388     0x80B81388u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_1958     0x80B81958u /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_DATA_198C     0x80B8198Cu /* (daEnBossKoopaJrC_c's data, by use) */
#define EBKJC_PROFILE       0x80B812B8u /* the profile EN_BOSS_KOOPA_JR_C (its build first) and the unit's data after it */
#define EBKJC_RO_4A80       0x80B74A80u /* (daEnBossKoopaJrC_c's rodata, by use) */
#define EBKJC_RO_4ADC       0x80B74ADCu /* (daEnBossKoopaJrC_c's rodata, by use) */
#define EBKJC_SID_DEMOAWAKE 0x80B8C8BCu /* daEnBossKoopaJrC_c StateID_DemoAwake (sFStateID_c, its static init) */
#define EBKJC_SID_DEMOST    0x80B8C880u /* daEnBossKoopaJrC_c StateID_DemoSt (sFStateID_c, its static init) */
#define EBKJC_VTABLE        0x80B813B8u /* daEnBossKoopaJrC_c's vtable */
#define EBL_BSS_C970        0x80B8C970u /* (daEnBossLarry_c's bss, by use) */
#define EBL_DATA_1D68       0x80B81D68u /* (daEnBossLarry_c's data, by use) */
#define EBL_DATA_1E3C       0x80B81E3Cu /* (daEnBossLarry_c's data, by use) */
#define EBL_DATA_1E48       0x80B81E48u /* (daEnBossLarry_c's data, by use) */
#define EBL_DATA_1E54       0x80B81E54u /* (daEnBossLarry_c's data, by use) */
#define EBL_DATA_1E8C       0x80B81E8Cu /* (daEnBossLarry_c's data, by use) */
#define EBL_DATA_24C8       0x80B824C8u /* (daEnBossLarry_c's data, by use) */
#define EBL_DATA_2814       0x80B82814u /* (daEnBossLarry_c's data, by use) */
#define EBL_PROFILE         0x80B819C0u /* the profile EN_BOSS_LARRY (its build first) and the unit's data after it */
#define EBL_RO_4BE8         0x80B74BE8u /* (daEnBossLarry_c's rodata, by use) */
#define EBL_RO_4D68         0x80B74D68u /* (daEnBossLarry_c's rodata, by use) */
#define EBL_SID_DEMOESCAPE_JUMP 0x80B8CAFCu /* daEnBossLarry_c StateID_DemoEscape_Jump (sFStateID_c, its static init) */
#define EBL_SID_DEMOESCAPE_READY 0x80B8CABCu /* daEnBossLarry_c StateID_DemoEscape_Ready (sFStateID_c, its static init) */
#define EBL_SID_DEMOFALL    0x80B8C9FCu /* daEnBossLarry_c StateID_DemoFall (sFStateID_c, its static init) */
#define EBL_SID_DEMOFALLED  0x80B8CA3Cu /* daEnBossLarry_c StateID_DemoFallEd (sFStateID_c, its static init) */
#define EBL_SID_SHELLATK_ED 0x80B8CB7Cu /* daEnBossLarry_c StateID_ShellAtk_Ed (sFStateID_c, its static init) */
#define EBL_VTABLE          0x80B81E94u /* daEnBossLarry_c's vtable */
#define EN_BSS_CBB8         0x80B8CBB8u /* (daEnBossLemmy_c's bss, by use) */
#define EN_DATA_2C10        0x80B82C10u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_2CC8        0x80B82CC8u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_2D04        0x80B82D04u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_2D10        0x80B82D10u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_2D28        0x80B82D28u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_2D30        0x80B82D30u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_2D38        0x80B82D38u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_33B0        0x80B833B0u /* (daEnBossLemmy_c's data, by use) */
#define EN_DATA_3AB0        0x80B83AB0u /* (daEnBossLemmy_c's data, by use) */
#define EN_PROFILE          0x80B82880u /* the profile EN_BOSS_LEMMY (its build first) and the unit's data after it */
#define EN_RO_4E20          0x80B74E20u /* (daEnBossLemmy_c's rodata, by use) */
#define EN_RO_4F38          0x80B74F38u /* (daEnBossLemmy_c's rodata, by use) */
#define EN_SID_ATTACKBEGIN  0x80B8CCC4u /* daEnBossLemmy_c StateID_AttackBegin (sFStateID_c, its static init) */
#define EN_SID_CHASE        0x80B8CC04u /* daEnBossLemmy_c StateID_Chase (sFStateID_c, its static init) */
#define EN_SID_CHASE_ED     0x80B8CC44u /* daEnBossLemmy_c StateID_Chase_Ed (sFStateID_c, its static init) */
#define EN_SID_CHASE_ST     0x80B8CBC4u /* daEnBossLemmy_c StateID_Chase_St (sFStateID_c, its static init) */
#define EN_SID_DEMOESCAPE_JUMP 0x80B8D104u /* daEnBossLemmy_c StateID_DemoEscape_Jump (sFStateID_c, its static init) */
#define EN_SID_DEMOESCAPE_READY 0x80B8D0C4u /* daEnBossLemmy_c StateID_DemoEscape_Ready (sFStateID_c, its static init) */
#define EN_SID_DEMOFALL     0x80B8D004u /* daEnBossLemmy_c StateID_DemoFall (sFStateID_c, its static init) */
#define EN_SID_DEMOFALLED   0x80B8D044u /* daEnBossLemmy_c StateID_DemoFallEd (sFStateID_c, its static init) */
#define EN_SID_DEMOWAIT     0x80B8CEC4u /* daEnBossLemmy_c StateID_DemoWait (sFStateID_c, its static init) */
#define EN_SID_SHELLATK_ED  0x80B8CE04u /* daEnBossLemmy_c StateID_ShellAtk_Ed (sFStateID_c, its static init) */
#define EN_SID_SHELLOUT     0x80B8CE44u /* daEnBossLemmy_c StateID_ShellOut (sFStateID_c, its static init) */
#define EN_SID_STOP         0x80B8CC84u /* daEnBossLemmy_c StateID_Stop (sFStateID_c, its static init) */
#define EN_VTABLE           0x80B82D40u /* daEnBossLemmy_c's vtable */
#define FN_EBKDK_46DC0      0x80B46DC0u /* ebkdk_46dc0 (a function pointer) */
#define F_0                 0x80B747ACu /* 0f */
#define F_0_05              0x80B74F48u /* 0.05f */
#define F_0_1               0x80B74D64u /* 0.1f */
#define F_0_47D4            0x80B747D4u /* 0f */
#define F_0_4820            0x80B74820u /* 0f */
#define F_0_48D4            0x80B748D4u /* 0f */
#define F_0_4A18            0x80B74A18u /* 0f */
#define F_0_4B38            0x80B74B38u /* 0f */
#define F_0_4CA8            0x80B74CA8u /* 0f */
#define F_0_4EFC            0x80B74EFCu /* 0f */
#define F_0_7               0x80B748ECu /* 0.7f */
#define F_1                 0x80B747A8u /* 1f */
#define F_17                0x80B74F7Cu /* 17f */
#define F_1_1D68            0x80B81D68u /* 1f */
#define F_1_4               0x80B74934u /* 1.4f */
#define F_1_47D0            0x80B747D0u /* 1f */
#define F_1_4824            0x80B74824u /* 1f */
#define F_1_48E4            0x80B748E4u /* 1f */
#define F_1_49F8            0x80B749F8u /* 1f */
#define F_1_4B5C            0x80B74B5Cu /* 1f */
#define F_1_4CA4            0x80B74CA4u /* 1f */
#define F_1_4F00            0x80B74F00u /* 1f */
#define F_2                 0x80B82C10u /* 2f */
#define F_224               0x80B74A10u /* 224f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_5               0x80B74CFCu /* 2.5f */
#define F_3                 0x80B7492Cu /* 3f */
#define F_3064              0x80B748E8u /* 3064f */
#define F_32                0x80B74D60u /* 32f */
#define F_3_4A20            0x80B74A20u /* 3f */
#define F_3_4B58            0x80B74B58u /* 3f */
#define F_3_4F64            0x80B74F64u /* 3f */
#define F_3_7               0x80B74F60u /* 3.7f */
#define F_4                 0x80B74CF4u /* 4f */
#define F_4500              0x80B74930u /* 4500f */
#define F_4500_4A24         0x80B74A24u /* 4500f */
#define F_4500_4B8C         0x80B74B8Cu /* 4500f */
#define F_48                0x80B74F8Cu /* 48f */
#define F_5500              0x80B74B80u /* 5500f */
#define F_58                0x80B74F80u /* 58f */
#define F_60                0x80B74F58u /* 60f */
#define F_8                 0x80B74CD8u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_4F08            0x80B74F08u /* 8f */
#define F_M160              0x8042C230u /* -160f */
#define F_M3500             0x80B74A14u /* -3500f */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */

/* 0x80B45F20: the profile's build (EN_BOSS_KOOPA_DEMO_CAGE): new daEnBossKoopaDemoCage_c, its constructor inlined (the vtable 0x80B7F260) */
static void ebkdc_build(GM_CTX) {
    I2_FN(0x80B45F20u);
    R(3) = 1712;
    BL(0x80B45F3Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B45F4Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = EBKDC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80B45F60u, hle___ct__16dHeapAllocator_cFv);
        R(0) = 0;
        gm_set_u32(R(31) + 1348, R(0));
        R(3) = R(31) + 1352;
        BL(0x80B45F70u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1416);
        R(3) = R(30);
        BL(0x80B45F7Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1476;
        R(4) = EBKDC_DATA_D2C0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x80B45F90u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x80B45FB0: not read further (by use): no calls */
static void ebkdc_45fb0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B45FC0: not read further (by use): no calls */
static void ebkdc_45fc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B45FD0: not read further (by use): no calls */
static void ebkdc_45fd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B45FE0: daEnBossKoopaDemoCage_c::create (vtable 0x80B7F260 + 0x8) */
static void ebkdc_create(GM_CTX) {
    I2_FN(0x80B45FE0u);
    gptr sp = gm_frame_sp;
    NV_R(29, EBKDC_RO_47A8);
    NV_R(28, R(3));
    BL(0x80B4600Cu, hle_fn_4_296B0);
    LFS(0, R(29) + 4);
    NV_R(30, 0);
    LFS(1, R(29) + 0);
    R(3) = R(28);
    STFS(R(28) + AC_SCALE_X, 1);
    STFS(R(28) + AC_SCALE_Y, 1);
    STFS(R(28) + AC_SCALE_Z, 1);
    st16(base, (R(28) + AC_ANGLE_X), R(30));
    st16(base, (R(28) + AC_ANGLE_Y), R(30));
    st16(base, (R(28) + AC_ANGLE_Z), R(30));
    STFS(R(28) + AC_SPEED_X, 0);
    STFS(R(28) + AC_SPEED_Y, 0);
    STFS(R(28) + AC_SPEED_Z, 0);
    STFS(R(28) + AC_POS_Z, 0);
    BL(0x80B46048u, hle_fn_4_29800);
    LFS(1, R(29) + 8);
    NV_R(31, EBKDC_DATA_F234);
    LFS(0, R(29) + 12);
    LFS(3, R(31) + 20);
    R(4) = R(28);
    LFS(2, R(31) + 24);
    R(3) = R(28) + 1476;
    FS(1, F(1) * F(3));
    STFS(sp + 8, 3);
    FS(3, F(0) * F(3));
    LFS(4, R(29) + 4);
    STFS(sp + 12, 2);
    R(5) = 0;
    R(9) = gm_u8(R(28) + 911);
    R(6) = 0;
    R(7) = 0;
    R(8) = 3;
    R(10) = 0;
    BL(0x80B46098u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    LFS(3, R(31) + 40);
    LFS(2, R(31) + 36);
    R(3) = R(28);
    LFS(1, R(31) + 32);
    R(4) = EBKDC_SID_WAIT;
    LFS(0, R(31) + 28);
    STFS(R(28) + 800, 0);
    STFS(R(28) + 804, 1);
    STFS(R(28) + 792, 2);
    STFS(R(28) + 796, 3);
    gm_set_u8(R(28) + 1472, (uint8_t)R(30));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B460D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80B46100: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ebkdc_createModel_6100(GM_CTX) {
    I2_FN(0x80B46100u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EBKDC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80B46140u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 40;
    R(3) = R(3) + 4;
    BL(0x80B46158u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(30) + 40;
    BL(0x80B46168u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B4618Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x80B46194u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 56;
    BL(0x80B461A0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B461C0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80B461C8u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80B461F0: daEnBossKoopaDemoCage_c::execute (vtable 0x80B7F260 + 0x20) */
static void ebkdc_execute(GM_CTX) {
    I2_FN(0x80B461F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B46218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 1704);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 1704, R(0));
}

/* 0x80B46240: daEnBossKoopaDemoCage_c::finalUpdate (vtable 0x80B7F260 + 0x5C) */
static void ebkdc_finalUpdate(GM_CTX) {
    hle_fn_4_29800(ctx, base); return;
}

/* 0x80B46250: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFP7Point3d, fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebkdc_calcModel_6250(GM_CTX) {
    I2_FN(0x80B46250u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1352;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80B46270u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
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
    BL(0x80B462B0u, hle_fn_80064AF0);
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x80B462C4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B462D8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B462ECu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B46300u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 124;
    BL(0x80B4630Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80B46318u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B46330: daEnBossKoopaDemoCage_c::draw (vtable 0x80B7F260 + 0x2C) */
static void ebkdc_draw(GM_CTX) {
    I2_FN(0x80B46330u);
    R(0) = gm_u8(R(3) + 1472);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B46358u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80B46370: daEnBossKoopaDemoCage_c::doDelete (vtable 0x80B7F260 + 0x14) */
static void ebkdc_doDelete(GM_CTX) {
    I2_FN(0x80B46370u);
    BL(0x80B46380u, hle_onDelete__7fBase_cFv);
    R(3) = 1;
}

/* 0x80B463A0: not read further (by use): no calls */
static void ebkdc_463a0(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1472, (uint8_t)R(0));
}

/* 0x80B463B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdc_noop_463b0(GM_CTX) {
    return;
}

/* 0x80B463C0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdc_noop_463c0(GM_CTX) {
    return;
}

/* 0x80B463D0: probably an effect created; calls release__9dBg_ctr_cFv, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180 (by use) */
static void ebkdc_effect_63d0(GM_CTX) {
    I2_FN(0x80B463D0u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1472, (uint8_t)R(0));
    R(3) = R(3) + 1476;
    BL(0x80B463F4u, hle_release__9dBg_ctr_cFv);
    LFS(0, R(31) + AC_POS_Z);
    LFS(1, R(31) + AC_POS_Y);
    R(3) = EBKDC_DATA_F228;
    LFS(2, R(31) + AC_POS_X);
    R(5) = sp + 8;
    STFS(sp + 8, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B46428u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80B46440: a tail call to Delete__7fBase_cFv (no StateID or vtable here refers to it) (by use) */
static void ebkdc_thunk_46440(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x80B46450: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdc_noop_46450(GM_CTX) {
    return;
}

/* 0x80B46460: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, release__9dBg_ctr_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul */
static void ebkdc_46460(GM_CTX) {
    I2_FN(0x80B46460u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    R(4) = EBKDC_DATA_F220;
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1472, (uint8_t)R(0));
    R(3) = R(3) + 1348;
    BL(0x80B46490u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1352;
    LFS(1, F_0);
    R(4) = R(30) + 1416;
    LFS(2, F_1);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B464B8u, hle_fn_800E7970);
    R(3) = R(30) + 1476;
    BL(0x80B464C0u, hle_release__9dBg_ctr_cFv);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x80B464D4u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 769;
    R(6) = 0;
    BL(0x80B464E8u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = 0;
    gm_set_u32(R(30) + 1344, R(0));
}

/* 0x80B46510: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv; fields + 1344 */
static void ebkdc_46510(GM_CTX) {
    I2_FN(0x80B46510u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1344);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B46540u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1416;
        BL(0x80B46548u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 1344, R(0));
        }
    }
}

/* 0x80B46570: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdc_noop_46570(GM_CTX) {
    return;
}

/* 0x80B46580: daEnBossKoopaDemoCage_c::isQuakeDamage (vtable 0x80B7F260 + 0x150; the slot's name from NSMBW-Decomp's dEn_c) */
static void ebkdc_isQuakeDamage(GM_CTX) {
    R(0) = gm_u32(R(3) + 628);
    R(3) = R(0) & 0x1FE000u;
}

/* 0x80B46590: daEnBossKoopaDemoCage_c::dtor (vtable 0x80B7F260 + 0x48) */
static void ebkdc_dtor(GM_CTX) {
    I2_FN(0x80B46590u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1476;
        BL(0x80B465C0u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B465D0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80B465DCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80B465E8u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B465F4u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B46604u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B46620: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebkdc_sinit(GM_CTX) {
    I2_FN(0x80B46620u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(28, EBKDC_PROFILE);
    R(5) = R(28) + 824;
    R(11) = gm_u32(R(28) + 824);
    R(4) = R(28) + 836;
    R(3) = R(28) + 848;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EBKDC_BSS_C198);
    R(9) = gm_u32(R(5) + 8);
    NV_R(29, EBKDC_RO_47A8);
    R(8) = gm_u32(R(28) + 836);
    NV_R(24, R(28) + 932);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 848);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80B466A8u, hle_fn_4_29560);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x80B466B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    NV_R(30, EBKDC_DATA_F604);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80B40000u);
    R(9) = gm_u32(sp + 132);
    R(4) = R(31) + 27056;
    R(8) = gm_u32(sp + 136);
    R(5) = R(27) + 0;
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 12, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B46724u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 860;
    R(4) = R(28) + 872;
    R(3) = R(28) + 884;
    R(11) = gm_u32(R(28) + 860);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 972);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 872);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 884);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80B46780u, hle_fn_4_29570);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x80B46790u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 27056;
    R(11) = gm_u32(sp + 112);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 76, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B467F0u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 896;
    R(4) = R(28) + 908;
    R(3) = R(28) + 920;
    R(11) = gm_u32(R(28) + 896);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(28) + 1012);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 908);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 920);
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
    BL(0x80B4684Cu, hle_fn_4_29580);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x80B4685Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(26, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 27056;
    R(11) = gm_u32(sp + 76);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 140, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B468BCu, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 192);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(5, R(29) + 4);
        R(3) = R(28) + 76;
        LFS(4, R(29) + 16);
        R(0) = 1;
        LFS(3, R(29) + 20);
        LFS(2, R(29) + 24);
        LFS(1, R(29) + 28);
        LFS(0, R(29) + 32);
        STFS(sp + 32, 5);
        STFS(sp + 36, 5);
        STFS(sp + 40, 5);
        STFS(R(3) + 8, 5);
        STFS(R(3) + 12, 5);
        STFS(R(3) + 16, 5);
        STFS(sp + 24, 4);
        STFS(sp + 28, 3);
        STFS(R(3) + 20, 4);
        STFS(R(3) + 24, 3);
        STFS(sp + 16, 5);
        STFS(sp + 20, 2);
        STFS(R(3) + 28, 5);
        STFS(R(3) + 32, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(R(3) + 36, 1);
        STFS(R(3) + 40, 0);
        gm_set_u8(R(27) + 192, (uint8_t)R(0));
    }
    R(11) = sp + 192;
}

/* 0x80B46CF0: the profile's build (EN_BOSS_KOOPA_DEMO_KAMECK): new daEnBossKoopaDemoKameck_c, its constructor inlined (the vtable 0x80B7F8D0) */
static void ebkdk_build(GM_CTX) {
    I2_FN(0x80B46CF0u);
    R(3) = 1920;
    BL(0x80B46D08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        return;
    }
    BL(0x80B46D18u, hle___ct__5dEn_cFv);
    R(3) = R(31) + 1316;
    R(4) = EBKDK_VTABLE;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x80B46D2Cu, hle___ct__16dHeapAllocator_cFv);
    R(5) = R(31) + 1352;
    R(3) = R(31) + 1356;
    cr_cmp_u(ctx, 0, R(5), R(3));
    R(4) = 0;
    gm_set_u32(R(31) + 1348, R(4));
    if (CR_BIT(ctx, 0)) {
        R(0) = R(3) + 3;
        R(0) = R(0) - R(5);
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        ctx->ctr = R(0);
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                gm_set_u32(R(5) + 0, R(4));
                R(5) = R(5) + 4;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(3) = R(31) + 1356;
    R(6) = 64;
    R(4) = D_80169CD0;
    R(5) = D_80169D20;
    R(7) = 3;
    BL(0x80B46D84u, __construct_array_802DC9A0);
    R(3) = R(31) + 1548;
    R(6) = 56;
    R(4) = FN_EBKDK_46DC0;
    R(5) = D_80B391A0;
    R(7) = 3;
    BL(0x80B46DA4u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x80B46DC0: not read further (by use): calls __ct__Q23m3d6fanm_cFv */
static void ebkdk_46dc0(GM_CTX) {
    I2_FN(0x80B46DC0u);
    NV_R(31, R(3));
    BL(0x80B46DD8u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(31);
    R(4) = EBKDK_DATA_D2C0;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x80B46E00: not read further (by use): no calls */
static void ebkdk_46e00(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B46E10: not read further (by use): no calls */
static void ebkdk_46e10(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B46E20: not read further (by use): no calls */
static void ebkdk_46e20(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B46E30: not read further (by use): no calls */
static void ebkdk_46e30(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B46E40: daEnBossKoopaDemoKameck_c::create (vtable 0x80B7F8D0 + 0x8) */
static void ebkdk_create(GM_CTX) {
    I2_FN(0x80B46E40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B46E58u, hle_fn_4_2A510);
    R(3) = 23;
    R(4) = 0;
    BL(0x80B46E64u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(4) = 0x80B70000u;
    LFS(1, F_1_47D0);
    R(4) = 0x80B70000u;
    STFS(R(31) + AC_SCALE_X, 1);
    R(5) = EBKDK_DATA_F83C;
    LFS(0, F_0_47D4);
    R(4) = 0;
    STFS(R(31) + AC_SCALE_Y, 1);
    R(0) = 1;
    STFS(R(31) + AC_SCALE_Z, 1);
    LFS(1, R(5) + 36);
    STFS(R(31) + 208, 1);
    LFS(1, R(5) + 40);
    STFS(R(31) + 212, 1);
    LFS(1, R(5) + 44);
    STFS(R(31) + 216, 1);
    st16(base, (R(31) + AC_ANGLE_X), R(4));
    st16(base, (R(31) + AC_ANGLE_Y), R(4));
    st16(base, (R(31) + AC_ANGLE_Z), R(4));
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    st16(base, (R(31) + 1888), R(4));
    STFS(R(31) + 1892, 0);
    LFS(4, R(5) + 60);
    LFS(3, R(5) + 56);
    LFS(2, R(5) + 52);
    LFS(1, R(5) + 48);
    STFS(R(31) + 800, 1);
    STFS(R(31) + 804, 2);
    STFS(R(31) + 792, 3);
    STFS(R(31) + 796, 4);
    gm_set_u8(R(31) + 1716, (uint8_t)R(4));
    gm_set_u8(R(31) + 1717, (uint8_t)R(4));
    gm_set_u8(R(31) + 1718, (uint8_t)R(4));
    gm_set_u8(R(31) + 912, (uint8_t)R(0));
    STFS(R(31) + 1912, 0);
    gm_set_u32(R(31) + 1896, R(4));
    BL(0x80B46F04u, hle_fn_2_5DB80);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBKDK_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B46F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBKDK_SID_CRY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B46F48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B46F60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1424 (by use) */
static void ebkdk_createModel_6f60(GM_CTX) {
    I2_FN(0x80B46F60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80370000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(27, R(3));
    NV_R(29, EBKDK_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x80B46F9Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    NV_R(30, 0x80430000u);
    R(5) = R(29) + 12;
    R(3) = gm_u32(D_8042A038);
    R(4) = R(29) + 40;
    R(3) = R(3) + 4;
    BL(0x80B46FB4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1348, R(3));
    R(3) = R(27) + 1348;
    R(4) = R(29) + 40;
    BL(0x80B46FC4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1356;
    R(4) = sp + 44;
    R(5) = R(27) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B46FE8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1356;
    BL(0x80B46FF0u, hle_fn_80064C00);
    R(3) = R(27) + 1348;
    R(4) = R(29) + 56;
    BL(0x80B46FFCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(27) + 1548;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80B4701Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = gm_u32(R(30) - 24520);
    R(5) = R(29) + 60;
    R(4) = R(29) + 80;
    R(3) = R(3) + 4;
    BL(0x80B47030u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1352, R(3));
    R(3) = R(27) + 1352;
    R(4) = R(29) + 80;
    BL(0x80B47040u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1420;
    R(4) = sp + 32;
    R(5) = R(27) + 1316;
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B47064u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1420;
    BL(0x80B4706Cu, hle_fn_80064C00);
    NV_R(30, gm_u32(R(27) + 1424));
    NV_R(28, 0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 28, R(4));
        R(4) = sp + 28;
        R(12) = gm_u32(R(30) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B470A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, 1);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30);
    } else {
        R(3) = 0;
    }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x30000u;
    R(4) = R(4) + 1;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B470DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27) + 1352;
    R(4) = R(29) + 88;
    BL(0x80B470E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(27) + 1604;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80B47108u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(27) + 1352;
    R(4) = R(29) + 96;
    BL(0x80B47114u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1484;
    R(4) = sp + 16;
    R(5) = R(27) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B47138u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1484;
    BL(0x80B47140u, hle_fn_80064C00);
    R(3) = R(27) + 1352;
    R(4) = R(29) + 112;
    BL(0x80B4714Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1660;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80B4716Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(27) + 1316;
    BL(0x80B47174u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
    R(11) = sp + 80;
}

/* 0x80B47190: daEnBossKoopaDemoKameck_c::execute (vtable 0x80B7F8D0 + 0x20) */
static void ebkdk_execute(GM_CTX) {
    I2_FN(0x80B47190u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B471B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 1884);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 1884, R(0));
}

/* 0x80B471E0: daEnBossKoopaDemoKameck_c::finalUpdate (vtable 0x80B7F8D0 + 0x5C) */
static void ebkdk_finalUpdate(GM_CTX) {
    hle_fn_4_2A7A0(ctx, base); return;
}

/* 0x80B471F0: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFfff, fn_80064AF0, PSMTXTrans, PSMTXConcat, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 256, + 258, + 260, + 1892, + 1900, + 1904, + 1908 (by use) */
static void ebkdk_calcModel_71f0(GM_CTX) {
    I2_FN(0x80B471F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(27, R(3));
    NV_R(30, R(3) + 1356);
    NV_R(29, R(3) + 1740);
    NV_R(31, EBKDK_DATA_F83C);
    NV_R(28, 0);
    for (;;) {
        LFS(1, R(31) + 32);
        R(3) = R(30);
        FU(2) = FU(1);
        FU(3) = FU(1);
        BL(0x80B47230u, hle_setScale__Q23m3d5mdl_cFfff);
        LFS(0, R(27) + 1908);
        R(3) = sp + 52;
        LFS(1, R(27) + 1904);
        R(4) = sp + 20;
        LFS(2, R(27) + 1900);
        R(5) = 1;
        STFS(sp + 52, 2);
        STFS(sp + 56, 1);
        STFS(sp + 60, 0);
        LFS(0, R(27) + 1892);
        FS(0, F(1) + F(0));
        STFS(sp + 56, 0);
        R(0) = (int16_t)ld16(base, (R(27) + AC_ANGLE_X));
        st16(base, sp + 20, R(0));
        R(0) = (int16_t)ld16(base, (R(27) + AC_ANGLE_Y));
        st16(base, sp + 22, R(0));
        R(0) = (int16_t)ld16(base, (R(27) + AC_ANGLE_Z));
        st16(base, sp + 24, R(0));
        BL(0x80B4727Cu, hle_fn_80064AF0);
        LFS(0, R(31) + 44);
        R(3) = R(29);
        LFS(2, R(31) + 40);
        LFS(1, R(31) + 36);
        STFS(sp + 40, 1);
        LFS(1, sp + 52);
        STFS(sp + 44, 2);
        LFS(2, sp + 56);
        STFS(sp + 48, 0);
        LFS(3, sp + 60);
        BL(0x80B472A8u, PSMTXTrans_801C0BD0);
        LFS(1, sp + 40);
        R(3) = sp + 112;
        LFS(2, sp + 44);
        LFS(3, sp + 48);
        BL(0x80B472BCu, PSMTXTrans_801C0BD0);
        R(3) = R(29);
        R(5) = R(29);
        R(4) = sp + 112;
        BL(0x80B472CCu, PSMTXConcat_801C0540);
        R(0) = ld16(base, sp + 22);
        R(3) = R(29);
        st16(base, sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80B472E0u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, sp + 20);
        R(3) = R(29);
        st16(base, sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80B472F4u, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, sp + 24);
        R(3) = R(29);
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80B47308u, hle_applyRotationZ__4mMtxFPs);
        LFS(0, sp + 48);
        R(3) = sp + 64;
        LFS(1, sp + 44);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        LFS(0, sp + 40);
        FU(4) = FU(1) ^ 0x8000000000000000ull;
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(sp + 36, 2);
        F(3) = frsp(F(2));
        F(2) = frsp(F(4));
        STFS(sp + 28, 0);
        F(1) = frsp(F(0));
        STFS(sp + 32, 4);
        BL(0x80B47340u, PSMTXTrans_801C0BD0);
        R(3) = R(29);
        R(5) = R(29);
        R(4) = sp + 64;
        BL(0x80B47350u, PSMTXConcat_801C0540);
        R(3) = R(30);
        R(4) = R(29);
        BL(0x80B4735Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B47368u, hle_calcWorld__Q23m3d5mdl_cFb);
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 48);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        NV_R(30, R(30) + 64);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 192;
}

/* 0x80B473A0: daEnBossKoopaDemoKameck_c::draw (vtable 0x80B7F8D0 + 0x2C) */
static void ebkdk_draw(GM_CTX) {
    I2_FN(0x80B473A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1356);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(29) + R(30);
        R(0) = gm_u8(R(3) + 1716);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B473E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 64);
        if (CMPS(R(30), 3) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80B47420: daEnBossKoopaDemoKameck_c::postDraw (vtable 0x80B7F8D0 + 0x34) */
static void ebkdk_postDraw(GM_CTX) {
    hle_afterDraw__13dStageActor_cFi(ctx, base); return;
}

/* 0x80B47430: daEnBossKoopaDemoKameck_c::doDelete (vtable 0x80B7F8D0 + 0x14) */
static void ebkdk_doDelete(GM_CTX) {
    I2_FN(0x80B47430u);
    BL(0x80B47440u, hle_onDelete__7fBase_cFv);
    R(3) = 1;
}

/* 0x80B47460: not read further (by use): no calls */
static void ebkdk_47460(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1716, (uint8_t)R(0));
    gm_set_u8(R(3) + 1717, (uint8_t)R(0));
    gm_set_u8(R(3) + 1718, (uint8_t)R(0));
}

/* 0x80B47480: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdk_noop_47480(GM_CTX) {
    return;
}

/* 0x80B47490: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdk_noop_47490(GM_CTX) {
    return;
}

/* 0x80B474A0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, hle_fn_800E78E0; fields + 172, + 176, + 180, + 258 */
static void ebkdk_474a0(GM_CTX) {
    I2_FN(0x80B474A0u);
    gptr sp = gm_frame_sp;
    R(4) = EBKDK_DATA_F6A8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80B474C4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80B70000u;
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1356;
    LFS(1, F_0_47D4);
    R(4) = R(31) + 1548;
    LFS(2, F_1_47D0);
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B474ECu, hle_fn_800E7970);
    LFS(0, R(31) + AC_POS_Z);
    R(3) = EBKDK_DATA_F83C;
    LFS(1, R(31) + AC_POS_Y);
    R(0) = (int16_t)ld16(base, (R(3) + 2));
    R(5) = sp + 24;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(3) = 615;
    LFS(2, R(31) + AC_POS_X);
    R(4) = 0;
    STFS(sp + 24, 2);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80B4752Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(0) = gm_u32(R(3) + 0);
    R(4) = R(3);
    gm_set_u32(R(31) + 1896, R(0));
    R(3) = sp + 12;
    R(4) = R(4) + 1352;
    R(5) = EBKDK_DATA_FD38;
    R(6) = D_80377DC8;
    BL(0x80B47554u, hle_fn_800E78E0);
    LFS(2, sp + 12);
    R(3) = 1;
    STFS(R(31) + AC_POS_X, 2);
    R(0) = 0;
    LFS(1, sp + 16);
    STFS(R(31) + AC_POS_Y, 1);
    LFS(0, sp + 20);
    STFS(R(31) + AC_POS_Z, 0);
    STFS(R(31) + 1900, 2);
    STFS(R(31) + 1904, 1);
    STFS(R(31) + 1908, 0);
    gm_set_u8(R(31) + 1716, (uint8_t)R(3));
    gm_set_u8(R(31) + 1717, (uint8_t)R(0));
    gm_set_u8(R(31) + 1718, (uint8_t)R(0));
}

/* 0x80B475A0: not read further (by use): no calls */
static void ebkdk_475a0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B475B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdk_noop_475b0(GM_CTX) {
    return;
}

/* 0x80B475C0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, fn_2_5DB80, getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, clearFlag__10daPlBase_cFi, justFaceSpecificDirection__10daPlBase_cFi ..; fields + 172, + 176, + 180, + 288 */
static void ebkdk_475c0(GM_CTX) {
    I2_FN(0x80B475C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    R(3) = 23;
    R(4) = 0;
    BL(0x80B475E4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(4) = 0x80B70000u;
    LFS(3, R(31) + AC_POS_X);
    LFS(2, R(31) + AC_POS_Y);
    LFS(1, R(31) + AC_POS_Z);
    LFS(0, F_0_47D4);
    STFS(R(31) + 1900, 3);
    STFS(R(31) + 1904, 2);
    STFS(R(31) + 1908, 1);
    STFS(R(31) + 1912, 0);
    BL(0x80B4760Cu, hle_fn_2_5DB80);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 1716, (uint8_t)R(0));
        NV_R(28, 0);
        NV_R(30, 0x80430000u);
        gm_set_u8(R(31) + 1717, (uint8_t)R(0));
        NV_R(29, 1);
        gm_set_u8(R(31) + 1718, (uint8_t)R(0));
        for (;;) {
            R(0) = R(28) & 0xFFu;
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80B4764Cu, hle_getPlayer__9daPyMng_cFi);
                NV_R(27, R(3));
                R(4) = 36;
                BL(0x80B47658u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    R(4) = 36;
                    BL(0x80B4766Cu, hle_clearFlag__10daPlBase_cFi);
                }
                R(0) = gm_u8(R(27) + 840);
                if (CMPU(R(0), 0x1u) != 0) {
                    R(3) = R(27);
                    R(4) = 1;
                    BL(0x80B47684u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                }
                R(3) = R(27);
                R(4) = 146;
                BL(0x80B47690u, hle_fn_80052220);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(27);
                    R(4) = 146;
                    BL(0x80B476A4u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                }
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = -1;
        R(0) = 9;
        gm_set_u32(R(31) + 1884, R(3));
        gm_set_u32(R(31) + 1344, R(0));
        R(11) = sp + 32;
        return;
    }
    R(0) = 0;
    NV_R(29, 1);
    gm_set_u8(R(31) + 1716, (uint8_t)R(29));
    NV_R(27, 0);
    NV_R(30, 0x80430000u);
    gm_set_u8(R(31) + 1717, (uint8_t)R(0));
    gm_set_u8(R(31) + 1718, (uint8_t)R(0));
    for (;;) {
        R(0) = R(27) & 0xFFu;
        R(3) = gm_u8(R(30) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            BL(0x80B476FCu, hle_getPlayer__9daPyMng_cFi);
            LFS(1, R(3) + 172);
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(4) = 1;
                BL(0x80B47714u, hle_justFaceSpecificDirection__10daPlBase_cFi);
            } else {
                if (CR_BIT(ctx, 0)) {
                    R(4) = 0;
                    BL(0x80B47724u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                }
            }
        }
        NV_R(27, R(27) + 1);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(5) = gm_u32(R(31) + AC_PROPERTIES);
    R(4) = 3;
    R(3) = -1;
    R(0) = 0;
    R(5) = R(5) | 0x8u;
    gm_set_u32(R(31) + AC_PROPERTIES, R(5));
    gm_set_u32(R(31) + 896, R(4));
    gm_set_u32(R(31) + 1884, R(3));
    gm_set_u32(R(31) + 1344, R(0));
    R(11) = sp + 32;
}

/* 0x80B47770: not read further (by use): calls getPlayer__9daPyMng_cFi, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, isAnimationDone__Q23m3d6fanm_cFv, setAnimePlayWithAnimID__10daPlBase_cFi, Actor_GetVec3WithValuesAdded ..; fields + 0, + 258, + 288, + 1344, + 1484, + 1884, + 1888, + 1896 */
static void ebkdk_47770(GM_CTX) {
    I2_FN(0x80B47770u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 240;
    R(0) = gm_u32(R(3) + 1344);
    NV_R(29, R(3));
    cr_cmp_u(ctx, 0, R(0), 0xDu);
    NV_R(30, EBKDK_RO_47D0);
    NV_R(31, EBKDK_PROFILE);
    if (CR_BIT(ctx, 1)) {
        { uint32_t ea_ = R(3) + 1420; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B481A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1484);
        R(3) = R(29) + 1484;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B481B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 240;
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = EBKDK_DATA_F7DC;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x80B477C4u: {
        { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B477D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1884);
        R(3) = EBKDK_DATA_F83C;
        R(0) = gm_u32(R(3) + 64);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 240;
            return;
        }
        NV_R(27, 0);
        NV_R(31, 4);
        NV_R(26, 0);
        NV_R(30, 0x80430000u);
        NV_R(28, 1);
        for (;;) {
            R(0) = R(26) & 0xFFu;
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x80B4781Cu, hle_getPlayer__9daPyMng_cFi);
                R(0) = gm_u32(R(3) + 5332);
                if (CMPS(R(31), R(0)) > 0) {
                    NV_R(31, R(0));
                    NV_R(27, R(3));
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(27), 0) != 0) {
            R(12) = gm_u32(R(27) + 96);
            R(3) = R(27);
            R(4) = 67;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 1076);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B47860u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47874u: {
        { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47884u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1884);
        R(3) = EBKDK_DATA_F83C;
        R(0) = gm_u32(R(3) + 68);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = -1;
        R(0) = 2;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B478B0u: {
        R(4) = gm_u32(R(3) + 1884);
        NV_R(28, EBKDK_DATA_F83C);
        R(0) = gm_u32(R(28) + 72);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(3) + 1348;
        R(4) = R(31) + 124;
        BL(0x80B478D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 56, R(3));
        R(3) = R(29) + 1356;
        LFS(1, R(30) + 8);
        R(4) = R(29) + 1548;
        LFS(2, R(28) + 76);
        R(5) = sp + 56;
        R(6) = 1;
        BL(0x80B478F4u, hle_fn_800E7970);
        R(3) = -1;
        R(0) = 3;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47908u: {
        { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47918u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + 1548;
        BL(0x80B47920u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1348;
        R(4) = R(31) + 136;
        BL(0x80B47934u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 52, R(3));
        R(4) = EBKDK_DATA_F83C;
        LFS(1, R(30) + 4);
        LFS(2, R(4) + 80);
        R(3) = R(29) + 1356;
        R(4) = R(29) + 1548;
        R(5) = sp + 52;
        R(6) = 0;
        BL(0x80B4795Cu, hle_fn_800E7970);
        R(3) = -1;
        R(0) = 4;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47970u: {
        { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47980u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1884);
        R(3) = EBKDK_DATA_F83C;
        R(0) = gm_u32(R(3) + 84);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 240;
            return;
        }
        NV_R(26, 0);
        NV_R(30, 0x80430000u);
        NV_R(28, 1);
        for (;;) {
            R(0) = R(26) & 0xFFu;
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x80B479C0u, hle_getPlayer__9daPyMng_cFi);
                R(0) = gm_u8(R(3) + 840);
                if (CMPS(R(0), 0) == 0) {
                    R(4) = 147;
                    BL(0x80B479D4u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                } else {
                    R(4) = 146;
                    BL(0x80B479E0u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = -1;
        R(0) = 5;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47A00u: {
        { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47A10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1884);
        R(3) = EBKDK_DATA_F83C;
        R(0) = gm_u32(R(3) + 88);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1348;
        R(4) = R(31) + 156;
        BL(0x80B47A34u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 48, R(3));
        R(3) = R(29) + 1356;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1548;
        LFS(2, R(30) + 0);
        R(5) = sp + 48;
        R(6) = 1;
        BL(0x80B47A54u, hle_fn_800E7970);
        R(4) = R(29);
        R(3) = sp + 184;
        BL(0x80B47A60u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = 0x80430000u;
        R(3) = sp + 96;
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = sp + 184;
        BL(0x80B47A74u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(28);
        R(5) = sp + 96;
        R(4) = 1242;
        R(6) = 0;
        BL(0x80B47A88u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(3) = -1;
        R(0) = 6;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47A9Cu: {
        { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47AACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + 1548;
        BL(0x80B47AB4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(0) = 1;
        NV_R(28, 0);
        gm_set_u8(R(29) + 1716, (uint8_t)R(28));
        R(3) = R(29) + 1352;
        R(4) = R(31) + 168;
        gm_set_u8(R(29) + 1717, (uint8_t)R(0));
        gm_set_u8(R(29) + 1718, (uint8_t)R(0));
        BL(0x80B47ADCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 44, R(3));
        R(3) = R(29) + 1420;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1604;
        LFS(2, R(30) + 0);
        R(5) = sp + 44;
        R(6) = 0;
        BL(0x80B47AFCu, hle_fn_800E7970);
        R(3) = R(29) + 1352;
        R(4) = R(31) + 184;
        BL(0x80B47B08u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 40, R(3));
        R(3) = R(29) + 1484;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1660;
        LFS(2, R(30) + 0);
        R(5) = sp + 40;
        R(6) = 0;
        BL(0x80B47B28u, hle_fn_800E7970);
        LFS(0, R(30) + 4);
        R(4) = EBKDK_DATA_F83C;
        R(3) = gm_u32(R(29) + 1896);
        R(0) = (int16_t)ld16(base, (R(4) + 8));
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
        st16(base, (R(29) + 1888), R(28));
        STFS(R(29) + 1892, 0);
        BL(0x80B47B4Cu, hle_search__7fBase_cFUi);
        R(12) = gm_u32(R(3) + 96);
        R(4) = EBKDC_SID_MAGIC;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47B64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(29);
        R(3) = sp + 172;
        BL(0x80B47B70u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = 0x80430000u;
        R(3) = sp + 88;
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = sp + 172;
        BL(0x80B47B84u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(28);
        R(5) = sp + 88;
        R(4) = 1435;
        R(6) = 0;
        BL(0x80B47B98u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(3) = -1;
        R(0) = 7;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47BACu: {
        { uint32_t ea_ = R(3) + 1420; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47BBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1484);
        R(3) = R(29) + 1484;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1884);
        R(3) = EBKDK_DATA_F83C;
        R(0) = gm_u32(R(3) + 92);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1352;
        R(4) = R(31) + 200;
        BL(0x80B47BF4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 36, R(3));
        R(3) = R(29) + 1420;
        LFS(1, R(30) + 12);
        R(4) = R(29) + 1604;
        LFS(2, R(30) + 0);
        R(5) = sp + 36;
        R(6) = 1;
        BL(0x80B47C14u, hle_fn_800E7970);
        R(3) = R(29) + 1352;
        R(4) = R(31) + 216;
        BL(0x80B47C20u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 32, R(3));
        R(3) = R(29) + 1484;
        LFS(1, R(30) + 12);
        R(4) = R(29) + 1660;
        LFS(2, R(30) + 0);
        R(5) = sp + 32;
        R(6) = 1;
        BL(0x80B47C40u, hle_fn_800E7970);
        R(3) = -1;
        R(0) = 8;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47C54u: {
        { uint32_t ea_ = R(3) + 1420; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1484);
        R(3) = R(29) + 1484;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47C78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = sp + 160;
        R(4) = R(29) + 1420;
        R(5) = R(31) + 236;
        R(6) = D_80377DC8;
        BL(0x80B47C90u, hle_fn_800E78E0);
        LFS(0, sp + 160);
        R(4) = R(29);
        STFS(R(29) + AC_POS_X, 0);
        R(3) = sp + 148;
        LFS(0, sp + 164);
        STFS(R(29) + AC_POS_Y, 0);
        LFS(0, sp + 168);
        STFS(R(29) + AC_POS_Z, 0);
        BL(0x80B47CB4u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = 0x80430000u;
        NV_R(28, gm_u32(R(29) + 0));
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(3) = sp + 80;
        R(4) = sp + 148;
        BL(0x80B47CCCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(30);
        R(5) = R(28);
        R(6) = sp + 80;
        R(4) = 1428;
        R(7) = 0;
        BL(0x80B47CE4u, hle_fn_80198660);
        R(3) = R(29) + 1604;
        BL(0x80B47CECu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1660;
        BL(0x80B47CFCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(0) = 0;
        gm_set_u8(R(29) + 1717, (uint8_t)R(0));
        NV_R(26, 0);
        NV_R(30, 0x80430000u);
        gm_set_u8(R(29) + 1718, (uint8_t)R(0));
        NV_R(28, 1);
        for (;;) {
            R(0) = R(26) & 0xFFu;
            R(3) = gm_u8(R(30) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(28) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x80B47D38u, hle_getPlayer__9daPyMng_cFi);
                R(0) = gm_u8(R(3) + 840);
                NV_R(27, R(3));
                if (CMPU(R(0), 0x1u) != 0) {
                    R(4) = 1;
                    BL(0x80B47D50u, hle_justFaceSpecificDirection__10daPlBase_cFi);
                    R(3) = R(27);
                    R(4) = 146;
                    BL(0x80B47D5Cu, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = -1;
        R(0) = 9;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47D7Cu: {
        R(3) = 23;
        R(4) = 0;
        BL(0x80B47D88u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(5) = gm_u32(R(29) + 1884);
        R(4) = EBKDK_DATA_F83C;
        R(0) = gm_u32(R(4) + 96);
        if (CMPS(R(5), R(0)) < 0) {
            BL(0x80B47DA4u, hle_fn_2_5DB80);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 240;
                return;
            }
        }
        BL(0x80B47DB0u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x80B47DB8u, hle_fn_800B30C0);
        LFS(0, R(30) + 16);
        R(5) = sp + 196;
        STFS(sp + 196, 1);
        R(3) = 30;
        R(4) = 0;
        R(6) = 0;
        STFS(sp + 200, 31);
        R(7) = 0;
        STFS(sp + 204, 0);
        BL(0x80B47DE0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_80999CAC;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + AC_PROPERTIES);
        R(3) = -1;
        R(0) = 10;
        gm_set_u32(R(29) + 1884, R(3));
        R(3) = R(4) | 0x8u;
        gm_set_u32(R(29) + AC_PROPERTIES, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47E18u: {
        R(3) = 30;
        R(4) = 0;
        BL(0x80B47E24u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(0, R(3) + 172);
        NV_R(26, R(3));
        STFS(R(29) + AC_POS_X, 0);
        LFS(0, R(3) + 176);
        STFS(R(29) + AC_POS_Y, 0);
        LFS(0, R(3) + 180);
        STFS(R(29) + AC_POS_Z, 0);
        BL(0x80B47E44u, hle_fn_2_ABB10);
        LFS(0, R(29) + 1912);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            FU(1) = FU(0);
        }
        STFS(R(29) + 1912, 1);
        R(3) = R(26);
        BL(0x80B47E64u, hle_fn_2_ABAA0);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(26);
        BL(0x80B47E74u, hle_Delete__7fBase_cFv);
        R(3) = 23;
        R(4) = 0;
        BL(0x80B47E80u, hle_search__7fBase_cF6ActorsP7fBase_c);
        BL(0x80B47E84u, hle_fn_2_5DB90);
        R(3) = -1;
        R(0) = 11;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47E98u: {
        R(4) = gm_u32(R(3) + 1884);
        NV_R(28, EBKDK_DATA_F83C);
        R(0) = gm_u32(R(28) + 100);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 240;
            return;
        }
        R(0) = 1;
        gm_set_u8(R(3) + 1717, (uint8_t)R(0));
        R(4) = R(31) + 244;
        gm_set_u8(R(3) + 1718, (uint8_t)R(0));
        R(3) = R(3) + 1352;
        BL(0x80B47EC8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 28, R(3));
        R(3) = R(29) + 1420;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1604;
        LFS(2, R(30) + 0);
        R(5) = sp + 28;
        R(6) = 1;
        BL(0x80B47EE8u, hle_fn_800E7970);
        R(3) = R(29) + 1352;
        R(4) = R(31) + 260;
        BL(0x80B47EF4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(29) + 1484;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1660;
        LFS(2, R(30) + 0);
        R(5) = sp + 24;
        R(6) = 1;
        BL(0x80B47F14u, hle_fn_800E7970);
        R(3) = (int16_t)ld16(base, (R(28) + 112));
        R(0) = 0;
        LFS(0, R(30) + 4);
        st16(base, (R(29) + AC_ANGLE_Y), R(3));
        st16(base, (R(29) + 1888), R(0));
        STFS(R(29) + 1892, 0);
        LFS(0, R(28) + 108);
        LFS(1, R(28) + 104);
        STFS(sp + 104, 1);
        STFS(sp + 108, 0);
        BL(0x80B47F40u, hle_getDispCenterY__8dGameComFv);
        LFS(0, sp + 108);
        FS(31, F(0) + F(1));
        BL(0x80B47F4Cu, hle_fn_800B30C0);
        LFS(2, sp + 104);
        R(3) = -1;
        LFS(0, R(30) + 20);
        R(0) = 12;
        FS(1, F(2) + F(1));
        STFS(R(29) + AC_POS_Y, 31);
        STFS(R(29) + AC_POS_X, 1);
        STFS(R(29) + AC_POS_Z, 0);
        STFS(R(29) + 1900, 1);
        STFS(R(29) + 1904, 31);
        STFS(R(29) + 1908, 0);
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B47F84u: {
        { uint32_t ea_ = R(3) + 1420; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47F94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1484);
        R(3) = R(29) + 1484;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B47FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = sp + 136;
        R(4) = R(29) + 1420;
        R(5) = R(31) + 236;
        R(6) = D_80377DC8;
        BL(0x80B47FC0u, hle_fn_800E78E0);
        LFS(0, sp + 136);
        R(4) = R(29);
        STFS(R(29) + AC_POS_X, 0);
        R(3) = sp + 124;
        LFS(0, sp + 140);
        STFS(R(29) + AC_POS_Y, 0);
        LFS(0, sp + 144);
        STFS(R(29) + AC_POS_Z, 0);
        BL(0x80B47FE4u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = 0x80430000u;
        NV_R(28, gm_u32(R(29) + 0));
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(3) = sp + 72;
        R(4) = sp + 124;
        BL(0x80B47FFCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(27);
        R(5) = R(28);
        R(6) = sp + 72;
        R(4) = 1427;
        R(7) = 0;
        BL(0x80B48014u, hle_fn_80198660);
        R(3) = R(29) + 1604;
        BL(0x80B4801Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1660;
        BL(0x80B4802Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1352;
        R(4) = R(31) + 280;
        BL(0x80B48040u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        R(3) = R(29) + 1420;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1604;
        LFS(2, R(30) + 0);
        R(5) = sp + 20;
        R(6) = 1;
        BL(0x80B48060u, hle_fn_800E7970);
        R(3) = R(29) + 1352;
        R(4) = R(31) + 296;
        BL(0x80B4806Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(29) + 1484;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1660;
        LFS(2, R(30) + 0);
        R(5) = sp + 16;
        R(6) = 1;
        BL(0x80B4808Cu, hle_fn_800E7970);
        R(3) = -1;
        R(0) = 13;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    case 0x80B480A0u: {
        { uint32_t ea_ = R(3) + 1420; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B480B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1484);
        R(3) = R(29) + 1484;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B480C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(29) + 1884);
        if (CMPS(R(0), 100) == 0) {
            R(4) = R(29);
            R(3) = sp + 112;
            BL(0x80B480DCu, hle_Actor_GetVec3WithValuesAdded);
            R(4) = 0x80430000u;
            R(3) = sp + 64;
            NV_R(27, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = sp + 112;
            BL(0x80B480F0u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(27);
            R(5) = sp + 64;
            R(4) = 1247;
            R(6) = 0;
            BL(0x80B48104u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        }
        R(3) = R(29) + 1604;
        BL(0x80B4810Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1660;
        BL(0x80B4811Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 240;
            return;
        }
        R(3) = R(29) + 1352;
        R(4) = R(31) + 316;
        BL(0x80B48130u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(29) + 1420;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1604;
        LFS(2, R(30) + 0);
        R(5) = sp + 12;
        R(6) = 0;
        BL(0x80B48150u, hle_fn_800E7970);
        R(3) = R(29) + 1352;
        R(4) = R(31) + 336;
        BL(0x80B4815Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1484;
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1660;
        LFS(2, R(30) + 0);
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80B4817Cu, hle_fn_800E7970);
        R(3) = -1;
        R(0) = 14;
        gm_set_u32(R(29) + 1884, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 240;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x80B481E0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdk_noop_481e0(GM_CTX) {
    return;
}

/* 0x80B481F0: probably an effect created; calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, fn_8000D660, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c ..; fields + 172, + 176, + 180, + 256, + 258, + 1888 (by use) */
static void ebkdk_effect_81f0(GM_CTX) {
    I2_FN(0x80B481F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBKDK_PROFILE);
    NV_R(30, EBKDK_RO_47D0);
    R(4) = R(31) + 420;
    NV_R(29, R(3));
    R(3) = R(3) + 1352;
    BL(0x80B48228u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1420;
    LFS(1, R(30) + 4);
    R(4) = R(29) + 1604;
    LFS(2, R(30) + 0);
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B48248u, hle_fn_800E7970);
    R(3) = R(29) + 1352;
    R(4) = R(31) + 80;
    BL(0x80B48254u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 432;
    BL(0x80B48264u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(29) + 1420;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = 0;
    BL(0x80B48284u, hle_fn_8000D660);
    R(3) = 1;
    gm_set_u8(R(29) + 1717, (uint8_t)R(3));
    R(8) = EBKDK_DATA_F83C;
    LFS(1, R(30) + 4);
    R(0) = 0;
    gm_set_u8(R(29) + 1718, (uint8_t)R(3));
    R(3) = R(31) + 444;
    LFS(5, R(29) + AC_POS_Z);
    R(5) = sp + 48;
    R(6) = (int16_t)ld16(base, (R(8) + 144));
    R(4) = 0;
    st16(base, (R(29) + AC_ANGLE_Y), R(6));
    R(6) = 0;
    LFS(6, R(29) + AC_POS_Y);
    R(7) = 0;
    st16(base, (R(29) + 1888), R(0));
    LFS(7, R(29) + AC_POS_X);
    STFS(R(29) + 1892, 1);
    st16(base, (R(29) + AC_ANGLE_X), R(0));
    LFS(0, R(8) + 116);
    STFS(R(29) + AC_SPEED_X, 0);
    LFS(0, R(8) + 120);
    STFS(R(29) + AC_SPEED_Y, 0);
    LFS(0, R(8) + 124);
    STFS(R(29) + AC_SPEED_Z, 0);
    LFS(0, R(8) + 136);
    LFS(2, R(8) + 132);
    LFS(3, R(8) + 128);
    STFS(R(29) + AC_SPEED_MAX_X, 3);
    STFS(R(29) + AC_SPEED_MAX_Y, 2);
    STFS(R(29) + 252, 0);
    LFS(4, R(8) + 140);
    STFS(R(29) + AC_ACCEL_Y, 4);
    STFS(R(29) + 1912, 1);
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 0);
    STFS(sp + 48, 7);
    STFS(sp + 52, 6);
    STFS(sp + 56, 5);
    BL(0x80B4832Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = R(29);
    R(3) = sp + 24;
    BL(0x80B48338u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = sp + 24;
    BL(0x80B4834Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 1436;
    R(6) = 0;
    BL(0x80B48360u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    LFS(0, R(30) + 20);
    STFS(R(29) + AC_POS_Z, 0);
}

/* 0x80B48390: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkZoneBoundaries__13dStageActor_cFUi; fields + 172, + 176, + 180, + 256, + 1420 */
static void ebkdk_48390(GM_CTX) {
    I2_FN(0x80B48390u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1420);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1420;
    { ctx->lr = 0x80B483B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B483C0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B483C8u, hle_doSpriteMovement);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = EBKDK_DATA_F83C;
    LFS(2, R(31) + AC_POS_X);
    R(5) = (int16_t)ld16(base, (R(3) + 146));
    R(3) = R(31);
    LFS(1, R(31) + AC_POS_Y);
    R(4) = 0;
    LFS(0, R(31) + AC_POS_Z);
    R(0) = R(5) + R(0);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    STFS(R(31) + 1900, 2);
    STFS(R(31) + 1904, 1);
    STFS(R(31) + 1908, 0);
    BL(0x80B48404u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x80B48420: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdk_noop_48420(GM_CTX) {
    return;
}

/* 0x80B48430: daEnBossKoopaDemoKameck_c::dtor (vtable 0x80B7F8D0 + 0x48) */
static void ebkdk_dtor(GM_CTX) {
    I2_FN(0x80B48430u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 56;
        R(4) = D_80B391A0;
        R(6) = 3;
        R(3) = R(3) + 1548;
        BL(0x80B4846Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1356;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 3;
        BL(0x80B48484u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80B48490u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B4849Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B484ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B484D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebkdk_sinit(GM_CTX) {
    I2_FN(0x80B484D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, EBKDK_PROFILE);
    R(5) = R(29) + 1320;
    R(11) = gm_u32(R(29) + 1320);
    R(4) = R(29) + 1332;
    R(3) = R(29) + 1344;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EBKDK_BSS_C260);
    R(9) = gm_u32(R(5) + 8);
    NV_R(28, EBKDK_RO_47D0);
    R(8) = gm_u32(R(29) + 1332);
    NV_R(24, R(29) + 1464);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1344);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 176, R(11));
    gm_set_u32(sp + 180, R(10));
    gm_set_u32(sp + 184, R(9));
    gm_set_u32(sp + 188, R(8));
    gm_set_u32(sp + 192, R(7));
    gm_set_u32(sp + 196, R(6));
    gm_set_u32(sp + 200, R(5));
    gm_set_u32(sp + 204, R(4));
    gm_set_u32(sp + 208, R(0));
    BL(0x80B48558u, hle_fn_4_2A3B0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 12;
    BL(0x80B48568u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(24, gm_u32(sp + 200));
    R(12) = gm_u32(sp + 204);
    R(11) = gm_u32(sp + 208);
    NV_R(30, EBKDK_DATA_FCD0);
    R(10) = gm_u32(sp + 188);
    NV_R(31, 0x80B50000u);
    R(9) = gm_u32(sp + 192);
    R(4) = R(31) - 30352;
    R(8) = gm_u32(sp + 196);
    R(5) = R(27) + 0;
    R(7) = gm_u32(sp + 176);
    R(6) = gm_u32(sp + 180);
    R(0) = gm_u32(sp + 184);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 12, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B485D4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1356;
    R(4) = R(29) + 1368;
    R(3) = R(29) + 1380;
    R(11) = gm_u32(R(29) + 1356);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1504);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1368);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1380);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 140, R(11));
    gm_set_u32(sp + 144, R(10));
    gm_set_u32(sp + 148, R(9));
    gm_set_u32(sp + 152, R(8));
    gm_set_u32(sp + 156, R(7));
    gm_set_u32(sp + 160, R(6));
    gm_set_u32(sp + 164, R(5));
    gm_set_u32(sp + 168, R(4));
    gm_set_u32(sp + 172, R(0));
    BL(0x80B48630u, hle_fn_4_2A3C0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 76;
    BL(0x80B48640u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 76;
    NV_R(24, gm_u32(sp + 164));
    R(12) = gm_u32(sp + 168);
    R(4) = R(31) - 30352;
    R(11) = gm_u32(sp + 172);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 152);
    R(9) = gm_u32(sp + 156);
    R(8) = gm_u32(sp + 160);
    R(7) = gm_u32(sp + 140);
    R(6) = gm_u32(sp + 144);
    R(0) = gm_u32(sp + 148);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 76, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B486A0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1392;
    R(4) = R(29) + 1404;
    R(3) = R(29) + 1416;
    R(11) = gm_u32(R(29) + 1392);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1544);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1404);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1416);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(6));
    gm_set_u32(sp + 128, R(5));
    gm_set_u32(sp + 132, R(4));
    gm_set_u32(sp + 136, R(0));
    BL(0x80B486FCu, hle_fn_4_2A3D0);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 140;
    BL(0x80B4870Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(25, gm_u32(sp + 128));
    R(12) = gm_u32(sp + 132);
    R(4) = R(31) - 30352;
    R(11) = gm_u32(sp + 136);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 116);
    R(9) = gm_u32(sp + 120);
    R(8) = gm_u32(sp + 124);
    R(7) = gm_u32(sp + 104);
    R(6) = gm_u32(sp + 108);
    R(0) = gm_u32(sp + 112);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 140, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B4876Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1428;
    R(4) = R(29) + 1440;
    R(3) = R(29) + 1452;
    R(11) = gm_u32(R(29) + 1428);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1592);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1440);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1452);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 68, R(11));
    gm_set_u32(sp + 72, R(10));
    gm_set_u32(sp + 76, R(9));
    gm_set_u32(sp + 80, R(8));
    gm_set_u32(sp + 84, R(7));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(5));
    gm_set_u32(sp + 96, R(4));
    gm_set_u32(sp + 100, R(0));
    BL(0x80B487C8u, hle_fn_4_2A3E0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 204;
    BL(0x80B487D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(26, gm_u32(sp + 92));
    R(12) = gm_u32(sp + 96);
    R(4) = R(31) - 30352;
    R(11) = gm_u32(sp + 100);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 80);
    R(9) = gm_u32(sp + 84);
    R(8) = gm_u32(sp + 88);
    R(7) = gm_u32(sp + 68);
    R(6) = gm_u32(sp + 72);
    R(0) = gm_u32(sp + 76);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B48838u, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 256);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(8, R(28) + 4);
        R(3) = R(29) + 460;
        LFS(7, R(28) + 24);
        R(0) = 1;
        LFS(4, R(28) + 36);
        LFS(6, R(28) + 28);
        LFS(5, R(28) + 32);
        LFS(3, R(28) + 40);
        LFS(2, R(28) + 44);
        LFS(1, R(28) + 0);
        LFS(0, R(28) + 48);
        STFS(sp + 56, 8);
        STFS(sp + 60, 7);
        STFS(sp + 64, 8);
        STFS(R(3) + 36, 8);
        STFS(R(3) + 40, 7);
        STFS(R(3) + 44, 8);
        STFS(sp + 24, 8);
        STFS(sp + 28, 7);
        STFS(R(3) + 48, 8);
        STFS(R(3) + 52, 7);
        STFS(sp + 16, 6);
        STFS(sp + 20, 5);
        STFS(R(3) + 56, 6);
        STFS(R(3) + 60, 5);
        STFS(sp + 8, 4);
        STFS(sp + 12, 4);
        STFS(R(3) + 104, 4);
        STFS(R(3) + 108, 4);
        STFS(sp + 44, 3);
        STFS(sp + 48, 2);
        STFS(sp + 52, 8);
        STFS(R(3) + 116, 3);
        STFS(R(3) + 120, 2);
        STFS(R(3) + 124, 8);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        STFS(sp + 40, 8);
        STFS(R(3) + 128, 1);
        STFS(R(3) + 132, 0);
        STFS(R(3) + 136, 8);
        gm_set_u8(R(27) + 256, (uint8_t)R(0));
    }
    R(11) = sp + 256;
}

/* 0x80B48CB0: the profile's build (EN_BOSS_KOOPA_DEMO_PEACH): new daEnBossKoopaDemoPeach_c, its constructor inlined (the vtable 0x80B7FE48) */
static void ebkdp_build(GM_CTX) {
    I2_FN(0x80B48CB0u);
    R(3) = 1896;
    BL(0x80B48CD0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B48CE0u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = EBKDP_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80B48CF4u, hle___ct__16dHeapAllocator_cFv);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80B48D04u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x80B48D10u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = EBKDP_DATA_D2C0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80B48D38u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        R(4) = D_80B26BB0;
        gm_set_u32(R(30) + 1512, R(31));
        R(3) = R(30) + 1592;
        R(5) = D_80B1CF10;
        R(6) = 296;
        R(7) = 1;
        BL(0x80B48D68u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80B48D90: not read further (by use): no calls */
static void ebkdp_48d90(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B48DA0: not read further (by use): no calls */
static void ebkdp_48da0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B48DB0: not read further (by use): no calls */
static void ebkdp_48db0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B48DC0: not read further (by use): no calls */
static void ebkdp_48dc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B48DD0: not read further (by use): no calls */
static void ebkdp_48dd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B48DE0: not read further (by use): no calls */
static void ebkdp_48de0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B48DF0: daEnBossKoopaDemoPeach_c::create (vtable 0x80B7FE48 + 0x8) */
static void ebkdp_create(GM_CTX) {
    I2_FN(0x80B48DF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B48E08u, hle_fn_4_2C4E0);
    LFS(0, R(31) + AC_POS_Z);
    R(5) = sp + 20;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = 615;
    LFS(2, R(31) + AC_POS_X);
    R(4) = 0;
    STFS(sp + 20, 2);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x80B48E38u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(0) = gm_u32(R(3) + 0);
    R(4) = R(3);
    gm_set_u32(R(31) + 1584, R(0));
    R(3) = sp + 8;
    R(4) = R(4) + 1352;
    R(5) = EBKDP_DATA_FD38;
    R(6) = D_80377DC8;
    BL(0x80B48E60u, hle_fn_800E78E0);
    LFS(0, sp + 8);
    STFS(R(31) + AC_POS_X, 0);
    R(6) = EBKDP_DATA_FE04;
    R(5) = 0x80B70000u;
    LFS(0, sp + 12);
    R(0) = 0;
    STFS(R(31) + AC_POS_Y, 0);
    R(3) = R(31);
    LFS(0, F_0_4820);
    R(4) = EBKDP_SID_WAIT;
    LFS(1, sp + 16);
    STFS(R(31) + AC_POS_Z, 1);
    LFS(1, R(6) + 8);
    STFS(R(31) + 208, 1);
    LFS(1, R(6) + 12);
    STFS(R(31) + 212, 1);
    LFS(1, R(6) + 16);
    STFS(R(31) + 216, 1);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    st16(base, (R(31) + 1576), R(0));
    STFS(R(31) + 1580, 0);
    LFS(0, R(6) + 4);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    LFS(3, R(6) + 32);
    LFS(2, R(6) + 28);
    LFS(1, R(6) + 24);
    LFS(0, R(6) + 20);
    STFS(R(31) + 800, 0);
    STFS(R(31) + 804, 1);
    STFS(R(31) + 792, 2);
    STFS(R(31) + 796, 3);
    gm_set_u8(R(31) + 1588, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B48F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80B48F30: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ebkdp_createModel_8f30(GM_CTX) {
    I2_FN(0x80B48F30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, EBKDP_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80B48F70u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = 0x80430000u;
    R(5) = R(30) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x80B48F88u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(30) + 32;
    BL(0x80B48F98u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B48FBCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x80B48FC4u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 40;
    BL(0x80B48FD0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B48FF0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 40;
    BL(0x80B48FFCu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80B49020u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 1316;
    BL(0x80B49028u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80B49050: daEnBossKoopaDemoPeach_c::execute (vtable 0x80B7FE48 + 0x20) */
static void ebkdp_execute(GM_CTX) {
    I2_FN(0x80B49050u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B49078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 1572);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(31) + 1572, R(0));
}

/* 0x80B490A0: daEnBossKoopaDemoPeach_c::finalUpdate (vtable 0x80B7FE48 + 0x5C) */
static void ebkdp_finalUpdate(GM_CTX) {
    hle_fn_4_2C660(ctx, base); return;
}

/* 0x80B490B0: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFP7Point3d, fn_80064AF0, PSMTXTrans, PSMTXConcat, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebkdp_calcModel_90b0(GM_CTX) {
    I2_FN(0x80B490B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1352;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80B490D0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    LFS(0, R(31) + AC_POS_Z);
    R(3) = sp + 40;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 20;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    BL(0x80B49110u, hle_fn_80064AF0);
    LFS(1, sp + 40);
    R(4) = EBKDP_DATA_FE04;
    LFS(2, sp + 44);
    LFS(0, R(4) + 16);
    R(3) = R(31) + 1524;
    LFS(4, R(4) + 12);
    LFS(3, R(4) + 8);
    STFS(sp + 28, 3);
    LFS(3, sp + 48);
    STFS(sp + 32, 4);
    STFS(sp + 36, 0);
    BL(0x80B49144u, PSMTXTrans_801C0BD0);
    LFS(3, sp + 36);
    R(3) = sp + 104;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B49158u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1524;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80B49168u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 1524;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B4917Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 1524;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B49190u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 1524;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B491A4u, hle_applyRotationZ__4mMtxFPs);
    LFS(2, sp + 36);
    R(3) = sp + 56;
    LFS(1, sp + 32);
    FU(3) = FU(2) ^ 0x8000000000000000ull;
    LFS(0, sp + 28);
    FU(2) = FU(1) ^ 0x8000000000000000ull;
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    BL(0x80B491C4u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1524;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80B491D4u, PSMTXConcat_801C0540);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 1524;
    BL(0x80B491E0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80B491ECu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B49200: daEnBossKoopaDemoPeach_c::draw (vtable 0x80B7FE48 + 0x2C) */
static void ebkdp_draw(GM_CTX) {
    I2_FN(0x80B49200u);
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4921Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80B49230: daEnBossKoopaDemoPeach_c::doDelete (vtable 0x80B7FE48 + 0x14) */
static void ebkdp_doDelete(GM_CTX) {
    I2_FN(0x80B49230u);
    BL(0x80B49240u, hle_onDelete__7fBase_cFv);
    R(3) = 1;
}

/* 0x80B49260: daEnBossKoopaDemoPeach_c::getLookatPos (vtable 0x80B7FE48 + 0x70) */
static void ebkdp_getLookatPos(GM_CTX) {
    I2_FN(0x80B49260u);
    gptr sp = gm_frame_sp;
    R(5) = EBKDP_DATA_FD74;
    R(6) = D_80377DC8;
    R(4) = R(4) + 1352;
    NV_R(31, R(3));
    R(3) = sp + 8;
    BL(0x80B49290u, hle_fn_800E78E0);
    LFS(1, sp + 12);
    LFS(0, sp + 8);
    STFS(R(31) + 0, 0);
    STFS(R(31) + FB_PARAM, 1);
}

/* 0x80B492C0: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0; fields + 258 */
static void ebkdp_492c0(GM_CTX) {
    I2_FN(0x80B492C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) - 664;
    NV_R(28, R(3));
    R(3) = R(3) + 1348;
    BL(0x80B492F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(31, 0x80B70000u);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1352;
    LFS(1, F_0_4820);
    R(4) = R(28) + 1416;
    LFS(2, F_1_4824);
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80B49318u, hle_fn_800E7970);
    R(3) = R(28) + 1348;
    R(4) = R(29) - 664;
    BL(0x80B49324u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1352;
    LFS(1, R(30) + 18464);
    R(4) = R(28) + 1472;
    LFS(2, R(31) + 18468);
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B49348u, hle_fn_800E79F0);
    R(3) = EBKDP_DATA_FE04;
    R(0) = (int16_t)ld16(base, (R(3) + 36));
    st16(base, (R(28) + AC_ANGLE_Y), R(0));
}

/* 0x80B49380: not read further (by use): no calls; fields + 96, + 172, + 1352, + 1472, + 1588 */
static void ebkdp_49380(GM_CTX) {
    I2_FN(0x80B49380u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80B493A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B493BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25088);
    R(4) = EBKDP_DATA_FE04;
    LFS(3, R(4) + 40);
    R(0) = 0;
    LFS(0, R(3) + 56);
    LFS(2, R(3) + 64);
    LFS(1, R(31) + AC_POS_X);
    FS(0, F(0) + F(2));
    FS(0, F(3) + F(0));
    if (wm_fle(GM_PASS, 1, 0)) {
        R(0) = 1;
    }
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 1588);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBKDP_SID_CALL;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B49428u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B49440: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdp_noop_49440(GM_CTX) {
    return;
}

/* 0x80B49450: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0, getPlayer__9daPyMng_cFi, cvtSndObjctPos__6dAudioFRC7mVec3_c .. */
static void ebkdp_49450(GM_CTX) {
    I2_FN(0x80B49450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(28, 0x80B80000u);
    NV_R(31, R(3));
    R(4) = R(28) - 644;
    R(3) = R(3) + 1348;
    BL(0x80B49478u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(29, 0x80B70000u);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(31) + 1352;
    LFS(1, F_0_4820);
    R(4) = R(31) + 1416;
    LFS(2, F_1_4824);
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B494A0u, hle_fn_800E7970);
    R(3) = R(31) + 1348;
    R(4) = R(28) - 644;
    BL(0x80B494ACu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1352;
    LFS(1, R(30) + 18464);
    R(4) = R(31) + 1472;
    LFS(2, R(29) + 18468);
    R(5) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80B494D0u, hle_fn_800E79F0);
    NV_R(28, 4);
    NV_R(27, 0);
    NV_R(29, 0x80430000u);
    NV_R(30, 1);
    for (;;) {
        R(0) = R(27) & 0xFFu;
        R(3) = gm_u8(R(29) - 25432);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
        R(0) = R(3) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            BL(0x80B494FCu, hle_getPlayer__9daPyMng_cFi);
            R(0) = gm_u32(R(3) + 5332);
            if (CMPS(R(28), R(0)) > 0) {
                NV_R(28, R(0));
            }
        }
        NV_R(27, R(27) + 1);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(28), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 32;
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(31) + AC_POS_X;
        BL(0x80B49534u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(28);
        R(5) = sp + 32;
        R(4) = 1094;
        R(6) = 0;
        BL(0x80B49548u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(11) = sp + 64;
        return;
    }
    if (CMPS(R(28), 1) == 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 24;
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(31) + AC_POS_X;
        BL(0x80B49568u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(28);
        R(5) = sp + 24;
        R(4) = 1095;
        R(6) = 0;
        BL(0x80B4957Cu, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(11) = sp + 64;
        return;
    }
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(31) + AC_POS_X;
    BL(0x80B49594u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(28);
    R(5) = sp + 16;
    R(4) = 1096;
    R(6) = 0;
    BL(0x80B495A8u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(11) = sp + 64;
}

/* 0x80B495C0: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv, isEntryAnimationDone__Q23m3d11anmTexPat_cFv; fields + 96, + 1352, + 1472 */
static void ebkdp_495c0(GM_CTX) {
    I2_FN(0x80B495C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80B495E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B495FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1416;
    BL(0x80B49604u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 1472;
        R(4) = 0;
        BL(0x80B49618u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1588, (uint8_t)R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = EBKDP_SID_WAIT;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B49644u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B49660: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdp_noop_49660(GM_CTX) {
    return;
}

/* 0x80B49670: not read further (by use): no calls; fields + 258 */
static void ebkdp_49670(GM_CTX) {
    R(4) = -1;
    R(5) = EBKDP_DATA_FE04;
    R(0) = 0;
    R(5) = (int16_t)ld16(base, (R(5) + 36));
    st16(base, (R(3) + AC_ANGLE_Y), R(5));
    gm_set_u32(R(3) + 1572, R(4));
    gm_set_u32(R(3) + 1344, R(0));
}

/* 0x80B496A0: not read further (by use): calls fn_4_25BC0, fn_4_23850; fields + 258, + 1344, + 1472, + 1572 */
static void ebkdp_496a0(GM_CTX) {
    I2_FN(0x80B496A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1344);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B496D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1472);
        R(3) = R(30) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B496E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, EBKDP_DATA_FE04);
        R(3) = R(30) + 1572;
        R(0) = gm_u32(R(31) + 44);
        R(4) = EBKDP_DATA_FD88;
        gm_set_u32(sp + 12, R(0));
        R(5) = sp + 12;
        BL(0x80B4970Cu, hle_fn_4_25BC0);
        R(3) = (int16_t)ld16(base, (R(31) + 36));
        R(0) = 0;
        st16(base, sp + 10, R(3));
        R(3) = sp + 10;
        R(4) = sp + 8;
        st16(base, sp + 8, R(0));
        BL(0x80B49728u, hle_fn_4_23850);
        st16(base, (R(30) + AC_ANGLE_Y), R(3));
        R(3) = gm_u32(R(30) + 1572);
        R(0) = gm_u32(sp + 12);
        if (CMPS(R(3), R(0)) < 0) {
            return;
        }
        R(4) = (int16_t)ld16(base, sp + 8);
        R(3) = -1;
        R(0) = 1;
        st16(base, (R(30) + AC_ANGLE_Y), R(4));
        gm_set_u32(R(30) + 1572, R(3));
        gm_set_u32(R(30) + 1344, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B49768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4977Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B497A0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdp_noop_497a0(GM_CTX) {
    return;
}

/* 0x80B497B0: not read further (by use): calls search__7fBase_cFUi; fields + 258, + 1584 */
static void ebkdp_497b0(GM_CTX) {
    I2_FN(0x80B497B0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    st16(base, (R(3) + AC_ANGLE_Y), R(31));
    R(3) = gm_u32(R(3) + 1584);
    BL(0x80B497D8u, hle_search__7fBase_cFUi);
    R(12) = gm_u32(R(3) + 96);
    R(4) = EBKDC_SID_OPEN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B497F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    R(0) = -1;
    gm_set_u8(R(30) + 1588, (uint8_t)R(3));
    gm_set_u32(R(30) + 1572, R(0));
    gm_set_u32(R(30) + 1344, R(31));
}

/* 0x80B49820: not read further (by use): calls search__7fBase_cFUi; fields + 1344, + 1472, + 1584 */
static void ebkdp_49820(GM_CTX) {
    I2_FN(0x80B49820u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1344);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49858u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4986Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(29) + 1584);
        BL(0x80B49874u, hle_search__7fBase_cFUi);
        R(12) = gm_u32(R(3) + 916);
        NV_R(31, R(3));
        NV_R(30, 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        { ctx->lr = 0x80B49890u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EBKDC_SID_OPEN;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B498A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1344);
            if (CMPS(R(0), 1) == 0) {
                NV_R(30, 1);
            }
        }
        if (CMPS(R(30), 0) == 0) {
            return;
        }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(29) + 1572, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B498F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B49908u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B49930: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdp_noop_49930(GM_CTX) {
    return;
}

/* 0x80B49940: not read further (by use): calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul ..; fields + 258 */
static void ebkdp_49940(GM_CTX) {
    I2_FN(0x80B49940u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(28, 0);
    NV_R(29, 0x80B80000u);
    st16(base, (R(3) + AC_ANGLE_Y), R(28));
    NV_R(27, R(3));
    R(4) = R(29) - 628;
    R(3) = R(3) + 1348;
    BL(0x80B49970u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, 0x80B70000u);
    NV_R(31, 0x80B70000u);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(27) + 1352;
    LFS(1, F_0_4820);
    R(4) = R(27) + 1416;
    LFS(2, F_1_4824);
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B49998u, hle_fn_800E7970);
    R(3) = R(27) + 1348;
    R(4) = R(29) - 628;
    BL(0x80B499A4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1352;
    LFS(1, R(30) + 18464);
    R(4) = R(27) + 1472;
    LFS(2, R(31) + 18468);
    R(5) = sp + 8;
    R(6) = 1;
    R(7) = 0;
    BL(0x80B499C8u, hle_fn_800E79F0);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(27) + AC_POS_X;
    BL(0x80B499DCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(29);
    R(5) = sp + 16;
    R(4) = 770;
    R(6) = 0;
    BL(0x80B499F0u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(4) = R(27);
    R(3) = R(27) + 492;
    R(6) = 0;
    R(5) = EBKDP_BSS_C368;
    R(7) = 0;
    BL(0x80B49A0Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(4) = R(27);
    R(3) = R(27) + 732;
    R(5) = 1;
    BL(0x80B49A1Cu, hle_set__5dRc_cFP8dActor_cUc);
    R(3) = 1;
    R(0) = -1;
    gm_set_u8(R(27) + 1588, (uint8_t)R(3));
    R(11) = sp + 48;
    gm_set_u32(R(27) + 1572, R(0));
    gm_set_u32(R(27) + 1344, R(28));
}

/* 0x80B49A50: not read further (by use): calls isAnimationDone__Q23m3d6fanm_cFv, isEntryAnimationDone__Q23m3d11anmTexPat_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E7970, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, hle_fn_800E79F0 ..; fields + 172, + 176, + 180, + 1344, + 1472, + 1592 */
static void ebkdp_49a50(GM_CTX) {
    I2_FN(0x80B49A50u);
    gptr sp = gm_frame_sp;
    NV_R(29, EBKDP_PROFILE);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1344);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49A94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + 1472);
        R(3) = R(28) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 1416;
        BL(0x80B49AB0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(28) + 1472;
        R(4) = 0;
        BL(0x80B49AC4u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(28) + 1348;
        R(4) = R(29) + 92;
        BL(0x80B49AD8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(31, 0x80B70000u);
        NV_R(30, 0x80B70000u);
        gm_set_u32(sp + 28, R(3));
        R(3) = R(28) + 1352;
        LFS(1, F_0_4820);
        R(4) = R(28) + 1416;
        LFS(2, F_1_4824);
        R(5) = sp + 28;
        R(6) = 1;
        BL(0x80B49B00u, hle_fn_800E7970);
        R(3) = R(28) + 1348;
        R(4) = R(29) + 92;
        BL(0x80B49B0Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(28) + 1352;
        LFS(1, R(31) + 18464);
        R(4) = R(28) + 1472;
        LFS(2, R(30) + 18468);
        R(5) = sp + 24;
        R(6) = 1;
        R(7) = 0;
        BL(0x80B49B30u, hle_fn_800E79F0);
        LFS(0, R(31) + 18464);
        R(3) = EBKDP_DATA_FE04;
        R(0) = 1;
        LFS(1, R(3) + 52);
        STFS(R(28) + AC_SPEED_Y, 1);
        STFS(R(28) + AC_SPEED_X, 0);
        STFS(R(28) + AC_SPEED_Z, 0);
        STFS(R(28) + AC_SPEED_MAX_Y, 1);
        gm_set_u32(R(28) + 1344, R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49B74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + 1472);
        R(3) = R(28) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28);
        BL(0x80B49B90u, hle_doSpriteMovement);
        LFS(0, R(28) + AC_POS_Z);
        R(3) = R(28) + 1592;
        LFS(1, R(28) + AC_POS_Y);
        R(4) = R(29) + 108;
        LFS(2, R(28) + AC_POS_X);
        R(6) = sp + 40;
        STFS(sp + 40, 2);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        R(12) = gm_u32(R(28) + 1592);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 492;
        BL(0x80B49BD8u, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(28) + 1348;
        R(4) = R(29) + 128;
        BL(0x80B49BECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(31, 0x80B70000u);
        NV_R(30, 0x80B70000u);
        gm_set_u32(sp + 20, R(3));
        R(3) = R(28) + 1352;
        LFS(1, F_0_4820);
        R(4) = R(28) + 1416;
        LFS(2, F_1_4824);
        R(5) = sp + 20;
        R(6) = 1;
        BL(0x80B49C14u, hle_fn_800E7970);
        R(3) = R(28) + 1348;
        R(4) = R(29) + 128;
        BL(0x80B49C20u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(28) + 1352;
        LFS(1, R(31) + 18464);
        R(4) = R(28) + 1472;
        LFS(2, R(30) + 18468);
        R(5) = sp + 16;
        R(6) = 1;
        R(7) = 0;
        BL(0x80B49C44u, hle_fn_800E79F0);
        R(4) = 0x80430000u;
        R(3) = sp + 32;
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(28) + AC_POS_X;
        BL(0x80B49C58u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(29);
        R(5) = sp + 32;
        R(4) = 771;
        R(6) = 0;
        BL(0x80B49C6Cu, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(0) = 2;
        gm_set_u32(R(28) + 1344, R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + 1472);
        R(3) = R(28) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 1416;
        BL(0x80B49CACu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(28) + 1472;
        R(4) = 0;
        BL(0x80B49CC0u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(28) + 1348;
        R(4) = R(29) + 144;
        BL(0x80B49CD4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(30, 0x80B70000u);
        NV_R(31, 0x80B70000u);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28) + 1352;
        LFS(1, F_0_4820);
        R(4) = R(28) + 1416;
        LFS(2, F_1_4824);
        R(5) = sp + 12;
        R(6) = 0;
        BL(0x80B49CFCu, hle_fn_800E7970);
        R(3) = R(28) + 1348;
        R(4) = R(29) + 144;
        BL(0x80B49D08u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(28) + 1352;
        LFS(1, R(30) + 18464);
        R(4) = R(28) + 1472;
        LFS(2, R(31) + 18468);
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B49D2Cu, hle_fn_800E79F0);
        R(0) = 3;
        gm_set_u32(R(28) + 1344, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B49D48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1472);
    R(3) = R(28) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B49D5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B49D80: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdp_noop_49d80(GM_CTX) {
    return;
}

/* 0x80B49D90: not read further (by use): no calls; fields + 258 */
static void ebkdp_49d90(GM_CTX) {
    R(4) = 0;
    R(0) = -1;
    st16(base, (R(3) + AC_ANGLE_Y), R(4));
    gm_set_u32(R(3) + 1572, R(0));
    gm_set_u32(R(3) + 1344, R(4));
}

/* 0x80B49DB0: not read further (by use): calls fn_4_25BC0, fn_4_23850, getPlayer__9daPyMng_cFi, Actor_GetVec3WithValuesAdded, setAnimePlayWithAnimID__10daPlBase_cFi, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 172, + 258, + 1344, + 1472, + 1572 */
static void ebkdp_49db0(GM_CTX) {
    I2_FN(0x80B49DB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = gm_u32(R(3) + 1344);
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, EBKDP_RO_4820);
    NV_R(31, EBKDP_PROFILE);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49E08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + 1572;
        NV_R(30, EBKDP_DATA_FE04);
        R(4) = R(31) + 156;
        R(0) = (int16_t)ld16(base, (R(30) + 58));
        R(5) = sp + 60;
        gm_set_u32(sp + 60, R(0));
        BL(0x80B49E28u, hle_fn_4_25BC0);
        R(0) = (int16_t)ld16(base, (R(30) + 56));
        R(3) = 0;
        st16(base, sp + 14, R(3));
        R(3) = sp + 14;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(4) = sp + 12;
        st16(base, sp + 12, R(0));
        BL(0x80B49E48u, hle_fn_4_23850);
        st16(base, (R(29) + AC_ANGLE_Y), R(3));
        R(3) = gm_u32(R(29) + 1572);
        R(0) = gm_u32(sp + 60);
        if (CMPS(R(3), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(0) = (int16_t)ld16(base, sp + 12);
        NV_R(28, 0);
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
        NV_R(31, 0x80430000u);
        NV_R(30, 1);
        for (;;) {
            R(0) = R(28) & 0xFFu;
            R(3) = gm_u8(R(31) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80B49E8Cu, hle_getPlayer__9daPyMng_cFi);
                NV_R(27, R(3));
                R(3) = sp + 76;
                R(4) = R(27);
                BL(0x80B49E9Cu, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, sp + 76);
                LFS(0, R(29) + AC_POS_X);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 3) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(27);
                    R(4) = 173;
                    BL(0x80B49EC4u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                }
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(29) + 1572, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1572);
        R(3) = EBKDP_DATA_FE04;
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = R(29) + 1348;
        R(4) = R(31) + 164;
        BL(0x80B49F34u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 56, R(3));
        R(3) = R(29) + 1352;
        LFS(1, R(30) + 16);
        R(4) = R(29) + 1416;
        LFS(2, R(30) + 4);
        R(5) = sp + 56;
        R(6) = 1;
        BL(0x80B49F54u, hle_fn_800E7970);
        R(3) = R(29) + 1348;
        R(4) = R(31) + 164;
        BL(0x80B49F60u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 52, R(3));
        R(3) = R(29) + 1352;
        LFS(1, R(30) + 16);
        R(4) = R(29) + 1472;
        LFS(2, R(30) + 4);
        R(5) = sp + 52;
        R(6) = 1;
        R(7) = 0;
        BL(0x80B49F84u, hle_fn_800E79F0);
        R(3) = -1;
        R(0) = 2;
        gm_set_u32(R(29) + 1572, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B49FC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + 1416;
        R(4) = EBKDP_DATA_FE04;
        NV_R(27, gm_u32(R(4) + 64));
        BL(0x80B49FD8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = R(29) + 1472;
        R(4) = 0;
        BL(0x80B49FECu, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 112;
            return;
        }
        R(0) = gm_u32(R(29) + 1572);
        if (CMPS(R(0), R(27)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(4) = 0x80430000u;
        R(5) = 0;
        R(3) = 1;
        R(4) = gm_u8(R(4) - 25432);
        { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = 1;
        }
        R(0) = 1;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        R(0) = 2;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        R(0) = 3;
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(5) + 1;
        }
        if (CMPS(R(5), 1) <= 0) {
            R(3) = R(29) + 1348;
            R(4) = R(31) + 172;
            BL(0x80B4A070u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            LFS(1, R(30) + 4);
            R(4) = R(29) + 1416;
            gm_set_u32(sp + 48, R(3));
            R(3) = R(29) + 1352;
            FU(2) = FU(1);
            R(5) = sp + 48;
            R(6) = 1;
            BL(0x80B4A090u, hle_fn_800E7970);
            R(3) = R(29) + 1348;
            R(4) = R(31) + 172;
            BL(0x80B4A09Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
            LFS(1, R(30) + 4);
            R(4) = R(29) + 1472;
            gm_set_u32(sp + 44, R(3));
            R(3) = R(29) + 1352;
            FU(2) = FU(1);
            R(5) = sp + 44;
            R(6) = 1;
            R(7) = 0;
            BL(0x80B4A0C0u, hle_fn_800E79F0);
            R(3) = -1;
            R(0) = 7;
            gm_set_u32(R(29) + 1572, R(3));
            gm_set_u32(R(29) + 1344, R(0));
            R(11) = sp + 112;
            return;
        }
        R(3) = R(29) + 1348;
        R(4) = R(31) + 144;
        BL(0x80B4A0E0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 40, R(3));
        R(3) = R(29) + 1352;
        LFS(1, R(30) + 0);
        R(4) = R(29) + 1416;
        LFS(2, R(30) + 4);
        R(5) = sp + 40;
        R(6) = 0;
        BL(0x80B4A100u, hle_fn_800E7970);
        R(3) = R(29) + 1348;
        R(4) = R(31) + 144;
        BL(0x80B4A10Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 36, R(3));
        R(3) = R(29) + 1352;
        LFS(1, R(30) + 0);
        R(4) = R(29) + 1472;
        LFS(2, R(30) + 4);
        R(5) = sp + 36;
        R(6) = 0;
        R(7) = 0;
        BL(0x80B4A130u, hle_fn_800E79F0);
        R(3) = -1;
        R(0) = 3;
        gm_set_u32(R(29) + 1572, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(0), 3) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4A15Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4A170u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(31) + 160;
        NV_R(30, EBKDP_DATA_FE04);
        R(3) = R(29) + 1572;
        R(0) = (int16_t)ld16(base, (R(30) + 58));
        R(5) = sp + 32;
        NV_R(31, rotl32(R(0), 1) & 0xFFFFFFFEu);
        gm_set_u32(sp + 32, R(31));
        BL(0x80B4A194u, hle_fn_4_25BC0);
        R(0) = (int16_t)ld16(base, (R(30) + 56));
        R(3) = sp + 10;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, sp + 10, R(0));
        BL(0x80B4A1B0u, hle_fn_4_23850);
        R(0) = gm_u32(R(29) + 1572);
        st16(base, (R(29) + AC_ANGLE_Y), R(3));
        if (CMPS(R(0), R(31)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(0) = (int16_t)ld16(base, sp + 8);
        NV_R(27, 0);
        st16(base, (R(29) + AC_ANGLE_Y), R(0));
        NV_R(31, 0x80430000u);
        NV_R(30, 1);
        for (;;) {
            R(0) = R(27) & 0xFFu;
            R(3) = gm_u8(R(31) - 25432);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
            R(0) = R(3) & R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                BL(0x80B4A1F0u, hle_getPlayer__9daPyMng_cFi);
                NV_R(28, R(3));
                R(3) = sp + 64;
                R(4) = R(28);
                BL(0x80B4A200u, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, sp + 64);
                LFS(0, R(29) + AC_POS_X);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 3) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(28);
                    R(4) = 173;
                    BL(0x80B4A228u, hle_setAnimePlayWithAnimID__10daPlBase_cFi);
                }
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = -1;
        R(0) = 4;
        gm_set_u32(R(29) + 1572, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(0), 4) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4A260u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4A274u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(29) + 1572);
        R(3) = EBKDP_DATA_FE04;
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = R(29) + 1348;
        R(4) = R(31) + 164;
        BL(0x80B4A298u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 28, R(3));
        R(3) = R(29) + 1352;
        LFS(1, R(30) + 16);
        R(4) = R(29) + 1416;
        LFS(2, R(30) + 4);
        R(5) = sp + 28;
        R(6) = 1;
        BL(0x80B4A2B8u, hle_fn_800E7970);
        R(3) = R(29) + 1348;
        R(4) = R(31) + 164;
        BL(0x80B4A2C4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(29) + 1352;
        LFS(1, R(30) + 16);
        R(4) = R(29) + 1472;
        LFS(2, R(30) + 4);
        R(5) = sp + 24;
        R(6) = 1;
        R(7) = 0;
        BL(0x80B4A2E8u, hle_fn_800E79F0);
        R(3) = -1;
        R(0) = 5;
        gm_set_u32(R(29) + 1572, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(0), 5) == 0) {
        { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4A314u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4A328u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + 1416;
        R(4) = EBKDP_DATA_FE04;
        NV_R(27, gm_u32(R(4) + 64));
        BL(0x80B4A33Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = R(29) + 1472;
        R(4) = 0;
        BL(0x80B4A350u, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 112;
            return;
        }
        R(0) = gm_u32(R(29) + 1572);
        if (CMPS(R(0), R(27)) < 0) {
            R(11) = sp + 112;
            return;
        }
        R(3) = R(29) + 1348;
        R(4) = R(31) + 184;
        BL(0x80B4A370u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1416;
        gm_set_u32(sp + 20, R(3));
        R(3) = R(29) + 1352;
        FU(2) = FU(1);
        R(5) = sp + 20;
        R(6) = 1;
        BL(0x80B4A390u, hle_fn_800E7970);
        R(3) = R(29) + 1348;
        R(4) = R(31) + 184;
        BL(0x80B4A39Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        LFS(1, R(30) + 4);
        R(4) = R(29) + 1472;
        gm_set_u32(sp + 16, R(3));
        R(3) = R(29) + 1352;
        FU(2) = FU(1);
        R(5) = sp + 16;
        R(6) = 1;
        R(7) = 0;
        BL(0x80B4A3C0u, hle_fn_800E79F0);
        R(3) = -1;
        R(0) = 7;
        gm_set_u32(R(29) + 1572, R(3));
        gm_set_u32(R(29) + 1344, R(0));
        R(11) = sp + 112;
        return;
    }
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4A3E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4A3F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 112;
}

/* 0x80B4A410: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkdp_noop_4a410(GM_CTX) {
    return;
}

/* 0x80B4A420: daEnBossKoopaDemoPeach_c::dtor (vtable 0x80B7FE48 + 0x48) */
static void ebkdp_dtor(GM_CTX) {
    I2_FN(0x80B4A420u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 296;
        R(4) = D_80B1CF10;
        R(6) = 1;
        R(3) = R(3) + 1592;
        BL(0x80B4A45Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1472;
        R(4) = -1;
        BL(0x80B4A468u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B4A478u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80B4A484u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80B4A490u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80B4A49Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B4A4ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B4A4D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebkdp_sinit(GM_CTX) {
    I2_FN(0x80B4A4D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, EBKDP_PROFILE);
    R(5) = R(29) + 1000;
    R(11) = gm_u32(R(29) + 1000);
    R(4) = R(29) + 1012;
    R(3) = R(29) + 1024;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EBKDP_BSS_C368);
    R(9) = gm_u32(R(5) + 8);
    NV_R(28, EBKDP_RO_4820);
    R(8) = gm_u32(R(29) + 1012);
    NV_R(24, R(29) + 1216);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1024);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 216, R(11));
    gm_set_u32(sp + 220, R(10));
    gm_set_u32(sp + 224, R(9));
    gm_set_u32(sp + 228, R(8));
    gm_set_u32(sp + 232, R(7));
    gm_set_u32(sp + 236, R(6));
    gm_set_u32(sp + 240, R(5));
    gm_set_u32(sp + 244, R(4));
    gm_set_u32(sp + 248, R(0));
    BL(0x80B4A558u, hle_fn_4_2C340);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 24;
    BL(0x80B4A568u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 24;
    NV_R(24, gm_u32(sp + 240));
    R(12) = gm_u32(sp + 244);
    R(11) = gm_u32(sp + 248);
    NV_R(30, EBKDP_DATA_02F8);
    R(10) = gm_u32(sp + 228);
    NV_R(31, 0x80B50000u);
    R(9) = gm_u32(sp + 232);
    R(4) = R(31) - 21840;
    R(8) = gm_u32(sp + 236);
    R(5) = R(27) + 12;
    R(7) = gm_u32(sp + 216);
    R(6) = gm_u32(sp + 220);
    R(0) = gm_u32(sp + 224);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 24, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B4A5D4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1036;
    R(4) = R(29) + 1048;
    R(3) = R(29) + 1060;
    R(11) = gm_u32(R(29) + 1036);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1256);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1048);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1060);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 180, R(11));
    gm_set_u32(sp + 184, R(10));
    gm_set_u32(sp + 188, R(9));
    gm_set_u32(sp + 192, R(8));
    gm_set_u32(sp + 196, R(7));
    gm_set_u32(sp + 200, R(6));
    gm_set_u32(sp + 204, R(5));
    gm_set_u32(sp + 208, R(4));
    gm_set_u32(sp + 212, R(0));
    BL(0x80B4A630u, hle_fn_4_2C350);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 88;
    BL(0x80B4A640u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 88;
    NV_R(24, gm_u32(sp + 204));
    R(12) = gm_u32(sp + 208);
    R(4) = R(31) - 21840;
    R(11) = gm_u32(sp + 212);
    R(5) = R(27) + 76;
    R(10) = gm_u32(sp + 192);
    R(9) = gm_u32(sp + 196);
    R(8) = gm_u32(sp + 200);
    R(7) = gm_u32(sp + 180);
    R(6) = gm_u32(sp + 184);
    R(0) = gm_u32(sp + 188);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 88, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B4A6A0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1072;
    R(4) = R(29) + 1084;
    R(3) = R(29) + 1096;
    R(11) = gm_u32(R(29) + 1072);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1296);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1084);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1096);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 144, R(11));
    gm_set_u32(sp + 148, R(10));
    gm_set_u32(sp + 152, R(9));
    gm_set_u32(sp + 156, R(8));
    gm_set_u32(sp + 160, R(7));
    gm_set_u32(sp + 164, R(6));
    gm_set_u32(sp + 168, R(5));
    gm_set_u32(sp + 172, R(4));
    gm_set_u32(sp + 176, R(0));
    BL(0x80B4A6FCu, hle_fn_4_2C360);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 152;
    BL(0x80B4A70Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 152;
    NV_R(24, gm_u32(sp + 168));
    R(12) = gm_u32(sp + 172);
    R(4) = R(31) - 21840;
    R(11) = gm_u32(sp + 176);
    R(5) = R(27) + 140;
    R(10) = gm_u32(sp + 156);
    R(9) = gm_u32(sp + 160);
    R(8) = gm_u32(sp + 164);
    R(7) = gm_u32(sp + 144);
    R(6) = gm_u32(sp + 148);
    R(0) = gm_u32(sp + 152);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 152, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B4A76Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1108;
    R(4) = R(29) + 1120;
    R(3) = R(29) + 1132;
    R(11) = gm_u32(R(29) + 1108);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1336);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1120);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1132);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 108, R(11));
    gm_set_u32(sp + 112, R(10));
    gm_set_u32(sp + 116, R(9));
    gm_set_u32(sp + 120, R(8));
    gm_set_u32(sp + 124, R(7));
    gm_set_u32(sp + 128, R(6));
    gm_set_u32(sp + 132, R(5));
    gm_set_u32(sp + 136, R(4));
    gm_set_u32(sp + 140, R(0));
    BL(0x80B4A7C8u, hle_fn_4_2C370);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 216;
    BL(0x80B4A7D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 216;
    NV_R(24, gm_u32(sp + 132));
    R(12) = gm_u32(sp + 136);
    R(4) = R(31) - 21840;
    R(11) = gm_u32(sp + 140);
    R(5) = R(27) + 204;
    R(10) = gm_u32(sp + 120);
    R(9) = gm_u32(sp + 124);
    R(8) = gm_u32(sp + 128);
    R(7) = gm_u32(sp + 108);
    R(6) = gm_u32(sp + 112);
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 216, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B4A838u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1144;
    R(4) = R(29) + 1156;
    R(3) = R(29) + 1168;
    R(11) = gm_u32(R(29) + 1144);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1376);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1156);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1168);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 72, R(11));
    gm_set_u32(sp + 76, R(10));
    gm_set_u32(sp + 80, R(9));
    gm_set_u32(sp + 84, R(8));
    gm_set_u32(sp + 88, R(7));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(5));
    gm_set_u32(sp + 100, R(4));
    gm_set_u32(sp + 104, R(0));
    BL(0x80B4A894u, hle_fn_4_2C380);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = R(27) + 280;
    BL(0x80B4A8A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 280;
    NV_R(25, gm_u32(sp + 96));
    R(12) = gm_u32(sp + 100);
    R(4) = R(31) - 21840;
    R(11) = gm_u32(sp + 104);
    R(5) = R(27) + 268;
    R(10) = gm_u32(sp + 84);
    R(9) = gm_u32(sp + 88);
    R(8) = gm_u32(sp + 92);
    R(7) = gm_u32(sp + 72);
    R(6) = gm_u32(sp + 76);
    R(0) = gm_u32(sp + 80);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 280, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B4A904u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 1180;
    R(4) = R(29) + 1192;
    R(3) = R(29) + 1204;
    R(11) = gm_u32(R(29) + 1180);
    R(10) = gm_u32(R(5) + 4);
    NV_R(26, R(29) + 1424);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1192);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1204);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 36, R(11));
    gm_set_u32(sp + 40, R(10));
    gm_set_u32(sp + 44, R(9));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 52, R(7));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(5));
    gm_set_u32(sp + 64, R(4));
    gm_set_u32(sp + 68, R(0));
    BL(0x80B4A960u, hle_fn_4_2C390);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = R(27) + 344;
    BL(0x80B4A970u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 344;
    NV_R(26, gm_u32(sp + 60));
    R(12) = gm_u32(sp + 64);
    R(4) = R(31) - 21840;
    R(11) = gm_u32(sp + 68);
    R(5) = R(27) + 332;
    R(10) = gm_u32(sp + 48);
    R(9) = gm_u32(sp + 52);
    R(8) = gm_u32(sp + 56);
    R(7) = gm_u32(sp + 36);
    R(6) = gm_u32(sp + 40);
    R(0) = gm_u32(sp + 44);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 344, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B4A9D0u, __register_global_object_80B1CAC0);
    R(0) = gm_u8(R(27) + 396);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(28) + 0);
        R(3) = R(29) + 196;
        LFS(2, R(28) + 20);
        R(0) = 1;
        LFS(1, R(28) + 24);
        LFS(0, R(28) + 28);
        STFS(sp + 24, 3);
        STFS(sp + 28, 2);
        STFS(sp + 32, 3);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 3);
        STFS(sp + 16, 3);
        STFS(sp + 20, 2);
        STFS(R(3) + 20, 3);
        STFS(R(3) + 24, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(R(3) + 28, 1);
        STFS(R(3) + 32, 0);
        gm_set_u8(R(27) + 396, (uint8_t)R(0));
    }
    R(11) = sp + 288;
}

/* 0x80B4ADF0: the profile's build (EN_BOSS_KOOPA_JR_A): new daEnBossKoopaJrA_c, its constructor inlined (the vtable 0x80B80404) */
static void ebkja_build(GM_CTX) {
    I2_FN(0x80B4ADF0u);
    R(3) = 3480;
    BL(0x80B4AE04u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B4AE10u, hle_fn_4_2E3E0);
    }
}

/* 0x80B4AE20: a tail call to collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics (no StateID or vtable here refers to it) (by use) */
static void ebkja_thunk_4ae20(GM_CTX) {
    hle_collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics(ctx, base); return;
}

/* 0x80B4AE30: daEnBossKoopaJrA_c::daEnBossKoopaJrA_c (by use: the build's constructor, the vtable 0x80B80404) */
static void ebkja_ctor(GM_CTX) {
    I2_FN(0x80B4AE30u);
    NV_R(30, R(3));
    BL(0x80B4AE4Cu, hle_fn_8009AD30);
    NV_R(31, R(30) + 3168);
    R(3) = EBKJA_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(3) = R(31);
    BL(0x80B4AE64u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(4) = EBKJA_DATA_03B0;
    R(3) = EBKJA_DATA_7298;
    R(5) = EBKJA_DATA_0398;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(30);
    gm_set_u32(R(30) + 1704, R(5));
    gm_set_u32(R(30) + 1708, R(4));
    gm_set_u32(R(30) + 1712, R(4));
    gm_set_u32(R(30) + 1716, R(0));
}

/* 0x80B4AEB0: daEnBossKoopaJrA_c::dtor (vtable 0x80B80404 + 0x48) */
static void ebkja_dtor(GM_CTX) {
    I2_FN(0x80B4AEB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0xC60u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B4AEE8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80B4AEF4u, hle_fn_8009AF40);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80B4AF04u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80B4AF20: not read further (by use): calls fn_8009B400, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, fn_8000D660, ebkja_4b230 ..; fields + 1916, + 1920 */
static void ebkja_4af20(GM_CTX) {
    I2_FN(0x80B4AF20u);
    NV_R(29, EBKJA_RO_4858);
    NV_R(28, R(3));
    BL(0x80B4AF4Cu, hle_fn_8009B400);
    NV_R(30, R(29) + 56);
    R(3) = R(28);
    LFS(0, R(30) + 4);
    R(4) = R(28) + AC_POS_X;
    STFS(R(28) + AC_SCALE_X, 0);
    STFS(R(28) + AC_SCALE_Y, 0);
    STFS(R(28) + AC_SCALE_Z, 0);
    BL(0x80B4AF6Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(0, R(29) + 124);
    gm_set_u8(R(28) + 840, (uint8_t)R(3));
    R(4) = R(28);
    R(3) = R(28) + 328;
    R(5) = EBKJA_DATA_0374;
    STFS(R(28) + 3140, 0);
    STFS(R(28) + 3136, 0);
    STFS(R(28) + 3132, 0);
    STFS(R(28) + 3152, 0);
    STFS(R(28) + 3148, 0);
    STFS(R(28) + 3144, 0);
    STFS(R(28) + 3164, 0);
    STFS(R(28) + 3160, 0);
    STFS(R(28) + 3156, 0);
    BL(0x80B4AFACu, hle_ActivePhysics_InitWithStruct);
    NV_R(31, 0);
    gm_set_u8(R(28) + 486, (uint8_t)R(31));
    R(3) = R(28) + 328;
    BL(0x80B4AFBCu, hle_ActivePhysics_AddToList);
    R(3) = R(28) + 1540;
    R(4) = 3;
    R(5) = 0;
    BL(0x80B4AFCCu, hle_fn_8000D660);
    LFS(3, R(28) + 1916);
    R(3) = R(28);
    LFS(2, R(29) + 128);
    LFS(1, R(29) + 136);
    FS(4, F(3) - F(2));
    LFS(0, R(30) + 40);
    LFS(3, R(28) + 1920);
    FS(1, F(1) * F(0));
    LFS(2, R(29) + 132);
    LFS(0, R(29) + 140);
    FS(2, F(2) + F(3));
    STFS(R(28) + 1928, 4);
    FS(1, F(4) + F(1));
    STFS(R(28) + 1932, 2);
    STFS(R(28) + AC_POS_X, 1);
    STFS(R(28) + 1952, 3);
    STFS(R(28) + 3444, 0);
    BL(0x80B4B014u, hle_fn_4_2E7E0);
    R(3) = R(28);
    BL(0x80B4B01Cu, hle_fn_4_2E890);
    R(3) = R(28);
    BL(0x80B4B024u, hle_fn_4_2E9D0);
    R(4) = R(28);
    R(6) = R(28) + 1928;
    R(3) = 310;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x80B4B040u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    R(4) = R(28);
    R(3) = R(28) + 492;
    R(5) = R(29) + 16;
    R(6) = R(29) + 0;
    R(7) = R(29) + 32;
    BL(0x80B4B058u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    gm_set_u32(R(28) + 1964, R(31));
    R(3) = 1;
}

/* 0x80B4B080: daEnBossKoopaJrA_c::execute (vtable 0x80B80404 + 0x20) */
static void ebkja_execute(GM_CTX) {
    I2_FN(0x80B4B080u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1964);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4B0B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = sp + 8;
        BL(0x80B4B0BCu, hle_fn_800A4270);
        LFS(0, sp + 8);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, sp + 12);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS_Z, 0);
    }
    R(3) = R(31);
    BL(0x80B4B0DCu, hle_fn_8009B540);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80B4B100: not read further (by use): no calls; fields + 1960 */
static void ebkja_4b100(GM_CTX) {
    R(3) = gm_u32(R(3) + 1960);
}

/* 0x80B4B110: daEnBossKoopaJrA_c::draw (vtable 0x80B80404 + 0x2C) */
static void ebkja_draw(GM_CTX) {
    hle_fn_8009B780(ctx, base); return;
}

/* 0x80B4B120: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_800A42B0, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb, fn_8009BEB0 ..; fields + 96, + 258, + 1964 (by use) */
static void ebkja_calcModel_b120(GM_CTX) {
    I2_FN(0x80B4B120u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1964);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4B150u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = sp + 16;
        BL(0x80B4B15Cu, hle_fn_800A42B0);
        LFS(0, sp + 16);
        R(3) = R(31) + 124;
        STFS(R(31) + 124, 0);
        R(4) = sp + 8;
        LFS(0, sp + 20);
        STFS(R(31) + 128, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 132, 0);
        LFS(0, sp + 28);
        STFS(R(31) + 136, 0);
        LFS(0, sp + 32);
        STFS(R(31) + 140, 0);
        LFS(0, sp + 36);
        STFS(R(31) + 144, 0);
        LFS(0, sp + 40);
        STFS(R(31) + 148, 0);
        LFS(0, sp + 44);
        STFS(R(31) + 152, 0);
        LFS(0, sp + 48);
        STFS(R(31) + 156, 0);
        LFS(0, sp + 52);
        STFS(R(31) + 160, 0);
        LFS(0, sp + 56);
        STFS(R(31) + 164, 0);
        LFS(0, sp + 60);
        STFS(R(31) + 168, 0);
        R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
        st16(base, sp + 8, R(0));
        BL(0x80B4B1D0u, hle_applyRotationY__4mMtxFPs);
        R(3) = R(31) + 1540;
        R(4) = R(31) + 124;
        BL(0x80B4B1DCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1540;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x80B4B1E8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1540;
        R(4) = 0;
        BL(0x80B4B1F4u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(3) = R(31);
        BL(0x80B4B1FCu, hle_fn_8009BEB0);
    } else {
        BL(0x80B4B204u, hle_fn_8009B5A0);
    }
}

/* 0x80B4B220: daEnBossKoopaJrA_c::doDelete (vtable 0x80B80404 + 0x14) */
static void ebkja_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B4B230: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 96, + 1928, + 1932, + 1952, + 1960 */
static void ebkja_4b230(GM_CTX) {
    I2_FN(0x80B4B230u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    R(5) = 0;
    R(6) = sp + 8;
    LFS(0, F_3064);
    R(7) = 0;
    NV_R(31, R(3));
    R(4) = R(31);
    R(8) = 0;
    LFS(2, R(3) + 1932);
    LFS(1, R(3) + 1928);
    R(3) = 296;
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x80B4B27Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(31) + 1960, R(3));
    gm_set_u32(R(3) + 1848, R(31));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4B298u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4B2A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    LFS(0, R(31) + 1952);
    LFS(2, F_0_7);
    R(3) = gm_u32(R(31) + 1960);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(3) + 176, 0);
}

/* 0x80B4B2E0: not read further (by use): calls getNumInGame__9daPyMng_cFv, createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 1928, + 1932 */
static void ebkja_4b2e0(GM_CTX) {
    I2_FN(0x80B4B2E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBKJA_RO_4858);
    BL(0x80B4B30Cu, hle_getNumInGame__9daPyMng_cFv);
    R(6) = 0x80B90000u;
    R(0) = gm_u8(EBKJA_BSS_C5F8);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 1932);
        R(5) = 0x80B90000u;
        LFS(0, R(30) + 132);
        R(4) = R(5) - 14848;
        LFS(3, R(31) + 1928);
        R(0) = 1;
        FS(5, F(1) - F(0));
        LFS(2, R(30) + 168);
        LFS(0, R(30) + 176);
        LFS(1, R(30) + 172);
        FS(4, F(3) - F(2));
        FS(6, F(3) - F(0));
        FS(2, F(2) + F(3));
        STFS(R(4) + 4, 5);
        FS(0, F(0) + F(3));
        STFS(EBKJA_BSS_C600, 4);
        STFS(R(4) + 8, 1);
        STFS(R(4) + 12, 2);
        STFS(R(4) + 16, 5);
        STFS(R(4) + 20, 1);
        STFS(R(4) + 24, 6);
        STFS(R(4) + 28, 5);
        STFS(R(4) + 32, 1);
        STFS(R(4) + 36, 0);
        STFS(R(4) + 40, 5);
        STFS(R(4) + 44, 1);
        gm_set_u8(R(6) - 14856, (uint8_t)R(0));
    }
    R(4) = R(30) + 152;
    R(7) = gm_u32(R(30) + 152);
    R(6) = gm_u32(R(4) + 4);
    R(0) = R(3) - 1;
    R(5) = gm_u32(R(4) + 8);
    R(4) = gm_u32(R(4) + 12);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 8, R(7));
    R(3) = sp + 8;
    NV_R(30, EBKJA_BSS_C600);
    NV_R(28, 0);
    gm_set_u32(sp + 12, R(6));
    gm_set_u32(sp + 16, R(5));
    gm_set_u32(sp + 20, R(4));
    NV_R(29, gm_u32(R(3) + R(0)));
    for (;;) {
        if (CMPS(R(28), R(29)) >= 0) break;
        GM_LOOP();
        R(4) = R(31);
        R(6) = R(30);
        R(3) = 413;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        BL(0x80B4B3E8u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        NV_R(30, R(30) + 12);
        NV_R(28, R(28) + 1);
    }
}

/* 0x80B4B420: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 1928, + 1932 */
static void ebkja_4b420(GM_CTX) {
    I2_FN(0x80B4B420u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJA_RO_4858;
    LFS(1, R(4) + 128);
    LFS(0, R(4) + 184);
    { uint32_t ea_ = (R(4) + 192); FU(31) = ld64(base, ea_); }
    LFS(30, R(4) + 188);
    LFS(28, R(4) + 180);
    NV_R(31, 0x43300000u);
    FS(29, F(28) * F(0));
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    LFS(2, R(3) + 1932);
    FS(3, F(2) - F(1));
    LFS(2, R(3) + 1928);
    LFS(1, R(4) + 124);
    STFS(sp + 8, 2);
    STFS(sp + 12, 3);
    STFS(sp + 16, 1);
    for (;;) {
        R(0) = R(29) ^ 0x80000000u;
        LFS(0, R(28) + 1928);
        gm_set_u32(sp + 28, R(0));
        R(5) = sp + 8;
        FS(1, F(0) - F(30));
        R(3) = 300;
        gm_set_u32(sp + 24, R(31));
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(31));
        FS(0, F(28) * F(0));
        FS(0, F(1) + F(0));
        FS(0, F(29) + F(0));
        STFS(sp + 8, 0);
        BL(0x80B4B4ECu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(30) + 3448, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 7);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80B4B540: not read further (by use): calls fn_2_83750 */
static void ebkja_4b540(GM_CTX) {
    I2_FN(0x80B4B540u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80B70000u;
    R(4) = EBKJA_RO_4890;
    { uint32_t ea_ = (R(5) + 18712); FU(30) = ld64(base, ea_); }
    LFS(31, R(4) + 36);
    NV_R(30, R(3) + 24);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(27, 6);
    NV_R(31, 0x43300000u);
    for (;;) {
        R(3) = gm_u32(R(30) + 3448);
        R(4) = R(29);
        R(5) = R(28);
        BL(0x80B4B59Cu, hle_fn_2_83750);
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        { uint32_t a_ = R(27); R(27) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(27) < a_; }
        CR0(ctx, R(27));
        NV_R(28, R(28) ^ 0x1u);
        gm_set_u32(sp + 8, R(31));
        NV_R(30, R(30) - 4);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(30));
        FS(0, F(0) + F(31));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        NV_R(29, gm_u32(sp + 20));
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80B4B600: not read further (by use): calls ebkja_4b8c0, ebkja_4b720, search__7fBase_cFUi, getPlayer__9daPyMng_cFi, fn_2_A7340; fields + 96, + 1956, + 1968 */
static void ebkja_4b600(GM_CTX) {
    I2_FN(0x80B4B600u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBKJA_RO_4858);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1040);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4B634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = R(31) + 3156;
    BL(0x80B4B640u, hle_fn_4_2EE70);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80B4B64Cu, hle_fn_4_2ECD0);
    LFS(0, sp + 8);
    STFS(R(31) + 3132, 0);
    R(3) = gm_u32(R(31) + 1968);
    LFS(0, sp + 12);
    STFS(R(31) + 3136, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(0, sp + 16);
    STFS(R(31) + 3140, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(29, 0);
    } else {
        BL(0x80B4B67Cu, hle_search__7fBase_cFUi);
        NV_R(29, R(3));
    }
    R(3) = gm_u32(R(31) + 1956);
    BL(0x80B4B688u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4B6A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 48;
        R(0) = 0x43300000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(3));
        R(3) = R(30) + 56;
        R(4) = R(31) + 172;
        gm_set_u32(sp + 40, R(0));
        R(6) = 10;
        { uint32_t ea_ = (R(30) + 192); FU(1) = ld64(base, ea_); }
        R(5) = 20;
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        R(0) = 300;
        LFS(2, R(3) + 52);
        R(3) = R(29);
        FS(0, F(0) - F(1));
        gm_set_u32(sp + 20, R(4));
        R(4) = sp + 20;
        STFS(sp + 24, 2);
        st16(base, sp + 28, R(6));
        st16(base, sp + 30, R(5));
        st16(base, sp + 32, R(0));
        STFS(sp + 36, 0);
        BL(0x80B4B704u, hle_fn_2_A7340);
    }
}

/* 0x80B4B720: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, fn_80170980; fields + 0, + 4 */
static void ebkja_4b720(GM_CTX) {
    I2_FN(0x80B4B720u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 56;
    NV_R(31, EBKJA_RO_4858);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(4) + 1540;
    R(4) = 30;
    BL(0x80B4B758u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(29);
    R(3) = sp + 56;
    BL(0x80B4B764u, hle_fn_8016F130);
    LFS(0, sp + 56);
    R(3) = R(30) + 3144;
    LFS(1, sp + 72);
    LFS(2, sp + 88);
    STFS(sp + 44, 0);
    STFS(sp + 48, 1);
    STFS(sp + 52, 2);
    STFS(R(30) + 3144, 0);
    STFS(R(30) + 3148, 1);
    STFS(R(30) + 3152, 2);
    BL(0x80B4B790u, hle_fn_80170980);
    R(3) = R(31) + 56;
    LFS(0, R(30) + 3148);
    LFS(6, R(3) + 32);
    LFS(1, R(30) + 3144);
    FS(7, F(0) * F(6));
    LFS(0, R(29) + FB_PARAM);
    FS(8, F(1) * F(6));
    LFS(1, R(29) + 0);
    LFS(2, R(30) + 3152);
    FS(4, F(0) + F(7));
    FS(5, F(1) + F(8));
    LFS(3, R(31) + 204);
    STFS(R(29) + FB_PARAM, 4);
    FS(6, F(2) * F(6));
    LFS(2, R(31) + 208);
    STFS(R(29) + 0, 5);
    STFS(R(29) + FB_PROF_NAME, 3);
    LFS(0, R(30) + 3152);
    LFS(1, R(30) + 3148);
    FS(9, F(0) * F(2));
    LFS(0, R(30) + 3144);
    FS(1, F(1) * F(2));
    STFS(sp + 32, 8);
    FS(0, F(0) * F(2));
    FS(2, F(3) + F(9));
    FS(3, F(4) + F(1));
    STFS(sp + 36, 7);
    FS(4, F(5) + F(0));
    STFS(R(30) + 3160, 3);
    STFS(R(30) + 3156, 4);
    STFS(R(30) + 3164, 2);
    NV_R(31, gm_u32(sp + 124));
    NV_R(30, gm_u32(sp + 120));
    NV_R(29, gm_u32(sp + 116));
    STFS(sp + 40, 6);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 9);
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
}

/* 0x80B4B850: not read further (by use): calls ebkja_4b720, createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc */
static void ebkja_4b850(GM_CTX) {
    I2_FN(0x80B4B850u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80B4B870u, hle_fn_4_2ECD0);
    R(4) = R(31);
    R(6) = sp + 8;
    R(3) = 308;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x80B4B88Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1200;
        st16(base, (R(3) + 1812), R(0));
        R(3) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1968, R(3));
    }
}

/* 0x80B4B8C0: not read further (by use): calls search__7fBase_cFUi; fields + 1968 */
static void ebkja_4b8c0(GM_CTX) {
    I2_FN(0x80B4B8C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(3) = gm_u32(R(3) + 1968);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B4B8ECu, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 8);
        R(4) = sp + 8;
        LFS(1, R(31) + 4);
        LFS(2, R(31) + 0);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 296);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4B920u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B4B940: daEnBossKoopaJrA_c::initializeState_DemoSt (its StateID's, sinit) */
static void ebkja_initializeState_DemoSt(GM_CTX) {
    I2_FN(0x80B4B940u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJA_DATA_03BC;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B4B964u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B4B97Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3);
    R(4) = R(31) + 1604;
    BL(0x80B4B990u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_48E4);
    BL(0x80B4B9A0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80B4B9ACu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(0, F_M160);
    R(5) = D_8042C1A4;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    R(3) = R(31) + 1348;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(4) = 1251;
    R(5) = 0;
    STFS(R(31) + AC_POS_Z, 0);
    R(12) = gm_u32(R(31) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4B9ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B4BA10: daEnBossKoopaJrA_c::finalizeState_DemoSt (its StateID's, sinit) */
static void ebkja_finalizeState_DemoSt(GM_CTX) {
    return;
}

/* 0x80B4BA20: daEnBossKoopaJrA_c::executeState_DemoSt (its StateID's, sinit) */
static void ebkja_executeState_DemoSt(GM_CTX) {
    I2_FN(0x80B4BA20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBKJA_PROFILE);
    NV_R(29, EBKJA_RO_4858);
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B4BA60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x80B4BB30u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4BB38u, hle_doSpriteMovement);
            R(3) = R(31) + 492;
            BL(0x80B4BB40u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(29) + 124);
                STFS(R(31) + AC_SPEED_Y, 0);
            }
            R(0) = gm_u8(R(31) + 840);
            R(4) = D_8042C1A4;
            R(3) = R(31) + AC_ANGLE_Y;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 2560;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x80B4BB70u, hle_SmoothRotation__FPsss);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(30) + 104;
            BL(0x80B4BB84u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 20, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 20;
            R(6) = 1;
            BL(0x80B4BB9Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 212);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4BBACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 140);
            R(3) = R(31) + 1604;
            BL(0x80B4BBB8u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31);
            BL(0x80B4BBD0u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4BBD8u, hle_doSpriteMovement);
            R(3) = R(31) + 492;
            BL(0x80B4BBE0u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(29) + 124);
                STFS(R(31) + AC_SPEED_Y, 0);
            }
            R(3) = R(31) + 1604;
            BL(0x80B4BBF8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(30) + 112;
            BL(0x80B4BC0Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 16, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 16;
            R(6) = 1;
            BL(0x80B4BC24u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 212);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4BC34u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 140);
            R(3) = R(31) + 1604;
            BL(0x80B4BC40u, hle_setUpdateRate__Q23m3d6banm_cFf);
            NV_R(30, R(29) + 56);
            R(3) = R(31);
            LFS(0, R(30) + 16);
            STFS(R(31) + AC_SPEED_Y, 0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4BC60u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = sp + 52;
            BL(0x80B4BC6Cu, hle_fn_800A4270);
            LFS(1, sp + 52);
            LFS(0, R(30) + 28);
            LFS(3, R(29) + 124);
            FS(0, F(1) + F(0));
            LFS(2, R(29) + 140);
            STFS(sp + 52, 0);
            LFS(0, R(31) + AC_POS_Z);
            LFS(1, R(31) + AC_POS_Y);
            LFS(4, R(31) + AC_POS_X);
            STFS(R(31) + 3444, 3);
            LFS(5, R(31) + AC_SPEED_Y);
            STFS(sp + 40, 4);
            STFS(sp + 44, 1);
            STFS(sp + 48, 0);
            for (;;) {
                LFS(1, sp + 44);
                LFS(0, sp + 56);
                cr_fcmp(ctx, 0, F(1), F(0));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!((CR_BIT(ctx, 2)))) {
                    cr_fcmp(ctx, 0, F(5), F(3));
                    if (CR_BIT(ctx, 0)) break;
                }
                GM_LOOP();
                LFS(1, R(31) + AC_ACCEL_Y);
                LFS(0, R(31) + 3444);
                FS(5, F(5) + F(1));
                LFS(1, sp + 44);
                FS(0, F(0) + F(2));
                FS(1, F(1) + F(5));
                STFS(R(31) + 3444, 0);
                STFS(sp + 44, 1);
            }
            LFS(2, sp + 52);
            R(3) = R(31);
            LFS(1, R(31) + AC_POS_X);
            LFS(0, R(31) + 3444);
            FS(1, F(2) - F(1));
            FS(0, F(1) / F(0));
            STFS(R(31) + AC_SPEED_X, 0);
            BL(0x80B4BD08u, hle_fn_8009C810);
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1438;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4BD24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1253;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4BD40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(31);
            BL(0x80B4BD58u, hle_fn_8009C860);
            R(3) = R(31);
            BL(0x80B4BD60u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4BD68u, hle_doSpriteMovement);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4BD7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = sp + 28;
            BL(0x80B4BD88u, hle_fn_800A4270);
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, sp + 32);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            LFS(1, R(31) + AC_SPEED_Y);
            LFS(0, R(29) + 124);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(30) + 120;
            BL(0x80B4BDB4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x80B4BDCCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 212);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4BDDCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 140);
            R(3) = R(31) + 1604;
            BL(0x80B4BDE8u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(0, R(29) + 124);
            R(3) = R(31) + 1540;
            STFS(R(31) + AC_SPEED_X, 0);
            R(4) = 1;
            R(5) = 1;
            STFS(R(31) + AC_SPEED_Y, 0);
            LFS(0, sp + 28);
            STFS(R(31) + AC_POS_X, 0);
            LFS(0, sp + 32);
            STFS(R(31) + AC_POS_Y, 0);
            LFS(0, sp + 36);
            STFS(R(31) + AC_POS_Z, 0);
            BL(0x80B4BE1Cu, hle_fn_8016A0F0);
            R(0) = 1;
            gm_set_u32(R(31) + 1964, R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4BE38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_80357E1C;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4BE50u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4BE74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(3) + 1412;
            BL(0x80B4BE7Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1540;
            R(4) = 1;
            R(5) = 0;
            BL(0x80B4BE94u, hle_fn_8016A0F0);
            R(3) = R(31) + 1536;
            R(4) = R(30) + 128;
            BL(0x80B4BEA0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 8;
            R(6) = 1;
            BL(0x80B4BEB8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 124);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4BEC8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 140);
            R(3) = R(31) + 1604;
            BL(0x80B4BED4u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(1, R(29) + 212);
            R(3) = R(31) + 1604;
            BL(0x80B4BEE0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(0) = 1;
            R(3) = D_8042C1A4;
            gm_set_u8(R(31) + 840, (uint8_t)R(0));
            R(0) = (int16_t)ld16(base, (R(3) + 2));
            R(3) = R(31);
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
            R(4) = 0;
            BL(0x80B4BF04u, hle_fn_8009BFD0);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            R(3) = R(31) + 1604;
            BL(0x80B4BF1Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(5) = gm_u32(R(31) + 864);
                R(3) = R(31);
                R(0) = R(5) + 1;
                gm_set_u32(R(31) + 864, R(0));
                R(4) = EBKJA_SID_DEMOAWAKE;
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B4BF4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x80B4BAA0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B4BAA8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B4BAB0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 124);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B4BAC8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(31) + 1536;
    R(4) = R(30) + 92;
    BL(0x80B4BADCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 24;
    R(6) = 0;
    BL(0x80B4BAF4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 212);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1604;
    BL(0x80B4BB04u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 140);
    R(3) = R(31) + 1604;
    BL(0x80B4BB10u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(31) + 864);
    R(0) = 0;
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B4BF70: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebkja_setAnim_bf70(GM_CTX) {
    I2_FN(0x80B4BF70u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJA_DATA_03F8;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B4BF94u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B4BFACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3);
    R(4) = R(31) + 1604;
    BL(0x80B4BFC0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_48E4);
    BL(0x80B4BFD0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(31) + 1964, R(0));
}

/* 0x80B4BFF0: a tail call to fn_8009CC00 (no StateID or vtable here refers to it) (by use) */
static void ebkja_thunk_4bff0(GM_CTX) {
    hle_fn_8009CC00(ctx, base); return;
}

/* 0x80B4C000: not read further (by use): calls fn_8009BAD0; fields + 1540, + 1604 */
static void ebkja_4c000(GM_CTX) {
    I2_FN(0x80B4C000u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B4C028u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1604);
    R(3) = R(31) + 1604;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4C03Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B4C044u, hle_fn_8009BAD0);
}

/* 0x80B4C060: daEnBossKoopaJrA_c::initializeState_DemoEd (its StateID's, sinit) */
static void ebkja_initializeState_DemoEd(GM_CTX) {
    return;
}

/* 0x80B4C070: daEnBossKoopaJrA_c::finalizeState_DemoEd (its StateID's, sinit) */
static void ebkja_finalizeState_DemoEd(GM_CTX) {
    return;
}

/* 0x80B4C080: daEnBossKoopaJrA_c::executeState_DemoEd (its StateID's, sinit) */
static void ebkja_executeState_DemoEd(GM_CTX) {
    return;
}

/* 0x80B4C090: not read further (by use): calls fn_80166110, fn_8009BA50; fields + 256, + 258, + 3168 */
static void ebkja_4c090(GM_CTX) {
    I2_FN(0x80B4C090u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1660;
    BL(0x80B4C0B0u, fn_80166110);
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_4500);
    R(3) = R(31);
    STFS(R(31) + AC_POS_Z, 0);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x80B4C0D0u, hle_fn_8009BA50);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(3) = R(31) + 3168;
    R(12) = gm_u32(R(31) + 3168);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4C0ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B4C100: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkja_noop_4c100(GM_CTX) {
    return;
}

/* 0x80B4C110: a tail call to fn_8009D980 (no StateID or vtable here refers to it) (by use) */
static void ebkja_thunk_4c110(GM_CTX) {
    hle_fn_8009D980(ctx, base); return;
}

/* 0x80B4C120: not read further (by use): no calls */
static void ebkja_4c120(GM_CTX) {
    R(3) = 0;
}

/* 0x80B4C130: not read further (by use): no calls */
static void ebkja_4c130(GM_CTX) {
    R(3) = 0;
}

/* 0x80B4C140: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkja_noop_4c140(GM_CTX) {
    return;
}

/* 0x80B4C150: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkja_noop_4c150(GM_CTX) {
    return;
}

/* 0x80B4C160: not read further (by use): no calls */
static void ebkja_4c160(GM_CTX) {
    R(3) = 40;
}

/* 0x80B4C170: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkja_noop_4c170(GM_CTX) {
    return;
}

/* 0x80B4C180: not read further (by use): no calls */
static void ebkja_4c180(GM_CTX) {
    R(3) = D_802F04C0;
    R(3) = (int16_t)ld16(base, (R(3) + 2));
}

/* 0x80B4C190: not read further (by use): no calls */
static void ebkja_4c190(GM_CTX) {
    R(3) = 30;
}

/* 0x80B4C1A0: not read further (by use): no calls */
static void ebkja_4c1a0(GM_CTX) {
    R(5) = 0x80B70000u;
    R(4) = 0x80B70000u;
    LFS(1, F_1_4);
    LFS(0, F_0_7);
    STFS(R(3) + 0, 1);
    STFS(R(3) + FB_PARAM, 0);
    STFS(R(3) + FB_PROF_NAME, 1);
}

/* 0x80B4C1C0: not read further (by use): calls setFrameForEntry__Q23m3d8anmClrFfi; fields + 1700 */
static void ebkja_4c1c0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1700);
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0x80B70000u;
    R(3) = R(3) + 1660;
    LFS(1, F_0_48D4);
    R(4) = 0;
    hle_setFrameForEntry__Q23m3d8anmClrFfi(ctx, base); return;
}

/* 0x80B4C1E4: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkja_noop_4c1e4(GM_CTX) {
    return;
}

/* 0x80B4C1F0: not read further (by use): calls fn_80166280; fields + 1700 */
static void ebkja_4c1f0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1700);
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0;
    R(3) = R(3) + 1660;
    hle_fn_80166280(ctx, base); return;
}

/* 0x80B4C20C: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkja_noop_4c20c(GM_CTX) {
    return;
}

/* 0x80B4C210: not read further (by use): no calls */
static void ebkja_4c210(GM_CTX) {
    R(3) = 2048;
}

/* 0x80B4C220: not read further (by use): no calls; fields + 96, + 840 */
static void ebkja_4c220(GM_CTX) {
    I2_FN(0x80B4C220u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1028);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4C244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, gm_u32(sp + 12));
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (int16_t)R(0);
}

/* 0x80B4C280: not read further (by use): no calls */
static void ebkja_4c280(GM_CTX) {
    R(3) = 8192;
}

/* 0x80B4C290: not read further (by use): no calls */
static void ebkja_4c290(GM_CTX) {
    R(3) = 0;
}

/* 0x80B4C2A0: not read further (by use): no calls; fields + 1960 */
static void ebkja_4c2a0(GM_CTX) {
    R(3) = gm_u32(R(3) + 1960);
}

/* 0x80B4C2B0: not read further (by use): no calls */
static void ebkja_4c2b0(GM_CTX) {
    R(3) = EBKJA_RO_4890;
    LFS(1, R(3) + 4);
}

/* 0x80B4C2C0: not read further (by use): no calls; fields + 96 */
static void ebkja_4c2c0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_803578F4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B4C2E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebkja_sinit(GM_CTX) {
    I2_FN(0x80B4C2E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(27, EBKJA_PROFILE);
    R(3) = R(27) + 1408;
    NV_R(24, gm_u32(R(27) + 1408));
    R(6) = R(27) + 1420;
    R(5) = R(27) + 1432;
    R(12) = gm_u32(R(3) + 4);
    NV_R(26, EBKJA_BSS_C4F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(27) + 1552;
    R(10) = gm_u32(R(27) + 1420);
    R(3) = R(26) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1432);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(24));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80B4C364u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 16;
    NV_R(24, gm_u32(sp + 140));
    NV_R(28, EBKJA_DATA_0A40);
    R(12) = gm_u32(sp + 144);
    NV_R(29, 0x80B50000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(29) - 14768;
    R(10) = gm_u32(sp + 128);
    R(5) = R(26) + 0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(26) + 16, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4C3CCu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 1444;
    R(4) = R(27) + 1456;
    R(3) = R(27) + 1468;
    R(11) = gm_u32(R(27) + 1444);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(27) + 1588);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1456);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1468);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80B4C428u, hle_fn_4_2FCD0);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = R(26) + 76;
    BL(0x80B4C438u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 76;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    NV_R(30, EBKJA_DATA_0A0C);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x80B50000u);
    R(9) = gm_u32(sp + 96);
    R(4) = R(31) - 14672;
    R(8) = gm_u32(sp + 100);
    R(5) = R(26) + 64;
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 76, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B4C4A4u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 1480;
    R(6) = R(27) + 1492;
    R(5) = R(27) + 1504;
    NV_R(25, gm_u32(R(27) + 1480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1628;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 144;
    R(10) = gm_u32(R(27) + 1492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1504);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(25));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80B4C504u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 144;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(29) - 14768;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(26) + 144, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4C560u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 1516;
    R(4) = R(27) + 1528;
    R(3) = R(27) + 1540;
    R(11) = gm_u32(R(27) + 1516);
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, R(27) + 1664);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1528);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1540);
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
    BL(0x80B4C5BCu, hle_fn_4_2FCC0);
    NV_R(29, R(3));
    R(4) = R(28);
    R(3) = R(26) + 204;
    BL(0x80B4C5CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 204;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 14672;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 192;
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
    gm_set_u32(R(26) + 204, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B4C62Cu, __register_global_object_80B1CAC0);
    R(11) = sp + 192;
}

/* 0x80B4C710: not read further (by use): no calls */
static void ebkja_4c710(GM_CTX) {
    R(3) = D_80357AB4;
}

/* 0x80B4C720: not read further (by use): no calls */
static void ebkja_4c720(GM_CTX) {
    R(3) = D_803578B4;
}

/* 0x80B4CA10: the profile's build (EN_BOSS_KOOPA_JR_B): new daEnBossKoopaJrB_c, its constructor inlined (the vtable 0x80B80B0C) */
static void ebkjb_build(GM_CTX) {
    I2_FN(0x80B4CA10u);
    R(3) = 3448;
    BL(0x80B4CA24u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B4CA30u, hle_fn_4_30060);
    }
}

/* 0x80B4CA40: not read further (by use): calls testFlag__10daPlBase_cFi, collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics */
static void ebkjb_4ca40(GM_CTX) {
    I2_FN(0x80B4CA40u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(5) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(5);
        R(4) = 79;
        BL(0x80B4CA78u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80B4CA8Cu, hle_collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics);
}

/* 0x80B4CAB0: daEnBossKoopaJrB_c::daEnBossKoopaJrB_c (by use: the build's constructor, the vtable 0x80B80B0C) */
static void ebkjb_ctor(GM_CTX) {
    I2_FN(0x80B4CAB0u);
    NV_R(30, R(3));
    BL(0x80B4CACCu, hle_fn_8009AD30);
    NV_R(31, R(30) + 3132);
    R(3) = EBKJB_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(3) = R(31);
    BL(0x80B4CAE4u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(4) = EBKJB_DATA_0A9C;
    R(3) = EBKJB_DATA_7298;
    R(5) = EBKJB_DATA_0A84;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(30);
    gm_set_u32(R(30) + 1704, R(5));
    gm_set_u32(R(30) + 1708, R(4));
    gm_set_u32(R(30) + 1712, R(4));
    gm_set_u32(R(30) + 1716, R(0));
}

/* 0x80B4CB30: daEnBossKoopaJrB_c::dtor (vtable 0x80B80B0C + 0x48) */
static void ebkjb_dtor(GM_CTX) {
    I2_FN(0x80B4CB30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0xC3Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80B4CB68u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80B4CB74u, hle_fn_8009AF40);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80B4CB84u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80B4CBA0: not read further (by use): calls fn_8009B400, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, fn_8000D660, ebkjb_4cec0 ..; fields + 1916, + 1920 */
static void ebkjb_4cba0(GM_CTX) {
    I2_FN(0x80B4CBA0u);
    NV_R(30, EBKJB_RO_4968);
    NV_R(29, R(3));
    BL(0x80B4CBC8u, hle_fn_8009B400);
    R(4) = R(30) + 96;
    R(3) = R(29);
    LFS(0, R(4) + 4);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + AC_SCALE_X, 0);
    STFS(R(29) + AC_SCALE_Y, 0);
    STFS(R(29) + AC_SCALE_Z, 0);
    BL(0x80B4CBE8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(30) + 48;
    BL(0x80B4CBFCu, hle_ActivePhysics_InitWithStruct);
    NV_R(31, 0);
    gm_set_u8(R(29) + 486, (uint8_t)R(31));
    R(3) = R(29) + 328;
    BL(0x80B4CC0Cu, hle_ActivePhysics_AddToList);
    R(3) = R(29) + 1540;
    R(4) = 3;
    R(5) = 0;
    BL(0x80B4CC1Cu, hle_fn_8000D660);
    LFS(2, R(29) + 1920);
    R(3) = R(29);
    LFS(0, R(30) + 140);
    LFS(4, R(29) + 1916);
    FS(1, F(0) + F(2));
    LFS(3, R(30) + 136);
    LFS(0, R(30) + 144);
    FS(3, F(4) - F(3));
    STFS(R(29) + 1932, 1);
    STFS(R(29) + 1928, 3);
    STFS(R(29) + 1952, 2);
    STFS(R(29) + 3408, 0);
    BL(0x80B4CC50u, hle_fn_4_30470);
    R(3) = R(29);
    BL(0x80B4CC58u, hle_fn_4_30670);
    R(3) = R(29);
    BL(0x80B4CC60u, hle_fn_4_30730);
    R(5) = R(29) + 1928;
    R(3) = 310;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B4CC78u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(30) + 16;
    R(6) = R(30) + 0;
    R(7) = R(30) + 32;
    BL(0x80B4CC90u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    gm_set_u32(R(29) + 1964, R(31));
    R(3) = 1;
}

/* 0x80B4CCC0: daEnBossKoopaJrB_c::execute (vtable 0x80B80B0C + 0x20) */
static void ebkjb_execute(GM_CTX) {
    I2_FN(0x80B4CCC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1964);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4CCF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = sp + 8;
        BL(0x80B4CCFCu, hle_fn_800A4270);
        LFS(0, sp + 8);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, sp + 12);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS_Z, 0);
    }
    R(3) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4CD28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4CD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = EBKJB_SID_DIEFALL;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4CD5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4CD78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(3) + 3548);
            R(3) = R(31);
            BL(0x80B4CD84u, hle_fn_8009C8D0);
        }
    }
    R(3) = R(31);
    BL(0x80B4CD8Cu, hle_fn_8009B540);
}

/* 0x80B4CDA0: not read further (by use): no calls; fields + 1960 */
static void ebkjb_4cda0(GM_CTX) {
    R(3) = gm_u32(R(3) + 1960);
}

/* 0x80B4CDB0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_800A42B0, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb, fn_8009BEB0 ..; fields + 96, + 258, + 1964 (by use) */
static void ebkjb_calcModel_cdb0(GM_CTX) {
    I2_FN(0x80B4CDB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1964);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4CDE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = sp + 16;
        BL(0x80B4CDECu, hle_fn_800A42B0);
        LFS(0, sp + 16);
        R(3) = R(31) + 124;
        STFS(R(31) + 124, 0);
        R(4) = sp + 8;
        LFS(0, sp + 20);
        STFS(R(31) + 128, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 132, 0);
        LFS(0, sp + 28);
        STFS(R(31) + 136, 0);
        LFS(0, sp + 32);
        STFS(R(31) + 140, 0);
        LFS(0, sp + 36);
        STFS(R(31) + 144, 0);
        LFS(0, sp + 40);
        STFS(R(31) + 148, 0);
        LFS(0, sp + 44);
        STFS(R(31) + 152, 0);
        LFS(0, sp + 48);
        STFS(R(31) + 156, 0);
        LFS(0, sp + 52);
        STFS(R(31) + 160, 0);
        LFS(0, sp + 56);
        STFS(R(31) + 164, 0);
        LFS(0, sp + 60);
        STFS(R(31) + 168, 0);
        R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
        st16(base, sp + 8, R(0));
        BL(0x80B4CE60u, hle_applyRotationY__4mMtxFPs);
        R(3) = R(31) + 1540;
        R(4) = R(31) + 124;
        BL(0x80B4CE6Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1540;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x80B4CE78u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1540;
        R(4) = 0;
        BL(0x80B4CE84u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(3) = R(31);
        BL(0x80B4CE8Cu, hle_fn_8009BEB0);
    } else {
        BL(0x80B4CE94u, hle_fn_8009B5A0);
    }
}

/* 0x80B4CEB0: daEnBossKoopaJrB_c::doDelete (vtable 0x80B80B0C + 0x14) */
static void ebkjb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B4CEC0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc, getNumInGame__9daPyMng_cFv, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 96, + 1928, + 1932, + 1952, + 1960 */
static void ebkjb_4cec0(GM_CTX) {
    I2_FN(0x80B4CEC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, R(3));
    NV_R(29, EBKJB_RO_4968);
    LFS(2, R(3) + 1932);
    LFS(1, R(3) + 1928);
    R(4) = R(27);
    LFS(0, R(29) + 148);
    R(6) = sp + 20;
    STFS(sp + 20, 1);
    R(3) = 297;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 24, 2);
    R(8) = 0;
    STFS(sp + 28, 0);
    BL(0x80B4CF3Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    gm_set_u32(R(27) + 1960, R(3));
    gm_set_u32(R(3) + 1848, R(27));
    R(3) = R(27);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4CF58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4CF68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(27) + 1952);
    R(3) = gm_u32(R(27) + 1960);
    FS(0, F(0) + F(1));
    STFS(R(3) + 176, 0);
    BL(0x80B4CF7Cu, hle_getNumInGame__9daPyMng_cFv);
    R(0) = R(3) ^ 0x80000000u;
    NV_R(31, 0x43300000u);
    gm_set_u32(sp + 36, R(0));
    R(4) = R(29) + 96;
    { uint32_t ea_ = (R(29) + 160); FU(31) = ld64(base, ea_); }
    NV_R(30, R(3));
    gm_set_u32(sp + 32, R(31));
    NV_R(28, 0);
    LFS(3, R(29) + 152);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    LFS(2, R(4) + 20);
    FS(1, F(0) - F(31));
    LFS(0, R(29) + 144);
    FS(4, F(3) * F(2));
    LFS(28, R(29) + 156);
    LFS(2, R(27) + 1928);
    FS(3, F(0) + F(1));
    LFS(1, R(4) + 24);
    FS(0, F(4) * F(28));
    LFS(29, R(29) + 148);
    FS(30, F(4) / F(3));
    FS(1, F(2) + F(1));
    FS(27, F(1) - F(0));
    for (;;) {
        if (CMPS(R(28), R(30)) >= 0) break;
        GM_LOOP();
        LFS(1, R(27) + 1932);
        R(5) = sp + 8;
        LFS(0, R(27) + 1928);
        R(3) = 299;
        STFS(sp + 8, 0);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 12, 1);
        STFS(sp + 16, 29);
        BL(0x80B4D008u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        R(0) = R(28) + 1;
        gm_set_u32(sp + 32, R(31));
        R(0) = R(0) ^ 0x80000000u;
        NV_R(29, R(3));
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(31));
        FS(0, F(30) * F(0));
        FS(0, F(27) + F(0));
        STFS(R(3) + 172, 0);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4D040u; ppc_call_indirect(ctx, base, ctx->ctr); }
        FS(1, F(1) * F(28));
        LFS(0, R(27) + 1952);
        R(3) = R(29);
        FS(0, F(0) + F(1));
        STFS(R(29) + 176, 0);
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4D064u; ppc_call_indirect(ctx, base, ctx->ctr); }
        FS(1, F(1) * F(28));
        LFS(0, R(27) + 1952);
        NV_R(28, R(28) + 1);
        FS(0, F(0) + F(1));
        STFS(R(29) + 3748, 0);
    }
    R(11) = sp + 64;
}

/* 0x80B4D0C0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 1928, + 1932 */
static void ebkjb_4d0c0(GM_CTX) {
    I2_FN(0x80B4D0C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    R(5) = sp + 20;
    R(7) = 0;
    NV_R(31, 0x80B70000u);
    NV_R(30, 0x80B70000u);
    LFS(0, F_224);
    NV_R(29, R(3));
    LFS(1, R(3) + 1928);
    LFS(31, R(3) + 1932);
    R(3) = 390;
    FS(1, F(1) - F(0));
    LFS(0, F_M3500);
    STFS(sp + 24, 31);
    STFS(sp + 20, 1);
    STFS(sp + 28, 0);
    BL(0x80B4D124u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    LFS(1, R(29) + 1928);
    R(5) = sp + 8;
    LFS(2, R(30) + 18960);
    R(3) = 390;
    LFS(0, R(31) + 18964);
    R(4) = 1;
    FS(1, F(2) + F(1));
    STFS(sp + 12, 31);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    BL(0x80B4D158u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80B4D180: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 1928, + 1932 */
static void ebkjb_4d180(GM_CTX) {
    I2_FN(0x80B4D180u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJB_RO_4968;
    LFS(1, R(4) + 136);
    LFS(0, R(4) + 156);
    { uint32_t ea_ = (R(4) + 160); FU(31) = ld64(base, ea_); }
    LFS(30, R(4) + 168);
    LFS(28, R(4) + 180);
    NV_R(31, 0x43300000u);
    FS(29, F(28) * F(0));
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    LFS(2, R(3) + 1932);
    FS(3, F(2) - F(1));
    LFS(2, R(3) + 1928);
    LFS(1, R(4) + 176);
    STFS(sp + 8, 2);
    STFS(sp + 12, 3);
    STFS(sp + 16, 1);
    for (;;) {
        R(0) = R(29) ^ 0x80000000u;
        LFS(0, R(28) + 1928);
        gm_set_u32(sp + 28, R(0));
        R(5) = sp + 8;
        FS(1, F(0) - F(30));
        R(3) = 301;
        gm_set_u32(sp + 24, R(31));
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(31));
        FS(0, F(28) * F(0));
        FS(0, F(1) + F(0));
        FS(0, F(29) + F(0));
        STFS(sp + 8, 0);
        BL(0x80B4D24Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(30) + 3412, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 7);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80B4D2A0: not read further (by use): calls fn_2_83750 */
static void ebkjb_4d2a0(GM_CTX) {
    I2_FN(0x80B4D2A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80B70000u;
    R(4) = EBKJB_RO_49C8;
    { uint32_t ea_ = (R(5) + 18952); FU(30) = ld64(base, ea_); }
    LFS(31, R(4) + 36);
    NV_R(30, R(3) + 24);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(27, 6);
    NV_R(31, 0x43300000u);
    for (;;) {
        R(3) = gm_u32(R(30) + 3412);
        R(4) = R(29);
        R(5) = R(28);
        BL(0x80B4D2FCu, hle_fn_2_83750);
        R(0) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        { uint32_t a_ = R(27); R(27) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(27) < a_; }
        CR0(ctx, R(27));
        NV_R(28, R(28) ^ 0x1u);
        gm_set_u32(sp + 8, R(31));
        NV_R(30, R(30) - 4);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(30));
        FS(0, F(0) + F(31));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        NV_R(29, gm_u32(sp + 20));
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80B4D360: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void ebkjb_4d360(GM_CTX) {
    I2_FN(0x80B4D360u);
    R(3) = 390;
    R(4) = 0;
    BL(0x80B4D384u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(29, R(3));
    NV_R(30, 0x80350000u);
    NV_R(31, 0x809A0000u);
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4D3A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) + 31732;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4D3BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(31) - 12168;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4D3DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = R(29);
        R(3) = 390;
        BL(0x80B4D3E8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(29, R(3));
    }
}

/* 0x80B4D410: not read further (by use): calls fn_8009BE40, search__7fBase_cF6ActorsP7fBase_c, fn_2_100140 */
static void ebkjb_4d410(GM_CTX) {
    I2_FN(0x80B4D410u);
    BL(0x80B4D424u, hle_fn_8009BE40);
    R(3) = 390;
    R(4) = 0;
    BL(0x80B4D430u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80B4D440u, hle_fn_2_100140);
        R(4) = R(31);
        R(3) = 390;
        BL(0x80B4D44Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(31, R(3));
    }
}

/* 0x80B4D470: not read further (by use): calls fn_8009BEE0, hle_fn_800CEA20, fn_8009BF20; fields + 96, + 1528 */
static void ebkjb_4d470(GM_CTX) {
    I2_FN(0x80B4D470u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1528);
    R(3) = gm_u32(R(4) + 4);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFAu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(4) + 4, R(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(4);
        R(4) = 6;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4D4B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(31) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) > 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4D4D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4D4E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80B70000u;
        R(0) = gm_u32(R(3) + 3536);
        LFS(1, F_0_4A18);
        R(3) = R(31);
        R(4) = R(0) & 0xFFu;
        BL(0x80B4D500u, hle_fn_8009BEE0);
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 816);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4D518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4D52Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(3) + 3536);
    R(4) = (int8_t)R(0);
    CR0(ctx, R(4));
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(4), 4) < 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24656);
            BL(0x80B4D54Cu, hle_fn_800CEA20);
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4D560u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    R(0) = gm_u32(R(3) + 3536);
    LFS(1, F_0_4A18);
    R(3) = R(31);
    R(4) = R(0) & 0xFFu;
    BL(0x80B4D578u, hle_fn_8009BF20);
}

/* 0x80B4D590: daEnBossKoopaJrB_c::initializeState_DemoSt (its StateID's, sinit) */
static void ebkjb_initializeState_DemoSt(GM_CTX) {
    I2_FN(0x80B4D590u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJB_DATA_0AA8;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B4D5B4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B4D5CCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3_4A20);
    R(4) = R(31) + 1604;
    BL(0x80B4D5E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_49F8);
    BL(0x80B4D5F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80B4D5FCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(0, F_M160);
    R(5) = D_8042C1A4;
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    R(3) = R(31) + 1348;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(4) = 1251;
    R(5) = 0;
    STFS(R(31) + AC_POS_Z, 0);
    R(12) = gm_u32(R(31) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4D63Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B4D660: daEnBossKoopaJrB_c::finalizeState_DemoSt (its StateID's, sinit) */
static void ebkjb_finalizeState_DemoSt(GM_CTX) {
    return;
}

/* 0x80B4D670: daEnBossKoopaJrB_c::executeState_DemoSt (its StateID's, sinit) */
static void ebkjb_executeState_DemoSt(GM_CTX) {
    I2_FN(0x80B4D670u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBKJB_PROFILE);
    NV_R(29, EBKJB_RO_4968);
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B4D6B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x80B4D780u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4D788u, hle_doSpriteMovement);
            R(3) = R(31) + 492;
            BL(0x80B4D790u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(29) + 176);
                STFS(R(31) + AC_SPEED_Y, 0);
            }
            R(0) = gm_u8(R(31) + 840);
            R(4) = D_8042C1A4;
            R(3) = R(31) + AC_ANGLE_Y;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 2560;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x80B4D7C0u, hle_SmoothRotation__FPsss);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(30) + 64;
            BL(0x80B4D7D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 20, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 20;
            R(6) = 1;
            BL(0x80B4D7ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 184);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4D7FCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 144);
            R(3) = R(31) + 1604;
            BL(0x80B4D808u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31);
            BL(0x80B4D820u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4D828u, hle_doSpriteMovement);
            R(3) = R(31) + 492;
            BL(0x80B4D830u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(29) + 176);
                STFS(R(31) + AC_SPEED_Y, 0);
            }
            R(3) = R(31) + 1604;
            BL(0x80B4D848u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(30) + 72;
            BL(0x80B4D85Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 16, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 16;
            R(6) = 1;
            BL(0x80B4D874u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 184);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4D884u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 144);
            R(3) = R(31) + 1604;
            BL(0x80B4D890u, hle_setUpdateRate__Q23m3d6banm_cFf);
            NV_R(30, R(29) + 96);
            R(3) = R(31);
            LFS(0, R(30) + 16);
            STFS(R(31) + AC_SPEED_Y, 0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4D8B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = sp + 52;
            BL(0x80B4D8BCu, hle_fn_800A4270);
            LFS(1, sp + 52);
            LFS(0, R(30) + 32);
            LFS(3, R(29) + 176);
            FS(0, F(1) + F(0));
            LFS(2, R(29) + 144);
            STFS(sp + 52, 0);
            LFS(0, R(31) + AC_POS_Z);
            LFS(1, R(31) + AC_POS_Y);
            LFS(4, R(31) + AC_POS_X);
            STFS(R(31) + 3408, 3);
            LFS(5, R(31) + AC_SPEED_Y);
            STFS(sp + 40, 4);
            STFS(sp + 44, 1);
            STFS(sp + 48, 0);
            for (;;) {
                LFS(1, sp + 44);
                LFS(0, sp + 56);
                cr_fcmp(ctx, 0, F(1), F(0));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!((CR_BIT(ctx, 2)))) {
                    cr_fcmp(ctx, 0, F(5), F(3));
                    if (CR_BIT(ctx, 0)) break;
                }
                GM_LOOP();
                LFS(1, R(31) + AC_ACCEL_Y);
                LFS(0, R(31) + 3408);
                FS(5, F(5) + F(1));
                LFS(1, sp + 44);
                FS(0, F(0) + F(2));
                FS(1, F(1) + F(5));
                STFS(R(31) + 3408, 0);
                STFS(sp + 44, 1);
            }
            LFS(2, sp + 52);
            R(3) = R(31);
            LFS(1, R(31) + AC_POS_X);
            LFS(0, R(31) + 3408);
            FS(1, F(2) - F(1));
            FS(0, F(1) / F(0));
            STFS(R(31) + AC_SPEED_X, 0);
            BL(0x80B4D958u, hle_fn_8009C810);
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1438;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4D974u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1253;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4D990u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(31);
            BL(0x80B4D9A8u, hle_fn_8009C860);
            R(3) = R(31);
            BL(0x80B4D9B0u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4D9B8u, hle_doSpriteMovement);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4D9CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = sp + 28;
            BL(0x80B4D9D8u, hle_fn_800A4270);
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, sp + 32);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            LFS(1, R(31) + AC_SPEED_Y);
            LFS(0, R(29) + 176);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(30) + 80;
            BL(0x80B4DA04u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x80B4DA1Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 184);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4DA2Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 144);
            R(3) = R(31) + 1604;
            BL(0x80B4DA38u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(0, R(29) + 176);
            R(3) = R(31) + 1540;
            STFS(R(31) + AC_SPEED_X, 0);
            R(4) = 1;
            R(5) = 1;
            STFS(R(31) + AC_SPEED_Y, 0);
            LFS(0, sp + 28);
            STFS(R(31) + AC_POS_X, 0);
            LFS(0, sp + 32);
            STFS(R(31) + AC_POS_Y, 0);
            LFS(0, sp + 36);
            STFS(R(31) + AC_POS_Z, 0);
            BL(0x80B4DA6Cu, hle_fn_8016A0F0);
            R(0) = 1;
            gm_set_u32(R(31) + 1964, R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4DA88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_80357E1C;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4DAA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4DAC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(3) + 1412;
            BL(0x80B4DACCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1540;
            R(4) = 1;
            R(5) = 0;
            BL(0x80B4DAE4u, hle_fn_8016A0F0);
            R(3) = R(31) + 1536;
            R(4) = R(30) + 88;
            BL(0x80B4DAF0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 8;
            R(6) = 1;
            BL(0x80B4DB08u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) + 176);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4DB18u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(29) + 144);
            R(3) = R(31) + 1604;
            BL(0x80B4DB24u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(1, R(29) + 184);
            R(3) = R(31) + 1604;
            BL(0x80B4DB30u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(0) = 1;
            R(3) = D_8042C1A4;
            gm_set_u8(R(31) + 840, (uint8_t)R(0));
            R(0) = (int16_t)ld16(base, (R(3) + 2));
            R(3) = R(31) + 1540;
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
            R(4) = 5;
            R(5) = 0;
            BL(0x80B4DB58u, hle_fn_8000D660);
            R(3) = R(31) + 1540;
            R(4) = 8;
            R(5) = 0;
            BL(0x80B4DB68u, hle_fn_8000D660);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            R(3) = R(31) + 1604;
            BL(0x80B4DB80u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31) + 1540;
                R(4) = 5;
                R(5) = 1;
                BL(0x80B4DB98u, hle_fn_8000D660);
                R(3) = R(31) + 1540;
                R(4) = 8;
                R(5) = 1;
                BL(0x80B4DBA8u, hle_fn_8000D660);
                R(5) = gm_u32(R(31) + 864);
                R(3) = R(31);
                R(0) = R(5) + 1;
                gm_set_u32(R(31) + 864, R(0));
                R(4) = EBKJB_SID_DEMOAWAKE;
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B4DBD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x80B4D6F0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B4D6F8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B4D700u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 176);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B4D718u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(31) + 1536;
    R(4) = R(30) + 56;
    BL(0x80B4D72Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 24;
    R(6) = 0;
    BL(0x80B4D744u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 184);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1604;
    BL(0x80B4D754u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 144);
    R(3) = R(31) + 1604;
    BL(0x80B4D760u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(31) + 864);
    R(0) = 0;
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B4DBF0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, search__7fBase_cF6ActorsP7fBase_c, cvtSndObjctPos__6dAudioFRC7mVec3_c .. (by use) */
static void ebkjb_setAnim_dbf0(GM_CTX) {
    I2_FN(0x80B4DBF0u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJB_DATA_0AE0;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B4DC1Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B4DC34u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(29) + 1540;
    LFS(1, F_3_4A20);
    R(4) = R(29) + 1604;
    BL(0x80B4DC48u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(29) + 1604;
    LFS(1, F_1_49F8);
    BL(0x80B4DC58u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 390;
    R(4) = 0;
    BL(0x80B4DC64u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(30, R(3));
    NV_R(31, 0x809A0000u);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31) - 12296;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4DC88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(30);
        R(3) = 390;
        BL(0x80B4DC94u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(30, R(3));
    }
    R(3) = sp + 16;
    R(4) = R(29) + 1928;
    BL(0x80B4DCACu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(29) + 1348;
    R(5) = sp + 16;
    R(4) = 1441;
    R(6) = 0;
    BL(0x80B4DCC0u, hle_startSound__11SndObjctEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = 1;
    gm_set_u32(R(29) + 1964, R(0));
}

/* 0x80B4DCF0: a tail call to fn_8009CC00 (no StateID or vtable here refers to it) (by use) */
static void ebkjb_thunk_4dcf0(GM_CTX) {
    hle_fn_8009CC00(ctx, base); return;
}

/* 0x80B4DD00: not read further (by use): calls fn_8009BAD0; fields + 1540, + 1604 */
static void ebkjb_4dd00(GM_CTX) {
    I2_FN(0x80B4DD00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B4DD28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1604);
    R(3) = R(31) + 1604;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4DD3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B4DD44u, hle_fn_8009BAD0);
}

/* 0x80B4DD60: daEnBossKoopaJrB_c::initializeState_DemoEd (its StateID's, sinit) */
static void ebkjb_initializeState_DemoEd(GM_CTX) {
    return;
}

/* 0x80B4DD70: daEnBossKoopaJrB_c::finalizeState_DemoEd (its StateID's, sinit) */
static void ebkjb_finalizeState_DemoEd(GM_CTX) {
    return;
}

/* 0x80B4DD80: daEnBossKoopaJrB_c::executeState_DemoEd (its StateID's, sinit) */
static void ebkjb_executeState_DemoEd(GM_CTX) {
    return;
}

/* 0x80B4DD90: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_8009BA50 (by use) */
static void ebkjb_setAnim_dd90(GM_CTX) {
    I2_FN(0x80B4DD90u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJB_DATA_0AEC;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B4DDB4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B4DDCCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3_4A20);
    R(4) = R(31) + 1604;
    BL(0x80B4DDE0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_49F8);
    BL(0x80B4DDF0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    BL(0x80B4DDF8u, hle_fn_8009BA50);
}

/* 0x80B4DE10: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkjb_noop_4de10(GM_CTX) {
    return;
}

/* 0x80B4DE20: not read further (by use): calls fn_8009B980; fields + 96, + 1540 */
static void ebkjb_4de20(GM_CTX) {
    I2_FN(0x80B4DE20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B4DE48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1036);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4DE5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80B4DE6Cu, hle_fn_8009B980);
}

/* 0x80B4DE80: daEnBossKoopaJrB_c::initializeState_NeedleHitRot (its StateID's, sinit) */
static void ebkjb_initializeState_NeedleHitRot(GM_CTX) {
    I2_FN(0x80B4DE80u);
    NV_R(31, R(3));
    BL(0x80B4DE98u, hle_fn_8009CC20);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1048);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4DEACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_SCALE_X, 1);
    R(3) = R(31);
    STFS(R(31) + AC_SCALE_Y, 1);
    STFS(R(31) + AC_SCALE_Z, 1);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1060);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4DECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80B70000u;
    R(3) = gm_u32(R(31) + 1528);
    LFS(0, F_0_4A18);
    STFS(R(31) + 1904, 0);
    STFS(R(31) + 1908, 0);
    STFS(R(31) + 1912, 0);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) <= 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1454;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4DF0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1453;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4DF2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 3132);
    R(3) = R(31) + 3132;
    R(6) = R(31) + AC_POS_X;
    R(12) = gm_u32(R(12) + 160);
    R(4) = EBKJB_DATA_0AF8;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4DF58u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B4DF70: not read further (by use): no calls */
static void ebkjb_4df70(GM_CTX) {
    R(3) = EBKJB_RO_49C8;
    LFS(1, R(3) + 4);
}

/* 0x80B4DF80: daEnBossKoopaJrB_c::finalizeState_NeedleHitRot (its StateID's, sinit) */
static void ebkjb_finalizeState_NeedleHitRot(GM_CTX) {
    hle_fn_8009CEC0(ctx, base); return;
}

/* 0x80B4DF90: daEnBossKoopaJrB_c::executeState_NeedleHitRot (its StateID's, sinit) */
static void ebkjb_executeState_NeedleHitRot(GM_CTX) {
    I2_FN(0x80B4DF90u);
    NV_R(31, R(3));
    BL(0x80B4DFA8u, hle_fn_8009CED0);
    R(12) = gm_u32(R(31) + 3132);
    R(3) = R(31) + 3132;
    R(4) = R(31) + AC_POS_X;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4DFC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B4DFE0: daEnBossKoopaJrB_c::initializeState_NeedleHitRotDamp (its StateID's, sinit) */
static void ebkjb_initializeState_NeedleHitRotDamp(GM_CTX) {
    hle_fn_8009D010(ctx, base); return;
}

/* 0x80B4DFF0: daEnBossKoopaJrB_c::finalizeState_NeedleHitRotDamp (its StateID's, sinit) */
static void ebkjb_finalizeState_NeedleHitRotDamp(GM_CTX) {
    I2_FN(0x80B4DFF0u);
    NV_R(31, R(3));
    BL(0x80B4E008u, hle_fn_8009D090);
    R(12) = gm_u32(R(31) + 3132);
    R(3) = R(31) + 3132;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4E01Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B4E030: daEnBossKoopaJrB_c::executeState_NeedleHitRotDamp (its StateID's, sinit) */
static void ebkjb_executeState_NeedleHitRotDamp(GM_CTX) {
    I2_FN(0x80B4E030u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B4E058u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4E06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 3132);
    R(3) = R(31) + 3132;
    R(4) = R(31) + AC_POS_X;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4E08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBKJB_SID_NEEDLEHITROTEND;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B4E138u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(31) + 1604;
    BL(0x80B4E0ACu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = gm_u32(R(31) + 1960);
    BL(0x80B4E0BCu, hle_fn_800A47B0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1455;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4E0D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B4E0E4u, hle_fn_8009BFE0);
    R(3) = gm_u32(R(31) + 864);
    R(4) = EBKJB_RO_49C8;
    LFS(0, R(4) + 28);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    st16(base, (R(31) + 1280), R(0));
}

/* 0x80B4E150: daEnBossKoopaJrB_c::initializeState_NeedleHitRotEnd (its StateID's, sinit) */
static void ebkjb_initializeState_NeedleHitRotEnd(GM_CTX) {
    hle_fn_8009D190(ctx, base); return;
}

/* 0x80B4E160: daEnBossKoopaJrB_c::finalizeState_NeedleHitRotEnd (its StateID's, sinit) */
static void ebkjb_finalizeState_NeedleHitRotEnd(GM_CTX) {
    hle_fn_8009D220(ctx, base); return;
}

/* 0x80B4E170: daEnBossKoopaJrB_c::executeState_NeedleHitRotEnd (its StateID's, sinit) */
static void ebkjb_executeState_NeedleHitRotEnd(GM_CTX) {
    hle_fn_8009D230(ctx, base); return;
}

/* 0x80B4E180: not read further (by use): calls fn_80166110, fn_8009BA50; fields + 256, + 258, + 3132 */
static void ebkjb_4e180(GM_CTX) {
    I2_FN(0x80B4E180u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1660;
    BL(0x80B4E1A0u, fn_80166110);
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_4500_4A24);
    R(3) = R(31);
    STFS(R(31) + AC_POS_Z, 0);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x80B4E1C0u, hle_fn_8009BA50);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(3) = R(31) + 3132;
    R(12) = gm_u32(R(31) + 3132);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4E1DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B4E1F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkjb_noop_4e1f0(GM_CTX) {
    return;
}

/* 0x80B4E200: not read further (by use): calls fn_8009D980, ebkjb_4d360; fields + 176, + 1952 */
static void ebkjb_4e200(GM_CTX) {
    I2_FN(0x80B4E200u);
    NV_R(31, R(3));
    BL(0x80B4E218u, hle_fn_8009D980);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1952);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(31);
        BL(0x80B4E230u, hle_fn_4_30910);
    }
}

/* 0x80B4E250: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkjb_noop_4e250(GM_CTX) {
    return;
}

/* 0x80B4E260: not read further (by use): no calls */
static void ebkjb_4e260(GM_CTX) {
    R(3) = 0;
}

/* 0x80B4E270: not read further (by use): no calls; fields + 96 */
static void ebkjb_4e270(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_803578F4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B4E290: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebkjb_sinit(GM_CTX) {
    I2_FN(0x80B4E290u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    NV_R(27, EBKJB_PROFILE);
    R(3) = R(27) + 1400;
    NV_R(24, gm_u32(R(27) + 1400));
    R(6) = R(27) + 1412;
    R(5) = R(27) + 1424;
    R(12) = gm_u32(R(3) + 4);
    NV_R(26, EBKJB_BSS_C630);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(27) + 1688;
    R(10) = gm_u32(R(27) + 1412);
    R(3) = R(26) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1424);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(24));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80B4E314u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 16;
    NV_R(24, gm_u32(sp + 284));
    NV_R(28, EBKJB_DATA_1284);
    R(12) = gm_u32(sp + 288);
    NV_R(29, 0x80B50000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(29) - 5904;
    R(10) = gm_u32(sp + 272);
    R(5) = R(26) + 0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(26) + 16, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4E37Cu, __register_global_object_80B1CAC0);
    R(5) = R(27) + 1436;
    R(4) = R(27) + 1448;
    R(3) = R(27) + 1460;
    R(11) = gm_u32(R(27) + 1436);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(27) + 1724);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1448);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1460);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 224, R(11));
    gm_set_u32(sp + 228, R(10));
    gm_set_u32(sp + 232, R(9));
    gm_set_u32(sp + 236, R(8));
    gm_set_u32(sp + 240, R(7));
    gm_set_u32(sp + 244, R(6));
    gm_set_u32(sp + 248, R(5));
    gm_set_u32(sp + 252, R(4));
    gm_set_u32(sp + 256, R(0));
    BL(0x80B4E3D8u, hle_fn_4_31F70);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = R(26) + 76;
    BL(0x80B4E3E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 76;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(11) = gm_u32(sp + 256);
    NV_R(30, EBKJB_DATA_1250);
    R(10) = gm_u32(sp + 236);
    NV_R(31, 0x80B50000u);
    R(9) = gm_u32(sp + 240);
    R(4) = R(31) - 5808;
    R(8) = gm_u32(sp + 244);
    R(5) = R(26) + 64;
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 76, R(30));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x80B4E454u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 1472;
    R(6) = R(27) + 1484;
    R(5) = R(27) + 1496;
    NV_R(25, gm_u32(R(27) + 1472));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1764;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 144;
    R(10) = gm_u32(R(27) + 1484);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1496);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(25));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80B4E4B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 144;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(29) - 5904;
    R(11) = gm_u32(sp + 220);
    R(5) = R(26) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(26) + 144, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4E510u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 1508;
    R(6) = R(27) + 1520;
    R(5) = R(27) + 1532;
    NV_R(25, gm_u32(R(27) + 1508));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1800;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 208;
    R(10) = gm_u32(R(27) + 1520);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1532);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(25));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80B4E570u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 208;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(29) - 5904;
    R(11) = gm_u32(sp + 184);
    R(5) = R(26) + 192;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(26) + 208, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4E5CCu, __register_global_object_80B1CAC0);
    R(3) = R(27) + 1544;
    R(6) = R(27) + 1556;
    R(5) = R(27) + 1568;
    NV_R(25, gm_u32(R(27) + 1544));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1836;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 272;
    R(10) = gm_u32(R(27) + 1556);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1568);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(25));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80B4E62Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 272;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(29) - 5904;
    R(11) = gm_u32(sp + 148);
    R(5) = R(26) + 256;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(26) + 272, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4E688u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 1580;
    R(6) = R(27) + 1592;
    R(5) = R(27) + 1604;
    NV_R(25, gm_u32(R(27) + 1580));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1880;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 336;
    R(10) = gm_u32(R(27) + 1592);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1604);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(25));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80B4E6E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 336;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(29) - 5904;
    R(11) = gm_u32(sp + 112);
    R(5) = R(26) + 320;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(26) + 336, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4E744u, __register_global_object_80B1CAC0);
    R(3) = R(27) + 1616;
    R(6) = R(27) + 1628;
    R(5) = R(27) + 1640;
    NV_R(25, gm_u32(R(27) + 1616));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1928;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 400;
    R(10) = gm_u32(R(27) + 1628);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1640);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(25));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80B4E7A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 400;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(29) - 5904;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 384;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(26) + 400, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B4E800u, __register_global_object_80B1CAC0);
    R(5) = R(27) + 1652;
    R(4) = R(27) + 1664;
    R(3) = R(27) + 1676;
    R(11) = gm_u32(R(27) + 1652);
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, R(27) + 1972);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1664);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1676);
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
    BL(0x80B4E85Cu, hle_fn_4_31F60);
    NV_R(29, R(3));
    R(4) = R(28);
    R(3) = R(26) + 460;
    BL(0x80B4E86Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 460;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 5808;
    R(11) = gm_u32(sp + 40);
    R(5) = R(26) + 448;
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
    gm_set_u32(R(26) + 460, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B4E8CCu, __register_global_object_80B1CAC0);
    R(11) = sp + 336;
}

/* 0x80B4E9B0: not read further (by use): no calls */
static void ebkjb_4e9b0(GM_CTX) {
    R(3) = D_80357AB4;
}

/* 0x80B4E9C0: not read further (by use): no calls */
static void ebkjb_4e9c0(GM_CTX) {
    R(3) = D_803578B4;
}

/* 0x80B4ECB0: the profile's build (EN_BOSS_KOOPA_JR_C): new daEnBossKoopaJrC_c, its constructor inlined (the vtable 0x80B813B8) */
static void ebkjc_build(GM_CTX) {
    I2_FN(0x80B4ECB0u);
    R(3) = 3256;
    BL(0x80B4ECC4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80B4ECD0u, hle_fn_4_32290);
    }
}

/* 0x80B4ECE0: daEnBossKoopaJrC_c::daEnBossKoopaJrC_c (by use: the build's constructor, the vtable 0x80B813B8) */
static void ebkjc_ctor(GM_CTX) {
    I2_FN(0x80B4ECE0u);
    NV_R(31, R(3));
    BL(0x80B4ECF8u, hle_fn_8009AD30);
    R(3) = R(31);
    R(4) = EBKJC_DATA_12DC;
    R(6) = EBKJC_VTABLE;
    R(5) = EBKJC_DATA_12C4;
    gm_set_u32(R(31) + FB_VTABLE, R(6));
    gm_set_u32(R(31) + 1704, R(5));
    gm_set_u32(R(31) + 1708, R(4));
    gm_set_u32(R(31) + 1712, R(4));
    gm_set_u32(R(31) + 1716, R(4));
}

/* 0x80B4ED40: daEnBossKoopaJrC_c::dtor (vtable 0x80B813B8 + 0x48) */
static void ebkjc_dtor(GM_CTX) {
    I2_FN(0x80B4ED40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80B4ED6Cu, hle_fn_8009AF40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80B4ED7Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80B4EDA0: not read further (by use): calls fn_8009B400, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, ebkjc_thunk_50050, fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, ActivePhysics_InitWithStruct ..; fields + 172, + 258, + 840, + 911, + 1916, + 1920, + 1924, + 1928 */
static void ebkjc_4eda0(GM_CTX) {
    I2_FN(0x80B4EDA0u);
    gptr sp = gm_frame_sp;
    NV_R(30, EBKJC_RO_4A80);
    NV_R(29, R(3));
    BL(0x80B4EDC8u, hle_fn_8009B400);
    NV_R(31, R(30) + 92);
    LFS(0, R(30) + 184);
    LFS(1, R(31) + 4);
    R(3) = R(29);
    STFS(R(29) + 3224, 0);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + 3220, 0);
    STFS(R(29) + 3216, 0);
    STFS(R(29) + 3236, 0);
    STFS(R(29) + 3232, 0);
    STFS(R(29) + 3228, 0);
    STFS(R(29) + 3248, 0);
    STFS(R(29) + 3244, 0);
    STFS(R(29) + 3240, 0);
    STFS(R(29) + AC_SCALE_X, 1);
    STFS(R(29) + AC_SCALE_Y, 1);
    STFS(R(29) + AC_SCALE_Z, 1);
    BL(0x80B4EE10u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, R(30) + 192);
    R(4) = 0x80430000u;
    LFS(0, R(31) + 12);
    LFS(5, R(29) + 1916);
    FS(1, F(1) * F(0));
    LFS(0, R(29) + AC_POS_X);
    LFS(4, R(29) + 1920);
    LFS(2, R(30) + 188);
    FS(1, F(0) + F(1));
    LFS(3, R(29) + 1924);
    FS(2, F(4) + F(2));
    LFS(0, F_M160);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(29);
    STFS(R(29) + 1928, 5);
    STFS(R(29) + 1936, 3);
    STFS(R(29) + 1932, 2);
    STFS(R(29) + AC_POS_X, 1);
    STFS(R(29) + AC_POS_Z, 0);
    BL(0x80B4EE60u, hle_fn_4_33600);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(30) + 192);
        LFS(1, R(31) + 16);
        LFS(0, R(29) + AC_POS_X);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(29) + AC_POS_X, 0);
    }
    R(0) = gm_u8(R(29) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(29) + 1540;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    BL(0x80B4EEA0u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = EBKJC_DATA_12E8;
    BL(0x80B4EEB4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 20);
        R(0) = R(0) & 0xFFFFFEFFu;
        gm_set_u32(R(3) + 20, R(0));
    }
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(30) + 48;
    BL(0x80B4EED8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x80B4EEE0u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(30) + 16;
    R(6) = R(30) + 0;
    R(7) = R(30) + 32;
    BL(0x80B4EEF8u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(3) = R(29);
    BL(0x80B4EF00u, hle_fn_4_32570);
    R(5) = gm_u8(R(29) + 911);
    R(3) = R(29) + AC_POS_X;
    R(4) = R(29) + 1952;
    R(6) = 1;
    R(7) = -1;
    BL(0x80B4EF18u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    LFS(0, R(29) + 1952);
    R(3) = R(29);
    STFS(R(29) + AC_POS_Y, 0);
    BL(0x80B4EF28u, hle_fn_4_32590);
    R(5) = R(29) + 1928;
    R(3) = 310;
    R(4) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B4EF40u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(5) = R(30) + 92;
    LFS(6, R(29) + 1952);
    LFS(3, R(30) + 192);
    R(0) = 0;
    LFS(2, R(5) + 28);
    R(4) = 0x80430000u;
    LFS(0, R(5) + 32);
    R(3) = 1;
    LFS(1, R(5) + 36);
    FS(5, F(3) * F(2));
    LFS(4, R(29) + 1928);
    FS(0, F(3) * F(0));
    FS(2, F(3) * F(1));
    LFS(1, R(29) + 1932);
    LFS(3, F_M160);
    FS(5, F(4) + F(5));
    STFS(R(29) + 3196, 6);
    FS(1, F(1) + F(2));
    FS(0, F(4) + F(0));
    STFS(R(29) + 3192, 5);
    STFS(R(29) + 3200, 3);
    STFS(R(29) + 3204, 0);
    STFS(R(29) + 3208, 1);
    STFS(R(29) + 3212, 3);
    gm_set_u32(R(29) + 1964, R(0));
}

/* 0x80B4EFC0: not read further (by use): calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc */
static void ebkjc_4efc0(GM_CTX) {
    R(4) = R(3);
    R(3) = 303;
    R(5) = R(4) + 1928;
    R(6) = 0;
    R(4) = 0;
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80B4EFE0: not read further (by use): calls ebkjc_thunk_50050, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 96, + 1928, + 1932, + 1952, + 1960, + 3188 */
static void ebkjc_4efe0(GM_CTX) {
    I2_FN(0x80B4EFE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBKJC_RO_4A80);
    NV_R(30, R(3));
    BL(0x80B4F004u, hle_fn_4_33600);
    if (CMPS(R(3), 0) == 0) {
        LFS(2, R(30) + 1932);
        R(5) = sp + 20;
        LFS(1, R(30) + 1928);
        R(3) = 311;
        LFS(0, R(31) + 196);
        R(4) = 0;
        STFS(sp + 20, 1);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 24, 2);
        STFS(sp + 28, 0);
        BL(0x80B4F03Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        gm_set_u32(R(30) + 3188, R(3));
        LFS(1, R(31) + 200);
        gm_set_u32(R(3) + 1848, R(30));
        LFS(0, R(30) + 1928);
        R(3) = gm_u32(R(30) + 3188);
        FS(0, F(1) + F(0));
        STFS(R(3) + 172, 0);
        R(3) = gm_u32(R(30) + 3188);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(31) + 204);
        LFS(0, R(30) + 1952);
        FS(1, F(2) * F(1));
        R(3) = gm_u32(R(30) + 3188);
        FS(0, F(0) + F(1));
        STFS(R(3) + 176, 0);
    }
    LFS(2, R(30) + 1932);
    R(5) = sp + 8;
    LFS(1, R(30) + 1928);
    R(3) = 298;
    LFS(0, R(31) + 196);
    R(4) = 0;
    STFS(sp + 8, 1);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x80B4F0B4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    gm_set_u32(R(30) + 1960, R(3));
    LFS(1, R(31) + 208);
    gm_set_u32(R(3) + 1848, R(30));
    R(3) = R(30);
    LFS(0, R(30) + 1928);
    R(4) = gm_u32(R(30) + 1960);
    FS(0, F(1) + F(0));
    STFS(R(4) + 172, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4F0E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B4F0F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 212);
    LFS(0, R(30) + 1952);
    FS(1, F(2) * F(1));
    R(3) = gm_u32(R(30) + 1960);
    FS(0, F(0) + F(1));
    STFS(R(3) + 176, 0);
}

/* 0x80B4F130: not read further (by use): no calls; fields + 1960 */
static void ebkjc_4f130(GM_CTX) {
    R(3) = gm_u32(R(3) + 1960);
}

/* 0x80B4F140: not read further (by use): no calls; fields + 96 */
static void ebkjc_4f140(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EBKJC_SID_DEMOST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B4F160: probably an animation bound (bind / bindAnim); calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb ..; fields + 96, + 172, + 176, + 180, + 236, + 258, + 276, + 840 (by use) */
static void ebkjc_setAnim_f160(GM_CTX) {
    I2_FN(0x80B4F160u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBKJC_RO_4A80);
    R(4) = R(31) + 92;
    LFS(2, R(4) + 48);
    LFS(1, R(4) + 44);
    NV_R(30, EBKJC_PROFILE);
    NV_R(29, R(3));
    FS(1, F(2) - F(1));
    LFS(0, R(31) + 184);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = gm_u32(R(3) + 864);
    R(4) = 0x43300000u;
    R(5) = 30;
    gm_set_u32(sp + 96, R(4));
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 100, R(5));
    gm_set_u32(sp + 108, R(5));
    gm_set_u32(sp + 104, R(4));
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = EBKJC_DATA_1354;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x80B4F1E4u: {
        R(3) = R(29);
        BL(0x80B4F1ECu, hle_HandleYSpeed);
        R(3) = R(29);
        BL(0x80B4F1F4u, hle_doSpriteMovement);
        R(3) = R(29) + 492;
        BL(0x80B4F1FCu, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(29) + AC_SPEED_Y);
            LFS(0, R(31) + 184);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(29) + AC_SPEED_Y, 0);
            }
        }
        R(3) = R(29) + 1604;
        BL(0x80B4F220u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 64;
        BL(0x80B4F234u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 48, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 48;
        R(6) = 0;
        BL(0x80B4F24Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F25Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F268u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(29) + 864);
        R(0) = 0;
        gm_set_u8(R(29) + 840, (uint8_t)R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F280u: {
        R(3) = R(29);
        BL(0x80B4F288u, hle_HandleYSpeed);
        R(3) = R(29);
        BL(0x80B4F290u, hle_doSpriteMovement);
        R(3) = R(29) + 492;
        BL(0x80B4F298u, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(29) + AC_SPEED_Y);
            LFS(0, R(31) + 184);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(29) + AC_SPEED_Y, 0);
            }
        }
        R(0) = gm_u8(R(29) + 840);
        R(4) = D_8042C1A4;
        R(3) = R(29) + AC_ANGLE_Y;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = 2560;
        R(4) = (int16_t)ld16(base, (R(4) + R(0)));
        BL(0x80B4F2D4u, hle_SmoothRotation__FPsss);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 72;
        BL(0x80B4F2E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 44, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 44;
        R(6) = 1;
        BL(0x80B4F300u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F310u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F31Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(29) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F32Cu: {
        R(3) = R(29);
        BL(0x80B4F334u, hle_HandleYSpeed);
        R(3) = R(29);
        BL(0x80B4F33Cu, hle_doSpriteMovement);
        R(3) = R(29) + 492;
        BL(0x80B4F344u, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(29) + AC_SPEED_Y);
            LFS(0, R(31) + 184);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(29) + AC_SPEED_Y, 0);
            }
        }
        R(3) = R(29) + 1604;
        BL(0x80B4F368u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 80;
        BL(0x80B4F37Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 40, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 40;
        R(6) = 1;
        BL(0x80B4F394u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F3A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F3B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(5, R(31) + 184);
        R(3) = R(31) + 92;
        LFS(6, R(3) + 20);
        LFS(1, R(29) + AC_POS_Z);
        FU(0) = FU(5);
        LFS(2, R(29) + AC_POS_Y);
        LFS(4, R(29) + AC_POS_X);
        STFS(R(29) + AC_SPEED_Y, 6);
        LFS(3, R(31) + 220);
        STFS(sp + 80, 4);
        STFS(sp + 84, 2);
        STFS(sp + 88, 1);
        for (;;) {
            LFS(2, sp + 84);
            LFS(1, R(29) + 3196);
            cr_fcmp(ctx, 0, F(2), F(1));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!((CR_BIT(ctx, 2)))) {
                cr_fcmp(ctx, 0, F(6), F(0));
                if (CR_BIT(ctx, 0)) break;
            }
            GM_LOOP();
            LFS(2, R(29) + AC_ACCEL_Y);
            FS(5, F(5) + F(3));
            LFS(1, sp + 84);
            FS(6, F(6) + F(2));
            FS(1, F(1) + F(6));
            STFS(sp + 84, 1);
        }
        LFS(1, R(29) + 3192);
        R(3) = R(29);
        LFS(0, R(29) + AC_POS_X);
        FS(0, F(1) - F(0));
        FS(0, F(0) / F(5));
        STFS(R(29) + AC_SPEED_X, 0);
        BL(0x80B4F43Cu, hle_fn_8009C810);
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1438;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F458u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1253;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F474u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(29) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F484u: {
        R(3) = R(29);
        BL(0x80B4F48Cu, hle_HandleYSpeed);
        R(3) = R(29);
        BL(0x80B4F494u, hle_doSpriteMovement);
        R(3) = R(29);
        BL(0x80B4F49Cu, hle_fn_8009C860);
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(29) + 492;
        BL(0x80B4F4B4u, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 88;
        BL(0x80B4F4DCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 36, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 36;
        R(6) = 1;
        BL(0x80B4F4F4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 228);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F504u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F510u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(3, R(31) + 184);
        R(3) = R(29);
        LFS(2, R(29) + 3192);
        LFS(1, R(29) + 3196);
        LFS(0, R(29) + 3200);
        STFS(R(29) + AC_SPEED_X, 3);
        STFS(R(29) + AC_SPEED_Y, 3);
        STFS(R(29) + AC_POS_X, 2);
        STFS(R(29) + AC_POS_Y, 1);
        STFS(R(29) + AC_POS_Z, 0);
        BL(0x80B4F53Cu, hle_fn_8009C810);
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1444;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F558u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(29) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F568u: {
        LFS(1, R(31) + 232);
        R(3) = R(3) + 1604;
        BL(0x80B4F574u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(29) + 1348);
            R(3) = R(29) + 1348;
            R(4) = 1257;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4F598u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 1348);
            R(3) = R(29) + 1348;
            R(4) = 1447;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4F5B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29) + 1604;
        BL(0x80B4F5BCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 64;
        BL(0x80B4F5D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 32, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 32;
        R(6) = 1;
        BL(0x80B4F5E8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F5F8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F604u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(29) + 864);
        R(0) = 1;
        gm_set_u8(R(29) + 840, (uint8_t)R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F61Cu: {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1036);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F630u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(3);
        R(3) = R(29);
        R(4) = (int16_t)R(0);
        BL(0x80B4F640u, hle_fn_8009B980);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 104;
        BL(0x80B4F654u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 28, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 28;
        R(6) = 1;
        BL(0x80B4F66Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F67Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F688u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(29) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F698u: {
        R(4) = R(31) + 92;
        R(3) = R(3) + 1604;
        LFS(1, R(4) + 40);
        BL(0x80B4F6A8u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(29) + 3188);
            R(4) = D_80357F9C;
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4F6CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(29);
            BL(0x80B4F6D4u, hle_fn_4_33930);
            R(12) = gm_u32(R(29) + 1348);
            R(3) = R(29) + 1348;
            R(4) = 1448;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4F6F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29) + 1604;
        BL(0x80B4F6F8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 64;
        BL(0x80B4F70Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 24;
        R(6) = 1;
        BL(0x80B4F724u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F734u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F740u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(29) + 864);
        R(0) = 0;
        gm_set_u8(R(29) + 840, (uint8_t)R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F758u: {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1036);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F76Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(3);
        R(3) = R(29);
        R(4) = (int16_t)R(0);
        BL(0x80B4F77Cu, hle_fn_8009B980);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 72;
        BL(0x80B4F790u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 20;
        R(6) = 1;
        BL(0x80B4F7A8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F7B8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F7C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(29) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F7D4u: {
        R(3) = R(3) + 1604;
        BL(0x80B4F7DCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1536;
        R(4) = R(30) + 80;
        BL(0x80B4F7F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 16;
        R(6) = 1;
        BL(0x80B4F808u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 216);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4F818u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4F824u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(5, R(31) + 184);
        R(3) = R(31) + 92;
        LFS(6, R(3) + 24);
        LFS(1, R(29) + AC_POS_Z);
        FU(0) = FU(5);
        LFS(2, R(29) + AC_POS_Y);
        LFS(4, R(29) + AC_POS_X);
        STFS(R(29) + AC_SPEED_Y, 6);
        LFS(3, R(31) + 220);
        STFS(sp + 68, 4);
        STFS(sp + 72, 2);
        STFS(sp + 76, 1);
        for (;;) {
            LFS(2, sp + 72);
            LFS(1, R(29) + 3208);
            cr_fcmp(ctx, 0, F(2), F(1));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!((CR_BIT(ctx, 2)))) {
                cr_fcmp(ctx, 0, F(6), F(0));
                if (CR_BIT(ctx, 0)) break;
            }
            GM_LOOP();
            LFS(2, R(29) + AC_ACCEL_Y);
            FS(5, F(5) + F(3));
            LFS(1, sp + 72);
            FS(6, F(6) + F(2));
            FS(1, F(1) + F(6));
            STFS(sp + 72, 1);
        }
        LFS(1, R(29) + 3204);
        R(3) = R(29);
        LFS(0, R(29) + AC_POS_X);
        FS(0, F(1) - F(0));
        FS(0, F(0) / F(5));
        STFS(R(29) + AC_SPEED_X, 0);
        BL(0x80B4F8ACu, hle_fn_8009C810);
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = 1254;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F8C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(29) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F8D8u: {
        R(3) = R(29);
        BL(0x80B4F8E0u, hle_HandleYSpeed);
        R(3) = R(29);
        BL(0x80B4F8E8u, hle_doSpriteMovement);
        R(3) = R(29);
        BL(0x80B4F8F0u, hle_fn_8009C860);
        LFS(1, R(29) + AC_POS_Y);
        LFS(0, R(29) + 3208);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        STFS(R(29) + AC_SPEED_X, 0);
        R(3) = R(29);
        STFS(R(29) + AC_SPEED_Y, 0);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F92Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = sp + 56;
        BL(0x80B4F938u, hle_fn_800A4270);
        LFS(0, sp + 56);
        R(0) = 1;
        STFS(R(29) + AC_POS_X, 0);
        R(3) = R(29) + 1540;
        R(4) = 1;
        R(5) = 1;
        LFS(0, sp + 60);
        STFS(R(29) + AC_POS_Y, 0);
        LFS(0, sp + 64);
        STFS(R(29) + AC_POS_Z, 0);
        gm_set_u32(R(29) + 1964, R(0));
        BL(0x80B4F968u, hle_fn_8016A0F0);
        R(3) = R(29) + 1540;
        BL(0x80B4F970u, hle_fn_80168400);
        gm_set_u32(sp + 52, R(3));
        R(3) = sp + 52;
        R(4) = R(30) + 48;
        BL(0x80B4F980u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 20);
            R(0) = R(0) | 0x100u;
            gm_set_u32(R(3) + 20, R(0));
        }
        R(3) = sp + 52;
        R(4) = R(30) + 120;
        BL(0x80B4F9A0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 20);
            R(0) = R(0) & 0xFFFFFEFFu;
            gm_set_u32(R(3) + 20, R(0));
        }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F9C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_80357E1C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4F9E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(29) + 864);
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4F9F0u: {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B4FA04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(3) + 1412;
        BL(0x80B4FA0Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(29) + 1540;
        R(4) = 1;
        R(5) = 0;
        BL(0x80B4FA24u, hle_fn_8016A0F0);
        R(3) = R(29) + 1536;
        R(4) = R(30) + 128;
        BL(0x80B4FA30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 12;
        R(6) = 1;
        BL(0x80B4FA48u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 184);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B4FA58u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1604;
        BL(0x80B4FA64u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = gm_u32(R(29) + 864);
        R(4) = D_8042C1A4;
        R(5) = 1;
        R(4) = (int16_t)ld16(base, (R(4) + 2));
        R(0) = R(3) + 1;
        gm_set_u8(R(29) + 840, (uint8_t)R(5));
        st16(base, (R(29) + AC_ANGLE_Y), R(4));
        gm_set_u32(R(29) + 864, R(0));
        return;
    }
    case 0x80B4FA8Cu: {
        R(3) = R(3) + 1604;
        BL(0x80B4FA94u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(29) + 1536;
            R(4) = R(30) + 144;
            BL(0x80B4FAA8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(29) + 1604;
            R(4) = R(29) + 1540;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80B4FAC0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 216);
            R(3) = R(29) + 1540;
            R(4) = R(29) + 1604;
            BL(0x80B4FAD0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 220);
            R(3) = R(29) + 1604;
            BL(0x80B4FADCu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(5) = gm_u32(R(29) + 864);
            R(3) = R(29);
            R(0) = R(5) + 1;
            gm_set_u32(R(29) + 864, R(0));
            R(4) = EBKJC_SID_DEMOAWAKE;
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4FB04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    case 0x80B4FB04u: {
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x80B4FB20: probably an animation bound (bind / bindAnim); calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, SmoothRotation__FPsss, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb ..; fields + 96, + 172, + 176, + 180, + 236, + 258, + 276, + 840 (by use) */
static void ebkjc_setAnim_fb20(GM_CTX) {
    I2_FN(0x80B4FB20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBKJC_RO_4A80);
    R(4) = R(30) + 92;
    LFS(2, R(4) + 48);
    LFS(1, R(4) + 44);
    NV_R(29, EBKJC_PROFILE);
    LFS(0, R(30) + 184);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(5) = gm_u32(R(3) + 864);
    R(0) = 0x43300000u;
    R(4) = 30;
    gm_set_u32(sp + 56, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 60, R(4));
    gm_set_u32(sp + 68, R(4));
    gm_set_u32(sp + 64, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) == 0) {
            R(3) = R(31);
            BL(0x80B4FC5Cu, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4FC64u, hle_doSpriteMovement);
            R(3) = R(31) + 492;
            BL(0x80B4FC6Cu, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + AC_SPEED_Y);
                LFS(0, R(30) + 184);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    STFS(R(31) + AC_SPEED_Y, 0);
                }
            }
            R(0) = gm_u8(R(31) + 840);
            R(4) = D_8042C1A4;
            R(3) = R(31) + AC_ANGLE_Y;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 2560;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x80B4FCA8u, hle_SmoothRotation__FPsss);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(29) + 72;
            BL(0x80B4FCBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 20, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 20;
            R(6) = 1;
            BL(0x80B4FCD4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(30) + 216);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4FCE4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(30) + 220);
            R(3) = R(31) + 1604;
            BL(0x80B4FCF0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(5), 3) == 0) {
            R(3) = R(3) + 1604;
            BL(0x80B4FD08u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1536;
            R(4) = R(29) + 80;
            BL(0x80B4FD1Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 16, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 16;
            R(6) = 1;
            BL(0x80B4FD34u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(30) + 216);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4FD44u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(30) + 220);
            R(3) = R(31) + 1604;
            BL(0x80B4FD50u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(5, R(30) + 184);
            R(3) = R(30) + 92;
            LFS(6, R(3) + 24);
            LFS(1, R(31) + AC_POS_Z);
            FU(0) = FU(5);
            LFS(2, R(31) + AC_POS_Y);
            LFS(4, R(31) + AC_POS_X);
            STFS(R(31) + AC_SPEED_Y, 6);
            LFS(3, R(30) + 220);
            STFS(sp + 44, 4);
            STFS(sp + 48, 2);
            STFS(sp + 52, 1);
            for (;;) {
                LFS(2, sp + 48);
                LFS(1, R(31) + 3208);
                cr_fcmp(ctx, 0, F(2), F(1));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!((CR_BIT(ctx, 2)))) {
                    cr_fcmp(ctx, 0, F(6), F(0));
                    if (CR_BIT(ctx, 0)) break;
                }
                GM_LOOP();
                LFS(2, R(31) + AC_ACCEL_Y);
                FS(5, F(5) + F(3));
                LFS(1, sp + 48);
                FS(6, F(6) + F(2));
                FS(1, F(1) + F(6));
                STFS(sp + 48, 1);
            }
            LFS(1, R(31) + 3204);
            R(3) = R(31);
            LFS(0, R(31) + AC_POS_X);
            FS(0, F(1) - F(0));
            FS(0, F(0) / F(5));
            STFS(R(31) + AC_SPEED_X, 0);
            BL(0x80B4FDDCu, hle_fn_8009C810);
            R(12) = gm_u32(R(31) + 1348);
            R(3) = R(31) + 1348;
            R(4) = 1254;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4FDF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(5), 4) == 0) {
            R(3) = R(31);
            BL(0x80B4FE10u, hle_HandleYSpeed);
            R(3) = R(31);
            BL(0x80B4FE18u, hle_doSpriteMovement);
            R(3) = R(31);
            BL(0x80B4FE20u, hle_fn_8009C860);
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, R(31) + 3208);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            LFS(1, R(31) + AC_SPEED_Y);
            LFS(0, R(30) + 184);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            STFS(R(31) + AC_SPEED_X, 0);
            R(3) = R(31);
            STFS(R(31) + AC_SPEED_Y, 0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4FE5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = sp + 32;
            BL(0x80B4FE68u, hle_fn_800A4270);
            LFS(0, sp + 32);
            R(0) = 1;
            STFS(R(31) + AC_POS_X, 0);
            R(3) = R(31) + 1540;
            R(4) = 1;
            R(5) = 1;
            LFS(0, sp + 36);
            STFS(R(31) + AC_POS_Y, 0);
            LFS(0, sp + 40);
            STFS(R(31) + AC_POS_Z, 0);
            gm_set_u32(R(31) + 1964, R(0));
            BL(0x80B4FE98u, hle_fn_8016A0F0);
            R(3) = R(31) + 1540;
            BL(0x80B4FEA0u, hle_fn_80168400);
            gm_set_u32(sp + 28, R(3));
            R(3) = sp + 28;
            R(4) = R(29) + 48;
            BL(0x80B4FEB0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(3) + 20);
                R(0) = R(0) | 0x100u;
                gm_set_u32(R(3) + 20, R(0));
            }
            R(3) = sp + 28;
            R(4) = R(29) + 120;
            BL(0x80B4FED0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(3) + 20);
                R(0) = R(0) & 0xFFFFFEFFu;
                gm_set_u32(R(3) + 20, R(0));
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4FEF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_80357E1C;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4FF10u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(5), 5) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B4FF34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(3) + 1412;
            BL(0x80B4FF3Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(31) + 1540;
            R(4) = 1;
            R(5) = 0;
            BL(0x80B4FF54u, hle_fn_8016A0F0);
            R(3) = R(31) + 1536;
            R(4) = R(29) + 128;
            BL(0x80B4FF60u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(31) + 1604;
            R(4) = R(31) + 1540;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x80B4FF78u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(30) + 184);
            R(3) = R(31) + 1540;
            R(4) = R(31) + 1604;
            BL(0x80B4FF88u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(30) + 220);
            R(3) = R(31) + 1604;
            BL(0x80B4FF94u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(31) + 864);
            R(4) = D_8042C1A4;
            R(5) = 1;
            R(4) = (int16_t)ld16(base, (R(4) + 2));
            R(0) = R(3) + 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(5));
            st16(base, (R(31) + AC_ANGLE_Y), R(4));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(5), 6) == 0) {
            R(3) = R(3) + 1604;
            BL(0x80B4FFC4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31) + 1536;
                R(4) = R(29) + 144;
                BL(0x80B4FFD8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(sp + 8, R(3));
                R(3) = R(31) + 1604;
                R(4) = R(31) + 1540;
                R(5) = sp + 8;
                R(6) = 0;
                BL(0x80B4FFF0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                LFS(1, R(30) + 216);
                R(3) = R(31) + 1540;
                R(4) = R(31) + 1604;
                BL(0x80B50000u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                LFS(1, R(30) + 220);
                R(3) = R(31) + 1604;
                BL(0x80B5000Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(5) = gm_u32(R(31) + 864);
                R(3) = R(31);
                R(0) = R(5) + 1;
                gm_set_u32(R(31) + 864, R(0));
                R(4) = EBKJC_SID_DEMOAWAKE;
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B50034u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x80B4FBC0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B4FBC8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B4FBD0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, R(30) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 1604;
    BL(0x80B4FBF4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(31) + 1536;
    R(4) = R(29) + 64;
    BL(0x80B4FC08u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 24;
    R(6) = 0;
    BL(0x80B4FC20u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 216);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1604;
    BL(0x80B4FC30u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 220);
    R(3) = R(31) + 1604;
    BL(0x80B4FC3Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(31) + 864);
    R(0) = 0;
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B50050: a tail call to fn_2_63170 (no StateID or vtable here refers to it) (by use) */
static void ebkjc_thunk_50050(GM_CTX) {
    hle_fn_2_63170(ctx, base); return;
}

/* 0x80B50060: not read further (by use): calls ebkjc_50300, ebkjc_501e0, search__7fBase_cFUi, getPlayer__9daPyMng_cFi, fn_2_A7340; fields + 96, + 1956, + 1968 */
static void ebkjc_50060(GM_CTX) {
    I2_FN(0x80B50060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, EBKJC_RO_4A80);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1040);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B50094u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = R(31) + 3240;
    BL(0x80B500A0u, hle_fn_4_338B0);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x80B500ACu, hle_fn_4_33790);
    LFS(0, sp + 8);
    STFS(R(31) + 3216, 0);
    R(3) = gm_u32(R(31) + 1968);
    LFS(0, sp + 12);
    STFS(R(31) + 3220, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(0, sp + 16);
    STFS(R(31) + 3224, 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(29, 0);
    } else {
        BL(0x80B500DCu, hle_search__7fBase_cFUi);
        NV_R(29, R(3));
    }
    R(3) = gm_u32(R(31) + 1956);
    BL(0x80B500E8u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B50108u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 92;
        R(4) = R(31) + 172;
        LFS(1, R(3) + 72);
        R(6) = 10;
        LFS(0, R(3) + 84);
        R(5) = 20;
        R(0) = 240;
        gm_set_u32(sp + 20, R(4));
        R(3) = R(29);
        R(4) = sp + 20;
        STFS(sp + 24, 1);
        st16(base, sp + 28, R(6));
        st16(base, sp + 30, R(5));
        st16(base, sp + 32, R(0));
        STFS(sp + 36, 0);
        BL(0x80B50148u, hle_fn_2_A7340);
    }
}

/* 0x80B50170: not read further (by use): calls ebkjc_501e0, createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc */
static void ebkjc_50170(GM_CTX) {
    I2_FN(0x80B50170u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80B50190u, hle_fn_4_33790);
    R(4) = R(31);
    R(6) = sp + 8;
    R(3) = 308;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x80B501ACu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 700;
        st16(base, (R(3) + 1812), R(0));
        R(3) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1968, R(3));
    }
}

/* 0x80B501E0: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, fn_80170980; fields + 0, + 4 */
static void ebkjc_501e0(GM_CTX) {
    I2_FN(0x80B501E0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 56;
    NV_R(31, EBKJC_RO_4A80);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(4) + 1540;
    R(4) = 30;
    BL(0x80B50218u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(29);
    R(3) = sp + 56;
    BL(0x80B50224u, hle_fn_8016F130);
    LFS(0, sp + 56);
    R(3) = R(30) + 3228;
    LFS(1, sp + 72);
    LFS(2, sp + 88);
    STFS(sp + 44, 0);
    STFS(sp + 48, 1);
    STFS(sp + 52, 2);
    STFS(R(30) + 3228, 0);
    STFS(R(30) + 3232, 1);
    STFS(R(30) + 3236, 2);
    BL(0x80B50250u, hle_fn_80170980);
    LFS(2, R(31) + 252);
    LFS(0, R(30) + 3232);
    LFS(1, R(30) + 3228);
    FS(7, F(0) * F(2));
    LFS(0, R(29) + FB_PARAM);
    FS(8, F(1) * F(2));
    LFS(1, R(29) + 0);
    LFS(6, R(30) + 3236);
    FS(4, F(0) + F(7));
    FS(5, F(1) + F(8));
    LFS(3, R(31) + 256);
    STFS(R(29) + FB_PARAM, 4);
    FS(6, F(6) * F(2));
    LFS(2, R(31) + 260);
    STFS(R(29) + 0, 5);
    STFS(R(29) + FB_PROF_NAME, 3);
    LFS(0, R(30) + 3236);
    LFS(1, R(30) + 3232);
    FS(9, F(0) * F(2));
    LFS(0, R(30) + 3228);
    FS(1, F(1) * F(2));
    STFS(sp + 32, 8);
    FS(0, F(0) * F(2));
    FS(2, F(3) + F(9));
    FS(3, F(4) + F(1));
    STFS(sp + 36, 7);
    FS(4, F(5) + F(0));
    STFS(R(30) + 3244, 3);
    STFS(R(30) + 3240, 4);
    STFS(R(30) + 3248, 2);
    NV_R(31, gm_u32(sp + 124));
    NV_R(30, gm_u32(sp + 120));
    NV_R(29, gm_u32(sp + 116));
    STFS(sp + 40, 6);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 9);
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
}

/* 0x80B50300: not read further (by use): calls search__7fBase_cFUi; fields + 1968 */
static void ebkjc_50300(GM_CTX) {
    I2_FN(0x80B50300u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(3) = gm_u32(R(3) + 1968);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B5032Cu, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 8);
        R(4) = sp + 8;
        LFS(1, R(31) + 4);
        LFS(2, R(31) + 0);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 296);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B50360u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B50380: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176 (by use) */
static void ebkjc_effect_380(GM_CTX) {
    I2_FN(0x80B50380u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    R(5) = EBKJC_RO_4ADC;
    LFS(0, R(5) + 52);
    R(6) = 0;
    LFS(2, R(3) + AC_POS_X);
    R(7) = 0;
    STFS(sp + 8, 2);
    LFS(1, R(5) + 56);
    FS(2, F(2) + F(0));
    LFS(3, R(3) + AC_POS_Y);
    LFS(0, F_5500);
    R(3) = EBKJC_DATA_1388;
    FS(1, F(3) + F(1));
    STFS(sp + 8, 2);
    R(5) = sp + 8;
    R(4) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B503E0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80B503F0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_800A42B0, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb, fn_8009BEB0 ..; fields + 96, + 258, + 1964 (by use) */
static void ebkjc_calcModel_3f0(GM_CTX) {
    I2_FN(0x80B503F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1964);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B50420u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = sp + 16;
        BL(0x80B5042Cu, hle_fn_800A42B0);
        LFS(0, sp + 16);
        R(3) = R(31);
        STFS(R(31) + 124, 0);
        LFS(0, sp + 20);
        STFS(R(31) + 128, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 132, 0);
        LFS(0, sp + 28);
        STFS(R(31) + 136, 0);
        LFS(0, sp + 32);
        STFS(R(31) + 140, 0);
        LFS(0, sp + 36);
        STFS(R(31) + 144, 0);
        LFS(0, sp + 40);
        STFS(R(31) + 148, 0);
        LFS(0, sp + 44);
        STFS(R(31) + 152, 0);
        LFS(0, sp + 48);
        STFS(R(31) + 156, 0);
        LFS(0, sp + 52);
        STFS(R(31) + 160, 0);
        LFS(0, sp + 56);
        STFS(R(31) + 164, 0);
        LFS(0, sp + 60);
        STFS(R(31) + 168, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B504A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = (int16_t)ld16(base, (R(3) + 3456));
        R(3) = R(31) + 124;
        R(4) = sp + 12;
        R(0) = R(5) + 16384;
        st16(base, sp + 12, R(0));
        BL(0x80B504B8u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
        R(3) = R(31) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80B504CCu, hle_applyRotationY__4mMtxFPs);
        R(3) = R(31) + 1540;
        R(4) = R(31) + 124;
        BL(0x80B504D8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1540;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x80B504E4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1540;
        R(4) = 0;
        BL(0x80B504F0u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(3) = R(31);
        BL(0x80B504F8u, hle_fn_8009BEB0);
    } else {
        BL(0x80B50500u, hle_fn_8009B5A0);
    }
}

/* 0x80B50520: daEnBossKoopaJrC_c::execute (vtable 0x80B813B8 + 0x20) */
static void ebkjc_execute(GM_CTX) {
    I2_FN(0x80B50520u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1964);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B50550u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(3);
        R(3) = sp + 8;
        BL(0x80B5055Cu, hle_fn_800A4270);
        LFS(0, sp + 8);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, sp + 12);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS_Z, 0);
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B50588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80B505A0: daEnBossKoopaJrC_c::doDelete (vtable 0x80B813B8 + 0x14) */
static void ebkjc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B505B0: daEnBossKoopaJrC_c::draw (vtable 0x80B813B8 + 0x2C) */
static void ebkjc_draw(GM_CTX) {
    hle_fn_8009B780(ctx, base); return;
}

/* 0x80B505C0: not read further (by use): calls fn_8009BEE0, hle_fn_800CEA20, fn_8009BF20; fields + 96, + 1348, + 1520, + 1528 */
static void ebkjc_505c0(GM_CTX) {
    I2_FN(0x80B505C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 1528);
    R(3) = gm_u32(R(5) + 4);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFAu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(5) + 4, R(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(5) + 0);
        R(3) = R(5);
        R(4) = 6;
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B50608u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(30) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) > 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5062Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        R(5) = EBKJC_RO_4ADC;
        R(4) = R(31) & 0xFFu;
        LFS(1, R(5) + 68);
        BL(0x80B50644u, hle_fn_8009BEE0);
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(5) = (int16_t)ld16(base, (R(30) + 1520));
        R(4) = 1299;
        R(12) = gm_u32(R(12) + 48);
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B50664u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 816);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5067Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(5) = (int16_t)ld16(base, (R(30) + 1520));
    R(4) = 1300;
    R(12) = gm_u32(R(12) + 48);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5069Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(31), 0) >= 0) {
        if (CMPS(R(31), 4) < 0) {
            R(3) = 0x80430000u;
            R(4) = R(31);
            R(3) = gm_u32(R(3) - 24656);
            BL(0x80B506BCu, hle_fn_800CEA20);
        }
    }
    R(3) = R(30);
    R(5) = EBKJC_RO_4ADC;
    R(4) = R(31) & 0xFFu;
    LFS(1, R(5) + 68);
    BL(0x80B506D4u, hle_fn_8009BF20);
}

/* 0x80B506F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 258 (by use) */
static void ebkjc_setAnim_6f0(GM_CTX) {
    I2_FN(0x80B506F0u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJC_DATA_12F8;
    NV_R(31, EBKJC_RO_4A80);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B50720u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B50738u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B50748u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1604;
    BL(0x80B50754u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80B50760u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(1, F_M160);
    R(5) = D_8042C1A4;
    LFS(0, R(31) + 264);
    R(4) = (int16_t)ld16(base, (R(5) + R(0)));
    R(0) = 1;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    st16(base, (R(30) + AC_ANGLE_Y), R(4));
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B507B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkjc_noop_507b0(GM_CTX) {
    return;
}

/* 0x80B507C0: probably an animation bound (bind / bindAnim); calls HandleYSpeed, doSpriteMovement, fn_8009C860, checkFootEnm__5dBc_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb ..; fields + 96, + 236, + 864, + 1280, + 1348, + 1540 (by use) */
static void ebkjc_setAnim_7c0(GM_CTX) {
    I2_FN(0x80B507C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBKJC_RO_4A80);
    NV_R(30, EBKJC_PROFILE);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B50800u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80B50808u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80B50810u, hle_doSpriteMovement);
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(29);
            BL(0x80B508FCu, hle_fn_8009C860);
            R(3) = R(29) + 492;
            BL(0x80B50904u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(29) + 1536;
            R(4) = R(30) + 240;
            BL(0x80B50918u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(29) + 1604;
            R(4) = R(29) + 1540;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x80B50930u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 216);
            R(3) = R(29) + 1540;
            R(4) = R(29) + 1604;
            BL(0x80B50940u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 220);
            R(3) = R(29) + 1604;
            BL(0x80B5094Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(1, R(29) + AC_SPEED_Y);
            LFS(0, R(31) + 184);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(29) + AC_SPEED_Y, 0);
            }
            R(3) = R(29);
            BL(0x80B50968u, hle_fn_8009C810);
            R(12) = gm_u32(R(29) + 1348);
            R(3) = R(29) + 1348;
            R(4) = 1444;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B50984u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(29) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(29) + 492;
            BL(0x80B5099Cu, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(29) + AC_SPEED_Y);
                LFS(0, R(31) + 184);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    STFS(R(29) + AC_SPEED_Y, 0);
                }
            }
            R(3) = R(29) + 1604;
            BL(0x80B509C0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(29) + 1536;
            R(4) = R(30) + 64;
            BL(0x80B509D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(29) + 1604;
            R(4) = R(29) + 1540;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80B509ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 216);
            R(3) = R(29) + 1540;
            R(4) = R(29) + 1604;
            BL(0x80B509FCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 220);
            R(3) = R(29) + 1604;
            BL(0x80B50A08u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(29) + 864);
            R(0) = 15;
            st16(base, (R(29) + 1280), R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(29) + 492;
            BL(0x80B50A28u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(29) + AC_SPEED_Y);
                LFS(0, R(31) + 184);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    STFS(R(29) + AC_SPEED_Y, 0);
                }
            }
            R(0) = ld16(base, (R(29) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EBKJC_SID_DEMOST;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B50A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(29) + 492;
    BL(0x80B50840u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 184);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    LFS(1, R(29) + AC_SPEED_Y);
    LFS(0, R(31) + 184);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        return;
    }
    R(3) = R(29) + 1536;
    R(4) = R(30) + 224;
    BL(0x80B50878u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 16;
    R(6) = 1;
    BL(0x80B50890u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 216);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B508A0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 220);
    R(3) = R(29) + 1604;
    BL(0x80B508ACu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1443;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B508C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1262;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B508E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B50A90: daEnBossKoopaJrC_c::initializeState_DemoSt (its StateID's, sinit) */
static void ebkjc_initializeState_DemoSt(GM_CTX) {
    I2_FN(0x80B50A90u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJC_DATA_12F0;
    NV_R(31, EBKJC_RO_4A80);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B50AC0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B50AD8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 216);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B50AE8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1604;
    BL(0x80B50AF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    BL(0x80B50B00u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    LFS(0, F_M160);
    R(5) = D_8042C1A4;
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    R(3) = R(30) + 1348;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(4) = 1251;
    R(5) = 0;
    STFS(R(30) + AC_POS_Z, 0);
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B50B40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 224);
    R(0) = 1;
    STFS(R(30) + AC_ACCEL_Y, 0);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B50B70: daEnBossKoopaJrC_c::finalizeState_DemoSt (its StateID's, sinit) */
static void ebkjc_finalizeState_DemoSt(GM_CTX) {
    return;
}

/* 0x80B50B80: daEnBossKoopaJrC_c::executeState_DemoSt (its StateID's, sinit) */
static void ebkjc_executeState_DemoSt(GM_CTX) {
    I2_FN(0x80B50B80u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B50BA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B50BB0u, hle_fn_4_33600);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80B50BC0u, hle_fn_4_330D0);
    } else {
        R(3) = R(31);
        BL(0x80B50BCCu, hle_fn_4_32710);
    }
}

/* 0x80B50BE0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebkjc_setAnim_be0(GM_CTX) {
    I2_FN(0x80B50BE0u);
    gptr sp = gm_frame_sp;
    R(4) = EBKJC_DATA_1348;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B50C04u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B50C1Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_3_4B58);
    R(4) = R(31) + 1604;
    BL(0x80B50C30u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_4B5C);
    BL(0x80B50C40u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80B50C60: a tail call to fn_8009CC00 (no StateID or vtable here refers to it) (by use) */
static void ebkjc_thunk_50c60(GM_CTX) {
    hle_fn_8009CC00(ctx, base); return;
}

/* 0x80B50C70: not read further (by use): no calls; fields + 1540, + 1604 */
static void ebkjc_50c70(GM_CTX) {
    I2_FN(0x80B50C70u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B50C98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1604);
    R(3) = R(31) + 1604;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B50CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B50CC0: not read further (by use): calls fn_8009CC20; fields + 96 */
static void ebkjc_50cc0(GM_CTX) {
    I2_FN(0x80B50CC0u);
    NV_R(31, R(3));
    BL(0x80B50CD8u, hle_fn_8009CC20);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1048);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B50CECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + AC_SCALE_X, 1);
    R(3) = R(31);
    STFS(R(31) + AC_SCALE_Y, 1);
    STFS(R(31) + AC_SCALE_Z, 1);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1060);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B50D0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80B70000u;
    LFS(0, F_0_4B38);
    STFS(R(31) + 1904, 0);
    STFS(R(31) + 1908, 0);
    STFS(R(31) + 1912, 0);
}

/* 0x80B50D40: not read further (by use): no calls */
static void ebkjc_50d40(GM_CTX) {
    R(3) = EBKJC_RO_4ADC;
    LFS(1, R(3) + 4);
}

/* 0x80B50D50: a tail call to fn_8009CEC0 (no StateID or vtable here refers to it) (by use) */
static void ebkjc_thunk_50d50(GM_CTX) {
    hle_fn_8009CEC0(ctx, base); return;
}

/* 0x80B50D60: a tail call to fn_8009CED0 (no StateID or vtable here refers to it) (by use) */
static void ebkjc_thunk_50d60(GM_CTX) {
    hle_fn_8009CED0(ctx, base); return;
}

/* 0x80B50D70: not read further (by use): calls fn_80166110, fn_8009BA50; fields + 256, + 258 */
static void ebkjc_50d70(GM_CTX) {
    I2_FN(0x80B50D70u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1660;
    BL(0x80B50D90u, fn_80166110);
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_4500_4B8C);
    R(3) = R(31);
    STFS(R(31) + AC_POS_Z, 0);
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x80B50DB0u, hle_fn_8009BA50);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B50DD0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebkjc_noop_50dd0(GM_CTX) {
    return;
}

/* 0x80B50DE0: a tail call to fn_8009D980 (no StateID or vtable here refers to it) (by use) */
static void ebkjc_thunk_50de0(GM_CTX) {
    hle_fn_8009D980(ctx, base); return;
}

/* 0x80B50DF0: not read further (by use): no calls; fields + 96 */
static void ebkjc_50df0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_803578F4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B50E10: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebkjc_sinit(GM_CTX) {
    I2_FN(0x80B50E10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(28, EBKJC_PROFILE);
    R(5) = R(28) + 1324;
    R(11) = gm_u32(R(28) + 1324);
    R(4) = R(28) + 1336;
    R(3) = R(28) + 1348;
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, EBKJC_BSS_C830);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(28) + 1504);
    R(8) = gm_u32(R(28) + 1336);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1348);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(5));
    gm_set_u32(sp + 180, R(4));
    gm_set_u32(sp + 184, R(0));
    BL(0x80B50E90u, hle_fn_4_348F0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(27) + 12;
    BL(0x80B50EA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 12;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(11) = gm_u32(sp + 184);
    NV_R(30, EBKJC_DATA_1958);
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    NV_R(31, 0x80B50000u);
    R(8) = gm_u32(sp + 172);
    NV_R(29, EBKJC_DATA_198C);
    R(7) = gm_u32(sp + 152);
    R(4) = R(31) + 4784;
    R(6) = gm_u32(sp + 156);
    R(5) = R(27) + 0;
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B50F14u, __register_global_object_80B1CAC0);
    R(3) = R(28) + 1360;
    R(6) = R(28) + 1372;
    R(5) = R(28) + 1384;
    NV_R(25, gm_u32(R(28) + 1360));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 80;
    R(10) = gm_u32(R(28) + 1372);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1384);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(25));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80B50F74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 80;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80B51250;
    R(10) = gm_u32(sp + 128);
    R(5) = R(27) + 64;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(27) + 80, R(29));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80B50FD4u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 1396;
    R(4) = R(28) + 1408;
    R(3) = R(28) + 1420;
    R(11) = gm_u32(R(28) + 1396);
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, R(28) + 1580);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1408);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1420);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80B51030u, hle_fn_4_348E0);
    NV_R(26, R(3));
    R(4) = R(29);
    R(3) = R(27) + 140;
    BL(0x80B51040u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 140;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 4784;
    R(11) = gm_u32(sp + 112);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B510A0u, __register_global_object_80B1CAC0);
    R(5) = R(28) + 1432;
    R(4) = R(28) + 1444;
    R(3) = R(28) + 1456;
    R(11) = gm_u32(R(28) + 1432);
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, R(28) + 1620);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1444);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1456);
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
    BL(0x80B510FCu, hle_fn_4_348D0);
    NV_R(25, R(3));
    R(4) = R(29);
    R(3) = R(27) + 204;
    BL(0x80B5110Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 204;
    NV_R(26, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 4784;
    R(11) = gm_u32(sp + 76);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B5116Cu, __register_global_object_80B1CAC0);
    R(5) = R(28) + 1468;
    R(4) = R(28) + 1480;
    R(3) = R(28) + 1492;
    R(11) = gm_u32(R(28) + 1468);
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, R(28) + 1660);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1480);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1492);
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
    BL(0x80B511C8u, hle_fn_4_348C0);
    NV_R(26, R(3));
    R(4) = R(29);
    R(3) = R(27) + 268;
    BL(0x80B511D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 268;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 4784;
    R(11) = gm_u32(sp + 40);
    R(5) = R(27) + 256;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B51238u, __register_global_object_80B1CAC0);
    R(11) = sp + 224;
}

/* 0x80B51310: not read further (by use): no calls */
static void ebkjc_51310(GM_CTX) {
    R(3) = D_80357AB4;
}

/* 0x80B51320: not read further (by use): no calls */
static void ebkjc_51320(GM_CTX) {
    R(3) = D_80357974;
}

/* 0x80B51330: not read further (by use): no calls */
static void ebkjc_51330(GM_CTX) {
    R(3) = D_803578B4;
}

/* 0x80B51340: not read further (by use): no calls */
static void ebkjc_51340(GM_CTX) {
    R(3) = D_80357874;
}

/* 0x80B51630: the profile's build (EN_BOSS_LARRY): new daEnBossLarry_c, its constructor inlined (the vtable 0x80B81E94) */
static void ebl_build(GM_CTX) {
    I2_FN(0x80B51630u);
    R(3) = 3736;
    BL(0x80B51648u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B51658u, hle_fn_800A88A0);
        R(4) = EBL_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = EBL_DATA_24C8;
        gm_set_u32(R(31) + 3700, R(3));
        gm_set_u32(R(31) + 3704, R(31));
    }
    R(3) = R(31);
}

/* 0x80B51690: not read further (by use): no calls */
static void ebl_51690(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B516A0: not read further (by use): no calls */
static void ebl_516a0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B516B0: not read further (by use): no calls */
static void ebl_516b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B516C0: not read further (by use): no calls */
static void ebl_516c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B516D0: not read further (by use): no calls */
static void ebl_516d0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B516E0: not read further (by use): no calls */
static void ebl_516e0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B516F0: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96, + 258, + 840 */
static void ebl_516f0(GM_CTX) {
    I2_FN(0x80B516F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBL_RO_4BE8);
    NV_R(30, EBL_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1540;
    R(4) = R(29) + 3700;
    BL(0x80B51728u, hle_fn_8016A000);
    LFS(4, R(31) + 188);
    R(3) = R(29);
    LFS(3, R(31) + 192);
    R(4) = R(29) + AC_POS_X;
    LFS(1, R(31) + 200);
    LFS(2, R(31) + 196);
    LFS(0, R(31) + 204);
    STFS(R(29) + AC_SCALE_X, 4);
    STFS(R(29) + AC_SCALE_Y, 4);
    STFS(R(29) + AC_SCALE_Z, 4);
    STFS(R(29) + 800, 3);
    STFS(R(29) + 804, 2);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 1);
    STFS(R(29) + 208, 3);
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 3);
    BL(0x80B51770u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B51788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 840);
    R(4) = D_8042C1A0;
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    BL(0x80B517A8u, hle_fn_800B30C0);
    LFS(1, R(31) + 208);
    R(0) = 0;
    LFS(0, R(31) + 212);
    R(12) = R(30) + 32;
    R(11) = R(30) + 72;
    R(10) = R(30) + 188;
    R(9) = R(30) + 288;
    R(8) = R(30) + 440;
    R(7) = R(31) + 112;
    R(6) = R(30) + 816;
    STFS(R(29) + 2112, 1);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = R(31) + 76;
    STFS(R(29) + 2116, 0);
    gm_set_u32(R(29) + 1872, R(12));
    gm_set_u32(R(29) + 1876, R(11));
    gm_set_u32(R(29) + 1880, R(10));
    gm_set_u32(R(29) + 1884, R(9));
    gm_set_u32(R(29) + 1888, R(8));
    gm_set_u32(R(29) + 2800, R(7));
    gm_set_u32(R(29) + 3692, R(6));
    gm_set_u32(R(29) + 2772, R(0));
    gm_set_u32(R(29) + 2768, R(0));
    BL(0x80B5180Cu, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30) + 936;
    R(3) = R(29) + 328;
    LFS(1, R(4) + 100);
    LFS(0, R(4) + 96);
    STFS(R(29) + 356, 0);
    STFS(R(29) + 360, 1);
    LFS(1, R(4) + 108);
    LFS(0, R(4) + 104);
    STFS(R(29) + 364, 0);
    STFS(R(29) + 368, 1);
    BL(0x80B51838u, hle_ActivePhysics_AddToList);
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(31) + 12;
    R(6) = R(31) + 0;
    R(7) = R(31) + 24;
    BL(0x80B51850u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80B51870: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540, + 1704 (by use) */
static void ebl_createModel_1870(GM_CTX) {
    I2_FN(0x80B51870u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EBL_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 1072;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 1088;
    R(3) = R(6) + 4;
    BL(0x80B518ACu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1088;
    BL(0x80B518BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 44;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B518E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B518E8u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1096;
    BL(0x80B518F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B51914u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1104;
    BL(0x80B51920u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 32, R(31));
    BL(0x80B51948u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1708;
    gm_set_u32(sp + 48, R(0));
    R(4) = R(29) + 1540;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B51968u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1112;
    BL(0x80B51974u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B51998u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B519B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B519C0u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1120;
    BL(0x80B519CCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B519F0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B519F8u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1132;
    BL(0x80B51A04u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B51A24u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B51A40: daEnBossLarry_c::execute (vtable 0x80B81E94 + 0x20) */
static void ebl_execute(GM_CTX) {
    I2_FN(0x80B51A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80B51A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80B51A74u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80B51A90: daEnBossLarry_c::deleteReady (vtable 0x80B81E94 + 0x38) */
static void ebl_deleteReady(GM_CTX) {
    return;
}

/* 0x80B51AA0: daEnBossLarry_c::doDelete (vtable 0x80B81E94 + 0x14) */
static void ebl_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B51AB0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebl_calcModel_1ab0(GM_CTX) {
    I2_FN(0x80B51AB0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBL_RO_4BE8);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80B51B10u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B51B24u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B51B38u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 192);
    R(3) = sp + 88;
    LFS(2, R(31) + 204);
    FU(3) = FU(1);
    BL(0x80B51B4Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B51B5Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B51B70u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 192);
    R(3) = sp + 40;
    LFS(2, R(31) + 216);
    FU(3) = FU(1);
    BL(0x80B51B84u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B51B94u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B51BA8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B51BB4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B51BC0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B51BCCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B51BF0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationZ__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ebl_calcModel_1bf0(GM_CTX) {
    I2_FN(0x80B51BF0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EBL_RO_4BE8);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80B51C50u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B51C64u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B51C78u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(31) + 192);
    R(3) = sp + 88;
    LFS(2, R(31) + 220);
    FU(3) = FU(1);
    BL(0x80B51C8Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B51C9Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B51CB0u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 192);
    R(3) = sp + 40;
    LFS(2, R(31) + 224);
    FU(3) = FU(1);
    BL(0x80B51CC4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B51CD4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B51CE8u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1752;
    R(4) = R(30) + 124;
    BL(0x80B51CF4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1752;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B51D00u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1752;
    R(4) = 0;
    BL(0x80B51D0Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B51D30: not read further (by use): no calls */
static void ebl_51d30(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B51D40: not read further (by use): no calls */
static void ebl_51d40(GM_CTX) {
    { uint32_t ea_ = R(3) + 1752; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B51D50: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ebl_51d50(GM_CTX) {
    I2_FN(0x80B51D50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1540;
    BL(0x80B51D74u, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 17;
    BL(0x80B51D84u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x80B51D90u, hle_fn_8016F130);
}

/* 0x80B51DB0: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172, + 176 */
static void ebl_51db0(GM_CTX) {
    I2_FN(0x80B51DB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B51DCCu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B51DDCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B51DE8u, hle_fn_8016F130);
    LFS(3, sp + 12);
    R(3) = EBL_DATA_1D68;
    LFS(1, sp + 8);
    LFS(2, R(3) + 100);
    LFS(0, R(3) + 96);
    FS(3, F(3) + F(2));
    LFS(2, R(31) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    LFS(1, R(3) + 108);
    LFS(0, R(3) + 104);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B51E50: not read further (by use): no calls; fields + 1876 */
static void ebl_51e50(GM_CTX) {
    R(6) = gm_u32(R(3) + 1876);
    if (CMPS(R(6), 0) == 0) return;
    R(4) = 0x80B80000u;
    LFS(0, F_1_1D68);
    R(5) = R(4) + 7528;
    STFS(R(6) + 20, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 4);
    STFS(R(4) + 24, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 8);
    STFS(R(4) + 28, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 12);
    STFS(R(4) + 32, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 16);
    STFS(R(4) + 36, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 20);
    STFS(R(4) + 40, 0);
    R(4) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 24);
    STFS(R(4) + 44, 0);
    R(3) = gm_u32(R(3) + 1876);
    LFS(0, R(5) + 28);
    STFS(R(3) + 48, 0);
}

/* 0x80B51ED0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 176, + 180, + 1892 */
static void ebl_51ed0(GM_CTX) {
    I2_FN(0x80B51ED0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(7) = 0;
    R(6) = sp + 8;
    R(8) = 0;
    R(5) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = 262;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B51F10u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B51F40: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void ebl_51f40(GM_CTX) {
    I2_FN(0x80B51F40u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B51F64u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 284);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B51F7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B51F90: not read further (by use): no calls */
static void ebl_51f90(GM_CTX) {
    R(3) = EBL_DATA_1D68;
    LFS(1, R(3) + 48);
}

/* 0x80B51FA0: not read further (by use): calls getPlayer__9daPyMng_cFi, search__7fBase_cFUi, Actor_GetVec3WithValuesAdded; fields + 1892, + 1904 */
static void ebl_51fa0(GM_CTX) {
    I2_FN(0x80B51FA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1892);
    BL(0x80B51FC0u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1904);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        } else {
            BL(0x80B51FE4u, hle_search__7fBase_cFUi);
            NV_R(31, R(3));
        }
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x80B51FFCu, hle_Actor_GetVec3WithValuesAdded);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = sp + 8;
            R(12) = gm_u32(R(12) + 296);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B52014u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B52030: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebl_52030(GM_CTX) {
    R(8) = EBL_DATA_1D68;
    R(4) = R(3);
    LFS(1, R(8) + 100);
    R(7) = EBL_RO_4BE8;
    LFS(0, R(8) + 96);
    R(5) = R(7) + 12;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 0;
    R(7) = R(7) + 24;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 108);
    LFS(0, R(8) + 104);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B52080: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void ebl_52080(GM_CTX) {
    R(8) = EBL_DATA_1D68;
    R(4) = R(3);
    LFS(1, R(8) + 116);
    R(7) = EBL_RO_4BE8;
    LFS(0, R(8) + 112);
    R(5) = R(7) + 48;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 36;
    R(7) = R(7) + 64;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 124);
    LFS(0, R(8) + 120);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B520D0: not read further (by use): no calls; fields + 840 */
static void ebl_520d0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = EBL_RO_4BE8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(5) + 240);
    R(4) = R(5) + 232;
    LFS(0, R(5) + 244);
    LFS(2, R(4) + R(0));
    STFS(R(3) + 1976, 2);
    STFS(R(3) + 1980, 1);
    STFS(R(3) + 1984, 0);
    STFS(R(3) + 1988, 1);
}

/* 0x80B52110: not read further (by use): no calls; fields + 1528 */
static void ebl_52110(GM_CTX) {
    I2_FN(0x80B52110u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52140u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5215Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBL_DATA_1D68;
        R(3) = (int16_t)ld16(base, (R(3) + 42));
    } else {
        R(3) = EBL_DATA_1D68;
        R(3) = (int16_t)ld16(base, (R(3) + 44));
    }
}

/* 0x80B521B0: not read further (by use): no calls */
static void ebl_521b0(GM_CTX) {
    R(3) = EBL_DATA_1D68;
    R(3) = (int16_t)ld16(base, (R(3) + 40));
}

/* 0x80B521C0: not read further (by use): no calls */
static void ebl_521c0(GM_CTX) {
    R(3) = EBL_DATA_1D68;
    LFS(1, R(3) + 68);
}

/* 0x80B521D0: not read further (by use): no calls */
static void ebl_521d0(GM_CTX) {
    R(4) = EBL_DATA_1D68;
    LFS(0, R(4) + 72);
    STFS(R(3) + 2764, 0);
}

/* 0x80B521F0: not read further (by use): no calls */
static void ebl_521f0(GM_CTX) {
    R(3) = 0;
}

/* 0x80B52200: not read further (by use): no calls; fields + 1528 */
static void ebl_52200(GM_CTX) {
    I2_FN(0x80B52200u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52230u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5224Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EBL_DATA_1D68;
        LFS(1, R(3) + 32);
    } else {
        R(3) = EBL_DATA_1D68;
        LFS(1, R(3) + 36);
    }
}

/* 0x80B522A0: not read further (by use): no calls */
static void ebl_522a0(GM_CTX) {
    R(4) = EBL_DATA_1D68;
    LFS(0, R(4) + 52);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 56);
    STFS(R(3) + FB_PARAM, 0);
    LFS(0, R(4) + 60);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B522D0: not read further (by use): no calls */
static void ebl_522d0(GM_CTX) {
    R(3) = EBL_DATA_1D68;
    R(3) = (int16_t)ld16(base, (R(3) + 64));
}

/* 0x80B522E0: not read further (by use): no calls */
static void ebl_522e0(GM_CTX) {
    R(3) = EBL_DATA_1D68;
    R(3) = (int16_t)ld16(base, (R(3) + 76));
}

/* 0x80B522F0: not read further (by use): calls querySomething__Q23m3d6fanm_cFv; fields + 1348 */
static void ebl_522f0(GM_CTX) {
    I2_FN(0x80B522F0u);
    NV_R(31, EBL_RO_4BE8);
    NV_R(30, R(3));
    LFS(1, R(31) + 240);
    R(3) = R(3) + 1604;
    BL(0x80B5231Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + 248);
        R(3) = R(30) + 1604;
        BL(0x80B52330u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 252);
            R(3) = R(30) + 1604;
            BL(0x80B52344u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(31) + 256);
                R(3) = R(30) + 1604;
                BL(0x80B52378u, hle_querySomething__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) == 0) {
                    LFS(1, R(31) + 260);
                    R(3) = R(30) + 1604;
                    BL(0x80B5238Cu, hle_querySomething__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) == 0) {
                        LFS(1, R(31) + 264);
                        R(3) = R(30) + 1604;
                        BL(0x80B523A0u, hle_querySomething__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) == 0) {
                            return;
                        }
                    }
                }
                R(12) = gm_u32(R(30) + 1348);
                R(3) = R(30) + 1348;
                R(4) = 1288;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B523C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1314;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52368u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B523E0: not read further (by use): no calls; fields + 2776, + 2780, + 2784 */
static void ebl_523e0(GM_CTX) {
    I2_FN(0x80B523E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = EBL_DATA_1E3C;
    R(6) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + 2776);
    R(8) = 0;
    STFS(sp + 8, 0);
    LFS(0, R(3) + 2780);
    STFS(sp + 12, 0);
    LFS(0, R(3) + 2784);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 2804; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5242Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B52440: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void ebl_setAnim_2440(GM_CTX) {
    I2_FN(0x80B52440u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_1E48;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B52464u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B52480u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52498u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B524B0: not read further (by use): no calls */
static void ebl_524b0(GM_CTX) {
    R(3) = EBL_DATA_1D68;
    LFS(1, R(3) + 80);
}

/* 0x80B524C0: not read further (by use): no calls */
static void ebl_524c0(GM_CTX) {
    R(3) = EBL_DATA_1D68;
    LFS(1, R(3) + 84);
}

/* 0x80B524D0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void ebl_setAnim_24d0(GM_CTX) {
    I2_FN(0x80B524D0u);
    gptr sp = gm_frame_sp;
    R(4) = EBL_DATA_1E54;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B524F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1604;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B5250Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1540;
    LFS(1, F_4);
    R(4) = R(31) + 1604;
    BL(0x80B52520u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_1_4CA4);
    BL(0x80B52530u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80B52550: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_52550(GM_CTX) {
    return;
}

/* 0x80B52560: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebl_52560(GM_CTX) {
    I2_FN(0x80B52560u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B52588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B52590u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B52598u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B525A0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4CA8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1604;
    BL(0x80B525BCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1172);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B525D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B525F0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 258, + 840 (by use) */
static void ebl_setAnim_25f0(GM_CTX) {
    I2_FN(0x80B525F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B80000u);
    R(4) = R(31) + 7696;
    NV_R(30, EBL_RO_4BE8);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B52624u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80B5263Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 192);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B5264Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 188);
    R(3) = R(29) + 1604;
    BL(0x80B52658u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) + 7696;
    BL(0x80B52664u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    BL(0x80B52684u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 192);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B52694u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 188);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B526A4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = 0;
    gm_set_u8(R(29) + 1074, (uint8_t)R(0));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B526C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 192);
    R(3) = R(29);
    LFS(0, R(30) + 272);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    BL(0x80B526E0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B526F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(29) + 840);
    R(4) = D_8042C1A0;
    R(0) = 1;
    R(4) = gm_u8(R(4) + R(5));
    gm_set_u32(R(29) + 1940, R(0));
    R(0) = (int8_t)R(4);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(29);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52730u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B52750: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_52750(GM_CTX) {
    return;
}

/* 0x80B52760: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 236, + 1540, + 1708 */
static void ebl_52760(GM_CTX) {
    I2_FN(0x80B52760u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B52788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5279Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B527A4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B527ACu, hle_doSpriteMovement);
    R(3) = 0x80B70000u;
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_2_5);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_DEMOFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B527E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B52800: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv .. (by use) */
static void ebl_setAnim_2800(GM_CTX) {
    I2_FN(0x80B52800u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B70000u;
    R(0) = 0x43300000u;
    R(5) = EBL_DATA_1D68;
    { uint32_t ea_ = (R(4) + 19712); FU(1) = ld64(base, ea_); }
    NV_R(30, 0x80B80000u);
    R(4) = R(30) + 7772;
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    R(5) = (int16_t)ld16(base, (R(5) + 128));
    gm_set_u32(sp + 16, R(0));
    R(0) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x80B52860u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B52878u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B52888u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(29) + 1604;
    LFS(1, F_1_4CA4);
    BL(0x80B52898u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 7772;
    BL(0x80B528A4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B528C4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(29) + 1540;
    LFS(1, F_0_4CA8);
    R(4) = R(29) + 1708;
    BL(0x80B528D8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 19620);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B528E8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80B52910: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_52910(GM_CTX) {
    return;
}

/* 0x80B52920: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 1540, + 1708 */
static void ebl_52920(GM_CTX) {
    I2_FN(0x80B52920u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B52948u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5295Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B52964u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B5296Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B52974u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4CA8);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = EBL_SID_DEMOFALLED;
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B529A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B529C0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 1348 (by use) */
static void ebl_setAnim_29c0(GM_CTX) {
    I2_FN(0x80B529C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80B80000u);
    R(4) = R(31) + 7788;
    NV_R(30, EBL_RO_4BE8);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B529F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B52A0Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 192);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B52A1Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 188);
    R(3) = R(29) + 1604;
    BL(0x80B52A28u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1536;
    R(4) = R(31) + 7788;
    BL(0x80B52A34u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1708;
    R(7) = 1;
    BL(0x80B52A54u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 192);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1708;
    BL(0x80B52A64u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 188);
    R(3) = R(29) + 1708;
    R(4) = 0;
    BL(0x80B52A74u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(30) + 192);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_X, 0);
    LFS(1, R(30) + 288);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52A9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = 1315;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52AB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    LFS(0, R(30) + 292);
    R(0) = 1;
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B52B00: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_52b00(GM_CTX) {
    return;
}

/* 0x80B52B10: not read further (by use): calls HandleYSpeed, doSpriteMovement, querySomething__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA5D0; fields + 96, + 864, + 1280, + 1348, + 1540, + 1708 */
static void ebl_52b10(GM_CTX) {
    I2_FN(0x80B52B10u);
    NV_R(31, EBL_RO_4BE8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B52B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B52B60u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B52B68u, hle_doSpriteMovement);
    LFS(1, R(31) + 296);
    R(3) = R(30) + 1604;
    BL(0x80B52B74u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(1, R(31) + 288);
        R(12) = gm_u32(R(12) + 1360);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B52B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1316;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B52BB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 200);
        R(3) = R(30) + 1604;
        BL(0x80B52BC0u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 288);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B52BE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1317;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B52BFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80B52C04u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 192);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                R(3) = gm_u32(R(3) + 24);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 996);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(3) + 996, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B52C34u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30);
    BL(0x80B52C44u, hle_fn_800AA5D0);
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B52CA0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 288, + 900 (by use) */
static void ebl_setAnim_2ca0(GM_CTX) {
    I2_FN(0x80B52CA0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B80000u);
    R(4) = R(29) + 7804;
    NV_R(28, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B52CD0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1604;
    R(4) = R(28) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B52CE8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80B70000u);
    R(3) = R(28) + 1540;
    LFS(1, F_0_4CA8);
    R(4) = R(28) + 1604;
    BL(0x80B52CFCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(28) + 1604;
    LFS(1, F_1_4CA4);
    BL(0x80B52D0Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1536;
    R(4) = R(29) + 7804;
    BL(0x80B52D18u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1704, R(3));
    R(4) = R(28) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1708;
    R(7) = 1;
    BL(0x80B52D38u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(30) + 19624);
    R(3) = R(28) + 1540;
    R(4) = R(28) + 1708;
    BL(0x80B52D48u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 19620);
    R(3) = R(28) + 1708;
    R(4) = 0;
    BL(0x80B52D58u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = gm_u32(R(28) + AC_PROPERTIES);
    R(3) = R(28);
    LFS(0, R(30) + 19624);
    R(0) = gm_u32(R(28) + 900);
    R(4) = R(4) | 0x8u;
    STFS(R(28) + AC_SPEED_X, 0);
    R(0) = R(0) | 0x3u;
    STFS(R(28) + AC_SPEED_Y, 0);
    STFS(R(28) + AC_SPEED_Z, 0);
    gm_set_u32(R(28) + AC_PROPERTIES, R(4));
    gm_set_u32(R(28) + 900, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52D94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x80B52DC0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_52dc0(GM_CTX) {
    return;
}

/* 0x80B52DD0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1540, + 1708 */
static void ebl_52dd0(GM_CTX) {
    I2_FN(0x80B52DD0u);
    NV_R(31, EBL_RO_4BE8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B52E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B52E20u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B52E28u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B52E30u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 192);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 1604;
    BL(0x80B52E48u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EBL_SID_DEMOESCAPE_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B52E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_1 = 1;
    }
    if (!skip_1) {
        LFS(1, R(31) + 300);
        R(3) = R(30) + 1604;
        BL(0x80B52E7Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1318;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B52EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_1 = 1;
        }
        if (!skip_1) {
            LFS(1, R(31) + 304);
            R(3) = R(30) + 1604;
            BL(0x80B52EB0u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 1348);
                R(3) = R(30) + 1348;
                R(4) = 1319;
                R(5) = 0;
                R(12) = gm_u32(R(12) + 36);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B52ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B52EE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B52F00: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1876, + 2764 (by use) */
static void ebl_setAnim_2f00(GM_CTX) {
    I2_FN(0x80B52F00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B52F2Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B52F44u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_8);
        R(4) = R(31) + 1604;
        BL(0x80B52F58u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 2764);
        R(3) = R(31) + 1604;
        BL(0x80B52F64u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_4CA8);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x80B52FA0: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_52fa0(GM_CTX) {
    return;
}

/* 0x80B52FB0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1540 */
static void ebl_52fb0(GM_CTX) {
    I2_FN(0x80B52FB0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B52FDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B52FE4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B52FECu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B52FF4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4CA8);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5301Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B5302Cu, hle_fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B53038u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBL_SID_DEMOESCAPE_JUMP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B53064u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B53080: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 96, + 172, + 1280, + 1348, + 1876, + 2112, + 2116 (by use) */
static void ebl_setAnim_3080(GM_CTX) {
    I2_FN(0x80B53080u);
    gptr sp = gm_frame_sp;
    NV_R(31, EBL_RO_4BE8);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(0) = gm_u32(R(4) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 12);
        R(3) = R(3) + 1536;
        BL(0x80B530C4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1604;
        R(4) = R(30) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B530DCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 192);
        R(3) = R(30) + 1540;
        R(4) = R(30) + 1604;
        BL(0x80B530ECu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 188);
        R(3) = R(30) + 1604;
        BL(0x80B530F8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    BL(0x80B530FCu, hle_fn_800B30C0);
    LFS(0, R(30) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B53108u, hle_fn_800B30C0);
    LFS(0, R(30) + 2116);
    LFS(2, R(30) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 188);
    FS(2, F(31) - F(2));
    FS(1, F(31) - F(1));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    F(1) = frsp(F(1));
    FS(2, F(2) / F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(31) + 192);
    LFS(1, R(31) + 360);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(30) + AC_POS_Z, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_2 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 364);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        LFS(0, R(31) + 364);
        if (wm_fge(GM_PASS, 2, 0)) {
            LFS(0, R(31) + 368);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 1;
                skip_2 = 1;
            }
        }
        if (!skip_2) {
            LFS(0, R(31) + 368);
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(31) + 372);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 2;
                    skip_2 = 1;
                }
            }
            if (!skip_2) {
                R(0) = 3;
            }
        }
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + 344;
    LFS(1, R(3) + R(0));
    R(4) = R(31) + 328;
    LFS(3, R(4) + R(0));
    R(5) = R(31) + 312;
    LFS(2, R(5) + R(0));
    R(3) = R(30) + 1348;
    LFS(0, R(31) + 192);
    R(4) = 1320;
    STFS(R(30) + AC_ACCEL_Y, 1);
    R(5) = 0;
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(30) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B53208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5321Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1416);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B53230u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 20;
    R(0) = 1;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B53260: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_53260(GM_CTX) {
    return;
}

/* 0x80B53270: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 172, + 864, + 900, + 1280 */
static void ebl_53270(GM_CTX) {
    I2_FN(0x80B53270u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B532A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B532A8u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B532B0u, hle_doSpriteMovement);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1324);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B532C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 900);
            R(0) = R(0) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 900, R(0));
        }
        R(4) = 0x80430000u;
        R(3) = 0x80B70000u;
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, F_32);
        LFS(2, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(3) + F(2));
        FS(0, F(0) + F(2));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
    }
}

/* 0x80B53330: not read further (by use): calls fn_800AD9D0, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0; fields + 96, + 172, + 284, + 840, + 1280, + 3708, + 3712, + 3716 */
static void ebl_53330(GM_CTX) {
    I2_FN(0x80B53330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80B53350u, hle_fn_800AD9D0);
    R(3) = R(31);
    R(4) = R(31) + AC_POS_X;
    BL(0x80B5335Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    BL(0x80B53364u, hle_fn_800B30C0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1584);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5337Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + 3708, 1);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1580);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B53394u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FS(0, F(31) + F(1));
    R(3) = R(31);
    STFS(R(31) + 3724, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1584);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B533B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    R(3) = R(31);
    STFS(R(31) + 3712, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1580);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B533CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    FS(0, F(31) - F(1));
    R(3) = gm_u8(R(3) + R(8));
    R(0) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = 0x43300000u;
    R(7) = 0x80B70000u;
    R(3) = (int8_t)R(3);
    R(6) = R(3) ^ 0x80000000u;
    STFS(R(31) + 3728, 0);
    R(4) = R(31) + R(0);
    { uint32_t ea_ = (R(7) + 19712); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(6));
    R(3) = 0x80B70000u;
    LFS(2, R(4) + 3724);
    gm_set_u32(sp + 8, R(5));
    LFS(1, R(31) + AC_POS_X);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(2) - F(1));
    FS(3, F(0) - F(3));
    LFS(0, R(3) + 19624);
    FS(1, F(3) * F(1));
    if (wm_fle(GM_PASS, 1, 0)) {
        R(0) = R(8) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 0x80B70000u;
    R(4) = 0x80B70000u;
    LFS(0, F_0_1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, F_0_4CA8);
    R(3) = R(31) + R(0);
    LFS(1, R(3) + 3708);
    STFS(R(31) + AC_SPEED_MAX_X, 1);
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_ACCEL_F, 0);
    LFS(0, R(31) + 3724);
    STFS(R(31) + 3716, 0);
    LFS(3, R(31) + 3708);
    for (;;) {
        LFS(0, R(31) + 3708);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_ACCEL_F);
            LFS(0, R(31) + 3716);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(31) + 3716, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(31) + AC_ACCEL_F);
        LFS(0, R(31) + 3716);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(31) + 3716, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    LFS(0, R(31) + 3728);
    STFS(R(31) + 3720, 0);
    LFS(3, R(31) + 3712);
    for (;;) {
        LFS(0, R(31) + 3712);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_ACCEL_F);
            LFS(0, R(31) + 3720);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(31) + 3720, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(31) + AC_ACCEL_F);
        LFS(0, R(31) + 3720);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(31) + 3720, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(0) = 1;
    R(3) = EBL_DATA_1D68;
    R(3) = ld16(base, (R(3) + 92));
    st16(base, (R(31) + 1280), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B53560: a tail call to dGeomEnable (no StateID or vtable here refers to it) (by use) */
static void ebl_thunk_53560(GM_CTX) {
    hle_dGeomEnable(ctx, base); return;
}

/* 0x80B53570: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, checkHead__5dBc_cFUl ..; fields + 96, + 172, + 232, + 258, + 840, + 864, + 1280, + 2752 */
static void ebl_53570(GM_CTX) {
    I2_FN(0x80B53570u);
    NV_R(31, R(3));
    BL(0x80B53588u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B53590u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B53598u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B535A0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4CA8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B535C0u, hle_checkWall__5dBc_cFPf);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B535CCu, hle_checkHead__5dBc_cFUl);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B535F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B53604u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B53618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(31) + 840);
            R(4) = EBL_RO_4D68;
            R(3) = R(31) + AC_ANGLE_Z;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(5) = 128;
            R(4) = (int16_t)ld16(base, (R(4) + R(0)));
            BL(0x80B536D8u, hle_SmoothRotation__FPsss);
            R(0) = gm_u8(R(31) + 840);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80B70000u;
                LFS(1, R(31) + AC_SPEED_X);
                LFS(0, F_0_4CA8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    return;
                }
                R(3) = R(0) ^ 0x1u;
                R(0) = 1;
                gm_set_u8(R(31) + 840, (uint8_t)R(3));
                gm_set_u32(R(31) + 864, R(0));
                return;
            }
            R(3) = 0x80B70000u;
            LFS(1, R(31) + AC_SPEED_X);
            LFS(0, F_0_4CA8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                return;
            }
            R(3) = R(0) ^ 0x1u;
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(3));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EBL_SID_SHELLATK_ED;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B53750u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80B53648u, hle_SmoothRotation__FPsss);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 3716);
        if (!wm_fge(GM_PASS, 1, 0)) {
            skip_3 = 1;
        }
        if (!skip_3) {
            LFS(0, R(31) + 3712);
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            STFS(R(31) + AC_SPEED_MAX_X, 0);
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 3720);
        if (wm_fle(GM_PASS, 1, 0)) {
            LFS(0, R(31) + 3708);
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            STFS(R(31) + AC_SPEED_MAX_X, 0);
        }
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = 3;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B53770: not read further (by use): no calls; fields + 840 */
static void ebl_53770(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(0) = R(0) ^ 0x1u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    LFS(0, R(4) + 3708);
    STFS(R(3) + AC_SPEED_MAX_X, 0);
}

/* 0x80B53790: (empty; no StateID or vtable here refers to it) (by use) */
static void ebl_noop_53790(GM_CTX) {
    return;
}

/* 0x80B537A0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, SmoothRotation__FPsss; fields + 96, + 232, + 258, + 840, + 2752 */
static void ebl_537a0(GM_CTX) {
    I2_FN(0x80B537A0u);
    NV_R(31, R(3));
    BL(0x80B537B8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B537C0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B537C8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B537DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B537E4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4CA8);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(3) - 96;
    st16(base, (R(31) + 2752), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    R(3) = R(4) + R(3);
    st16(base, (R(31) + AC_ANGLE_Y), R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        st16(base, (R(31) + 2752), R(0));
    }
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80B53830u, hle_SmoothRotation__FPsss);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_X);
    R(4) = EBL_DATA_1D68;
    LFS(0, F_0_4CA8);
    LFS(2, R(4) + 88);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B53874u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(31) + 840);
        R(5) = D_8042C1A0;
        R(0) = gm_u8(R(5) + R(0));
        R(4) = D_803585C4;
        R(0) = (int8_t)R(0);
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        R(3) = R(31);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B538ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B538C0: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0; fields + 4 */
static void ebl_538c0(GM_CTX) {
    I2_FN(0x80B538C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80B538ECu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EBL_DATA_1E8C;
    BL(0x80B53910u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + FB_PARAM);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80B70000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1936));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) + 19712); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80B53958u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80B53970u, hle_fn_80241AA0);
    }
}

/* 0x80B53990: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ebl_sinit(GM_CTX) {
    I2_FN(0x80B53990u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    NV_R(28, EBL_BSS_C970);
    R(0) = gm_u8(R(28) + 576);
    NV_R(26, EBL_RO_4BE8);
    LFS(4, R(26) + 188);
    NV_R(29, EBL_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    LFS(3, R(26) + 416);
    NV_R(25, R(29) + 72);
    LFS(2, R(26) + 272);
    LFS(1, R(26) + 420);
    R(12) = 1104;
    LFS(0, R(26) + 424);
    R(10) = R(29) + 816;
    R(9) = 1097;
    R(11) = 1105;
    R(8) = 1106;
    R(7) = 1107;
    R(6) = 1098;
    R(5) = 1099;
    R(4) = 1100;
    R(3) = 1101;
    R(0) = 1102;
    STFS(sp + 64, 4);
    STFS(sp + 68, 3);
    STFS(R(25) + 20, 4);
    STFS(R(25) + 24, 3);
    STFS(sp + 56, 4);
    STFS(sp + 60, 2);
    STFS(R(25) + 28, 4);
    STFS(R(25) + 32, 2);
    STFS(sp + 48, 4);
    STFS(sp + 52, 1);
    STFS(R(25) + 36, 4);
    STFS(R(25) + 40, 1);
    STFS(sp + 40, 4);
    STFS(sp + 44, 0);
    STFS(R(25) + 44, 4);
    STFS(R(25) + 48, 0);
    gm_set_u32(R(29) + 816, R(12));
    gm_set_u32(R(10) + 8, R(11));
    gm_set_u32(R(10) + 16, R(9));
    gm_set_u32(R(10) + 24, R(8));
    gm_set_u32(R(10) + 32, R(9));
    gm_set_u32(R(10) + 40, R(7));
    gm_set_u32(R(10) + 48, R(6));
    gm_set_u32(R(10) + 56, R(5));
    gm_set_u32(R(10) + 64, R(4));
    gm_set_u32(R(10) + 72, R(3));
    gm_set_u32(R(10) + 80, R(9));
    gm_set_u32(R(10) + 88, R(0));
    gm_set_u32(R(10) + 96, R(9));
    gm_set_u32(R(10) + 104, R(9));
    gm_set_u32(R(10) + 112, R(9));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(26) + 240);
        R(3) = R(29) + 936;
        LFS(4, R(26) + 192);
        R(0) = 1;
        LFS(3, R(26) + 428);
        LFS(2, R(26) + 412);
        LFS(1, R(26) + 432);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(R(3) + 96, 4);
        STFS(R(3) + 100, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(R(3) + 104, 2);
        STFS(R(3) + 108, 1);
        STFS(sp + 16, 4);
        STFS(sp + 20, 0);
        STFS(R(3) + 112, 4);
        STFS(R(3) + 116, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(R(3) + 120, 0);
        STFS(R(3) + 124, 0);
        gm_set_u8(R(28) + 576, (uint8_t)R(0));
    }
    R(5) = R(29) + 3000;
    R(4) = R(29) + 3012;
    R(3) = R(29) + 3024;
    R(11) = gm_u32(R(29) + 3000);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(29) + 3324);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3012);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3024);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 360, R(11));
    gm_set_u32(sp + 364, R(10));
    gm_set_u32(sp + 368, R(9));
    gm_set_u32(sp + 372, R(8));
    gm_set_u32(sp + 376, R(7));
    gm_set_u32(sp + 380, R(6));
    gm_set_u32(sp + 384, R(5));
    gm_set_u32(sp + 388, R(4));
    gm_set_u32(sp + 392, R(0));
    BL(0x80B53B44u, hle_fn_4_34C40);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80B53B54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 384));
    R(12) = gm_u32(sp + 388);
    R(11) = gm_u32(sp + 392);
    NV_R(30, EBL_DATA_2814);
    R(10) = gm_u32(sp + 372);
    NV_R(31, 0x80B50000u);
    R(9) = gm_u32(sp + 376);
    R(4) = R(31) + 17056;
    R(8) = gm_u32(sp + 380);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 360);
    R(6) = gm_u32(sp + 364);
    R(0) = gm_u32(sp + 368);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B53BC0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3036;
    R(4) = R(29) + 3048;
    R(3) = R(29) + 3060;
    R(11) = gm_u32(R(29) + 3036);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3356);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3048);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3060);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 324, R(11));
    gm_set_u32(sp + 328, R(10));
    gm_set_u32(sp + 332, R(9));
    gm_set_u32(sp + 336, R(8));
    gm_set_u32(sp + 340, R(7));
    gm_set_u32(sp + 344, R(6));
    gm_set_u32(sp + 348, R(5));
    gm_set_u32(sp + 352, R(4));
    gm_set_u32(sp + 356, R(0));
    BL(0x80B53C1Cu, hle_fn_4_378D0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80B53C2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 348));
    R(12) = gm_u32(sp + 352);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 356);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 336);
    R(9) = gm_u32(sp + 340);
    R(8) = gm_u32(sp + 344);
    R(7) = gm_u32(sp + 324);
    R(6) = gm_u32(sp + 328);
    R(0) = gm_u32(sp + 332);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B53C8Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3072;
    R(4) = R(29) + 3084;
    R(3) = R(29) + 3096;
    R(11) = gm_u32(R(29) + 3072);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3392);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3084);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3096);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 288, R(11));
    gm_set_u32(sp + 292, R(10));
    gm_set_u32(sp + 296, R(9));
    gm_set_u32(sp + 300, R(8));
    gm_set_u32(sp + 304, R(7));
    gm_set_u32(sp + 308, R(6));
    gm_set_u32(sp + 312, R(5));
    gm_set_u32(sp + 316, R(4));
    gm_set_u32(sp + 320, R(0));
    BL(0x80B53CE8u, hle_fn_4_34C50);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80B53CF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 312));
    R(12) = gm_u32(sp + 316);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 320);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 300);
    R(9) = gm_u32(sp + 304);
    R(8) = gm_u32(sp + 308);
    R(7) = gm_u32(sp + 288);
    R(6) = gm_u32(sp + 292);
    R(0) = gm_u32(sp + 296);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B53D58u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3108;
    R(4) = R(29) + 3120;
    R(3) = R(29) + 3132;
    R(11) = gm_u32(R(29) + 3108);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3428);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3120);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3132);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 252, R(11));
    gm_set_u32(sp + 256, R(10));
    gm_set_u32(sp + 260, R(9));
    gm_set_u32(sp + 264, R(8));
    gm_set_u32(sp + 268, R(7));
    gm_set_u32(sp + 272, R(6));
    gm_set_u32(sp + 276, R(5));
    gm_set_u32(sp + 280, R(4));
    gm_set_u32(sp + 284, R(0));
    BL(0x80B53DB4u, hle_fn_4_34C60);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80B53DC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(25, gm_u32(sp + 276));
    R(12) = gm_u32(sp + 280);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 284);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 264);
    R(9) = gm_u32(sp + 268);
    R(8) = gm_u32(sp + 272);
    R(7) = gm_u32(sp + 252);
    R(6) = gm_u32(sp + 256);
    R(0) = gm_u32(sp + 260);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B53E24u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3144;
    R(4) = R(29) + 3156;
    R(3) = R(29) + 3168;
    R(11) = gm_u32(R(29) + 3144);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3464);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3156);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3168);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 216, R(11));
    gm_set_u32(sp + 220, R(10));
    gm_set_u32(sp + 224, R(9));
    gm_set_u32(sp + 228, R(8));
    gm_set_u32(sp + 232, R(7));
    gm_set_u32(sp + 236, R(6));
    gm_set_u32(sp + 240, R(5));
    gm_set_u32(sp + 244, R(4));
    gm_set_u32(sp + 248, R(0));
    BL(0x80B53E80u, hle_fn_4_378C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80B53E90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(25, gm_u32(sp + 240));
    R(12) = gm_u32(sp + 244);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 248);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 228);
    R(9) = gm_u32(sp + 232);
    R(8) = gm_u32(sp + 236);
    R(7) = gm_u32(sp + 216);
    R(6) = gm_u32(sp + 220);
    R(0) = gm_u32(sp + 224);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B53EF0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3180;
    R(4) = R(29) + 3192;
    R(3) = R(29) + 3204;
    R(11) = gm_u32(R(29) + 3180);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3504);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3192);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3204);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 180, R(11));
    gm_set_u32(sp + 184, R(10));
    gm_set_u32(sp + 188, R(9));
    gm_set_u32(sp + 192, R(8));
    gm_set_u32(sp + 196, R(7));
    gm_set_u32(sp + 200, R(6));
    gm_set_u32(sp + 204, R(5));
    gm_set_u32(sp + 208, R(4));
    gm_set_u32(sp + 212, R(0));
    BL(0x80B53F4Cu, hle_fn_4_34C70);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80B53F5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(25, gm_u32(sp + 204));
    R(12) = gm_u32(sp + 208);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 212);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 192);
    R(9) = gm_u32(sp + 196);
    R(8) = gm_u32(sp + 200);
    R(7) = gm_u32(sp + 180);
    R(6) = gm_u32(sp + 184);
    R(0) = gm_u32(sp + 188);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B53FBCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3216;
    R(4) = R(29) + 3228;
    R(3) = R(29) + 3240;
    R(11) = gm_u32(R(29) + 3216);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3548);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3228);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3240);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 144, R(11));
    gm_set_u32(sp + 148, R(10));
    gm_set_u32(sp + 152, R(9));
    gm_set_u32(sp + 156, R(8));
    gm_set_u32(sp + 160, R(7));
    gm_set_u32(sp + 164, R(6));
    gm_set_u32(sp + 168, R(5));
    gm_set_u32(sp + 172, R(4));
    gm_set_u32(sp + 176, R(0));
    BL(0x80B54018u, hle_fn_4_34C80);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80B54028u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(26, gm_u32(sp + 168));
    R(12) = gm_u32(sp + 172);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 176);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 156);
    R(9) = gm_u32(sp + 160);
    R(8) = gm_u32(sp + 164);
    R(7) = gm_u32(sp + 144);
    R(6) = gm_u32(sp + 148);
    R(0) = gm_u32(sp + 152);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 396, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B54088u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3252;
    R(4) = R(29) + 3264;
    R(3) = R(29) + 3276;
    R(11) = gm_u32(R(29) + 3252);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3592);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3264);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3276);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 108, R(11));
    gm_set_u32(sp + 112, R(10));
    gm_set_u32(sp + 116, R(9));
    gm_set_u32(sp + 120, R(8));
    gm_set_u32(sp + 124, R(7));
    gm_set_u32(sp + 128, R(6));
    gm_set_u32(sp + 132, R(5));
    gm_set_u32(sp + 136, R(4));
    gm_set_u32(sp + 140, R(0));
    BL(0x80B540E4u, hle_fn_4_378B0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80B540F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(27, gm_u32(sp + 132));
    R(12) = gm_u32(sp + 136);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 140);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 120);
    R(9) = gm_u32(sp + 124);
    R(8) = gm_u32(sp + 128);
    R(7) = gm_u32(sp + 108);
    R(6) = gm_u32(sp + 112);
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 460, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B54154u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3288;
    R(4) = R(29) + 3300;
    R(3) = R(29) + 3312;
    R(11) = gm_u32(R(29) + 3288);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3628);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3300);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3312);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 72, R(11));
    gm_set_u32(sp + 76, R(10));
    gm_set_u32(sp + 80, R(9));
    gm_set_u32(sp + 84, R(8));
    gm_set_u32(sp + 88, R(7));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(5));
    gm_set_u32(sp + 100, R(4));
    gm_set_u32(sp + 104, R(0));
    BL(0x80B541B0u, hle_fn_4_34C90);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x80B541C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(27, gm_u32(sp + 96));
    R(12) = gm_u32(sp + 100);
    R(4) = R(31) + 17056;
    R(11) = gm_u32(sp + 104);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 84);
    R(9) = gm_u32(sp + 88);
    R(8) = gm_u32(sp + 92);
    R(7) = gm_u32(sp + 72);
    R(6) = gm_u32(sp + 76);
    R(0) = gm_u32(sp + 80);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 524, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B54220u, __register_global_object_80B1CAC0);
    R(11) = sp + 432;
}

/* 0x80B54300: not read further (by use): no calls */
static void ebl_54300(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B54310: not read further (by use): no calls */
static void ebl_54310(GM_CTX) {
    R(3) = D_80358804;
}

/* 0x80B54320: not read further (by use): no calls */
static void ebl_54320(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B54610: the profile's build (EN_BOSS_LEMMY): new daEnBossLemmy_c, its constructor inlined (the vtable 0x80B82D40) */
static void en_build(GM_CTX) {
    I2_FN(0x80B54610u);
    R(3) = 4080;
    BL(0x80B54630u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80B54640u, hle_fn_800A88A0);
        R(3) = EN_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        NV_R(31, 0);
        NV_R(29, R(30) + 3780);
        gm_set_u32(R(30) + 3700, R(31));
        R(4) = EN_DATA_33B0;
        R(3) = R(29);
        gm_set_u32(R(30) + 3772, R(4));
        gm_set_u32(R(30) + 3776, R(30));
        BL(0x80B54670u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(29) + 276, R(31));
        R(3) = D_80310ED8;
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, (uint8_t)R(31));
        gm_set_u8(R(29) + 285, (uint8_t)R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(3));
    }
    R(3) = R(30);
}

/* 0x80B546C0: not read further (by use): no calls */
static void en_546c0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B546D0: not read further (by use): no calls */
static void en_546d0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B546E0: not read further (by use): no calls */
static void en_546e0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B546F0: not read further (by use): no calls */
static void en_546f0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B54700: not read further (by use): no calls */
static void en_54700(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B54710: not read further (by use): no calls */
static void en_54710(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B54720: not read further (by use): no calls */
static void en_54720(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B54730: not read further (by use): no calls */
static void en_54730(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B54740: not read further (by use): no calls */
static void en_54740(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80B54750: not read further (by use): calls fn_8016A000, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800B30C0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c ..; fields + 96, + 172, + 176, + 180, + 258, + 3768 */
static void en_54750(GM_CTX) {
    I2_FN(0x80B54750u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    LFS(5, R(3) + AC_POS_X);
    NV_R(29, EN_RO_4E20);
    LFS(4, R(3) + AC_POS_Y);
    LFS(0, R(29) + 212);
    NV_R(27, R(3));
    LFS(1, R(29) + 216);
    FS(2, F(5) - F(0));
    LFS(0, R(29) + 220);
    FS(1, F(1) + F(4));
    LFS(3, R(3) + AC_POS_Z);
    NV_R(30, 0);
    STFS(R(3) + 3704, 5);
    STFS(R(3) + 3708, 4);
    NV_R(28, EN_PROFILE);
    R(4) = R(27) + 3772;
    STFS(R(3) + 3712, 3);
    STFS(R(3) + 3716, 2);
    STFS(R(3) + 3720, 1);
    STFS(R(3) + 3724, 0);
    STFS(R(3) + 3736, 0);
    STFS(R(3) + 3732, 0);
    STFS(R(3) + 3744, 0);
    STFS(R(3) + 3740, 0);
    STFS(R(3) + 3752, 0);
    STFS(R(3) + 3748, 0);
    STFS(R(3) + 3764, 0);
    STFS(R(3) + 3760, 0);
    STFS(R(3) + 3756, 0);
    st16(base, (R(3) + 3768), R(30));
    R(3) = R(3) + 1540;
    BL(0x80B547E8u, hle_fn_8016A000);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(6, R(29) + 224);
    R(3) = R(27);
    LFS(5, R(29) + 220);
    R(4) = R(27) + AC_POS_X;
    LFS(4, R(29) + 228);
    LFS(3, R(29) + 232);
    LFS(2, F_80);
    LFS(1, F_256);
    LFS(0, R(29) + 236);
    STFS(R(27) + AC_SCALE_X, 6);
    STFS(R(27) + AC_SCALE_Y, 6);
    STFS(R(27) + AC_SCALE_Z, 6);
    STFS(R(27) + 800, 5);
    STFS(R(27) + 804, 4);
    STFS(R(27) + 792, 3);
    STFS(R(27) + 796, 4);
    STFS(R(27) + 808, 2);
    STFS(R(27) + 812, 1);
    STFS(R(27) + 208, 5);
    STFS(R(27) + 212, 0);
    STFS(R(27) + 216, 5);
    BL(0x80B54848u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(27) + 840, (uint8_t)R(3));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    st16(base, (R(27) + AC_ANGLE_Y), R(0));
    BL(0x80B54864u, hle_fn_800B30C0);
    NV_R(31, R(28) + 912);
    { uint32_t ea_ = (R(29) + 240); FU(2) = ld64(base, ea_); }
    LFS(0, R(31) + 80);
    R(9) = R(28) + 32;
    { uint32_t ea_ = (R(29) + 248); FU(1) = ld64(base, ea_); }
    R(8) = R(28) + 64;
    F(0) = F(2) * F(0);
    R(7) = R(28) + 180;
    R(6) = R(28) + 280;
    R(0) = R(28) + 432;
    R(4) = R(27);
    R(3) = R(27) + 328;
    F(0) = F(0) - F(1);
    R(5) = R(29) + 92;
    F(0) = frsp(F(0));
    STFS(R(27) + 2112, 0);
    LFS(0, R(31) + 80);
    F(0) = F(2) * F(0);
    gm_set_u32(R(27) + 1872, R(9));
    gm_set_u32(R(27) + 1876, R(8));
    F(0) = F(0) - F(1);
    gm_set_u32(R(27) + 1880, R(7));
    gm_set_u32(R(27) + 1884, R(6));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    gm_set_u32(R(27) + 1888, R(0));
    F(0) = frsp(F(0));
    STFS(R(27) + 2116, 0);
    BL(0x80B548D4u, hle_ActivePhysics_InitWithStruct);
    LFS(1, R(31) + 128);
    R(3) = R(27) + 328;
    LFS(0, R(31) + 124);
    STFS(R(27) + 356, 0);
    STFS(R(27) + 360, 1);
    LFS(1, R(31) + 136);
    LFS(0, R(31) + 132);
    STFS(R(27) + 364, 0);
    STFS(R(27) + 368, 1);
    BL(0x80B548FCu, hle_ActivePhysics_AddToList);
    R(4) = R(27);
    R(3) = R(27) + 492;
    R(5) = R(29) + 16;
    R(6) = R(29) + 0;
    R(7) = R(29) + 40;
    BL(0x80B54914u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(3) = R(27) + AC_POS_X;
    R(4) = R(27) + 3728;
    R(5) = 0;
    R(6) = 1;
    R(7) = -1;
    BL(0x80B5492Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    LFS(0, R(29) + 256);
    R(3) = R(27);
    STFS(R(27) + AC_POS_Z, 0);
    R(4) = 0;
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1620);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5494Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(27) + 3700, R(3));
    R(3) = R(27);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B54964u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B54974u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(29) + 260);
    R(3) = R(29) + 128;
    R(0) = R(28) + 792;
    gm_set_u32(R(27) + 2800, R(3));
    FS(1, F(2) * F(1));
    LFS(0, R(27) + AC_POS_Y);
    gm_set_u32(R(27) + 3692, R(0));
    R(11) = sp + 32;
    R(3) = 1;
    FS(0, F(0) + F(1));
    gm_set_u32(R(27) + 2772, R(30));
    STFS(R(27) + AC_POS_Y, 0);
    gm_set_u32(R(27) + 2768, R(30));
}

/* 0x80B549C0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, fn_80064C00, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi ..; fields + 1540, + 1704 (by use) */
static void en_createModel_49c0(GM_CTX) {
    I2_FN(0x80B549C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, EN_PROFILE);
    NV_R(29, R(3));
    R(5) = R(30) + 1072;
    R(6) = gm_u32(D_8042A038);
    R(4) = R(30) + 1088;
    R(3) = R(6) + 4;
    BL(0x80B549FCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1536, R(3));
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1088;
    BL(0x80B54A0Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1540;
    R(4) = sp + 44;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B54A30u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1540;
    BL(0x80B54A38u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1096;
    BL(0x80B54A44u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(29) + 1604;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B54A64u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1104;
    BL(0x80B54A70u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1704, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(29) + 1708;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 32, R(31));
    BL(0x80B54A98u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1704);
    R(3) = R(29) + 1708;
    gm_set_u32(sp + 48, R(0));
    R(4) = R(29) + 1540;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B54AB8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1120;
    BL(0x80B54AC4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1660;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 2;
    BL(0x80B54AE8u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1540);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B54B00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1660;
    R(4) = 0;
    R(5) = 0;
    BL(0x80B54B10u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1128;
    BL(0x80B54B1Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1752;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80B54B40u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1752;
    BL(0x80B54B48u, hle_fn_80064C00);
    R(3) = R(29) + 1536;
    R(4) = R(30) + 1140;
    BL(0x80B54B54u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1816;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80B54B74u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80B54B90: daEnBossLemmy_c::execute (vtable 0x80B82D40 + 0x20) */
static void en_execute(GM_CTX) {
    I2_FN(0x80B54B90u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B54BACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80B54BC0: daEnBossLemmy_c::deleteReady (vtable 0x80B82D40 + 0x38) */
static void en_deleteReady(GM_CTX) {
    return;
}

/* 0x80B54BD0: daEnBossLemmy_c::doDelete (vtable 0x80B82D40 + 0x14) */
static void en_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80B54BE0: not read further (by use): calls fn_800A9F70, search__7fBase_cF6ActorsP7fBase_c */
static void en_54be0(GM_CTX) {
    I2_FN(0x80B54BE0u);
    BL(0x80B54BFCu, hle_fn_800A9F70);
    R(3) = 264;
    R(4) = 0;
    BL(0x80B54C08u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(29, R(3));
    NV_R(30, 0x809A0000u);
    NV_R(31, 0x809A0000u);
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B54C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(30) - 23516;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B54C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(31) - 23580;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B54C60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = R(29);
        R(3) = 264;
        BL(0x80B54C6Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(29, R(3));
    }
}

/* 0x80B54CA0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void en_calcModel_4ca0(GM_CTX) {
    I2_FN(0x80B54CA0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80B54D00u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B54D14u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B54D28u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 88;
    LFS(2, R(31) + 228);
    FU(3) = FU(1);
    BL(0x80B54D3Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B54D4Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B54D60u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 40;
    LFS(2, R(31) + 264);
    FU(3) = FU(1);
    BL(0x80B54D74u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B54D84u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B54D98u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 124;
    BL(0x80B54DA4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1540;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B54DB0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1540;
    R(4) = 0;
    BL(0x80B54DBCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B54DE0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans, applyRotationY__4mMtxFPs, PSMTXConcat, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void en_calcModel_4de0(GM_CTX) {
    I2_FN(0x80B54DE0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80B54E40u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80B54E54u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80B54E68u, hle_applyRotationY__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 88;
    LFS(2, R(31) + 268);
    FU(3) = FU(1);
    BL(0x80B54E7Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80B54E8Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80B54EA0u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 220);
    R(3) = sp + 40;
    LFS(2, R(31) + 272);
    FU(3) = FU(1);
    BL(0x80B54EB4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80B54EC4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80B54ED8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1752;
    R(4) = R(30) + 124;
    BL(0x80B54EE4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1752;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80B54EF0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1752;
    R(4) = 0;
    BL(0x80B54EFCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80B54F20: not read further (by use): no calls */
static void en_54f20(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B54F30: not read further (by use): no calls */
static void en_54f30(GM_CTX) {
    { uint32_t ea_ = R(3) + 1752; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B54F40: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void en_54f40(GM_CTX) {
    I2_FN(0x80B54F40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1540;
    BL(0x80B54F64u, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 8;
    R(4) = 17;
    BL(0x80B54F74u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x80B54F80u, hle_fn_8016F130);
}

/* 0x80B54FA0: not read further (by use): calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 172, + 176 */
static void en_54fa0(GM_CTX) {
    I2_FN(0x80B54FA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80B54FBCu, hle_fn_80168400);
    R(3) = R(31) + 1540;
    R(5) = sp + 24;
    R(4) = 8;
    BL(0x80B54FCCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80B54FD8u, hle_fn_8016F130);
    LFS(3, sp + 12);
    R(3) = EN_DATA_2C10;
    LFS(1, sp + 8);
    LFS(2, R(3) + 128);
    LFS(0, R(3) + 124);
    FS(3, F(3) + F(2));
    LFS(2, R(31) + AC_POS_Y);
    FS(1, F(1) + F(0));
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 360, 2);
    STFS(R(31) + 356, 0);
    LFS(1, R(3) + 136);
    LFS(0, R(3) + 132);
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 1);
}

/* 0x80B55040: not read further (by use): no calls; fields + 1528 */
static void en_55040(GM_CTX) {
    I2_FN(0x80B55040u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = EN_DATA_2C10;
        R(0) = (int16_t)ld16(base, (R(3) + 84));
        gm_set_u32(R(31) + 1944, R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55098u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = EN_DATA_2C10;
        R(0) = (int16_t)ld16(base, (R(3) + 86));
        gm_set_u32(R(31) + 1944, R(0));
        return;
    }
    R(3) = EN_DATA_2C10;
    R(0) = (int16_t)ld16(base, (R(3) + 88));
    gm_set_u32(R(31) + 1944, R(0));
}

/* 0x80B550E0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 172, + 180, + 3728 */
static void en_550e0(GM_CTX) {
    I2_FN(0x80B550E0u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(0) = R(4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = EN_RO_4F38;
    R(4) = R(3);
    R(5) = gm_u32(R(5) + R(0));
    R(6) = sp + 8;
    LFS(0, R(3) + AC_POS_X);
    R(8) = 0;
    STFS(sp + 8, 0);
    LFS(0, R(3) + 3728);
    STFS(sp + 12, 0);
    LFS(0, R(3) + AC_POS_Z);
    R(3) = 266;
    STFS(sp + 16, 0);
    BL(0x80B55134u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 648);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B55158u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 12);
        LFS(0, sp + 8);
        FS(1, F(2) + F(1));
        STFS(sp + 12, 1);
        STFS(R(31) + 172, 0);
        LFS(0, sp + 12);
        STFS(R(31) + 176, 0);
        LFS(0, sp + 16);
        STFS(R(31) + 180, 0);
        R(3) = gm_u32(R(31) + 0);
    }
}

/* 0x80B551A0: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 1892, + 1908, + 1912, + 1916 */
static void en_551a0(GM_CTX) {
    I2_FN(0x80B551A0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(7) = 0;
    R(6) = sp + 8;
    R(8) = 0;
    R(5) = gm_u32(R(3) + 1892);
    LFS(0, R(3) + 1916);
    LFS(1, R(3) + 1912);
    LFS(2, R(3) + 1908);
    R(3) = 264;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80B551E0u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80B55210: not read further (by use): calls search__7fBase_cFUi; fields + 1904 */
static void en_55210(GM_CTX) {
    I2_FN(0x80B55210u);
    R(3) = gm_u32(R(3) + 1904);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80B55234u, hle_search__7fBase_cFUi);
    }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 640);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5524Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B55260: not read further (by use): calls getPlayer__9daPyMng_cFi, SmoothRotation__FPsss; fields + 172, + 840, + 1892 */
static void en_55260(GM_CTX) {
    I2_FN(0x80B55260u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1892);
    BL(0x80B5527Cu, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(31) + 840);
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_4 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 172);
        LFS(0, R(31) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_4 = 1;
        }
        if (!skip_4) {
            R(3) = EN_DATA_2C10;
            R(0) = (int16_t)ld16(base, (R(3) + 32));
            R(0) = (uint32_t)-(int32_t)R(0);
            R(4) = (int16_t)R(0);
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        LFS(1, R(3) + 172);
        LFS(0, R(31) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = EN_DATA_2C10;
            R(4) = (int16_t)ld16(base, (R(3) + 32));
        }
    }
    R(3) = R(31) + 3768;
    R(5) = EN_DATA_2C10;
    R(5) = (int16_t)ld16(base, (R(5) + 34));
    BL(0x80B552E4u, hle_SmoothRotation__FPsss);
}

/* 0x80B55300: not read further (by use): no calls */
static void en_55300(GM_CTX) {
    R(3) = EN_DATA_2C10;
    LFS(1, R(3) + 48);
}

/* 0x80B55310: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void en_55310(GM_CTX) {
    R(8) = EN_DATA_2C10;
    R(4) = R(3);
    LFS(1, R(8) + 128);
    R(7) = EN_RO_4E20;
    LFS(0, R(8) + 124);
    R(5) = R(7) + 16;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 0;
    R(7) = R(7) + 40;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 136);
    LFS(0, R(8) + 132);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B55360: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void en_55360(GM_CTX) {
    R(8) = EN_DATA_2C10;
    R(4) = R(3);
    LFS(1, R(8) + 144);
    R(7) = EN_RO_4E20;
    LFS(0, R(8) + 140);
    R(5) = R(7) + 64;
    STFS(R(3) + 356, 0);
    R(6) = R(7) + 52;
    R(7) = R(7) + 80;
    STFS(R(3) + 360, 1);
    LFS(1, R(8) + 152);
    LFS(0, R(8) + 148);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 1);
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base); return;
}

/* 0x80B553B0: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1540 (by use) */
static void en_setAnim_53b0(GM_CTX) {
    I2_FN(0x80B553B0u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_2D04;
    NV_R(31, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B553D4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1660;
    R(4) = R(31) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80B553F0u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(31) + 1540);
    R(3) = R(31) + 1540;
    R(4) = R(31) + 1660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55408u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B55420: not read further (by use): no calls; fields + 3700 */
static void en_55420(GM_CTX) {
    R(3) = gm_u32(R(3) + 3700);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    hle_search__7fBase_cFUi(ctx, base); return;
}

/* 0x80B55438: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_55438(GM_CTX) {
    return;
}

/* 0x80B55440: not read further (by use): no calls */
static void en_55440(GM_CTX) {
    R(3) = EN_DATA_2C10;
    LFS(1, R(3) + 92);
}

/* 0x80B55450: not read further (by use): no calls */
static void en_55450(GM_CTX) {
    R(3) = EN_DATA_2C10;
    LFS(1, R(3) + 96);
}

/* 0x80B55460: not read further (by use): no calls */
static void en_55460(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_2C10;
    R(0) = 0x43300000u;
    R(4) = (int16_t)ld16(base, (R(4) + 104));
    R(3) = 0x80B70000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(3) + 20288); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
}

/* 0x80B554A0: not read further (by use): no calls */
static void en_554a0(GM_CTX) {
    R(3) = EN_DATA_2C10;
    LFS(1, R(3) + 108);
}

/* 0x80B554B0: not read further (by use): calls fn_800A9190, en_55920; fields + 96, + 3768 */
static void en_554b0(GM_CTX) {
    I2_FN(0x80B554B0u);
    NV_R(31, R(3));
    BL(0x80B554C8u, hle_fn_800A9190);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B554DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ACF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B554FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 0;
    st16(base, (R(31) + 3768), R(0));
    R(3) = R(31);
    BL(0x80B5550Cu, hle_fn_4_38ED0);
}

/* 0x80B55520: not read further (by use): calls fn_800A9280, en_55920; fields + 96, + 3768 */
static void en_55520(GM_CTX) {
    I2_FN(0x80B55520u);
    NV_R(31, R(3));
    BL(0x80B55538u, hle_fn_800A9280);
    R(3) = R(31);
    BL(0x80B55540u, hle_fn_4_38ED0);
    R(0) = 0;
    st16(base, (R(31) + 3768), R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5555Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ACF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5557Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B55590: not read further (by use): calls en_55920, setFrameForEntry__Q23m3d8anmClrFfi, removeFromList__13ActivePhysicsFv, ScoreSet__11dScoreMng_cFP8dActor_cUliff, search__7fBase_cFUi, Delete__7fBase_cFv; fields + 96, + 1528, + 1904, + 3768 */
static void en_55590(GM_CTX) {
    I2_FN(0x80B55590u);
    R(0) = 60;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(R(3) + 2124, R(0));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B555C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80B555D8u, hle_fn_4_38ED0);
        R(4) = 0x80B70000u;
        R(3) = R(30) + 1660;
        LFS(1, F_0_4EFC);
        R(4) = 1;
        BL(0x80B555ECu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B55600u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 1948;
        BL(0x80B55608u, hle_removeFromList__13ActivePhysicsFv);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5561Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(6) = gm_u8(R(3) + 0);
        R(6) = (int8_t)R(6);
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(5) = 0x80430000u;
            LFS(1, DSCOREMNG_C_SMC_SCORE_X);
            LFS(2, DSCOREMNG_C_SMC_SCORE_Y);
            R(4) = R(30);
            R(3) = gm_u32(R(3) - 24496);
            R(5) = 5;
            BL(0x80B55650u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        R(3) = gm_u32(R(30) + 1904);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            BL(0x80B55668u, hle_search__7fBase_cFUi);
        }
        if (CMPS(R(3), 0) != 0) {
            BL(0x80B55674u, hle_Delete__7fBase_cFv);
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80358404;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B55690u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1624);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B556A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_8099ACF0;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B556C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = 0;
        st16(base, (R(30) + 3768), R(0));
    }
}

/* 0x80B556F0: not read further (by use): calls fn_800A9550, en_55920; fields + 96 */
static void en_556f0(GM_CTX) {
    I2_FN(0x80B556F0u);
    NV_R(31, R(3));
    BL(0x80B55708u, hle_fn_800A9550);
    R(3) = R(31);
    BL(0x80B55710u, hle_fn_4_38ED0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ACF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B55744u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B55760: not read further (by use): calls fn_800A9720, en_55920; fields + 96 */
static void en_55760(GM_CTX) {
    I2_FN(0x80B55760u);
    NV_R(31, R(3));
    BL(0x80B55778u, hle_fn_800A9720);
    R(3) = R(31);
    BL(0x80B55780u, hle_fn_4_38ED0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ACF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B557B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B557D0: not read further (by use): calls fn_800A9810, en_55920; fields + 96, + 3768 */
static void en_557d0(GM_CTX) {
    I2_FN(0x80B557D0u);
    NV_R(31, R(3));
    BL(0x80B557E8u, hle_fn_800A9810);
    R(3) = R(31);
    BL(0x80B557F0u, hle_fn_4_38ED0);
    R(0) = 0;
    st16(base, (R(31) + 3768), R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5580Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ACF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5582Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B55840: not read further (by use): calls fn_800A99D0, en_55920; fields + 96 */
static void en_55840(GM_CTX) {
    I2_FN(0x80B55840u);
    NV_R(31, R(3));
    BL(0x80B55858u, hle_fn_800A99D0);
    R(3) = R(31);
    BL(0x80B55860u, hle_fn_4_38ED0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55874u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ACF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B55894u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B558B0: not read further (by use): calls fn_800A9A90, en_55920; fields + 96, + 3768 */
static void en_558b0(GM_CTX) {
    I2_FN(0x80B558B0u);
    NV_R(31, R(3));
    BL(0x80B558C8u, hle_fn_800A9A90);
    R(3) = R(31);
    BL(0x80B558D0u, hle_fn_4_38ED0);
    R(0) = 0;
    st16(base, (R(31) + 3768), R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B558ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ACF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5590Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B55920: not read further (by use): no calls */
static void en_55920(GM_CTX) {
    { uint32_t ea_ = R(3) + 3780; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B55930: not read further (by use): no calls; fields + 3780 */
static void en_55930(GM_CTX) {
    R(12) = gm_u32(R(3) + 3780);
    R(4) = EN_DATA_2D10;
    R(6) = R(3) + 1908;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 3780;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B55960: not read further (by use): no calls; fields + 3780 */
static void en_55960(GM_CTX) {
    R(12) = gm_u32(R(3) + 3780);
    R(4) = EN_DATA_2D10;
    R(6) = R(3) + 1908;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 3780;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B55990: not read further (by use): no calls; fields + 1348, + 1528 */
static void en_55990(GM_CTX) {
    I2_FN(0x80B55990u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B559B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1333;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B559DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(4) = 1332;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B559FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B55A10: not read further (by use): no calls; fields + 490, + 916, + 1524, + 1940 */
static void en_55a10(GM_CTX) {
    I2_FN(0x80B55A10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1524);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55A48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_DEMOWAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 490);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + 1940);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = EN_SID_SHELLOUT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55ACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80B55B00: not read further (by use): no calls; fields + 1528 */
static void en_55b00(GM_CTX) {
    I2_FN(0x80B55B00u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B55B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EN_DATA_2C10;
        R(3) = (int16_t)ld16(base, (R(3) + 42));
    } else {
        R(3) = EN_DATA_2C10;
        R(3) = (int16_t)ld16(base, (R(3) + 44));
    }
}

/* 0x80B55BA0: not read further (by use): no calls; fields + 1528 */
static void en_55ba0(GM_CTX) {
    I2_FN(0x80B55BA0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B55BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = EN_DATA_2C10;
        R(3) = (int16_t)ld16(base, (R(3) + 36));
        return;
    }
    R(3) = gm_u32(R(30) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55C24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = EN_DATA_2C10;
        R(3) = (int16_t)ld16(base, (R(3) + 38));
        return;
    }
    R(3) = EN_DATA_2C10;
    R(3) = (int16_t)ld16(base, (R(3) + 40));
}

/* 0x80B55C60: not read further (by use): no calls */
static void en_55c60(GM_CTX) {
    R(3) = EN_DATA_2C10;
    LFS(1, R(3) + 68);
}

/* 0x80B55C70: not read further (by use): no calls */
static void en_55c70(GM_CTX) {
    R(4) = EN_DATA_2C10;
    LFS(0, R(4) + 72);
    STFS(R(3) + 2764, 0);
}

/* 0x80B55C90: not read further (by use): no calls */
static void en_55c90(GM_CTX) {
    R(4) = EN_DATA_2C10;
    LFS(0, R(4) + 52);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 56);
    STFS(R(3) + FB_PARAM, 0);
    LFS(0, R(4) + 60);
    STFS(R(3) + FB_PROF_NAME, 0);
}

/* 0x80B55CC0: not read further (by use): no calls */
static void en_55cc0(GM_CTX) {
    R(3) = EN_DATA_2C10;
    R(3) = (int16_t)ld16(base, (R(3) + 64));
}

/* 0x80B55CD0: not read further (by use): no calls */
static void en_55cd0(GM_CTX) {
    R(3) = EN_DATA_2C10;
    R(3) = (int16_t)ld16(base, (R(3) + 76));
}

/* 0x80B55CE0: not read further (by use): calls getUpdateRate__Q23m3d6banm_cFv, setUpdateRate__Q23m3d6banm_cFf */
static void en_55ce0(GM_CTX) {
    I2_FN(0x80B55CE0u);
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 1604;
    BL(0x80B55D08u, hle_getUpdateRate__Q23m3d6banm_cFv);
    cr_fcmp(ctx, 0, F(1), F(31));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_05);
        FS(1, F(1) - F(0));
        cr_fcmp(ctx, 0, F(1), F(31));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(31) + 1604;
            BL(0x80B55D50u, hle_setUpdateRate__Q23m3d6banm_cFf);
            return;
        }
        FU(1) = FU(31);
        R(3) = R(31) + 1604;
        BL(0x80B55D50u, hle_setUpdateRate__Q23m3d6banm_cFf);
        return;
    }
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_05);
        FS(1, F(1) + F(0));
        cr_fcmp(ctx, 0, F(1), F(31));
        if (CR_BIT(ctx, 1)) {
            FU(1) = FU(31);
        }
    }
    R(3) = R(31) + 1604;
    BL(0x80B55D50u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80B55D70: not read further (by use): no calls; fields + 1528 */
static void en_55d70(GM_CTX) {
    I2_FN(0x80B55D70u);
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55DA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 300);
        return;
    }
    R(3) = gm_u32(R(30) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55DC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 304);
        return;
    }
    LFS(1, R(31) + 308);
}

/* 0x80B55E00: not read further (by use): calls fn_800B30C0; fields + 172, + 840, + 2112, + 2116 */
static void en_55e00(GM_CTX) {
    I2_FN(0x80B55E00u);
    NV_R(31, R(3));
    BL(0x80B55E20u, hle_fn_800B30C0);
    LFS(0, R(31) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B55E2Cu, hle_fn_800B30C0);
    LFS(0, R(31) + 2116);
    R(0) = gm_u8(R(31) + 840);
    FS(2, F(0) + F(1));
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_POS_X);
        LFS(0, F_60);
        FS(0, F(31) - F(0));
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_POS_X);
    LFS(0, F_60);
    FS(0, F(0) + F(2));
    if (wm_fle(GM_PASS, 1, 0)) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80B55EB0: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 258, + 3768 (by use) */
static void en_setAnim_5eb0(GM_CTX) {
    I2_FN(0x80B55EB0u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_2D28;
    NV_R(30, EN_RO_4E20);
    NV_R(29, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B55EE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1604;
    R(4) = R(29) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B55EFCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 220);
    R(3) = R(29) + 1540;
    R(4) = R(29) + 1604;
    BL(0x80B55F0Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 224);
    R(3) = R(29) + 1604;
    BL(0x80B55F18u, hle_setUpdateRate__Q23m3d6banm_cFf);
    NV_R(31, 0);
    gm_set_u8(R(29) + 1074, (uint8_t)R(31));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55F34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 220);
    R(3) = R(29);
    LFS(0, R(30) + 316);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    BL(0x80B55F54u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = 1;
    R(5) = rotl32(R(3), 1) & 0x1FEu;
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(4) = D_8042C1A4;
    R(3) = R(29);
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    st16(base, (R(29) + 3768), R(31));
    st16(base, (R(29) + AC_ANGLE_Y), R(4));
    gm_set_u32(R(29) + 1940, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1432);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B55F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B55FB0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_55fb0(GM_CTX) {
    return;
}

/* 0x80B55FC0: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 236, + 1540 */
static void en_55fc0(GM_CTX) {
    I2_FN(0x80B55FC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B55FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B55FF0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B55FF8u, hle_doSpriteMovement);
    R(3) = 0x80B70000u;
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_3_7);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_DEMOFALL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5602Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B56040: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, getCurrentFrame__Q23m3d6banm_cFv, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, en_55d70, setUpdateRate__Q23m3d6banm_cFf ..; fields + 96, + 172, + 1280, + 3716 (by use) */
static void en_setAnim_6040(GM_CTX) {
    I2_FN(0x80B56040u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_2D30;
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B56070u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B5607Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FU(31) = FU(1);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B56098u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1540;
    LFS(1, F_3_4F64);
    R(4) = R(30) + 1604;
    BL(0x80B560ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30);
    BL(0x80B560B4u, hle_fn_4_39320);
    R(3) = R(30) + 1604;
    BL(0x80B560BCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(31);
    R(3) = R(30) + 1604;
    BL(0x80B560C8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B560DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099AB6C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B560FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(30) + 3716);
    LFS(0, R(30) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
    } else {
        R(0) = 0;
    }
    R(4) = 0x80B70000u;
    LFS(0, F_0_4EFC);
    R(3) = EN_DATA_2C10;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(0) = ld16(base, (R(3) + 12));
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80B56160: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_56160(GM_CTX) {
    return;
}

/* 0x80B56170: not read further (by use): calls querySomething__Q23m3d6fanm_cFv, en_55d70, en_55ce0, HandleXSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv ..; fields + 96, + 236, + 1280, + 1348, + 1540 */
static void en_56170(GM_CTX) {
    I2_FN(0x80B56170u);
    R(4) = 1339;
    R(5) = 0;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80B561B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 268);
    R(3) = R(30) + 1604;
    BL(0x80B561C0u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1342;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B561E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 328);
        R(3) = R(30) + 1604;
        BL(0x80B561F4u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1343;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B56218u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    R(4) = EN_DATA_2C10;
    LFS(31, R(4) + 24);
    BL(0x80B5622Cu, hle_fn_4_39320);
    FS(1, F(31) * F(1));
    R(3) = R(30);
    BL(0x80B56238u, hle_fn_4_39290);
    R(12) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5624Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B56254u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B5625Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B56264u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80B5628Cu, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 220);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B562B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B562C0u, hle_fn_800AA620);
    if (CMPS(R(3), 0) != 0) {
        R(0) = ld16(base, (R(30) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_CHASE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B562F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B56310: not read further (by use): no calls; fields + 840, + 1528 */
static void en_56310(GM_CTX) {
    I2_FN(0x80B56310u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56338u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80B80000u;
        LFS(3, F_2);
        skip_5 = 1;
    }
    if (!skip_5) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B56360u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = EN_DATA_2C10;
            LFS(3, R(3) + 4);
            skip_5 = 1;
        }
        if (!skip_5) {
            R(3) = EN_DATA_2C10;
            LFS(3, R(3) + 8);
        }
    }
    R(4) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(5) = 0x80B70000u;
    R(6) = 0x80B70000u;
    R(3) = 0x80B80000u;
    R(4) = (int8_t)R(4);
    LFS(2, F_0_4EFC);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    { uint32_t ea_ = (R(5) + 20288); FU(1) = ld64(base, ea_); }
    R(3) = R(3) + 11280;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    STFS(R(31) + AC_SPEED_X, 2);
    FS(0, F(0) - F(1));
    STFS(R(31) + AC_SPEED_Y, 2);
    FS(0, F(0) * F(3));
    STFS(R(31) + AC_SPEED_Z, 2);
    STFS(R(31) + AC_SPEED_MAX_X, 0);
    LFS(0, R(3) + 16);
    STFS(R(31) + AC_ACCEL_F, 0);
    STFS(R(31) + AC_SPEED_Y, 2);
}

/* 0x80B56400: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_56400(GM_CTX) {
    return;
}

/* 0x80B56410: not read further (by use): calls querySomething__Q23m3d6fanm_cFv, en_55d70, en_55ce0, HandleXSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 1348, + 1540 */
static void en_56410(GM_CTX) {
    I2_FN(0x80B56410u);
    R(4) = 1339;
    R(5) = 0;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80B5644Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 268);
    R(3) = R(30) + 1604;
    BL(0x80B56458u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1340;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5647Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 328);
        R(3) = R(30) + 1604;
        BL(0x80B5648Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1341;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B564B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    BL(0x80B564B8u, hle_fn_4_39320);
    R(3) = R(30);
    BL(0x80B564C0u, hle_fn_4_39290);
    R(12) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B564D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B564DCu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B564E4u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B564ECu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1616);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5651Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_CHASE_ED;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B56540u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B56560: not read further (by use): calls fn_800AA2A0; fields + 232, + 840 */
static void en_56560(GM_CTX) {
    I2_FN(0x80B56560u);
    gptr sp = gm_frame_sp;
    R(5) = 80;
    R(4) = EN_DATA_2C10;
    NV_R(31, R(3));
    R(0) = (int16_t)ld16(base, (R(4) + 22));
    if (CMPS(R(0), 0) > 0) {
        R(5) = R(0);
    }
    LFS(2, R(3) + 232);
    R(4) = R(5) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(4));
    FU(3) = FU(2) & ~0x8000000000000000ull;
    R(5) = 0x80B70000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = 2;
    { uint32_t ea_ = (R(5) + 20288); FU(1) = ld64(base, ea_); }
    R(4) = 0x80B70000u;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    F(3) = frsp(F(3));
    R(6) = gm_u8(R(3) + 840);
    R(5) = 0x80B80000u;
    FS(1, F(0) - F(1));
    LFS(0, R(4) + 20220);
    R(4) = R(6) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(4));
    R(4) = R(5) + 11280;
    FS(1, F(3) / F(1));
    STFS(R(3) + 244, 0);
    gm_set_u8(R(3) + 1656, (uint8_t)R(0));
    STFS(R(3) + 284, 1);
    LFS(1, F_2);
    LFS(0, R(4) + 116);
    FS(1, F(2) / F(1));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    FS(0, F(0) * F(1));
    STFS(R(3) + 284, 0);
    R(3) = R(31);
    BL(0x80B5660Cu, hle_fn_800AA2A0);
    gm_set_u32(R(31) + 1892, R(3));
}

/* 0x80B56630: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_56630(GM_CTX) {
    return;
}

/* 0x80B56640: not read further (by use): calls querySomething__Q23m3d6fanm_cFv, HandleXSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, en_55d70 ..; fields + 96, + 232, + 236, + 284, + 1348, + 1540 */
static void en_56640(GM_CTX) {
    I2_FN(0x80B56640u);
    R(4) = 1339;
    R(5) = 0;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80B56684u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 268);
    R(3) = R(30) + 1604;
    BL(0x80B56690u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1342;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B566B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 328);
        R(3) = R(30) + 1604;
        BL(0x80B566C4u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1343;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B566E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B566FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B56704u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B5670Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B56714u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80B5673Cu, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 220);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(3) = R(30);
    R(4) = EN_DATA_2C10;
    LFS(31, R(4) + 28);
    BL(0x80B56760u, hle_fn_4_39320);
    FS(1, F(31) * F(1));
    R(3) = R(30);
    BL(0x80B5676Cu, hle_fn_4_39290);
    R(3) = R(30);
    BL(0x80B56774u, hle_fn_4_38810);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B56798u, hle_fn_800AA620);
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, R(30) + AC_ACCEL_F);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + 220);
            R(3) = R(30);
            STFS(R(30) + AC_SPEED_X, 0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 1200);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B567D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_STOP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B567F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B56810: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 1280 (by use) */
static void en_setAnim_6810(GM_CTX) {
    I2_FN(0x80B56810u);
    gptr sp = gm_frame_sp;
    R(4) = EN_DATA_2CC8;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(3) = R(3) + 1536;
    BL(0x80B56840u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80B56858u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 332);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B56868u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 224);
    R(3) = R(30) + 1604;
    BL(0x80B56874u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56888u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099AB2C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B568A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(0, R(31) + 220);
    R(3) = 10;
    R(0) = 1;
    st16(base, (R(30) + 1280), R(3));
    STFS(R(30) + AC_SPEED_MAX_X, 0);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B568E0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_568e0(GM_CTX) {
    return;
}

/* 0x80B568F0: not read further (by use): calls HandleXSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, SmoothRotation__FPsss, en_55260; fields + 96, + 236, + 864, + 1280, + 1540 */
static void en_568f0(GM_CTX) {
    I2_FN(0x80B568F0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B5691Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B56924u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80B5692Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B56934u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, F_0_4EFC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80B56960u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(0, F_0_4EFC);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(30) + 3768;
            R(4) = 0;
            R(5) = 3072;
            BL(0x80B569BCu, hle_SmoothRotation__FPsss);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            NV_R(31, R(3));
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1152);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B569D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(31), 0) != 0) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 1200);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B569F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EN_SID_ATTACKBEGIN;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B56A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x80B56994u, hle_fn_4_38810);
    R(0) = ld16(base, (R(30) + 1280));
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = 2;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B56A30: not read further (by use): calls fn_800AC310; fields + 96 */
static void en_56a30(GM_CTX) {
    I2_FN(0x80B56A30u);
    NV_R(31, R(3));
    BL(0x80B56A48u, hle_fn_800AC310);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ABB0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B56A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B56A90: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_56a90(GM_CTX) {
    return;
}

/* 0x80B56AA0: a tail call to fn_800AC3A0 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_56aa0(GM_CTX) {
    hle_fn_800AC3A0(ctx, base); return;
}

/* 0x80B56AB0: not read further (by use): calls fn_800AC470, en_55930; fields + 96 */
static void en_56ab0(GM_CTX) {
    I2_FN(0x80B56AB0u);
    NV_R(31, R(3));
    BL(0x80B56AC8u, hle_fn_800AC470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ABF0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B56AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B56B04u, hle_fn_4_38EE0);
    }
}

/* 0x80B56B20: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_56b20(GM_CTX) {
    return;
}

/* 0x80B56B30: not read further (by use): calls fn_80166280, en_55960, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA2A0, fn_800AA400 ..; fields + 96, + 236, + 864, + 1540, + 1880, + 1896, + 1904 */
static void en_56b30(GM_CTX) {
    I2_FN(0x80B56B30u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B56B5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 1880);
    R(0) = gm_u32(R(3) + 16);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 1660;
        R(4) = 1;
        BL(0x80B56B78u, hle_fn_80166280);
    }
    R(3) = R(30);
    BL(0x80B56B80u, hle_fn_4_38F10);
    R(3) = R(30);
    BL(0x80B56B88u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B56B90u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, F_0_4EFC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30);
    BL(0x80B56BB8u, hle_fn_800AA2A0);
    gm_set_u32(R(30) + 1892, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80B56BDCu, hle_fn_800AA400);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1400);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(30) + 1904);
            if (CMPS(R(3), 0) == 0) {
                R(4) = 0;
            } else {
                BL(0x80B56C70u, hle_search__7fBase_cFUi);
                R(4) = R(3);
            }
            R(3) = R(30);
            BL(0x80B56C7Cu, hle_fn_800AA6A0);
            R(3) = gm_u32(R(30) + 1896);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 1896, R(0));
            if (!CR_BIT(ctx, 1)) {
                if (CMPS(R(31), 0) != 0) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80358344;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B56CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30);
    BL(0x80B56C10u, hle_fn_800AB650);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1228);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(30) + 1904, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1188);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56C44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)R(3);
    R(0) = 2;
    gm_set_u32(R(30) + 1896, R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B56CD0: not read further (by use): calls fn_800AC7A0; fields + 96 */
static void en_56cd0(GM_CTX) {
    I2_FN(0x80B56CD0u);
    NV_R(31, R(3));
    BL(0x80B56CE8u, hle_fn_800AC7A0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099AC30;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B56D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B56D30: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_56d30(GM_CTX) {
    return;
}

/* 0x80B56D40: not read further (by use): calls fn_800AC850, en_55960 */
static void en_56d40(GM_CTX) {
    I2_FN(0x80B56D40u);
    NV_R(31, R(3));
    BL(0x80B56D58u, hle_fn_800AC850);
    R(3) = R(31);
    BL(0x80B56D60u, hle_fn_4_38F10);
}

/* 0x80B56D80: not read further (by use): calls fn_800ACA40; fields + 96 */
static void en_56d80(GM_CTX) {
    I2_FN(0x80B56D80u);
    NV_R(31, R(3));
    BL(0x80B56D98u, hle_fn_800ACA40);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56DACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099AC70;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B56DCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B56DE0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_56de0(GM_CTX) {
    return;
}

/* 0x80B56DF0: a tail call to fn_800ACB00 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_56df0(GM_CTX) {
    hle_fn_800ACB00(ctx, base); return;
}

/* 0x80B56E00: not read further (by use): calls fn_800AD9D0, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; fields + 96, + 172, + 284, + 840, + 3716, + 3732, + 3736, + 3740 */
static void en_56e00(GM_CTX) {
    I2_FN(0x80B56E00u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    BL(0x80B56E24u, hle_fn_800AD9D0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1636);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56E38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    R(3) = R(30);
    R(4) = R(30) + AC_POS_X;
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(30) + 2760, R(0));
    BL(0x80B56E54u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1632);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(30) + 3732, 1);
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1628);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 3716);
    R(3) = R(30);
    FS(0, F(0) + F(1));
    STFS(R(30) + 3748, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1632);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56EA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    R(3) = R(30);
    STFS(R(30) + 3736, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1628);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B56EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 3716);
    R(0) = gm_u8(R(30) + 840);
    FS(2, F(0) - F(1));
    LFS(1, R(30) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 220);
    STFS(R(30) + 3752, 2);
    R(3) = R(30) + R(0);
    LFS(2, R(3) + 3748);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    LFS(0, R(31) + 216);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(30) + 840);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 840);
    LFS(2, R(31) + 220);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(31) + 336);
    R(3) = R(30) + R(0);
    LFS(1, R(3) + 3732);
    STFS(R(30) + AC_SPEED_MAX_X, 1);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_ACCEL_F, 0);
    LFS(0, R(30) + 3748);
    STFS(R(30) + 3740, 0);
    LFS(3, R(30) + 3732);
    for (;;) {
        LFS(0, R(30) + 3732);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + AC_ACCEL_F);
            LFS(0, R(30) + 3740);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(30) + 3740, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(30) + AC_ACCEL_F);
        LFS(0, R(30) + 3740);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(30) + 3740, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    LFS(0, R(30) + 3752);
    STFS(R(30) + 3744, 0);
    LFS(3, R(30) + 3736);
    for (;;) {
        LFS(0, R(30) + 3736);
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + AC_ACCEL_F);
            LFS(0, R(30) + 3744);
            FS(3, F(3) - F(1));
            FS(0, F(0) - F(3));
            cr_fcmp(ctx, 0, F(3), F(2));
            STFS(R(30) + 3744, 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP(); continue;
        }
        LFS(1, R(30) + AC_ACCEL_F);
        LFS(0, R(30) + 3744);
        FS(3, F(3) + F(1));
        FS(0, F(0) - F(3));
        cr_fcmp(ctx, 0, F(3), F(2));
        STFS(R(30) + 3744, 0);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B57010: a tail call to dGeomEnable (no StateID or vtable here refers to it) (by use) */
static void en_thunk_57010(GM_CTX) {
    hle_dGeomEnable(ctx, base); return;
}

/* 0x80B57020: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, checkWall__5dBc_cFPf, checkHead__5dBc_cFUl ..; fields + 96, + 172, + 232, + 236, + 258, + 840, + 864, + 2752 */
static void en_57020(GM_CTX) {
    I2_FN(0x80B57020u);
    NV_R(31, R(3));
    NV_R(30, EN_RO_4E20);
    BL(0x80B57044u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B5704Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B57054u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B5705Cu, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, R(30) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B57084u, hle_checkWall__5dBc_cFPf);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80B57090u, hle_checkHead__5dBc_cFUl);
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 2752));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1392);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B570B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1348);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B570C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B570DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_6 = 1;
        }
        if (!skip_6) {
            if (CMPS(R(0), 3) == 0) {
                R(0) = gm_u8(R(31) + 840);
                if (CMPS(R(0), 0) == 0) {
                    LFS(1, R(30) + 228);
                    LFS(0, R(31) + 3752);
                    LFS(2, R(31) + AC_POS_X);
                    FS(0, F(1) + F(0));
                    if (!wm_fge(GM_PASS, 2, 0)) {
                        return;
                    }
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EN_SID_SHELLATK_ED;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B57248u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                LFS(1, R(31) + 3748);
                LFS(0, R(30) + 228);
                LFS(2, R(31) + AC_POS_X);
                FS(0, F(1) - F(0));
                if (wm_fle(GM_PASS, 2, 0)) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = EN_SID_SHELLATK_ED;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80B57284u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                return;
            }
            return;
        }
    }
    if (!skip_6) {
        R(3) = R(31) + AC_ANGLE_Z;
        R(4) = 0;
        R(5) = 128;
        BL(0x80B5710Cu, hle_SmoothRotation__FPsss);
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(31) + AC_POS_X);
            LFS(0, R(31) + 3740);
            if (!wm_fge(GM_PASS, 1, 0)) {
                return;
            }
            LFS(0, R(31) + 3736);
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            STFS(R(31) + AC_SPEED_MAX_X, 0);
            return;
        }
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 3744);
        if (!wm_fle(GM_PASS, 1, 0)) {
            return;
        }
        LFS(0, R(31) + 3732);
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
        STFS(R(31) + AC_SPEED_MAX_X, 0);
        return;
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = R(30) + 340;
    R(3) = R(31) + AC_ANGLE_Z;
    R(5) = 128;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(0)));
    BL(0x80B57184u, hle_SmoothRotation__FPsss);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_SPEED_X);
        LFS(0, R(30) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_7 = 1;
        }
        if (!skip_7) {
            R(3) = gm_u32(R(31) + 2760);
            R(4) = R(0) ^ 0x1u;
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(4));
            R(3) = R(3) - 1;
            gm_set_u32(R(31) + 2760, R(3));
            gm_set_u32(R(31) + 864, R(0));
            skip_7 = 1;
        }
    }
    if (!skip_7) {
        LFS(1, R(31) + AC_SPEED_X);
        LFS(0, R(30) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = gm_u32(R(31) + 2760);
            R(4) = R(0) ^ 0x1u;
            R(0) = 1;
            gm_set_u8(R(31) + 840, (uint8_t)R(4));
            R(3) = R(3) - 1;
            gm_set_u32(R(31) + 2760, R(3));
            gm_set_u32(R(31) + 864, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 2760);
    if (CMPS(R(0), 0) > 0) {
        return;
    }
    R(0) = 3;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80B572A0: not read further (by use): no calls; fields + 840 */
static void en_572a0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(0) = R(0) ^ 0x1u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    LFS(0, R(4) + 3732);
    STFS(R(3) + AC_SPEED_MAX_X, 0);
}

/* 0x80B572C0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_572c0(GM_CTX) {
    return;
}

/* 0x80B572D0: not read further (by use): calls HandleXSpeed, HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, SmoothRotation__FPsss; fields + 96, + 232, + 236, + 258, + 840, + 2752 */
static void en_572d0(GM_CTX) {
    I2_FN(0x80B572D0u);
    NV_R(31, R(3));
    BL(0x80B572E8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80B572F0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B572F8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5730Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x80B57314u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_4EFC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2752));
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = R(3) - 96;
    st16(base, (R(31) + 2752), R(0));
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    R(3) = R(4) + R(3);
    st16(base, (R(31) + AC_ANGLE_Y), R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        st16(base, (R(31) + 2752), R(0));
    }
    R(3) = R(31) + AC_ANGLE_Z;
    R(4) = 0;
    R(5) = 128;
    BL(0x80B5736Cu, hle_SmoothRotation__FPsss);
    R(3) = 0x80B70000u;
    LFS(1, R(31) + AC_SPEED_X);
    R(4) = EN_DATA_2C10;
    LFS(0, F_0_4EFC);
    LFS(2, R(4) + 100);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    cr_fcmp(ctx, 0, F(1), F(2));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1312);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B573B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(31) + 840);
        R(5) = D_8042C1A0;
        R(0) = gm_u8(R(5) + R(0));
        R(4) = EN_SID_SHELLOUT;
        R(0) = (int8_t)R(0);
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        R(3) = R(31);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B573E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B57400: not read further (by use): calls fn_800ADCE0; fields + 96 */
static void en_57400(GM_CTX) {
    I2_FN(0x80B57400u);
    R(4) = 1;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1620);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57428u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(31) + 3700, R(3));
    R(3) = R(31);
    BL(0x80B57434u, hle_fn_800ADCE0);
}

/* 0x80B57450: a tail call to fn_800ADE40 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_57450(GM_CTX) {
    hle_fn_800ADE40(ctx, base); return;
}

/* 0x80B57460: not read further (by use): calls querySomething__Q23m3d6fanm_cFv, HandleYSpeed, doSpriteMovement, fn_800AA4F0, checkFootEnm__5dBc_cFv, setUpdateRate__Q23m3d6banm_cFf ..; fields + 96, + 236, + 864, + 1540, + 1752, + 1940 */
static void en_57460(GM_CTX) {
    I2_FN(0x80B57460u);
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    LFS(1, R(31) + 344);
    R(3) = R(3) + 1604;
    BL(0x80B5748Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1640);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B574A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        STFS(R(30) + AC_SPEED_Y, 1);
    }
    R(12) = gm_u32(R(30) + 1540);
    R(3) = R(30) + 1540;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B574C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1752);
    R(3) = R(30) + 1752;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B574D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B574DCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B574E4u, hle_doSpriteMovement);
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_8 = 0;
    int skip_9 = 0;
    int skip_10 = 0;
    int skip_11 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_8 = 1;
        }
        if (!skip_8) {
            if (CMPS(R(0), 3) == 0) {
                skip_9 = 1;
            }
            if (!skip_9) {
                if (CMPS(R(0), 4) == 0) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    skip_11 = 1;
                }
            }
        }
    }
    if (!skip_11) {
        if (!skip_10) {
            if (!skip_9) {
                if (!skip_8) {
                    R(0) = gm_u32(R(30) + 1940);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 1284);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B5752Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = R(30) + 1604;
                        BL(0x80B57534u, hle_querySomething__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(30) + 1940);
                            R(0) = R(0) | 0x1u;
                            gm_set_u32(R(30) + 1940, R(0));
                        }
                    }
                    R(0) = gm_u32(R(30) + 1940);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 1288);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B57568u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = R(30) + 1604;
                        BL(0x80B57570u, hle_querySomething__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(30) + 1940);
                            R(0) = R(0) & 0xFFFFFFFDu;
                            gm_set_u32(R(30) + 1940, R(0));
                        }
                    }
                    R(0) = gm_u32(R(30) + 1940);
                    if (CMPS(R(0), 1) == 0) {
                        R(3) = R(30);
                        BL(0x80B57598u, hle_fn_800AA4F0);
                        R(0) = 2;
                        gm_set_u32(R(30) + 864, R(0));
                    }
                    R(3) = R(30) + 492;
                    BL(0x80B575A8u, hle_checkFootEnm__5dBc_cFv);
                    if (CMPS(R(3), 0) == 0) {
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        LFS(1, R(30) + AC_SPEED_Y);
                        LFS(0, R(31) + 220);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            skip_11 = 1;
                        }
                        if (!skip_11) {
                            STFS(R(30) + AC_SPEED_Y, 0);
                            skip_11 = 1;
                        }
                    }
                }
                if (!skip_11) {
                    LFS(1, R(31) + 312);
                    R(3) = R(30) + 1604;
                    BL(0x80B575D4u, hle_querySomething__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(31) + 220);
                        R(3) = R(30) + 1604;
                        BL(0x80B575E8u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 1624);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B575FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        LFS(1, R(31) + 220);
                        R(3) = R(3) + 1412;
                        BL(0x80B57608u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(3) = gm_u32(R(30) + 864);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(30) + 864, R(0));
                    }
                    R(3) = R(30) + 492;
                    BL(0x80B5761Cu, hle_checkFootEnm__5dBc_cFv);
                    if (CMPS(R(3), 0) == 0) {
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        LFS(1, R(30) + AC_SPEED_Y);
                        LFS(0, R(31) + 220);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            skip_11 = 1;
                        }
                        if (!skip_11) {
                            STFS(R(30) + AC_SPEED_Y, 0);
                            skip_11 = 1;
                        }
                    }
                }
            }
            if (!skip_11) {
                R(3) = R(30) + 492;
                BL(0x80B57644u, hle_checkFootEnm__5dBc_cFv);
                if (CMPS(R(3), 0) == 0) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    LFS(1, R(30) + AC_SPEED_Y);
                    LFS(0, R(31) + 220);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        STFS(R(30) + AC_SPEED_Y, 0);
                        R(3) = R(30) + 1604;
                        LFS(1, R(31) + 224);
                        BL(0x80B5766Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 1624);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80B57680u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        LFS(1, R(31) + 224);
                        R(3) = R(3) + 1412;
                        BL(0x80B5768Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(3) = gm_u32(R(30) + 864);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(30) + 864, R(0));
                        skip_11 = 1;
                    }
                }
            }
        }
        if (!skip_11) {
            R(3) = R(30) + 492;
            BL(0x80B576A4u, hle_checkFootEnm__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(30) + AC_SPEED_Y);
                LFS(0, R(31) + 220);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    STFS(R(30) + AC_SPEED_Y, 0);
                }
            }
            R(3) = R(30) + 1604;
            BL(0x80B576C8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 1200);
                ctx->ctr = R(12);
                { ctx->lr = 0x80B576E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = EN_SID_ATTACKBEGIN;
                ctx->ctr = R(12);
                { ctx->lr = 0x80B57700u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1292);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57714u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 1396);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B57730u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1424);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57744u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B57760: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, getCurrentFrame__Q23m3d6banm_cFv, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setCurrentFrame__Q23m3d6fanm_cFf, setUpdateRate__Q23m3d6banm_cFf ..; fields + 96, + 258, + 840, + 1888 (by use) */
static void en_setAnim_7760(GM_CTX) {
    I2_FN(0x80B57760u);
    gptr sp = gm_frame_sp;
    NV_R(30, EN_RO_4E20);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1888);
    if (CMPS(R(4), 0) != 0) {
        R(4) = gm_u32(R(4) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(3) + 1536;
            BL(0x80B577ACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(31, R(3));
            R(3) = R(29) + 1604;
            BL(0x80B577B8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            FU(31) = FU(1);
            gm_set_u32(sp + 8, R(31));
            R(3) = R(29) + 1604;
            R(4) = R(29) + 1540;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80B577D4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(30) + 332);
            R(3) = R(29) + 1540;
            R(4) = R(29) + 1604;
            BL(0x80B577E4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            FU(1) = FU(31);
            R(3) = R(29) + 1604;
            BL(0x80B577F0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(30) + 224);
            R(3) = R(29) + 1604;
            BL(0x80B577FCu, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
    }
    LFS(0, R(30) + 220);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_X, 0);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    BL(0x80B57818u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1312);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57830u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = gm_u8(R(29) + 840);
    R(4) = D_8042C1A0;
    R(0) = 1;
    R(4) = gm_u8(R(4) + R(5));
    gm_set_u32(R(29) + 1940, R(0));
    R(0) = (int8_t)R(4);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(29);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57868u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099AD2C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B57888u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B578B0: a tail call to fn_800AE500 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_578b0(GM_CTX) {
    hle_fn_800AE500(ctx, base); return;
}

/* 0x80B578C0: a tail call to fn_800AE510 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_578c0(GM_CTX) {
    hle_fn_800AE510(ctx, base); return;
}

/* 0x80B578D0: not read further (by use): calls fn_800AE580; fields + 96 */
static void en_578d0(GM_CTX) {
    I2_FN(0x80B578D0u);
    NV_R(31, R(3));
    BL(0x80B578E8u, hle_fn_800AE580);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B578FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099AD6C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5791Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B57930: a tail call to fn_800AE660 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_57930(GM_CTX) {
    hle_fn_800AE660(ctx, base); return;
}

/* 0x80B57940: a tail call to fn_800AE670 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_57940(GM_CTX) {
    hle_fn_800AE670(ctx, base); return;
}

/* 0x80B57950: not read further (by use): calls fn_800AE750; fields + 96 */
static void en_57950(GM_CTX) {
    I2_FN(0x80B57950u);
    NV_R(31, R(3));
    BL(0x80B57968u, hle_fn_800AE750);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5797Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ADAC;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B5799Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B579B0: a tail call to fn_800AE820 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_579b0(GM_CTX) {
    hle_fn_800AE820(ctx, base); return;
}

/* 0x80B579C0: a tail call to fn_800AE830 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_579c0(GM_CTX) {
    hle_fn_800AE830(ctx, base); return;
}

/* 0x80B579D0: not read further (by use): calls fn_800AE8B0; fields + 96 */
static void en_579d0(GM_CTX) {
    I2_FN(0x80B579D0u);
    NV_R(31, R(3));
    BL(0x80B579E8u, hle_fn_800AE8B0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B579FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099ADEC;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B57A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B57A30: a tail call to fn_800AE990 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_57a30(GM_CTX) {
    hle_fn_800AE990(ctx, base); return;
}

/* 0x80B57A40: not read further (by use): calls fn_800AE9A0, querySomething__Q23m3d6fanm_cFv; fields + 1348 */
static void en_57a40(GM_CTX) {
    I2_FN(0x80B57A40u);
    NV_R(31, R(3));
    BL(0x80B57A58u, hle_fn_800AE9A0);
    R(4) = 0x80B70000u;
    R(3) = R(31) + 1604;
    LFS(1, F_17);
    BL(0x80B57A68u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1604;
        LFS(1, F_58);
        BL(0x80B57A80u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = 1348;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57AA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80B57AC0: not read further (by use): calls fn_800AEAA0; fields + 96 */
static void en_57ac0(GM_CTX) {
    I2_FN(0x80B57AC0u);
    NV_R(31, R(3));
    BL(0x80B57AD8u, hle_fn_800AEAA0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1624);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = D_8099AE2C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B57B0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B57B20: a tail call to fn_800AEB70 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_57b20(GM_CTX) {
    hle_fn_800AEB70(ctx, base); return;
}

/* 0x80B57B30: a tail call to fn_800AEB80 (no StateID or vtable here refers to it) (by use) */
static void en_thunk_57b30(GM_CTX) {
    hle_fn_800AEB80(ctx, base); return;
}

/* 0x80B57B40: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 1888 (by use) */
static void en_setAnim_7b40(GM_CTX) {
    I2_FN(0x80B57B40u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B70000u;
    R(0) = 0x43300000u;
    R(4) = EN_DATA_2C10;
    { uint32_t ea_ = (R(6) + 20288); FU(1) = ld64(base, ea_); }
    NV_R(30, R(3));
    R(5) = (int16_t)ld16(base, (R(4) + 112));
    gm_set_u32(sp + 16, R(0));
    R(5) = R(5) ^ 0x80000000u;
    R(4) = gm_u32(R(3) + 1888);
    gm_set_u32(sp + 20, R(5));
    R(3) = R(3) + 1536;
    R(4) = gm_u32(R(4) + 20);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x80B57B9Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B57BB4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B57BC4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1604;
    LFS(1, F_1_4F00);
    BL(0x80B57BD4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(30) + 1888);
    R(3) = R(30) + 1536;
    R(4) = gm_u32(R(4) + 20);
    BL(0x80B57BE4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1704, R(3));
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1708;
    R(7) = 1;
    BL(0x80B57C04u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1540;
    LFS(1, F_0_4EFC);
    R(4) = R(30) + 1708;
    BL(0x80B57C18u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 20224);
    R(3) = R(30) + 1708;
    R(4) = 0;
    BL(0x80B57C28u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80B57C50: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_57c50(GM_CTX) {
    return;
}

/* 0x80B57C60: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv; fields + 96, + 236, + 1540, + 1708 */
static void en_57c60(GM_CTX) {
    I2_FN(0x80B57C60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B57C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1708);
    R(3) = R(31) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57C9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80B57CA4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80B57CACu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80B57CB4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_4EFC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SPEED_Y, 0);
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = EN_SID_DEMOFALLED;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B57CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B57D10: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv ..; fields + 96, + 1348, + 1888 (by use) */
static void en_setAnim_7d10(GM_CTX) {
    I2_FN(0x80B57D10u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(3) = R(3) + 1536;
    R(4) = gm_u32(R(4) + 24);
    BL(0x80B57D40u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x80B57D58u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1604;
    BL(0x80B57D68u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 224);
    R(3) = R(30) + 1604;
    BL(0x80B57D74u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(30) + 1888);
    R(3) = R(30) + 1536;
    R(4) = gm_u32(R(4) + 24);
    BL(0x80B57D84u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1704, R(3));
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1708;
    R(7) = 1;
    BL(0x80B57DA4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, R(31) + 220);
    R(3) = R(30) + 1540;
    R(4) = R(30) + 1708;
    BL(0x80B57DB4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 224);
    R(3) = R(30) + 1708;
    R(4) = 0;
    BL(0x80B57DC4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(0, R(31) + 220);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    LFS(1, R(31) + 224);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1360);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = 1349;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57E08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    R(3) = gm_u32(R(3) + 24);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 980, R(0));
    }
    LFS(0, R(31) + 356);
    R(0) = 1;
    STFS(R(30) + AC_POS_Z, 0);
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B57E50: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_57e50(GM_CTX) {
    return;
}

/* 0x80B57E60: not read further (by use): calls HandleYSpeed, doSpriteMovement, querySomething__Q23m3d6fanm_cFv, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, fn_800AA5D0; fields + 96, + 236, + 864, + 1280, + 1348, + 1540, + 1708 */
static void en_57e60(GM_CTX) {
    I2_FN(0x80B57E60u);
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B57E94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1708);
    R(3) = R(30) + 1708;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B57EB0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B57EB8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1436);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B57ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 360);
    R(3) = R(30) + 1604;
    BL(0x80B57ED8u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        LFS(1, R(31) + 224);
        R(12) = gm_u32(R(12) + 1360);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B57EF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1350;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B57F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, R(31) + 364);
        R(3) = R(30) + 1604;
        BL(0x80B57F24u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            LFS(1, R(31) + 224);
            R(12) = gm_u32(R(12) + 1360);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B57F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = 1351;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80B57F60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    BL(0x80B57F68u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 25280);
                R(3) = gm_u32(R(3) + 24);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 996);
                    R(0) = R(0) | 0x1u;
                    gm_set_u32(R(3) + 996, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1604;
    BL(0x80B57FA4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30);
    BL(0x80B57FB4u, hle_fn_800AA5D0);
    R(0) = 2;
    st16(base, (R(30) + 1280), R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B58010: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 288, + 900, + 1888 (by use) */
static void en_setAnim_8010(GM_CTX) {
    I2_FN(0x80B58010u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1888);
    R(3) = R(3) + 1536;
    R(4) = gm_u32(R(4) + 28);
    BL(0x80B58038u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1604;
    R(4) = R(30) + 1540;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80B58050u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80B70000u);
    R(3) = R(30) + 1540;
    LFS(1, F_0_4EFC);
    R(4) = R(30) + 1604;
    BL(0x80B58064u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80B70000u;
    R(3) = R(30) + 1604;
    LFS(1, F_1_4F00);
    BL(0x80B58074u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(30) + AC_PROPERTIES);
    R(0) = 1;
    LFS(0, R(31) + 20220);
    R(3) = gm_u32(R(30) + 900);
    R(4) = R(4) | 0x8u;
    STFS(R(30) + AC_SPEED_X, 0);
    R(3) = R(3) | 0x3u;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + AC_PROPERTIES, R(4));
    gm_set_u32(R(30) + 900, R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80B580C0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_580c0(GM_CTX) {
    return;
}

/* 0x80B580D0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv, querySomething__Q23m3d6fanm_cFv; fields + 96, + 236, + 1348, + 1540 */
static void en_580d0(GM_CTX) {
    I2_FN(0x80B580D0u);
    NV_R(31, EN_RO_4E20);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B58104u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B5810Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B58114u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1412);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B58128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    BL(0x80B58130u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 220);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 1604;
    BL(0x80B58154u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = EN_SID_DEMOESCAPE_READY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80B58178u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 368);
    R(3) = R(30) + 1604;
    BL(0x80B58188u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1352;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B581ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 372);
    R(3) = R(30) + 1604;
    BL(0x80B581BCu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = 1353;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B581E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80B58200: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 1876, + 2764 (by use) */
static void en_setAnim_8200(GM_CTX) {
    I2_FN(0x80B58200u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(4) = gm_u32(R(4) + 0);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(3) + 1536;
        BL(0x80B5822Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 1604;
        R(4) = R(31) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B58244u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80B70000u;
        R(3) = R(31) + 1540;
        LFS(1, F_8_4F08);
        R(4) = R(31) + 1604;
        BL(0x80B58258u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 2764);
        R(3) = R(31) + 1604;
        BL(0x80B58264u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80B70000u;
    R(0) = 0;
    LFS(0, F_0_4EFC);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x80B582A0: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_582a0(GM_CTX) {
    return;
}

/* 0x80B582B0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, fn_800AA620, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 236, + 1540 */
static void en_582b0(GM_CTX) {
    I2_FN(0x80B582B0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1540);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1540;
    { ctx->lr = 0x80B582DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80B582E4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80B582ECu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80B582F4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80B70000u;
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, F_0_4EFC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1220);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B58328u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x80B58338u, hle_fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + 1604;
    BL(0x80B58344u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = EN_SID_DEMOESCAPE_JUMP;
            ctx->ctr = R(12);
            { ctx->lr = 0x80B58370u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80B58390: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, fn_800B30C0; fields + 96, + 172, + 1280, + 1348, + 1876, + 2112, + 2116 (by use) */
static void en_setAnim_8390(GM_CTX) {
    I2_FN(0x80B58390u);
    gptr sp = gm_frame_sp;
    NV_R(31, EN_RO_4E20);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1876);
    R(0) = gm_u32(R(4) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 12);
        R(3) = R(3) + 1536;
        BL(0x80B583D8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1604;
        R(4) = R(29) + 1540;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80B583F0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 220);
        R(3) = R(29) + 1540;
        R(4) = R(29) + 1604;
        BL(0x80B58400u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 224);
        R(3) = R(29) + 1604;
        BL(0x80B5840Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    BL(0x80B58410u, hle_fn_800B30C0);
    LFS(0, R(29) + 2112);
    FS(31, F(0) + F(1));
    BL(0x80B5841Cu, hle_fn_800B30C0);
    LFS(0, R(29) + 2116);
    LFS(2, R(29) + AC_POS_X);
    FS(1, F(0) + F(1));
    LFS(0, R(31) + 224);
    FS(2, F(31) - F(2));
    FS(1, F(31) - F(1));
    FU(2) = FU(2) & ~0x8000000000000000ull;
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    F(1) = frsp(F(1));
    FS(2, F(2) / F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    }
    LFS(0, R(31) + 220);
    LFS(1, R(31) + 256);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(29) + AC_POS_Z, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    int skip_12 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 424);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            NV_R(30, 0);
            skip_12 = 1;
        }
    }
    if (!skip_12) {
        LFS(0, R(31) + 424);
        if (wm_fge(GM_PASS, 2, 0)) {
            LFS(0, R(31) + 428);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 1);
                skip_12 = 1;
            }
        }
        if (!skip_12) {
            LFS(0, R(31) + 428);
            if (wm_fge(GM_PASS, 2, 0)) {
                LFS(0, R(31) + 432);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    NV_R(30, 2);
                    skip_12 = 1;
                }
            }
            if (!skip_12) {
                NV_R(30, 3);
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1320);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B584E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + 408;
    LFS(1, R(5) + R(6));
    R(3) = R(31) + 392;
    LFS(3, R(3) + R(6));
    R(4) = R(31) + 376;
    LFS(2, R(4) + R(6));
    R(0) = 20;
    LFS(0, R(31) + 220);
    R(3) = R(29) + 1348;
    st16(base, (R(29) + 1280), R(0));
    R(4) = 1354;
    R(5) = 0;
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 3);
    STFS(R(29) + AC_SPEED_Z, 0);
    R(12) = gm_u32(R(29) + 1348);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B58538u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1416);
    ctx->ctr = R(12);
    { ctx->lr = 0x80B5854Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80B58580: (empty; no StateID or vtable here refers to it) (by use) */
static void en_noop_58580(GM_CTX) {
    return;
}

/* 0x80B58590: not read further (by use): calls HandleYSpeed, doSpriteMovement; fields + 96, + 172, + 864, + 900, + 1280 */
static void en_58590(GM_CTX) {
    I2_FN(0x80B58590u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1540; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B585C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80B585C8u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80B585D0u, hle_doSpriteMovement);
        R(0) = ld16(base, (R(31) + 1280));
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 900);
            R(0) = R(0) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + 900, R(0));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1324);
        ctx->ctr = R(12);
        { ctx->lr = 0x80B585FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        R(3) = 0x80B70000u;
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, F_48);
        LFS(2, R(4) + 64);
        LFS(3, R(4) + 56);
        LFS(1, R(31) + AC_POS_X);
        FS(2, F(3) + F(2));
        FS(0, F(0) + F(2));
        if (wm_fge(GM_PASS, 1, 0)) {
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
        }
    }
}

/* 0x80B58650: not read further (by use): calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0; fields + 4 */
static void en_58650(GM_CTX) {
    I2_FN(0x80B58650u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80B58684u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = EN_DATA_2D38;
    BL(0x80B586A8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(4) = gm_u32(R(30) + FB_PARAM);
        R(5) = 0x43300000u;
        R(6) = 0x80B70000u;
        gm_set_u32(sp + 24, R(5));
        R(7) = (int16_t)ld16(base, (R(4) + 1936));
        R(3) = R(31);
        R(0) = (int16_t)ld16(base, (R(4) + 3768));
        R(4) = sp + 8;
        R(7) = ((int32_t)R(7) * 90);
        gm_set_u32(sp + 32, R(5));
        { uint32_t ea_ = (R(6) + 20288); FU(1) = ld64(base, ea_); }
        { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(5) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(5)) + (0) + ctx->xer_ca; R(5) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = ((int32_t)R(0) * 90);
        R(5) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(5));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        FS(31, F(0) - F(1));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(30, F(0) - F(1));
        BL(0x80B58714u, hle_fn_80241710);
        LFS(1, sp + 16);
        R(3) = R(31);
        LFS(0, sp + 12);
        R(4) = sp + 8;
        FS(1, F(1) + F(31));
        FS(0, F(0) + F(30));
        STFS(sp + 16, 1);
        STFS(sp + 12, 0);
        BL(0x80B58738u, hle_fn_80241AA0);
    }
}

/* 0x80B58760: not read further (by use): no calls; fields + 96 */
static void en_58760(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = EN_SID_CHASE_ST;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80B58780: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void en_sinit(GM_CTX) {
    I2_FN(0x80B58780u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 896;
    NV_R(28, EN_BSS_CBB8);
    R(0) = gm_u8(R(28) + 1408);
    NV_R(27, EN_RO_4E20);
    LFS(4, R(27) + 224);
    NV_R(29, EN_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    LFS(3, R(27) + 332);
    NV_R(26, R(29) + 64);
    LFS(2, R(27) + 316);
    LFS(1, R(27) + 464);
    NV_R(25, 1145);
    LFS(0, R(27) + 468);
    R(11) = R(29) + 792;
    R(8) = 1097;
    R(12) = 1146;
    R(10) = 1147;
    R(9) = 1148;
    R(7) = 1149;
    R(6) = 1136;
    R(5) = 1139;
    R(4) = 1141;
    R(3) = 1142;
    R(0) = 1143;
    STFS(sp + 64, 4);
    STFS(sp + 68, 3);
    STFS(R(26) + 20, 4);
    STFS(R(26) + 24, 3);
    STFS(sp + 56, 4);
    STFS(sp + 60, 2);
    STFS(R(26) + 28, 4);
    STFS(R(26) + 32, 2);
    STFS(sp + 48, 4);
    STFS(sp + 52, 1);
    STFS(R(26) + 36, 4);
    STFS(R(26) + 40, 1);
    STFS(sp + 40, 4);
    STFS(sp + 44, 0);
    STFS(R(26) + 44, 4);
    STFS(R(26) + 48, 0);
    gm_set_u32(R(29) + 792, R(25));
    gm_set_u32(R(11) + 8, R(12));
    gm_set_u32(R(11) + 16, R(10));
    gm_set_u32(R(11) + 24, R(9));
    gm_set_u32(R(11) + 32, R(8));
    gm_set_u32(R(11) + 40, R(7));
    gm_set_u32(R(11) + 48, R(6));
    gm_set_u32(R(11) + 56, R(5));
    gm_set_u32(R(11) + 64, R(4));
    gm_set_u32(R(11) + 72, R(3));
    gm_set_u32(R(11) + 80, R(8));
    gm_set_u32(R(11) + 88, R(0));
    gm_set_u32(R(11) + 96, R(8));
    gm_set_u32(R(11) + 104, R(8));
    gm_set_u32(R(11) + 112, R(8));
    if (CR_BIT(ctx, 2)) {
        LFS(4, R(27) + 220);
        R(3) = R(29) + 912;
        LFS(2, R(27) + 436);
        R(0) = 1;
        LFS(1, R(27) + 268);
        LFS(3, R(27) + 472);
        LFS(0, R(27) + 232);
        STFS(sp + 32, 4);
        STFS(sp + 36, 3);
        STFS(R(3) + 124, 4);
        STFS(R(3) + 128, 3);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(R(3) + 132, 2);
        STFS(R(3) + 136, 1);
        STFS(sp + 16, 4);
        STFS(sp + 20, 2);
        STFS(R(3) + 140, 4);
        STFS(R(3) + 144, 2);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(R(3) + 148, 0);
        STFS(R(3) + 152, 1);
        gm_set_u8(R(28) + 1408, (uint8_t)R(0));
    }
    R(5) = R(29) + 3040;
    R(4) = R(29) + 3052;
    R(3) = R(29) + 3064;
    R(11) = gm_u32(R(29) + 3040);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(29) + 3832);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3052);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3064);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 828, R(11));
    gm_set_u32(sp + 832, R(10));
    gm_set_u32(sp + 836, R(9));
    gm_set_u32(sp + 840, R(8));
    gm_set_u32(sp + 844, R(7));
    gm_set_u32(sp + 848, R(6));
    gm_set_u32(sp + 852, R(5));
    gm_set_u32(sp + 856, R(4));
    gm_set_u32(sp + 860, R(0));
    BL(0x80B58938u, hle_fn_4_37C70);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80B58948u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 852));
    R(12) = gm_u32(sp + 856);
    R(11) = gm_u32(sp + 860);
    NV_R(30, EN_DATA_3AB0);
    R(10) = gm_u32(sp + 840);
    NV_R(31, 0x80B60000u);
    R(9) = gm_u32(sp + 844);
    R(4) = R(31) - 25872;
    R(8) = gm_u32(sp + 848);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 828);
    R(6) = gm_u32(sp + 832);
    R(0) = gm_u32(sp + 836);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B589B4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3076;
    R(4) = R(29) + 3088;
    R(3) = R(29) + 3100;
    R(11) = gm_u32(R(29) + 3076);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3868);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3088);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3100);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 792, R(11));
    gm_set_u32(sp + 796, R(10));
    gm_set_u32(sp + 800, R(9));
    gm_set_u32(sp + 804, R(8));
    gm_set_u32(sp + 808, R(7));
    gm_set_u32(sp + 812, R(6));
    gm_set_u32(sp + 816, R(5));
    gm_set_u32(sp + 820, R(4));
    gm_set_u32(sp + 824, R(0));
    BL(0x80B58A10u, hle_fn_4_37C80);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80B58A20u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(sp + 816));
    R(12) = gm_u32(sp + 820);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 824);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 804);
    R(9) = gm_u32(sp + 808);
    R(8) = gm_u32(sp + 812);
    R(7) = gm_u32(sp + 792);
    R(6) = gm_u32(sp + 796);
    R(0) = gm_u32(sp + 800);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B58A80u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3112;
    R(4) = R(29) + 3124;
    R(3) = R(29) + 3136;
    R(11) = gm_u32(R(29) + 3112);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3900);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3124);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3136);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 756, R(11));
    gm_set_u32(sp + 760, R(10));
    gm_set_u32(sp + 764, R(9));
    gm_set_u32(sp + 768, R(8));
    gm_set_u32(sp + 772, R(7));
    gm_set_u32(sp + 776, R(6));
    gm_set_u32(sp + 780, R(5));
    gm_set_u32(sp + 784, R(4));
    gm_set_u32(sp + 788, R(0));
    BL(0x80B58ADCu, hle_fn_4_37C90);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80B58AECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(sp + 780));
    R(12) = gm_u32(sp + 784);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 788);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 768);
    R(9) = gm_u32(sp + 772);
    R(8) = gm_u32(sp + 776);
    R(7) = gm_u32(sp + 756);
    R(6) = gm_u32(sp + 760);
    R(0) = gm_u32(sp + 764);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B58B4Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3148;
    R(4) = R(29) + 3160;
    R(3) = R(29) + 3172;
    R(11) = gm_u32(R(29) + 3148);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3936);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3160);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3172);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 720, R(11));
    gm_set_u32(sp + 724, R(10));
    gm_set_u32(sp + 728, R(9));
    gm_set_u32(sp + 732, R(8));
    gm_set_u32(sp + 736, R(7));
    gm_set_u32(sp + 740, R(6));
    gm_set_u32(sp + 744, R(5));
    gm_set_u32(sp + 748, R(4));
    gm_set_u32(sp + 752, R(0));
    BL(0x80B58BA8u, hle_fn_4_37CA0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80B58BB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(25, gm_u32(sp + 744));
    R(12) = gm_u32(sp + 748);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 752);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 732);
    R(9) = gm_u32(sp + 736);
    R(8) = gm_u32(sp + 740);
    R(7) = gm_u32(sp + 720);
    R(6) = gm_u32(sp + 724);
    R(0) = gm_u32(sp + 728);
    gm_set_u32(R(3) + 12, R(25));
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
    BL(0x80B58C18u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3184;
    R(4) = R(29) + 3196;
    R(3) = R(29) + 3208;
    R(11) = gm_u32(R(29) + 3184);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 3968);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3196);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3208);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 684, R(11));
    gm_set_u32(sp + 688, R(10));
    gm_set_u32(sp + 692, R(9));
    gm_set_u32(sp + 696, R(8));
    gm_set_u32(sp + 700, R(7));
    gm_set_u32(sp + 704, R(6));
    gm_set_u32(sp + 708, R(5));
    gm_set_u32(sp + 712, R(4));
    gm_set_u32(sp + 716, R(0));
    BL(0x80B58C74u, hle_fn_4_3D1C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x80B58C84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(25, gm_u32(sp + 708));
    R(12) = gm_u32(sp + 712);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 716);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 696);
    R(9) = gm_u32(sp + 700);
    R(8) = gm_u32(sp + 704);
    R(7) = gm_u32(sp + 684);
    R(6) = gm_u32(sp + 688);
    R(0) = gm_u32(sp + 692);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B58CE4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3220;
    R(4) = R(29) + 3232;
    R(3) = R(29) + 3244;
    R(11) = gm_u32(R(29) + 3220);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4008);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3232);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3244);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 648, R(11));
    gm_set_u32(sp + 652, R(10));
    gm_set_u32(sp + 656, R(9));
    gm_set_u32(sp + 660, R(8));
    gm_set_u32(sp + 664, R(7));
    gm_set_u32(sp + 668, R(6));
    gm_set_u32(sp + 672, R(5));
    gm_set_u32(sp + 676, R(4));
    gm_set_u32(sp + 680, R(0));
    BL(0x80B58D40u, hle_fn_4_3D1B0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x80B58D50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(25, gm_u32(sp + 672));
    R(12) = gm_u32(sp + 676);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 680);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 660);
    R(9) = gm_u32(sp + 664);
    R(8) = gm_u32(sp + 668);
    R(7) = gm_u32(sp + 648);
    R(6) = gm_u32(sp + 652);
    R(0) = gm_u32(sp + 656);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B58DB0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3256;
    R(4) = R(29) + 3268;
    R(3) = R(29) + 3280;
    R(11) = gm_u32(R(29) + 3256);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4048);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3268);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3280);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 612, R(11));
    gm_set_u32(sp + 616, R(10));
    gm_set_u32(sp + 620, R(9));
    gm_set_u32(sp + 624, R(8));
    gm_set_u32(sp + 628, R(7));
    gm_set_u32(sp + 632, R(6));
    gm_set_u32(sp + 636, R(5));
    gm_set_u32(sp + 640, R(4));
    gm_set_u32(sp + 644, R(0));
    BL(0x80B58E0Cu, hle_fn_4_3D1A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80B58E1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(25, gm_u32(sp + 636));
    R(12) = gm_u32(sp + 640);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 644);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 624);
    R(9) = gm_u32(sp + 628);
    R(8) = gm_u32(sp + 632);
    R(7) = gm_u32(sp + 612);
    R(6) = gm_u32(sp + 616);
    R(0) = gm_u32(sp + 620);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 396, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B58E7Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3292;
    R(4) = R(29) + 3304;
    R(3) = R(29) + 3316;
    R(11) = gm_u32(R(29) + 3292);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4080);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3304);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3316);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 576, R(11));
    gm_set_u32(sp + 580, R(10));
    gm_set_u32(sp + 584, R(9));
    gm_set_u32(sp + 588, R(8));
    gm_set_u32(sp + 592, R(7));
    gm_set_u32(sp + 596, R(6));
    gm_set_u32(sp + 600, R(5));
    gm_set_u32(sp + 604, R(4));
    gm_set_u32(sp + 608, R(0));
    BL(0x80B58ED8u, hle_fn_4_3D190);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x80B58EE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(25, gm_u32(sp + 600));
    R(12) = gm_u32(sp + 604);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 608);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 588);
    R(9) = gm_u32(sp + 592);
    R(8) = gm_u32(sp + 596);
    R(7) = gm_u32(sp + 576);
    R(6) = gm_u32(sp + 580);
    R(0) = gm_u32(sp + 584);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 460, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B58F48u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3328;
    R(4) = R(29) + 3340;
    R(3) = R(29) + 3352;
    R(11) = gm_u32(R(29) + 3328);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4116);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3340);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3352);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 540, R(11));
    gm_set_u32(sp + 544, R(10));
    gm_set_u32(sp + 548, R(9));
    gm_set_u32(sp + 552, R(8));
    gm_set_u32(sp + 556, R(7));
    gm_set_u32(sp + 560, R(6));
    gm_set_u32(sp + 564, R(5));
    gm_set_u32(sp + 568, R(4));
    gm_set_u32(sp + 572, R(0));
    BL(0x80B58FA4u, hle_fn_4_3D180);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x80B58FB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(25, gm_u32(sp + 564));
    R(12) = gm_u32(sp + 568);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 572);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 552);
    R(9) = gm_u32(sp + 556);
    R(8) = gm_u32(sp + 560);
    R(7) = gm_u32(sp + 540);
    R(6) = gm_u32(sp + 544);
    R(0) = gm_u32(sp + 548);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 524, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B59014u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3364;
    R(4) = R(29) + 3376;
    R(3) = R(29) + 3388;
    R(11) = gm_u32(R(29) + 3364);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4152);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3376);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3388);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 504, R(11));
    gm_set_u32(sp + 508, R(10));
    gm_set_u32(sp + 512, R(9));
    gm_set_u32(sp + 516, R(8));
    gm_set_u32(sp + 520, R(7));
    gm_set_u32(sp + 524, R(6));
    gm_set_u32(sp + 528, R(5));
    gm_set_u32(sp + 532, R(4));
    gm_set_u32(sp + 536, R(0));
    BL(0x80B59070u, hle_fn_4_37CB0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 588;
    BL(0x80B59080u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 588;
    NV_R(25, gm_u32(sp + 528));
    R(12) = gm_u32(sp + 532);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 536);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 516);
    R(9) = gm_u32(sp + 520);
    R(8) = gm_u32(sp + 524);
    R(7) = gm_u32(sp + 504);
    R(6) = gm_u32(sp + 508);
    R(0) = gm_u32(sp + 512);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 588, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B590E0u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3400;
    R(4) = R(29) + 3412;
    R(3) = R(29) + 3424;
    R(11) = gm_u32(R(29) + 3400);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4192);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3412);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3424);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 468, R(11));
    gm_set_u32(sp + 472, R(10));
    gm_set_u32(sp + 476, R(9));
    gm_set_u32(sp + 480, R(8));
    gm_set_u32(sp + 484, R(7));
    gm_set_u32(sp + 488, R(6));
    gm_set_u32(sp + 492, R(5));
    gm_set_u32(sp + 496, R(4));
    gm_set_u32(sp + 500, R(0));
    BL(0x80B5913Cu, hle_fn_4_3D170);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 652;
    BL(0x80B5914Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 652;
    NV_R(25, gm_u32(sp + 492));
    R(12) = gm_u32(sp + 496);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 500);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 480);
    R(9) = gm_u32(sp + 484);
    R(8) = gm_u32(sp + 488);
    R(7) = gm_u32(sp + 468);
    R(6) = gm_u32(sp + 472);
    R(0) = gm_u32(sp + 476);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 652, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B591ACu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3436;
    R(4) = R(29) + 3448;
    R(3) = R(29) + 3460;
    R(11) = gm_u32(R(29) + 3436);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4228);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3448);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3460);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 432, R(11));
    gm_set_u32(sp + 436, R(10));
    gm_set_u32(sp + 440, R(9));
    gm_set_u32(sp + 444, R(8));
    gm_set_u32(sp + 448, R(7));
    gm_set_u32(sp + 452, R(6));
    gm_set_u32(sp + 456, R(5));
    gm_set_u32(sp + 460, R(4));
    gm_set_u32(sp + 464, R(0));
    BL(0x80B59208u, hle_fn_4_3D160);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 716;
    BL(0x80B59218u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 716;
    NV_R(25, gm_u32(sp + 456));
    R(12) = gm_u32(sp + 460);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 464);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 444);
    R(9) = gm_u32(sp + 448);
    R(8) = gm_u32(sp + 452);
    R(7) = gm_u32(sp + 432);
    R(6) = gm_u32(sp + 436);
    R(0) = gm_u32(sp + 440);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 716, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B59278u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3472;
    R(4) = R(29) + 3484;
    R(3) = R(29) + 3496;
    R(11) = gm_u32(R(29) + 3472);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4264);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3484);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3496);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 396, R(11));
    gm_set_u32(sp + 400, R(10));
    gm_set_u32(sp + 404, R(9));
    gm_set_u32(sp + 408, R(8));
    gm_set_u32(sp + 412, R(7));
    gm_set_u32(sp + 416, R(6));
    gm_set_u32(sp + 420, R(5));
    gm_set_u32(sp + 424, R(4));
    gm_set_u32(sp + 428, R(0));
    BL(0x80B592D4u, hle_fn_4_3D150);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 780;
    BL(0x80B592E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 780;
    NV_R(25, gm_u32(sp + 420));
    R(12) = gm_u32(sp + 424);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 428);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 408);
    R(9) = gm_u32(sp + 412);
    R(8) = gm_u32(sp + 416);
    R(7) = gm_u32(sp + 396);
    R(6) = gm_u32(sp + 400);
    R(0) = gm_u32(sp + 404);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 780, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B59344u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3508;
    R(4) = R(29) + 3520;
    R(3) = R(29) + 3532;
    R(11) = gm_u32(R(29) + 3508);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4300);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3520);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3532);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 360, R(11));
    gm_set_u32(sp + 364, R(10));
    gm_set_u32(sp + 368, R(9));
    gm_set_u32(sp + 372, R(8));
    gm_set_u32(sp + 376, R(7));
    gm_set_u32(sp + 380, R(6));
    gm_set_u32(sp + 384, R(5));
    gm_set_u32(sp + 388, R(4));
    gm_set_u32(sp + 392, R(0));
    BL(0x80B593A0u, hle_fn_4_3D140);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 844;
    BL(0x80B593B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 844;
    NV_R(25, gm_u32(sp + 384));
    R(12) = gm_u32(sp + 388);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 392);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 372);
    R(9) = gm_u32(sp + 376);
    R(8) = gm_u32(sp + 380);
    R(7) = gm_u32(sp + 360);
    R(6) = gm_u32(sp + 364);
    R(0) = gm_u32(sp + 368);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 844, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B59410u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3544;
    R(4) = R(29) + 3556;
    R(3) = R(29) + 3568;
    R(11) = gm_u32(R(29) + 3544);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4336);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3556);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3568);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 324, R(11));
    gm_set_u32(sp + 328, R(10));
    gm_set_u32(sp + 332, R(9));
    gm_set_u32(sp + 336, R(8));
    gm_set_u32(sp + 340, R(7));
    gm_set_u32(sp + 344, R(6));
    gm_set_u32(sp + 348, R(5));
    gm_set_u32(sp + 352, R(4));
    gm_set_u32(sp + 356, R(0));
    BL(0x80B5946Cu, hle_fn_4_3D130);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 908;
    BL(0x80B5947Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 908;
    NV_R(25, gm_u32(sp + 348));
    R(12) = gm_u32(sp + 352);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 356);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 336);
    R(9) = gm_u32(sp + 340);
    R(8) = gm_u32(sp + 344);
    R(7) = gm_u32(sp + 324);
    R(6) = gm_u32(sp + 328);
    R(0) = gm_u32(sp + 332);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 908, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B594DCu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3580;
    R(4) = R(29) + 3592;
    R(3) = R(29) + 3604;
    R(11) = gm_u32(R(29) + 3580);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4376);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3592);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3604);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 288, R(11));
    gm_set_u32(sp + 292, R(10));
    gm_set_u32(sp + 296, R(9));
    gm_set_u32(sp + 300, R(8));
    gm_set_u32(sp + 304, R(7));
    gm_set_u32(sp + 308, R(6));
    gm_set_u32(sp + 312, R(5));
    gm_set_u32(sp + 316, R(4));
    gm_set_u32(sp + 320, R(0));
    BL(0x80B59538u, hle_fn_4_3D120);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 972;
    BL(0x80B59548u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 972;
    NV_R(25, gm_u32(sp + 312));
    R(12) = gm_u32(sp + 316);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 320);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 300);
    R(9) = gm_u32(sp + 304);
    R(8) = gm_u32(sp + 308);
    R(7) = gm_u32(sp + 288);
    R(6) = gm_u32(sp + 292);
    R(0) = gm_u32(sp + 296);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 972, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B595A8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3616;
    R(4) = R(29) + 3628;
    R(3) = R(29) + 3640;
    R(11) = gm_u32(R(29) + 3616);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4416);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3628);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3640);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 252, R(11));
    gm_set_u32(sp + 256, R(10));
    gm_set_u32(sp + 260, R(9));
    gm_set_u32(sp + 264, R(8));
    gm_set_u32(sp + 268, R(7));
    gm_set_u32(sp + 272, R(6));
    gm_set_u32(sp + 276, R(5));
    gm_set_u32(sp + 280, R(4));
    gm_set_u32(sp + 284, R(0));
    BL(0x80B59604u, hle_fn_4_3D110);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1036;
    BL(0x80B59614u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1036;
    NV_R(25, gm_u32(sp + 276));
    R(12) = gm_u32(sp + 280);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 284);
    R(5) = R(28) + 1024;
    R(10) = gm_u32(sp + 264);
    R(9) = gm_u32(sp + 268);
    R(8) = gm_u32(sp + 272);
    R(7) = gm_u32(sp + 252);
    R(6) = gm_u32(sp + 256);
    R(0) = gm_u32(sp + 260);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1036, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B59674u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3652;
    R(4) = R(29) + 3664;
    R(3) = R(29) + 3676;
    R(11) = gm_u32(R(29) + 3652);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4456);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3664);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3676);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 216, R(11));
    gm_set_u32(sp + 220, R(10));
    gm_set_u32(sp + 224, R(9));
    gm_set_u32(sp + 228, R(8));
    gm_set_u32(sp + 232, R(7));
    gm_set_u32(sp + 236, R(6));
    gm_set_u32(sp + 240, R(5));
    gm_set_u32(sp + 244, R(4));
    gm_set_u32(sp + 248, R(0));
    BL(0x80B596D0u, hle_fn_4_37CC0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1100;
    BL(0x80B596E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1100;
    NV_R(25, gm_u32(sp + 240));
    R(12) = gm_u32(sp + 244);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 248);
    R(5) = R(28) + 1088;
    R(10) = gm_u32(sp + 228);
    R(9) = gm_u32(sp + 232);
    R(8) = gm_u32(sp + 236);
    R(7) = gm_u32(sp + 216);
    R(6) = gm_u32(sp + 220);
    R(0) = gm_u32(sp + 224);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1100, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B59740u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3688;
    R(4) = R(29) + 3700;
    R(3) = R(29) + 3712;
    R(11) = gm_u32(R(29) + 3688);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4492);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3700);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3712);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 180, R(11));
    gm_set_u32(sp + 184, R(10));
    gm_set_u32(sp + 188, R(9));
    gm_set_u32(sp + 192, R(8));
    gm_set_u32(sp + 196, R(7));
    gm_set_u32(sp + 200, R(6));
    gm_set_u32(sp + 204, R(5));
    gm_set_u32(sp + 208, R(4));
    gm_set_u32(sp + 212, R(0));
    BL(0x80B5979Cu, hle_fn_4_37CD0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1164;
    BL(0x80B597ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1164;
    NV_R(25, gm_u32(sp + 204));
    R(12) = gm_u32(sp + 208);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 212);
    R(5) = R(28) + 1152;
    R(10) = gm_u32(sp + 192);
    R(9) = gm_u32(sp + 196);
    R(8) = gm_u32(sp + 200);
    R(7) = gm_u32(sp + 180);
    R(6) = gm_u32(sp + 184);
    R(0) = gm_u32(sp + 188);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1164, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B5980Cu, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3724;
    R(4) = R(29) + 3736;
    R(3) = R(29) + 3748;
    R(11) = gm_u32(R(29) + 3724);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4528);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3736);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3748);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 144, R(11));
    gm_set_u32(sp + 148, R(10));
    gm_set_u32(sp + 152, R(9));
    gm_set_u32(sp + 156, R(8));
    gm_set_u32(sp + 160, R(7));
    gm_set_u32(sp + 164, R(6));
    gm_set_u32(sp + 168, R(5));
    gm_set_u32(sp + 172, R(4));
    gm_set_u32(sp + 176, R(0));
    BL(0x80B59868u, hle_fn_4_3D100);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1228;
    BL(0x80B59878u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1228;
    NV_R(26, gm_u32(sp + 168));
    R(12) = gm_u32(sp + 172);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 176);
    R(5) = R(28) + 1216;
    R(10) = gm_u32(sp + 156);
    R(9) = gm_u32(sp + 160);
    R(8) = gm_u32(sp + 164);
    R(7) = gm_u32(sp + 144);
    R(6) = gm_u32(sp + 148);
    R(0) = gm_u32(sp + 152);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1228, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80B598D8u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3760;
    R(4) = R(29) + 3772;
    R(3) = R(29) + 3784;
    R(11) = gm_u32(R(29) + 3760);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4568);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3772);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3784);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 108, R(11));
    gm_set_u32(sp + 112, R(10));
    gm_set_u32(sp + 116, R(9));
    gm_set_u32(sp + 120, R(8));
    gm_set_u32(sp + 124, R(7));
    gm_set_u32(sp + 128, R(6));
    gm_set_u32(sp + 132, R(5));
    gm_set_u32(sp + 136, R(4));
    gm_set_u32(sp + 140, R(0));
    BL(0x80B59934u, hle_fn_4_37CE0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1292;
    BL(0x80B59944u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1292;
    NV_R(27, gm_u32(sp + 132));
    R(12) = gm_u32(sp + 136);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 140);
    R(5) = R(28) + 1280;
    R(10) = gm_u32(sp + 120);
    R(9) = gm_u32(sp + 124);
    R(8) = gm_u32(sp + 128);
    R(7) = gm_u32(sp + 108);
    R(6) = gm_u32(sp + 112);
    R(0) = gm_u32(sp + 116);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1292, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80B599A4u, __register_global_object_80B1CAC0);
    R(5) = R(29) + 3796;
    R(4) = R(29) + 3808;
    R(3) = R(29) + 3820;
    R(11) = gm_u32(R(29) + 3796);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 4612);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 3808);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 3820);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 72, R(11));
    gm_set_u32(sp + 76, R(10));
    gm_set_u32(sp + 80, R(9));
    gm_set_u32(sp + 84, R(8));
    gm_set_u32(sp + 88, R(7));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(5));
    gm_set_u32(sp + 100, R(4));
    gm_set_u32(sp + 104, R(0));
    BL(0x80B59A00u, hle_fn_4_37CF0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 1356;
    BL(0x80B59A10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1356;
    NV_R(27, gm_u32(sp + 96));
    R(12) = gm_u32(sp + 100);
    R(4) = R(31) - 25872;
    R(11) = gm_u32(sp + 104);
    R(5) = R(28) + 1344;
    R(10) = gm_u32(sp + 84);
    R(9) = gm_u32(sp + 88);
    R(8) = gm_u32(sp + 92);
    R(7) = gm_u32(sp + 72);
    R(6) = gm_u32(sp + 76);
    R(0) = gm_u32(sp + 80);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 1356, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80B59A70u, __register_global_object_80B1CAC0);
    R(11) = sp + 896;
}

/* 0x80B59B50: not read further (by use): no calls */
static void en_59b50(GM_CTX) {
    R(3) = D_80358804;
}

/* 0x80B59B60: not read further (by use): no calls */
static void en_59b60(GM_CTX) {
    R(3) = D_803587C4;
}

/* 0x80B59B70: not read further (by use): no calls */
static void en_59b70(GM_CTX) {
    R(3) = D_80358784;
}

/* 0x80B59B80: not read further (by use): no calls */
static void en_59b80(GM_CTX) {
    R(3) = D_80358744;
}

/* 0x80B59B90: not read further (by use): no calls */
static void en_59b90(GM_CTX) {
    R(3) = D_80358704;
}

/* 0x80B59BA0: not read further (by use): no calls */
static void en_59ba0(GM_CTX) {
    R(3) = D_803586C4;
}

/* 0x80B59BB0: not read further (by use): no calls */
static void en_59bb0(GM_CTX) {
    R(3) = D_803576F4;
}

/* 0x80B59BC0: not read further (by use): no calls */
static void en_59bc0(GM_CTX) {
    R(3) = D_803585C4;
}

/* 0x80B59BD0: not read further (by use): no calls */
static void en_59bd0(GM_CTX) {
    R(3) = D_80358584;
}

/* 0x80B59BE0: not read further (by use): no calls */
static void en_59be0(GM_CTX) {
    R(3) = D_80358384;
}

/* 0x80B59BF0: not read further (by use): no calls */
static void en_59bf0(GM_CTX) {
    R(3) = D_80358344;
}

/* 0x80B59C00: not read further (by use): no calls */
static void en_59c00(GM_CTX) {
    R(3) = D_80358304;
}

/* 0x80B59C10: not read further (by use): no calls */
static void en_59c10(GM_CTX) {
    R(3) = D_803582C4;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void z4_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=boss04) */
GM_HLE_INT (fn_4_294D0, A(0), EBKDC_SIZE) { ebkdc_build(GM_PASS); }
GM_HLE_INT (fn_4_29560, A(0), EBKDC_SIZE) { ebkdc_45fb0(GM_PASS); }
GM_HLE_INT (fn_4_29570, A(0), EBKDC_SIZE) { ebkdc_45fc0(GM_PASS); }
GM_HLE_INT (fn_4_29580, A(0), EBKDC_SIZE) { ebkdc_45fd0(GM_PASS); }
GM_HLE_INT (fn_4_29590, A(0), EBKDC_SIZE) { ebkdc_create(GM_PASS); }
GM_HLE_VOID(fn_4_296B0, A(0), EBKDC_SIZE) { ebkdc_createModel_6100(GM_PASS); }
GM_HLE_VOID(fn_4_297A0, A(0), EBKDC_SIZE) { ebkdc_execute(GM_PASS); }
GM_HLE_VOID(fn_4_297F0, A(0), EBKDC_SIZE) { ebkdc_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_4_29800, A(0), EBKDC_SIZE) { ebkdc_calcModel_6250(GM_PASS); }
GM_HLE_INT (fn_4_298E0, A(0), EBKDC_SIZE) { ebkdc_draw(GM_PASS); }
GM_HLE_INT (fn_4_29920, A(0), EBKDC_SIZE) { ebkdc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_29950, A(0), EBKDC_SIZE) { ebkdc_463a0(GM_PASS); }
GM_HLE_VOID(fn_4_29960, A(0), EBKDC_SIZE) { ebkdc_noop_463b0(GM_PASS); }
GM_HLE_VOID(fn_4_29970, A(0), EBKDC_SIZE) { ebkdc_noop_463c0(GM_PASS); }
GM_HLE_VOID(fn_4_29980, A(0), EBKDC_SIZE) { ebkdc_effect_63d0(GM_PASS); }
GM_HLE_VOID(fn_4_299F0, A(0), EBKDC_SIZE) { ebkdc_thunk_46440(GM_PASS); }
GM_HLE_VOID(fn_4_29A00, A(0), EBKDC_SIZE) { ebkdc_noop_46450(GM_PASS); }
GM_HLE_VOID(fn_4_29A10, A(0), EBKDC_SIZE) { ebkdc_46460(GM_PASS); }
GM_HLE_VOID(fn_4_29AC0, A(0), EBKDC_SIZE) { ebkdc_46510(GM_PASS); }
GM_HLE_VOID(fn_4_29B20, A(0), EBKDC_SIZE) { ebkdc_noop_46570(GM_PASS); }
GM_HLE_INT (fn_4_29B30, A(0), EBKDC_SIZE) { ebkdc_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_4_29B40, A(0), EBKDC_SIZE) { ebkdc_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_29BD0, A(0), EBKDC_SIZE) { ebkdc_sinit(GM_PASS); }
GM_HLE_INT (fn_4_2A2A0, A(0), EBKDK_SIZE) { ebkdk_build(GM_PASS); }
GM_HLE_VOID(fn_4_2A370, A(0), EBKDK_SIZE) { ebkdk_46dc0(GM_PASS); }
GM_HLE_INT (fn_4_2A3B0, A(0), EBKDK_SIZE) { ebkdk_46e00(GM_PASS); }
GM_HLE_INT (fn_4_2A3C0, A(0), EBKDK_SIZE) { ebkdk_46e10(GM_PASS); }
GM_HLE_INT (fn_4_2A3D0, A(0), EBKDK_SIZE) { ebkdk_46e20(GM_PASS); }
GM_HLE_INT (fn_4_2A3E0, A(0), EBKDK_SIZE) { ebkdk_46e30(GM_PASS); }
GM_HLE_INT (fn_4_2A3F0, A(0), EBKDK_SIZE) { ebkdk_create(GM_PASS); }
GM_HLE_VOID(fn_4_2A510, A(0), EBKDK_SIZE) { ebkdk_createModel_6f60(GM_PASS); }
GM_HLE_VOID(fn_4_2A740, A(0), EBKDK_SIZE) { ebkdk_execute(GM_PASS); }
GM_HLE_VOID(fn_4_2A790, A(0), EBKDK_SIZE) { ebkdk_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_4_2A7A0, A(0), EBKDK_SIZE) { ebkdk_calcModel_71f0(GM_PASS); }
GM_HLE_INT (fn_4_2A950, A(0), EBKDK_SIZE) { ebkdk_draw(GM_PASS); }
GM_HLE_VOID(fn_4_2A9D0, A(0), EBKDK_SIZE) { ebkdk_postDraw(GM_PASS); }
GM_HLE_INT (fn_4_2A9E0, A(0), EBKDK_SIZE) { ebkdk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_2AA10, A(0), EBKDK_SIZE) { ebkdk_47460(GM_PASS); }
GM_HLE_VOID(fn_4_2AA30, A(0), EBKDK_SIZE) { ebkdk_noop_47480(GM_PASS); }
GM_HLE_VOID(fn_4_2AA40, A(0), EBKDK_SIZE) { ebkdk_noop_47490(GM_PASS); }
GM_HLE_VOID(fn_4_2AA50, A(0), EBKDK_SIZE) { ebkdk_474a0(GM_PASS); }
GM_HLE_VOID(fn_4_2AB50, A(0), EBKDK_SIZE) { ebkdk_475a0(GM_PASS); }
GM_HLE_VOID(fn_4_2AB60, A(0), EBKDK_SIZE) { ebkdk_noop_475b0(GM_PASS); }
GM_HLE_VOID(fn_4_2AB70, A(0), EBKDK_SIZE) { ebkdk_475c0(GM_PASS); }
GM_HLE_VOID(fn_4_2AD20, A(0), EBKDK_SIZE) { ebkdk_47770(GM_PASS); }
GM_HLE_VOID(fn_4_2B790, A(0), EBKDK_SIZE) { ebkdk_noop_481e0(GM_PASS); }
GM_HLE_VOID(fn_4_2B7A0, A(0), EBKDK_SIZE) { ebkdk_effect_81f0(GM_PASS); }
GM_HLE_VOID(fn_4_2B940, A(0), EBKDK_SIZE) { ebkdk_48390(GM_PASS); }
GM_HLE_VOID(fn_4_2B9D0, A(0), EBKDK_SIZE) { ebkdk_noop_48420(GM_PASS); }
GM_HLE_INT (fn_4_2B9E0, A(0), EBKDK_SIZE) { ebkdk_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_2BA80, A(0), EBKDK_SIZE) { ebkdk_sinit(GM_PASS); }
GM_HLE_INT (fn_4_2C260, A(0), EBKDP_SIZE) { ebkdp_build(GM_PASS); }
GM_HLE_INT (fn_4_2C340, A(0), EBKDP_SIZE) { ebkdp_48d90(GM_PASS); }
GM_HLE_INT (fn_4_2C350, A(0), EBKDP_SIZE) { ebkdp_48da0(GM_PASS); }
GM_HLE_INT (fn_4_2C360, A(0), EBKDP_SIZE) { ebkdp_48db0(GM_PASS); }
GM_HLE_INT (fn_4_2C370, A(0), EBKDP_SIZE) { ebkdp_48dc0(GM_PASS); }
GM_HLE_INT (fn_4_2C380, A(0), EBKDP_SIZE) { ebkdp_48dd0(GM_PASS); }
GM_HLE_INT (fn_4_2C390, A(0), EBKDP_SIZE) { ebkdp_48de0(GM_PASS); }
GM_HLE_INT (fn_4_2C3A0, A(0), EBKDP_SIZE) { ebkdp_create(GM_PASS); }
GM_HLE_VOID(fn_4_2C4E0, A(0), EBKDP_SIZE) { ebkdp_createModel_8f30(GM_PASS); }
GM_HLE_VOID(fn_4_2C600, A(0), EBKDP_SIZE) { ebkdp_execute(GM_PASS); }
GM_HLE_VOID(fn_4_2C650, A(0), EBKDP_SIZE) { ebkdp_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_4_2C660, A(0), EBKDP_SIZE) { ebkdp_calcModel_90b0(GM_PASS); }
GM_HLE_INT (fn_4_2C7B0, A(0), EBKDP_SIZE) { ebkdp_draw(GM_PASS); }
GM_HLE_INT (fn_4_2C7E0, A(0), EBKDP_SIZE) { ebkdp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_2C810, A(0), EBKDP_SIZE) { ebkdp_getLookatPos(GM_PASS); }
GM_HLE_VOID(fn_4_2C870, A(0), EBKDP_SIZE) { ebkdp_492c0(GM_PASS); }
GM_HLE_VOID(fn_4_2C930, A(0), EBKDP_SIZE) { ebkdp_49380(GM_PASS); }
GM_HLE_VOID(fn_4_2C9F0, A(0), EBKDP_SIZE) { ebkdp_noop_49440(GM_PASS); }
GM_HLE_VOID(fn_4_2CA00, A(0), EBKDP_SIZE) { ebkdp_49450(GM_PASS); }
GM_HLE_VOID(fn_4_2CB70, A(0), EBKDP_SIZE) { ebkdp_495c0(GM_PASS); }
GM_HLE_VOID(fn_4_2CC10, A(0), EBKDP_SIZE) { ebkdp_noop_49660(GM_PASS); }
GM_HLE_VOID(fn_4_2CC20, A(0), EBKDP_SIZE) { ebkdp_49670(GM_PASS); }
GM_HLE_VOID(fn_4_2CC50, A(0), EBKDP_SIZE) { ebkdp_496a0(GM_PASS); }
GM_HLE_VOID(fn_4_2CD50, A(0), EBKDP_SIZE) { ebkdp_noop_497a0(GM_PASS); }
GM_HLE_VOID(fn_4_2CD60, A(0), EBKDP_SIZE) { ebkdp_497b0(GM_PASS); }
GM_HLE_VOID(fn_4_2CDD0, A(0), EBKDP_SIZE) { ebkdp_49820(GM_PASS); }
GM_HLE_VOID(fn_4_2CEE0, A(0), EBKDP_SIZE) { ebkdp_noop_49930(GM_PASS); }
GM_HLE_VOID(fn_4_2CEF0, A(0), EBKDP_SIZE) { ebkdp_49940(GM_PASS); }
GM_HLE_VOID(fn_4_2D000, A(0), EBKDP_SIZE) { ebkdp_49a50(GM_PASS); }
GM_HLE_VOID(fn_4_2D330, A(0), EBKDP_SIZE) { ebkdp_noop_49d80(GM_PASS); }
GM_HLE_VOID(fn_4_2D340, A(0), EBKDP_SIZE) { ebkdp_49d90(GM_PASS); }
GM_HLE_VOID(fn_4_2D360, A(0), EBKDP_SIZE) { ebkdp_49db0(GM_PASS); }
GM_HLE_VOID(fn_4_2D9C0, A(0), EBKDP_SIZE) { ebkdp_noop_4a410(GM_PASS); }
GM_HLE_INT (fn_4_2D9D0, A(0), EBKDP_SIZE) { ebkdp_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_2DA80, A(0), EBKDP_SIZE) { ebkdp_sinit(GM_PASS); }
GM_HLE_VOID(fn_4_2E3A0, A(0), EBKJA_SIZE) { ebkja_build(GM_PASS); }
GM_HLE_VOID(fn_4_2E3D0, A(0), EBKJA_SIZE) { ebkja_thunk_4ae20(GM_PASS); }
GM_HLE_VOID(fn_4_2E3E0, A(0), EBKJA_SIZE) { ebkja_ctor(GM_PASS); }
GM_HLE_INT (fn_4_2E460, A(0), EBKJA_SIZE) { ebkja_dtor(GM_PASS); }
GM_HLE_INT (fn_4_2E4D0, A(0), EBKJA_SIZE) { ebkja_4af20(GM_PASS); }
GM_HLE_INT (fn_4_2E630, A(0), EBKJA_SIZE) { ebkja_execute(GM_PASS); }
GM_HLE_INT (fn_4_2E6B0, A(0), EBKJA_SIZE) { ebkja_4b100(GM_PASS); }
GM_HLE_VOID(fn_4_2E6C0, A(0), EBKJA_SIZE) { ebkja_draw(GM_PASS); }
GM_HLE_VOID(fn_4_2E6D0, A(0), EBKJA_SIZE) { ebkja_calcModel_b120(GM_PASS); }
GM_HLE_INT (fn_4_2E7D0, A(0), EBKJA_SIZE) { ebkja_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_2E7E0, A(0), EBKJA_SIZE) { ebkja_4b230(GM_PASS); }
GM_HLE_VOID(fn_4_2E890, A(0), EBKJA_SIZE) { ebkja_4b2e0(GM_PASS); }
GM_HLE_VOID(fn_4_2E9D0, A(0), EBKJA_SIZE) { ebkja_4b420(GM_PASS); }
GM_HLE_VOID(fn_4_2EAF0, A(0), EBKJA_SIZE) { ebkja_4b540(GM_PASS); }
GM_HLE_VOID(fn_4_2EBB0, A(0), EBKJA_SIZE) { ebkja_4b600(GM_PASS); }
GM_HLE_VOID(fn_4_2ECD0, A(0), EBKJA_SIZE) { ebkja_4b720(GM_PASS); }
GM_HLE_VOID(fn_4_2EE00, A(0), EBKJA_SIZE) { ebkja_4b850(GM_PASS); }
GM_HLE_VOID(fn_4_2EE70, A(0), EBKJA_SIZE) { ebkja_4b8c0(GM_PASS); }
GM_HLE_VOID(fn_4_2EEF0, A(0), EBKJA_SIZE) { ebkja_initializeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_2EFC0, A(0), EBKJA_SIZE) { ebkja_finalizeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_2EFD0, A(0), EBKJA_SIZE) { ebkja_executeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_2F520, A(0), EBKJA_SIZE) { ebkja_setAnim_bf70(GM_PASS); }
GM_HLE_VOID(fn_4_2F5A0, A(0), EBKJA_SIZE) { ebkja_thunk_4bff0(GM_PASS); }
GM_HLE_VOID(fn_4_2F5B0, A(0), EBKJA_SIZE) { ebkja_4c000(GM_PASS); }
GM_HLE_VOID(fn_4_2F610, A(0), EBKJA_SIZE) { ebkja_initializeState_DemoEd(GM_PASS); }
GM_HLE_VOID(fn_4_2F620, A(0), EBKJA_SIZE) { ebkja_finalizeState_DemoEd(GM_PASS); }
GM_HLE_VOID(fn_4_2F630, A(0), EBKJA_SIZE) { ebkja_executeState_DemoEd(GM_PASS); }
GM_HLE_VOID(fn_4_2F640, A(0), EBKJA_SIZE) { ebkja_4c090(GM_PASS); }
GM_HLE_VOID(fn_4_2F6B0, A(0), EBKJA_SIZE) { ebkja_noop_4c100(GM_PASS); }
GM_HLE_VOID(fn_4_2F6C0, A(0), EBKJA_SIZE) { ebkja_thunk_4c110(GM_PASS); }
GM_HLE_INT (fn_4_2F6D0, A(0), EBKJA_SIZE) { ebkja_4c120(GM_PASS); }
GM_HLE_INT (fn_4_2F6E0, A(0), EBKJA_SIZE) { ebkja_4c130(GM_PASS); }
GM_HLE_VOID(fn_4_2F6F0, A(0), EBKJA_SIZE) { ebkja_noop_4c140(GM_PASS); }
GM_HLE_VOID(fn_4_2F700, A(0), EBKJA_SIZE) { ebkja_noop_4c150(GM_PASS); }
GM_HLE_INT (fn_4_2F710, A(0), EBKJA_SIZE) { ebkja_4c160(GM_PASS); }
GM_HLE_VOID(fn_4_2F720, A(0), EBKJA_SIZE) { ebkja_noop_4c170(GM_PASS); }
GM_HLE_INT (fn_4_2F730, A(0), EBKJA_SIZE) { ebkja_4c180(GM_PASS); }
GM_HLE_INT (fn_4_2F740, A(0), EBKJA_SIZE) { ebkja_4c190(GM_PASS); }
GM_HLE_VOID(fn_4_2F750, A(0), EBKJA_SIZE) { ebkja_4c1a0(GM_PASS); }
GM_HLE_VOID(fn_4_2F770, A(0), EBKJA_SIZE) { ebkja_4c1c0(GM_PASS); }
GM_HLE_VOID(fn_4_2F794, A(0), EBKJA_SIZE) { ebkja_noop_4c1e4(GM_PASS); }
GM_HLE_VOID(fn_4_2F7A0, A(0), EBKJA_SIZE) { ebkja_4c1f0(GM_PASS); }
GM_HLE_VOID(fn_4_2F7BC, A(0), EBKJA_SIZE) { ebkja_noop_4c20c(GM_PASS); }
GM_HLE_INT (fn_4_2F7C0, A(0), EBKJA_SIZE) { ebkja_4c210(GM_PASS); }
GM_HLE_INT (fn_4_2F7D0, A(0), EBKJA_SIZE) { ebkja_4c220(GM_PASS); }
GM_HLE_INT (fn_4_2F830, A(0), EBKJA_SIZE) { ebkja_4c280(GM_PASS); }
GM_HLE_INT (fn_4_2F840, A(0), EBKJA_SIZE) { ebkja_4c290(GM_PASS); }
GM_HLE_INT (fn_4_2F850, A(0), EBKJA_SIZE) { ebkja_4c2a0(GM_PASS); }
GM_HLE_VOID(fn_4_2F860, A(0), EBKJA_SIZE) { ebkja_4c2b0(GM_PASS); }
GM_HLE_VOID(fn_4_2F870, A(0), EBKJA_SIZE) { ebkja_4c2c0(GM_PASS); }
GM_HLE_VOID(fn_4_2F890, A(0), EBKJA_SIZE) { ebkja_sinit(GM_PASS); }
GM_HLE_INT (fn_4_2FCC0, A(0), EBKJA_SIZE) { ebkja_4c710(GM_PASS); }
GM_HLE_INT (fn_4_2FCD0, A(0), EBKJA_SIZE) { ebkja_4c720(GM_PASS); }
GM_HLE_VOID(fn_4_2FFC0, A(0), EBKJB_SIZE) { ebkjb_build(GM_PASS); }
GM_HLE_VOID(fn_4_2FFF0, A(0), EBKJB_SIZE) { ebkjb_4ca40(GM_PASS); }
GM_HLE_VOID(fn_4_30060, A(0), EBKJB_SIZE) { ebkjb_ctor(GM_PASS); }
GM_HLE_INT (fn_4_300E0, A(0), EBKJB_SIZE) { ebkjb_dtor(GM_PASS); }
GM_HLE_INT (fn_4_30150, A(0), EBKJB_SIZE) { ebkjb_4cba0(GM_PASS); }
GM_HLE_VOID(fn_4_30270, A(0), EBKJB_SIZE) { ebkjb_execute(GM_PASS); }
GM_HLE_INT (fn_4_30350, A(0), EBKJB_SIZE) { ebkjb_4cda0(GM_PASS); }
GM_HLE_VOID(fn_4_30360, A(0), EBKJB_SIZE) { ebkjb_calcModel_cdb0(GM_PASS); }
GM_HLE_INT (fn_4_30460, A(0), EBKJB_SIZE) { ebkjb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_30470, A(0), EBKJB_SIZE) { ebkjb_4cec0(GM_PASS); }
GM_HLE_VOID(fn_4_30670, A(0), EBKJB_SIZE) { ebkjb_4d0c0(GM_PASS); }
GM_HLE_VOID(fn_4_30730, A(0), EBKJB_SIZE) { ebkjb_4d180(GM_PASS); }
GM_HLE_VOID(fn_4_30850, A(0), EBKJB_SIZE) { ebkjb_4d2a0(GM_PASS); }
GM_HLE_VOID(fn_4_30910, A(0), EBKJB_SIZE) { ebkjb_4d360(GM_PASS); }
GM_HLE_VOID(fn_4_309C0, A(0), EBKJB_SIZE) { ebkjb_4d410(GM_PASS); }
GM_HLE_VOID(fn_4_30A20, A(0), EBKJB_SIZE) { ebkjb_4d470(GM_PASS); }
GM_HLE_VOID(fn_4_30B40, A(0), EBKJB_SIZE) { ebkjb_initializeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_30C10, A(0), EBKJB_SIZE) { ebkjb_finalizeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_30C20, A(0), EBKJB_SIZE) { ebkjb_executeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_311A0, A(0), EBKJB_SIZE) { ebkjb_setAnim_dbf0(GM_PASS); }
GM_HLE_VOID(fn_4_312A0, A(0), EBKJB_SIZE) { ebkjb_thunk_4dcf0(GM_PASS); }
GM_HLE_VOID(fn_4_312B0, A(0), EBKJB_SIZE) { ebkjb_4dd00(GM_PASS); }
GM_HLE_VOID(fn_4_31310, A(0), EBKJB_SIZE) { ebkjb_initializeState_DemoEd(GM_PASS); }
GM_HLE_VOID(fn_4_31320, A(0), EBKJB_SIZE) { ebkjb_finalizeState_DemoEd(GM_PASS); }
GM_HLE_VOID(fn_4_31330, A(0), EBKJB_SIZE) { ebkjb_executeState_DemoEd(GM_PASS); }
GM_HLE_VOID(fn_4_31340, A(0), EBKJB_SIZE) { ebkjb_setAnim_dd90(GM_PASS); }
GM_HLE_VOID(fn_4_313C0, A(0), EBKJB_SIZE) { ebkjb_noop_4de10(GM_PASS); }
GM_HLE_VOID(fn_4_313D0, A(0), EBKJB_SIZE) { ebkjb_4de20(GM_PASS); }
GM_HLE_VOID(fn_4_31430, A(0), EBKJB_SIZE) { ebkjb_initializeState_NeedleHitRot(GM_PASS); }
GM_HLE_VOID(fn_4_31520, A(0), EBKJB_SIZE) { ebkjb_4df70(GM_PASS); }
GM_HLE_VOID(fn_4_31530, A(0), EBKJB_SIZE) { ebkjb_finalizeState_NeedleHitRot(GM_PASS); }
GM_HLE_VOID(fn_4_31540, A(0), EBKJB_SIZE) { ebkjb_executeState_NeedleHitRot(GM_PASS); }
GM_HLE_VOID(fn_4_31590, A(0), EBKJB_SIZE) { ebkjb_initializeState_NeedleHitRotDamp(GM_PASS); }
GM_HLE_VOID(fn_4_315A0, A(0), EBKJB_SIZE) { ebkjb_finalizeState_NeedleHitRotDamp(GM_PASS); }
GM_HLE_VOID(fn_4_315E0, A(0), EBKJB_SIZE) { ebkjb_executeState_NeedleHitRotDamp(GM_PASS); }
GM_HLE_VOID(fn_4_31700, A(0), EBKJB_SIZE) { ebkjb_initializeState_NeedleHitRotEnd(GM_PASS); }
GM_HLE_VOID(fn_4_31710, A(0), EBKJB_SIZE) { ebkjb_finalizeState_NeedleHitRotEnd(GM_PASS); }
GM_HLE_VOID(fn_4_31720, A(0), EBKJB_SIZE) { ebkjb_executeState_NeedleHitRotEnd(GM_PASS); }
GM_HLE_VOID(fn_4_31730, A(0), EBKJB_SIZE) { ebkjb_4e180(GM_PASS); }
GM_HLE_VOID(fn_4_317A0, A(0), EBKJB_SIZE) { ebkjb_noop_4e1f0(GM_PASS); }
GM_HLE_VOID(fn_4_317B0, A(0), EBKJB_SIZE) { ebkjb_4e200(GM_PASS); }
GM_HLE_VOID(fn_4_31800, A(0), EBKJB_SIZE) { ebkjb_noop_4e250(GM_PASS); }
GM_HLE_INT (fn_4_31810, A(0), EBKJB_SIZE) { ebkjb_4e260(GM_PASS); }
GM_HLE_VOID(fn_4_31820, A(0), EBKJB_SIZE) { ebkjb_4e270(GM_PASS); }
GM_HLE_VOID(fn_4_31840, A(0), EBKJB_SIZE) { ebkjb_sinit(GM_PASS); }
GM_HLE_INT (fn_4_31F60, A(0), EBKJB_SIZE) { ebkjb_4e9b0(GM_PASS); }
GM_HLE_INT (fn_4_31F70, A(0), EBKJB_SIZE) { ebkjb_4e9c0(GM_PASS); }
GM_HLE_VOID(fn_4_32260, A(0), EBKJC_SIZE) { ebkjc_build(GM_PASS); }
GM_HLE_VOID(fn_4_32290, A(0), EBKJC_SIZE) { ebkjc_ctor(GM_PASS); }
GM_HLE_INT (fn_4_322F0, A(0), EBKJC_SIZE) { ebkjc_dtor(GM_PASS); }
GM_HLE_VOID(fn_4_32350, A(0), EBKJC_SIZE) { ebkjc_4eda0(GM_PASS); }
GM_HLE_VOID(fn_4_32570, A(0), EBKJC_SIZE) { ebkjc_4efc0(GM_PASS); }
GM_HLE_VOID(fn_4_32590, A(0), EBKJC_SIZE) { ebkjc_4efe0(GM_PASS); }
GM_HLE_INT (fn_4_326E0, A(0), EBKJC_SIZE) { ebkjc_4f130(GM_PASS); }
GM_HLE_VOID(fn_4_326F0, A(0), EBKJC_SIZE) { ebkjc_4f140(GM_PASS); }
GM_HLE_VOID(fn_4_32710, A(0), EBKJC_SIZE) { ebkjc_setAnim_f160(GM_PASS); }
GM_HLE_VOID(fn_4_330D0, A(0), EBKJC_SIZE) { ebkjc_setAnim_fb20(GM_PASS); }
GM_HLE_VOID(fn_4_33600, A(0), EBKJC_SIZE) { ebkjc_thunk_50050(GM_PASS); }
GM_HLE_VOID(fn_4_33610, A(0), EBKJC_SIZE) { ebkjc_50060(GM_PASS); }
GM_HLE_VOID(fn_4_33720, A(0), EBKJC_SIZE) { ebkjc_50170(GM_PASS); }
GM_HLE_VOID(fn_4_33790, A(0), EBKJC_SIZE) { ebkjc_501e0(GM_PASS); }
GM_HLE_VOID(fn_4_338B0, A(0), EBKJC_SIZE) { ebkjc_50300(GM_PASS); }
GM_HLE_VOID(fn_4_33930, A(0), EBKJC_SIZE) { ebkjc_effect_380(GM_PASS); }
GM_HLE_VOID(fn_4_339A0, A(0), EBKJC_SIZE) { ebkjc_calcModel_3f0(GM_PASS); }
GM_HLE_INT (fn_4_33AD0, A(0), EBKJC_SIZE) { ebkjc_execute(GM_PASS); }
GM_HLE_INT (fn_4_33B50, A(0), EBKJC_SIZE) { ebkjc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_33B60, A(0), EBKJC_SIZE) { ebkjc_draw(GM_PASS); }
GM_HLE_VOID(fn_4_33B70, A(0), EBKJC_SIZE) { ebkjc_505c0(GM_PASS); }
GM_HLE_VOID(fn_4_33CA0, A(0), EBKJC_SIZE) { ebkjc_setAnim_6f0(GM_PASS); }
GM_HLE_VOID(fn_4_33D60, A(0), EBKJC_SIZE) { ebkjc_noop_507b0(GM_PASS); }
GM_HLE_VOID(fn_4_33D70, A(0), EBKJC_SIZE) { ebkjc_setAnim_7c0(GM_PASS); }
GM_HLE_VOID(fn_4_34040, A(0), EBKJC_SIZE) { ebkjc_initializeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_34120, A(0), EBKJC_SIZE) { ebkjc_finalizeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_34130, A(0), EBKJC_SIZE) { ebkjc_executeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_4_34190, A(0), EBKJC_SIZE) { ebkjc_setAnim_be0(GM_PASS); }
GM_HLE_VOID(fn_4_34210, A(0), EBKJC_SIZE) { ebkjc_thunk_50c60(GM_PASS); }
GM_HLE_VOID(fn_4_34220, A(0), EBKJC_SIZE) { ebkjc_50c70(GM_PASS); }
GM_HLE_VOID(fn_4_34270, A(0), EBKJC_SIZE) { ebkjc_50cc0(GM_PASS); }
GM_HLE_VOID(fn_4_342F0, A(0), EBKJC_SIZE) { ebkjc_50d40(GM_PASS); }
GM_HLE_VOID(fn_4_34300, A(0), EBKJC_SIZE) { ebkjc_thunk_50d50(GM_PASS); }
GM_HLE_VOID(fn_4_34310, A(0), EBKJC_SIZE) { ebkjc_thunk_50d60(GM_PASS); }
GM_HLE_VOID(fn_4_34320, A(0), EBKJC_SIZE) { ebkjc_50d70(GM_PASS); }
GM_HLE_VOID(fn_4_34380, A(0), EBKJC_SIZE) { ebkjc_noop_50dd0(GM_PASS); }
GM_HLE_VOID(fn_4_34390, A(0), EBKJC_SIZE) { ebkjc_thunk_50de0(GM_PASS); }
GM_HLE_VOID(fn_4_343A0, A(0), EBKJC_SIZE) { ebkjc_50df0(GM_PASS); }
GM_HLE_VOID(fn_4_343C0, A(0), EBKJC_SIZE) { ebkjc_sinit(GM_PASS); }
GM_HLE_INT (fn_4_348C0, A(0), EBKJC_SIZE) { ebkjc_51310(GM_PASS); }
GM_HLE_INT (fn_4_348D0, A(0), EBKJC_SIZE) { ebkjc_51320(GM_PASS); }
GM_HLE_INT (fn_4_348E0, A(0), EBKJC_SIZE) { ebkjc_51330(GM_PASS); }
GM_HLE_INT (fn_4_348F0, A(0), EBKJC_SIZE) { ebkjc_51340(GM_PASS); }
GM_HLE_INT (fn_4_34BE0, A(0), EBL_SIZE) { ebl_build(GM_PASS); }
GM_HLE_INT (fn_4_34C40, A(0), EBL_SIZE) { ebl_51690(GM_PASS); }
GM_HLE_INT (fn_4_34C50, A(0), EBL_SIZE) { ebl_516a0(GM_PASS); }
GM_HLE_INT (fn_4_34C60, A(0), EBL_SIZE) { ebl_516b0(GM_PASS); }
GM_HLE_INT (fn_4_34C70, A(0), EBL_SIZE) { ebl_516c0(GM_PASS); }
GM_HLE_INT (fn_4_34C80, A(0), EBL_SIZE) { ebl_516d0(GM_PASS); }
GM_HLE_INT (fn_4_34C90, A(0), EBL_SIZE) { ebl_516e0(GM_PASS); }
GM_HLE_INT (fn_4_34CA0, A(0), EBL_SIZE) { ebl_516f0(GM_PASS); }
GM_HLE_VOID(fn_4_34E20, A(0), EBL_SIZE) { ebl_createModel_1870(GM_PASS); }
GM_HLE_INT (fn_4_34FF0, A(0), EBL_SIZE) { ebl_execute(GM_PASS); }
GM_HLE_VOID(fn_4_35040, A(0), EBL_SIZE) { ebl_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_35050, A(0), EBL_SIZE) { ebl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_35060, A(0), EBL_SIZE) { ebl_calcModel_1ab0(GM_PASS); }
GM_HLE_VOID(fn_4_351A0, A(0), EBL_SIZE) { ebl_calcModel_1bf0(GM_PASS); }
GM_HLE_VOID(fn_4_352E0, A(0), EBL_SIZE) { ebl_51d30(GM_PASS); }
GM_HLE_VOID(fn_4_352F0, A(0), EBL_SIZE) { ebl_51d40(GM_PASS); }
GM_HLE_VOID(fn_4_35300, A(0), EBL_SIZE) { ebl_51d50(GM_PASS); }
GM_HLE_VOID(fn_4_35360, A(0), EBL_SIZE) { ebl_51db0(GM_PASS); }
GM_HLE_VOID(fn_4_35400, A(0), EBL_SIZE) { ebl_51e50(GM_PASS); }
GM_HLE_INT (fn_4_35480, A(0), EBL_SIZE) { ebl_51ed0(GM_PASS); }
GM_HLE_VOID(fn_4_354F0, A(0), EBL_SIZE) { ebl_51f40(GM_PASS); }
GM_HLE_VOID(fn_4_35540, A(0), EBL_SIZE) { ebl_51f90(GM_PASS); }
GM_HLE_VOID(fn_4_35550, A(0), EBL_SIZE) { ebl_51fa0(GM_PASS); }
GM_HLE_VOID(fn_4_355E0, A(0), EBL_SIZE) { ebl_52030(GM_PASS); }
GM_HLE_VOID(fn_4_35630, A(0), EBL_SIZE) { ebl_52080(GM_PASS); }
GM_HLE_VOID(fn_4_35680, A(0), EBL_SIZE) { ebl_520d0(GM_PASS); }
GM_HLE_INT (fn_4_356C0, A(0), EBL_SIZE) { ebl_52110(GM_PASS); }
GM_HLE_INT (fn_4_35760, A(0), EBL_SIZE) { ebl_521b0(GM_PASS); }
GM_HLE_VOID(fn_4_35770, A(0), EBL_SIZE) { ebl_521c0(GM_PASS); }
GM_HLE_VOID(fn_4_35780, A(0), EBL_SIZE) { ebl_521d0(GM_PASS); }
GM_HLE_INT (fn_4_357A0, A(0), EBL_SIZE) { ebl_521f0(GM_PASS); }
GM_HLE_VOID(fn_4_357B0, A(0), EBL_SIZE) { ebl_52200(GM_PASS); }
GM_HLE_VOID(fn_4_35850, A(0), EBL_SIZE) { ebl_522a0(GM_PASS); }
GM_HLE_INT (fn_4_35880, A(0), EBL_SIZE) { ebl_522d0(GM_PASS); }
GM_HLE_INT (fn_4_35890, A(0), EBL_SIZE) { ebl_522e0(GM_PASS); }
GM_HLE_VOID(fn_4_358A0, A(0), EBL_SIZE) { ebl_522f0(GM_PASS); }
GM_HLE_VOID(fn_4_35990, A(0), EBL_SIZE) { ebl_523e0(GM_PASS); }
GM_HLE_VOID(fn_4_359F0, A(0), EBL_SIZE) { ebl_setAnim_2440(GM_PASS); }
GM_HLE_VOID(fn_4_35A60, A(0), EBL_SIZE) { ebl_524b0(GM_PASS); }
GM_HLE_VOID(fn_4_35A70, A(0), EBL_SIZE) { ebl_524c0(GM_PASS); }
GM_HLE_VOID(fn_4_35A80, A(0), EBL_SIZE) { ebl_setAnim_24d0(GM_PASS); }
GM_HLE_VOID(fn_4_35B00, A(0), EBL_SIZE) { ebl_noop_52550(GM_PASS); }
GM_HLE_VOID(fn_4_35B10, A(0), EBL_SIZE) { ebl_52560(GM_PASS); }
GM_HLE_VOID(fn_4_35BA0, A(0), EBL_SIZE) { ebl_setAnim_25f0(GM_PASS); }
GM_HLE_VOID(fn_4_35D00, A(0), EBL_SIZE) { ebl_noop_52750(GM_PASS); }
GM_HLE_VOID(fn_4_35D10, A(0), EBL_SIZE) { ebl_52760(GM_PASS); }
GM_HLE_VOID(fn_4_35DB0, A(0), EBL_SIZE) { ebl_setAnim_2800(GM_PASS); }
GM_HLE_VOID(fn_4_35EC0, A(0), EBL_SIZE) { ebl_noop_52910(GM_PASS); }
GM_HLE_VOID(fn_4_35ED0, A(0), EBL_SIZE) { ebl_52920(GM_PASS); }
GM_HLE_VOID(fn_4_35F70, A(0), EBL_SIZE) { ebl_setAnim_29c0(GM_PASS); }
GM_HLE_VOID(fn_4_360B0, A(0), EBL_SIZE) { ebl_noop_52b00(GM_PASS); }
GM_HLE_VOID(fn_4_360C0, A(0), EBL_SIZE) { ebl_52b10(GM_PASS); }
GM_HLE_VOID(fn_4_36250, A(0), EBL_SIZE) { ebl_setAnim_2ca0(GM_PASS); }
GM_HLE_VOID(fn_4_36370, A(0), EBL_SIZE) { ebl_noop_52dc0(GM_PASS); }
GM_HLE_VOID(fn_4_36380, A(0), EBL_SIZE) { ebl_52dd0(GM_PASS); }
GM_HLE_VOID(fn_4_364B0, A(0), EBL_SIZE) { ebl_setAnim_2f00(GM_PASS); }
GM_HLE_VOID(fn_4_36550, A(0), EBL_SIZE) { ebl_noop_52fa0(GM_PASS); }
GM_HLE_VOID(fn_4_36560, A(0), EBL_SIZE) { ebl_52fb0(GM_PASS); }
GM_HLE_VOID(fn_4_36630, A(0), EBL_SIZE) { ebl_setAnim_3080(GM_PASS); }
GM_HLE_VOID(fn_4_36810, A(0), EBL_SIZE) { ebl_noop_53260(GM_PASS); }
GM_HLE_VOID(fn_4_36820, A(0), EBL_SIZE) { ebl_53270(GM_PASS); }
GM_HLE_VOID(fn_4_368E0, A(0), EBL_SIZE) { ebl_53330(GM_PASS); }
GM_HLE_VOID(fn_4_36B10, A(0), EBL_SIZE) { ebl_thunk_53560(GM_PASS); }
GM_HLE_VOID(fn_4_36B20, A(0), EBL_SIZE) { ebl_53570(GM_PASS); }
GM_HLE_VOID(fn_4_36D20, A(0), EBL_SIZE) { ebl_53770(GM_PASS); }
GM_HLE_VOID(fn_4_36D40, A(0), EBL_SIZE) { ebl_noop_53790(GM_PASS); }
GM_HLE_VOID(fn_4_36D50, A(0), EBL_SIZE) { ebl_537a0(GM_PASS); }
GM_HLE_VOID(fn_4_36E70, A(0), EBL_SIZE) { ebl_538c0(GM_PASS); }
GM_HLE_VOID(fn_4_36F40, A(0), EBL_SIZE) { ebl_sinit(GM_PASS); }
GM_HLE_INT (fn_4_378B0, A(0), EBL_SIZE) { ebl_54300(GM_PASS); }
GM_HLE_INT (fn_4_378C0, A(0), EBL_SIZE) { ebl_54310(GM_PASS); }
GM_HLE_INT (fn_4_378D0, A(0), EBL_SIZE) { ebl_54320(GM_PASS); }
GM_HLE_INT (fn_4_37BC0, A(0), EN_SIZE) { en_build(GM_PASS); }
GM_HLE_INT (fn_4_37C70, A(0), EN_SIZE) { en_546c0(GM_PASS); }
GM_HLE_INT (fn_4_37C80, A(0), EN_SIZE) { en_546d0(GM_PASS); }
GM_HLE_INT (fn_4_37C90, A(0), EN_SIZE) { en_546e0(GM_PASS); }
GM_HLE_INT (fn_4_37CA0, A(0), EN_SIZE) { en_546f0(GM_PASS); }
GM_HLE_INT (fn_4_37CB0, A(0), EN_SIZE) { en_54700(GM_PASS); }
GM_HLE_INT (fn_4_37CC0, A(0), EN_SIZE) { en_54710(GM_PASS); }
GM_HLE_INT (fn_4_37CD0, A(0), EN_SIZE) { en_54720(GM_PASS); }
GM_HLE_INT (fn_4_37CE0, A(0), EN_SIZE) { en_54730(GM_PASS); }
GM_HLE_INT (fn_4_37CF0, A(0), EN_SIZE) { en_54740(GM_PASS); }
GM_HLE_VOID(fn_4_37D00, A(0), EN_SIZE) { en_54750(GM_PASS); }
GM_HLE_VOID(fn_4_37F70, A(0), EN_SIZE) { en_createModel_49c0(GM_PASS); }
GM_HLE_INT (fn_4_38140, A(0), EN_SIZE) { z4_selftest(GM_PASS); en_execute(GM_PASS); }
GM_HLE_VOID(fn_4_38170, A(0), EN_SIZE) { en_deleteReady(GM_PASS); }
GM_HLE_INT (fn_4_38180, A(0), EN_SIZE) { en_doDelete(GM_PASS); }
GM_HLE_VOID(fn_4_38190, A(0), EN_SIZE) { en_54be0(GM_PASS); }
GM_HLE_VOID(fn_4_38250, A(0), EN_SIZE) { en_calcModel_4ca0(GM_PASS); }
GM_HLE_VOID(fn_4_38390, A(0), EN_SIZE) { en_calcModel_4de0(GM_PASS); }
GM_HLE_VOID(fn_4_384D0, A(0), EN_SIZE) { en_54f20(GM_PASS); }
GM_HLE_VOID(fn_4_384E0, A(0), EN_SIZE) { en_54f30(GM_PASS); }
GM_HLE_VOID(fn_4_384F0, A(0), EN_SIZE) { en_54f40(GM_PASS); }
GM_HLE_VOID(fn_4_38550, A(0), EN_SIZE) { en_54fa0(GM_PASS); }
GM_HLE_VOID(fn_4_385F0, A(0), EN_SIZE) { en_55040(GM_PASS); }
GM_HLE_INT (fn_4_38690, A(0), EN_SIZE) { en_550e0(GM_PASS); }
GM_HLE_INT (fn_4_38750, A(0), EN_SIZE) { en_551a0(GM_PASS); }
GM_HLE_VOID(fn_4_387C0, A(0), EN_SIZE) { en_55210(GM_PASS); }
GM_HLE_VOID(fn_4_38810, A(0), EN_SIZE) { en_55260(GM_PASS); }
GM_HLE_VOID(fn_4_388B0, A(0), EN_SIZE) { en_55300(GM_PASS); }
GM_HLE_VOID(fn_4_388C0, A(0), EN_SIZE) { en_55310(GM_PASS); }
GM_HLE_VOID(fn_4_38910, A(0), EN_SIZE) { en_55360(GM_PASS); }
GM_HLE_VOID(fn_4_38960, A(0), EN_SIZE) { en_setAnim_53b0(GM_PASS); }
GM_HLE_INT (fn_4_389D0, A(0), EN_SIZE) { en_55420(GM_PASS); }
GM_HLE_VOID(fn_4_389E8, A(0), EN_SIZE) { en_noop_55438(GM_PASS); }
GM_HLE_VOID(fn_4_389F0, A(0), EN_SIZE) { en_55440(GM_PASS); }
GM_HLE_VOID(fn_4_38A00, A(0), EN_SIZE) { en_55450(GM_PASS); }
GM_HLE_VOID(fn_4_38A10, A(0), EN_SIZE) { en_55460(GM_PASS); }
GM_HLE_VOID(fn_4_38A50, A(0), EN_SIZE) { en_554a0(GM_PASS); }
GM_HLE_VOID(fn_4_38A60, A(0), EN_SIZE) { en_554b0(GM_PASS); }
GM_HLE_VOID(fn_4_38AD0, A(0), EN_SIZE) { en_55520(GM_PASS); }
GM_HLE_VOID(fn_4_38B40, A(0), EN_SIZE) { en_55590(GM_PASS); }
GM_HLE_VOID(fn_4_38CA0, A(0), EN_SIZE) { en_556f0(GM_PASS); }
GM_HLE_VOID(fn_4_38D10, A(0), EN_SIZE) { en_55760(GM_PASS); }
GM_HLE_VOID(fn_4_38D80, A(0), EN_SIZE) { en_557d0(GM_PASS); }
GM_HLE_VOID(fn_4_38DF0, A(0), EN_SIZE) { en_55840(GM_PASS); }
GM_HLE_VOID(fn_4_38E60, A(0), EN_SIZE) { en_558b0(GM_PASS); }
GM_HLE_VOID(fn_4_38ED0, A(0), EN_SIZE) { en_55920(GM_PASS); }
GM_HLE_VOID(fn_4_38EE0, A(0), EN_SIZE) { en_55930(GM_PASS); }
GM_HLE_VOID(fn_4_38F10, A(0), EN_SIZE) { en_55960(GM_PASS); }
GM_HLE_VOID(fn_4_38F40, A(0), EN_SIZE) { en_55990(GM_PASS); }
GM_HLE_INT (fn_4_38FC0, A(0), EN_SIZE) { en_55a10(GM_PASS); }
GM_HLE_INT (fn_4_390B0, A(0), EN_SIZE) { en_55b00(GM_PASS); }
GM_HLE_INT (fn_4_39150, A(0), EN_SIZE) { en_55ba0(GM_PASS); }
GM_HLE_VOID(fn_4_39210, A(0), EN_SIZE) { en_55c60(GM_PASS); }
GM_HLE_VOID(fn_4_39220, A(0), EN_SIZE) { en_55c70(GM_PASS); }
GM_HLE_VOID(fn_4_39240, A(0), EN_SIZE) { en_55c90(GM_PASS); }
GM_HLE_INT (fn_4_39270, A(0), EN_SIZE) { en_55cc0(GM_PASS); }
GM_HLE_INT (fn_4_39280, A(0), EN_SIZE) { en_55cd0(GM_PASS); }
GM_HLE_VOID(fn_4_39290, A(0), EN_SIZE) { en_55ce0(GM_PASS); }
GM_HLE_VOID(fn_4_39320, A(0), EN_SIZE) { en_55d70(GM_PASS); }
GM_HLE_INT (fn_4_393B0, A(0), EN_SIZE) { en_55e00(GM_PASS); }
GM_HLE_VOID(fn_4_39460, A(0), EN_SIZE) { en_setAnim_5eb0(GM_PASS); }
GM_HLE_VOID(fn_4_39560, A(0), EN_SIZE) { en_noop_55fb0(GM_PASS); }
GM_HLE_VOID(fn_4_39570, A(0), EN_SIZE) { en_55fc0(GM_PASS); }
GM_HLE_VOID(fn_4_395F0, A(0), EN_SIZE) { en_setAnim_6040(GM_PASS); }
GM_HLE_VOID(fn_4_39710, A(0), EN_SIZE) { en_noop_56160(GM_PASS); }
GM_HLE_VOID(fn_4_39720, A(0), EN_SIZE) { en_56170(GM_PASS); }
GM_HLE_VOID(fn_4_398C0, A(0), EN_SIZE) { en_56310(GM_PASS); }
GM_HLE_VOID(fn_4_399B0, A(0), EN_SIZE) { en_noop_56400(GM_PASS); }
GM_HLE_VOID(fn_4_399C0, A(0), EN_SIZE) { en_56410(GM_PASS); }
GM_HLE_VOID(fn_4_39B10, A(0), EN_SIZE) { en_56560(GM_PASS); }
GM_HLE_VOID(fn_4_39BE0, A(0), EN_SIZE) { en_noop_56630(GM_PASS); }
GM_HLE_VOID(fn_4_39BF0, A(0), EN_SIZE) { en_56640(GM_PASS); }
GM_HLE_VOID(fn_4_39DC0, A(0), EN_SIZE) { en_setAnim_6810(GM_PASS); }
GM_HLE_VOID(fn_4_39E90, A(0), EN_SIZE) { en_noop_568e0(GM_PASS); }
GM_HLE_VOID(fn_4_39EA0, A(0), EN_SIZE) { en_568f0(GM_PASS); }
GM_HLE_VOID(fn_4_39FE0, A(0), EN_SIZE) { en_56a30(GM_PASS); }
GM_HLE_VOID(fn_4_3A040, A(0), EN_SIZE) { en_noop_56a90(GM_PASS); }
GM_HLE_VOID(fn_4_3A050, A(0), EN_SIZE) { en_thunk_56aa0(GM_PASS); }
GM_HLE_VOID(fn_4_3A060, A(0), EN_SIZE) { en_56ab0(GM_PASS); }
GM_HLE_VOID(fn_4_3A0D0, A(0), EN_SIZE) { en_noop_56b20(GM_PASS); }
GM_HLE_VOID(fn_4_3A0E0, A(0), EN_SIZE) { en_56b30(GM_PASS); }
GM_HLE_VOID(fn_4_3A280, A(0), EN_SIZE) { en_56cd0(GM_PASS); }
GM_HLE_VOID(fn_4_3A2E0, A(0), EN_SIZE) { en_noop_56d30(GM_PASS); }
GM_HLE_VOID(fn_4_3A2F0, A(0), EN_SIZE) { en_56d40(GM_PASS); }
GM_HLE_VOID(fn_4_3A330, A(0), EN_SIZE) { en_56d80(GM_PASS); }
GM_HLE_VOID(fn_4_3A390, A(0), EN_SIZE) { en_noop_56de0(GM_PASS); }
GM_HLE_VOID(fn_4_3A3A0, A(0), EN_SIZE) { en_thunk_56df0(GM_PASS); }
GM_HLE_VOID(fn_4_3A3B0, A(0), EN_SIZE) { en_56e00(GM_PASS); }
GM_HLE_VOID(fn_4_3A5C0, A(0), EN_SIZE) { en_thunk_57010(GM_PASS); }
GM_HLE_VOID(fn_4_3A5D0, A(0), EN_SIZE) { en_57020(GM_PASS); }
GM_HLE_VOID(fn_4_3A850, A(0), EN_SIZE) { en_572a0(GM_PASS); }
GM_HLE_VOID(fn_4_3A870, A(0), EN_SIZE) { en_noop_572c0(GM_PASS); }
GM_HLE_VOID(fn_4_3A880, A(0), EN_SIZE) { en_572d0(GM_PASS); }
GM_HLE_VOID(fn_4_3A9B0, A(0), EN_SIZE) { en_57400(GM_PASS); }
GM_HLE_VOID(fn_4_3AA00, A(0), EN_SIZE) { en_thunk_57450(GM_PASS); }
GM_HLE_VOID(fn_4_3AA10, A(0), EN_SIZE) { en_57460(GM_PASS); }
GM_HLE_VOID(fn_4_3AD10, A(0), EN_SIZE) { en_setAnim_7760(GM_PASS); }
GM_HLE_VOID(fn_4_3AE60, A(0), EN_SIZE) { en_thunk_578b0(GM_PASS); }
GM_HLE_VOID(fn_4_3AE70, A(0), EN_SIZE) { en_thunk_578c0(GM_PASS); }
GM_HLE_VOID(fn_4_3AE80, A(0), EN_SIZE) { en_578d0(GM_PASS); }
GM_HLE_VOID(fn_4_3AEE0, A(0), EN_SIZE) { en_thunk_57930(GM_PASS); }
GM_HLE_VOID(fn_4_3AEF0, A(0), EN_SIZE) { en_thunk_57940(GM_PASS); }
GM_HLE_VOID(fn_4_3AF00, A(0), EN_SIZE) { en_57950(GM_PASS); }
GM_HLE_VOID(fn_4_3AF60, A(0), EN_SIZE) { en_thunk_579b0(GM_PASS); }
GM_HLE_VOID(fn_4_3AF70, A(0), EN_SIZE) { en_thunk_579c0(GM_PASS); }
GM_HLE_VOID(fn_4_3AF80, A(0), EN_SIZE) { en_579d0(GM_PASS); }
GM_HLE_VOID(fn_4_3AFE0, A(0), EN_SIZE) { en_thunk_57a30(GM_PASS); }
GM_HLE_VOID(fn_4_3AFF0, A(0), EN_SIZE) { en_57a40(GM_PASS); }
GM_HLE_VOID(fn_4_3B070, A(0), EN_SIZE) { en_57ac0(GM_PASS); }
GM_HLE_VOID(fn_4_3B0D0, A(0), EN_SIZE) { en_thunk_57b20(GM_PASS); }
GM_HLE_VOID(fn_4_3B0E0, A(0), EN_SIZE) { en_thunk_57b30(GM_PASS); }
GM_HLE_VOID(fn_4_3B0F0, A(0), EN_SIZE) { en_setAnim_7b40(GM_PASS); }
GM_HLE_VOID(fn_4_3B200, A(0), EN_SIZE) { en_noop_57c50(GM_PASS); }
GM_HLE_VOID(fn_4_3B210, A(0), EN_SIZE) { en_57c60(GM_PASS); }
GM_HLE_VOID(fn_4_3B2C0, A(0), EN_SIZE) { en_setAnim_7d10(GM_PASS); }
GM_HLE_VOID(fn_4_3B400, A(0), EN_SIZE) { en_noop_57e50(GM_PASS); }
GM_HLE_VOID(fn_4_3B410, A(0), EN_SIZE) { en_57e60(GM_PASS); }
GM_HLE_VOID(fn_4_3B5C0, A(0), EN_SIZE) { en_setAnim_8010(GM_PASS); }
GM_HLE_VOID(fn_4_3B670, A(0), EN_SIZE) { en_noop_580c0(GM_PASS); }
GM_HLE_VOID(fn_4_3B680, A(0), EN_SIZE) { en_580d0(GM_PASS); }
GM_HLE_VOID(fn_4_3B7B0, A(0), EN_SIZE) { en_setAnim_8200(GM_PASS); }
GM_HLE_VOID(fn_4_3B850, A(0), EN_SIZE) { en_noop_582a0(GM_PASS); }
GM_HLE_VOID(fn_4_3B860, A(0), EN_SIZE) { en_582b0(GM_PASS); }
GM_HLE_VOID(fn_4_3B940, A(0), EN_SIZE) { en_setAnim_8390(GM_PASS); }
GM_HLE_VOID(fn_4_3BB30, A(0), EN_SIZE) { en_noop_58580(GM_PASS); }
GM_HLE_VOID(fn_4_3BB40, A(0), EN_SIZE) { en_58590(GM_PASS); }
GM_HLE_VOID(fn_4_3BC00, A(0), EN_SIZE) { en_58650(GM_PASS); }
GM_HLE_VOID(fn_4_3BD10, A(0), EN_SIZE) { en_58760(GM_PASS); }
GM_HLE_VOID(fn_4_3BD30, A(0), EN_SIZE) { en_sinit(GM_PASS); }
GM_HLE_INT (fn_4_3D100, A(0), EN_SIZE) { en_59b50(GM_PASS); }
GM_HLE_INT (fn_4_3D110, A(0), EN_SIZE) { en_59b60(GM_PASS); }
GM_HLE_INT (fn_4_3D120, A(0), EN_SIZE) { en_59b70(GM_PASS); }
GM_HLE_INT (fn_4_3D130, A(0), EN_SIZE) { en_59b80(GM_PASS); }
GM_HLE_INT (fn_4_3D140, A(0), EN_SIZE) { en_59b90(GM_PASS); }
GM_HLE_INT (fn_4_3D150, A(0), EN_SIZE) { en_59ba0(GM_PASS); }
GM_HLE_INT (fn_4_3D160, A(0), EN_SIZE) { en_59bb0(GM_PASS); }
GM_HLE_INT (fn_4_3D170, A(0), EN_SIZE) { en_59bc0(GM_PASS); }
GM_HLE_INT (fn_4_3D180, A(0), EN_SIZE) { en_59bd0(GM_PASS); }
GM_HLE_INT (fn_4_3D190, A(0), EN_SIZE) { en_59be0(GM_PASS); }
GM_HLE_INT (fn_4_3D1A0, A(0), EN_SIZE) { en_59bf0(GM_PASS); }
GM_HLE_INT (fn_4_3D1B0, A(0), EN_SIZE) { en_59c00(GM_PASS); }
GM_HLE_INT (fn_4_3D1C0, A(0), EN_SIZE) { en_59c10(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=boss04)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from one of its class's per-frame functions (the final plan's run, HANDOFF_boss-04.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define Z4_SCRATCH          0x80380000u
#define Z4_SCRATCH_LEN      0x2000
#define Z4_S_PTR            (Z4_SCRATCH + 0x1FF0)
#define Z4_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define Z4_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define Z4_LOWMEM_LEN       0x20000
static const gm_test_t z4_tests[] = {
    GM_TEST(fn_4_29560, 0, ""), GM_TEST(fn_4_29570, 0, ""), GM_TEST(fn_4_29580, 0, ""), GM_TEST(fn_4_29950, 0, ""),
    GM_TEST(fn_4_29960, 0, ""), GM_TEST(fn_4_29970, 0, ""), GM_TEST(fn_4_29A00, 0, ""), GM_TEST(fn_4_29B20, 0, ""),
    GM_TEST(fn_4_29B30, 0, ""), GM_TEST(fn_4_2A3B0, 0, ""), GM_TEST(fn_4_2A3C0, 0, ""), GM_TEST(fn_4_2A3D0, 0, ""),
    GM_TEST(fn_4_2A3E0, 0, ""), GM_TEST(fn_4_2AA10, 0, ""), GM_TEST(fn_4_2AA30, 0, ""), GM_TEST(fn_4_2AA40, 0, ""),
    GM_TEST(fn_4_2AB60, 0, ""), GM_TEST(fn_4_2B790, 0, ""), GM_TEST(fn_4_2B9D0, 0, ""), GM_TEST(fn_4_2C340, 0, ""),
    GM_TEST(fn_4_2C350, 0, ""), GM_TEST(fn_4_2C360, 0, ""), GM_TEST(fn_4_2C370, 0, ""), GM_TEST(fn_4_2C380, 0, ""),
    GM_TEST(fn_4_2C390, 0, ""), GM_TEST(fn_4_2C9F0, 0, ""), GM_TEST(fn_4_2CC10, 0, ""), GM_TEST(fn_4_2CD50, 0, ""),
    GM_TEST(fn_4_2CEE0, 0, ""), GM_TEST(fn_4_2D330, 0, ""), GM_TEST(fn_4_2D9C0, 0, ""), GM_TEST(fn_4_2E6B0, 0, ""),
    GM_TEST(fn_4_2E7D0, 0, ""), GM_TEST(fn_4_2EFC0, 0, ""), GM_TEST(fn_4_2F610, 0, ""), GM_TEST(fn_4_2F620, 0, ""),
    GM_TEST(fn_4_2F630, 0, ""), GM_TEST(fn_4_2F6B0, 0, ""), GM_TEST(fn_4_2F6D0, 0, ""), GM_TEST(fn_4_2F6E0, 0, ""),
    GM_TEST(fn_4_2F6F0, 0, ""), GM_TEST(fn_4_2F700, 0, ""), GM_TEST(fn_4_2F710, 0, ""), GM_TEST(fn_4_2F720, 0, ""),
    GM_TEST(fn_4_2F730, 0, ""), GM_TEST(fn_4_2F740, 0, ""), GM_TEST(fn_4_2F750, 0, "ii"), GM_TEST(fn_4_2F794, 0, ""),
    GM_TEST(fn_4_2F7BC, 0, ""), GM_TEST(fn_4_2F7C0, 0, ""), GM_TEST(fn_4_2F830, 0, ""), GM_TEST(fn_4_2F840, 0, ""),
    GM_TEST(fn_4_2F850, 0, ""), GM_TEST(fn_4_2F860, 0, ""), GM_TEST(fn_4_2FCC0, 0, ""), GM_TEST(fn_4_2FCD0, 0, ""),
    GM_TEST(fn_4_30350, 0, ""), GM_TEST(fn_4_30460, 0, ""), GM_TEST(fn_4_30C10, 0, ""), GM_TEST(fn_4_31310, 0, ""),
    GM_TEST(fn_4_31320, 0, ""), GM_TEST(fn_4_31330, 0, ""), GM_TEST(fn_4_313C0, 0, ""), GM_TEST(fn_4_31520, 0, ""),
    GM_TEST(fn_4_317A0, 0, ""), GM_TEST(fn_4_31800, 0, ""), GM_TEST(fn_4_31810, 0, ""), GM_TEST(fn_4_31F60, 0, ""),
    GM_TEST(fn_4_31F70, 0, ""), GM_TEST(fn_4_326E0, 0, ""), GM_TEST(fn_4_33B50, 0, ""), GM_TEST(fn_4_33D60, 0, ""),
    GM_TEST(fn_4_34120, 0, ""), GM_TEST(fn_4_342F0, 0, ""), GM_TEST(fn_4_34380, 0, ""), GM_TEST(fn_4_348C0, 0, ""),
    GM_TEST(fn_4_348D0, 0, ""), GM_TEST(fn_4_348E0, 0, ""), GM_TEST(fn_4_348F0, 0, ""), GM_TEST(fn_4_34C40, 0, ""),
    GM_TEST(fn_4_34C50, 0, ""), GM_TEST(fn_4_34C60, 0, ""), GM_TEST(fn_4_34C70, 0, ""), GM_TEST(fn_4_34C80, 0, ""),
    GM_TEST(fn_4_34C90, 0, ""), GM_TEST(fn_4_35040, 0, ""), GM_TEST(fn_4_35050, 0, ""), GM_TEST(fn_4_35400, 0, "iP"),
    GM_TEST(fn_4_35540, 0, ""), GM_TEST(fn_4_35680, 0, "iP"), GM_TEST(fn_4_35760, 0, ""), GM_TEST(fn_4_35770, 0, ""),
    GM_TEST(fn_4_35780, 0, "P"), GM_TEST(fn_4_357A0, 0, ""), GM_TEST(fn_4_35850, 0, "P"), GM_TEST(fn_4_35880, 0, ""),
    GM_TEST(fn_4_35890, 0, ""), GM_TEST(fn_4_35A60, 0, ""), GM_TEST(fn_4_35A70, 0, ""), GM_TEST(fn_4_35B00, 0, ""),
    GM_TEST(fn_4_35D00, 0, ""), GM_TEST(fn_4_35EC0, 0, ""), GM_TEST(fn_4_360B0, 0, ""), GM_TEST(fn_4_36370, 0, ""),
    GM_TEST(fn_4_36550, 0, ""), GM_TEST(fn_4_36810, 0, ""), GM_TEST(fn_4_36D20, 0, "P"), GM_TEST(fn_4_36D40, 0, ""),
    GM_TEST(fn_4_378B0, 0, ""), GM_TEST(fn_4_378C0, 0, ""), GM_TEST(fn_4_378D0, 0, ""), GM_TEST(fn_4_37C70, 0, ""),
    GM_TEST(fn_4_37C80, 0, ""), GM_TEST(fn_4_37C90, 0, ""), GM_TEST(fn_4_37CA0, 0, ""), GM_TEST(fn_4_37CB0, 0, ""),
    GM_TEST(fn_4_37CC0, 0, ""), GM_TEST(fn_4_37CD0, 0, ""), GM_TEST(fn_4_37CE0, 0, ""), GM_TEST(fn_4_37CF0, 0, ""),
    GM_TEST(fn_4_38170, 0, ""), GM_TEST(fn_4_38180, 0, ""), GM_TEST(fn_4_388B0, 0, ""), GM_TEST(fn_4_389E8, 0, ""),
    GM_TEST(fn_4_389F0, 0, ""), GM_TEST(fn_4_38A00, 0, ""), GM_TEST(fn_4_38A50, 0, ""), GM_TEST(fn_4_39210, 0, ""),
    GM_TEST(fn_4_39220, 0, "P"), GM_TEST(fn_4_39240, 0, "P"), GM_TEST(fn_4_39270, 0, ""), GM_TEST(fn_4_39280, 0, ""),
    GM_TEST(fn_4_39560, 0, ""), GM_TEST(fn_4_39710, 0, ""), GM_TEST(fn_4_399B0, 0, ""), GM_TEST(fn_4_39BE0, 0, ""),
    GM_TEST(fn_4_39E90, 0, ""), GM_TEST(fn_4_3A040, 0, ""), GM_TEST(fn_4_3A0D0, 0, ""), GM_TEST(fn_4_3A2E0, 0, ""),
    GM_TEST(fn_4_3A390, 0, ""), GM_TEST(fn_4_3A850, 0, "P"), GM_TEST(fn_4_3A870, 0, ""), GM_TEST(fn_4_3B200, 0, ""),
    GM_TEST(fn_4_3B400, 0, ""), GM_TEST(fn_4_3B670, 0, ""), GM_TEST(fn_4_3B850, 0, ""), GM_TEST(fn_4_3BB30, 0, ""),
    GM_TEST(fn_4_3D100, 0, ""), GM_TEST(fn_4_3D110, 0, ""), GM_TEST(fn_4_3D120, 0, ""), GM_TEST(fn_4_3D130, 0, ""),
    GM_TEST(fn_4_3D140, 0, ""), GM_TEST(fn_4_3D150, 0, ""), GM_TEST(fn_4_3D160, 0, ""), GM_TEST(fn_4_3D170, 0, ""),
    GM_TEST(fn_4_3D180, 0, ""), GM_TEST(fn_4_3D190, 0, ""), GM_TEST(fn_4_3D1A0, 0, ""), GM_TEST(fn_4_3D1B0, 0, ""),
    GM_TEST(fn_4_3D1C0, 0, ""),
};
static void z4_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < Z4_SCRATCH_LEN; a += 4)
        gm_set_u32(Z4_SCRATCH + a, gm_rand() % 2 ? Z4_SCRATCH + (gm_rand() % Z4_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t z4_arg(char k) {
    if (k == 'P') return Z4_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void z4_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("boss04")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { Z4_SCRATCH, Z4_SCRATCH_LEN, Z4_LOWMEM, Z4_LOWMEM_LEN };
    const gm_selftest_t t = { "boss04", z4_tests, (int)(sizeof z4_tests / sizeof *z4_tests), 300, r, 2, z4_randomize, z4_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
