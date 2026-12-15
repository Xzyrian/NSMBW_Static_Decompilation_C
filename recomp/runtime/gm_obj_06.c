/* gm_obj_06.c - d_basesNP's stage-object units (linked 0x807FD840-0x8080EC4F), the profiles built
 * at 0x807FD840-0x8080B220: daHanaMountain_c (HANA_MOUNTAIN), daHandLight_c (HAND_RIGHT),
 * daIceAshiba_c (ICE_ASHIBA), daIceAshibaRail_c (ICE_ASHIBA_RAIL), daIceAshibaWater_c
 * (ICE_ASHIBA_WATER), daIceCube_c (ICECUBE), daIceLump_c (ICELUMP), daIntermittent_c
 * (INTERMITTENT), daItemKey_c (AC_ITEM_KEY), daIwaoRock_c (IWAO_ROCK), daJrClownA_c (JR_CLOWN_A),
 * daJrClownB_c (JR_CLOWN_B), daJrClownC_c (JR_CLOWN_C): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-06.md). Functions that were in gm_bs_bases.c (the
 * module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daHanaMountain_c, daIceAshiba_c, daIceAshibaRail_c, daIwaoRock_c); the virtuals by
 * their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's from its d_enemy.hpp);
 * the rest by use (a name whose comment starts "probably" is a reading of its calls and fields,
 * not of every branch; "not read further" lists what a function calls and reads). Not here: the
 * StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define HM_SIZE             920         /* daHanaMountain_c */
#define HR_SIZE             1496        /* daHandLight_c */
#define IA_SIZE             1288        /* daIceAshiba_c */
#define IAR_SIZE            1336        /* daIceAshibaRail_c */
#define IAW_SIZE            1288        /* daIceAshibaWater_c */
#define IC_SIZE             3488        /* daIceCube_c */
#define ICE_SIZE            1440        /* daIceLump_c */
#define IN_SIZE             5752        /* daIntermittent_c */
#define IK_SIZE             1096        /* daItemKey_c */
#define IR_SIZE             976         /* daIwaoRock_c */
#define JCA_SIZE            3464        /* daJrClownA_c */
#define JCB_SIZE            3560        /* daJrClownB_c */
#define JCC_SIZE            3760        /* daJrClownC_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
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
#define AC_SPEED_F          268         /* dBaseActor_c: float mSpeedF (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F0808          0x802F0808u /* (by use) */
#define D_80306F78          0x80306F78u /* (by use) */
#define D_80318D78          0x80318D78u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_8032989C          0x8032989Cu /* (by use) */
#define D_80355CD0          0x80355CD0u /* (by use) */
#define D_80355D0C          0x80355D0Cu /* (by use) */
#define D_803578F4          0x803578F4u /* (by use) */
#define D_80357974          0x80357974u /* (by use) */
#define D_803579B4          0x803579B4u /* (by use) */
#define D_803579F4          0x803579F4u /* (by use) */
#define D_80357A34          0x80357A34u /* (by use) */
#define D_80357A74          0x80357A74u /* (by use) */
#define D_80357AB4          0x80357AB4u /* (by use) */
#define D_80357DDC          0x80357DDCu /* (by use) */
#define D_80357E1C          0x80357E1Cu /* (by use) */
#define D_80357E5C          0x80357E5Cu /* (by use) */
#define D_80357E9C          0x80357E9Cu /* (by use) */
#define D_80357EDC          0x80357EDCu /* (by use) */
#define D_80357F1C          0x80357F1Cu /* (by use) */
#define D_80357F5C          0x80357F5Cu /* (by use) */
#define D_80357F9C          0x80357F9Cu /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_807FE790          0x807FE790u /* (by use) */
#define EFFACTORMNG_P       0x80429EE8u /* dEffActorMng_c::m_instance */
#define FN_IC_5F0           0x808005F0u /* ic_5f0 (a function pointer) */
#define FN_IC_630           0x80800630u /* ic_630 (a function pointer) */
#define FN_IC_670           0x80800670u /* ic_670 (a function pointer) */
#define FN_IN_1E50          0x80801E50u /* in_1e50 (a function pointer) */
#define FN_IN_1EF0          0x80801EF0u /* in_1ef0 (a function pointer) */
#define FN_JCA_NOOP_4EC0    0x80804EC0u /* jca_noop_4ec0 (a function pointer) */
#define FN_JCB_AE20         0x8080AE20u /* jcb_ae20 (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x80937390u /* 0f */
#define F_0_00390625        0x809373F8u /* 0.00390625f */
#define F_0_00390625_742C   0x8093742Cu /* 0.00390625f */
#define F_0_00390625_7480   0x80937480u /* 0.00390625f */
#define F_0_0078125         0x80937784u /* 0.0078125f */
#define F_0_1               0x809376F0u /* 0.1f */
#define F_0_15              0x8093779Cu /* 0.15f */
#define F_0_5               0x80937434u /* 0.5f */
#define F_0_5_7478          0x80937478u /* 0.5f */
#define F_0_5_7734          0x80937734u /* 0.5f */
#define F_0_6               0x8093772Cu /* 0.6f */
#define F_0_740C            0x8093740Cu /* 0f */
#define F_0_7430            0x80937430u /* 0f */
#define F_0_7494            0x80937494u /* 0f */
#define F_0_7520            0x80937520u /* 0f */
#define F_0_7620            0x80937620u /* 0f */
#define F_0_76C8            0x809376C8u /* 0f */
#define F_0_771C            0x8093771Cu /* 0f */
#define F_0_788C            0x8093788Cu /* 0f */
#define F_1                 0x809374A0u /* 1f */
#define F_1024              0x809373F0u /* 1024f */
#define F_16                0x8042C330u /* 16f */
#define F_16384             0x80937778u /* 16384f */
#define F_182_044           0x8042DCDCu /* 182.044f */
#define F_1900              0x80937788u /* 1900f */
#define F_1_74E4            0x809374E4u /* 1f */
#define F_1_7590            0x80937590u /* 1f */
#define F_1_76D8            0x809376D8u /* 1f */
#define F_1_78AC            0x809378ACu /* 1f */
#define F_2                 0x80937504u /* 2f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_2_5               0x8093777Cu /* 2.5f */
#define F_2_7524            0x80937524u /* 2f */
#define F_2_76F4            0x809376F4u /* 2f */
#define F_32                0x809374C4u /* 32f */
#define F_32_74FC           0x809374FCu /* 32f */
#define F_32_78A8           0x809378A8u /* 32f */
#define F_3_40282e38        0x80937730u /* 3.40282e+38f */
#define F_4                 0x80937630u /* 4f */
#define F_40                0x809374C0u /* 40f */
#define F_400               0x80937500u /* 400f */
#define F_4_78B4            0x809378B4u /* 4f */
#define F_5                 0x80937754u /* 5f */
#define F_5500              0x809375A0u /* 5500f */
#define F_56                0x80937748u /* 56f */
#define F_700               0x80937418u /* 700f */
#define F_700_7460          0x80937460u /* 700f */
#define F_80                0x8042BB08u /* 80f */
#define F_9000              0x80937634u /* 9000f */
#define F_M0_5625           0x80937498u /* -0.5625f */
#define F_M1                0x80937410u /* -1f */
#define HM_VTABLE           0x8095D034u /* daHanaMountain_c's vtable */
#define HR_BSS_8E48         0x80998E48u /* (daHandLight_c's bss, by use) */
#define HR_BSS_8E4C         0x80998E4Cu /* (daHandLight_c's bss, by use) */
#define HR_BSS_8E58         0x80998E58u /* (daHandLight_c's bss, by use) */
#define HR_DATA_D290        0x8095D290u /* (daHandLight_c's data, by use) */
#define HR_DATA_D318        0x8095D318u /* (daHandLight_c's data, by use) */
#define HR_PROFILE          0x8095D108u /* the profile HAND_RIGHT (its build first) and the unit's data after it */
#define HR_RO_7390          0x80937390u /* (daHandLight_c's rodata, by use) */
#define HR_SID_MOVE         0x80998E64u /* daHandLight_c StateID_Move (sFStateID_c, its static init) */
#define HR_VTABLE           0x8095D1A0u /* daHandLight_c's vtable */
#define IAR_RO_7418         0x80937418u /* (daIceAshibaRail_c's rodata, by use) */
#define IAR_VTABLE          0x8095D484u /* daIceAshibaRail_c's vtable */
#define IAW_BSS_8EA8        0x80998EA8u /* (daIceAshibaWater_c's bss, by use) */
#define IAW_DATA_D800       0x8095D800u /* (daIceAshibaWater_c's data, by use) */
#define IAW_PROFILE         0x8095D570u /* the profile ICE_ASHIBA_WATER (its build first) and the unit's data after it */
#define IAW_RO_7438         0x80937438u /* (daIceAshibaWater_c's rodata, by use) */
#define IAW_SID_MOVEUNDERWATER 0x80998F38u /* daIceAshibaWater_c StateID_MoveUnderWater (sFStateID_c, its static init) */
#define IAW_SID_MOVEUNDERWATERAPPEAR 0x80998EB8u /* daIceAshibaWater_c StateID_MoveUnderWaterAppear (sFStateID_c, its static init) */
#define IAW_SID_MOVEUNDERWATERDISAPPEAR 0x80998F78u /* daIceAshibaWater_c StateID_MoveUnderWaterDisappear (sFStateID_c, its static init) */
#define IAW_SID_MOVEUPPERWATER 0x80998EF8u /* daIceAshibaWater_c StateID_MoveUpperWater (sFStateID_c, its static init) */
#define IAW_SID_QUIT        0x80998FB8u /* daIceAshibaWater_c StateID_Quit (sFStateID_c, its static init) */
#define IAW_VTABLE          0x8095D57Cu /* daIceAshibaWater_c's vtable */
#define IA_BSS_8E98         0x80998E98u /* (daIceAshiba_c's bss, by use) */
#define IA_RO_73D0          0x809373D0u /* (daIceAshiba_c's rodata, by use) */
#define IA_VTABLE           0x8095D38Cu /* daIceAshiba_c's vtable */
#define ICE_BSS_9068        0x80999068u /* (daIceLump_c's bss, by use) */
#define ICE_BSS_90E8        0x809990E8u /* (daIceLump_c's bss, by use) */
#define ICE_BSS_90F0        0x809990F0u /* (daIceLump_c's bss, by use) */
#define ICE_DATA_DD78       0x8095DD78u /* (daIceLump_c's data, by use) */
#define ICE_DATA_DDAC       0x8095DDACu /* (daIceLump_c's data, by use) */
#define ICE_DATA_DDC0       0x8095DDC0u /* (daIceLump_c's data, by use) */
#define ICE_PROFILE         0x8095DBD0u /* the profile ICELUMP (its build first) and the unit's data after it */
#define ICE_RO_74D0         0x809374D0u /* (daIceLump_c's rodata, by use) */
#define ICE_SID_CRACK       0x809990B8u /* daIceLump_c StateID_Crack (sFStateID_c, its static init) */
#define ICE_SID_WAIT        0x80999078u /* daIceLump_c StateID_Wait (sFStateID_c, its static init) */
#define ICE_VTABLE          0x8095DC18u /* daIceLump_c's vtable */
#define IC_BSS_8FE8         0x80998FE8u /* (daIceCube_c's bss, by use) */
#define IC_DATA_C3E8        0x8095C3E8u /* (daIceCube_c's data, by use) */
#define IC_DATA_C3F8        0x8095C3F8u /* (daIceCube_c's data, by use) */
#define IC_DATA_C408        0x8095C408u /* (daIceCube_c's data, by use) */
#define IC_DATA_C418        0x8095C418u /* (daIceCube_c's data, by use) */
#define IC_DATA_C428        0x8095C428u /* (daIceCube_c's data, by use) */
#define IC_DATA_C438        0x8095C438u /* (daIceCube_c's data, by use) */
#define IC_DATA_C448        0x8095C448u /* (daIceCube_c's data, by use) */
#define IC_DATA_C458        0x8095C458u /* (daIceCube_c's data, by use) */
#define IC_DATA_C468        0x8095C468u /* (daIceCube_c's data, by use) */
#define IC_DATA_D844        0x8095D844u /* (daIceCube_c's data, by use) */
#define IC_DATA_DB10        0x8095DB10u /* (daIceCube_c's data, by use) */
#define IC_DATA_FDD0        0x8094FDD0u /* (daIceCube_c's data, by use) */
#define IC_PROFILE          0x8095D838u /* the profile ICECUBE (its build first) and the unit's data after it */
#define IC_RO_74A0          0x809374A0u /* (daIceCube_c's rodata, by use) */
#define IC_SID_MELT         0x80999038u /* daIceCube_c StateID_Melt (sFStateID_c, its static init) */
#define IC_SID_WAIT         0x80998FF8u /* daIceCube_c StateID_Wait (sFStateID_c, its static init) */
#define IC_VTABLE           0x8095D868u /* daIceCube_c's vtable */
#define IK_BSS_9278         0x80999278u /* (daItemKey_c's bss, by use) */
#define IK_DATA_E124        0x8095E124u /* (daItemKey_c's data, by use) */
#define IK_DATA_E338        0x8095E338u /* (daItemKey_c's data, by use) */
#define IK_PROFILE          0x8095E118u /* the profile AC_ITEM_KEY (its build first) and the unit's data after it */
#define IK_RO_75E0          0x809375E0u /* (daItemKey_c's rodata, by use) */
#define IK_SID_GETUPDEMO    0x809992C8u /* daItemKey_c StateID_GetUpDemo (sFStateID_c, its static init) */
#define IK_SID_UIJUMPDEMO   0x80999348u /* daItemKey_c StateID_UIJumpDemo (sFStateID_c, its static init) */
#define IK_SID_UPDEMOWAIT   0x80999308u /* daItemKey_c StateID_UpDemoWait (sFStateID_c, its static init) */
#define IK_SID_WAIT         0x80999288u /* daItemKey_c StateID_Wait (sFStateID_c, its static init) */
#define IK_VTABLE           0x8095E148u /* daItemKey_c's vtable */
#define IN_BSS_9138         0x80999138u /* (daIntermittent_c's bss, by use) */
#define IN_DATA_DDF4        0x8095DDF4u /* (daIntermittent_c's data, by use) */
#define IN_DATA_DE00        0x8095DE00u /* (daIntermittent_c's data, by use) */
#define IN_DATA_DE10        0x8095DE10u /* (daIntermittent_c's data, by use) */
#define IN_DATA_DE20        0x8095DE20u /* (daIntermittent_c's data, by use) */
#define IN_DATA_DE44        0x8095DE44u /* (daIntermittent_c's data, by use) */
#define IN_DATA_DE58        0x8095DE58u /* (daIntermittent_c's data, by use) */
#define IN_DATA_E0B8        0x8095E0B8u /* (daIntermittent_c's data, by use) */
#define IN_DATA_E0EC        0x8095E0ECu /* (daIntermittent_c's data, by use) */
#define IN_DATA_E100        0x8095E100u /* (daIntermittent_c's data, by use) */
#define IN_PROFILE          0x8095DDD0u /* the profile INTERMITTENT (its build first) and the unit's data after it */
#define IN_RO_7520          0x80937520u /* (daIntermittent_c's rodata, by use) */
#define IN_RO_7528          0x80937528u /* (daIntermittent_c's rodata, by use) */
#define IN_SID_APPEAR       0x80999148u /* daIntermittent_c StateID_Appear (sFStateID_c, its static init) */
#define IN_SID_SPLUSH       0x80999208u /* daIntermittent_c StateID_Splush (sFStateID_c, its static init) */
#define IN_SID_SPLUSHBEGIN  0x809991C8u /* daIntermittent_c StateID_SplushBegin (sFStateID_c, its static init) */
#define IN_SID_SPLUSHEND    0x80999248u /* daIntermittent_c StateID_SplushEnd (sFStateID_c, its static init) */
#define IN_SID_WAIT         0x80999188u /* daIntermittent_c StateID_Wait (sFStateID_c, its static init) */
#define IN_VTABLE           0x8095DE70u /* daIntermittent_c's vtable */
#define IR_VTABLE           0x8095E380u /* daIwaoRock_c's vtable */
#define JCA_BSS_9378        0x80999378u /* (daJrClownA_c's bss, by use) */
#define JCA_DATA_E46C       0x8095E46Cu /* (daJrClownA_c's data, by use) */
#define JCA_DATA_E490       0x8095E490u /* (daJrClownA_c's data, by use) */
#define JCA_DATA_E498       0x8095E498u /* (daJrClownA_c's data, by use) */
#define JCA_DATA_E924       0x8095E924u /* (daJrClownA_c's data, by use) */
#define JCA_PROFILE         0x8095E460u /* the profile JR_CLOWN_A (its build first) and the unit's data after it */
#define JCA_RO_7648         0x80937648u /* (daJrClownA_c's rodata, by use) */
#define JCA_SID_MOVE        0x80999404u /* daJrClownA_c StateID_Move (sFStateID_c, its static init) */
#define JCA_VTABLE          0x8095E4A8u /* daJrClownA_c's vtable */
#define JCB_BSS_9438        0x80999438u /* (daJrClownB_c's bss, by use) */
#define JCB_BSS_C740        0x80B8C740u /* (daJrClownB_c's bss, by use) */
#define JCB_BSS_C780        0x80B8C780u /* (daJrClownB_c's bss, by use) */
#define JCB_BSS_C7C0        0x80B8C7C0u /* (daJrClownB_c's bss, by use) */
#define JCB_DATA_E990       0x8095E990u /* (daJrClownB_c's data, by use) */
#define JCB_DATA_E9A0       0x8095E9A0u /* (daJrClownB_c's data, by use) */
#define JCB_DATA_E9D0       0x8095E9D0u /* (daJrClownB_c's data, by use) */
#define JCB_DATA_EA98       0x8095EA98u /* (daJrClownB_c's data, by use) */
#define JCB_DATA_F0BC       0x8095F0BCu /* (daJrClownB_c's data, by use) */
#define JCB_DATA_F0F0       0x8095F0F0u /* (daJrClownB_c's data, by use) */
#define JCB_RO_7708         0x80937708u /* (daJrClownB_c's rodata, by use) */
#define JCB_SID_ALIGNMOVE   0x80999558u /* daJrClownB_c StateID_AlignMove (sFStateID_c, its static init) */
#define JCB_SID_ESCAPEMOVE  0x80999518u /* daJrClownB_c StateID_EscapeMove (sFStateID_c, its static init) */
#define JCB_SID_MOVE        0x809994D4u /* daJrClownB_c StateID_Move (sFStateID_c, its static init) */
#define JCB_SID_THRUST      0x809995D8u /* daJrClownB_c StateID_Thrust (sFStateID_c, its static init) */
#define JCB_SID_THRUSTONNODMG 0x80999618u /* daJrClownB_c StateID_ThrustOnNoDmg (sFStateID_c, its static init) */
#define JCB_VTABLE          0x8095EAE0u /* daJrClownB_c's vtable */
#define JCC_BSS_9650        0x80999650u /* (daJrClownC_c's bss, by use) */
#define JCC_DATA_F134       0x8095F134u /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F17C       0x8095F17Cu /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F18C       0x8095F18Cu /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F194       0x8095F194u /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F19C       0x8095F19Cu /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F1AC       0x8095F1ACu /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F1B8       0x8095F1B8u /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F894       0x8095F894u /* (daJrClownC_c's data, by use) */
#define JCC_DATA_F8C8       0x8095F8C8u /* (daJrClownC_c's data, by use) */
#define JCC_DATA_FDD0       0x8094FDD0u /* (daJrClownC_c's data, by use) */
#define JCC_MEMBER_VT_F580  0x8095F580u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define JCC_PROFILE         0x8095F128u /* the profile JR_CLOWN_C (its build first) and the unit's data after it */
#define JCC_RO_77F0         0x809377F0u /* (daJrClownC_c's rodata, by use) */
#define JCC_SID_BOMBARD     0x809997A0u /* daJrClownC_c StateID_Bombard (sFStateID_c, its static init) */
#define JCC_SID_DAMAGED     0x809997DCu /* daJrClownC_c StateID_Damaged (sFStateID_c, its static init) */
#define JCC_SID_MOVE        0x8099965Cu /* daJrClownC_c StateID_Move (sFStateID_c, its static init) */
#define JCC_VTABLE          0x8095F1C8u /* daJrClownC_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */

/* 0x807FD840: the profile's build (HANA_MOUNTAIN): new daHanaMountain_c, its constructor inlined (the vtable 0x8095D034) */
static void hm_build(GM_CTX) {
    I2_FN(0x807FD840u);
    R(3) = 920;
    BL(0x807FD858u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FD868u, hle___ct__13dStageActor_cFv);
        R(3) = HM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807FD890: daHanaMountain_c::create (vtable 0x8095D034 + 0x8) */
static void hm_create(GM_CTX) {
    R(3) = 1;
}

/* 0x807FD8A0: daHanaMountain_c::execute (vtable 0x8095D034 + 0x20) */
static void hm_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x807FD8B0: daHanaMountain_c::draw (vtable 0x8095D034 + 0x2C) */
static void hm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807FD8C0: daHanaMountain_c::deleteReady (vtable 0x8095D034 + 0x38) */
static void hm_deleteReady(GM_CTX) {
    return;
}

/* 0x807FD8D0: daHanaMountain_c::doDelete (vtable 0x8095D034 + 0x14) */
static void hm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807FD8E0: daHanaMountain_c::dtor (vtable 0x8095D034 + 0x48) */
static void hm_dtor(GM_CTX) {
    I2_FN(0x807FD8E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x807FD90Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807FD91Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807FD940: the profile's build (HAND_RIGHT): new daHandLight_c, its constructor inlined (the vtable 0x8095D1A0) */
static void hr_build(GM_CTX) {
    I2_FN(0x807FD940u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1496;
    BL(0x807FD95Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FD96Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(28) + 1004;
        R(4) = HR_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x807FD980u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1032, R(29));
        R(3) = R(28) + 1036;
        BL(0x807FD990u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1112;
        NV_R(30, D_803295D8);
        gm_set_u32(R(28) + 1100, R(30));
        gm_set_u32(R(28) + 1104, R(29));
        gm_set_u32(R(28) + 1108, R(29));
        BL(0x807FD9ACu, hle___ct__12mAllocator_cFv);
        R(3) = R(28) + 1156;
        NV_R(31, D_80329578);
        gm_set_u32(R(28) + 1100, R(31));
        gm_set_u32(R(28) + 1140, R(29));
        gm_set_u32(R(28) + 1144, R(30));
        gm_set_u32(R(28) + 1148, R(29));
        gm_set_u32(R(28) + 1152, R(29));
        BL(0x807FD9D0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(28) + 1144, R(3));
        R(3) = R(28) + 1188;
        gm_set_u32(R(28) + 1184, R(29));
        BL(0x807FD9E8u, hle_fn_8016A740);
        R(3) = 0x80930000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(28) + 1216, R(4));
        LFS(0, F_0);
        NV_R(27, R(28) + 1244);
        STFS(R(28) + 1232, 0);
        R(3) = R(27);
        gm_set_u32(R(28) + 1236, R(29));
        gm_set_u32(R(28) + 1240, R(29));
        BL(0x807FDA14u, hle_fn_8016A740);
        R(3) = R(27) + 28;
        BL(0x807FDA1Cu, fn_800CCD90);
        R(3) = R(27) + 84;
        BL(0x807FDA24u, hle_fn_8016A740);
        gm_set_u32(R(27) + 112, R(29));
        R(3) = R(27) + 116;
        BL(0x807FDA30u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(27) + 180, R(30));
        R(3) = R(27) + 192;
        gm_set_u32(R(27) + 184, R(29));
        gm_set_u32(R(27) + 188, R(29));
        BL(0x807FDA44u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 180, R(31));
        R(3) = HR_DATA_D290;
        gm_set_u32(R(27) + 220, R(29));
        gm_set_u32(R(28) + 1480, R(3));
        gm_set_u32(R(28) + 1484, R(28));
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x807FDA80: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8095D290) (by use) */
static void hr_stateIfD290_dtor(GM_CTX) {
    I2_FN(0x807FDA80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807FDAA8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807FDAC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls fn_8016A7F0, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A2A0 ..; fields + 116 (by use) */
static void hr_createModel_dac0(GM_CTX) {
    I2_FN(0x807FDAC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, HR_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 84;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807FDB04u, hle_fn_8016A7F0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 48;
    R(3) = R(3) + 4;
    BL(0x807FDB1Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 112, R(3));
    R(3) = R(29) + 112;
    R(4) = R(31) + 72;
    BL(0x807FDB2Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 116;
    R(4) = sp + 16;
    R(5) = R(29) + 84;
    R(6) = 804;
    R(7) = 1;
    R(8) = 0;
    BL(0x807FDB50u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 116;
    BL(0x807FDB58u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 116;
    R(4) = 127;
    R(5) = 134;
    BL(0x807FDB68u, hle_fn_8016A2A0);
    R(3) = R(29) + 112;
    R(4) = R(31) + 72;
    BL(0x807FDB74u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + AC_POS_Z;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 84;
    R(7) = 0;
    R(8) = 1;
    BL(0x807FDB9Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + AC_POS_Z;
    R(4) = R(29) + 116;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x807FDBB8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 116);
    R(3) = R(29) + 116;
    R(4) = R(29) + AC_POS_Z;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FDBD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 84;
    BL(0x807FDBD8u, hle_fn_8016A8E0);
}

/* 0x807FDC00: not read further (by use): calls hr_createModel_dac0; fields + 28 */
static void hr_fdc00(GM_CTX) {
    I2_FN(0x807FDC00u);
    R(5) = 7;
    NV_R(31, R(3));
    R(4) = R(31);
    R(12) = gm_u32(R(3) + 28);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    R(3) = R(3) + 28;
    { ctx->lr = 0x807FDC30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807FDC38u, hle_fn_2_90310);
}

/* 0x807FDC50: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, PSMTXConcat_801C0540, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, fn_8000D500 ..; fields + 56, + 58, + 180, + 224, + 228, + 232 (by use) */
static void hr_calcModel_dc50(GM_CTX) {
    I2_FN(0x807FDC50u);
    gptr sp = gm_frame_sp;
    LFS(3, R(4) + 0);
    R(0) = 0;
    LFS(2, R(4) + 4);
    NV_R(31, HR_RO_7390);
    LFS(1, R(4) + 8);
    NV_R(30, R(5));
    LFS(4, R(31) + 0);
    NV_R(29, R(4));
    LFS(0, R(31) + 24);
    NV_R(28, R(3));
    LFS(5, R(3) + AC_SCALE_Y);
    STFS(R(3) + 32, 3);
    STFS(R(3) + 36, 2);
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 5);
    STFS(R(3) + 48, 4);
    STFS(R(3) + 52, 4);
    st16(base, (R(3) + 56), R(0));
    st16(base, (R(3) + 58), R(5));
    STFS(R(3) + 60, 0);
    STFS(R(3) + 64, 0);
    { uint32_t ea_ = R(3) + 28; R(12) = ld32(base, ea_); R(3) = ea_; }
    STFS(sp + 32, 5);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 36, 4);
    STFS(sp + 40, 4);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FDCE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + AC_POS_Z);
    R(3) = R(28) + AC_POS_Z;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FDCF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = 0x809A0000u;
    R(0) = gm_u8(HR_BSS_8E48);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x809A0000u;
        LFS(1, R(31) + 28);
        R(3) = R(4) - 29108;
        LFS(0, R(31) + 24);
        R(0) = 1;
        STFS(HR_BSS_8E4C, 1);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(5) - 29112, (uint8_t)R(0));
    }
    LFS(3, sp + 32);
    R(3) = sp + 96;
    LFS(0, R(28) + AC_SCALE_Z);
    LFS(4, sp + 40);
    FS(0, F(3) + F(0));
    LFS(3, sp + 36);
    STFS(sp + 24, 3);
    LFS(2, R(29) + 4);
    LFS(1, R(29) + 0);
    LFS(3, R(31) + 32);
    STFS(sp + 28, 4);
    STFS(sp + 20, 0);
    BL(0x807FDD5Cu, PSMTXTrans_801C0BD0);
    R(0) = (uint32_t)-(int32_t)R(30);
    st16(base, sp + 8, R(0));
    R(3) = sp + 96;
    R(4) = sp + 8;
    BL(0x807FDD70u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, sp + 20);
    R(3) = sp + 48;
    LFS(2, sp + 24);
    LFS(3, sp + 28);
    BL(0x807FDD84u, PSMTXTrans_801C0BD0);
    R(3) = sp + 96;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x807FDD94u, PSMTXConcat_801C0540);
    R(3) = R(28) + 116;
    R(4) = sp + 96;
    BL(0x807FDDA0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28) + 116;
    R(4) = HR_BSS_8E4C;
    BL(0x807FDDB0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = sp + 16;
    R(4) = R(28) + 116;
    R(5) = 0;
    R(6) = 2;
    BL(0x807FDDC4u, fn_8000D500);
    R(0) = gm_u8(R(28) + AC_SPEED_X);
    R(3) = R(28) + 116;
    gm_set_u8(sp + 19, (uint8_t)R(0));
    R(6) = sp + 12;
    R(4) = 0;
    R(5) = 2;
    R(0) = gm_u32(sp + 16);
    R(7) = 0;
    gm_set_u32(sp + 12, R(0));
    BL(0x807FDDECu, hle_fn_801685E0);
}

/* 0x807FDE10: not read further (by use): no calls; fields + 28, + 116 */
static void hr_fde10(GM_CTX) {
    I2_FN(0x807FDE10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 28);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 28;
    { ctx->lr = 0x807FDE38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 116);
    R(3) = R(31) + 116;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FDE4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807FDE60: not read further (by use): calls PSMTXCopy_801C0500, applyRotationZ__4mMtxFPs; fields + 4 */
static void hr_fde60(GM_CTX) {
    I2_FN(0x807FDE60u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(30, R(5));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 4);
        { uint32_t a_ = sp; R(4) = a_ + 0x10u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = (uint32_t)-(int32_t)R(0);
        NV_R(31, (int16_t)R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x807FDEA0u, PSMTXCopy_801C0500);
        }
        R(0) = R(31) + 16384;
        st16(base, sp + 8, R(0));
        R(3) = sp + 16;
        R(4) = sp + 8;
        BL(0x807FDEB4u, hle_applyRotationZ__4mMtxFPs);
        R(4) = gm_u32(R(30) + 0);
        R(3) = sp + 16;
        BL(0x807FDEC0u, PSMTXCopy_801C0500);
    }
}

/* 0x807FDEE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1036 (by use) */
static void hr_createModel_dee0(GM_CTX) {
    I2_FN(0x807FDEE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, HR_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1004;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x807FDF24u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 92;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 116;
    R(3) = R(3) + 4;
    BL(0x807FDF3Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1032, R(3));
    R(3) = R(28) + 1032;
    R(4) = R(29) + 116;
    BL(0x807FDF4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1036;
    R(4) = sp + 24;
    R(5) = R(28) + 1004;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x807FDF70u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1036;
    BL(0x807FDF78u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1032;
    R(4) = R(29) + 132;
    BL(0x807FDF84u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1100;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1004;
    R(7) = 0;
    R(8) = 1;
    BL(0x807FDFACu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + 1100;
    R(4) = R(28) + 1036;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 0;
    BL(0x807FDFC8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 1036);
    R(3) = R(28) + 1036;
    R(4) = R(28) + 1100;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FDFE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1032;
    R(4) = R(29) + 132;
    BL(0x807FDFECu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1144;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 1004;
    R(7) = 0;
    R(8) = 1;
    BL(0x807FE014u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1144;
    R(4) = R(28) + 1036;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x807FE030u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(28) + 1036);
    R(3) = R(28) + 1036;
    R(4) = R(28) + 1144;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FE048u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1004;
    BL(0x807FE050u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x807FE070: not read further (by use): calls hr_calcModel_dc50; fields + 172, + 176, + 180, + 260 */
static void hr_fe070(GM_CTX) {
    I2_FN(0x807FE070u);
    NV_R(30, 0x80930000u);
    NV_R(31, R(30) + 29624);
    NV_R(29, R(3));
    LFS(3, R(31) + 8);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1220, 2);
    STFS(R(3) + 1224, 1);
    STFS(R(3) + 1228, 0);
    STFS(R(3) + 1232, 3);
    { uint32_t ea_ = R(3) + 1216; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FE0C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 29624);
    R(0) = 40;
    LFS(1, R(31) + 4);
    R(3) = R(29) + 1244;
    STFS(R(29) + 1468, 0);
    R(4) = R(29) + AC_POS_X;
    R(5) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
    STFS(R(29) + 1472, 1);
    gm_set_u8(R(29) + 1476, (uint8_t)R(0));
    BL(0x807FE0ECu, hle_fn_2_904A0);
}

/* 0x807FE110: daHandLight_c::create (vtable 0x8095D1A0 + 0x8) */
static void hr_create(GM_CTX) {
    I2_FN(0x807FE110u);
    NV_R(31, HR_RO_7390);
    NV_R(30, R(3));
    BL(0x807FE134u, fn_80061820);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    LFS(1, R(31) + 0);
    R(3) = R(30);
    LFS(0, R(31) + 56);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x807FE164u, hle_fn_2_90730);
    R(3) = R(30) + 1036;
    R(4) = R(30) + 1480;
    BL(0x807FE170u, hle_fn_8016A000);
    R(12) = gm_u32(R(30) + 1216);
    R(3) = R(30) + 1216;
    R(4) = R(30) + 1188;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FE18Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 40;
    LFS(0, R(31) + 40);
    LFS(1, R(3) + 4);
    R(0) = 40;
    STFS(R(30) + 1468, 0);
    R(3) = R(30) + 1244;
    STFS(R(30) + 1472, 1);
    gm_set_u8(R(30) + 1476, (uint8_t)R(0));
    BL(0x807FE1B0u, hle_fn_2_90450);
    R(3) = gm_u32(R(30) + FB_PARAM);
    R(0) = R(3) & 0x100000u;
    CR0(ctx, R(0));
    R(0) = rotl32(R(3), 28) & 0xF000u;
    st16(base, (R(30) + 1488), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(30) + 1490, (uint8_t)R(0));
    }
    R(3) = R(30);
    BL(0x807FE1D4u, fn_80061950);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80355CD0;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FE1F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = HR_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FE218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x807FE220u, hle_fn_2_908C0);
    R(3) = 1;
}

/* 0x807FE240: daHandLight_c::execute (vtable 0x8095D1A0 + 0x20) */
static void hr_execute(GM_CTX) {
    I2_FN(0x807FE240u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1100);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1100;
    { ctx->lr = 0x807FE268u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1144);
    R(3) = R(31) + 1144;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FE27Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 976);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x807FE290u, fn_800618F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x807FE2A4u, hle_Delete__13dStageActor_cFUc);
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FE2C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807FE2C8u, hle_fn_2_908C0);
    R(3) = 1;
}

/* 0x807FE2E0: daHandLight_c::draw (vtable 0x8095D1A0 + 0x2C) */
static void hr_draw(GM_CTX) {
    I2_FN(0x807FE2E0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        LFS(1, R(3) + 172);
        LFS(2, R(3) + 176);
        LFS(3, R(3) + 180);
        R(3) = R(3) + 124;
        BL(0x807FE31Cu, PSMTXTrans_801C0BD0);
        R(3) = R(31) + 1036;
        R(4) = R(31) + 124;
        BL(0x807FE328u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1036;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x807FE334u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(12) = gm_u32(R(31) + 1036);
        R(3) = R(31) + 1036;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807FE348u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x807FE350u, fn_800618B0);
    }
}

/* 0x807FE370: daHandLight_c::doDelete (vtable 0x8095D1A0 + 0x14) */
static void hr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807FE380: not read further (by use): calls hr_fde10; fields + 1216 */
static void hr_fe380(GM_CTX) {
    I2_FN(0x807FE380u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1216);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 1216;
    { ctx->lr = 0x807FE3A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1244;
    BL(0x807FE3B0u, hle_fn_2_90660);
}

/* 0x807FE3D0: not read further (by use): calls getAccVerticalAngleX__14dGameKeyCore_cFv; fields + 260, + 992, + 996, + 999, + 1488, + 1490 */
static void hr_fe3d0(GM_CTX) {
    I2_FN(0x807FE3D0u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 996);
    R(0) = R(4) - 2;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 1488));
        R(0) = (int16_t)ld16(base, (R(3) + 992));
        R(4) = R(4) - R(0);
        st16(base, (R(3) + 260), R(4));
    } else {
        R(0) = (int16_t)ld16(base, (R(3) + 1488));
        st16(base, (R(3) + 260), R(0));
    }
    R(0) = gm_u8(R(3) + 1490);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 999);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x4u) < 0) {
            R(3) = 0x80430000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(3) - 24752);
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 4);
            BL(0x807FE444u, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
            R(0) = rotl32(R(3), 16) & 0xFFFFu;
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(0) = (int16_t)R(0);
            R(0) = R(3) + R(0);
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
        }
    }
}

/* 0x807FE470: (empty; no StateID or vtable here refers to it) (by use) */
static void hr_noop_fe470(GM_CTX) {
    return;
}

/* 0x807FE480: not read further (by use): calls fn_800619C0, getAccVerticalAngleX__14dGameKeyCore_cFv; fields + 260, + 992, + 996, + 999, + 1488, + 1490 */
static void hr_fe480(GM_CTX) {
    I2_FN(0x807FE480u);
    NV_R(31, R(3));
    BL(0x807FE498u, fn_800619C0);
    R(3) = gm_u8(R(31) + 996);
    R(0) = R(3) - 2;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(3) = (int16_t)ld16(base, (R(31) + 1488));
        R(0) = (int16_t)ld16(base, (R(31) + 992));
        R(3) = R(3) - R(0);
        st16(base, (R(31) + AC_ANGLE_Z), R(3));
    } else {
        R(0) = (int16_t)ld16(base, (R(31) + 1488));
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
    }
    R(0) = gm_u8(R(31) + 1490);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 999);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x4u) < 0) {
            R(3) = 0x80430000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(3) - 24752);
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 4);
            BL(0x807FE4F8u, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
            R(0) = rotl32(R(3), 16) & 0xFFFFu;
            R(3) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
            R(0) = (int16_t)R(0);
            R(0) = R(3) + R(0);
            st16(base, (R(31) + AC_ANGLE_Z), R(0));
        }
    }
}

/* 0x807FE520: daHandLight_c::dtor (vtable 0x8095D1A0 + 0x48) */
static void hr_dtor(GM_CTX) {
    I2_FN(0x807FE520u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x4DCu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 180;
            R(4) = -1;
            BL(0x807FE55Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(31) + 116;
            R(4) = -1;
            BL(0x807FE568u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(31) + 84;
            R(4) = -1;
            BL(0x807FE574u, hle_fn_8016A780);
            R(3) = R(31);
            R(4) = -1;
            BL(0x807FE580u, hle_fn_8016A780);
        }
        R(3) = R(29) + 1188;
        R(4) = -1;
        BL(0x807FE58Cu, hle_fn_8016A780);
        R(3) = R(29) + 1144;
        R(4) = -1;
        BL(0x807FE598u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1100;
        R(4) = -1;
        BL(0x807FE5A4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1036;
        R(4) = -1;
        BL(0x807FE5B0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1004;
        R(4) = -1;
        BL(0x807FE5BCu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x807FE5D0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x807FE5E0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x807FE600: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void hr_sinit(GM_CTX) {
    I2_FN(0x807FE600u);
    gptr sp = gm_frame_sp;
    R(12) = HR_PROFILE;
    R(5) = R(12) + 464;
    R(4) = R(12) + 476;
    R(3) = R(12) + 488;
    NV_R(30, R(12) + 500);
    R(11) = gm_u32(R(12) + 464);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 476);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 488);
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
    BL(0x807FE680u, hle_fn_2_91040);
    NV_R(29, 0x809A0000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) - 29084;
    BL(0x807FE694u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 29084;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = HR_DATA_D318;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_807FE790;
    R(8) = gm_u32(sp + 8);
    R(5) = HR_BSS_8E58;
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(31));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) - 29084, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x807FE704u, __register_global_object_8076D820);
}

/* 0x807FE7F0: not read further (by use): no calls */
static void hr_fe7f0(GM_CTX) {
    R(3) = D_80355D0C;
}

/* 0x807FEAE0: the profile's build (ICE_ASHIBA): new daIceAshiba_c, its constructor inlined (the vtable 0x8095D38C) */
static void ia_build(GM_CTX) {
    I2_FN(0x807FEAE0u);
    R(3) = 1288;
    BL(0x807FEAF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FEB08u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = D_80306F78;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807FEB1Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x807FEB2Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1020;
        BL(0x807FEB34u, hle___ct__9dBg_ctr_cFv);
        R(3) = IA_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807FEB60: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 258, + 1280 */
static void ia_feb60(GM_CTX) {
    I2_FN(0x807FEB60u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(5) = (int16_t)ld16(base, (R(3) + 1280));
    R(5) = R(5) + 1200;
    st16(base, (R(3) + 1280), R(5));
    st16(base, sp + 8, R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80930000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x807FEB9Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80930000u;
    LFS(0, F_1024);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x807FEBD0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, ia_feb60; fields + 1280 */
static void ia_febd0(GM_CTX) {
    I2_FN(0x807FEBD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x10000u;
    R(6) = 16384;
    R(0) = R(4) - 32768;
    FU(31) = FU(2);
    NV_R(31, IA_RO_73D0);
    LFS(0, R(31) + 48);
    R(5) = R(31) + 8;
    NV_R(30, R(3));
    FS(1, F(0) * F(1));
    LFS(0, R(31) + 44);
    R(4) = gm_u32(R(5) + 8);
    R(5) = R(3) + 1252;
    R(7) = gm_u32(R(31) + 8);
    FS(0, F(0) * F(1));
    gm_set_u32(R(3) + 1252, R(7));
    R(7) = R(3) + 1264;
    FU(0) = fctiw_bits(F(0), 1);
    gm_set_u32(R(3) + 1260, R(4));
    R(4) = R(30);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(8) = gm_u32(sp + 12);
    gm_set_u32(R(3) + 1264, R(6));
    R(6) = 0;
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    gm_set_u32(R(3) + 1272, R(0));
    R(0) = gm_u32(sp + 20);
    gm_set_u32(R(3) + 1256, R(8));
    gm_set_u32(R(3) + 1268, R(0));
    R(3) = R(3) + 492;
    BL(0x807FEC68u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 0;
    STFS(R(30) + 1276, 31);
    R(3) = R(30);
    st16(base, (R(30) + 1280), R(0));
    BL(0x807FEC7Cu, hle_fn_2_913B0);
    LFS(1, R(31) + 52);
    R(0) = 1;
    LFS(0, R(31) + 56);
    R(4) = 0x809A0000u;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(3) = R(4) - 29032;
    STFS(R(30) + AC_SPEED_MAX_Y, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
    LFS(0, IA_BSS_8E98);
    STFS(R(30) + AC_SPEED_X, 0);
    LFS(0, R(3) + 4);
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(0, R(3) + 8);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x807FECE0: not read further (by use): calls HandleYSpeed, UpdateObjectPosBasedOnSpeedValues_real, checkFoot__5dBc_cFv, checkWall__5dBc_cFPf, ia_feb60, Delete__7fBase_cFv; fields + 176, + 1276 */
static void ia_fece0(GM_CTX) {
    I2_FN(0x807FECE0u);
    NV_R(31, R(3));
    BL(0x807FECF8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x807FED00u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x807FED08u, checkFoot__5dBc_cFv_8006DB30);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(0, F_0_740C);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807FED28u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31);
    BL(0x807FED30u, hle_fn_2_913B0);
    R(3) = 0x80430000u;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = gm_u32(R(3) - 25136);
    LFS(0, R(31) + 1276);
    R(3) = R(3) + 0x90000u;
    FS(0, F(1) + F(0));
    LFS(1, R(3) + 60);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(3) = R(31);
        BL(0x807FED60u, hle_Delete__7fBase_cFv);
    }
}

/* 0x807FED80: (empty; no StateID or vtable here refers to it) (by use) */
static void ia_noop_fed80(GM_CTX) {
    return;
}

/* 0x807FED90: daIceAshiba_c::dtor (vtable 0x8095D38C + 0x48) */
static void ia_dtor(GM_CTX) {
    I2_FN(0x807FED90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1020;
            BL(0x807FEDC4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1008;
            R(4) = -1;
            BL(0x807FEDD0u, hle_fn_8016A340);
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x807FEDDCu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807FEDE8u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807FEDF8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807FEE20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ia_sinit(GM_CTX) {
    R(3) = 0x80930000u;
    R(4) = 0x80930000u;
    R(5) = 0x809A0000u;
    LFS(1, F_M1);
    R(3) = R(5) - 29032;
    LFS(0, F_0_740C);
    STFS(IA_BSS_8E98, 1);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
}

/* 0x807FEE50: the profile's build (ICE_ASHIBA_RAIL): new daIceAshibaRail_c, its constructor inlined (the vtable 0x8095D484) */
static void iar_build(GM_CTX) {
    I2_FN(0x807FEE50u);
    R(3) = 1336;
    BL(0x807FEE6Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FEE7Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_80306F78;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x807FEE90u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x807FEEA0u, hle_fn_8016A2F0);
        R(3) = R(30) + 1020;
        BL(0x807FEEA8u, hle___ct__9dBg_ctr_cFv);
        R(4) = IAR_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        R(3) = D_80318D78;
        gm_set_u32(R(30) + 1252, R(3));
        gm_set_u32(R(30) + 1256, R(31));
        gm_set_u8(R(30) + 1300, (uint8_t)R(31));
    }
    R(3) = R(30);
}

/* 0x807FEEF0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 256, + 258, + 260, + 1328, + 1330, + 1332, + 1334 */
static void iar_feef0(GM_CTX) {
    I2_FN(0x807FEEF0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(29, gm_u8(R(3) + 1334));
    if (CMPS(R(29), 0) != 0) {
        R(5) = (int16_t)ld16(base, (R(3) + 1328));
        R(4) = sp + 12;
        R(5) = R(5) + 512;
        st16(base, (R(3) + 1328), R(5));
        st16(base, sp + 12, R(5));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        R(3) = 0x80930000u;
        LFS(0, F_0_00390625_742C);
        FS(1, F(0) * F(1));
        BL(0x807FEF44u, hle_SinFIdx__Q24nw4r4mathFf);
        R(3) = 0x80930000u;
        LFS(0, F_700);
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        st16(base, (R(28) + AC_ANGLE_X), R(0));
    }
    R(4) = (int16_t)ld16(base, (R(28) + 1330));
    R(3) = sp + 10;
    R(4) = R(4) + 1024;
    st16(base, (R(28) + 1330), R(4));
    st16(base, sp + 10, R(4));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80930000u);
    LFS(0, F_0_00390625_742C);
    FS(1, F(0) * F(1));
    BL(0x807FEF88u, hle_SinFIdx__Q24nw4r4mathFf);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(31, IAR_RO_7418);
    LFS(0, R(31) + 4);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(28) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = (int16_t)ld16(base, (R(28) + 1332));
        R(3) = sp + 8;
        R(4) = R(4) + 512;
        st16(base, (R(28) + 1332), R(4));
        st16(base, sp + 8, R(4));
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(30) + 29740);
        FS(1, F(0) * F(1));
        BL(0x807FEFD4u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, R(31) + 8);
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        st16(base, (R(28) + AC_ANGLE_Z), R(0));
    }
}

/* 0x807FF010: not read further (by use): calls fn_800D9130, iar_feef0; fields + 4, + 172, + 176, + 180, + 1304, + 1308, + 1312, + 1316 */
static void iar_ff010(GM_CTX) {
    I2_FN(0x807FF010u);
    R(4) = 0x80930000u;
    FU(3) = FU(1) ^ 0x8000000000000000ull;
    F(0) = frsp(F(2));
    LFS(1, F_0_5);
    R(4) = 0x80930000u;
    FS(4, F(1) * F(3));
    LFS(5, F_0_7430);
    NV_R(30, R(3));
    R(5) = R(3) + 1304;
    R(6) = R(3) + AC_SPEED_X;
    LFS(1, R(3) + AC_POS_X);
    R(7) = R(3) + AC_SPEED_F;
    LFS(3, R(3) + AC_POS_Y);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    FS(1, F(1) + F(4));
    FS(0, F(3) + F(0));
    LFS(3, R(3) + AC_POS_Z);
    STFS(R(3) + AC_SPEED_X, 5);
    R(4) = rotl32(R(31), 12) & 0xFu;
    R(8) = rotl32(R(31), 8) & 0xFFu;
    STFS(R(3) + AC_SPEED_Y, 5);
    R(9) = rotl32(R(31), 16) & 0x1u;
    STFS(R(3) + AC_SPEED_Z, 5);
    STFS(R(3) + AC_SPEED_F, 5);
    STFS(R(3) + 1324, 2);
    STFS(R(3) + 1316, 4);
    STFS(R(3) + 1320, 2);
    STFS(R(3) + 1312, 3);
    STFS(R(3) + 1304, 1);
    STFS(R(3) + 1308, 0);
    R(3) = R(3) + 1252;
    BL(0x807FF0A4u, fn_800D9130);
    LFS(2, R(30) + 1304);
    R(0) = 0;
    LFS(1, R(30) + 1316);
    R(4) = rotl32(R(31), 28) & 0x1u;
    LFS(3, R(30) + 1308);
    R(3) = R(30);
    FS(1, F(2) - F(1));
    LFS(0, R(30) + 1320);
    LFS(2, R(30) + 1312);
    FS(0, F(3) - F(0));
    STFS(R(30) + AC_POS_Z, 2);
    STFS(R(30) + AC_POS_X, 1);
    STFS(R(30) + AC_POS_Y, 0);
    gm_set_u8(R(30) + 1334, (uint8_t)R(4));
    st16(base, (R(30) + 1328), R(0));
    st16(base, (R(30) + 1330), R(0));
    st16(base, (R(30) + 1332), R(0));
    BL(0x807FF0ECu, hle_fn_2_91740);
}

/* 0x807FF110: not read further (by use): calls fn_800D9560, iar_feef0, Delete__7fBase_cFv; fields + 176, + 1304, + 1308, + 1312, + 1316, + 1320, + 1324 */
static void iar_ff110(GM_CTX) {
    I2_FN(0x807FF110u);
    NV_R(31, R(3));
    R(3) = R(3) + 1252;
    BL(0x807FF12Cu, fn_800D9560);
    LFS(2, R(31) + 1304);
    R(3) = R(31);
    LFS(1, R(31) + 1316);
    LFS(3, R(31) + 1308);
    FS(1, F(2) - F(1));
    LFS(0, R(31) + 1320);
    LFS(2, R(31) + 1312);
    FS(0, F(3) - F(0));
    STFS(R(31) + AC_POS_Z, 2);
    STFS(R(31) + AC_POS_X, 1);
    STFS(R(31) + AC_POS_Y, 0);
    BL(0x807FF15Cu, hle_fn_2_91740);
    R(3) = 0x80430000u;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = gm_u32(R(3) - 25136);
    LFS(0, R(31) + 1324);
    R(3) = R(3) + 0x90000u;
    FS(0, F(1) + F(0));
    LFS(1, R(3) + 60);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(3) = R(31);
        BL(0x807FF18Cu, hle_Delete__7fBase_cFv);
    }
}

/* 0x807FF1A0: (empty; no StateID or vtable here refers to it) (by use) */
static void iar_noop_ff1a0(GM_CTX) {
    return;
}

/* 0x807FF1B0: daIceAshibaRail_c::dtor (vtable 0x8095D484 + 0x48) */
static void iar_dtor(GM_CTX) {
    I2_FN(0x807FF1B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1020;
            BL(0x807FF1E4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1008;
            R(4) = -1;
            BL(0x807FF1F0u, hle_fn_8016A340);
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x807FF1FCu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807FF208u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807FF218u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807FF240: the profile's build (ICE_ASHIBA_WATER): new daIceAshibaWater_c, its constructor inlined (the vtable 0x8095D57C) */
static void iaw_build(GM_CTX) {
    I2_FN(0x807FF240u);
    R(3) = 1288;
    BL(0x807FF258u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FF268u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = D_80306F78;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807FF27Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x807FF28Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1020;
        BL(0x807FF294u, hle___ct__9dBg_ctr_cFv);
        R(3) = IAW_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x807FF2C0: not read further (by use): no calls; fields + 176, + 236, + 1268 */
static void iaw_ff2c0(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_Y);
    R(4) = IAW_RO_7438;
    LFS(1, R(4) + 60);
    LFS(0, R(4) + 64);
    FS(2, F(2) + F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(2) = FU(0);
    } else {
        LFS(0, R(4) + 68);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
    }
    LFS(1, R(3) + 176);
    R(4) = 0x80430000u;
    STFS(R(3) + 236, 2);
    FS(1, F(1) + F(2));
    LFS(0, R(3) + 1268);
    STFS(R(3) + 176, 1);
    FS(0, F(1) + F(0));
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    LFS(1, R(3) - 316);
    cr_fcmp(ctx, 0, F(0), F(1));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x807FF330: not read further (by use): no calls; fields + 176, + 236, + 1268 */
static void iaw_ff330(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_Y);
    R(4) = IAW_RO_7438;
    LFS(1, R(4) + 60);
    LFS(0, R(4) + 64);
    FS(2, F(2) - F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(2) = FU(0);
    } else {
        LFS(0, R(4) + 68);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
    }
    LFS(1, R(3) + 176);
    R(4) = 0x80430000u;
    STFS(R(3) + 236, 2);
    FS(1, F(1) + F(2));
    LFS(0, R(3) + 1268);
    STFS(R(3) + 176, 1);
    FS(0, F(1) + F(0));
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(3) + 0x90000u;
    LFS(1, R(3) - 316);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x807FF3B0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 256, + 258, + 260, + 1280, + 1282, + 1284 */
static void iaw_ff3b0(GM_CTX) {
    I2_FN(0x807FF3B0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    NV_R(29, R(3));
    R(5) = (int16_t)ld16(base, (R(3) + 1280));
    R(5) = R(5) + 512;
    st16(base, (R(3) + 1280), R(5));
    st16(base, sp + 12, R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80930000u);
    LFS(0, F_0_00390625_7480);
    FS(1, F(0) * F(1));
    BL(0x807FF3F4u, hle_SinFIdx__Q24nw4r4mathFf);
    NV_R(31, 0x80930000u);
    R(4) = (int16_t)ld16(base, (R(29) + 1282));
    LFS(0, F_700_7460);
    R(3) = sp + 10;
    R(4) = R(4) + 1024;
    st16(base, (R(29) + 1282), R(4));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(29) + AC_ANGLE_X), R(0));
    st16(base, sp + 10, R(4));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 29824);
    FS(1, F(0) * F(1));
    BL(0x807FF434u, hle_SinFIdx__Q24nw4r4mathFf);
    NV_R(31, R(31) + 29792);
    R(4) = (int16_t)ld16(base, (R(29) + 1284));
    LFS(0, R(31) + 4);
    R(3) = sp + 8;
    R(4) = R(4) + 512;
    st16(base, (R(29) + 1284), R(4));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    st16(base, (R(29) + AC_ANGLE_Y), R(0));
    st16(base, sp + 8, R(4));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 29824);
    FS(1, F(0) * F(1));
    BL(0x807FF474u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 8);
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
}

/* 0x807FF4B0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, iaw_ff3b0; fields + 916, + 1280, + 1282, + 1284 */
static void iaw_ff4b0(GM_CTX) {
    I2_FN(0x807FF4B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x82000000u;
    R(4) = 0x10000u;
    R(0) = R(4) - 32768;
    R(5) = R(5) + 1;
    R(7) = R(3) + 1252;
    R(6) = 0;
    FU(31) = FU(2);
    NV_R(31, IAW_RO_7438);
    LFS(3, R(31) + 64);
    LFS(0, R(31) + 84);
    FS(5, F(3) * F(1));
    LFS(3, R(31) + 80);
    FS(0, F(2) - F(0));
    LFS(4, R(31) + 76);
    NV_R(30, R(3));
    FS(1, F(3) * F(5));
    gm_set_u32(R(3) + 1252, R(5));
    FS(0, F(3) * F(0));
    R(4) = R(30);
    FS(2, F(4) + F(5));
    gm_set_u32(R(3) + 1260, R(0));
    FU(1) = fctiw_bits(F(1), 1);
    STFS(R(3) + 1272, 2);
    FU(0) = fctiw_bits(F(0), 1);
    R(5) = 0;
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(8) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 20);
    gm_set_u32(R(3) + 1264, R(8));
    gm_set_u32(R(3) + 1256, R(0));
    R(3) = R(3) + 492;
    BL(0x807FF554u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(31) + 88);
    R(0) = 0;
    STFS(R(30) + 1276, 31);
    R(3) = R(30);
    FS(0, F(0) + F(31));
    st16(base, (R(30) + 1280), R(0));
    STFS(R(30) + 1268, 0);
    st16(base, (R(30) + 1282), R(0));
    st16(base, (R(30) + 1284), R(0));
    BL(0x807FF57Cu, hle_fn_2_91C00);
    R(0) = 1;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(30) + 916);
    R(4) = IAW_SID_MOVEUNDERWATERAPPEAR;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807FF5A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807FF5C0: not read further (by use): calls iaw_ff3b0; fields + 916 */
static void iaw_ff5c0(GM_CTX) {
    I2_FN(0x807FF5C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x807FF5E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807FF5F0u, hle_fn_2_91C00);
}

/* 0x807FF610: (empty; no StateID or vtable here refers to it) (by use) */
static void iaw_noop_ff610(GM_CTX) {
    return;
}

/* 0x807FF620: not read further (by use): no calls; fields + 96 */
static void iaw_ff620(GM_CTX) {
    I2_FN(0x807FF620u);
    R(0) = 1;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1286, (uint8_t)R(0));
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        NV_R(31, R(31) - 1);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 228);
        ctx->ctr = R(12);
        { ctx->lr = 0x807FF65Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 0;
    gm_set_u8(R(30) + 1286, (uint8_t)R(0));
}

/* 0x807FF690: daIceAshibaWater_c::initializeState_MoveUnderWaterAppear (its StateID's, sinit) */
static void iaw_initializeState_MoveUnderWaterAppear(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(1, F_0_7494);
    LFS(0, F_0_5_7478);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x807FF6B0: daIceAshibaWater_c::finalizeState_MoveUnderWaterAppear (its StateID's, sinit) */
static void iaw_finalizeState_MoveUnderWaterAppear(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(0, F_M0_5625);
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x807FF6C0: daIceAshibaWater_c::executeState_MoveUnderWaterAppear (its StateID's, sinit) */
static void iaw_executeState_MoveUnderWaterAppear(GM_CTX) {
    I2_FN(0x807FF6C0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x807FF6E0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31);
    BL(0x807FF6E8u, hle_fn_2_91B10);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = IAW_SID_MOVEUPPERWATER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FF70Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807FF720: daIceAshibaWater_c::initializeState_MoveUpperWater (its StateID's, sinit) */
static void iaw_initializeState_MoveUpperWater(GM_CTX) {
    return;
}

/* 0x807FF730: daIceAshibaWater_c::finalizeState_MoveUpperWater (its StateID's, sinit) */
static void iaw_finalizeState_MoveUpperWater(GM_CTX) {
    return;
}

/* 0x807FF740: daIceAshibaWater_c::executeState_MoveUpperWater (its StateID's, sinit) */
static void iaw_executeState_MoveUpperWater(GM_CTX) {
    I2_FN(0x807FF740u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_SPEED_X);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_X, 0);
    BL(0x807FF768u, hle_fn_2_91B80);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = IAW_SID_MOVEUNDERWATER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FF78Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807FF798u, checkWall__5dBc_cFPf_8006FA40);
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(31) + 1272);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = IAW_SID_MOVEUNDERWATERDISAPPEAR;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FF7C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807FF7E0: daIceAshibaWater_c::initializeState_MoveUnderWater (its StateID's, sinit) */
static void iaw_initializeState_MoveUnderWater(GM_CTX) {
    return;
}

/* 0x807FF7F0: daIceAshibaWater_c::finalizeState_MoveUnderWater (its StateID's, sinit) */
static void iaw_finalizeState_MoveUnderWater(GM_CTX) {
    return;
}

/* 0x807FF800: daIceAshibaWater_c::executeState_MoveUnderWater (its StateID's, sinit) */
static void iaw_executeState_MoveUnderWater(GM_CTX) {
    I2_FN(0x807FF800u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + AC_SPEED_X);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_X, 0);
    BL(0x807FF828u, hle_fn_2_91B10);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = IAW_SID_MOVEUPPERWATER;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FF84Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807FF858u, checkWall__5dBc_cFPf_8006FA40);
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(31) + 1272);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = IAW_SID_MOVEUNDERWATERDISAPPEAR;
        ctx->ctr = R(12);
        { ctx->lr = 0x807FF888u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807FF8A0: daIceAshibaWater_c::initializeState_MoveUnderWaterDisappear (its StateID's, sinit) */
static void iaw_initializeState_MoveUnderWaterDisappear(GM_CTX) {
    LFS(0, R(3) + 1272);
    STFS(R(3) + AC_POS_X, 0);
}

/* 0x807FF8B0: daIceAshibaWater_c::finalizeState_MoveUnderWaterDisappear (its StateID's, sinit) */
static void iaw_finalizeState_MoveUnderWaterDisappear(GM_CTX) {
    return;
}

/* 0x807FF8C0: daIceAshibaWater_c::executeState_MoveUnderWaterDisappear (its StateID's, sinit) */
static void iaw_executeState_MoveUnderWaterDisappear(GM_CTX) {
    I2_FN(0x807FF8C0u);
    NV_R(31, R(3));
    BL(0x807FF8D8u, hle_fn_2_91B80);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x807FF8E4u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = 0x80430000u;
    LFS(1, R(31) + AC_POS_Y);
    R(3) = gm_u32(R(3) - 25136);
    LFS(0, R(31) + 1276);
    R(3) = R(3) + 0x90000u;
    FS(0, F(1) + F(0));
    LFS(1, R(3) + 60);
    if (wm_fle(GM_PASS, 0, 1)) {
        R(0) = gm_u8(R(31) + 1286);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = IAW_SID_QUIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807FF934u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = R(31);
            BL(0x807FF940u, hle_Delete__7fBase_cFv);
        }
    }
}

/* 0x807FF960: daIceAshibaWater_c::initializeState_Quit (its StateID's, sinit) */
static void iaw_initializeState_Quit(GM_CTX) {
    return;
}

/* 0x807FF970: daIceAshibaWater_c::finalizeState_Quit (its StateID's, sinit) */
static void iaw_finalizeState_Quit(GM_CTX) {
    return;
}

/* 0x807FF980: daIceAshibaWater_c::executeState_Quit (its StateID's, sinit) */
static void iaw_executeState_Quit(GM_CTX) {
    R(0) = gm_u8(R(3) + 1286);
    if (CMPS(R(0), 0) != 0) return;
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x807FF990: (empty; no StateID or vtable here refers to it) (by use) */
static void iaw_noop_ff990(GM_CTX) {
    return;
}

/* 0x807FF9A0: daIceAshibaWater_c::dtor (vtable 0x8095D57C + 0x48) */
static void iaw_dtor(GM_CTX) {
    I2_FN(0x807FF9A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1020;
            BL(0x807FF9D4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1008;
            R(4) = -1;
            BL(0x807FF9E0u, hle_fn_8016A340);
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x807FF9ECu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x807FF9F8u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807FFA08u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807FFA30: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void iaw_sinit(GM_CTX) {
    I2_FN(0x807FFA30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, IAW_PROFILE);
    R(3) = R(29) + 248;
    NV_R(27, gm_u32(R(29) + 248));
    R(6) = R(29) + 260;
    R(5) = R(29) + 272;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, IAW_BSS_8EA8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 428;
    R(10) = gm_u32(R(29) + 260);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 272);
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
    BL(0x807FFAB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, IAW_DATA_D800);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 464;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x807FFB1Cu, __register_global_object_8076D820);
    R(3) = R(29) + 284;
    R(6) = R(29) + 296;
    R(5) = R(29) + 308;
    NV_R(27, gm_u32(R(29) + 284));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 480;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 296);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 308);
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
    BL(0x807FFB7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 464;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807FFBD8u, __register_global_object_8076D820);
    R(3) = R(29) + 320;
    R(6) = R(29) + 332;
    R(5) = R(29) + 344;
    NV_R(27, gm_u32(R(29) + 320));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 524;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 332);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 344);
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
    BL(0x807FFC38u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 464;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807FFC94u, __register_global_object_8076D820);
    R(3) = R(29) + 356;
    R(6) = R(29) + 368;
    R(5) = R(29) + 380;
    NV_R(27, gm_u32(R(29) + 356));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 568;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 368);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 380);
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
    BL(0x807FFCF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 464;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807FFD50u, __register_global_object_8076D820);
    R(3) = R(29) + 392;
    R(6) = R(29) + 404;
    R(5) = R(29) + 416;
    NV_R(27, gm_u32(R(29) + 392));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 620;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 404);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 416);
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
    BL(0x807FFDB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 464;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 256;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807FFE0Cu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x807FFFB0: the profile's build (ICECUBE): new daIceCube_c, its constructor inlined (the vtable 0x8095D868) */
static void ic_build(GM_CTX) {
    I2_FN(0x807FFFB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 3488;
    BL(0x807FFFCCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x807FFFDCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = IC_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x807FFFF0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(31) + 1004, R(28));
        R(3) = R(31) + 1008;
        BL(0x80800000u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(31) + 1072, R(28));
        R(3) = D_803295D8;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1088;
        gm_set_u32(R(31) + 1080, R(28));
        gm_set_u32(R(31) + 1084, R(28));
        BL(0x80800020u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1120;
        gm_set_u32(R(31) + 1116, R(28));
        BL(0x80800038u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(31) + 1364, R(28));
        R(3) = IC_DATA_C468;
        NV_R(29, 0x80930000u);
        gm_set_u32(R(31) + 1372, R(3));
        LFS(0, F_1);
        NV_R(27, R(31) + 1388);
        STFS(R(31) + 1376, 0);
        R(4) = IC_DATA_C458;
        R(3) = R(27);
        STFS(R(31) + 1380, 0);
        STFS(R(31) + 1384, 0);
        gm_set_u32(R(31) + 1372, R(4));
        BL(0x80800074u, hle___ct__Q23EGG6EffectFv);
        NV_R(30, IC_DATA_FDD0);
        gm_set_u32(R(27) + 0, R(30));
        LFS(0, R(29) + 29856);
        NV_R(27, R(31) + 1680);
        STFS(R(31) + 1668, 0);
        R(4) = IC_DATA_C448;
        R(3) = R(27);
        STFS(R(31) + 1672, 0);
        STFS(R(31) + 1676, 0);
        gm_set_u32(R(31) + 1664, R(4));
        BL(0x808000A8u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(26, R(31) + 1992);
        LFS(0, R(29) + 29856);
        gm_set_u32(R(27) + 276, R(28));
        R(4) = IC_DATA_C438;
        R(3) = R(26);
        gm_set_u32(R(27) + 280, R(28));
        gm_set_u8(R(27) + 284, (uint8_t)R(28));
        gm_set_u8(R(27) + 285, (uint8_t)R(28));
        gm_set_u32(R(27) + 288, R(28));
        gm_set_u32(R(27) + 292, R(28));
        STFS(R(31) + 1980, 0);
        STFS(R(31) + 1984, 0);
        STFS(R(31) + 1988, 0);
        gm_set_u32(R(31) + 1976, R(4));
        BL(0x808000F4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 29856);
        NV_R(26, R(31) + 2284);
        STFS(R(31) + 2272, 0);
        R(4) = IC_DATA_C428;
        R(3) = R(26);
        STFS(R(31) + 2276, 0);
        STFS(R(31) + 2280, 0);
        gm_set_u32(R(31) + 2268, R(4));
        BL(0x80800120u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 29856);
        NV_R(26, R(31) + 2576);
        STFS(R(31) + 2564, 0);
        R(4) = IC_DATA_C418;
        R(3) = R(26);
        STFS(R(31) + 2568, 0);
        STFS(R(31) + 2572, 0);
        gm_set_u32(R(31) + 2560, R(4));
        BL(0x8080014Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 29856);
        NV_R(26, R(31) + 2868);
        STFS(R(31) + 2856, 0);
        R(4) = IC_DATA_C408;
        R(3) = R(26);
        STFS(R(31) + 2860, 0);
        STFS(R(31) + 2864, 0);
        gm_set_u32(R(31) + 2852, R(4));
        BL(0x80800178u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 29856);
        NV_R(26, R(31) + 3160);
        STFS(R(31) + 3148, 0);
        R(4) = IC_DATA_C3F8;
        R(3) = R(26);
        STFS(R(31) + 3152, 0);
        STFS(R(31) + 3156, 0);
        gm_set_u32(R(31) + 3144, R(4));
        BL(0x808001A4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) + 29856);
        R(9) = IC_DATA_C3E8;
        STFS(R(31) + 3440, 0);
        R(8) = R(31) + 1372;
        R(7) = R(31) + 1664;
        R(6) = R(31) + 1976;
        STFS(R(31) + 3444, 0);
        R(5) = R(31) + 2268;
        R(4) = R(31) + 2560;
        R(3) = R(31) + 2852;
        STFS(R(31) + 3448, 0);
        R(0) = R(31) + 3144;
        R(10) = R(31) + 3436;
        gm_set_u32(R(31) + 3436, R(9));
        gm_set_u32(R(31) + 3484, R(31));
        gm_set_u32(R(31) + 3452, R(8));
        gm_set_u32(R(31) + 3456, R(7));
        gm_set_u32(R(31) + 3460, R(6));
        gm_set_u32(R(31) + 3464, R(5));
        gm_set_u32(R(31) + 3468, R(4));
        gm_set_u32(R(31) + 3472, R(3));
        gm_set_u32(R(31) + 3476, R(0));
        gm_set_u32(R(31) + 3480, R(10));
    }
    R(11) = sp + 32;
    R(3) = R(31);
}

/* 0x80800230: daIceCube_c::create (vtable 0x8095D868 + 0x8) */
static void ic_create(GM_CTX) {
    I2_FN(0x80800230u);
    gptr sp = gm_frame_sp;
    NV_R(31, IC_RO_74A0);
    NV_R(30, R(3));
    BL(0x80800254u, hle_fn_2_92B70);
    LFS(2, R(31) + 12);
    R(3) = R(30) + 1364;
    LFS(1, R(31) + 16);
    R(4) = 0;
    LFS(0, R(31) + 20);
    R(5) = 0;
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    BL(0x80800288u, fn_800B80E0);
    R(3) = R(30) + 1364;
    R(4) = 1;
    BL(0x80800294u, fn_800B8250);
    LFS(1, R(31) + 24);
    LFS(2, R(31) + 28);
    R(4) = R(30);
    LFS(3, R(31) + 20);
    R(3) = R(30) + 1120;
    LFS(4, R(31) + 16);
    R(5) = FN_IC_5F0;
    R(6) = FN_IC_630;
    R(7) = FN_IC_670;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x808002D4u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = gm_u32(R(30) + 1328);
    R(3) = R(30) + 1120;
    R(0) = R(0) | 0x24u;
    gm_set_u32(R(30) + 1328, R(0));
    BL(0x808002E8u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = IC_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80800304u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80800320: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072 (by use) */
static void ic_createModel_320(GM_CTX) {
    I2_FN(0x80800320u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80800358u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80960000u);
    R(5) = IC_DATA_D844;
    R(4) = R(30) - 10148;
    R(3) = R(3) + 4;
    BL(0x80800378u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) - 10148;
    BL(0x80800388u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808003ACu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x808003B4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) - 10148;
    BL(0x808003C0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x808003E8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x80800408u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 976;
    BL(0x80800410u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80800430: daIceCube_c::execute (vtable 0x8095D868 + 0x20) */
static void ic_execute(GM_CTX) {
    I2_FN(0x80800430u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80800458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1120;
    BL(0x80800460u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31) + 1364;
    BL(0x80800468u, fn_800B8110);
    R(3) = R(31);
    BL(0x80800470u, hle_fn_2_92D60);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8080047Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808004A0: daIceCube_c::draw (vtable 0x8095D868 + 0x2C) */
static void ic_draw(GM_CTX) {
    I2_FN(0x808004A0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808004BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808004D0: daIceCube_c::deleteReady (vtable 0x8095D868 + 0x38) */
static void ic_deleteReady(GM_CTX) {
    R(3) = R(3) + 1364;
    fn_800B81B0(ctx, base); return;
}

/* 0x808004E0: daIceCube_c::doDelete (vtable 0x8095D868 + 0x14) */
static void ic_doDelete(GM_CTX) {
    I2_FN(0x808004E0u);
    R(3) = R(3) + 1120;
    BL(0x808004F4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80800510: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void ic_calcModel_510(GM_CTX) {
    I2_FN(0x80800510u);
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
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80800564u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80800578u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8080058Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808005A0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808005B4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808005C0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808005CCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808005D8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808005F0: not read further (by use): no calls */
static void ic_5f0(GM_CTX) {
    R(0) = ld16(base, (R(4) + 8));
    if (CMPS(R(0), 105) != 0) {
        if (CMPS(R(0), 107) != 0) {
            if (CMPS(R(0), 19) != 0) return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = IC_SID_MELT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80800624: (empty; no StateID or vtable here refers to it) (by use) */
static void ic_noop_624(GM_CTX) {
    return;
}

/* 0x80800630: not read further (by use): no calls */
static void ic_630(GM_CTX) {
    R(0) = ld16(base, (R(4) + 8));
    if (CMPS(R(0), 105) != 0) {
        if (CMPS(R(0), 107) != 0) {
            if (CMPS(R(0), 19) != 0) return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = IC_SID_MELT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80800664: (empty; no StateID or vtable here refers to it) (by use) */
static void ic_noop_664(GM_CTX) {
    return;
}

/* 0x80800670: not read further (by use): no calls */
static void ic_670(GM_CTX) {
    R(0) = ld16(base, (R(4) + 8));
    if (CMPS(R(0), 105) != 0) {
        if (CMPS(R(0), 107) != 0) {
            if (CMPS(R(0), 19) != 0) return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = IC_SID_MELT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808006A4: (empty; no StateID or vtable here refers to it) (by use) */
static void ic_noop_6a4(GM_CTX) {
    return;
}

/* 0x808006B0: not read further (by use): calls setOfs__9dBg_ctr_cFffffP7mVec3_c; fields + 212, + 220, + 224 */
static void ic_6b0(GM_CTX) {
    R(4) = 0x80930000u;
    R(5) = 0x80930000u;
    LFS(3, F_40);
    R(4) = 0;
    LFS(0, R(3) + AC_SCALE_X);
    LFS(4, F_32);
    LFS(1, R(3) + AC_SCALE_Y);
    FS(3, F(3) * F(0));
    LFS(0, R(3) + 212);
    R(3) = R(3) + 1120;
    FS(4, F(4) * F(1));
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    FS(2, F(0) + F(4));
    FS(4, F(0) - F(4));
    hle_setOfs__9dBg_ctr_cFffffP7mVec3_c(ctx, base); return;
}

/* 0x808006F0: not read further (by use): no calls; fields + 1364 */
static void ic_6f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1364);
    R(4) = 4;
    R(0) = R(0) & 0xFFFFFFFDu;
    { uint32_t ea_ = R(3) + 1364; st32(base, ea_, R(0)); R(3) = ea_; }
    fn_800B8250(ctx, base); return;
}

/* 0x80800710: daIceCube_c::initializeState_Wait (its StateID's, sinit) */
static void ic_initializeState_Wait(GM_CTX) {
    I2_FN(0x80800710u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1076;
    BL(0x80800734u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80930000u;
    R(3) = R(31) + 1008;
    LFS(1, F_1);
    R(4) = R(31) + 1076;
    BL(0x80800748u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80800760: daIceCube_c::finalizeState_Wait (its StateID's, sinit) */
static void ic_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80800770: daIceCube_c::executeState_Wait (its StateID's, sinit) */
static void ic_executeState_Wait(GM_CTX) {
    { uint32_t ea_ = R(3) + 1076; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80800780: daIceCube_c::initializeState_Melt (its StateID's, sinit) */
static void ic_initializeState_Melt(GM_CTX) {
    I2_FN(0x80800780u);
    gptr sp = gm_frame_sp;
    R(6) = 60;
    R(5) = 0x80930000u;
    R(0) = 0x43300000u;
    R(4) = R(6) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) + 29896); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(4));
    R(4) = 0x80930000u;
    LFS(3, F_1);
    gm_set_u32(sp + 24, R(0));
    LFS(2, R(3) + 228);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(R(3) + 1360, R(6));
    FS(4, F(0) - F(1));
    LFS(1, R(3) + 224);
    LFS(0, R(3) + 220);
    FS(3, F(3) / F(4));
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(3));
    FS(0, F(0) * F(3));
    STFS(sp + 16, 2);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(R(3) + 1348, 0);
    STFS(R(3) + 1352, 1);
    STFS(R(3) + 1356, 2);
    BL(0x808007F4u, hle_fn_2_92F40);
}

/* 0x80800810: daIceCube_c::finalizeState_Melt (its StateID's, sinit) */
static void ic_finalizeState_Melt(GM_CTX) {
    return;
}

/* 0x80800820: daIceCube_c::executeState_Melt (its StateID's, sinit) */
static void ic_executeState_Melt(GM_CTX) {
    R(4) = gm_u32(R(3) + 1360);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1360, R(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(3) + 220);
        LFS(0, R(3) + 1348);
        LFS(3, R(3) + 224);
        FS(4, F(1) - F(0));
        LFS(2, R(3) + 1352);
        LFS(1, R(3) + 228);
        LFS(0, R(3) + 1356);
        FS(2, F(3) - F(2));
        STFS(R(3) + 220, 4);
        FS(0, F(1) - F(0));
        STFS(R(3) + 224, 2);
        STFS(R(3) + 228, 0);
        hle_fn_2_92F00(ctx, base); return;
    }
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x80800870: daIceCube_c::dtor (vtable 0x8095D868 + 0x48) */
static void ic_dtor(GM_CTX) {
    I2_FN(0x80800870u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x554u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(31); R(3) = a_ + 0x6F4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x808008C0u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(31); R(3) = a_ + 0x5D0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x808008DCu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(31); R(3) = a_ + 0x4ACu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x808008F8u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(31); R(3) = a_ + 0x388u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80800914u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(31); R(3) = a_ + 0x264u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80800930u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(31); R(0) = a_ + 0x12Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(30) = a_ + 0x10u; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = LEVEL_EFFECT_VT;
                gm_set_u32(R(30) + 0, R(4));
                BL(0x80800954u, hle_cleanup__Q23mEf13levelEffect_cFv);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x80800968u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(31); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80800984u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
    }
    R(3) = R(28) + 1120;
    R(4) = -1;
    BL(0x80800990u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(28) + 1076;
    R(4) = -1;
    BL(0x8080099Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(28) + 1008;
    R(4) = -1;
    BL(0x808009A8u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 976;
    R(4) = -1;
    BL(0x808009B4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x808009C0u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x808009D0u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80800A00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ic_sinit(GM_CTX) {
    I2_FN(0x80800A00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, IC_PROFILE);
    R(3) = R(29) + 600;
    NV_R(27, gm_u32(R(29) + 600));
    R(6) = R(29) + 612;
    R(5) = R(29) + 624;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, IC_BSS_8FE8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 672;
    R(10) = gm_u32(R(29) + 612);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 624);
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
    BL(0x80800A84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, IC_DATA_DB10);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 3008;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80800AECu, __register_global_object_8076D820);
    R(3) = R(29) + 636;
    R(6) = R(29) + 648;
    R(5) = R(29) + 660;
    NV_R(27, gm_u32(R(29) + 636));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 648);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 660);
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
    BL(0x80800B4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 3008;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 64;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80800BA8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80800D40: the profile's build (ICELUMP): new daIceLump_c, its constructor inlined (the vtable 0x8095DC18) */
static void ice_build(GM_CTX) {
    I2_FN(0x80800D40u);
    R(3) = 1440;
    BL(0x80800D5Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80800D6Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = ICE_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80800D80u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 2;
        BL(0x80800DA8u, __construct_array_802DC9A0);
        gm_set_u32(R(30) + 1136, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1140, R(3));
        R(3) = R(30) + 1152;
        gm_set_u32(R(30) + 1144, R(31));
        gm_set_u32(R(30) + 1148, R(31));
        BL(0x80800DC8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1140, R(3));
        R(3) = R(30) + 1196;
        gm_set_u32(R(30) + 1180, R(31));
        gm_set_u32(R(30) + 1184, R(31));
        BL(0x80800DE4u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 1428, R(31));
    }
    R(3) = R(30);
}

/* 0x80800E10: daIceLump_c::create (vtable 0x8095DC18 + 0x8) */
static void ice_create(GM_CTX) {
    I2_FN(0x80800E10u);
    gptr sp = gm_frame_sp;
    NV_R(31, ICE_RO_74D0);
    NV_R(30, R(3));
    BL(0x80800E34u, hle_fn_2_93790);
    LFS(2, R(31) + 12);
    R(3) = 0x80430000u;
    LFS(0, R(31) + 36);
    R(4) = 0x80430000u;
    LFS(1, R(31) + 16);
    R(5) = 0;
    FS(3, F(0) * F(2));
    LFS(6, F_80);
    FS(10, F(2) * F(1));
    LFS(0, R(31) + 40);
    LFS(8, F_256);
    R(4) = R(30);
    LFS(4, R(31) + 28);
    FS(1, F(0) * F(2));
    LFS(5, R(31) + 32);
    R(3) = R(30) + 1196;
    LFS(7, R(31) + 24);
    R(6) = 0;
    LFS(9, R(31) + 20);
    FS(0, F(7) + F(6));
    STFS(R(30) + 1188, 2);
    R(7) = 0;
    R(8) = 1;
    STFS(R(30) + 1192, 2);
    R(9) = 0;
    STFS(R(30) + AC_SCALE_X, 10);
    R(10) = 0;
    STFS(R(30) + AC_SCALE_Y, 10);
    STFS(R(30) + AC_SCALE_Z, 9);
    STFS(sp + 8, 8);
    STFS(sp + 12, 8);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 5);
    STFS(R(30) + 796, 5);
    STFS(R(30) + 824, 8);
    STFS(R(30) + 828, 8);
    STFS(R(30) + 832, 0);
    STFS(R(30) + 836, 0);
    STFS(R(30) + 208, 4);
    STFS(R(30) + 212, 3);
    STFS(R(30) + 216, 4);
    BL(0x80800EE8u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = gm_u32(R(30) + 1404);
    R(3) = R(30) + 1196;
    R(0) = R(0) | 0x24u;
    gm_set_u32(R(30) + 1404, R(0));
    BL(0x80800EFCu, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = ICE_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80800F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80800F40: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1136 (by use) */
static void ice_createModel_f40(GM_CTX) {
    I2_FN(0x80800F40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, ICE_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80800F80u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 36;
    R(3) = R(3) + 4;
    BL(0x80800F98u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 36;
    BL(0x80800FA8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 20;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80800FCCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x80800FD4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 36;
    BL(0x80800FE0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1136, R(3));
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1140;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 16, R(31));
    BL(0x80801008u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1136);
    R(3) = R(29) + 1140;
    gm_set_u32(sp + 24, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 24;
    R(6) = 0;
    R(7) = 0;
    BL(0x80801028u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 48;
    BL(0x80801034u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 8;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80801054u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1072;
    BL(0x8080105Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    BL(0x80801064u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80801080: daIceLump_c::execute (vtable 0x8095DC18 + 0x20) */
static void ice_execute(GM_CTX) {
    I2_FN(0x80801080u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808010A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1196;
    BL(0x808010B0u, hle_calc__9dBg_ctr_cFv);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x808010C8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808010E0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1184 (by use) */
static void ice_calcModel_10e0(GM_CTX) {
    I2_FN(0x808010E0u);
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
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80801134u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80801148u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8080115Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80801170u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80801184u, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u32(R(31) + 1184);
    R(4) = R(31) + 124;
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 1008;
    BL(0x8080119Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(0) = gm_u32(R(31) + 1184);
    R(4) = R(31) + AC_SCALE_X;
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 1008;
    BL(0x808011B4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(0) = gm_u32(R(31) + 1184);
    R(4) = 0;
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 1008;
    BL(0x808011CCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808011E0: daIceLump_c::draw (vtable 0x8095DC18 + 0x2C) */
static void ice_draw(GM_CTX) {
    I2_FN(0x808011E0u);
    R(0) = gm_u32(R(3) + 1184);
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = R(3) + R(0);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80801208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80801220: daIceLump_c::deleteReady (vtable 0x8095DC18 + 0x38) */
static void ice_deleteReady(GM_CTX) {
    return;
}

/* 0x80801230: daIceLump_c::doDelete (vtable 0x8095DC18 + 0x14) */
static void ice_doDelete(GM_CTX) {
    I2_FN(0x80801230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1196;
    BL(0x8080124Cu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80801254u, hle_fn_2_93F80);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80801270: probably an effect created; calls search__7fBase_cFUi, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul, ice_13e0, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul ..; fields + 4, + 172, + 176, + 1428 (by use) */
static void ice_effect_1270(GM_CTX) {
    I2_FN(0x80801270u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1428);
        BL(0x808012A4u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(5) = R(30) + 1580;
            R(3) = ICE_DATA_DDC0;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x808012CCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(5) = R(30) + 1580;
            R(3) = ICE_DATA_DDAC;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x808012E8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(4) = R(30) + 172;
            BL(0x808012FCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 460;
            R(6) = 0;
            BL(0x80801310u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(3) = R(29);
            R(4) = 0;
            BL(0x8080131Cu, hle_fn_2_93C30);
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        if (CMPU(R(0), 0x2u) == 0) {
            R(3) = gm_u32(R(3) + 1428);
            BL(0x80801330u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(3) + 1366, (uint8_t)R(0));
            }
        }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29) + AC_POS_X;
    BL(0x80801354u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 620;
    R(6) = 0;
    BL(0x80801368u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = 0x80930000u;
    LFS(0, R(29) + AC_POS_Y);
    LFS(1, F_32_74FC);
    R(4) = 0x80930000u;
    LFS(2, R(29) + AC_POS_X);
    R(3) = 2;
    FS(1, F(1) + F(0));
    LFS(0, F_400);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80801398u, rndInt__8dGameComFUl_800B2EE0);
    R(4) = 0x80430000u;
    R(5) = R(3) | 0x20u;
    R(3) = gm_u32(EFFACTORMNG_P);
    R(4) = sp + 24;
    R(6) = -1;
    BL(0x808013B0u, fn_80092720);
    R(3) = R(29);
    R(4) = 1;
    BL(0x808013BCu, hle_Delete__13dStageActor_cFUc);
}

/* 0x808013E0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, ice_1460, ice_1570, ice_13e0 */
static void ice_13e0(GM_CTX) {
    I2_FN(0x808013E0u);
    NV_R(30, R(3));
    R(3) = 537;
    BL(0x80801400u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    if (CMPU(R(3), R(30)) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80801420u, hle_fn_2_93CB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80801430u, hle_fn_2_93DC0);
        }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8080143Cu, hle_fn_2_93C30);
}

/* 0x80801460: not read further (by use): calls Actor_GetVec3WithValuesAdded, sqrt__Q23EGG7Math_f_Ff; fields + 1188, + 1192 */
static void ice_1460(GM_CTX) {
    I2_FN(0x80801460u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = R(30);
    LFS(0, R(3) + 1192);
    LFS(1, R(3) + 1188);
    R(3) = sp + 36;
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x808014A0u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = R(31);
    R(3) = sp + 24;
    BL(0x808014ACu, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 24);
    R(3) = 0x80930000u;
    LFS(0, sp + 36);
    LFS(2, sp + 28);
    FS(3, F(1) - F(0));
    LFS(0, sp + 40);
    LFS(1, F_2);
    FS(2, F(2) - F(0));
    LFS(0, R(30) + 1188);
    FU(3) = FU(3) & ~0x8000000000000000ull;
    FS(0, F(1) + F(0));
    FU(4) = FU(2) & ~0x8000000000000000ull;
    F(2) = frsp(F(3));
    F(3) = frsp(F(4));
    STFS(sp + 8, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(sp + 12, 3);
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(30) + 1192);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, sp + 16);
            LFS(0, sp + 20);
            FS(1, F(1) * F(1));
            FS(0, F(0) * F(0));
            FS(1, F(1) + F(0));
            BL(0x8080151Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
            LFS(0, sp + 12);
            FU(31) = FU(1);
            LFS(2, sp + 8);
            FS(0, F(0) * F(0));
            FS(1, F(2) * F(2));
            FS(1, F(1) + F(0));
            BL(0x80801538u, sqrt__Q23EGG7Math_f_Ff_802BE470);
            cr_fcmp(ctx, 0, F(1), F(31));
            if (CR_BIT(ctx, 0)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80801570: not read further (by use): no calls */
static void ice_1570(GM_CTX) {
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = ICE_SID_CRACK;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80801590: not read further (by use): calls Actor_GetVec3WithValuesAdded, rndInt__8dGameComFUl, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc; fields + 4 */
static void ice_1590(GM_CTX) {
    I2_FN(0x80801590u);
    gptr sp = gm_frame_sp;
    R(5) = 0x809A0000u;
    NV_R(31, ICE_RO_74D0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(ICE_BSS_90E8);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x809A0000u;
        LFS(2, R(31) + 56);
        R(3) = R(4) - 28432;
        LFS(1, R(31) + 60);
        LFS(0, R(31) + 28);
        R(0) = 1;
        STFS(ICE_BSS_90F0, 2);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
        STFS(R(3) + 12, 1);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 1);
        STFS(R(3) + 24, 2);
        STFS(R(3) + 28, 0);
        STFS(R(3) + 32, 0);
        STFS(R(3) + 36, 0);
        STFS(R(3) + 40, 1);
        STFS(R(3) + 44, 0);
        STFS(R(3) + 48, 2);
        STFS(R(3) + 52, 2);
        STFS(R(3) + 56, 0);
        STFS(R(3) + 60, 2);
        STFS(R(3) + 64, 1);
        STFS(R(3) + 68, 2);
        gm_set_u8(R(5) - 28440, (uint8_t)R(0));
    }
    R(4) = R(29);
    R(3) = sp + 8;
    BL(0x80801638u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 9;
    BL(0x80801640u, rndInt__8dGameComFUl_800B2EE0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    R(0) = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(30), 2) == 0) {
            R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
            R(4) = ICE_BSS_90F0;
            LFS(0, R(31) + 68);
            R(3) = R(4) + R(0);
            LFS(3, R(4) + R(0));
            LFS(2, R(3) + 4);
            R(5) = sp + 8;
            LFS(1, sp + 8);
            R(3) = 89;
            FS(2, F(2) - F(0));
            LFS(0, sp + 12);
            FS(1, F(1) + F(3));
            R(6) = 0;
            R(7) = 0;
            FS(0, F(0) + F(2));
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            R(8) = gm_u32(R(29) + FB_PARAM);
            R(0) = rotl32(R(8), 28) & 0x3u;
            R(4) = R(0) | 0x20000000u;
            R(4) = (rotl32(R(8), 28) & 0x10u) | (R(4) & ~0x10u);
            BL(0x8080170Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            R(0) = R(3);
            NV_R(31, gm_u32(sp + 44));
            R(3) = R(0);
            return;
        }
        NV_R(31, gm_u32(sp + 44));
        R(3) = R(0);
        return;
    }
    R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
    R(4) = ICE_BSS_90F0;
    LFS(0, R(31) + 64);
    R(3) = R(4) + R(0);
    LFS(3, R(4) + R(0));
    LFS(2, R(3) + 4);
    R(5) = sp + 8;
    LFS(1, sp + 8);
    R(3) = 133;
    FS(2, F(2) - F(0));
    LFS(0, sp + 12);
    FS(1, F(1) + F(3));
    R(4) = 0x20000000u;
    R(6) = 0;
    R(7) = 0;
    FS(0, F(0) + F(2));
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x808016A8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(0) = R(3);
    NV_R(31, gm_u32(sp + 44));
    R(3) = R(0);
}

/* 0x80801730: not read further (by use): calls search__7fBase_cFUi, Delete__7fBase_cFv; fields + 4, + 1428 */
static void ice_1730(GM_CTX) {
    I2_FN(0x80801730u);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) == 0) {
            R(3) = gm_u32(R(3) + 1428);
            BL(0x80801778u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(3) + 1366);
                if (CMPS(R(0), 0) == 0) {
                    BL(0x80801790u, hle_Delete__7fBase_cFv);
                }
            }
            return;
        }
        return;
    }
    R(3) = gm_u32(R(3) + 1428);
    BL(0x80801760u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    BL(0x8080176Cu, hle_Delete__7fBase_cFv);
}

/* 0x808017A0: daIceLump_c::initializeState_Wait (its StateID's, sinit) */
static void ice_initializeState_Wait(GM_CTX) {
    I2_FN(0x808017A0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + 1424, R(4));
    R(4) = R(0) & 0xFu;
    CR0(ctx, R(4));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808017CCu, hle_fn_2_93DE0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 0);
            gm_set_u32(R(31) + 1428, R(0));
        }
    }
    R(3) = R(31) + 1140;
    R(4) = 0;
    R(5) = 0;
    BL(0x808017ECu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(4) = 0x80930000u;
    R(3) = R(31) + 1008;
    LFS(1, F_1_74E4);
    R(4) = R(31) + 1140;
    BL(0x80801800u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80801820: daIceLump_c::finalizeState_Wait (its StateID's, sinit) */
static void ice_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80801830: daIceLump_c::executeState_Wait (its StateID's, sinit) */
static void ice_executeState_Wait(GM_CTX) {
    I2_FN(0x80801830u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1140);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1140;
    { ctx->lr = 0x80801858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1412);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8080186Cu, hle_fn_2_93AC0);
    }
}

/* 0x80801880: daIceLump_c::initializeState_Crack (its StateID's, sinit) */
static void ice_initializeState_Crack(GM_CTX) {
    R(4) = 1;
    R(0) = 30;
    gm_set_u32(R(3) + 1184, R(4));
    gm_set_u32(R(3) + 1424, R(0));
}

/* 0x808018A0: daIceLump_c::finalizeState_Crack (its StateID's, sinit) */
static void ice_finalizeState_Crack(GM_CTX) {
    return;
}

/* 0x808018B0: daIceLump_c::executeState_Crack (its StateID's, sinit) */
static void ice_executeState_Crack(GM_CTX) {
    R(4) = gm_u32(R(3) + 1424);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1424, R(0));
    if ((CR_BIT(ctx, 1))) return;
    hle_fn_2_93AC0(ctx, base); return;
}

/* 0x808018C4: (empty; no StateID or vtable here refers to it) (by use) */
static void ice_noop_18c4(GM_CTX) {
    return;
}

/* 0x808018D0: daIceLump_c::finalUpdate (vtable 0x8095DC18 + 0x5C) */
static void ice_finalUpdate(GM_CTX) {
    hle_fn_2_93930(ctx, base); return;
}

/* 0x808018E0: daIceLump_c::ActorDrawCullCheck (vtable 0x8095DC18 + 0x60) */
static void ice_ActorDrawCullCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x808018F0: daIceLump_c::dtor (vtable 0x8095DC18 + 0x48) */
static void ice_dtor(GM_CTX) {
    I2_FN(0x808018F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1196;
        BL(0x80801920u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1140;
        R(4) = -1;
        BL(0x8080192Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1008;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 2;
        BL(0x80801944u, __destroy_arr_802DCA98);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x80801950u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8080195Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8080196Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80801990: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ice_sinit(GM_CTX) {
    I2_FN(0x80801990u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, ICE_PROFILE);
    R(3) = R(29) + 296;
    NV_R(27, gm_u32(R(29) + 296));
    R(6) = R(29) + 308;
    R(5) = R(29) + 320;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ICE_BSS_9068);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 368;
    R(10) = gm_u32(R(29) + 308);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 320);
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
    BL(0x80801A14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, ICE_DATA_DD78);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 6992;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80801A7Cu, __register_global_object_8076D820);
    R(3) = R(29) + 332;
    R(6) = R(29) + 344;
    R(5) = R(29) + 356;
    NV_R(27, gm_u32(R(29) + 332));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 396;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 344);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 356);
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
    BL(0x80801ADCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 6992;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 64;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80801B38u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80801CD0: the profile's build (INTERMITTENT): new daIntermittent_c, its constructor inlined (the vtable 0x8095DE70) */
static void in_build(GM_CTX) {
    I2_FN(0x80801CD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 5752;
    BL(0x80801CECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80801CFCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = IN_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80801D10u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x80801D20u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1076, R(31));
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x80801D40u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1132;
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(31));
        gm_set_u32(R(29) + 1124, R(30));
        gm_set_u32(R(29) + 1128, R(30));
        BL(0x80801D64u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1120, R(3));
        R(3) = R(29) + 1164;
        gm_set_u32(R(29) + 1160, R(30));
        BL(0x80801D7Cu, hle___ct__13ActivePhysicsFv);
        R(3) = 0x80930000u;
        LFS(0, F_0_7520);
        STFS(R(29) + 1328, 0);
        R(3) = R(29) + 1352;
        R(4) = FN_IN_1E50;
        R(5) = FN_IN_1EF0;
        gm_set_u32(R(29) + 1348, R(30));
        R(6) = 340;
        R(7) = 10;
        BL(0x80801DACu, __construct_array_802DC9A0);
        R(3) = R(29) + 4764;
        BL(0x80801DB4u, __ct__21RideableActorColliderFv_800DB450);
        NV_R(28, R(29) + 4856);
        R(3) = R(28);
        BL(0x80801DC0u, hle___ct__Q23EGG6EffectFv);
        NV_R(27, R(29) + 5152);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80801DF0u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(28, R(29) + 5448);
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80801E18u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x80801E50: not read further (by use): calls __ct__Q23EGG6EffectFv */
static void in_1e50(GM_CTX) {
    I2_FN(0x80801E50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_2_7524);
    NV_R(31, 0);
    NV_R(30, R(3) + 28);
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(31));
    STFS(R(3) + 16, 0);
    R(3) = R(30);
    BL(0x80801E8Cu, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(30) + 276, R(31));
    R(4) = D_8032989C;
    R(3) = R(30);
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    gm_set_u32(R(30) + 0, R(4));
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80801EC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80801EF0: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dl__FPv */
static void in_1ef0(GM_CTX) {
    I2_FN(0x80801EF0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x1Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80801F38u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80801F4Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80801F5Cu, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80801F80: not read further (by use): calls __dt__13BasicColliderFv, __dl__FPv */
static void in_1f80(GM_CTX) {
    I2_FN(0x80801F80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80801FACu, __dt__13BasicColliderFv_800DAE00);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80801FBCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80801FE0: daIntermittent_c::create (vtable 0x8095DE70 + 0x8) */
static void in_create(GM_CTX) {
    I2_FN(0x80801FE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, IN_RO_7520);
    NV_R(30, R(3));
    BL(0x80802004u, hle_fn_2_94950);
    LFS(0, R(31) + 112);
    R(4) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30) + 328;
    R(5) = R(31) + 40;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80802024u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x8080202Cu, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1164;
    R(5) = R(31) + 76;
    BL(0x8080203Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 1164;
    BL(0x80802044u, hle_ActivePhysics_AddToList);
    LFS(2, R(30) + 1328);
    R(4) = R(30);
    LFS(1, R(31) + 116);
    R(3) = R(30) + 4764;
    LFS(0, R(31) + 120);
    R(5) = sp + 16;
    STFS(sp + 16, 1);
    R(6) = sp + 8;
    STFS(sp + 20, 2);
    STFS(sp + 8, 0);
    STFS(sp + 12, 2);
    BL(0x80802074u, init__21RideableActorColliderFP13dStageActor_cP7Point2dP7Point2d_800DB4A0);
    R(3) = 1;
    R(0) = 12;
    gm_set_u8(R(30) + 4833, (uint8_t)R(3));
    R(3) = R(30) + 4764;
    gm_set_u8(R(30) + 4835, (uint8_t)R(0));
    BL(0x8080208Cu, addToList__13BasicColliderFv_800DAE80);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(3, R(31) + 0);
    LFS(2, R(31) + 124);
    R(3) = R(30) + 916;
    LFS(1, F_80);
    R(4) = IN_SID_APPEAR;
    LFS(0, F_256);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808020D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80802100: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1008 (by use) */
static void in_createModel_2100(GM_CTX) {
    I2_FN(0x80802100u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, IN_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80802140u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 36;
    R(3) = R(3) + 4;
    BL(0x80802158u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 36;
    BL(0x80802168u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 24;
    R(5) = R(29) + 976;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x8080218Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x80802194u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 36;
    BL(0x808021A0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x808021C8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 48;
    BL(0x808021D4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1120;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x808021F8u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1008);
    R(3) = R(29) + 1008;
    R(4) = R(29) + 1120;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80802210u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1120;
    R(4) = 0;
    R(5) = 0;
    BL(0x80802220u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 976;
    BL(0x80802228u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80802250: daIntermittent_c::execute (vtable 0x8095DE70 + 0x20) */
static void in_execute(GM_CTX) {
    I2_FN(0x80802250u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80802278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 4832);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x8080228Cu, hle_fn_2_94FD0);
    }
    R(3) = R(31);
    BL(0x80802294u, hle_fn_2_94CA0);
    R(3) = R(31);
    BL(0x8080229Cu, hle_fn_2_955E0);
    R(0) = gm_u8(R(31) + 4832);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x808022B0u, hle_fn_2_95690);
    }
    R(0) = gm_u32(R(31) + 1348);
    if (CMPS(R(0), 0) > 0) {
        R(3) = R(31);
        BL(0x808022C4u, hle_fn_2_951B0);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808022D0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808022F0: daIntermittent_c::draw (vtable 0x8095DE70 + 0x2C) */
static void in_draw(GM_CTX) {
    I2_FN(0x808022F0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080230Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80802320: daIntermittent_c::deleteReady (vtable 0x8095DE70 + 0x38) */
static void in_deleteReady(GM_CTX) {
    return;
}

/* 0x80802330: daIntermittent_c::doDelete (vtable 0x8095DE70 + 0x14) */
static void in_doDelete(GM_CTX) {
    I2_FN(0x80802330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80802348u, hle_fn_2_953A0);
    R(0) = 0;
    gm_set_u32(R(31) + 1348, R(0));
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    gm_set_u32(R(31) + 1352, R(0));
    R(3) = R(31);
    LFS(1, F_0_7520);
    STFS(R(31) + 1364, 1);
    LFS(0, F_2_7524);
    STFS(R(31) + 1368, 0);
    gm_set_u32(R(31) + 1692, R(0));
    STFS(R(31) + 1704, 1);
    STFS(R(31) + 1708, 0);
    gm_set_u32(R(31) + 2032, R(0));
    STFS(R(31) + 2044, 1);
    STFS(R(31) + 2048, 0);
    gm_set_u32(R(31) + 2372, R(0));
    STFS(R(31) + 2384, 1);
    STFS(R(31) + 2388, 0);
    gm_set_u32(R(31) + 2712, R(0));
    STFS(R(31) + 2724, 1);
    STFS(R(31) + 2728, 0);
    gm_set_u32(R(31) + 3052, R(0));
    STFS(R(31) + 3064, 1);
    STFS(R(31) + 3068, 0);
    gm_set_u32(R(31) + 3392, R(0));
    STFS(R(31) + 3404, 1);
    STFS(R(31) + 3408, 0);
    gm_set_u32(R(31) + 3732, R(0));
    STFS(R(31) + 3744, 1);
    STFS(R(31) + 3748, 0);
    gm_set_u32(R(31) + 4072, R(0));
    STFS(R(31) + 4084, 1);
    STFS(R(31) + 4088, 0);
    gm_set_u32(R(31) + 4412, R(0));
    STFS(R(31) + 4424, 1);
    STFS(R(31) + 4428, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x808023ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 4764;
    BL(0x808023F4u, fn_800DAED0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80802410: daIntermittent_c::removeCc (vtable 0x8095DE70 + 0x98) */
static void in_removeCc(GM_CTX) {
    I2_FN(0x80802410u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x8080242Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1164;
    BL(0x80802434u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80802450: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void in_calcModel_2450(GM_CTX) {
    I2_FN(0x80802450u);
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
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x808024A4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808024B8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808024CCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808024E0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808024F4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80802500u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8080250Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x80802518u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x80802520u, hle_fn_2_94D90);
}

/* 0x80802540: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130; fields + 176, + 4756 */
static void in_2540(GM_CTX) {
    I2_FN(0x80802540u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x8080255Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = IN_DATA_DE10;
    BL(0x80802570u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1008;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x80802590u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 4752;
    BL(0x8080259Cu, hle_fn_8016F130);
    LFS(1, R(31) + 4756);
    LFS(0, R(31) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(R(31) + 1328, 0);
}

/* 0x808025C0: probably an effect created; calls fn_8008C550, fn_8008C530, in_2800, fn_8004A210, in_28f0, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4 (by use) */
static void in_effect_25c0(GM_CTX) {
    I2_FN(0x808025C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(4) = gm_u8(R(30) + 908);
    R(0) = R(4) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        BL(0x8080260Cu, hle_fn_8008C550);
        FU(31) = FU(1);
        R(3) = R(29);
        BL(0x80802618u, hle_fn_8008C550);
        if (!wm_fge(GM_PASS, 1, 31)) {
            return;
        }
        R(3) = R(28);
        BL(0x8080262Cu, hle_fn_8008C530);
        FU(31) = FU(1);
        R(3) = R(29);
        BL(0x80802638u, hle_fn_8008C530);
        if (!wm_fle(GM_PASS, 1, 31)) {
            return;
        }
        R(3) = R(31);
        R(4) = R(30);
        BL(0x80802650u, hle_fn_2_95050);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(30);
        BL(0x80802660u, hle_fn_8004A210);
        R(3) = R(31);
        R(4) = R(30);
        BL(0x8080266Cu, hle_fn_2_95140);
        return;
    }
    if (CMPU(R(4), 0x3u) == 0) {
        BL(0x8080267Cu, hle_fn_8008C550);
        FU(31) = FU(1);
        R(3) = R(29);
        BL(0x80802688u, hle_fn_8008C550);
        if (wm_fge(GM_PASS, 1, 31)) {
            R(3) = R(28);
            BL(0x8080269Cu, hle_fn_8008C530);
            FU(31) = FU(1);
            R(3) = R(29);
            BL(0x808026A8u, hle_fn_8008C530);
            if (wm_fle(GM_PASS, 1, 31)) {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x808026C0u, hle_fn_2_95050);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 580);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808026DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u8(R(29) + 45);
                        if (CMPU(R(0), 0x9u) == 0) {
                            R(4) = 0x80930000u;
                            LFS(1, R(30) + 176);
                            LFS(2, R(30) + 172);
                            LFS(0, F_5500);
                            R(3) = IN_DATA_DE20;
                            STFS(sp + 8, 2);
                            R(5) = sp + 8;
                            R(4) = 0;
                            R(6) = 0;
                            STFS(sp + 12, 1);
                            R(7) = 0;
                            STFS(sp + 16, 0);
                            BL(0x80802728u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        }
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 572);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8080273Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = R(31);
                        R(4) = R(30);
                        BL(0x80802748u, hle_fn_2_95140);
                    }
                }
            }
        }
    }
}

/* 0x80802770: (empty; no StateID or vtable here refers to it) (by use) */
static void in_noop_2770(GM_CTX) {
    return;
}

/* 0x80802780: not read further (by use): calls setFlag__10daPlBase_cFi; fields + 4780 */
static void in_2780(GM_CTX) {
    I2_FN(0x80802780u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    NV_R(31, gm_u32(R(3) + 4780));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 4);
        R(4) = gm_u8(R(3) + 908);
        R(0) = R(4) + 255;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(4) = 91;
            BL(0x808027BCu, hle_setFlag__10daPlBase_cFi);
            R(5) = 1;
        } else {
            if (CMPU(R(4), 0x3u) == 0) {
                R(5) = 1;
            }
        }
        NV_R(31, gm_u32(R(31) + 12));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = R(5);
}

/* 0x80802800: not read further (by use): no calls; fields + 1348 */
static void in_2800(GM_CTX) {
    R(0) = gm_u32(R(3) + 1348);
    if (CMPS(R(0), 10) >= 0) {
        R(3) = 0;
        return;
    }
    R(4) = gm_u32(R(4) + 0);
    R(0) = gm_u32(R(3) + 1352);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    { uint32_t ea_ = R(3) + 1692; R(0) = ld32(base, ea_); R(3) = ea_; }
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 340);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 680);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 1020);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 1360);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 1700);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 2040);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 2380);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 2720);
    if (CMPS(R(4), R(0)) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x808028F0: not read further (by use): no calls; fields + 1348 */
static void in_28f0(GM_CTX) {
    R(0) = 10;
    R(6) = R(3) + 1352;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(6) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(4) + 0);
            R(5) = 0x80930000u;
            gm_set_u32(R(6) + 0, R(0));
            R(0) = 0;
            LFS(0, F_0_7520);
            LFS(1, R(4) + 172);
            STFS(R(6) + 4, 1);
            LFS(1, R(4) + 176);
            STFS(R(6) + 8, 1);
            STFS(R(6) + 12, 0);
            gm_set_u32(R(6) + 24, R(0));
            R(4) = gm_u32(R(3) + 1348);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 1348, R(0));
            return;
        }
        R(6) = R(6) + 340;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80802960: not read further (by use): calls search__7fBase_cFUi, fn_800B2D20, in_2c60, getUnitType__5dBc_cFffUc, in_2c10; fields + 172, + 176, + 911, + 1328, + 1348 */
static void in_2960(GM_CTX) {
    I2_FN(0x80802960u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(26, R(3));
    R(4) = IN_RO_7520;
    NV_R(29, R(3) + 1352);
    LFS(27, R(4) + 132);
    NV_R(28, 0);
    LFS(28, R(4) + 4);
    NV_R(31, 0);
    LFS(30, R(4) + 0);
    LFS(31, R(4) + 140);
    LFS(29, R(4) + 136);
    for (;;) {
        R(0) = gm_u32(R(29) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(29) + 0);
            BL(0x808029E4u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            NV_R(27, 0);
            int skip_2 = 0;
            if (CR_BIT(ctx, 2)) {
                skip_2 = 1;
            }
            int skip_3 = 0;
            if (!skip_2) {
                LFS(0, R(29) + 12);
                FS(1, F(0) + F(27));
                STFS(R(29) + 12, 1);
                LFS(0, R(29) + 16);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    STFS(R(29) + 12, 0);
                }
                R(3) = R(29);
                BL(0x80802A18u, fn_800B2D20);
                LFS(3, R(29) + 8);
                LFS(0, R(26) + AC_POS_Y);
                LFS(1, R(26) + 1328);
                FS(4, F(3) - F(0));
                LFS(2, R(29) + 4);
                FS(0, F(1) - F(28));
                LFS(1, R(26) + AC_POS_X);
                STFS(sp + 24, 2);
                FS(26, F(2) - F(1));
                cr_fcmp(ctx, 0, F(4), F(0));
                STFS(sp + 28, 3);
                STFS(sp + 16, 2);
                STFS(sp + 20, 3);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(26);
                    R(4) = R(30);
                    BL(0x80802A60u, hle_fn_2_954B0);
                    NV_R(27, 1);
                    skip_3 = 1;
                }
                if (!skip_3) {
                    FU(0) = FU(26) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    if (!wm_fge(GM_PASS, 0, 29)) {
                        skip_3 = 1;
                    }
                    if (!skip_3) {
                        if (wm_fge(GM_PASS, 26, 30)) {
                            FS(1, F(31) + F(1));
                        } else {
                            FS(1, F(1) - F(31));
                        }
                        LFS(2, R(29) + 8);
                        LFS(0, R(29) + 4);
                        STFS(sp + 8, 0);
                        R(3) = gm_u8(R(26) + 911);
                        STFS(sp + 12, 2);
                        BL(0x80802AACu, hle_getUnitType__5dBc_cFffUc);
                        R(0) = R(3) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            skip_3 = 1;
                        }
                        if (!skip_3) {
                            FU(1) = FU(26);
                            R(3) = R(26);
                            R(4) = R(30);
                            BL(0x80802AC4u, hle_fn_2_95460);
                            NV_R(27, 1);
                            skip_3 = 1;
                        }
                    }
                }
            }
            if (!skip_3) {
                NV_R(27, 1);
            }
            if (CMPS(R(27), 0) != 0) {
                gm_set_u32(R(29) + 0, R(31));
                STFS(R(29) + 12, 30);
                STFS(R(29) + 16, 28);
                R(3) = gm_u32(R(26) + 1348);
                R(0) = R(3) - 1;
                gm_set_u32(R(26) + 1348, R(0));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 340);
        if (CMPS(R(28), 10) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80802B50: not read further (by use): calls search__7fBase_cFUi, in_2d40 */
static void in_2b50(GM_CTX) {
    I2_FN(0x80802B50u);
    R(5) = 0x80930000u;
    R(4) = 0x80930000u;
    LFS(31, F_2_7524);
    LFS(30, F_0_7520);
    NV_R(31, 0);
    NV_R(30, R(3) + 1352);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u32(R(30) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(30) + 0);
            BL(0x80802BB0u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80802BC4u, hle_fn_2_95590);
            }
            gm_set_u32(R(30) + 0, R(31));
            STFS(R(30) + 12, 30);
            STFS(R(30) + 16, 31);
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 340);
        if (CMPS(R(29), 10) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80802C10: not read further (by use): calls fn_8004A350 */
static void in_2c10(GM_CTX) {
    R(3) = gm_u8(R(4) + 908);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(3), 3) == 0) {
            R(12) = gm_u32(R(4) + 96);
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 576);
            ctx->ctr = R(12);
            { ppc_call_indirect(ctx, base, ctx->ctr); return; }
            return;
        }
        return;
    }
    R(5) = 0x80930000u;
    R(3) = R(4);
    LFS(1, F_0_7520);
    hle_fn_8004A350(ctx, base); return;
    R(12) = gm_u32(R(4) + 96);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 576);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80802C50: (empty; no StateID or vtable here refers to it) (by use) */
static void in_noop_2c50(GM_CTX) {
    return;
}

/* 0x80802C60: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, fn_8005E740, fn_8004A350; fields + 172, + 176 (by use) */
static void in_effect_2c60(GM_CTX) {
    I2_FN(0x80802C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, IN_RO_7520);
    NV_R(30, R(4));
    R(5) = gm_u8(R(4) + 908);
    R(0) = R(5) - 1;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(5), 3) == 0) {
            LFS(1, R(3) + 176);
            R(4) = 0x80960000u;
            LFS(2, R(3) + 172);
            R(3) = R(4) - 8652;
            LFS(0, R(31) + 128);
            R(5) = sp + 8;
            STFS(sp + 8, 2);
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x80802D00u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 576);
            ctx->ctr = R(12);
            { ctx->lr = 0x80802D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    LFS(31, R(31) + 144);
    R(3) = R(4) + 3748;
    BL(0x80802CB0u, fn_8005E740);
    if (CMPS(R(3), 0) != 0) {
        LFS(31, R(31) + 148);
    }
    FU(1) = FU(31);
    R(3) = R(30);
    BL(0x80802CC8u, hle_fn_8004A350);
}

/* 0x80802D40: not read further (by use): calls fn_8004A350 */
static void in_2d40(GM_CTX) {
    R(3) = gm_u8(R(4) + 908);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(3), 3) == 0) {
            R(12) = gm_u32(R(4) + 96);
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 576);
            ctx->ctr = R(12);
            { ppc_call_indirect(ctx, base, ctx->ctr); return; }
            return;
        }
        return;
    }
    R(5) = 0x80930000u;
    R(3) = R(4);
    LFS(1, F_0_7520);
    hle_fn_8004A350(ctx, base); return;
    R(12) = gm_u32(R(4) + 96);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 576);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80802D80: (empty; no StateID or vtable here refers to it) (by use) */
static void in_noop_2d80(GM_CTX) {
    return;
}

/* 0x80802D90: not read further (by use): no calls; fields + 1328 */
static void in_2d90(GM_CTX) {
    LFS(5, R(3) + 1328);
    R(4) = IN_RO_7520;
    LFS(0, R(4) + 152);
    LFS(3, R(4) + 0);
    FS(2, F(0) * F(5));
    LFS(4, R(4) + 4);
    LFS(1, R(4) + 120);
    LFS(0, R(4) + 156);
    FS(6, F(2) - F(4));
    LFS(2, R(4) + 144);
    FS(5, F(5) - F(0));
    STFS(R(3) + 356, 3);
    FS(2, F(6) - F(2));
    STFS(R(3) + 364, 1);
    FS(0, F(6) - F(4));
    STFS(R(3) + 360, 2);
    STFS(R(3) + 368, 0);
    STFS(R(3) + 1192, 3);
    STFS(R(3) + 1196, 5);
    STFS(R(3) + 1200, 1);
    STFS(R(3) + 1204, 4);
}

/* 0x80802DF0: not read further (by use): no calls; fields + 1336, + 1340, + 1344 */
static void in_2df0(GM_CTX) {
    LFS(2, R(3) + 1336);
    LFS(1, R(3) + 1344);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 1340);
        FS(0, F(2) + F(0));
        STFS(R(3) + 1336, 0);
        cr_fcmp(ctx, 0, F(0), F(1));
        if ((!CR_BIT(ctx, 1))) return;
        STFS(R(3) + 1336, 1);
        return;
    }
    if ((!CR_BIT(ctx, 1))) return;
    LFS(0, R(3) + 1340);
    FS(0, F(2) - F(0));
    STFS(R(3) + 1336, 0);
    cr_fcmp(ctx, 0, F(0), F(1));
    if ((!CR_BIT(ctx, 0))) return;
    STFS(R(3) + 1336, 1);
}

/* 0x80802E40: not read further (by use): no calls; fields + 1328 */
static void in_2e40(GM_CTX) {
    I2_FN(0x80802E40u);
    gptr sp = gm_frame_sp;
    R(4) = IN_RO_7520;
    LFS(1, R(4) + 160);
    LFS(2, R(3) + 1328);
    LFS(0, R(4) + 0);
    FS(3, F(2) - F(1));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(3) = FU(0);
    }
    F(1) = frsp(F(3));
    LFS(2, R(4) + 116);
    LFS(0, R(4) + 120);
    STFS(R(3) + 4840, 2);
    STFS(R(3) + 4844, 1);
    STFS(R(3) + 4848, 0);
    STFS(R(3) + 4852, 1);
    { uint32_t ea_ = R(3) + 4764; R(12) = ld32(base, ea_); R(3) = ea_; }
    STFS(sp + 16, 2);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 20, 3);
    STFS(sp + 8, 0);
    STFS(sp + 12, 3);
    ctx->ctr = R(12);
    { ctx->lr = 0x80802EACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80802EC0: daIntermittent_c::initializeState_Appear (its StateID's, sinit) */
static void in_initializeState_Appear(GM_CTX) {
    I2_FN(0x80802EC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, IN_RO_7520);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80802EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 4764;
    BL(0x80802EF8u, fn_800DAED0);
    R(8) = 0;
    gm_set_u32(R(30) + 1348, R(8));
    LFS(2, R(31) + 0);
    gm_set_u32(R(30) + 1352, R(8));
    R(0) = 60;
    LFS(1, R(31) + 4);
    R(3) = IN_DATA_DE44;
    STFS(R(30) + 1364, 2);
    R(5) = sp + 8;
    LFS(0, R(31) + 128);
    R(4) = 0;
    STFS(R(30) + 1368, 1);
    R(6) = 0;
    R(7) = 0;
    gm_set_u32(R(30) + 1692, R(8));
    STFS(R(30) + 1704, 2);
    STFS(R(30) + 1708, 1);
    gm_set_u32(R(30) + 2032, R(8));
    STFS(R(30) + 2044, 2);
    STFS(R(30) + 2048, 1);
    gm_set_u32(R(30) + 2372, R(8));
    STFS(R(30) + 2384, 2);
    STFS(R(30) + 2388, 1);
    gm_set_u32(R(30) + 2712, R(8));
    STFS(R(30) + 2724, 2);
    STFS(R(30) + 2728, 1);
    gm_set_u32(R(30) + 3052, R(8));
    STFS(R(30) + 3064, 2);
    STFS(R(30) + 3068, 1);
    gm_set_u32(R(30) + 3392, R(8));
    STFS(R(30) + 3404, 2);
    STFS(R(30) + 3408, 1);
    gm_set_u32(R(30) + 3732, R(8));
    STFS(R(30) + 3744, 2);
    STFS(R(30) + 3748, 1);
    gm_set_u32(R(30) + 4072, R(8));
    STFS(R(30) + 4084, 2);
    STFS(R(30) + 4088, 1);
    gm_set_u32(R(30) + 4412, R(8));
    STFS(R(30) + 4424, 2);
    STFS(R(30) + 4428, 1);
    STFS(R(30) + AC_SCALE_Y, 2);
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(30) + 1328, 2);
    LFS(2, R(30) + AC_POS_X);
    gm_set_u32(R(30) + 1332, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80802FC4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80802FE0: daIntermittent_c::finalizeState_Appear (its StateID's, sinit) */
static void in_finalizeState_Appear(GM_CTX) {
    hle_fn_2_95870(ctx, base); return;
}

/* 0x80802FF0: daIntermittent_c::executeState_Appear (its StateID's, sinit) */
static void in_executeState_Appear(GM_CTX) {
    hle_fn_2_95900(ctx, base); return;
}

/* 0x80803000: daIntermittent_c::initializeState_Wait (its StateID's, sinit) */
static void in_initializeState_Wait(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = 150;
    LFS(0, F_0_7520);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + 1328, 0);
    gm_set_u32(R(3) + 1332, R(0));
}

/* 0x80803020: daIntermittent_c::finalizeState_Wait (its StateID's, sinit) */
static void in_finalizeState_Wait(GM_CTX) {
    I2_FN(0x80803020u);
    NV_R(31, R(3));
    R(3) = R(3) + 4764;
    BL(0x8080303Cu, addToList__13BasicColliderFv_800DAE80);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80803050u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80803070: daIntermittent_c::reviveCc (vtable 0x8095DE70 + 0x9C) */
static void in_reviveCc(GM_CTX) {
    I2_FN(0x80803070u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x8080308Cu, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1164;
    BL(0x80803094u, hle_ActivePhysics_AddToList);
}

/* 0x808030B0: daIntermittent_c::executeState_Wait (its StateID's, sinit) */
static void in_executeState_Wait(GM_CTX) {
    I2_FN(0x808030B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1332);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1332, R(0));
    if (!CR_BIT(ctx, 1)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = IN_SID_SPLUSHBEGIN;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808030F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 60) <= 0) {
        R(4) = 0x80930000u;
        LFS(1, R(3) + 176);
        LFS(2, R(3) + 172);
        LFS(0, F_5500);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = sp + 16;
            R(3) = IN_DATA_DE44;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x80803138u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x8080314Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 775;
            R(6) = 0;
            BL(0x80803160u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(12) = gm_u32(R(30) + 5448);
        R(3) = R(30) + 5448;
        R(6) = sp + 16;
        R(12) = gm_u32(R(12) + 160);
        R(4) = IN_DATA_DE58;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8080318Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808031B0: daIntermittent_c::initializeState_SplushBegin (its StateID's, sinit) */
static void in_initializeState_SplushBegin(GM_CTX) {
    I2_FN(0x808031B0u);
    gptr sp = gm_frame_sp;
    R(4) = IN_DATA_DDF4;
    NV_R(31, IN_RO_7520);
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    BL(0x808031E0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1072, R(3));
    R(4) = R(30) + 1008;
    R(5) = sp + 12;
    R(6) = 0;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1076;
    R(7) = 0;
    BL(0x80803200u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(31) + 112);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1076;
    BL(0x80803210u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30) + 1004;
    R(4) = IN_DATA_DE00;
    BL(0x80803220u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1120;
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 1;
    BL(0x8080323Cu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 1120;
    R(4) = 0;
    BL(0x8080324Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(1, R(31) + 0);
    R(3) = R(30) + 1120;
    R(4) = 0;
    BL(0x8080325Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(31) + 8;
    LFS(1, R(31) + 0);
    LFS(2, R(3) + 4);
    LFS(0, R(3) + 8);
    STFS(R(30) + 1344, 2);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + 1340, 0);
    STFS(R(30) + 1336, 2);
}

/* 0x808032A0: daIntermittent_c::finalizeState_SplushBegin (its StateID's, sinit) */
static void in_finalizeState_SplushBegin(GM_CTX) {
    return;
}

/* 0x808032B0: daIntermittent_c::executeState_SplushBegin (its StateID's, sinit) */
static void in_executeState_SplushBegin(GM_CTX) {
    I2_FN(0x808032B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, IN_RO_7520);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1076);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1076;
    { ctx->lr = 0x808032ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(28) + AC_POS_Y);
    LFS(2, R(28) + AC_POS_X);
    R(3) = R(28) + 5448;
    LFS(0, R(31) + 128);
    R(4) = IN_DATA_DE58;
    STFS(sp + 16, 2);
    R(6) = sp + 16;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    R(8) = 0;
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(28) + 5448);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80803330u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(28) + 0));
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(28) + AC_POS_X;
    BL(0x80803348u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 776;
    R(7) = 0;
    BL(0x80803360u, fn_80199390);
    R(12) = gm_u32(R(28) + 4856);
    R(3) = R(28) + 4856;
    R(6) = R(28) + 4752;
    R(12) = gm_u32(R(12) + 160);
    R(4) = IN_DATA_E100;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x8080338Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 5152);
    R(3) = R(28) + 5152;
    R(6) = R(28) + 4752;
    R(12) = gm_u32(R(12) + 160);
    R(4) = IN_DATA_E0EC;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808033B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x808033C0u, hle_fn_2_95640);
    LFS(2, R(28) + AC_SCALE_Y);
    LFS(0, R(28) + 1336);
    LFS(1, R(31) + 8);
    FS(2, F(2) + F(0));
    STFS(R(28) + AC_SCALE_Y, 2);
    if (wm_fge(GM_PASS, 2, 1)) {
        STFS(R(28) + AC_SCALE_Y, 1);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(28) + 916);
        R(4) = IN_SID_SPLUSH;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80803400u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(0, R(31) + 164);
    FS(0, F(0) * F(1));
    if (wm_fge(GM_PASS, 2, 0)) {
        R(3) = R(31) + 8;
        LFS(1, R(31) + 168);
        LFS(0, R(3) + 4);
        FS(0, F(1) * F(0));
        STFS(R(28) + 1344, 0);
    }
}

/* 0x80803450: daIntermittent_c::initializeState_Splush (its StateID's, sinit) */
static void in_initializeState_Splush(GM_CTX) {
    R(5) = 0x80930000u;
    R(4) = IN_RO_7528;
    LFS(1, F_0_7520);
    LFS(0, R(4) + 12);
    R(4) = 120;
    R(0) = 1;
    STFS(R(3) + 1344, 1);
    STFS(R(3) + 1340, 0);
    gm_set_u32(R(3) + 1332, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80803480: daIntermittent_c::finalizeState_Splush (its StateID's, sinit) */
static void in_finalizeState_Splush(GM_CTX) {
    return;
}

/* 0x80803490: daIntermittent_c::executeState_Splush (its StateID's, sinit) */
static void in_executeState_Splush(GM_CTX) {
    I2_FN(0x80803490u);
    gptr sp = gm_frame_sp;
    NV_R(31, IN_RO_7520);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1076);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1076;
    { ctx->lr = 0x808034DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 4856);
    R(3) = R(28) + 4856;
    R(6) = R(28) + 4752;
    R(12) = gm_u32(R(12) + 160);
    R(4) = IN_DATA_E100;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80803508u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 5152);
    R(3) = R(28) + 5152;
    R(6) = R(28) + 4752;
    R(12) = gm_u32(R(12) + 160);
    R(4) = IN_DATA_E0EC;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80803534u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(28) + AC_POS_Y);
    LFS(2, R(28) + AC_POS_X);
    R(3) = R(28) + 5448;
    LFS(0, R(31) + 128);
    R(4) = IN_DATA_DE58;
    STFS(sp + 16, 2);
    R(6) = sp + 16;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    R(8) = 0;
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(28) + 5448);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80803578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(28) + 0));
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(28) + AC_POS_X;
    BL(0x80803590u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 776;
    R(7) = 0;
    BL(0x808035A8u, fn_80199390);
    LFS(31, R(28) + AC_SCALE_Y);
    R(3) = R(28);
    LFS(30, R(28) + 1336);
    BL(0x808035B8u, hle_fn_2_95640);
    LFS(1, R(28) + AC_SCALE_Y);
    R(4) = 0;
    LFS(2, R(28) + 1336);
    LFS(0, R(31) + 0);
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(28) + AC_SCALE_Y, 1);
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(30), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31) + 8;
            R(4) = 1;
            LFS(0, R(3) + 4);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(28) + 1344, 0);
        } else {
            if (CR_BIT(ctx, 0)) {
                R(3) = R(31) + 8;
                LFS(0, R(3) + 4);
                STFS(R(28) + 1344, 0);
            }
        }
    }
    LFS(1, R(31) + 8);
    cr_fcmp(ctx, 0, F(31), F(1));
    int skip_4 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(28) + AC_SCALE_Y);
        if (wm_fge(GM_PASS, 0, 1)) {
            LFS(0, R(31) + 0);
            STFS(R(28) + 1344, 0);
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        cr_fcmp(ctx, 0, F(31), F(1));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(28) + AC_SCALE_Y);
            if (wm_fle(GM_PASS, 0, 1)) {
                LFS(0, R(31) + 0);
                STFS(R(28) + 1344, 0);
            }
        }
    }
    R(0) = gm_u32(R(28) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(4), 0) != 0) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = IN_SID_SPLUSHEND;
                ctx->ctr = R(12);
                { ctx->lr = 0x808036A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(0) = gm_u32(R(28) + 1332);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(28) + 1332, R(0));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = 2;
    gm_set_u32(R(28) + 864, R(0));
}

/* 0x808036E0: daIntermittent_c::initializeState_SplushEnd (its StateID's, sinit) */
static void in_initializeState_SplushEnd(GM_CTX) {
    I2_FN(0x808036E0u);
    gptr sp = gm_frame_sp;
    R(4) = IN_DATA_DE00;
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    BL(0x80803708u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1072, R(3));
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1076;
    R(7) = 0;
    BL(0x80803728u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(31, 0x80930000u);
    R(3) = R(30) + 1008;
    LFS(1, F_1_7590);
    R(4) = R(30) + 1076;
    BL(0x8080373Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 30096);
    R(3) = R(30) + 1120;
    R(4) = 0;
    BL(0x8080374Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
}

/* 0x80803770: daIntermittent_c::finalizeState_SplushEnd (its StateID's, sinit) */
static void in_finalizeState_SplushEnd(GM_CTX) {
    return;
}

/* 0x80803780: daIntermittent_c::executeState_SplushEnd (its StateID's, sinit) */
static void in_executeState_SplushEnd(GM_CTX) {
    I2_FN(0x80803780u);
    R(4) = 0;
    NV_R(31, IN_RO_7520);
    NV_R(30, R(3));
    R(3) = R(3) + 1120;
    BL(0x808037ACu, hle_getFrameForEntry__Q23m3d8anmClrFv);
    R(12) = gm_u32(R(30) + 1076);
    R(3) = R(30) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808037C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1120);
    R(3) = R(30) + 1120;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808037D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1120;
    R(4) = 0;
    BL(0x808037E0u, hle_isEntryAnimationDone__Q23m3d8anmClrFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x808037F0u, hle_fn_2_953A0);
        R(0) = 0;
        gm_set_u32(R(30) + 1348, R(0));
        LFS(1, R(31) + 0);
        gm_set_u32(R(30) + 1352, R(0));
        R(3) = R(30) + 916;
        LFS(0, R(31) + 4);
        R(4) = IN_SID_WAIT;
        STFS(R(30) + 1364, 1);
        STFS(R(30) + 1368, 0);
        gm_set_u32(R(30) + 1692, R(0));
        STFS(R(30) + 1704, 1);
        STFS(R(30) + 1708, 0);
        gm_set_u32(R(30) + 2032, R(0));
        STFS(R(30) + 2044, 1);
        STFS(R(30) + 2048, 0);
        gm_set_u32(R(30) + 2372, R(0));
        STFS(R(30) + 2384, 1);
        STFS(R(30) + 2388, 0);
        gm_set_u32(R(30) + 2712, R(0));
        STFS(R(30) + 2724, 1);
        STFS(R(30) + 2728, 0);
        gm_set_u32(R(30) + 3052, R(0));
        STFS(R(30) + 3064, 1);
        STFS(R(30) + 3068, 0);
        gm_set_u32(R(30) + 3392, R(0));
        STFS(R(30) + 3404, 1);
        STFS(R(30) + 3408, 0);
        gm_set_u32(R(30) + 3732, R(0));
        STFS(R(30) + 3744, 1);
        STFS(R(30) + 3748, 0);
        gm_set_u32(R(30) + 4072, R(0));
        STFS(R(30) + 4084, 1);
        STFS(R(30) + 4088, 0);
        gm_set_u32(R(30) + 4412, R(0));
        STFS(R(30) + 4424, 1);
        STFS(R(30) + 4428, 0);
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80803894u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    LFS(1, R(31) + 172);
    R(3) = R(30) + 1120;
    R(4) = 0;
    BL(0x808038A8u, hle_queryEntrySomething__Q23m3d8anmClrFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x808038C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 4764;
        BL(0x808038CCu, fn_800DAED0);
        return;
    }
    R(3) = R(30) + 1120;
    R(4) = 0;
    BL(0x808038DCu, hle_getFrameForEntry__Q23m3d8anmClrFv);
    LFS(0, R(31) + 176);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + 4856);
        R(3) = R(30) + 4856;
        R(6) = R(30) + 4752;
        R(12) = gm_u32(R(12) + 160);
        R(4) = IN_DATA_E100;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80803914u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 5152);
        R(3) = R(30) + 5152;
        R(6) = R(30) + 4752;
        R(12) = gm_u32(R(12) + 160);
        R(4) = IN_DATA_E0EC;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80803940u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80803960: daIntermittent_c::dtor (vtable 0x8095DE70 + 0x48) */
static void in_dtor(GM_CTX) {
    I2_FN(0x80803960u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x1548u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x808039A4u, hle_cleanup__Q23mEf13levelEffect_cFv);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808039B8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x1420u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x808039D4u, hle_cleanup__Q23mEf13levelEffect_cFv);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808039E8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x12F8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80803A04u, hle_cleanup__Q23mEf13levelEffect_cFv);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80803A18u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x129Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80803A28u, __dt__13BasicColliderFv_800DAE00);
    }
    R(3) = R(29) + 1352;
    R(4) = FN_IN_1EF0;
    R(5) = 340;
    R(6) = 10;
    BL(0x80803A40u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1164;
    R(4) = -1;
    BL(0x80803A4Cu, hle___dt__13ActivePhysicsFv);
    R(3) = R(29) + 1120;
    R(4) = -1;
    BL(0x80803A58u, hle___dt__Q23m3d8anmClr_cFv);
    R(3) = R(29) + 1076;
    R(4) = -1;
    BL(0x80803A64u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x80803A70u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x80803A7Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80803A88u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80803A98u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80803AC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void in_sinit(GM_CTX) {
    I2_FN(0x80803AC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, IN_PROFILE);
    R(3) = R(29) + 384;
    NV_R(27, gm_u32(R(29) + 384));
    R(6) = R(29) + 396;
    R(5) = R(29) + 408;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, IN_BSS_9138);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 564;
    R(10) = gm_u32(R(29) + 396);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 408);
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
    BL(0x80803B44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, IN_DATA_E0B8);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) + 16064;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80803BACu, __register_global_object_8076D820);
    R(3) = R(29) + 420;
    R(6) = R(29) + 432;
    R(5) = R(29) + 444;
    NV_R(27, gm_u32(R(29) + 420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 444);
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
    BL(0x80803C0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 16064;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80803C68u, __register_global_object_8076D820);
    R(3) = R(29) + 456;
    R(6) = R(29) + 468;
    R(5) = R(29) + 480;
    NV_R(27, gm_u32(R(29) + 456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 632;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 480);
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
    BL(0x80803CC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 16064;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80803D24u, __register_global_object_8076D820);
    R(3) = R(29) + 492;
    R(6) = R(29) + 504;
    R(5) = R(29) + 516;
    NV_R(27, gm_u32(R(29) + 492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 672;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 516);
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
    BL(0x80803D84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 16064;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80803DE0u, __register_global_object_8076D820);
    R(3) = R(29) + 528;
    R(6) = R(29) + 540;
    R(5) = R(29) + 552;
    NV_R(27, gm_u32(R(29) + 528));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 708;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 540);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 552);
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
    BL(0x80803E40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16064;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 256;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80803E9Cu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x80804040: the profile's build (AC_ITEM_KEY): new daItemKey_c, its constructor inlined (the vtable 0x8095E148) */
static void ik_build(GM_CTX) {
    I2_FN(0x80804040u);
    R(3) = 1096;
    BL(0x80804058u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80804068u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = IK_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8080407Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8080408Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x808040B0: not read further (by use): no calls; fields + 4 */
static void ik_40b0(GM_CTX) {
    I2_FN(0x808040B0u);
    R(4) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(4) + 96);
    R(3) = R(4);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808040F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(31) + 1090, (uint8_t)R(0));
}

/* 0x80804110: daItemKey_c::create (vtable 0x8095E148 + 0x8) */
static void ik_create(GM_CTX) {
    I2_FN(0x80804110u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(31, IK_RO_75E0);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    LFS(4, R(3) + AC_POS_X);
    FU(1) = fctiw_bits(F(1), 1);
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_Z);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    STFS(R(3) + 1072, 4);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    STFS(R(3) + 1076, 3);
    STFS(R(3) + 1080, 2);
    R(3) = gm_u32(R(7) - 25136);
    R(6) = gm_u8(R(6) - 25304);
    BL(0x80804188u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 2;
        R(4) = gm_u32(R(4) - 25324);
        R(0) = gm_u8(R(4) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
    } else {
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = R(31) + 28;
        R(6) = 3;
        BL(0x808041C0u, hle_fn_8008C440);
        R(3) = R(30) + 328;
        BL(0x808041C8u, hle_ActivePhysics_AddToList);
        R(3) = R(30);
        BL(0x808041D0u, hle_fn_2_96C30);
        LFS(3, R(31) + 64);
        R(0) = -1;
        LFS(2, R(31) + 68);
        R(4) = R(30);
        LFS(1, R(31) + 72);
        R(3) = R(30) + 492;
        LFS(0, R(31) + 76);
        R(5) = R(31) + 16;
        STFS(R(30) + AC_SPEED_X, 3);
        R(6) = 0;
        R(7) = 0;
        STFS(R(30) + AC_SPEED_Y, 3);
        STFS(R(30) + AC_SPEED_Z, 3);
        STFS(R(30) + AC_SPEED_MAX_X, 2);
        STFS(R(30) + AC_SPEED_MAX_Y, 1);
        STFS(R(30) + 252, 3);
        STFS(R(30) + AC_ACCEL_Y, 0);
        gm_set_u8(R(30) + 1090, (uint8_t)R(0));
        BL(0x8080421Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(0) = R(30) + 732;
        gm_set_u32(R(30) + 572, R(0));
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(30) + 916);
        R(4) = IK_SID_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80804240u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80804260: daItemKey_c::execute (vtable 0x8095E148 + 0x20) */
static void ik_execute(GM_CTX) {
    I2_FN(0x80804260u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80804288u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80804294u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(0) = -1;
    gm_set_u8(R(31) + 1090, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x808042C0: daItemKey_c::draw (vtable 0x8095E148 + 0x2C) */
static void ik_draw(GM_CTX) {
    I2_FN(0x808042C0u);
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
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80804314u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80804328u, PSMTXTrans_801C0BD0);
    LFS(1, R(31) + AC_SCALE_X);
    R(3) = sp + 40;
    LFS(2, R(31) + AC_SCALE_Y);
    LFS(3, R(31) + AC_SCALE_Z);
    BL(0x8080433Cu, PSMTXScale_801C0C60);
    R(3) = R(31) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x8080434Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80804360u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80804374u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80804388u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80804394u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808043A0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808043B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 92));
    R(3) = 1;
}

/* 0x808043D0: daItemKey_c::doDelete (vtable 0x8095E148 + 0x14) */
static void ik_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808043E0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, oneSetupType__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ik_createModel_43e0(GM_CTX) {
    I2_FN(0x808043E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80804414u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80960000u);
    R(5) = IK_DATA_E124;
    R(4) = R(31) - 7876;
    R(3) = R(3) + 4;
    BL(0x80804434u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) - 7876;
    BL(0x80804444u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80804464u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x8080446Cu, hle_oneSetupType__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x80804474u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80804490: not read further (by use): calls checkFoot__5dBc_cFv, check__5dRc_cFUlUlUl; fields + 628 */
static void ik_4490(GM_CTX) {
    I2_FN(0x80804490u);
    NV_R(30, R(3));
    R(3) = R(3) + 492;
    BL(0x808044B0u, checkFoot__5dBc_cFv_8006DB30);
    NV_R(31, R(3));
    R(3) = R(30) + 732;
    R(4) = R(31);
    R(5) = 0;
    R(6) = 0;
    BL(0x808044C8u, check__5dRc_cFUlUlUl_800D9940);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 628);
        R(0) = 1;
        gm_set_u8(R(30) + 1091, (uint8_t)R(0));
        R(0) = R(3) | 0x8000u;
        gm_set_u32(R(30) + 628, R(0));
    }
    if (CMPS(R(31), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(30) + 1091, (uint8_t)R(0));
    }
}

/* 0x80804510: daItemKey_c::initializeState_Wait (its StateID's, sinit) */
static void ik_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80804520: daItemKey_c::finalizeState_Wait (its StateID's, sinit) */
static void ik_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80804530: daItemKey_c::executeState_Wait (its StateID's, sinit) */
static void ik_executeState_Wait(GM_CTX) {
    I2_FN(0x80804530u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80804548u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80804550u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80804558u, hle_fn_2_96CE0);
    R(0) = gm_u8(R(31) + 1091);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 1090);
        R(0) = (int8_t)R(0);
        if (CMPS(R(0), -1) != 0) {
            LFS(0, R(31) + 1076);
            R(3) = 0x80430000u;
            LFS(1, R(31) + 1072);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(3) = gm_u32(R(3) - 25136);
            FU(1) = fctiw_bits(F(1), 1);
            R(6) = gm_u8(R(31) + 911);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 12);
            R(5) = gm_u32(sp + 20);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808045B0u, hle_CoinGetBitSet__5dBg_cFUsUsi);
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = IK_SID_GETUPDEMO;
            ctx->ctr = R(12);
            { ctx->lr = 0x808045CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808045E0: daItemKey_c::initializeState_GetUpDemo (its StateID's, sinit) */
static void ik_initializeState_GetUpDemo(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(0, F_4);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x808045F0: daItemKey_c::finalizeState_GetUpDemo (its StateID's, sinit) */
static void ik_finalizeState_GetUpDemo(GM_CTX) {
    return;
}

/* 0x80804600: daItemKey_c::executeState_GetUpDemo (its StateID's, sinit) */
static void ik_executeState_GetUpDemo(GM_CTX) {
    I2_FN(0x80804600u);
    NV_R(31, R(3));
    BL(0x80804618u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80804620u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80930000u;
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    LFS(0, R(31) + AC_SPEED_Y);
    LFS(1, F_0_7620);
    R(0) = R(4) + 8192;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    if (wm_fle(GM_PASS, 0, 1)) {
        R(3) = 0x80930000u;
        LFS(0, F_9000);
        R(3) = R(31) + 916;
        STFS(R(31) + AC_POS_Z, 0);
        R(4) = IK_SID_UPDEMOWAIT;
        STFS(R(31) + AC_SPEED_Y, 1);
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80804670u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80804690: daItemKey_c::initializeState_UpDemoWait (its StateID's, sinit) */
static void ik_initializeState_UpDemoWait(GM_CTX) {
    R(0) = 20;
    st16(base, (R(3) + 1088), R(0));
}

/* 0x808046A0: daItemKey_c::finalizeState_UpDemoWait (its StateID's, sinit) */
static void ik_finalizeState_UpDemoWait(GM_CTX) {
    return;
}

/* 0x808046B0: daItemKey_c::executeState_UpDemoWait (its StateID's, sinit) */
static void ik_executeState_UpDemoWait(GM_CTX) {
    R(4) = ld16(base, (R(3) + 1088));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(5) + 8192;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1088), R(0));
    }
    R(0) = ld16(base, (R(3) + 1088));
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = IK_SID_UIJUMPDEMO;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808046F4: (empty; no StateID or vtable here refers to it) (by use) */
static void ik_noop_46f4(GM_CTX) {
    return;
}

/* 0x80804700: daItemKey_c::initializeState_UIJumpDemo (its StateID's, sinit) */
static void ik_initializeState_UIJumpDemo(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x80804710: daItemKey_c::finalizeState_UIJumpDemo (its StateID's, sinit) */
static void ik_finalizeState_UIJumpDemo(GM_CTX) {
    return;
}

/* 0x80804720: daItemKey_c::executeState_UIJumpDemo (its StateID's, sinit) */
static void ik_executeState_UIJumpDemo(GM_CTX) {
    I2_FN(0x80804720u);
    gptr sp = gm_frame_sp;
    LFS(2, sp + 24);
    NV_R(31, IK_RO_75E0);
    LFS(0, R(31) + 88);
    NV_R(30, R(3));
    FS(4, F(2) - F(0));
    LFS(2, sp + 20);
    LFS(1, R(3) + AC_POS_X);
    LFS(3, R(3) + AC_POS_Y);
    R(3) = sp + 8;
    FS(2, F(2) - F(1));
    FS(1, F(4) - F(3));
    LFS(0, R(31) + 64);
    STFS(sp + 24, 4);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x8080477Cu, hle_fn_80170A00);
    LFS(2, sp + 8);
    LFS(3, R(31) + 92);
    LFS(1, sp + 12);
    FS(5, F(2) * F(3));
    LFS(0, sp + 16);
    FS(4, F(1) * F(3));
    LFS(2, sp + 20);
    FS(3, F(0) * F(3));
    STFS(sp + 8, 5);
    STFS(sp + 12, 4);
    LFS(1, sp + 24);
    STFS(sp + 16, 3);
    LFS(0, R(31) + 96);
    LFS(4, R(30) + AC_POS_X);
    LFS(3, R(30) + AC_POS_Y);
    FS(4, F(4) + F(5));
    STFS(R(30) + AC_POS_X, 4);
    FS(4, F(2) - F(4));
    LFS(2, sp + 12);
    FS(2, F(3) + F(2));
    FU(3) = FU(4) & ~0x8000000000000000ull;
    STFS(R(30) + AC_POS_Y, 2);
    FS(1, F(1) - F(2));
    F(2) = frsp(F(3));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    cr_fcmp(ctx, 0, F(2), F(0));
    F(1) = frsp(F(1));
    if (CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            R(4) = 1;
            BL(0x80804800u, hle_Delete__13dStageActor_cFUc);
        }
    }
}

/* 0x80804820: daItemKey_c::dtor (vtable 0x8095E148 + 0x48) */
static void ik_dtor(GM_CTX) {
    I2_FN(0x80804820u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x80804850u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8080485Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80804868u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80804878u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808048A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ik_sinit(GM_CTX) {
    I2_FN(0x808048A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, IK_PROFILE);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(R(29) + 272));
    R(6) = R(29) + 284;
    R(5) = R(29) + 296;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, IK_BSS_9278);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 416;
    R(10) = gm_u32(R(29) + 284);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 296);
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
    BL(0x80804924u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, IK_DATA_E338);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80800000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 19424;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8080498Cu, __register_global_object_8076D820);
    R(3) = R(29) + 308;
    R(6) = R(29) + 320;
    R(5) = R(29) + 332;
    NV_R(27, gm_u32(R(29) + 308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 444;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 332);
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
    BL(0x808049ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 19424;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80804A48u, __register_global_object_8076D820);
    R(3) = R(29) + 344;
    R(6) = R(29) + 356;
    R(5) = R(29) + 368;
    NV_R(27, gm_u32(R(29) + 344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 480;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 368);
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
    BL(0x80804AA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 19424;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80804B04u, __register_global_object_8076D820);
    R(3) = R(29) + 380;
    R(6) = R(29) + 392;
    R(5) = R(29) + 404;
    NV_R(27, gm_u32(R(29) + 380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 512;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 404);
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
    BL(0x80804B64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 19424;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 192;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80804BC0u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x80804D60: the profile's build (IWAO_ROCK): new daIwaoRock_c, its constructor inlined (the vtable 0x8095E380) */
static void ir_build(GM_CTX) {
    I2_FN(0x80804D60u);
    R(3) = 976;
    BL(0x80804D78u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80804D88u, __ct__13dActorState_cFv_80066FC0);
        R(3) = IR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80804DB0: daIwaoRock_c::create (vtable 0x8095E380 + 0x8) */
static void ir_create(GM_CTX) {
    I2_FN(0x80804DB0u);
    BL(0x80804DC0u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80804DE0: daIwaoRock_c::execute (vtable 0x8095E380 + 0x20) */
static void ir_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80804DF0: daIwaoRock_c::draw (vtable 0x8095E380 + 0x2C) */
static void ir_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80804E00: daIwaoRock_c::deleteReady (vtable 0x8095E380 + 0x38) */
static void ir_deleteReady(GM_CTX) {
    return;
}

/* 0x80804E10: daIwaoRock_c::doDelete (vtable 0x8095E380 + 0x14) */
static void ir_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80804E20: daIwaoRock_c::dtor (vtable 0x8095E380 + 0x48) */
static void ir_dtor(GM_CTX) {
    I2_FN(0x80804E20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80804E4Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80804E5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80804E80: the profile's build (JR_CLOWN_A): new daJrClownA_c, its constructor inlined (the vtable 0x8095E4A8) */
static void jca_build(GM_CTX) {
    I2_FN(0x80804E80u);
    R(3) = 3464;
    BL(0x80804E94u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80804EA0u, hle_fn_2_97720);
    }
}

/* 0x80804EB0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8095E484) (by use) */
static void jca_stateIfE484_dtor(GM_CTX) {
    fn_800A2BF0(ctx, base); return;
}

/* 0x80804EC0: (empty; no StateID or vtable here refers to it) (by use) */
static void jca_noop_4ec0(GM_CTX) {
    return;
}

/* 0x80804ED0: daJrClownA_c::daJrClownA_c (by use: the build's constructor, the vtable 0x8095E4A8) */
static void jca_ctor(GM_CTX) {
    I2_FN(0x80804ED0u);
    NV_R(31, R(3));
    BL(0x80804EE8u, fn_800A2D20);
    R(3) = R(31);
    R(4) = JCA_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
}

/* 0x80804F10: daJrClownA_c::dtor (vtable 0x8095E4A8 + 0x48) */
static void jca_dtor(GM_CTX) {
    I2_FN(0x80804F10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80804F3Cu, fn_800A2F40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80804F4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80804F70: not read further (by use): calls fn_800A3430, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, fn_8007FB80, entry__9dBg_ctr_cFv, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 96, + 172, + 176, + 180, + 911, + 1872, + 1876, + 1880 */
static void jca_4f70(GM_CTX) {
    I2_FN(0x80804F70u);
    gptr sp = gm_frame_sp;
    NV_R(29, JCA_RO_7648);
    NV_R(28, R(3));
    BL(0x80804F9Cu, fn_800A3430);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80804FB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 868);
    ctx->ctr = R(12);
    { ctx->lr = 0x80804FCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(6, R(28) + AC_POS_Y);
    NV_R(30, R(29) + 0);
    LFS(0, R(29) + 116);
    R(3) = R(28);
    LFS(3, R(28) + AC_POS_X);
    FS(4, F(6) - F(0));
    LFS(2, R(29) + 120);
    LFS(7, R(28) + AC_POS_X);
    LFS(8, R(30) + 4);
    FS(2, F(3) + F(2));
    LFS(5, R(28) + AC_POS_Z);
    LFS(1, R(28) + AC_POS_Y);
    LFS(0, R(29) + 124);
    STFS(R(28) + 1872, 7);
    FS(0, F(1) + F(0));
    STFS(R(28) + 1876, 6);
    STFS(R(28) + 1880, 5);
    STFS(R(28) + 3404, 4);
    STFS(R(28) + AC_POS_X, 2);
    STFS(R(28) + AC_POS_Y, 0);
    STFS(R(28) + AC_SCALE_X, 8);
    STFS(R(28) + AC_SCALE_Y, 8);
    STFS(R(28) + AC_SCALE_Z, 8);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805038u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    NV_R(31, JCA_DATA_E46C);
    STFS(R(31) + 8, 1);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805058u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + 12, 1);
    R(4) = R(28);
    R(5) = R(31);
    R(3) = R(28) + 328;
    BL(0x8080506Cu, hle_ActivePhysics_InitWithStruct);
    R(0) = 1;
    gm_set_u8(R(28) + 486, (uint8_t)R(0));
    R(3) = R(28) + 328;
    BL(0x8080507Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805090u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 132);
    R(9) = gm_u8(R(28) + 911);
    R(4) = R(28);
    FS(3, F(0) * F(1));
    LFS(1, R(29) + 128);
    R(3) = R(28) + 1620;
    R(5) = FN_JCA_NOOP_4EC0;
    FU(2) = FU(1);
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    BL(0x808050C4u, hle_fn_8007FB80);
    R(3) = R(28) + 1620;
    BL(0x808050CCu, hle_entry__9dBg_ctr_cFv);
    NV_R(31, 0);
    gm_set_u32(R(28) + 3408, R(31));
    R(3) = R(28);
    gm_set_u32(R(28) + 3412, R(31));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x808050ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(28) + 3420, R(31));
    R(3) = R(28);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(28) + 3424, R(31));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 3416, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080511Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(28) + 3432, R(31));
    R(3) = R(28);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = rotl32(R(0), 12) & 0xFFFFF000u;
    R(0) = R(4) + 4096;
    gm_set_u32(R(28) + 3428, R(0));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805150u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(28) + 3440, R(31));
    R(4) = R(28);
    R(3) = R(28) + 492;
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(5) = R(28) + 3420;
    R(0) = gm_u32(sp + 28);
    R(6) = R(28) + 3408;
    R(7) = R(28) + 3432;
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(28) + 3436, R(0));
    BL(0x80805180u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(29) + 136);
    R(0) = 20;
    LFS(0, R(30) + 44);
    R(3) = 1;
    LFS(6, R(28) + 1872);
    FS(4, F(1) * F(0));
    LFS(2, R(28) + 1872);
    LFS(1, R(28) + 1876);
    LFS(0, R(29) + 140);
    FS(3, F(2) - F(4));
    LFS(5, R(28) + 1876);
    FS(2, F(2) + F(4));
    LFS(4, R(28) + 1880);
    FS(0, F(1) - F(0));
    STFS(R(28) + 1896, 6);
    STFS(R(28) + 1900, 5);
    STFS(R(28) + 1904, 4);
    STFS(R(28) + 1916, 3);
    STFS(R(28) + 1912, 2);
    STFS(R(28) + 3448, 0);
    gm_set_u32(R(28) + 3444, R(31));
    gm_set_u32(R(28) + 1864, R(31));
    gm_set_u32(R(28) + 3452, R(0));
    gm_set_u32(R(28) + 3360, R(31));
    gm_set_u32(R(28) + 3344, R(31));
}

/* 0x80805210: not read further (by use): calls fn_8000D660 */
static void jca_5210(GM_CTX) {
    R(5) = R(4);
    R(4) = 2;
    R(3) = R(3) + 1348;
    fn_8000D660(ctx, base); return;
}

/* 0x80805220: not read further (by use): calls fn_8000D660 */
static void jca_5220(GM_CTX) {
    R(5) = R(4);
    R(4) = 3;
    R(3) = R(3) + 1348;
    fn_8000D660(ctx, base); return;
}

/* 0x80805230: not read further (by use): calls calc__9dBg_ctr_cFv; fields + 3444 */
static void jca_5230(GM_CTX) {
    R(4) = gm_u32(R(3) + 3444);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3444, R(0));
    }
    R(3) = R(3) + 1620;
    hle_calc__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x80805250: daJrClownA_c::draw (vtable 0x8095E4A8 + 0x2C) */
static void jca_draw(GM_CTX) {
    I2_FN(0x80805250u);
    BL(0x80805260u, fn_800A3D00);
    R(3) = 1;
}

/* 0x80805280: daJrClownA_c::doDelete (vtable 0x8095E4A8 + 0x14) */
static void jca_doDelete(GM_CTX) {
    I2_FN(0x80805280u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80805298u, fn_800A3C80);
    R(3) = R(31) + 1620;
    BL(0x808052A0u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808052C0: not read further (by use): no calls; fields + 96, + 172, + 840, + 1876, + 1896, + 1912, + 1916 */
static void jca_52c0(GM_CTX) {
    I2_FN(0x808052C0u);
    R(5) = JCA_RO_7648;
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + 1916);
    cr_fcmp(ctx, 0, F(2), F(1));
    int skip_5 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 1912);
        STFS(R(3) + 1896, 0);
        skip_5 = 1;
    }
    if (!skip_5) {
        LFS(0, R(3) + 1912);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 0)) {
            STFS(R(3) + 1896, 1);
            skip_5 = 1;
        }
        if (!skip_5) {
            R(0) = gm_u8(R(3) + 840);
            LFS(0, R(3) + 1876);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(3) + R(0);
            LFS(1, R(4) + 1912);
            STFS(R(3) + 1896, 1);
            STFS(R(3) + 1900, 0);
        }
    }
    LFS(2, R(3) + 1896);
    LFS(1, R(3) + 172);
    LFS(0, R(5) + 128);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(5) + 144);
    } else {
        LFS(1, R(5) + 148);
    }
    LFS(0, R(5) + 144);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    } else {
        NV_R(31, 1);
    }
    gm_set_u8(R(3) + 840, (uint8_t)R(31));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805374u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u8(R(3) + 840, (uint8_t)R(31));
}

/* 0x80805390: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, jca_5450 */
static void jca_5390(GM_CTX) {
    I2_FN(0x80805390u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 299;
    BL(0x808053B4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        LFS(0, R(31) + 180);
        R(3) = R(31);
        LFS(1, R(31) + 176);
        LFS(2, R(31) + 172);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x808053E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 12);
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(31) + 232;
        FS(0, F(0) - F(1));
        STFS(sp + 12, 0);
        BL(0x80805404u, hle_fn_2_97CA0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        R(4) = R(31);
        R(3) = 299;
        BL(0x80805420u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(31, R(3));
    }
    R(3) = 0;
}

/* 0x80805450: not read further (by use): no calls; fields + 172, + 176, + 232, + 236, + 240 */
static void jca_5450(GM_CTX) {
    GM_FN(0x80805450u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(7) = JCA_RO_7648;
    LFS(0, R(5) + 4);
    LFS(1, R(3) + AC_SPEED_Y);
    R(6) = R(7) + 0;
    LFS(4, R(3) + AC_SPEED_Z);
    FS(5, F(1) - F(0));
    LFS(0, R(6) + 88);
    LFS(3, R(5) + 8);
    LFS(2, R(3) + AC_SPEED_X);
    LFS(1, R(5) + 0);
    FS(6, F(5) * F(0));
    LFS(0, R(7) + 128);
    FS(3, F(4) - F(3));
    FS(1, F(2) - F(1));
    STFS(sp + 12, 5);
    cr_fcmp(ctx, 0, F(6), F(0));
    STFS(sp + 8, 1);
    STFS(sp + 16, 3);
    if (CR_BIT(ctx, 1)) {
        FU(6) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(3, R(3) + 176);
    LFS(2, R(5) + 80);
    LFS(1, sp + 12);
    LFS(0, R(5) + 88);
    FS(2, F(3) + F(2));
    LFS(4, R(7) + 128);
    FS(0, F(1) * F(0));
    FS(6, F(2) + F(6));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(3, R(3) + 176);
    LFS(0, R(5) + 76);
    LFS(2, sp + 8);
    FS(3, F(3) + F(0));
    LFS(1, R(5) + 88);
    LFS(0, R(7) + 128);
    FS(5, F(2) * F(1));
    FS(7, F(3) + F(4));
    cr_fcmp(ctx, 0, F(5), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(5) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(0, R(7) + 152);
    LFS(1, R(5) + 84);
    LFS(2, R(3) + 172);
    FS(3, F(1) * F(0));
    LFS(1, sp + 8);
    LFS(0, R(5) + 88);
    LFS(4, R(7) + 128);
    FS(2, F(2) - F(3));
    FS(0, F(1) * F(0));
    FS(5, F(2) + F(5));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(0);
    }
    R(5) = R(7) + 0;
    LFS(0, R(4) + 4);
    LFS(3, R(5) + 84);
    LFS(2, R(7) + 152);
    cr_fcmp(ctx, 0, F(6), F(0));
    LFS(1, R(3) + 172);
    FS(2, F(3) * F(2));
    FS(1, F(1) + F(2));
    FS(1, F(1) + F(4));
    if (CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(0), F(7));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(4) + 0);
            cr_fcmp(ctx, 0, F(5), F(0));
            if (CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x808055A0: not read further (by use): calls jca_5390; fields + 96, + 3452 */
static void jca_55a0(GM_CTX) {
    I2_FN(0x808055A0u);
    NV_R(30, R(3));
    BL(0x808055BCu, hle_fn_2_97BE0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x808055D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808055E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x80350000u);
        R(4) = R(31) + 31348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805600u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x80805624u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = R(31) + 31348;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80805638u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = 20;
        gm_set_u32(R(30) + 3452, R(0));
        return;
    }
    R(3) = gm_u32(R(30) + 3452);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 3452, R(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805668u; ppc_call_indirect(ctx, base, ctx->ctr); }
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805678u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80357A74;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805690u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x808056B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_803578F4;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x808056CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808056F0: not read further (by use): no calls */
static void jca_56f0(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = JCA_RO_7648;
    LFS(1, F_16);
    LFS(0, R(4) + 4);
    FS(1, F(1) * F(0));
}

/* 0x80805710: not read further (by use): no calls */
static void jca_5710(GM_CTX) {
    R(3) = JCA_RO_7648;
    LFS(1, R(3) + 48);
}

/* 0x80805720: not read further (by use): no calls; fields + 96 */
static void jca_5720(GM_CTX) {
    I2_FN(0x80805720u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 860);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805750u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 0);
    R(3) = R(29);
    FS(0, F(0) / F(1));
    STFS(R(29) + AC_SPEED_X, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 860);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 4);
    R(3) = R(29);
    FS(0, F(0) / F(1));
    STFS(R(29) + AC_SPEED_Y, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805790u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808057ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808057C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 892);
        ctx->ctr = R(12);
        { ctx->lr = 0x808057F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 1;
    gm_set_u8(R(29) + 3368, (uint8_t)R(0));
}

/* 0x80805820: not read further (by use): calls fn_800A55C0; fields + 258 */
static void jca_5820(GM_CTX) {
    I2_FN(0x80805820u);
    NV_R(31, R(3));
    BL(0x80805838u, fn_800A55C0);
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x80805860: a tail call to fn_800A5610 (no StateID or vtable here refers to it) (by use) */
static void jca_thunk_5860(GM_CTX) {
    fn_800A5610(ctx, base); return;
}

/* 0x80805870: a tail call to fn_800A5620 (no StateID or vtable here refers to it) (by use) */
static void jca_thunk_5870(GM_CTX) {
    fn_800A5620(ctx, base); return;
}

/* 0x80805880: probably an animation bound (bind / bindAnim); calls fn_800A5670, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c ..; fields + 96, + 172, + 176, + 1876 (by use) */
static void jca_setAnim_5880(GM_CTX) {
    I2_FN(0x80805880u);
    gptr sp = gm_frame_sp;
    NV_R(30, JCA_RO_7648);
    NV_R(28, R(3));
    BL(0x808058ACu, fn_800A5670);
    R(3) = R(28) + 1344;
    R(4) = JCA_DATA_E490;
    BL(0x808058BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x808058D4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 128);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1412;
    BL(0x808058E4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 144);
    R(3) = R(28) + 1412;
    BL(0x808058F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(28) + AC_POS_Y);
    LFS(2, R(28) + AC_POS_X);
    R(3) = JCA_DATA_E498;
    LFS(0, R(30) + 156);
    R(5) = sp + 32;
    STFS(sp + 32, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x80805924u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, 0x80430000u);
    R(3) = sp + 24;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(28) + AC_POS_X;
    BL(0x80805938u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 24;
    R(4) = 1439;
    R(6) = 0;
    BL(0x8080594Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    NV_R(29, gm_u32(R(31) - 25252));
    R(3) = sp + 16;
    R(4) = R(28) + AC_POS_X;
    BL(0x8080595Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 16;
    R(4) = 1440;
    R(6) = 0;
    BL(0x80805970u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(4) = R(30) + 0;
    R(3) = R(28);
    LFS(1, R(4) + 64);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080598Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 128);
    LFS(0, R(28) + 1876);
    STFS(R(28) + AC_SPEED_Y, 1);
    STFS(R(28) + 1900, 0);
}

/* 0x808059C0: (empty; no StateID or vtable here refers to it) (by use) */
static void jca_noop_59c0(GM_CTX) {
    return;
}

/* 0x808059D0: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, HandleXSpeed, HandleYSpeed, doSpriteMovement, fn_8015F470, fn_800A4480; fields + 96, + 176, + 1348, + 1900 */
static void jca_59d0(GM_CTX) {
    I2_FN(0x808059D0u);
    NV_R(30, JCA_RO_7648);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80805A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805A28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805A88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(28);
    R(4) = R(28) + AC_POS_X;
    BL(0x80805A94u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, R(28) + AC_POS_Y);
    LFS(0, R(28) + 1900);
    gm_set_u8(R(28) + 840, (uint8_t)R(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FS(1, F(0) - F(1));
        LFS(0, R(30) + 160);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(4) = R(30) + 0;
        R(3) = R(28);
        FS(1, F(1) * F(0));
        LFS(0, R(4) + 56);
        R(12) = gm_u32(R(12) + 736);
        FS(1, F(1) * F(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x80805AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(0, R(30) + 164);
        STFS(R(28) + AC_POS_Z, 0);
        R(3) = R(28);
        R(4) = JCA_SID_MOVE;
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x80805B2Cu, hle_HandleXSpeed);
    R(3) = R(28);
    BL(0x80805B34u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x80805B3Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805B50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805B68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(28) + AC_ACCEL_Y;
    BL(0x80805B74u, hle_fn_8015F470);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(28);
    R(4) = (int16_t)R(0);
    BL(0x80805BACu, fn_800A4480);
}

/* 0x80805BE0: not read further (by use): no calls */
static void jca_5be0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(3) = D_802F0808;
    LFS(0, R(3) + 52);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 12);
}

/* 0x80805C10: not read further (by use): no calls */
static void jca_5c10(GM_CTX) {
    R(3) = JCA_RO_7648;
    LFS(0, R(3) + 8);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
}

/* 0x80805C30: not read further (by use): no calls */
static void jca_5c30(GM_CTX) {
    R(3) = JCA_RO_7648;
    LFS(1, R(3) + 12);
}

/* 0x80805C40: not read further (by use): no calls */
static void jca_5c40(GM_CTX) {
    R(3) = 512;
}

/* 0x80805C50: not read further (by use): no calls; fields + 96, + 1282, + 1528 */
static void jca_5c50(GM_CTX) {
    I2_FN(0x80805C50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805C74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805CA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 20;
    st16(base, (R(31) + 1282), R(0));
}

/* 0x80805CE0: (empty; no StateID or vtable here refers to it) (by use) */
static void jca_noop_5ce0(GM_CTX) {
    return;
}

/* 0x80805CF0: not read further (by use): calls fn_800A4D70, jca_52c0, HandleXSpeed, HandleYSpeed, doSpriteMovement, fn_8015F470 ..; fields + 96, + 176, + 236, + 840, + 1282, + 1528, + 1864, + 1900 */
static void jca_5cf0(GM_CTX) {
    I2_FN(0x80805CF0u);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805D40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805D5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x80805D84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = ld16(base, (R(29) + 1282));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x80805D98u, fn_800A4D70);
        NV_R(30, gm_u32(R(29) + 3344));
        if (CMPS(R(30), 0) >= 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x80805DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(3) + 1956, R(30));
        }
        R(0) = 20;
        st16(base, (R(29) + 1282), R(0));
    }
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(29) + 1900);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(29) + AC_SPEED_Y);
        R(3) = JCA_RO_7648;
        LFS(0, R(3) + 36);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 1864);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 920);
                ctx->ctr = R(12);
                { ctx->lr = 0x80805E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 736);
                ctx->ctr = R(12);
                { ctx->lr = 0x80805E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 924);
                ctx->ctr = R(12);
                { ctx->lr = 0x80805E34u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (int16_t)R(3);
                gm_set_u32(R(29) + 1864, R(0));
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = JCA_RO_7648;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 740);
    LFS(1, R(4) + 20);
    LFS(2, R(4) + 28);
    R(4) = gm_u8(R(29) + 840);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 3444);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x80805E78u, hle_fn_2_97B10);
        R(0) = 10;
        gm_set_u32(R(29) + 3444, R(0));
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805E94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80805EB0u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80805EB8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80805EC0u, hle_doSpriteMovement);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(29) + AC_ACCEL_Y;
    BL(0x80805EF8u, hle_fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805F0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 3360);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_6 = 0;
    if (CR_BIT(ctx, 0)) {
        R(0) = ld16(base, (R(29) + 1282));
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80357F1C;
            ctx->ctr = R(12);
            { ctx->lr = 0x80805F40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_6 = 1;
        }
    }
    if (!skip_6) {
        R(3) = gm_u32(R(29) + 3360);
        R(0) = R(3) - 1;
        gm_set_u32(R(29) + 3360, R(0));
    }
    R(3) = R(29);
    BL(0x80805F58u, hle_fn_2_97DF0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x80805F6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(29);
    R(4) = (int16_t)R(0);
    BL(0x80805F7Cu, fn_800A4480);
}

/* 0x80805FA0: not read further (by use): no calls */
static void jca_5fa0(GM_CTX) {
    R(3) = JCA_RO_7648;
    LFS(1, R(3) + 16);
}

/* 0x80805FB0: not read further (by use): no calls */
static void jca_5fb0(GM_CTX) {
    R(3) = 20;
}

/* 0x80805FC0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void jca_playSound_5fc0(GM_CTX) {
    I2_FN(0x80805FC0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x80805FE8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1462;
    R(6) = 0;
    BL(0x80805FFCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80806010: not read further (by use): no calls */
static void jca_6010(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_1_76D8);
}

/* 0x80806020: not read further (by use): calls rndInt__8dGameComFUl */
static void jca_6020(GM_CTX) {
    I2_FN(0x80806020u);
    R(3) = 3;
    BL(0x80806034u, rndInt__8dGameComFUl_800B2EE0);
    { uint32_t a_ = R(3); R(3) = 0xFu - a_; ctx->xer_ca = 0xFu >= a_; }
}

/* 0x80806050: (empty; no StateID or vtable here refers to it) (by use) */
static void jca_noop_6050(GM_CTX) {
    return;
}

/* 0x80806060: not read further (by use): no calls; fields + 3368 */
static void jca_6060(GM_CTX) {
    R(3) = gm_u8(R(3) + 3368);
}

/* 0x80806070: not read further (by use): no calls */
static void jca_6070(GM_CTX) {
    R(3) = 0;
}

/* 0x80806080: not read further (by use): no calls */
static void jca_6080(GM_CTX) {
    R(3) = 7;
}

/* 0x80806090: not read further (by use): no calls */
static void jca_6090(GM_CTX) {
    R(3) = D_802F0808;
    R(3) = (int16_t)ld16(base, (R(3) + 72));
}

/* 0x808060A0: not read further (by use): no calls */
static void jca_60a0(GM_CTX) {
    R(3) = D_802F0808;
    LFS(1, R(3) + 76);
}

/* 0x808060B0: not read further (by use): no calls; fields + 96, + 840 */
static void jca_60b0(GM_CTX) {
    I2_FN(0x808060B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 876);
    ctx->ctr = R(12);
    { ctx->lr = 0x808060D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, gm_u32(sp + 12));
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (int16_t)R(0);
}

/* 0x80806110: not read further (by use): no calls */
static void jca_6110(GM_CTX) {
    R(3) = 2048;
}

/* 0x80806120: not read further (by use): no calls */
static void jca_6120(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_0_1);
}

/* 0x80806130: not read further (by use): no calls */
static void jca_6130(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_0_76C8);
}

/* 0x80806140: not read further (by use): no calls; fields + 1928 */
static void jca_6140(GM_CTX) {
    R(3) = gm_u32(R(3) + 1928);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80806160: not read further (by use): no calls */
static void jca_6160(GM_CTX) {
    R(3) = D_802F0808;
    LFS(1, R(3) + 100);
}

/* 0x80806170: not read further (by use): no calls */
static void jca_6170(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_1_76D8);
}

/* 0x80806180: not read further (by use): no calls */
static void jca_6180(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_2_76F4);
}

/* 0x80806190: not read further (by use): no calls */
static void jca_6190(GM_CTX) {
    R(3) = D_802F0808;
    LFS(1, R(3) + 40);
}

/* 0x808061A0: not read further (by use): no calls */
static void jca_61a0(GM_CTX) {
    R(3) = D_802F0808;
    LFS(1, R(3) + 36);
}

/* 0x808061B0: not read further (by use): no calls */
static void jca_61b0(GM_CTX) {
    R(3) = D_802F0808;
    LFS(1, R(3) + 60);
}

/* 0x808061C0: not read further (by use): no calls */
static void jca_61c0(GM_CTX) {
    STFS(R(3) + AC_SPEED_Y, 1);
}

/* 0x808061D0: not read further (by use): no calls */
static void jca_61d0(GM_CTX) {
    STFS(R(3) + AC_SPEED_Y, 1);
}

/* 0x808061E0: not read further (by use): no calls; fields + 1848 */
static void jca_61e0(GM_CTX) {
    R(3) = gm_u32(R(3) + 1848);
}

/* 0x808061F0: not read further (by use): no calls; fields + 916 */
static void jca_61f0(GM_CTX) {
    I2_FN(0x808061F0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80806220u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80357E9C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806238u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80806254u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80357EDC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080626Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x808062A0: not read further (by use): no calls */
static void jca_62a0(GM_CTX) {
    R(3) = 0;
}

/* 0x808062B0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void jca_sinit(GM_CTX) {
    I2_FN(0x808062B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(6) = 0x80430000u;
    NV_R(29, JCA_PROFILE);
    R(5) = R(29) + 1020;
    R(11) = gm_u32(R(29) + 1020);
    R(4) = R(29) + 1032;
    R(3) = R(29) + 1044;
    R(10) = gm_u32(R(5) + 4);
    R(12) = R(29) + 12;
    LFS(0, F_16);
    NV_R(28, JCA_BSS_9378);
    R(9) = gm_u32(R(5) + 8);
    NV_R(26, R(29) + 1128);
    R(8) = gm_u32(R(29) + 1032);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1044);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(12) + 8, 0);
    STFS(R(12) + 12, 0);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80806344u, hle_fn_2_98EA0);
    NV_R(27, R(3));
    R(4) = R(26);
    R(3) = R(28) + 12;
    BL(0x80806354u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(11) = gm_u32(sp + 112);
    NV_R(30, JCA_DATA_E924);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x80800000u);
    R(9) = gm_u32(sp + 96);
    R(4) = R(31) + 26064;
    R(8) = gm_u32(sp + 100);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(27));
    BL(0x808063C0u, __register_global_object_8076D820);
    R(5) = R(29) + 1056;
    R(4) = R(29) + 1068;
    R(3) = R(29) + 1080;
    R(11) = gm_u32(R(29) + 1056);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1160);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1068);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1080);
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
    BL(0x8080641Cu, hle_fn_2_98E90);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8080642Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 26064;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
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
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8080648Cu, __register_global_object_8076D820);
    R(5) = R(29) + 1092;
    R(4) = R(29) + 1104;
    R(3) = R(29) + 1116;
    R(11) = gm_u32(R(29) + 1092);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1192);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1104);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1116);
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
    BL(0x808064E8u, hle_fn_2_98E80);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x808064F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 26064;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80806558u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80806630: not read further (by use): no calls */
static void jca_6630(GM_CTX) {
    R(3) = D_80357E5C;
}

/* 0x80806640: not read further (by use): no calls */
static void jca_6640(GM_CTX) {
    R(3) = D_80357E1C;
}

/* 0x80806650: not read further (by use): no calls */
static void jca_6650(GM_CTX) {
    R(3) = D_80357DDC;
}

/* 0x80806940: the profile's build (JR_CLOWN_B): new daJrClownB_c, its constructor inlined (the vtable 0x8095EAE0) */
static void jcb_build(GM_CTX) {
    I2_FN(0x80806940u);
    R(3) = 3560;
    BL(0x80806954u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80806960u, hle_fn_2_991C0);
    }
}

/* 0x80806970: daJrClownB_c::daJrClownB_c (by use: the build's constructor, the vtable 0x8095EAE0) */
static void jcb_ctor(GM_CTX) {
    I2_FN(0x80806970u);
    NV_R(31, R(3));
    BL(0x80806988u, fn_800A2D20);
    R(3) = R(31);
    R(4) = JCB_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
}

/* 0x808069B0: daJrClownB_c::dtor (vtable 0x8095EAE0 + 0x48) */
static void jcb_dtor(GM_CTX) {
    I2_FN(0x808069B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808069DCu, fn_800A2F40);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808069ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80806A10: not read further (by use): calls fn_800A3430, IsCourseClear__6dWmLibFii, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, fn_8007FB80, entry__9dBg_ctr_cFv ..; fields + 96, + 172, + 176, + 180, + 840, + 911, + 1872, + 1876 */
static void jcb_6a10(GM_CTX) {
    I2_FN(0x80806A10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, R(3));
    NV_R(28, JCB_RO_7708);
    BL(0x80806A34u, fn_800A3430);
    NV_R(29, 0);
    R(3) = 3;
    R(4) = 37;
    BL(0x80806A44u, hle_IsCourseClear__6dWmLibFii);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 5;
        R(4) = 37;
        BL(0x80806A58u, hle_IsCourseClear__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) skip_7 = 1;
    }
    if (!skip_7) {
        NV_R(29, 1);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, 1);
    }
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(4) = R(29);
    R(12) = gm_u32(R(12) + 864);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 868);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(6, R(27) + AC_POS_Y);
    LFS(0, R(28) + 8);
    NV_R(29, JCB_DATA_E9D0);
    LFS(3, R(27) + AC_POS_X);
    R(3) = R(27);
    FS(4, F(6) - F(0));
    LFS(2, R(28) + 12);
    LFS(7, R(27) + AC_POS_X);
    LFS(8, R(29) + 4);
    FS(2, F(3) + F(2));
    LFS(5, R(27) + AC_POS_Z);
    LFS(1, R(27) + AC_POS_Y);
    LFS(0, R(28) + 16);
    STFS(R(27) + 1872, 7);
    FS(0, F(1) + F(0));
    STFS(R(27) + 1876, 6);
    STFS(R(27) + 1880, 5);
    STFS(R(27) + 3408, 4);
    STFS(R(27) + AC_POS_X, 2);
    STFS(R(27) + AC_POS_Y, 0);
    STFS(R(27) + AC_SCALE_X, 8);
    STFS(R(27) + AC_SCALE_Y, 8);
    STFS(R(27) + AC_SCALE_Z, 8);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806B18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27);
    NV_R(30, JCB_DATA_EA98);
    STFS(R(30) + 8, 1);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806B38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(30) + 12, 1);
    R(4) = R(27);
    R(5) = R(30);
    R(3) = R(27) + 328;
    BL(0x80806B4Cu, hle_ActivePhysics_InitWithStruct);
    NV_R(30, 1);
    gm_set_u8(R(27) + 486, (uint8_t)R(30));
    R(3) = R(27) + 328;
    BL(0x80806B5Cu, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(28) + 24);
    R(4) = R(27);
    R(9) = gm_u8(R(27) + 911);
    R(3) = R(27) + 1620;
    FS(3, F(0) * F(1));
    LFS(1, R(28) + 20);
    R(5) = 0;
    R(6) = 0;
    FU(2) = FU(1);
    R(7) = 0;
    R(8) = 1;
    BL(0x80806BA0u, hle_fn_8007FB80);
    R(3) = R(27) + 1620;
    BL(0x80806BA8u, hle_entry__9dBg_ctr_cFv);
    NV_R(31, 0);
    gm_set_u32(R(27) + 3412, R(31));
    R(3) = R(27);
    gm_set_u32(R(27) + 3416, R(31));
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(27) + 3424, R(31));
    R(3) = R(27);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(27) + 3428, R(31));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(27) + 3420, R(0));
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(27) + 3436, R(31));
    R(3) = R(27);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(27) + 3432, R(0));
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806C28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(27) + 3444, R(31));
    R(4) = R(27);
    R(3) = R(27) + 492;
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(5) = R(27) + 3424;
    R(0) = gm_u32(sp + 28);
    R(6) = R(27) + 3412;
    R(7) = R(27) + 3436;
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(27) + 3440, R(0));
    BL(0x80806C58u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u8(R(27) + 840);
    R(3) = D_8042C1A0;
    LFS(10, R(28) + 28);
    R(3) = gm_u8(R(3) + R(0));
    R(0) = -1;
    LFS(3, R(29) + 36);
    R(11) = sp + 64;
    LFS(0, R(29) + 44);
    R(4) = (int8_t)R(3);
    R(3) = (int16_t)ld16(base, (R(29) + 20));
    FS(5, F(10) * F(3));
    LFS(4, R(27) + 1872);
    FS(0, F(10) * F(0));
    R(4) = ((int32_t)R(4) * (int32_t)R(3));
    LFS(2, R(29) + 40);
    FS(9, F(4) - F(5));
    FS(3, F(10) * F(2));
    LFS(1, R(28) + 20);
    FS(8, F(4) + F(5));
    FS(7, F(4) - F(3));
    LFS(13, R(27) + 1872);
    FS(6, F(4) + F(3));
    LFS(2, R(29) + 48);
    FS(5, F(4) - F(0));
    LFS(12, R(27) + 1876);
    FS(4, F(4) + F(0));
    LFS(11, R(27) + 1880);
    FS(3, F(10) * F(2));
    LFS(2, R(27) + 1876);
    R(6) = (int16_t)ld16(base, (R(29) + 22));
    R(3) = 1;
    FS(2, F(2) + F(3));
    R(5) = (int16_t)ld16(base, (R(29) + 30));
    LFS(0, R(28) + 32);
    STFS(R(27) + 1896, 13);
    STFS(R(27) + 1900, 12);
    STFS(R(27) + 1904, 11);
    STFS(R(27) + 3480, 9);
    STFS(R(27) + 3476, 8);
    STFS(R(27) + 3488, 7);
    STFS(R(27) + 3484, 6);
    STFS(R(27) + 3496, 5);
    STFS(R(27) + 3492, 4);
    STFS(R(27) + 3472, 2);
    gm_set_u32(R(27) + 3452, R(6));
    gm_set_u32(R(27) + 3456, R(5));
    gm_set_u32(R(27) + 3460, R(31));
    gm_set_u32(R(27) + 1864, R(31));
    st16(base, (R(27) + 3448), R(4));
    gm_set_u32(R(27) + 3468, R(31));
    gm_set_u32(R(27) + 3464, R(31));
    gm_set_u32(R(27) + 3500, R(31));
    gm_set_u32(R(27) + 3504, R(31));
    gm_set_u32(R(27) + 3508, R(31));
    gm_set_u32(R(27) + 3512, R(31));
    gm_set_u32(R(27) + 3404, R(31));
    gm_set_u32(R(27) + 3516, R(31));
    STFS(R(27) + 3528, 1);
    STFS(R(27) + 3524, 1);
    STFS(R(27) + 3520, 1);
    STFS(R(27) + 3548, 0);
    gm_set_u32(R(27) + 3532, R(30));
    gm_set_u32(R(27) + 3536, R(0));
    gm_set_u32(R(27) + 3540, R(31));
    gm_set_u8(R(27) + 3544, (uint8_t)R(30));
}

/* 0x80806D80: not read further (by use): calls fn_800A3060, fn_800A5460, calc__9dBg_ctr_cFv; fields + 96, + 840, + 916, + 3404, + 3460, + 3512, + 3516, + 3540 */
static void jcb_6d80(GM_CTX) {
    I2_FN(0x80806D80u);
    NV_R(31, JCB_BSS_9438);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 3404);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 3404, R(0));
    R(3) = R(3) + 3376;
    BL(0x80806DB4u, fn_800A3060);
    R(3) = gm_u32(R(30) + 3460);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 3460, R(0));
    }
    R(3) = gm_u32(R(30) + 3512);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 3512, R(0));
    }
    R(3) = gm_u32(R(30) + 3516);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 3516, R(0));
    }
    R(3) = gm_u32(R(30) + 3540);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 3540, R(0));
    } else {
        if (CR_BIT(ctx, 2)) {
            R(0) = -1;
            gm_set_u32(R(30) + 3536, R(0));
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806E28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806E3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80806E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 348;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80806E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80930000u;
            R(3) = R(30);
            LFS(1, F_0_6);
            BL(0x80806E84u, fn_800A5460);
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x80806E9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(3) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80806EB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(30) + 3548);
            R(3) = R(30);
            BL(0x80806EC4u, fn_800A5460);
        }
    }
    R(3) = R(30) + 1620;
    BL(0x80806ECCu, hle_calc__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806EE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 28;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80806EF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80806F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 92;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80806F24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            NV_R(31, gm_u8(R(30) + 840));
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x80806F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u8(R(3) + 840, (uint8_t)R(31));
        }
    }
}

/* 0x80806F60: daJrClownB_c::draw (vtable 0x8095EAE0 + 0x2C) */
static void jcb_draw(GM_CTX) {
    I2_FN(0x80806F60u);
    BL(0x80806F70u, fn_800A3D00);
    R(3) = 1;
}

/* 0x80806F90: daJrClownB_c::doDelete (vtable 0x8095EAE0 + 0x14) */
static void jcb_doDelete(GM_CTX) {
    I2_FN(0x80806F90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80806FA8u, fn_800A3C80);
    R(3) = R(31) + 1620;
    BL(0x80806FB0u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80806FD0: not read further (by use): calls fn_80170980, jcb_7990, tanf_802BE4A0; fields + 172 */
static void jcb_6fd0(GM_CTX) {
    I2_FN(0x80806FD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    LFS(0, F_0_771C);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(4) + 172);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    R(5) = JCB_DATA_E9D0;
    LFS(0, R(5) + 80);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(3, R(4) + 176);
    R(5) = 0x80930000u;
    LFS(0, R(3) + 176);
    LFS(1, R(3) + 172);
    R(3) = sp + 8;
    LFS(2, R(4) + 172);
    FS(3, F(3) - F(0));
    LFS(0, F_0_771C);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    BL(0x80807060u, hle_fn_80170980);
    R(3) = R(31);
    BL(0x80807068u, hle_fn_2_9A1E0);
    BL(0x8080706Cu, tanf_802BE4A0);
    FU(31) = FU(1);
    R(3) = R(31);
    BL(0x80807078u, hle_fn_2_9A1E0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    BL(0x80807080u, tanf_802BE4A0);
    LFS(0, sp + 12);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x808070C0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, jcb_7d70, fn_2_A3C40_808113F0; fields + 172, + 176, + 180 */
static void jcb_70c0(GM_CTX) {
    I2_FN(0x808070C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(31, F_3_40282e38);
    R(4) = 0;
    NV_R(29, 0);
    NV_R(28, R(3));
    R(3) = 299;
    BL(0x80807100u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(30, R(3));
    NV_R(31, sp + 8);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(30);
        BL(0x80807118u, hle_fn_2_9A5C0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(30);
            R(3) = 299;
            BL(0x8080712Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
            NV_R(30, R(3));
            continue;
        }
        R(0) = gm_u32(R(30) + 1848);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x80807148u, hle_fn_2_A3C40);
            if (CMPS(R(3), 0) != 0) {
                LFS(3, R(30) + 176);
                LFS(2, R(28) + AC_POS_Y);
                LFS(1, R(30) + 172);
                FS(3, F(3) - F(2));
                LFS(0, R(28) + AC_POS_X);
                LFS(2, R(30) + 180);
                FS(1, F(1) - F(0));
                STFS(sp + 12, 3);
                LFS(0, R(28) + AC_POS_Z);
                STFS(sp + 8, 1);
                FS(0, F(2) - F(0));
                { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
                STFS(sp + 16, 0);
                { double a_ = frsp(F(1) * F(1)), b_ = frsp(ctx->ps1[1] * ctx->ps1[1]); F(1) = a_; ctx->ps1[1] = b_; }
                { double a_ = frsp(F(0) * F(0) + F(1)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0] + ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                { double a_ = frsp(F(0) + ctx->ps1[1]), b_ = frsp(ctx->ps1[1]); F(0) = a_; ctx->ps1[0] = b_; }
                cr_fcmp(ctx, 0, F(0), F(31));
                if (CR_BIT(ctx, 0)) {
                    NV_R(29, R(30));
                    FU(31) = FU(0);
                }
            }
        }
        R(4) = R(30);
        R(3) = 299;
        BL(0x808071ACu, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(30, R(3));
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = R(29);
}

/* 0x808071F0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, jcb_7d70, fn_2_A3C40_808113F0 */
static void jcb_71f0(GM_CTX) {
    I2_FN(0x808071F0u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 299;
    BL(0x80807214u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80807228u, hle_fn_2_9A5C0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(31);
            R(3) = 299;
            BL(0x8080723Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
            NV_R(31, R(3));
            continue;
        }
        R(3) = R(31);
        BL(0x8080724Cu, hle_fn_2_A3C40);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        R(4) = R(31);
        R(3) = 299;
        BL(0x80807268u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(31, R(3));
    }
    R(3) = 0;
}

/* 0x80807290: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, jcb_7350 */
static void jcb_7290(GM_CTX) {
    I2_FN(0x80807290u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 299;
    BL(0x808072B4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        LFS(0, R(31) + 180);
        R(3) = R(31);
        LFS(1, R(31) + 176);
        LFS(2, R(31) + 172);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x808072E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, sp + 12);
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(31) + 232;
        FS(0, F(0) - F(1));
        STFS(sp + 12, 0);
        BL(0x80807304u, hle_fn_2_99BA0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        R(4) = R(31);
        R(3) = 299;
        BL(0x80807320u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(31, R(3));
    }
    R(3) = 0;
}

/* 0x80807350: not read further (by use): no calls; fields + 172, + 176, + 232, + 236, + 240 */
static void jcb_7350(GM_CTX) {
    GM_FN(0x80807350u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(7) = JCB_DATA_E9D0;
    LFS(1, R(5) + 4);
    LFS(2, R(3) + AC_SPEED_Y);
    R(6) = 0x80930000u;
    LFS(0, R(7) + 116);
    FS(5, F(2) - F(1));
    LFS(4, R(3) + AC_SPEED_Z);
    LFS(3, R(5) + 8);
    LFS(2, R(3) + AC_SPEED_X);
    LFS(1, R(5) + 0);
    FS(6, F(5) * F(0));
    LFS(0, F_0_771C);
    FS(3, F(4) - F(3));
    FS(1, F(2) - F(1));
    STFS(sp + 12, 5);
    cr_fcmp(ctx, 0, F(6), F(0));
    STFS(sp + 8, 1);
    STFS(sp + 16, 3);
    if (CR_BIT(ctx, 1)) {
        FU(6) = FU(0);
    }
    R(5) = 0x80930000u;
    R(6) = JCB_DATA_E9D0;
    LFS(3, R(3) + 176);
    LFS(2, R(6) + 108);
    LFS(1, sp + 12);
    LFS(0, R(6) + 116);
    FS(2, F(3) + F(2));
    LFS(4, F_0_771C);
    FS(0, F(1) * F(0));
    FS(6, F(2) + F(6));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(0);
    }
    LFS(3, R(3) + 176);
    R(6) = JCB_DATA_E9D0;
    LFS(2, sp + 8);
    LFS(0, R(6) + 104);
    R(5) = 0x80930000u;
    LFS(1, R(6) + 116);
    FS(3, F(3) + F(0));
    LFS(0, F_0_771C);
    FS(5, F(2) * F(1));
    FS(7, F(3) + F(4));
    cr_fcmp(ctx, 0, F(5), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(5) = FU(0);
    }
    R(6) = 0x80930000u;
    R(7) = JCB_DATA_E9D0;
    R(5) = 0x80930000u;
    LFS(1, R(7) + 112);
    LFS(0, F_0_5_7734);
    LFS(2, R(3) + 172);
    FS(3, F(1) * F(0));
    LFS(1, sp + 8);
    LFS(0, R(7) + 116);
    LFS(4, F_0_771C);
    FS(2, F(2) - F(3));
    FS(0, F(1) * F(0));
    FS(5, F(2) + F(5));
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(0);
    }
    R(5) = 0x80930000u;
    R(6) = JCB_DATA_E9D0;
    LFS(0, R(4) + 4);
    LFS(3, R(6) + 112);
    LFS(2, F_0_5_7734);
    cr_fcmp(ctx, 0, F(6), F(0));
    LFS(1, R(3) + 172);
    FS(2, F(3) * F(2));
    FS(1, F(1) + F(2));
    FS(1, F(1) + F(4));
    if (CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(0), F(7));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(4) + 0);
            cr_fcmp(ctx, 0, F(5), F(0));
            if (CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 0)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x808074C0: not read further (by use): calls jcb_7290; fields + 96, + 3504 */
static void jcb_74c0(GM_CTX) {
    I2_FN(0x808074C0u);
    NV_R(30, R(3));
    BL(0x808074DCu, hle_fn_2_99AE0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x808074F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80807508u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x80350000u);
        R(4) = R(31) + 31348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80807520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x80807544u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = R(31) + 31348;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80807558u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = JCB_DATA_E9D0;
        R(0) = gm_u32(R(3) + 120);
        gm_set_u32(R(30) + 3504, R(0));
        return;
    }
    R(3) = gm_u32(R(30) + 3504);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 3504, R(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x80807590u; ppc_call_indirect(ctx, base, ctx->ctr); }
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808075A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80357A74;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808075B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x808075DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_803578F4;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x808075F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80807610: not read further (by use): no calls; fields + 172, + 3476, + 3480 */
static void jcb_7610(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 3480);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 3476);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80807640: not read further (by use): no calls; fields + 172, + 3484, + 3488 */
static void jcb_7640(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 3488);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 3484);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80807670: not read further (by use): calls jcb_70c0, rndInt__8dGameComFUl, jcb_6fd0; fields + 96, + 176, + 3548 */
static void jcb_7670(GM_CTX) {
    I2_FN(0x80807670u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x80807690u, hle_fn_2_99910);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x808076B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808076CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0x43300000u;
        R(3) = JCB_DATA_E9D0;
        R(5) = 0x80930000u;
        R(4) = gm_u32(R(3) + 188);
        R(3) = 0x80930000u;
        gm_set_u32(sp + 8, R(0));
        R(4) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = (R(5) + 30528); FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(4));
        LFS(1, R(29) + 3548);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 24, R(0));
        FS(2, F(0) - F(3));
        LFS(0, R(3) + 30520);
        FS(1, F(1) * F(2));
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 20);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(3));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(1) = FU(0);
        }
        FU(0) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        NV_R(30, gm_u32(sp + 36));
    } else {
        R(3) = JCB_DATA_E9D0;
        NV_R(30, gm_u32(R(3) + 184));
    }
    R(3) = 100;
    BL(0x80807760u, rndInt__8dGameComFUl_800B2EE0);
    if (CMPU(R(3), R(30)) < 0) {
        R(3) = R(29);
        R(4) = R(31);
        BL(0x80807774u, hle_fn_2_99820);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(29) + AC_POS_Y);
            R(3) = 0x80930000u;
            LFS(1, R(31) + 176);
            LFS(0, F_0_771C);
            FS(1, F(2) - F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = 2;
                return;
            }
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x808077D0: not read further (by use): no calls; fields + 176, + 1876 */
static void jcb_77d0(GM_CTX) {
    R(4) = 0x80930000u;
    LFS(1, R(3) + 1876);
    LFS(0, F_56);
    LFS(2, R(3) + AC_POS_Y);
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80807800: not read further (by use): calls fn_80170980, tanf_802BE4A0; fields + 172, + 176, + 1896, + 1900 */
static void jcb_7800(GM_CTX) {
    I2_FN(0x80807800u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCB_RO_7708);
    LFS(3, R(3) + 1900);
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + 1896);
    LFS(1, R(3) + AC_POS_X);
    FS(3, F(3) - F(0));
    LFS(0, R(31) + 20);
    R(3) = sp + 8;
    FS(1, F(2) - F(1));
    STFS(sp + 12, 3);
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    BL(0x80807850u, hle_fn_80170980);
    LFS(1, R(31) + 68);
    BL(0x80807858u, tanf_802BE4A0);
    FU(31) = FU(1);
    LFS(1, R(31) + 72);
    BL(0x80807864u, tanf_802BE4A0);
    LFS(0, sp + 12);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    LFS(1, sp + 12);
    LFS(0, R(31) + 20);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 2;
        return;
    }
    R(3) = 0;
}

/* 0x808078C0: not read further (by use): calls jcb_7610; fields + 96 */
static void jcb_78c0(GM_CTX) {
    I2_FN(0x808078C0u);
    NV_R(31, R(3));
    BL(0x808078D8u, hle_fn_2_99E60);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JCB_SID_ESCAPEMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x808078FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80807920: not read further (by use): no calls; fields + 96, + 1528 */
static void jcb_7920(GM_CTX) {
    I2_FN(0x80807920u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080793Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807950u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = JCB_DATA_E9D0;
        R(3) = gm_u32(R(3) + 164);
    } else {
        R(3) = JCB_DATA_E9D0;
        R(3) = gm_u32(R(3) + 160);
    }
}

/* 0x80807990: not read further (by use): no calls; fields + 96, + 1528 */
static void jcb_7990(GM_CTX) {
    I2_FN(0x80807990u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x808079ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808079C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = JCB_DATA_E9D0;
        LFS(1, R(3) + 180);
    } else {
        R(3) = JCB_DATA_E9D0;
        LFS(1, R(3) + 176);
    }
}

/* 0x80807A00: not read further (by use): no calls; fields + 96, + 916, + 3512 */
static void jcb_7a00(GM_CTX) {
    I2_FN(0x80807A00u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3512);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = JCB_SID_THRUST;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80807A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 948);
        ctx->ctr = R(12);
        { ctx->lr = 0x80807A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(3) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80807A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = JCB_DATA_E9D0;
            R(0) = gm_u32(R(3) + 172);
            gm_set_u32(R(31) + 3512, R(0));
        } else {
            R(3) = JCB_DATA_E9D0;
            R(0) = gm_u32(R(3) + 168);
            gm_set_u32(R(31) + 3512, R(0));
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80807AA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80807AC0: not read further (by use): calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, setCurrentFrame__Q23m3d6fanm_cFf, setUpdateRate__Q23m3d6banm_cFf */
static void jcb_7ac0(GM_CTX) {
    I2_FN(0x80807AC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80960000u;
    NV_R(31, R(4));
    R(4) = R(5) - 5444;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80807AECu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1512, R(3));
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1516;
    R(7) = 1;
    BL(0x80807B0Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 20, R(3));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 30528); FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 1516;
    gm_set_u32(sp + 16, R(0));
    R(4) = 0;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80807B38u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80930000u;
    R(3) = R(30) + 1516;
    LFS(1, F_0_771C);
    R(4) = 0;
    BL(0x80807B4Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    if (CMPS(R(31), 0) == 0) {
        NV_R(31, 1);
    }
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 28, R(3));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 30528); FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 1564;
    gm_set_u32(sp + 24, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80807B80u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80930000u;
    R(3) = R(30) + 1564;
    LFS(1, F_0_771C);
    BL(0x80807B90u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80807BB0: not read further (by use): calls rndInt__8dGameComFUl; fields + 96, + 1528, + 3548 */
static void jcb_7bb0(GM_CTX) {
    I2_FN(0x80807BB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCB_RO_7708);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807BE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807BF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 2;
        BL(0x80807C04u, rndInt__8dGameComFUl_800B2EE0);
        LFS(2, R(31) + 44);
        R(0) = 0x43300000u;
        LFS(0, R(30) + 3548);
        LFS(1, R(31) + 80);
        FS(0, F(2) - F(0));
        gm_set_u32(sp + 12, R(3));
        { uint32_t ea_ = (R(31) + 88); FU(4) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        FS(2, F(0) / F(2));
        LFS(0, R(31) + 76);
        { uint32_t ea_ = sp + 8; FU(3) = ld64(base, ea_); }
        FS(1, F(1) * F(2));
        FS(2, F(3) - F(4));
        FS(0, F(0) + F(1));
        FS(0, F(0) - F(2));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 20);
    } else {
        R(3) = 3;
        BL(0x80807C58u, rndInt__8dGameComFUl_800B2EE0);
        { uint32_t a_ = R(3); R(3) = 0xFu - a_; ctx->xer_ca = 0xFu >= a_; }
    }
}

/* 0x80807C80: not read further (by use): no calls; fields + 96, + 1528, + 3548 */
static void jcb_7c80(GM_CTX) {
    I2_FN(0x80807C80u);
    NV_R(31, JCB_RO_7708);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(30) + 3548);
        { uint32_t ea_ = (R(31) + 104); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = (R(31) + 96); FU(0) = ld64(base, ea_); }
        F(1) = F(1) * F(2);
        F(1) = F(0) + F(1);
        F(1) = frsp(F(1));
    } else {
        LFS(1, R(31) + 32);
    }
}

/* 0x80807D10: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi */
static void jcb_7d10(GM_CTX) {
    I2_FN(0x80807D10u);
    R(5) = 0x80430000u;
    R(3) = 1;
    R(0) = R(4) & 0xFFu;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(5) = gm_u8(R(5) - 25432);
    R(0) = R(5) & R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(4);
        BL(0x80807D40u, hle_getPlayer__9daPyMng_cFi);
        R(4) = 79;
        BL(0x80807D48u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80807D70: not read further (by use): calls jcb_7d10, getPlayer__9daPyMng_cFi */
static void jcb_7d70(GM_CTX) {
    I2_FN(0x80807D70u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80930000u;
    R(5) = 0x80930000u;
    LFS(31, F_16384);
    LFS(30, F_0_771C);
    NV_R(31, sp + 8);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28);
        R(4) = R(30);
        BL(0x80807DC8u, hle_fn_2_9A560);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x80807DD8u, hle_getPlayer__9daPyMng_cFi);
            LFS(3, R(3) + 176);
            LFS(2, R(29) + 176);
            LFS(1, R(3) + 172);
            LFS(0, R(29) + 172);
            FS(2, F(3) - F(2));
            STFS(sp + 16, 30);
            FS(0, F(1) - F(0));
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
            { double a_ = frsp(F(0) * F(0)), b_ = frsp(ctx->ps1[0] * ctx->ps1[0]); F(0) = a_; ctx->ps1[0] = b_; }
            { double a_ = frsp(F(30) * F(30) + F(0)), b_ = frsp(ctx->ps1[30] * ctx->ps1[30] + ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
            { double a_ = frsp(F(1) + ctx->ps1[0]), b_ = frsp(ctx->ps1[0]); F(1) = a_; ctx->ps1[1] = b_; }
            cr_fcmp(ctx, 0, F(1), F(31));
            if (CR_BIT(ctx, 0)) {
                R(3) = 1;
                return;
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80807E60: not read further (by use): no calls; fields + 96, + 1528, + 3548 */
static void jcb_7e60(GM_CTX) {
    I2_FN(0x80807E60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = JCB_DATA_E9D0;
        R(3) = gm_u32(R(3) + 136);
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807EC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807ED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = JCB_DATA_E9D0;
        R(3) = gm_u32(R(3) + 140);
        return;
    }
    R(3) = 0x80930000u;
    R(4) = 0x43300000u;
    LFS(1, F_0_5_7734);
    LFS(0, R(31) + 3548);
    R(3) = JCB_DATA_E9D0;
    R(5) = 0x80930000u;
    R(6) = gm_u32(R(3) + 144);
    FS(0, F(1) - F(0));
    R(0) = gm_u32(R(3) + 148);
    R(3) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 16, R(4));
    R(0) = R(0) - R(6);
    { uint32_t ea_ = (R(5) + 30528); FU(3) = ld64(base, ea_); }
    FS(1, F(0) / F(1));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(3));
    gm_set_u32(sp + 8, R(4));
    FS(0, F(0) - F(3));
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(0, F(1) * F(0));
    FS(0, F(2) + F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(3) = gm_u32(sp + 28);
}

/* 0x80807F80: not read further (by use): no calls; fields + 3516 */
static void jcb_7f80(GM_CTX) {
    R(3) = gm_u32(R(3) + 3516);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) & ~R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80807FA0: not read further (by use): no calls; fields + 3548 */
static void jcb_7fa0(GM_CTX) {
    R(4) = 0x80930000u;
    R(5) = JCB_DATA_E9D0;
    LFS(2, R(3) + 3548);
    LFS(1, R(5) + 192);
    LFS(0, F_0_771C);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    STFS(R(3) + 3548, 1);
}

/* 0x80807FD0: not read further (by use): calls fn_4_30A20_80B4D470; fields + 96, + 3448 */
static void jcb_7fd0(GM_CTX) {
    I2_FN(0x80807FD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x80807FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x80808000u, hle_fn_4_30A20);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80357E9C;
    ctx->ctr = R(12);
    { ctx->lr = 0x8080801Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0x43300000u;
    R(3) = D_8042C1A0;
    R(5) = 0x80930000u;
    R(4) = gm_u8(R(3) + R(31));
    R(3) = JCB_DATA_E9D0;
    gm_set_u32(sp + 8, R(0));
    R(6) = (int8_t)R(4);
    R(0) = (int16_t)ld16(base, (R(3) + 20));
    R(4) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    R(0) = ((int32_t)R(6) * (int32_t)R(0));
    { uint32_t ea_ = (R(5) + 30528); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(0, R(3) + 16);
    FS(1, F(1) - F(2));
    st16(base, (R(30) + 3448), R(0));
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80808090: not read further (by use): no calls */
static void jcb_8090(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = JCB_DATA_E9D0;
    LFS(1, F_16);
    LFS(0, R(4) + 4);
    FS(1, F(1) * F(0));
}

/* 0x808080B0: not read further (by use): no calls; fields + 96 */
static void jcb_80b0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808080C0: not read further (by use): no calls; fields + 96, + 1528, + 3548 */
static void jcb_80c0(GM_CTX) {
    I2_FN(0x808080C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x808080E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808080F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = JCB_DATA_E9D0;
        LFS(1, R(3) + 64);
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = JCB_DATA_E9D0;
        LFS(1, R(3) + 68);
        return;
    }
    R(3) = 0x80930000u;
    LFS(2, R(31) + 3548);
    R(4) = JCB_DATA_E9D0;
    LFS(1, F_0_5_7734);
    LFS(0, R(4) + 76);
    FS(2, F(2) / F(1));
    LFS(1, R(4) + 72);
    FS(0, F(0) - F(1));
    FS(0, F(2) * F(0));
    FS(1, F(1) + F(0));
}

/* 0x80808190: probably a sound at a position (startSound / holdSound); calls sqrt__Q23EGG7Math_f_Ff, fn_800A4740, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul; fields + 96, + 232, + 236, + 240 (by use) */
static void jcb_playSound_8190(GM_CTX) {
    I2_FN(0x80808190u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 860);
    ctx->ctr = R(12);
    { ctx->lr = 0x808081C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 0);
    R(3) = R(29);
    FS(0, F(0) / F(1));
    STFS(R(29) + AC_SPEED_X, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 860);
    ctx->ctr = R(12);
    { ctx->lr = 0x808081E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + 4);
    LFS(0, R(30) + 0);
    FS(1, F(2) / F(1));
    STFS(R(29) + AC_SPEED_Y, 1);
    FS(1, F(0) * F(0));
    FS(0, F(2) * F(2));
    FS(1, F(1) + F(0));
    BL(0x80808208u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808220u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080823Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808258u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 892);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808280u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x80808288u, fn_800A4740);
    R(3) = 0x80930000u;
    LFS(1, R(29) + AC_SPEED_X);
    LFS(0, F_5);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(29) + AC_POS_X;
        BL(0x808082B0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 1258;
        R(6) = 0;
        BL(0x808082C4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = 0x80930000u;
    LFS(0, F_2_5);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(2, R(29) + AC_SPEED_X);
        R(3) = JCB_DATA_E9D0;
        LFS(1, R(29) + AC_SPEED_Y);
        R(0) = gm_u32(R(3) + 196);
        LFS(0, R(29) + AC_SPEED_Z);
        gm_set_u32(R(29) + 3516, R(0));
        STFS(R(29) + 3520, 2);
        STFS(R(29) + 3524, 1);
        STFS(R(29) + 3528, 0);
    }
    R(0) = 1;
    gm_set_u8(R(29) + 3368, (uint8_t)R(0));
}

/* 0x80808330: not read further (by use): no calls; fields + 96 */
static void jcb_8330(GM_CTX) {
    R(5) = JCB_DATA_E9D0;
    R(0) = (int16_t)ld16(base, (R(5) + 32));
    R(4) = JCB_SID_MOVE;
    gm_set_u32(R(3) + 3460, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80808360: not read further (by use): no calls */
static void jcb_8360(GM_CTX) {
    R(0) = 180;
    gm_set_u32(R(3) + 3536, R(4));
    gm_set_u32(R(3) + 3540, R(0));
}

/* 0x80808370: not read further (by use): calls fn_800A55C0; fields + 258 */
static void jcb_8370(GM_CTX) {
    I2_FN(0x80808370u);
    NV_R(31, R(3));
    BL(0x80808388u, fn_800A55C0);
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x808083B0: a tail call to fn_800A5610 (no StateID or vtable here refers to it) (by use) */
static void jcb_thunk_83b0(GM_CTX) {
    fn_800A5610(ctx, base); return;
}

/* 0x808083C0: not read further (by use): calls fn_8016F130, fn_8007FCE0, fn_8007FD10, fn_800A5620; fields + 172, + 176, + 180, + 260 */
static void jcb_83c0(GM_CTX) {
    I2_FN(0x808083C0u);
    gptr sp = gm_frame_sp;
    R(5) = JCB_DATA_E9D0;
    R(0) = (int16_t)ld16(base, (R(5) + 88));
    R(4) = sp + 32;
    NV_R(31, R(3));
    LFS(0, R(5) + 96);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    STFS(R(3) + 1908, 0);
    R(3) = R(3) + 124;
    BL(0x808083F8u, hle_fn_8016F130);
    LFS(1, sp + 32);
    R(3) = R(31) + 1620;
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 40);
    FS(1, F(1) - F(0));
    LFS(0, R(31) + AC_POS_Z);
    LFS(2, sp + 36);
    FS(3, F(3) - F(0));
    LFS(0, R(31) + AC_POS_Y);
    STFS(sp + 8, 1);
    FS(0, F(2) - F(0));
    STFS(sp + 16, 3);
    STFS(sp + 12, 0);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(sp + 28, 3);
    BL(0x8080843Cu, hle_fn_8007FCE0);
    LFS(1, sp + 24);
    R(3) = R(31) + 1620;
    BL(0x80808448u, hle_fn_8007FD10);
    R(3) = R(31);
    BL(0x80808450u, fn_800A5620);
}

/* 0x80808470: probably an animation bound (bind / bindAnim); calls fn_800A5670, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c ..; fields + 96, + 172, + 176, + 1876 (by use) */
static void jcb_setAnim_8470(GM_CTX) {
    I2_FN(0x80808470u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(27, R(3));
    NV_R(29, JCB_DATA_E990);
    NV_R(30, JCB_RO_7708);
    BL(0x8080849Cu, fn_800A5670);
    R(3) = R(27) + 1344;
    R(4) = R(29) + 308;
    BL(0x808084A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1412;
    R(4) = R(27) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x808084C0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 20);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1412;
    BL(0x808084D0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 32);
    R(3) = R(27) + 1412;
    BL(0x808084DCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(27) + AC_POS_Y);
    R(3) = R(29) + 316;
    LFS(2, R(27) + AC_POS_X);
    R(5) = sp + 32;
    LFS(0, R(30) + 120);
    R(4) = 0;
    STFS(sp + 32, 2);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x8080850Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, 0x80430000u);
    R(3) = sp + 24;
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(27) + AC_POS_X;
    BL(0x80808520u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 24;
    R(4) = 1439;
    R(6) = 0;
    BL(0x80808534u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    NV_R(28, gm_u32(R(31) - 25252));
    R(3) = sp + 16;
    R(4) = R(27) + AC_POS_X;
    BL(0x80808544u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 16;
    R(4) = 1440;
    R(6) = 0;
    BL(0x80808558u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(4) = R(29) + 64;
    R(3) = R(27);
    LFS(1, R(4) + 92);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 20);
    R(11) = sp + 80;
    LFS(0, R(27) + 1876);
    STFS(R(27) + AC_SPEED_Y, 1);
    STFS(R(27) + 1900, 0);
}

/* 0x808085A0: (empty; no StateID or vtable here refers to it) (by use) */
static void jcb_noop_85a0(GM_CTX) {
    return;
}

/* 0x808085B0: not read further (by use): calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, SmoothRotation__FPsss, fn_8015F470, fn_8016F130, fn_8007FCE0, fn_8007FD10 ..; fields + 96, + 172, + 176, + 180, + 1348, + 1900 */
static void jcb_85b0(GM_CTX) {
    I2_FN(0x808085B0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x808085E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x808085FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808634u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080865Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    BL(0x80808668u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    NV_R(31, JCB_DATA_E9D0);
    R(3) = R(29) + AC_ANGLE_Z;
    R(5) = (int16_t)ld16(base, (R(31) + 90));
    R(4) = 0;
    BL(0x80808684u, hle_SmoothRotation__FPsss);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 872);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = (int16_t)R(3);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(3));
    R(4) = 0x80930000u;
    LFS(2, R(31) + 100);
    gm_set_u32(sp + 48, R(0));
    R(3) = R(29) + 1908;
    { uint32_t ea_ = (R(4) + 30528); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x808086C8u, hle_fn_8015F470);
    R(3) = R(29) + 124;
    R(4) = sp + 32;
    BL(0x808086D4u, hle_fn_8016F130);
    LFS(1, sp + 32);
    R(3) = R(29) + 1620;
    LFS(0, R(29) + AC_POS_X);
    LFS(3, sp + 40);
    FS(1, F(1) - F(0));
    LFS(0, R(29) + AC_POS_Z);
    LFS(2, sp + 36);
    FS(3, F(3) - F(0));
    LFS(0, R(29) + AC_POS_Y);
    STFS(sp + 8, 1);
    FS(0, F(2) - F(0));
    STFS(sp + 16, 3);
    STFS(sp + 12, 0);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(sp + 28, 3);
    BL(0x80808718u, hle_fn_8007FCE0);
    LFS(1, sp + 24);
    R(3) = R(29) + 1620;
    BL(0x80808724u, hle_fn_8007FD10);
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(29) + 1900);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80930000u;
        FS(1, F(0) - F(1));
        LFS(0, F_0_0078125);
        R(3) = R(29);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        FS(1, F(1) * F(0));
        LFS(0, R(31) + 84);
        R(12) = gm_u32(R(12) + 736);
        FS(1, F(1) * F(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x80808760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = 0x80930000u;
        LFS(0, F_1900);
        R(3) = R(29);
        STFS(R(29) + AC_POS_Z, 0);
        R(4) = JCB_SID_MOVE;
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080878Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x808087A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x808087B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x808087BCu, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x808087C4u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x808087CCu, hle_doSpriteMovement);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x808087E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x808087F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(29) + AC_ACCEL_Y;
    BL(0x80808804u, hle_fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808818u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080882Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(29);
    R(4) = (int16_t)R(0);
    BL(0x8080883Cu, fn_800A4480);
}

/* 0x80808860: not read further (by use): no calls */
static void jcb_8860(GM_CTX) {
    R(3) = JCB_DATA_E9D0;
    LFS(0, R(3) + 8);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
}

/* 0x80808880: not read further (by use): no calls */
static void jcb_8880(GM_CTX) {
    R(3) = JCB_DATA_E9D0;
    LFS(1, R(3) + 12);
}

/* 0x80808890: not read further (by use): calls fn_800A4D70; fields + 96, + 1528, + 3344, + 3548 */
static void jcb_8890(GM_CTX) {
    I2_FN(0x80808890u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x808088B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808088CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x808088ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808908u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x80808910u, fn_800A4D70);
    NV_R(31, gm_u32(R(30) + 3344));
    if (CMPS(R(31), 0) >= 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808930u; ppc_call_indirect(ctx, base, ctx->ctr); }
        gm_set_u32(R(3) + 1956, R(31));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808948u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080895Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(0, R(30) + 3548);
        LFS(1, F_0_5_7734);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + 3548, 1);
        }
    }
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x808089A0: (empty; no StateID or vtable here refers to it) (by use) */
static void jcb_noop_89a0(GM_CTX) {
    return;
}

/* 0x808089B0: not read further (by use): calls fn_800A4E90, HandleXSpeed, HandleYSpeed, doSpriteMovement, fn_8015F470, fn_800A4480 ..; fields + 96, + 172, + 176, + 232, + 236, + 840, + 1348, + 1860 */
static void jcb_89b0(GM_CTX) {
    I2_FN(0x808089B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, JCB_RO_7708);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x808089F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808A24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(28) + AC_POS_Y);
    LFS(0, R(28) + 1876);
    cr_fcmp(ctx, 0, F(1), F(0));
    int skip_9 = 0;
    if (!CR_BIT(ctx, 0)) {
        LFS(1, R(28) + AC_SPEED_Y);
        LFS(0, R(30) + 132);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) skip_9 = 1;
    }
    if (!skip_9) {
        R(0) = 1;
        gm_set_u8(R(28) + 3379, (uint8_t)R(0));
    }
    LFS(1, R(28) + AC_POS_X);
    LFS(0, R(28) + 3488);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u8(R(28) + 840, (uint8_t)R(0));
    } else {
        LFS(0, R(28) + 3484);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            gm_set_u8(R(28) + 840, (uint8_t)R(0));
        }
    }
    R(0) = gm_u8(R(28) + 840);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 1;
        gm_set_u8(R(28) + 3377, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(28) + 3378, (uint8_t)R(0));
    }
    R(4) = (int16_t)ld16(base, (R(28) + 1860));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(28);
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(30) + 56); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    LFS(2, R(30) + 136);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(3, R(28) + AC_SPEED_X);
    FS(0, F(0) - F(1));
    FS(1, F(3) * F(2));
    FS(0, F(0) * F(2));
    STFS(R(28) + AC_SPEED_X, 1);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(28) + 1860), R(0));
    BL(0x80808B2Cu, fn_800A4E90);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808B40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808B54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x80808B5Cu, hle_HandleXSpeed);
    R(3) = R(28);
    BL(0x80808B64u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x80808B6Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808B80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808B98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(28) + AC_ACCEL_Y;
    BL(0x80808BA4u, hle_fn_8015F470);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(28) + AC_ACCEL_F;
    BL(0x80808BDCu, hle_fn_8015F470);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(28);
    R(4) = (int16_t)R(0);
    BL(0x80808C14u, fn_800A4480);
    R(3) = R(28) + 492;
    BL(0x80808C1Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(28) + AC_SPEED_Y);
        LFS(0, R(30) + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(28) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x80808C44u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(28) + AC_SPEED_Y);
        LFS(0, R(30) + 20);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(28) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x80808C6Cu, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(28);
    BL(0x80808C74u, hle_fn_2_99D10);
    R(3) = R(28);
    BL(0x80808C7Cu, hle_fn_2_9A110);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        BL(0x80808C8Cu, hle_fn_2_99A40);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 212);
            R(4) = JCB_SID_ALIGNMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80808CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80808CE0: daJrClownB_c::initializeState_AlignMove (its StateID's, sinit) */
static void jcb_initializeState_AlignMove(GM_CTX) {
    I2_FN(0x80808CE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808D04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808D68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = JCB_DATA_E9D0;
        R(0) = gm_u32(R(3) + 172);
        gm_set_u32(R(31) + 3512, R(0));
    } else {
        R(3) = JCB_DATA_E9D0;
        R(0) = gm_u32(R(3) + 168);
        gm_set_u32(R(31) + 3512, R(0));
    }
    R(3) = R(31);
    BL(0x80808DB0u, hle_fn_2_9A170);
    R(0) = 1;
    st16(base, (R(31) + 1280), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80808DD0: daJrClownB_c::finalizeState_AlignMove (its StateID's, sinit) */
static void jcb_finalizeState_AlignMove(GM_CTX) {
    return;
}

/* 0x80808DE0: daJrClownB_c::executeState_AlignMove (its StateID's, sinit) */
static void jcb_executeState_AlignMove(GM_CTX) {
    I2_FN(0x80808DE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80808E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80808E48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x80808E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_10 = 0;
    int skip_16 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_10 = 1;
        }
        if (!skip_10) {
            skip_16 = 1;
        }
    }
    if (!skip_16) {
        if (!skip_10) {
            R(3) = R(31);
            BL(0x80808EACu, hle_fn_2_99910);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(31) + 3500, R(3));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = JCB_SID_MOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x80808ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_16 = 1;
            }
            if (!skip_16) {
                R(4) = gm_u32(R(31) + 864);
                R(0) = R(4) + 1;
                gm_set_u32(R(31) + 864, R(0));
                R(3) = gm_u32(R(3) + 1848);
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80808EF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                NV_R(30, gm_u8(R(3) + 0));
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 732);
                NV_R(30, (int8_t)R(30));
                ctx->ctr = R(12);
                { ctx->lr = 0x80808F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u32(R(3) + 1956, R(30));
                skip_16 = 1;
            }
        }
        if (!skip_16) {
            R(0) = ld16(base, (R(31) + 1280));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_12 = 0;
            if (!CR_BIT(ctx, 2)) {
                skip_12 = 1;
            }
            if (!skip_12) {
                R(3) = R(31);
                BL(0x80808F30u, hle_fn_2_9A170);
                st16(base, (R(31) + 1280), R(3));
                R(3) = R(31);
                R(4) = gm_u32(R(31) + 3500);
                BL(0x80808F40u, hle_fn_2_99820);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_11 = 0;
                if (CR_BIT(ctx, 2)) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    R(3) = gm_u32(R(31) + 3500);
                    BL(0x80808F50u, hle_fn_2_A3C40);
                    if (CMPS(R(3), 0) == 0) {
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 732);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80808F6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = gm_u32(R(3) + 1528);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 12);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80808F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        if (CMPS(R(3), 0) != 0) {
                            R(12) = gm_u32(R(31) + FB_VTABLE);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 212);
                            R(4) = JCB_SID_THRUSTONNODMG;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80808FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_16 = 1;
                        }
                        if (!skip_16) {
                            R(3) = R(31);
                            BL(0x80808FB0u, hle_fn_2_9A250);
                            skip_16 = 1;
                        }
                    }
                }
                if (!skip_16) {
                    R(3) = R(31);
                    BL(0x80808FBCu, hle_fn_2_99910);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    gm_set_u32(R(31) + 3500, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        BL(0x80808FCCu, hle_fn_2_A3C40);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = gm_u32(R(31) + 3500);
                            R(3) = gm_u32(R(3) + 1848);
                            R(12) = gm_u32(R(3) + 96);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80808FECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(12) = gm_u32(R(31) + FB_VTABLE);
                            NV_R(30, gm_u8(R(3) + 0));
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 732);
                            NV_R(30, (int8_t)R(30));
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80809008u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            gm_set_u32(R(3) + 1956, R(30));
                            skip_12 = 1;
                        }
                    }
                    if (!skip_12) {
                        R(12) = gm_u32(R(31) + FB_VTABLE);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = JCB_SID_MOVE;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8080902Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_16 = 1;
                    }
                }
            }
            if (!skip_16) {
                R(4) = gm_u32(R(31) + 3500);
                R(3) = R(31);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                LFS(1, R(4) + 180);
                LFS(0, R(31) + AC_POS_Z);
                LFS(3, R(4) + 176);
                FS(4, F(1) - F(0));
                LFS(2, R(31) + AC_POS_Y);
                LFS(1, R(4) + 172);
                LFS(0, R(31) + AC_POS_X);
                FS(2, F(3) - F(2));
                R(12) = gm_u32(R(12) + 788);
                FS(0, F(1) - F(0));
                STFS(sp + 12, 2);
                STFS(sp + 8, 0);
                STFS(sp + 16, 4);
                ctx->ctr = R(12);
                { ctx->lr = 0x80809078u; ppc_call_indirect(ctx, base, ctx->ctr); }
                FU(31) = FU(1);
                R(3) = R(31);
                NV_R(29, -1);
                BL(0x80809088u, hle_fn_2_9A7D0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_13 = 0;
                if (CR_BIT(ctx, 2)) {
                    skip_13 = 1;
                }
                int skip_15 = 0;
                if (!skip_13) {
                    R(3) = 0x80930000u;
                    LFS(1, R(31) + 3520);
                    LFS(0, F_0_771C);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        NV_R(29, 0);
                        skip_15 = 1;
                    }
                    if (!skip_15) {
                        NV_R(29, 1);
                        skip_15 = 1;
                    }
                }
                if (!skip_15) {
                    R(3) = 0x80930000u;
                    LFS(1, sp + 8);
                    LFS(0, F_0_771C);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        FU(1) = FU(1) ^ 0x8000000000000000ull;
                    }
                    cr_fcmp(ctx, 0, F(1), F(31));
                    int skip_14 = 0;
                    if (!CR_BIT(ctx, 0)) {
                        skip_14 = 1;
                    }
                    if (!skip_14) {
                        LFS(0, R(31) + 3488);
                        LFS(1, R(31) + AC_POS_X);
                        cr_fcmp(ctx, 0, F(0), F(1));
                        if (!CR_BIT(ctx, 0)) {
                            skip_14 = 1;
                        }
                        if (!skip_14) {
                            LFS(0, R(31) + 3484);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 0)) {
                                skip_14 = 1;
                            }
                            if (!skip_14) {
                                R(3) = 0x80930000u;
                                LFS(1, sp + 8);
                                LFS(0, F_0_771C);
                                cr_fcmp(ctx, 0, F(1), F(0));
                                if (CR_BIT(ctx, 0)) {
                                    NV_R(29, 0);
                                    skip_15 = 1;
                                }
                                if (!skip_15) {
                                    NV_R(29, 1);
                                    skip_15 = 1;
                                }
                            }
                        }
                    }
                    if (!skip_15) {
                        R(3) = 0x80930000u;
                        LFS(1, sp + 8);
                        LFS(0, F_0_771C);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 1)) {
                            FU(1) = FU(1) ^ 0x8000000000000000ull;
                        }
                        R(3) = JCB_DATA_E9D0;
                        LFS(0, R(3) + 80);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            R(3) = 0x80930000u;
                            LFS(1, sp + 8);
                            LFS(0, F_0_771C);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 0)) {
                                NV_R(29, 1);
                            } else {
                                NV_R(29, 0);
                            }
                        }
                    }
                }
                if (CMPS(R(29), 1) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 3377, (uint8_t)R(0));
                } else {
                    if (CMPS(R(29), 0) == 0) {
                        R(0) = 1;
                        gm_set_u8(R(31) + 3378, (uint8_t)R(0));
                    }
                }
                R(3) = 0x80930000u;
                LFS(1, sp + 12);
                LFS(0, F_0_771C);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 3;
                } else {
                    R(0) = 2;
                }
                if (CMPS(R(0), 3) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 3380, (uint8_t)R(0));
                } else {
                    R(0) = 1;
                    gm_set_u8(R(31) + 3379, (uint8_t)R(0));
                }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 928);
                ctx->ctr = R(12);
                { ctx->lr = 0x808091DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 864, R(0));
                }
            }
        }
    }
    R(3) = R(31);
    BL(0x808091F4u, fn_800A4E90);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080921Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80809224u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8080922Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80809234u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809248u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(31) + AC_ACCEL_Y;
    BL(0x8080926Cu, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809280u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809298u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(31) + AC_ACCEL_F;
    BL(0x808092A4u, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x808092B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x808092C0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x808092ECu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80809318u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31);
    BL(0x80809320u, hle_fn_2_99D10);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80809344u, fn_800A4480);
    R(3) = R(31);
    BL(0x8080934Cu, hle_fn_2_9A110);
}

/* 0x80809370: daJrClownB_c::initializeState_EscapeMove (its StateID's, sinit) */
static void jcb_initializeState_EscapeMove(GM_CTX) {
    I2_FN(0x80809370u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809394u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808093A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x808093C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x808093E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808093ECu, hle_fn_2_99EC0);
    gm_set_u32(R(31) + 3532, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809404u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809418u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(31) + 3532, R(0));
    }
    R(3) = R(31);
    BL(0x80809430u, hle_fn_2_9A020);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        R(3) = JCB_DATA_E9D0;
        gm_set_u32(R(31) + 3532, R(0));
        R(0) = gm_u32(R(3) + 156);
        st16(base, (R(31) + 1280), R(0));
    } else {
        R(3) = R(31);
        BL(0x8080945Cu, hle_fn_2_9A6B0);
        st16(base, (R(31) + 1280), R(3));
    }
    R(0) = gm_u8(R(31) + 3544);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 20;
        R(0) = 0;
        st16(base, (R(31) + 1280), R(3));
        gm_set_u8(R(31) + 3544, (uint8_t)R(0));
    }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x808094A0: daJrClownB_c::finalizeState_EscapeMove (its StateID's, sinit) */
static void jcb_finalizeState_EscapeMove(GM_CTX) {
    return;
}

/* 0x808094B0: daJrClownB_c::executeState_EscapeMove (its StateID's, sinit) */
static void jcb_executeState_EscapeMove(GM_CTX) {
    I2_FN(0x808094B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x808094E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x808094FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809534u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080955Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + AC_POS_X);
    LFS(0, R(31) + 1872);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
    } else {
        R(0) = 1;
    }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(31) + 3377, (uint8_t)R(0));
    } else {
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 3378, (uint8_t)R(0));
        }
    }
    R(0) = gm_u32(R(31) + 3532);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 3379, (uint8_t)R(0));
    } else {
        if (CMPS(R(0), 2) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 3380, (uint8_t)R(0));
        }
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_17 = 0;
    int skip_18 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_17 = 1;
        }
        if (!skip_17) {
            skip_18 = 1;
        }
    }
    if (!skip_18) {
        if (!skip_17) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) != 0) {
                skip_18 = 1;
            }
            if (!skip_18) {
                R(3) = R(31);
                BL(0x808095F4u, fn_800A4C10);
                if (CMPS(R(3), 0) == 0) {
                    skip_18 = 1;
                }
                if (!skip_18) {
                    R(3) = gm_u32(R(31) + 864);
                    R(4) = JCB_DATA_E9D0;
                    R(5) = 1;
                    R(4) = gm_u32(R(4) + 152);
                    R(0) = R(3) + 1;
                    gm_set_u8(R(31) + 3376, (uint8_t)R(5));
                    st16(base, (R(31) + 1280), R(4));
                    gm_set_u32(R(31) + 864, R(0));
                    skip_18 = 1;
                }
            }
        }
        if (!skip_18) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 928);
            ctx->ctr = R(12);
            { ctx->lr = 0x80809638u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u32(R(31) + 864, R(0));
            }
        }
    }
    R(3) = R(31);
    BL(0x80809650u, fn_800A4E90);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809664u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809678u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80809680u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80809688u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80809690u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x808096A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x808096BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(31) + AC_ACCEL_Y;
    BL(0x808096C8u, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x808096DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x808096F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(31) + AC_ACCEL_F;
    BL(0x80809700u, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809714u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    BL(0x8080971Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80809748u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80809774u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31);
    BL(0x8080977Cu, hle_fn_2_99D10);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809790u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x808097A0u, fn_800A4480);
    R(3) = R(31);
    BL(0x808097A8u, hle_fn_2_99E90);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1928);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = JCB_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x808097D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80809800: daJrClownB_c::initializeState_Thrust (its StateID's, sinit) */
static void jcb_initializeState_Thrust(GM_CTX) {
    I2_FN(0x80809800u);
    NV_R(31, JCB_RO_7708);
    NV_R(30, R(3));
    LFS(0, R(31) + 20);
    STFS(R(3) + AC_ACCEL_F, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809838u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080984Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080986Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809888u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(30) + 3500);
    LFS(0, R(30) + AC_POS_X);
    LFS(1, R(3) + 172);
    STFS(R(30) + 1896, 1);
    FS(2, F(1) - F(0));
    LFS(0, R(31) + 20);
    LFS(1, R(3) + 176);
    STFS(R(30) + 1900, 1);
    cr_fcmp(ctx, 0, F(2), F(0));
    LFS(0, R(3) + 180);
    STFS(R(30) + 1904, 0);
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(31) + 32);
    } else {
        LFS(1, R(31) + 132);
    }
    LFS(0, R(31) + 32);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
    } else {
        R(0) = 1;
    }
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 3500);
    R(3) = gm_u32(R(3) + 1848);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809900u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(30);
        R(4) = (int8_t)R(0);
        BL(0x80809910u, hle_fn_2_9ABB0);
    } else {
        R(3) = R(30);
        R(4) = -1;
        BL(0x80809920u, hle_fn_2_9ABB0);
    }
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80809940: daJrClownB_c::finalizeState_Thrust (its StateID's, sinit) */
static void jcb_finalizeState_Thrust(GM_CTX) {
    return;
}

/* 0x80809950: daJrClownB_c::executeState_Thrust (its StateID's, sinit) */
static void jcb_executeState_Thrust(GM_CTX) {
    I2_FN(0x80809950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80809988u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080999Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808099B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808099D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x808099FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 1896);
    R(3) = 0x80930000u;
    LFS(0, R(31) + AC_POS_X);
    LFS(2, R(31) + 1904);
    FS(4, F(1) - F(0));
    LFS(1, R(31) + AC_POS_Z);
    LFS(0, F_0_771C);
    FS(3, F(2) - F(1));
    LFS(2, R(31) + 1900);
    LFS(1, R(31) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(4), F(0));
    STFS(sp + 8, 4);
    FS(0, F(2) - F(1));
    STFS(sp + 16, 3);
    STFS(sp + 12, 0);
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
    } else {
        R(0) = 0;
    }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(31) + 3377, (uint8_t)R(0));
    } else {
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 3378, (uint8_t)R(0));
        }
    }
    R(3) = R(31);
    BL(0x80809A78u, hle_fn_2_9A050);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 3379, (uint8_t)R(0));
    } else {
        if (CMPS(R(3), 2) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 3380, (uint8_t)R(0));
        }
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_19 = 0;
    int skip_20 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_19 = 1;
        }
        if (!skip_19) {
            skip_20 = 1;
        }
    }
    if (!skip_20) {
        if (!skip_19) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x80809AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(3) + 1528);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x80809ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(0) = 1;
                gm_set_u8(R(31) + 3376, (uint8_t)R(0));
            }
            R(3) = gm_u32(R(31) + 864);
            R(4) = JCB_DATA_E9D0;
            R(4) = gm_u32(R(4) + 128);
            R(0) = R(3) + 1;
            st16(base, (R(31) + 1280), R(4));
            gm_set_u32(R(31) + 864, R(0));
            skip_20 = 1;
        }
        if (!skip_20) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                BL(0x80809B20u, hle_fn_2_9AB80);
            }
        }
    }
    R(3) = R(31);
    BL(0x80809B28u, fn_800A4E90);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809B50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80809B58u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80809B60u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80809B68u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(31) + AC_ACCEL_Y;
    BL(0x80809BA0u, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(31) + AC_ACCEL_F;
    BL(0x80809BD8u, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809C00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x80809C10u, fn_800A4480);
    R(3) = R(31) + 492;
    BL(0x80809C18u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80809C44u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80809C70u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31);
    BL(0x80809C78u, hle_fn_2_99D10);
    R(3) = R(31);
    BL(0x80809C80u, hle_fn_2_9A110);
}

/* 0x80809CB0: daJrClownB_c::initializeState_ThrustOnNoDmg (its StateID's, sinit) */
static void jcb_initializeState_ThrustOnNoDmg(GM_CTX) {
    I2_FN(0x80809CB0u);
    NV_R(31, JCB_RO_7708);
    NV_R(30, R(3));
    LFS(0, R(31) + 20);
    STFS(R(3) + AC_ACCEL_F, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u32(R(30) + 3500);
    LFS(0, R(30) + AC_POS_X);
    LFS(1, R(3) + 172);
    STFS(R(30) + 1896, 1);
    FS(2, F(1) - F(0));
    LFS(0, R(31) + 20);
    LFS(1, R(3) + 176);
    STFS(R(30) + 1900, 1);
    cr_fcmp(ctx, 0, F(2), F(0));
    LFS(0, R(3) + 180);
    STFS(R(30) + 1904, 0);
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(31) + 32);
    } else {
        LFS(1, R(31) + 132);
    }
    LFS(0, R(31) + 32);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
    } else {
        R(0) = 1;
    }
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 3500);
    R(3) = gm_u32(R(3) + 1848);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(30);
        R(4) = (int8_t)R(0);
        BL(0x80809DC0u, hle_fn_2_9ABB0);
    } else {
        R(3) = R(30);
        R(4) = -1;
        BL(0x80809DD0u, hle_fn_2_9ABB0);
    }
    R(0) = 1;
    R(3) = JCB_DATA_E9D0;
    gm_set_u32(R(30) + 864, R(0));
    R(0) = gm_u32(R(3) + 132);
    st16(base, (R(30) + 1280), R(0));
}

/* 0x80809E00: daJrClownB_c::finalizeState_ThrustOnNoDmg (its StateID's, sinit) */
static void jcb_finalizeState_ThrustOnNoDmg(GM_CTX) {
    return;
}

/* 0x80809E10: daJrClownB_c::executeState_ThrustOnNoDmg (its StateID's, sinit) */
static void jcb_executeState_ThrustOnNoDmg(GM_CTX) {
    I2_FN(0x80809E10u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80809E48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809E5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809E94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x80809EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(29) + 1896);
    R(3) = 0x80930000u;
    LFS(0, R(29) + AC_POS_X);
    LFS(2, R(29) + 1904);
    FS(4, F(1) - F(0));
    LFS(1, R(29) + AC_POS_Z);
    LFS(0, F_0_771C);
    FS(3, F(2) - F(1));
    LFS(2, R(29) + 1900);
    LFS(1, R(29) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(4), F(0));
    STFS(sp + 8, 4);
    FS(0, F(2) - F(1));
    STFS(sp + 16, 3);
    STFS(sp + 12, 0);
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
    } else {
        R(0) = 0;
    }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u8(R(29) + 840, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(29) + 3377, (uint8_t)R(0));
    } else {
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(29) + 3378, (uint8_t)R(0));
        }
    }
    R(3) = R(29);
    BL(0x80809F38u, hle_fn_2_9A050);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(29) + 3379, (uint8_t)R(0));
    } else {
        if (CMPS(R(3), 2) == 0) {
            R(0) = 1;
            gm_set_u8(R(29) + 3380, (uint8_t)R(0));
        }
    }
    R(0) = ld16(base, (R(29) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x80809F70u, hle_fn_2_9AB80);
    }
    R(3) = R(29);
    BL(0x80809F78u, fn_800A4E90);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809FA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80809FA8u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80809FB0u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80809FB8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809FCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x80809FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(29) + AC_ACCEL_Y;
    BL(0x80809FF0u, hle_fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 856);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A004u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 852);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A01Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(29) + AC_ACCEL_F;
    BL(0x8080A028u, hle_fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A03Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A050u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(29);
    R(4) = (int16_t)R(0);
    BL(0x8080A060u, fn_800A4480);
    R(3) = R(29) + 492;
    BL(0x8080A068u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x8080A094u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, F_0_771C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x8080A0C0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(29);
    BL(0x8080A0C8u, hle_fn_2_99D10);
    R(3) = R(29);
    BL(0x8080A0D0u, hle_fn_2_9A110);
}

/* 0x8080A100: not read further (by use): no calls; fields + 96, + 172, + 1860, + 1872 */
static void jcb_a100(GM_CTX) {
    I2_FN(0x8080A100u);
    R(4) = 2;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 888);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A12Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 912);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A140u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80930000u;
    R(3) = JCB_DATA_E9D0;
    LFS(0, F_0_771C);
    R(4) = (int16_t)ld16(base, (R(3) + 22));
    NV_R(31, 0);
    R(0) = (int16_t)ld16(base, (R(3) + 30));
    R(3) = R(30);
    STFS(R(30) + AC_ACCEL_F, 0);
    STFS(R(30) + AC_ACCEL_Y, 0);
    st16(base, (R(30) + 1860), R(31));
    STFS(R(30) + AC_SPEED_Y, 0);
    gm_set_u32(R(30) + 3452, R(4));
    gm_set_u32(R(30) + 3456, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 948);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A188u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(4) = JCB_BSS_C740;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A1A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_POS_X);
    R(0) = 1;
    LFS(0, R(30) + 1872);
    gm_set_u32(R(30) + 864, R(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        NV_R(31, R(0));
    }
    gm_set_u8(R(30) + 840, (uint8_t)R(31));
}

/* 0x8080A1E0: a tail call to fn_800A5B50 (no StateID or vtable here refers to it) (by use) */
static void jcb_thunk_a1e0(GM_CTX) {
    fn_800A5B50(ctx, base); return;
}

/* 0x8080A1F0: not read further (by use): calls fn_80166280, checkFootEnm__5dBc_cFv, checkHead__5dBc_cFUl, checkWall__5dBc_cFPf, doSpriteMovement, cvtSndObjctPos__6dAudioFRC7mVec3_c ..; fields + 0, + 96, + 232, + 258, + 840, + 864, + 3448, + 3452 */
static void jcb_a1f0(GM_CTX) {
    I2_FN(0x8080A1F0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, JCB_RO_7708);
    NV_R(30, R(3));
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    gm_set_u32(sp + 24, R(0));
    R(12) = gm_u32(R(12) + 28);
    gm_set_u32(sp + 32, R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A23Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1468;
    R(4) = 0;
    BL(0x8080A248u, hle_fn_80166280);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A25Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A270u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    BL(0x8080A278u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x8080A284u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x8080A290u, checkWall__5dBc_cFPf_8006FA40);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = ld16(base, (R(30) + 3448));
            R(3) = R(30);
            R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
            R(0) = (int16_t)R(0);
            R(0) = R(4) + R(0);
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
            BL(0x8080A370u, hle_doSpriteMovement);
            R(3) = 0x80430000u;
            NV_R(29, gm_u32(R(30) + 0));
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(3) = sp + 16;
            R(4) = R(30) + AC_POS_X;
            BL(0x8080A388u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = R(29);
            R(6) = sp + 16;
            R(4) = 1452;
            R(7) = 0;
            BL(0x8080A3A0u, fn_80198660);
            R(4) = gm_u32(R(30) + 3452);
            R(3) = JCB_DATA_E9D0;
            R(0) = (int16_t)ld16(base, (R(3) + 28));
            if (CMPS(R(4), R(0)) == 0) {
                R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
                if (CMPS(R(0), -24576) < 0) {
                    return;
                }
                if (CMPS(R(0), 24576) > 0) {
                    return;
                }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 948);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080A3E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 96);
                R(4) = JCB_BSS_C780;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080A3F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(30) + 840);
                R(4) = D_8042C1A0;
                R(3) = gm_u32(R(30) + 864);
                R(4) = gm_u8(R(4) + R(0));
                R(0) = R(3) + 1;
                gm_set_u32(R(30) + 864, R(0));
                R(0) = (int8_t)R(4);
                R(0) = rotl32(R(0), 11) & 0xFFFFF800u;
                st16(base, (R(30) + 3448), R(0));
                return;
            }
            R(0) = R(4) - 1;
            gm_set_u32(R(30) + 3452, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = ld16(base, (R(30) + 3448));
            R(3) = R(30);
            R(4) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
            R(0) = (int16_t)R(0);
            R(0) = R(4) + R(0);
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
            BL(0x8080A44Cu, hle_doSpriteMovement);
            R(3) = 0x80430000u;
            NV_R(28, gm_u32(R(30) + 0));
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(3) = sp + 8;
            R(4) = R(30) + AC_POS_X;
            BL(0x8080A464u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = R(28);
            R(6) = sp + 8;
            R(4) = 1452;
            R(7) = 0;
            BL(0x8080A47Cu, fn_80198660);
            R(0) = (int16_t)ld16(base, (R(30) + 3448));
            { uint32_t ea_ = (R(31) + 56); FU(3) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            LFS(1, R(31) + 36);
            { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
            LFS(0, R(31) + 20);
            FS(2, F(2) - F(3));
            FS(1, F(2) * F(1));
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(1)); }
            R(0) = gm_u32(sp + 44);
            st16(base, (R(30) + 3448), R(0));
            R(3) = (int16_t)R(0);
            R(0) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(3));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                FU(1) = FU(1) ^ 0x8000000000000000ull;
            }
            LFS(3, R(31) + 144);
            cr_fcmp(ctx, 0, F(3), F(1));
            if (CR_BIT(ctx, 0)) {
                FU(3) = FU(1);
            }
            R(0) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = (R(31) + 56); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            LFS(0, R(31) + 20);
            FS(1, F(1) - F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(31) + 32);
            } else {
                LFS(0, R(31) + 132);
            }
            R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
            FS(0, F(0) * F(3));
            { uint32_t ea_ = (R(31) + 56); FU(1) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            FU(4) = fctiw_bits(F(0), 1);
            LFS(3, R(30) + AC_SPEED_X);
            { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(4)); }
            FS(31, F(0) - F(1));
            LFS(2, R(31) + 36);
            LFS(0, R(31) + 20);
            FS(1, F(3) * F(2));
            R(0) = gm_u32(sp + 44);
            cr_fcmp(ctx, 0, F(31), F(0));
            st16(base, (R(30) + 3448), R(0));
            STFS(R(30) + AC_SPEED_X, 1);
            if (!CR_BIT(ctx, 1)) {
                FU(31) = FU(31) ^ 0x8000000000000000ull;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 884);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080A574u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (int16_t)R(3);
            { uint32_t ea_ = (R(31) + 56); FU(1) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(1));
            cr_fcmp(ctx, 0, F(31), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            LFS(1, R(30) + AC_SPEED_X);
            LFS(0, R(31) + 20);
            R(0) = rotl32(R(0), 3) & 0x1u;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                FU(1) = FU(1) ^ 0x8000000000000000ull;
            }
            R(3) = JCB_DATA_E9D0;
            LFS(0, R(3) + 24);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            if (CMPS(R(0), 0) == 0) {
                return;
            }
            LFS(0, R(31) + 20);
            R(0) = 0;
            STFS(R(30) + AC_SPEED_X, 0);
            R(3) = R(30);
            st16(base, (R(30) + 3448), R(0));
            st16(base, (R(30) + AC_ANGLE_Y), R(0));
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 916);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080A5F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080A61Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080A62Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = JCB_BSS_C7C0;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080A644u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 732);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080A660u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(3) + 1604;
                BL(0x8080A668u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = JCB_SID_MOVE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8080A68Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 732);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8080A6A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 96);
                    R(4) = D_803578F4;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8080A6B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + AC_ANGLE_Y;
    R(4) = 0;
    R(5) = 4096;
    BL(0x8080A2C8u, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(30) + 3456);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 3456, R(0));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(4) = gm_u32(R(30) + 864);
    R(3) = R(30);
    R(0) = R(4) + 1;
    gm_set_u32(R(30) + 864, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A2F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) > 0) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A31Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80357AB4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80357F9C;
    ctx->ctr = R(12);
    { ctx->lr = 0x8080A350u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8080A6E0: not read further (by use): no calls */
static void jcb_a6e0(GM_CTX) {
    R(3) = 20;
}

/* 0x8080A6F0: not read further (by use): no calls */
static void jcb_a6f0(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_0_15);
}

/* 0x8080A700: not read further (by use): no calls */
static void jcb_a700(GM_CTX) {
    R(3) = 1;
}

/* 0x8080A710: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void jcb_sinit(GM_CTX) {
    I2_FN(0x8080A710u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 352;
    NV_R(24, JCB_RO_7708);
    R(3) = 0x80430000u;
    NV_R(26, JCB_DATA_E990);
    LFS(2, R(24) + 156);
    R(6) = R(26) + 16;
    LFS(1, R(24) + 160);
    LFS(0, R(24) + 164);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(27, JCB_BSS_9438);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_JCB_AE20;
    R(5) = R(27) + 0;
    STFS(sp + 296, 2);
    R(3) = 0;
    STFS(sp + 300, 1);
    STFS(sp + 304, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8080A784u, __register_global_object_8076D820);
    R(0) = gm_u8(R(27) + 528);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(27) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(26) + 64;
        LFS(1, R(24) + 168);
        LFS(0, R(24) + 68);
        R(0) = 1;
        STFS(R(3) + 176, 1);
        STFS(R(3) + 180, 0);
        gm_set_u8(R(27) + 528, (uint8_t)R(0));
    }
    R(5) = R(26) + 1288;
    R(4) = R(26) + 1300;
    R(3) = R(26) + 1312;
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(26) + 1288);
    R(12) = R(26) + 264;
    LFS(0, F_16);
    NV_R(24, R(26) + 1576);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(26) + 1300);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(26) + 1312);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(12) + 8, 0);
    STFS(R(12) + 12, 0);
    gm_set_u32(sp + 260, R(11));
    gm_set_u32(sp + 264, R(10));
    gm_set_u32(sp + 268, R(9));
    gm_set_u32(sp + 272, R(8));
    gm_set_u32(sp + 276, R(7));
    gm_set_u32(sp + 280, R(6));
    gm_set_u32(sp + 284, R(5));
    gm_set_u32(sp + 288, R(4));
    gm_set_u32(sp + 292, R(0));
    BL(0x8080A828u, hle_fn_2_9D780);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(27) + 28;
    BL(0x8080A838u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 28;
    NV_R(24, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(11) = gm_u32(sp + 292);
    NV_R(29, JCB_DATA_F0BC);
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    NV_R(30, 0x80810000u);
    R(8) = gm_u32(sp + 280);
    NV_R(28, JCB_DATA_F0F0);
    R(7) = gm_u32(sp + 260);
    R(4) = R(30) - 20832;
    R(6) = gm_u32(sp + 264);
    R(5) = R(27) + 16;
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 28, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8080A8ACu, __register_global_object_8076D820);
    R(5) = R(26) + 1324;
    R(4) = R(26) + 1336;
    R(3) = R(26) + 1348;
    R(11) = gm_u32(R(26) + 1324);
    R(10) = gm_u32(R(5) + 4);
    NV_R(31, R(26) + 1608);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(26) + 1336);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(26) + 1348);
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
    BL(0x8080A908u, hle_fn_2_9D770);
    NV_R(25, R(3));
    R(4) = R(31);
    R(3) = R(27) + 92;
    BL(0x8080A918u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 92;
    NV_R(24, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) - 20832;
    R(11) = gm_u32(sp + 256);
    R(5) = R(27) + 80;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 92, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8080A978u, __register_global_object_8076D820);
    R(5) = R(26) + 1360;
    R(4) = R(26) + 1372;
    R(3) = R(26) + 1384;
    R(11) = gm_u32(R(26) + 1360);
    R(10) = gm_u32(R(5) + 4);
    NV_R(31, R(26) + 1640);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(26) + 1372);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(26) + 1384);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 188, R(11));
    gm_set_u32(sp + 192, R(10));
    gm_set_u32(sp + 196, R(9));
    gm_set_u32(sp + 200, R(8));
    gm_set_u32(sp + 204, R(7));
    gm_set_u32(sp + 208, R(6));
    gm_set_u32(sp + 212, R(5));
    gm_set_u32(sp + 216, R(4));
    gm_set_u32(sp + 220, R(0));
    BL(0x8080A9D4u, hle_fn_2_9D760);
    NV_R(25, R(3));
    R(4) = R(31);
    R(3) = R(27) + 156;
    BL(0x8080A9E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 156;
    NV_R(24, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 20832;
    R(11) = gm_u32(sp + 220);
    R(5) = R(27) + 144;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 156, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8080AA44u, __register_global_object_8076D820);
    R(3) = R(26) + 1396;
    R(6) = R(26) + 1408;
    R(5) = R(26) + 1420;
    NV_R(24, gm_u32(R(26) + 1396));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 224;
    R(10) = gm_u32(R(26) + 1408);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1420);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(24));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x8080AAA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 224;
    NV_R(24, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80810000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 20928;
    R(10) = gm_u32(sp + 164);
    R(5) = R(27) + 208;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(27) + 224, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8080AB04u, __register_global_object_8076D820);
    R(3) = R(26) + 1432;
    R(6) = R(26) + 1444;
    R(5) = R(26) + 1456;
    NV_R(24, gm_u32(R(26) + 1432));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1704;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 288;
    R(10) = gm_u32(R(26) + 1444);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1456);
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
    BL(0x8080AB64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 288;
    NV_R(24, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 20928;
    R(11) = gm_u32(sp + 148);
    R(5) = R(27) + 272;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(27) + 288, R(28));
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8080ABC0u, __register_global_object_8076D820);
    R(5) = R(26) + 1468;
    R(4) = R(26) + 1480;
    R(3) = R(26) + 1492;
    R(11) = gm_u32(R(26) + 1468);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(26) + 1736);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(26) + 1480);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(26) + 1492);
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
    BL(0x8080AC1Cu, hle_fn_2_9D750);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = R(27) + 348;
    BL(0x8080AC2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 348;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(30) - 20832;
    R(11) = gm_u32(sp + 112);
    R(5) = R(27) + 336;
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
    gm_set_u32(R(27) + 348, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x8080AC8Cu, __register_global_object_8076D820);
    R(3) = R(26) + 1504;
    R(6) = R(26) + 1516;
    R(5) = R(26) + 1528;
    NV_R(25, gm_u32(R(26) + 1504));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1768;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 416;
    R(10) = gm_u32(R(26) + 1516);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1528);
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
    BL(0x8080ACECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 416;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 20928;
    R(11) = gm_u32(sp + 76);
    R(5) = R(27) + 400;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(27) + 416, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8080AD48u, __register_global_object_8076D820);
    R(3) = R(26) + 1540;
    R(6) = R(26) + 1552;
    R(5) = R(26) + 1564;
    NV_R(25, gm_u32(R(26) + 1540));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(26) + 1800;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 480;
    R(10) = gm_u32(R(26) + 1552);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(26) + 1564);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(25));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x8080ADA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 480;
    NV_R(25, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) - 20928;
    R(11) = gm_u32(sp + 40);
    R(5) = R(27) + 464;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(27) + 480, R(28));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8080AE04u, __register_global_object_8076D820);
    R(11) = sp + 352;
}

/* 0x8080AE20: not read further (by use): calls __destroy_arr */
static void jcb_ae20(GM_CTX) {
    R(3) = JCB_DATA_E9A0;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x8080AF00: not read further (by use): no calls */
static void jcb_af00(GM_CTX) {
    R(3) = D_80357E9C;
}

/* 0x8080AF10: not read further (by use): no calls */
static void jcb_af10(GM_CTX) {
    R(3) = D_80357E5C;
}

/* 0x8080AF20: not read further (by use): no calls */
static void jcb_af20(GM_CTX) {
    R(3) = D_80357E1C;
}

/* 0x8080AF30: not read further (by use): no calls */
static void jcb_af30(GM_CTX) {
    R(3) = D_80357DDC;
}

/* 0x8080B220: the profile's build (JR_CLOWN_C): new daJrClownC_c, its constructor inlined (the vtable 0x8095F1C8) */
static void jcc_build(GM_CTX) {
    I2_FN(0x8080B220u);
    R(3) = 3760;
    BL(0x8080B234u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8080B240u, hle_fn_2_9DAA0);
    }
}

/* 0x8080B250: daJrClownC_c::daJrClownC_c (by use: the build's constructor, the vtable 0x8095F1C8) */
static void jcc_ctor(GM_CTX) {
    I2_FN(0x8080B250u);
    NV_R(30, R(3));
    BL(0x8080B26Cu, fn_800A2D20);
    R(3) = JCC_VTABLE;
    NV_R(31, R(30) + 3480);
    R(4) = JCC_MEMBER_VT_F580;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(3) = R(31);
    gm_set_u32(R(30) + 3440, R(4));
    gm_set_u32(R(30) + 3444, R(30));
    BL(0x8080B294u, hle___ct__Q23EGG6EffectFv);
    R(3) = R(30);
    R(4) = JCC_DATA_FDD0;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x8080B2C0: a member (vtable 0x8095F580)'s destructor (this, flags; vtable 0x8095F580) (by use) */
static void jcc_mvtF580_dtor(GM_CTX) {
    I2_FN(0x8080B2C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8080B2E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8080B300: daJrClownC_c::dtor (vtable 0x8095F1C8 + 0x48) */
static void jcc_dtor(GM_CTX) {
    I2_FN(0x8080B300u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0xD98u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8080B338u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8080B344u, fn_800A2F40);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8080B354u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8080B370: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 ..; fields + 1348, + 1512 (by use) */
static void jcc_createModel_b370(GM_CTX) {
    I2_FN(0x8080B370u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, JCC_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8080B3B4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 48;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 72;
    R(3) = R(3) + 4;
    BL(0x8080B3CCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(31) + 72;
    BL(0x8080B3DCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 363;
    R(7) = 1;
    R(8) = 0;
    BL(0x8080B400u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x8080B408u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 3440;
    BL(0x8080B414u, hle_fn_8016A000);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 84;
    BL(0x8080B420u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(29));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x8080B444u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 44, R(30));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 44;
    R(6) = 1;
    BL(0x8080B45Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, 0x80930000u);
    R(3) = R(28) + 1348;
    LFS(1, F_0_788C);
    R(4) = R(28) + 1412;
    BL(0x8080B470u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 30860);
    R(3) = R(28) + 1412;
    BL(0x8080B47Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 92;
    BL(0x8080B488u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1512, R(3));
    R(4) = sp + 40;
    R(5) = sp + 36;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 36, R(3));
    R(3) = R(28) + 1516;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 40, R(29));
    BL(0x8080B4B0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1512);
    R(3) = R(28) + 1516;
    gm_set_u32(sp + 32, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 1;
    BL(0x8080B4D0u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1516;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B4E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 30860);
    R(3) = R(28) + 1516;
    R(4) = 0;
    BL(0x8080B4F8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(30) + 30860);
    R(3) = R(28) + 1516;
    R(4) = 0;
    BL(0x8080B508u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 100;
    BL(0x8080B514u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1468;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x8080B53Cu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B554u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1468;
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x8080B570u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    LFS(1, R(30) + 30860);
    R(3) = R(28) + 1468;
    R(4) = 0;
    BL(0x8080B580u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(1, R(30) + 30860);
    R(3) = R(28) + 1468;
    R(4) = 0;
    BL(0x8080B590u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + 1316;
    BL(0x8080B598u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8080B5C0: not read further (by use): calls fn_800A3430, fn_8007FB80, entry__9dBg_ctr_cFv, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, ActivePhysics_InitWithStruct, ActivePhysics_AddToList ..; fields + 96, + 172, + 176, + 180, + 258, + 911, + 3462 */
static void jcc_b5c0(GM_CTX) {
    I2_FN(0x8080B5C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, JCC_RO_77F0);
    NV_R(29, R(3));
    BL(0x8080B5E8u, fn_800A3430);
    R(4) = R(30) + 0;
    LFS(4, R(29) + AC_POS_X);
    LFS(1, R(30) + 160);
    R(3) = R(29);
    LFS(0, R(4) + 60);
    LFS(3, R(29) + AC_POS_Y);
    FS(0, F(1) * F(0));
    LFS(2, R(29) + AC_POS_Z);
    STFS(R(29) + 1872, 4);
    FS(1, F(4) - F(0));
    STFS(R(29) + 1876, 3);
    FS(0, F(4) + F(0));
    STFS(R(29) + 1880, 2);
    STFS(R(29) + 1896, 4);
    STFS(R(29) + 1900, 3);
    STFS(R(29) + 1904, 2);
    STFS(R(29) + 1916, 1);
    STFS(R(29) + 1912, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 164);
    R(4) = R(29);
    R(9) = gm_u8(R(29) + 911);
    R(3) = R(29) + 1620;
    FS(3, F(0) * F(1));
    LFS(1, R(30) + 156);
    R(5) = 0;
    R(6) = 0;
    FU(2) = FU(1);
    R(7) = 0;
    R(8) = 1;
    BL(0x8080B670u, hle_fn_8007FB80);
    R(3) = R(29) + 1620;
    BL(0x8080B678u, hle_entry__9dBg_ctr_cFv);
    NV_R(30, 0);
    gm_set_u32(R(29) + 3404, R(30));
    R(3) = R(29);
    gm_set_u32(R(29) + 3408, R(30));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(29) + 3416, R(30));
    R(3) = R(29);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(29) + 3420, R(30));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(29) + 3412, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B6C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(29) + 3428, R(30));
    R(3) = R(29);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(4) = rotl32(R(0), 12) & 0xFFFFF000u;
    R(0) = R(4) + 12288;
    gm_set_u32(R(29) + 3424, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B6FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(0) = fctiw_bits(F(1), 1);
    gm_set_u32(R(29) + 3436, R(30));
    R(4) = R(29);
    R(3) = R(29) + 492;
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(5) = R(29) + 3416;
    R(0) = gm_u32(sp + 28);
    R(6) = R(29) + 3404;
    R(7) = R(29) + 3428;
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(29) + 3432, R(0));
    BL(0x8080B72Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    NV_R(31, JCC_DATA_F134);
    STFS(R(31) + 8, 1);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 788);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(31) + 12, 1);
    R(4) = R(29);
    R(5) = R(31);
    R(3) = R(29) + 328;
    BL(0x8080B774u, hle_ActivePhysics_InitWithStruct);
    NV_R(31, 1);
    gm_set_u8(R(29) + 486, (uint8_t)R(31));
    R(3) = R(29) + 328;
    BL(0x8080B784u, hle_ActivePhysics_AddToList);
    R(5) = 60;
    R(0) = 40;
    gm_set_u32(R(29) + 3448, R(30));
    R(3) = R(29);
    R(4) = R(29) + AC_POS_X;
    gm_set_u32(R(29) + 3452, R(31));
    gm_set_u8(R(29) + 840, (uint8_t)R(31));
    st16(base, (R(29) + 3462), R(30));
    gm_set_u32(R(29) + 3464, R(5));
    gm_set_u32(R(29) + 3468, R(0));
    BL(0x8080B7B0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u32(R(29) + 3472, R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 880);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080B7C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    st16(base, (R(29) + AC_ANGLE_Y), R(3));
    R(3) = R(29);
    BL(0x8080B7D4u, hle_fn_2_9E5A0);
    gm_set_u32(R(29) + 3476, R(3));
    R(3) = 1;
}

/* 0x8080B800: not read further (by use): calls calc__9dBg_ctr_cFv; fields + 3448 */
static void jcc_b800(GM_CTX) {
    R(4) = gm_u32(R(3) + 3448);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3448, R(0));
    }
    R(3) = R(3) + 1620;
    hle_calc__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8080B820: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationX__4mMtxFPs, PSMTXConcat_801C0540, applyRotationZ__4mMtxFPs, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1908 (by use) */
static void jcc_calcModel_b820(GM_CTX) {
    I2_FN(0x8080B820u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8080B84Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(30) + AC_ANGLE_X));
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8080B860u, hle_applyRotationX__4mMtxFPs);
    NV_R(31, 0x80930000u);
    LFS(2, R(30) + 1908);
    LFS(1, F_0_788C);
    R(3) = sp + 72;
    FU(3) = FU(1);
    BL(0x8080B878u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 72;
    R(5) = R(3);
    BL(0x8080B888u, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Z));
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8080B89Cu, hle_applyRotationZ__4mMtxFPs);
    LFS(0, R(30) + 1908);
    R(3) = sp + 24;
    LFS(1, R(31) + 30860);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x8080B8B4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x8080B8C4u, PSMTXConcat_801C0540);
    R(0) = ld16(base, (R(30) + AC_ANGLE_Y));
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8080B8D8u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x8080B8E4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = JCC_RO_77F0;
    LFS(1, R(4) + 4);
    FU(2) = FU(1);
    FU(3) = FU(1);
    BL(0x8080B900u, hle_setScale__Q23m3d5mdl_cFfff);
}

/* 0x8080B920: daJrClownC_c::doDelete (vtable 0x8095F1C8 + 0x14) */
static void jcc_doDelete(GM_CTX) {
    I2_FN(0x8080B920u);
    R(3) = R(3) + 1620;
    BL(0x8080B934u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x8080B950: not read further (by use): calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi */
static void jcc_b950(GM_CTX) {
    I2_FN(0x8080B950u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80960000u;
    NV_R(31, R(4));
    R(4) = R(5) - 3708;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x8080B97Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1512, R(3));
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1516;
    R(7) = 1;
    BL(0x8080B99Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(31) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 20, R(3));
    R(4) = 0x80930000u;
    { uint32_t ea_ = (R(4) + 30872); FU(1) = ld64(base, ea_); }
    R(3) = R(30) + 1516;
    gm_set_u32(sp + 16, R(0));
    R(4) = 0;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x8080B9C8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80930000u;
    R(3) = R(30) + 1516;
    LFS(1, F_0_788C);
    R(4) = 0;
    BL(0x8080B9DCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x8080BA00: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void jcc_ba00(GM_CTX) {
    I2_FN(0x8080BA00u);
    R(3) = 304;
    R(4) = 0;
    NV_R(31, 0);
    BL(0x8080BA20u, hle_search__7fBase_cF6ActorsP7fBase_c);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = R(3);
        R(3) = 304;
        NV_R(31, R(31) + 1);
        BL(0x8080BA34u, hle_search__7fBase_cF6ActorsP7fBase_c);
    }
    R(3) = R(31);
}

/* 0x8080BA60: not read further (by use): calls jcc_ba00; fields + 96, + 1280, + 1528, + 3452, + 3476 */
static void jcc_ba60(GM_CTX) {
    I2_FN(0x8080BA60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BA84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BA98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 3476);
        if (CMPS(R(0), 0) > 0) {
            R(3) = 0;
            return;
        }
    }
    R(0) = ld16(base, (R(31) + 1280));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x8080BAC8u, hle_fn_2_9E250);
        R(0) = gm_u32(R(31) + 3452);
        if (CMPS(R(3), R(0)) < 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8080BB00: not read further (by use): calls __cvt_fp2unsigned, rndInt__8dGameComFUl; fields + 96, + 1528 */
static void jcc_bb00(GM_CTX) {
    I2_FN(0x8080BB00u);
    gptr sp = gm_frame_sp;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BB24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BB40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080BB5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        NV_R(31, JCC_RO_77F0);
        LFS(1, R(31) + 128);
        BL(0x8080BB80u, __cvt_fp2unsigned_802DCC4C);
        BL(0x8080BB84u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(3) = 0x80930000u;
        LFS(0, R(31) + 124);
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = (R(3) + 30880); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 20);
    } else {
        NV_R(31, JCC_RO_77F0);
        LFS(1, R(31) + 136);
        BL(0x8080BBC8u, __cvt_fp2unsigned_802DCC4C);
        BL(0x8080BBCCu, rndInt__8dGameComFUl_800B2EE0);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 28, R(3));
        R(3) = 0x80930000u;
        LFS(0, R(31) + 132);
        gm_set_u32(sp + 24, R(0));
        { uint32_t ea_ = (R(3) + 30880); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 36);
    }
}

/* 0x8080BC20: not read further (by use): calls fn_800A4930, jcc_ba00; fields + 3452, + 3476 */
static void jcc_bc20(GM_CTX) {
    I2_FN(0x8080BC20u);
    NV_R(31, R(3));
    BL(0x8080BC38u, fn_800A4930);
    R(3) = R(31);
    BL(0x8080BC40u, hle_fn_2_9E250);
    R(0) = gm_u32(R(31) + 3452);
    if (CMPS(R(3), R(0)) < 0) {
        R(3) = gm_u32(R(31) + 3476);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 3476, R(0));
        }
    }
}

/* 0x8080BC80: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_80170980; fields + 3480 */
static void jcc_bc80(GM_CTX) {
    I2_FN(0x8080BC80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    NV_R(26, R(3));
    R(5) = sp + 56;
    R(4) = 2;
    R(3) = R(3) + 1348;
    BL(0x8080BCA8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    NV_R(31, sp + 56);
    NV_R(30, sp + 20);
    NV_R(29, R(31));
    NV_R(27, 0);
    NV_R(28, R(31));
    for (;;) {
        LFS(0, R(31) + 0);
        R(3) = R(30);
        STFS(R(30) + 0, 0);
        LFS(1, R(31) + 16);
        STFS(R(30) + 4, 1);
        LFS(2, R(31) + 32);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        STFS(R(30) + 8, 2);
        BL(0x8080BCE8u, hle_fn_80170980);
        LFS(0, R(30) + 0);
        NV_R(27, R(27) + 1);
        STFS(R(29) + 0, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
        LFS(0, R(30) + 4);
        NV_R(31, R(31) + 4);
        STFS(R(28) + 16, 0);
        NV_R(29, R(29) + 4);
        LFS(0, R(30) + 8);
        NV_R(30, R(30) + 12);
        STFS(R(28) + 32, 0);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(26) + 3480);
    R(3) = R(26) + 3480;
    R(4) = sp + 56;
    R(12) = gm_u32(R(12) + 180);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BD34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 128;
}

/* 0x8080BD50: not read further (by use): no calls; fields + 96 */
static void jcc_bd50(GM_CTX) {
    I2_FN(0x8080BD50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BD74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080BD90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(3) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080BDA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = 3;
            return;
        }
    }
    R(3) = 2;
}

/* 0x8080BDD0: not read further (by use): no calls */
static void jcc_bdd0(GM_CTX) {
    R(3) = 0x80930000u;
    R(4) = JCC_RO_77F0;
    LFS(1, F_32_78A8);
    LFS(0, R(4) + 4);
    FS(1, F(1) * F(0));
}

/* 0x8080BDF0: not read further (by use): no calls; fields + 96 */
static void jcc_bdf0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8080BE00: not read further (by use): calls fn_800A4740; fields + 96 */
static void jcc_be00(GM_CTX) {
    I2_FN(0x8080BE00u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 860);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BE30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 0);
    R(3) = R(29);
    FS(0, F(0) / F(1));
    STFS(R(29) + AC_SPEED_X, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 860);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BE50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 4);
    R(3) = R(29);
    FS(0, F(0) / F(1));
    STFS(R(29) + AC_SPEED_Y, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BE70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080BE8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080BEA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 892);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080BED0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x8080BED8u, fn_800A4740);
    R(0) = 1;
    gm_set_u8(R(29) + 3368, (uint8_t)R(0));
}

/* 0x8080BF00: not read further (by use): no calls */
static void jcc_bf00(GM_CTX) {
    R(3) = 0x80930000u;
    LFS(1, F_1_78AC);
}

/* 0x8080BF10: not read further (by use): calls CalculateDistanceFromActorsNextPosToFurthestPlayer; fields + 96, + 172, + 840, + 1876, + 1896 */
static void jcc_bf10(GM_CTX) {
    I2_FN(0x8080BF10u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, JCC_RO_77F0);
    NV_R(30, R(3));
    BL(0x8080BF38u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(30) + AC_POS_X);
        LFS(1, R(3) + 172);
        LFS(0, R(31) + 156);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FU(1) = FU(1) ^ 0x8000000000000000ull;
        }
        R(4) = R(31) + 0;
        LFS(3, R(4) + 116);
        cr_fcmp(ctx, 0, F(3), F(1));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(3) + 172);
            STFS(R(30) + 1896, 0);
        } else {
            R(5) = gm_u8(R(30) + 840);
            R(4) = D_8042C1A0;
            R(0) = 0x43300000u;
            R(4) = gm_u8(R(4) + R(5));
            gm_set_u32(sp + 16, R(0));
            R(0) = (int8_t)R(4);
            { uint32_t ea_ = (R(31) + 168); FU(2) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFS(0, R(3) + 172);
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(1, F(1) * F(3));
            FS(0, F(0) + F(1));
            STFS(R(30) + 1896, 0);
        }
        R(3) = R(31) + 0;
        LFS(1, R(30) + 1876);
        LFS(0, R(3) + 64);
        FS(0, F(1) + F(0));
        STFS(R(30) + 1900, 0);
    }
    LFS(2, R(30) + 1896);
    LFS(1, R(30) + AC_POS_X);
    LFS(0, R(31) + 156);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(1, R(31) + 188);
    } else {
        LFS(1, R(31) + 192);
    }
    LFS(0, R(31) + 188);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0);
    } else {
        NV_R(31, 1);
    }
    gm_set_u8(R(30) + 840, (uint8_t)R(31));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C024u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u8(R(3) + 840, (uint8_t)R(31));
}

/* 0x8080C040: not read further (by use): calls fn_80168230, createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 96 */
static void jcc_c040(GM_CTX) {
    I2_FN(0x8080C040u);
    gptr sp = gm_frame_sp;
    R(4) = 3;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x8080C064u, hle_fn_80168230);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(4) = R(31);
    R(6) = sp + 8;
    R(3) = 304;
    R(7) = 0;
    R(8) = 0;
    BL(0x8080C0A8u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
}

/* 0x8080C0C0: not read further (by use): calls fn_4_33B70_80B505C0; fields + 96, + 916 */
static void jcc_c0c0(GM_CTX) {
    I2_FN(0x8080C0C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8080C0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = JCC_SID_DAMAGED;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 948);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C124u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(31);
        BL(0x8080C12Cu, hle_fn_4_33B70);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80357E9C;
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C148u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8080C170: not read further (by use): calls fn_800A4E60, fn_8015F470; fields + 172, + 1872 */
static void jcc_c170(GM_CTX) {
    I2_FN(0x8080C170u);
    NV_R(31, R(3));
    BL(0x8080C188u, fn_800A4E60);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 1872);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
        } else {
            R(0) = 0;
        }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = 0x80930000u;
        R(4) = R(31) + R(0);
        LFS(2, F_4_78B4);
        LFS(1, R(4) + 1912);
        R(3) = R(31) + AC_POS_X;
        BL(0x8080C1C8u, hle_fn_8015F470);
    }
}

/* 0x8080C1E0: not read further (by use): calls fn_800A55C0; fields + 258 */
static void jcc_c1e0(GM_CTX) {
    I2_FN(0x8080C1E0u);
    NV_R(31, R(3));
    BL(0x8080C1F8u, fn_800A55C0);
    R(0) = 0;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
}

/* 0x8080C220: a tail call to fn_800A5610 (no StateID or vtable here refers to it) (by use) */
static void jcc_thunk_c220(GM_CTX) {
    fn_800A5610(ctx, base); return;
}

/* 0x8080C230: not read further (by use): calls fn_8016F130, fn_8007FCE0, fn_8007FD10, fn_800A5620; fields + 172, + 176, + 180 */
static void jcc_c230(GM_CTX) {
    I2_FN(0x8080C230u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 32;
    NV_R(31, R(3));
    R(3) = R(3) + 124;
    BL(0x8080C250u, hle_fn_8016F130);
    LFS(1, sp + 32);
    R(3) = R(31) + 1620;
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 40);
    FS(1, F(1) - F(0));
    LFS(0, R(31) + AC_POS_Z);
    LFS(2, sp + 36);
    FS(3, F(3) - F(0));
    LFS(0, R(31) + AC_POS_Y);
    STFS(sp + 8, 1);
    FS(0, F(2) - F(0));
    STFS(sp + 16, 3);
    STFS(sp + 12, 0);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(sp + 28, 3);
    BL(0x8080C294u, hle_fn_8007FCE0);
    LFS(1, sp + 24);
    R(3) = R(31) + 1620;
    BL(0x8080C2A0u, hle_fn_8007FD10);
    R(3) = R(31);
    BL(0x8080C2A8u, fn_800A5620);
}

/* 0x8080C2C0: probably an animation bound (bind / bindAnim); calls fn_800A5670, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c ..; fields + 96, + 172, + 176, + 1876 (by use) */
static void jcc_setAnim_c2c0(GM_CTX) {
    I2_FN(0x8080C2C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, JCC_RO_77F0);
    NV_R(28, R(3));
    BL(0x8080C2ECu, fn_800A5670);
    R(3) = R(28) + 1344;
    R(4) = JCC_DATA_F194;
    BL(0x8080C2FCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8080C314u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 156);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1412;
    BL(0x8080C324u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 188);
    R(3) = R(28) + 1412;
    BL(0x8080C330u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(30) + 200);
    STFS(sp + 44, 1);
    R(3) = JCC_DATA_F19C;
    LFS(0, R(30) + 204);
    R(5) = sp + 32;
    STFS(sp + 48, 1);
    R(7) = sp + 44;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 52, 1);
    LFS(1, R(28) + AC_POS_Y);
    LFS(2, R(28) + AC_POS_X);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x8080C374u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, 0x80430000u);
    R(3) = sp + 24;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(28) + AC_POS_X;
    BL(0x8080C388u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 24;
    R(4) = 1449;
    R(6) = 0;
    BL(0x8080C39Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    NV_R(29, gm_u32(R(31) - 25252));
    R(3) = sp + 16;
    R(4) = R(28) + AC_POS_X;
    BL(0x8080C3ACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 16;
    R(4) = 1450;
    R(6) = 0;
    BL(0x8080C3C0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    NV_R(31, R(30) + 0);
    R(3) = R(28);
    LFS(1, R(31) + 24);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C3DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(28) + 1876);
    LFS(0, R(31) + 64);
    LFS(2, R(30) + 156);
    FS(0, F(1) + F(0));
    STFS(R(28) + AC_SPEED_Y, 2);
    STFS(R(28) + 1900, 0);
}

/* 0x8080C420: (empty; no StateID or vtable here refers to it) (by use) */
static void jcc_noop_c420(GM_CTX) {
    return;
}

/* 0x8080C430: not read further (by use): calls fn_80166280, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_8015F470, HandleXSpeed, HandleYSpeed, doSpriteMovement ..; fields + 96, + 176, + 236, + 840, + 1348, + 1900 */
static void jcc_c430(GM_CTX) {
    I2_FN(0x8080C430u);
    gptr sp = gm_frame_sp;
    NV_R(30, JCC_RO_77F0);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8080C474u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1468;
    R(4) = 0;
    BL(0x8080C480u, hle_fn_80166280);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C494u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C4B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C4CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C4F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(28);
    R(4) = R(28) + AC_POS_X;
    BL(0x8080C500u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, R(28) + AC_POS_Y);
    LFS(0, R(28) + 1900);
    gm_set_u8(R(28) + 840, (uint8_t)R(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FS(2, F(0) - F(1));
        LFS(1, R(30) + 208);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        LFS(0, R(30) + 212);
        FS(1, F(2) * F(1));
        R(12) = gm_u32(R(12) + 736);
        FS(1, F(0) * F(1));
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C53Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(0, R(30) + 216);
        STFS(R(28) + AC_POS_Z, 0);
        R(3) = R(28);
        R(4) = JCC_SID_MOVE;
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C564u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u8(R(28) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = R(28) + 1856;
    gm_set_u32(sp + 8, R(0));
    R(0) = (int8_t)R(4);
    { uint32_t ea_ = (R(30) + 168); FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(0, R(30) + 220);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(2, R(30) + 224);
    FS(1, F(1) - F(3));
    FS(1, F(0) * F(1));
    BL(0x8080C5A8u, hle_fn_8015F470);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C5BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 832);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C5D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x8080C5D8u, hle_HandleXSpeed);
    R(3) = R(28);
    BL(0x8080C5E0u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x8080C5E8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C5FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C614u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(28) + AC_ACCEL_Y;
    BL(0x8080C620u, hle_fn_8015F470);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 492;
    BL(0x8080C63Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JCC_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C660u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x8080C66Cu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(28) + AC_SPEED_Y);
        LFS(0, R(30) + 156);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(28) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x8080C694u, checkWall__5dBc_cFPf_8006FA40);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C6A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(28);
    R(4) = (int16_t)R(0);
    BL(0x8080C6B8u, fn_800A4480);
}

/* 0x8080C6E0: not read further (by use): no calls */
static void jcc_c6e0(GM_CTX) {
    R(3) = JCC_RO_77F0;
    LFS(0, R(3) + 12);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
}

/* 0x8080C700: not read further (by use): no calls */
static void jcc_c700(GM_CTX) {
    R(3) = JCC_RO_77F0;
    LFS(1, R(3) + 16);
}

/* 0x8080C710: not read further (by use): no calls; fields + 96, + 1282, + 1528 */
static void jcc_c710(GM_CTX) {
    I2_FN(0x8080C710u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C738u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C74Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C76Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C79Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C7B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C7D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
    R(0) = 20;
    gm_set_u32(R(30) + 3452, R(3));
    st16(base, (R(30) + 1282), R(0));
}

/* 0x8080C800: (empty; no StateID or vtable here refers to it) (by use) */
static void jcc_noop_c800(GM_CTX) {
    return;
}

/* 0x8080C810: not read further (by use): calls fn_800A4D70, jcc_bf10, HandleXSpeed, HandleYSpeed, doSpriteMovement, jcc_c170 ..; fields + 96, + 176, + 236, + 840, + 1282, + 1348, + 1864, + 1900 */
static void jcc_c810(GM_CTX) {
    I2_FN(0x8080C810u);
    NV_R(31, R(3));
    NV_R(29, JCC_BSS_9650);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8080C854u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C868u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(28, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C884u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C8A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(28, 0);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080C8C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = ld16(base, (R(31) + 1282));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x8080C8DCu, fn_800A4D70);
        NV_R(28, gm_u32(R(31) + 3344));
        if (CMPS(R(28), 0) >= 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080C8FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(3) + 1956, R(28));
        }
        R(0) = 20;
        st16(base, (R(31) + 1282), R(0));
    }
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1900);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(31) + AC_SPEED_Y);
        R(3) = JCC_RO_77F0;
        LFS(0, R(3) + 52);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(31) + 1864);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 920);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080C950u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 736);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080C964u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 924);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080C978u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (int16_t)R(3);
                gm_set_u32(R(31) + 1864, R(0));
            }
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = JCC_RO_77F0;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    LFS(1, R(4) + 40);
    LFS(2, R(4) + 48);
    R(4) = gm_u8(R(31) + 840);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C9A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 3448);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x8080C9BCu, hle_fn_2_9E760);
        R(0) = 1;
        gm_set_u32(R(31) + 3448, R(0));
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080C9D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8080C9E0u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8080C9E8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8080C9F0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8080C9F8u, hle_fn_2_9E9C0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CA0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CA24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(31) + AC_ACCEL_Y;
    BL(0x8080CA30u, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CA44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x8080CA50u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_788C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x8080CA7Cu, checkWall__5dBc_cFPf_8006FA40);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CA90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31);
    R(4) = (int16_t)R(0);
    BL(0x8080CAA0u, fn_800A4480);
    R(3) = R(31);
    BL(0x8080CAA8u, hle_fn_2_9E2B0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080CAC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, R(3));
        R(3) = gm_u32(R(3) + 1528);
        NV_R(28, 1);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080CAE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(30) + 1528);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080CAFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                NV_R(28, 0);
            }
        }
        if (CMPS(R(28), 0) != 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = R(29) + 208;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080CB28u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(29) + 272;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080CB44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CB5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CB70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 3360);
        if (CMPS(R(3), 0) < 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = R(29) + 460;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080CB9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 3360, R(0));
        }
    }
}

/* 0x8080CBD0: not read further (by use): no calls */
static void jcc_cbd0(GM_CTX) {
    R(3) = JCC_RO_77F0;
    LFS(1, R(3) + 36);
}

/* 0x8080CBE0: not read further (by use): no calls */
static void jcc_cbe0(GM_CTX) {
    R(3) = 20;
}

/* 0x8080CBF0: daJrClownC_c::initializeState_BombardReady (its StateID's, sinit) */
static void jcc_initializeState_BombardReady(GM_CTX) {
    I2_FN(0x8080CBF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_0_788C);
    NV_R(26, R(3));
    st16(base, (R(3) + 1860), R(0));
    R(5) = sp + 56;
    R(4) = 2;
    STFS(R(3) + AC_ACCEL_F, 0);
    R(3) = R(3) + 1348;
    BL(0x8080CC2Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    NV_R(31, sp + 56);
    NV_R(30, sp + 20);
    NV_R(29, R(31));
    NV_R(27, 0);
    NV_R(28, R(31));
    for (;;) {
        LFS(0, R(31) + 0);
        R(3) = R(30);
        STFS(R(30) + 0, 0);
        LFS(1, R(31) + 16);
        STFS(R(30) + 4, 1);
        LFS(2, R(31) + 32);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        STFS(R(30) + 8, 2);
        BL(0x8080CC6Cu, hle_fn_80170980);
        LFS(0, R(30) + 0);
        NV_R(27, R(27) + 1);
        STFS(R(29) + 0, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
        LFS(0, R(30) + 4);
        NV_R(31, R(31) + 4);
        STFS(R(28) + 16, 0);
        NV_R(29, R(29) + 4);
        LFS(0, R(30) + 8);
        NV_R(30, R(30) + 12);
        STFS(R(28) + 32, 0);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u32(R(26) + 864, R(0));
    R(11) = sp + 128;
}

/* 0x8080CCC0: daJrClownC_c::finalizeState_BombardReady (its StateID's, sinit) */
static void jcc_finalizeState_BombardReady(GM_CTX) {
    return;
}

/* 0x8080CCD0: daJrClownC_c::executeState_BombardReady (its StateID's, sinit) */
static void jcc_executeState_BombardReady(GM_CTX) {
    I2_FN(0x8080CCD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(28, JCC_RO_77F0);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8080CD0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1516);
    R(3) = R(31) + 1516;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CD20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CD34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(1);
    LFS(1, R(28) + 156);
    R(3) = R(31) + AC_ACCEL_Y;
    BL(0x8080CD44u, hle_fn_8015F470);
    NV_R(30, R(28) + 0);
    NV_R(29, R(3) & 0x1u);
    LFS(1, R(31) + AC_SPEED_Y);
    R(3) = R(31);
    LFS(0, R(30) + 108);
    FS(0, F(1) * F(0));
    STFS(R(31) + AC_SPEED_Y, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CD70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8080CD78u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8080CD80u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8080CD88u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8080CD90u, hle_fn_2_9E9C0);
    LFS(1, R(31) + 1876);
    R(3) = R(31) + AC_POS_Y;
    LFS(0, R(30) + 100);
    LFS(2, R(30) + 104);
    FS(1, F(1) + F(0));
    BL(0x8080CDA8u, hle_fn_8015F470);
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    R(5) = R(29) & R(3);
    R(3) = gm_u8(R(4) + R(0));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 40, R(0));
    R(4) = (uint32_t)-(int32_t)R(5);
    R(0) = (int8_t)R(3);
    { uint32_t ea_ = (R(28) + 168); FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    R(0) = R(4) | R(5);
    LFS(0, R(28) + 220);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    NV_R(30, rotl32(R(0), 1) & 0x1u);
    LFS(2, R(28) + 224);
    R(3) = R(31) + 1856;
    FS(1, F(1) - F(3));
    FS(1, F(0) * F(1));
    BL(0x8080CDFCu, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CE10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x8080CE1Cu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, R(28) + 156);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x8080CE44u, checkWall__5dBc_cFPf_8006FA40);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080CE58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(31) + AC_ANGLE_Y;
    R(5) = (int16_t)R(0);
    R(4) = 0;
    BL(0x8080CE6Cu, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(1, R(28) + 228);
            R(3) = R(31) + 1412;
            BL(0x8080CF48u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            LFS(1, R(28) + 228);
            R(3) = R(31) + 1412;
            BL(0x8080CF5Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(28) + 156);
            R(3) = R(31) + 1412;
            BL(0x8080CF68u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(31) + 864);
            R(0) = 20;
            st16(base, (R(31) + 1280), R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = ld16(base, (R(31) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(12) = gm_u32(R(31) + 3480);
            R(3) = R(31) + 3480;
            R(6) = R(31) + 124;
            R(12) = gm_u32(R(12) + 164);
            R(4) = JCC_DATA_F1AC;
            R(5) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x8080CFB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(31) + AC_POS_X;
            BL(0x8080CFC4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 16;
            R(4) = 1468;
            R(6) = 0;
            BL(0x8080CFD8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            LFS(1, R(28) + 188);
            R(3) = R(31) + 1412;
            BL(0x8080CFE4u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(31);
            BL(0x8080CFFCu, hle_fn_2_9E4D0);
            LFS(1, R(28) + 232);
            R(3) = R(31) + 1412;
            BL(0x8080D008u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = JCC_SID_BOMBARD;
                ctx->ctr = R(12);
                { ctx->lr = 0x8080D02Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    if (CMPS(R(30), 0) == 0) {
        return;
    }
    R(3) = R(31) + 1344;
    R(4) = JCC_DATA_F17C;
    BL(0x8080CEACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8080CEC4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(28) + 156);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x8080CED4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(28) + 188);
    R(3) = R(31) + 1412;
    BL(0x8080CEE0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    NV_R(30, 0x80430000u);
    R(3) = sp + 32;
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(31) + AC_POS_X;
    BL(0x8080CEF4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 32;
    R(4) = 1264;
    R(6) = 0;
    BL(0x8080CF08u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    NV_R(28, gm_u32(R(30) - 25252));
    R(3) = sp + 24;
    R(4) = R(31) + AC_POS_X;
    BL(0x8080CF18u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 24;
    R(4) = 1466;
    R(6) = 0;
    BL(0x8080CF2Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x8080D050: not read further (by use): no calls */
static void jcc_d050(GM_CTX) {
    R(3) = 512;
}

/* 0x8080D060: daJrClownC_c::initializeState_LargeBombardReady (its StateID's, sinit) */
static void jcc_initializeState_LargeBombardReady(GM_CTX) {
    I2_FN(0x8080D060u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_0_788C);
    NV_R(26, R(3));
    st16(base, (R(3) + 1860), R(0));
    R(5) = sp + 56;
    R(4) = 2;
    STFS(R(3) + AC_ACCEL_F, 0);
    R(3) = R(3) + 1348;
    BL(0x8080D09Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    NV_R(31, sp + 56);
    NV_R(30, sp + 20);
    NV_R(29, R(31));
    NV_R(27, 0);
    NV_R(28, R(31));
    for (;;) {
        LFS(0, R(31) + 0);
        R(3) = R(30);
        STFS(R(30) + 0, 0);
        LFS(1, R(31) + 16);
        STFS(R(30) + 4, 1);
        LFS(2, R(31) + 32);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        STFS(R(30) + 8, 2);
        BL(0x8080D0DCu, hle_fn_80170980);
        LFS(0, R(30) + 0);
        NV_R(27, R(27) + 1);
        STFS(R(29) + 0, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
        LFS(0, R(30) + 4);
        NV_R(31, R(31) + 4);
        STFS(R(28) + 16, 0);
        NV_R(29, R(29) + 4);
        LFS(0, R(30) + 8);
        NV_R(30, R(30) + 12);
        STFS(R(28) + 32, 0);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u32(R(26) + 864, R(0));
    R(11) = sp + 128;
}

/* 0x8080D130: daJrClownC_c::finalizeState_LargeBombardReady (its StateID's, sinit) */
static void jcc_finalizeState_LargeBombardReady(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + 1468;
    fn_80166110(ctx, base); return;
}

/* 0x8080D140: daJrClownC_c::executeState_LargeBombardReady (its StateID's, sinit) */
static void jcc_executeState_LargeBombardReady(GM_CTX) {
    I2_FN(0x8080D140u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCC_RO_77F0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8080D17Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1468;
    R(4) = 0;
    BL(0x8080D188u, hle_fn_80166280);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + 1900);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(31) + 0;
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(3) + 52);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(30) + 1864);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 920);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080D1CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 736);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080D1E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 924);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080D1F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (int16_t)R(3);
                gm_set_u32(R(30) + 1864, R(0));
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D210u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(1);
    LFS(1, R(31) + 156);
    R(3) = R(30) + AC_ACCEL_Y;
    BL(0x8080D220u, hle_fn_8015F470);
    NV_R(29, R(31) + 0);
    NV_R(28, R(3) & 0x1u);
    LFS(1, R(30) + AC_SPEED_Y);
    R(3) = R(30);
    LFS(0, R(29) + 108);
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_Y, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D24Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8080D254u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x8080D25Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8080D264u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x8080D26Cu, hle_fn_2_9E9C0);
    LFS(1, R(30) + 1876);
    R(3) = R(30) + AC_POS_Y;
    LFS(0, R(29) + 100);
    LFS(2, R(29) + 104);
    FS(1, F(1) + F(0));
    BL(0x8080D284u, hle_fn_8015F470);
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(5) = R(28) & R(3);
    R(3) = gm_u8(R(4) + R(0));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 40, R(0));
    R(4) = (uint32_t)-(int32_t)R(5);
    R(0) = (int8_t)R(3);
    { uint32_t ea_ = (R(31) + 168); FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    R(0) = R(4) | R(5);
    LFS(0, R(31) + 220);
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    NV_R(29, rotl32(R(0), 1) & 0x1u);
    LFS(2, R(31) + 224);
    R(3) = R(30) + 1856;
    FS(1, F(1) - F(3));
    FS(1, F(0) * F(1));
    BL(0x8080D2D8u, hle_fn_8015F470);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D2ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x8080D2F8u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, R(31) + 156);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x8080D320u, checkWall__5dBc_cFPf_8006FA40);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(30);
    R(4) = (int16_t)R(0);
    BL(0x8080D344u, fn_800A4480);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            LFS(1, R(31) + 236);
            R(3) = R(30) + 1412;
            BL(0x8080D420u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            LFS(1, R(31) + 236);
            R(3) = R(30) + 1412;
            BL(0x8080D434u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(31) + 156);
            R(3) = R(30) + 1412;
            BL(0x8080D440u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(30) + 864);
            R(0) = 20;
            st16(base, (R(30) + 1280), R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(12) = gm_u32(R(30) + 3480);
            R(3) = R(30) + 3480;
            R(6) = R(30) + 124;
            R(12) = gm_u32(R(12) + 164);
            R(4) = JCC_DATA_F1AC;
            R(5) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x8080D488u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x8080D49Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(4) = 1468;
            R(6) = 0;
            BL(0x8080D4B0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            LFS(1, R(31) + 188);
            R(3) = R(30) + 1412;
            BL(0x8080D4BCu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(30) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(30);
            BL(0x8080D4D4u, hle_fn_2_9E4D0);
            LFS(1, R(31) + 240);
            R(3) = R(30) + 1412;
            BL(0x8080D4E0u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = JCC_SID_BOMBARD;
                ctx->ctr = R(12);
                { ctx->lr = 0x8080D504u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    if (CMPS(R(29), 0) == 0) {
        return;
    }
    R(3) = R(30) + 1344;
    R(4) = JCC_DATA_F1B8;
    BL(0x8080D384u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x8080D39Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 156);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x8080D3ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 188);
    R(3) = R(30) + 1412;
    BL(0x8080D3B8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    NV_R(31, 0x80430000u);
    R(3) = sp + 32;
    NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x8080D3CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 32;
    R(4) = 1264;
    R(6) = 0;
    BL(0x8080D3E0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    NV_R(28, gm_u32(R(31) - 25252));
    R(3) = sp + 24;
    R(4) = R(30) + AC_POS_X;
    BL(0x8080D3F0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 24;
    R(4) = 1467;
    R(6) = 0;
    BL(0x8080D404u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x8080D530: daJrClownC_c::initializeState_Bombard (its StateID's, sinit) */
static void jcc_initializeState_Bombard(GM_CTX) {
    hle_fn_2_9E890(ctx, base); return;
}

/* 0x8080D540: daJrClownC_c::finalizeState_Bombard (its StateID's, sinit) */
static void jcc_finalizeState_Bombard(GM_CTX) {
    I2_FN(0x8080D540u);
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x8080D55Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(0) = 60;
    R(3) = R(31);
    st16(base, (R(31) + 1280), R(0));
    BL(0x8080D570u, hle_fn_2_9E5A0);
    gm_set_u32(R(31) + 3476, R(3));
}

/* 0x8080D590: daJrClownC_c::executeState_Bombard (its StateID's, sinit) */
static void jcc_executeState_Bombard(GM_CTX) {
    I2_FN(0x8080D590u);
    gptr sp = gm_frame_sp;
    NV_R(30, JCC_RO_77F0);
    NV_R(28, R(3));
    BL(0x8080D5BCu, hle_fn_2_9E4D0);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D5D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D5E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(29, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D600u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080D61Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 0);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080D644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u8(R(28) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = R(28) + 1856;
    gm_set_u32(sp + 8, R(0));
    R(0) = (int8_t)R(4);
    { uint32_t ea_ = (R(30) + 168); FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(0, R(30) + 220);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(2, R(30) + 224);
    FS(1, F(1) - F(3));
    FS(1, F(0) * F(1));
    BL(0x8080D688u, hle_fn_8015F470);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D69Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x8080D6A8u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(28) + AC_SPEED_Y);
        LFS(0, R(30) + 156);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(28) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(28) + 492;
    R(4) = 0;
    BL(0x8080D6D0u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(28) + 1412;
    BL(0x8080D6D8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JCC_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8080D6FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8080D720: probably an animation bound (bind / bindAnim); calls fn_800A59D0, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 172, + 1860, + 1872 (by use) */
static void jcc_setAnim_d720(GM_CTX) {
    I2_FN(0x8080D720u);
    gptr sp = gm_frame_sp;
    NV_R(31, JCC_RO_77F0);
    NV_R(30, R(3));
    BL(0x8080D744u, fn_800A59D0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = 2;
    R(12) = gm_u32(R(12) + 888);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D75Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) > 0) {
        R(3) = R(30) + 1344;
        R(4) = JCC_DATA_F18C;
        BL(0x8080D790u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1412;
        R(4) = R(30) + 1348;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x8080D7A8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 224);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 1412;
        BL(0x8080D7B8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 188);
        R(3) = R(30) + 1412;
        BL(0x8080D7C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 912);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D7D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 1872);
    R(4) = 0;
    LFS(0, R(30) + AC_POS_X);
    R(3) = 60;
    LFS(2, R(31) + 156);
    R(0) = 40;
    R(6) = 1;
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + AC_ACCEL_F, 2);
    STFS(R(30) + AC_ACCEL_Y, 2);
    st16(base, (R(30) + 1860), R(4));
    STFS(R(30) + AC_SPEED_Y, 2);
    gm_set_u32(R(30) + 3464, R(3));
    gm_set_u32(R(30) + 3468, R(0));
    gm_set_u32(R(30) + 864, R(6));
    if (!CR_BIT(ctx, 0)) {
        R(6) = R(4);
    }
    R(0) = 0x43300000u;
    R(3) = D_8042C1A0;
    R(4) = R(31) + 0;
    R(5) = gm_u8(R(3) + R(6));
    R(3) = R(30);
    gm_set_u32(sp + 16, R(0));
    R(0) = (int8_t)R(5);
    { uint32_t ea_ = (R(31) + 168); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    LFS(0, R(4) + 120);
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    gm_set_u8(R(30) + 840, (uint8_t)R(6));
    FS(1, F(1) - F(2));
    FS(0, F(1) * F(0));
    STFS(R(30) + AC_SPEED_X, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D874u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80357974;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D88Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8080D8B0: not read further (by use): calls fn_8019bd90__11SndSceneMgrFi, jcc_bd50; fields + 96, + 1528 */
static void jcc_d8b0(GM_CTX) {
    I2_FN(0x8080D8B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D8D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D8E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 2048;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x8080D900u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
    }
    R(3) = R(31);
    BL(0x8080D908u, hle_fn_2_9E5A0);
    gm_set_u32(R(31) + 3476, R(3));
}

/* 0x8080D920: not read further (by use): calls fn_80166280, fn_8015F470, doSpriteMovement, cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198660, isAnimationDone__Q23m3d6fanm_cFv ..; fields + 0, + 96, + 232, + 258, + 840, + 864, + 1348, + 3462 */
static void jcc_d920(GM_CTX) {
    I2_FN(0x8080D920u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(12) = gm_u32(R(3) + 1348);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(29, JCC_RO_77F0);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8080D954u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1468;
    R(4) = 0;
    BL(0x8080D960u, hle_fn_80166280);
    R(0) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    NV_R(30, 0x43300000u);
    R(0) = gm_u8(R(3) + R(0));
    R(3) = R(31) + 1856;
    gm_set_u32(sp + 24, R(30));
    R(0) = (int8_t)R(0);
    { uint32_t ea_ = (R(29) + 168); FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    LFS(0, R(29) + 220);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    LFS(2, R(29) + 224);
    FS(1, F(1) - F(3));
    FS(1, F(0) * F(1));
    BL(0x8080D9A4u, hle_fn_8015F470);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080D9B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            BL(0x8080DA9Cu, hle_doSpriteMovement);
            R(3) = 0x80430000u;
            NV_R(30, gm_u32(R(31) + 0));
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(3) = sp + 16;
            R(4) = R(31) + AC_POS_X;
            BL(0x8080DAB4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = R(30);
            R(6) = sp + 16;
            R(4) = 1452;
            R(7) = 0;
            BL(0x8080DACCu, fn_80198660);
            R(3) = gm_u32(R(31) + 3464);
            if (CMPS(R(3), 15) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 732);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080DAECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 96);
                R(4) = D_803579B4;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080DB04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(31) + 864);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 864, R(0));
                R(11) = sp + 64;
                return;
            }
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 3464, R(0));
            R(11) = sp + 64;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31);
            BL(0x8080DB28u, hle_doSpriteMovement);
            R(3) = 0x80430000u;
            NV_R(27, gm_u32(R(31) + 0));
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJEMY));
            R(3) = sp + 8;
            R(4) = R(31) + AC_POS_X;
            BL(0x8080DB40u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = R(27);
            R(6) = sp + 8;
            R(4) = 1452;
            R(7) = 0;
            BL(0x8080DB58u, fn_80198660);
            R(3) = R(29) + 0;
            LFS(1, R(31) + AC_SPEED_X);
            LFS(0, R(3) + 72);
            R(3) = R(31);
            FS(0, F(1) * F(0));
            STFS(R(31) + AC_SPEED_X, 0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 880);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DB80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
            R(4) = (int16_t)R(3);
            gm_set_u32(sp + 24, R(30));
            NV_R(30, R(3));
            R(0) = R(0) - R(4);
            { uint32_t ea_ = (R(29) + 168); FU(2) = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            LFS(0, R(29) + 156);
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 884);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DBC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + 1412;
            BL(0x8080DBCCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(11) = sp + 64;
                return;
            }
            LFS(0, R(29) + 156);
            R(0) = 0;
            STFS(R(31) + AC_SPEED_X, 0);
            R(3) = R(31);
            st16(base, (R(31) + 3462), R(0));
            st16(base, (R(31) + AC_ANGLE_Y), R(30));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 916);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DBFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 864, R(0));
            R(11) = sp + 64;
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DC20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DC30u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_803579F4;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DC48u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 732);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080DC64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(3) + 1604;
                BL(0x8080DC6Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = JCC_SID_MOVE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8080DC90u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 732);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8080DCA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 96);
                    R(4) = D_803578F4;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8080DCBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            R(11) = sp + 64;
            return;
        }
        R(11) = sp + 64;
        return;
    }
    R(4) = gm_u32(R(31) + 3468);
    R(3) = R(31);
    R(0) = R(4) - 1;
    gm_set_u32(R(31) + 3468, R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DA00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 0) <= 0) {
        R(3) = R(31) + AC_ANGLE_Y;
        R(4) = 0;
        R(5) = 4096;
        BL(0x8080DA20u, hle_SmoothRotation__FPsss);
        R(0) = gm_u32(R(31) + 3468);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DA40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 96);
            R(4) = D_80357AB4;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80357F9C;
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DA74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
    }
    R(0) = gm_u32(R(31) + 3468);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 64;
        return;
    }
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
    R(11) = sp + 64;
}

/* 0x8080DCE0: not read further (by use): no calls; fields + 96, + 1528, + 1876 */
static void jcc_dce0(GM_CTX) {
    I2_FN(0x8080DCE0u);
    R(4) = 0x80930000u;
    LFS(0, F_0_788C);
    NV_R(31, R(3));
    STFS(R(3) + AC_ACCEL_F, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DD10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DD24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080DD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 0;
        R(12) = gm_u32(R(12) + 888);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080DD60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 0x80930000u;
    LFS(0, R(31) + 1876);
    LFS(1, F_32_78A8);
    R(3) = R(31);
    FS(0, F(1) + F(0));
    STFS(R(31) + 1900, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DD88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 96);
    R(4) = D_80357A34;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DDA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8080DDC0: (empty; no StateID or vtable here refers to it) (by use) */
static void jcc_noop_ddc0(GM_CTX) {
    return;
}

/* 0x8080DDD0: not read further (by use): calls fn_800A4D70, jcc_bf10, HandleXSpeed, HandleYSpeed, doSpriteMovement, jcc_c170 ..; fields + 96, + 176, + 236, + 840, + 1282, + 1348, + 1864, + 1900 */
static void jcc_ddd0(GM_CTX) {
    I2_FN(0x8080DDD0u);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8080DE08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DE1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1528);
    NV_R(30, 1);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DE38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 1528);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080DE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 896);
        ctx->ctr = R(12);
        { ctx->lr = 0x8080DE7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = ld16(base, (R(29) + 1282));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x8080DE90u, fn_800A4D70);
        NV_R(30, gm_u32(R(29) + 3344));
        if (CMPS(R(30), 0) >= 0) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            { ctx->lr = 0x8080DEB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(3) + 1956, R(30));
        }
        R(0) = 20;
        st16(base, (R(29) + 1282), R(0));
    }
    LFS(1, R(29) + AC_POS_Y);
    LFS(0, R(29) + 1900);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(29) + AC_SPEED_Y);
        R(3) = JCC_RO_77F0;
        LFS(0, R(3) + 52);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 1864);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 920);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080DF04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 736);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080DF18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 924);
                ctx->ctr = R(12);
                { ctx->lr = 0x8080DF2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (int16_t)R(3);
                gm_set_u32(R(29) + 1864, R(0));
            }
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = JCC_RO_77F0;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 740);
    LFS(1, R(4) + 40);
    LFS(2, R(4) + 48);
    R(4) = gm_u8(R(29) + 840);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DF5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 3448);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29);
        BL(0x8080DF70u, hle_fn_2_9E760);
        R(0) = 1;
        gm_set_u32(R(29) + 3448, R(0));
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 828);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DF8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8080DF94u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x8080DF9Cu, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x8080DFA4u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x8080DFACu, hle_fn_2_9E9C0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 848);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DFC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FU(31) = FU(1);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 844);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DFD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(2) = FU(31);
    R(3) = R(29) + AC_ACCEL_Y;
    BL(0x8080DFE4u, hle_fn_8015F470);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 836);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080DFF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x8080E004u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80930000u;
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, F_0_788C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        }
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x8080E030u, checkWall__5dBc_cFPf_8006FA40);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 884);
    ctx->ctr = R(12);
    { ctx->lr = 0x8080E044u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3);
    R(3) = R(29);
    R(4) = (int16_t)R(0);
    BL(0x8080E054u, fn_800A4480);
}

/* 0x8080E080: a member's virtual (its vtable 0x8095F580 + 0xC) (by use) */
static void jcc_mvtF580_C(GM_CTX) {
    I2_FN(0x8080E080u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x9u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = sp + 20;
        BL(0x8080E0B0u, hle_fn_80241710);
        R(5) = gm_u32(R(30) + 4);
        R(3) = R(31);
        R(4) = sp + 20;
        LFS(0, R(5) + 1852);
        STFS(sp + 20, 0);
        BL(0x8080E0C8u, hle_fn_80241AA0);
        return;
    }
    if (CMPU(R(4), 0x1u) == 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x8080E0E0u, hle_fn_80241710);
        R(3) = 0x80430000u;
        LFS(0, sp + 8);
        LFS(1, F_182_044);
        R(3) = gm_u32(R(30) + 4);
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 36);
        st16(base, (R(3) + 3456), R(0));
        LFS(0, sp + 12);
        R(3) = gm_u32(R(30) + 4);
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 44);
        st16(base, (R(3) + 3458), R(0));
        LFS(0, sp + 16);
        R(3) = gm_u32(R(30) + 4);
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 52);
        st16(base, (R(3) + 3460), R(0));
    }
}

/* 0x8080E160: not read further (by use): no calls */
static void jcc_e160(GM_CTX) {
    R(3) = JCC_RO_77F0;
    LFS(1, R(3) + 140);
}

/* 0x8080E170: not read further (by use): no calls */
static void jcc_e170(GM_CTX) {
    R(3) = JCC_RO_77F0;
    LFS(1, R(3) + 92);
}

/* 0x8080E180: not read further (by use): no calls */
static void jcc_e180(GM_CTX) {
    R(3) = JCC_RO_77F0;
    LFS(1, R(3) + 88);
}

/* 0x8080E190: not read further (by use): no calls */
static void jcc_e190(GM_CTX) {
    R(3) = 1;
}

/* 0x8080E1A0: not read further (by use): no calls */
static void jcc_e1a0(GM_CTX) {
    R(3) = 2;
}

/* 0x8080E1B0: not read further (by use): no calls */
static void jcc_e1b0(GM_CTX) {
    R(3) = JCC_RO_77F0;
    LFS(1, R(3) + 8);
}

/* 0x8080E1C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void jcc_sinit(GM_CTX) {
    I2_FN(0x8080E1C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    R(6) = 0x80430000u;
    NV_R(27, JCC_PROFILE);
    R(5) = R(27) + 1344;
    R(11) = gm_u32(R(27) + 1344);
    R(4) = R(27) + 1356;
    R(3) = R(27) + 1368;
    R(10) = gm_u32(R(5) + 4);
    R(12) = R(27) + 12;
    LFS(0, F_16);
    NV_R(26, JCC_BSS_9650);
    R(9) = gm_u32(R(5) + 8);
    NV_R(24, R(27) + 1632);
    R(8) = gm_u32(R(27) + 1356);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1368);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(12) + 8, 0);
    STFS(R(12) + 12, 0);
    gm_set_u32(sp + 260, R(11));
    gm_set_u32(sp + 264, R(10));
    gm_set_u32(sp + 268, R(9));
    gm_set_u32(sp + 272, R(8));
    gm_set_u32(sp + 276, R(7));
    gm_set_u32(sp + 280, R(6));
    gm_set_u32(sp + 284, R(5));
    gm_set_u32(sp + 288, R(4));
    gm_set_u32(sp + 292, R(0));
    BL(0x8080E254u, hle_fn_2_A11B0);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = R(26) + 12;
    BL(0x8080E264u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 12;
    NV_R(24, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(11) = gm_u32(sp + 292);
    NV_R(29, JCC_DATA_F894);
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    NV_R(30, 0x80810000u);
    R(8) = gm_u32(sp + 280);
    NV_R(28, JCC_DATA_F8C8);
    R(7) = gm_u32(sp + 260);
    R(4) = R(30) - 5952;
    R(6) = gm_u32(sp + 264);
    R(5) = R(26) + 0;
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 12, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8080E2D8u, __register_global_object_8076D820);
    R(5) = R(27) + 1380;
    R(4) = R(27) + 1392;
    R(3) = R(27) + 1404;
    R(11) = gm_u32(R(27) + 1380);
    R(10) = gm_u32(R(5) + 4);
    NV_R(31, R(27) + 1660);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1392);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1404);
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
    BL(0x8080E334u, hle_fn_2_A11A0);
    NV_R(25, R(3));
    R(4) = R(31);
    R(3) = R(26) + 76;
    BL(0x8080E344u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 76;
    NV_R(24, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(30) - 5952;
    R(11) = gm_u32(sp + 256);
    R(5) = R(26) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(3) + 12, R(24));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 76, R(29));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8080E3A4u, __register_global_object_8076D820);
    R(5) = R(27) + 1416;
    R(4) = R(27) + 1428;
    R(3) = R(27) + 1440;
    R(11) = gm_u32(R(27) + 1416);
    R(10) = gm_u32(R(5) + 4);
    NV_R(31, R(27) + 1696);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1428);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1440);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 188, R(11));
    gm_set_u32(sp + 192, R(10));
    gm_set_u32(sp + 196, R(9));
    gm_set_u32(sp + 200, R(8));
    gm_set_u32(sp + 204, R(7));
    gm_set_u32(sp + 208, R(6));
    gm_set_u32(sp + 212, R(5));
    gm_set_u32(sp + 216, R(4));
    gm_set_u32(sp + 220, R(0));
    BL(0x8080E400u, hle_fn_2_A1190);
    NV_R(24, R(3));
    R(4) = R(31);
    R(3) = R(26) + 140;
    BL(0x8080E410u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 140;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(30) - 5952;
    R(11) = gm_u32(sp + 220);
    R(5) = R(26) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 140, R(29));
    gm_set_u32(R(3) + 48, R(24));
    BL(0x8080E470u, __register_global_object_8076D820);
    R(3) = R(27) + 1452;
    R(6) = R(27) + 1464;
    R(5) = R(27) + 1476;
    NV_R(25, gm_u32(R(27) + 1452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1728;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 208;
    R(10) = gm_u32(R(27) + 1464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1476);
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
    BL(0x8080E4D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 208;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80810000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 6048;
    R(10) = gm_u32(sp + 164);
    R(5) = R(26) + 192;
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
    BL(0x8080E530u, __register_global_object_8076D820);
    R(3) = R(27) + 1488;
    R(6) = R(27) + 1500;
    R(5) = R(27) + 1512;
    NV_R(25, gm_u32(R(27) + 1488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1768;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 272;
    R(10) = gm_u32(R(27) + 1500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1512);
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
    BL(0x8080E590u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 272;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 6048;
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
    BL(0x8080E5ECu, __register_global_object_8076D820);
    R(3) = R(27) + 1524;
    R(6) = R(27) + 1536;
    R(5) = R(27) + 1548;
    NV_R(25, gm_u32(R(27) + 1524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(26) + 336;
    R(10) = gm_u32(R(27) + 1536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 1548);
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
    BL(0x8080E64Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 336;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 6048;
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
    BL(0x8080E6A8u, __register_global_object_8076D820);
    R(5) = R(27) + 1560;
    R(4) = R(27) + 1572;
    R(3) = R(27) + 1584;
    R(11) = gm_u32(R(27) + 1560);
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, R(27) + 1840);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1572);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1584);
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
    BL(0x8080E704u, hle_fn_2_A1180);
    NV_R(31, R(3));
    R(4) = R(28);
    R(3) = R(26) + 396;
    BL(0x8080E714u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 396;
    NV_R(28, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(30) - 5952;
    R(11) = gm_u32(sp + 76);
    R(5) = R(26) + 384;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(26) + 396, R(29));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x8080E774u, __register_global_object_8076D820);
    R(5) = R(27) + 1596;
    R(4) = R(27) + 1608;
    R(3) = R(27) + 1620;
    R(11) = gm_u32(R(27) + 1596);
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, R(27) + 1872);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(27) + 1608);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(27) + 1620);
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
    BL(0x8080E7D0u, hle_fn_2_A1170);
    NV_R(31, R(3));
    R(4) = R(28);
    R(3) = R(26) + 460;
    BL(0x8080E7E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(26) + 460;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(30) - 5952;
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
    gm_set_u32(R(26) + 460, R(29));
    gm_set_u32(R(3) + 48, R(31));
    BL(0x8080E840u, __register_global_object_8076D820);
    R(11) = sp + 336;
}

/* 0x8080E920: not read further (by use): no calls */
static void jcc_e920(GM_CTX) {
    R(3) = D_80357F5C;
}

/* 0x8080E930: not read further (by use): no calls */
static void jcc_e930(GM_CTX) {
    R(3) = D_80357E9C;
}

/* 0x8080E940: not read further (by use): no calls */
static void jcc_e940(GM_CTX) {
    R(3) = D_80357E1C;
}

/* 0x8080E950: not read further (by use): no calls */
static void jcc_e950(GM_CTX) {
    R(3) = D_80357DDC;
}

/* 0x8080E960: not read further (by use): no calls */
static void jcc_e960(GM_CTX) {
    R(3) = D_80357E5C;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o6_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj06) */
GM_HLE_INT (fn_2_90090, A(0), HM_SIZE) { hm_build(GM_PASS); }
GM_HLE_INT (fn_2_900E0, A(0), HM_SIZE) { hm_create(GM_PASS); }
GM_HLE_INT (fn_2_900F0, A(0), HM_SIZE) { hm_execute(GM_PASS); }
GM_HLE_INT (fn_2_90100, A(0), HM_SIZE) { hm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_90110, A(0), HM_SIZE) { hm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_90120, A(0), HM_SIZE) { hm_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_90130, A(0), HM_SIZE) { hm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_90190, A(0), HR_SIZE) { hr_build(GM_PASS); }
GM_HLE_INT (fn_2_902D0, A(0), HR_SIZE) { hr_stateIfD290_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_90310, A(0), HR_SIZE) { hr_createModel_dac0(GM_PASS); }
GM_HLE_VOID(fn_2_90450, A(0), HR_SIZE) { hr_fdc00(GM_PASS); }
GM_HLE_VOID(fn_2_904A0, A(0), HR_SIZE) { hr_calcModel_dc50(GM_PASS); }
GM_HLE_VOID(fn_2_90660, A(0), HR_SIZE) { hr_fde10(GM_PASS); }
GM_HLE_VOID(fn_2_906B0, A(0), HR_SIZE) { hr_fde60(GM_PASS); }
GM_HLE_VOID(fn_2_90730, A(0), HR_SIZE) { hr_createModel_dee0(GM_PASS); }
GM_HLE_VOID(fn_2_908C0, A(0), HR_SIZE) { hr_fe070(GM_PASS); }
GM_HLE_INT (fn_2_90960, A(0), HR_SIZE) { hr_create(GM_PASS); }
GM_HLE_INT (fn_2_90A90, A(0), HR_SIZE) { hr_execute(GM_PASS); }
GM_HLE_VOID(fn_2_90B30, A(0), HR_SIZE) { hr_draw(GM_PASS); }
GM_HLE_INT (fn_2_90BC0, A(0), HR_SIZE) { hr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_90BD0, A(0), HR_SIZE) { hr_fe380(GM_PASS); }
GM_HLE_VOID(fn_2_90C20, A(0), HR_SIZE) { hr_fe3d0(GM_PASS); }
GM_HLE_VOID(fn_2_90CC0, A(0), HR_SIZE) { hr_noop_fe470(GM_PASS); }
GM_HLE_VOID(fn_2_90CD0, A(0), HR_SIZE) { hr_fe480(GM_PASS); }
GM_HLE_INT (fn_2_90D70, A(0), HR_SIZE) { hr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_90E50, A(0), HR_SIZE) { hr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_91040, A(0), HR_SIZE) { hr_fe7f0(GM_PASS); }
GM_HLE_INT (fn_2_91330, A(0), IA_SIZE) { ia_build(GM_PASS); }
GM_HLE_VOID(fn_2_913B0, A(0), IA_SIZE) { ia_feb60(GM_PASS); }
GM_HLE_VOID(fn_2_91420, A(0), IA_SIZE) { ia_febd0(GM_PASS); }
GM_HLE_VOID(fn_2_91530, A(0), IA_SIZE) { ia_fece0(GM_PASS); }
GM_HLE_VOID(fn_2_915D0, A(0), IA_SIZE) { ia_noop_fed80(GM_PASS); }
GM_HLE_INT (fn_2_915E0, A(0), IA_SIZE) { ia_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_91670, A(0), IA_SIZE) { ia_sinit(GM_PASS); }
GM_HLE_INT (fn_2_916A0, A(0), IAR_SIZE) { iar_build(GM_PASS); }
GM_HLE_VOID(fn_2_91740, A(0), IAR_SIZE) { iar_feef0(GM_PASS); }
GM_HLE_VOID(fn_2_91860, A(0), IAR_SIZE) { iar_ff010(GM_PASS); }
GM_HLE_VOID(fn_2_91960, A(0), IAR_SIZE) { iar_ff110(GM_PASS); }
GM_HLE_VOID(fn_2_919F0, A(0), IAR_SIZE) { iar_noop_ff1a0(GM_PASS); }
GM_HLE_INT (fn_2_91A00, A(0), IAR_SIZE) { iar_dtor(GM_PASS); }
GM_HLE_INT (fn_2_91A90, A(0), IAW_SIZE) { iaw_build(GM_PASS); }
GM_HLE_INT (fn_2_91B10, A(0), IAW_SIZE) { iaw_ff2c0(GM_PASS); }
GM_HLE_INT (fn_2_91B80, A(0), IAW_SIZE) { iaw_ff330(GM_PASS); }
GM_HLE_VOID(fn_2_91C00, A(0), IAW_SIZE) { iaw_ff3b0(GM_PASS); }
GM_HLE_VOID(fn_2_91D00, A(0), IAW_SIZE) { iaw_ff4b0(GM_PASS); }
GM_HLE_VOID(fn_2_91E10, A(0), IAW_SIZE) { iaw_ff5c0(GM_PASS); }
GM_HLE_VOID(fn_2_91E60, A(0), IAW_SIZE) { iaw_noop_ff610(GM_PASS); }
GM_HLE_VOID(fn_2_91E70, A(0), IAW_SIZE) { iaw_ff620(GM_PASS); }
GM_HLE_VOID(fn_2_91EE0, A(0), IAW_SIZE) { iaw_initializeState_MoveUnderWaterAppear(GM_PASS); }
GM_HLE_VOID(fn_2_91F00, A(0), IAW_SIZE) { iaw_finalizeState_MoveUnderWaterAppear(GM_PASS); }
GM_HLE_VOID(fn_2_91F10, A(0), IAW_SIZE) { iaw_executeState_MoveUnderWaterAppear(GM_PASS); }
GM_HLE_VOID(fn_2_91F70, A(0), IAW_SIZE) { iaw_initializeState_MoveUpperWater(GM_PASS); }
GM_HLE_VOID(fn_2_91F80, A(0), IAW_SIZE) { iaw_finalizeState_MoveUpperWater(GM_PASS); }
GM_HLE_VOID(fn_2_91F90, A(0), IAW_SIZE) { iaw_executeState_MoveUpperWater(GM_PASS); }
GM_HLE_VOID(fn_2_92030, A(0), IAW_SIZE) { iaw_initializeState_MoveUnderWater(GM_PASS); }
GM_HLE_VOID(fn_2_92040, A(0), IAW_SIZE) { iaw_finalizeState_MoveUnderWater(GM_PASS); }
GM_HLE_VOID(fn_2_92050, A(0), IAW_SIZE) { iaw_executeState_MoveUnderWater(GM_PASS); }
GM_HLE_VOID(fn_2_920F0, A(0), IAW_SIZE) { iaw_initializeState_MoveUnderWaterDisappear(GM_PASS); }
GM_HLE_VOID(fn_2_92100, A(0), IAW_SIZE) { iaw_finalizeState_MoveUnderWaterDisappear(GM_PASS); }
GM_HLE_VOID(fn_2_92110, A(0), IAW_SIZE) { iaw_executeState_MoveUnderWaterDisappear(GM_PASS); }
GM_HLE_VOID(fn_2_921B0, A(0), IAW_SIZE) { iaw_initializeState_Quit(GM_PASS); }
GM_HLE_VOID(fn_2_921C0, A(0), IAW_SIZE) { iaw_finalizeState_Quit(GM_PASS); }
GM_HLE_VOID(fn_2_921D0, A(0), IAW_SIZE) { iaw_executeState_Quit(GM_PASS); }
GM_HLE_VOID(fn_2_921E0, A(0), IAW_SIZE) { iaw_noop_ff990(GM_PASS); }
GM_HLE_INT (fn_2_921F0, A(0), IAW_SIZE) { iaw_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_92280, A(0), IAW_SIZE) { iaw_sinit(GM_PASS); }
GM_HLE_INT (fn_2_92800, A(0), IC_SIZE) { ic_build(GM_PASS); }
GM_HLE_INT (fn_2_92A80, A(0), IC_SIZE) { ic_create(GM_PASS); }
GM_HLE_VOID(fn_2_92B70, A(0), IC_SIZE) { ic_createModel_320(GM_PASS); }
GM_HLE_INT (fn_2_92C80, A(0), IC_SIZE) { ic_execute(GM_PASS); }
GM_HLE_INT (fn_2_92CF0, A(0), IC_SIZE) { ic_draw(GM_PASS); }
GM_HLE_VOID(fn_2_92D20, A(0), IC_SIZE) { ic_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_92D30, A(0), IC_SIZE) { ic_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_92D60, A(0), IC_SIZE) { ic_calcModel_510(GM_PASS); }
GM_HLE_VOID(fn_2_92E40, A(0), IC_SIZE) { ic_5f0(GM_PASS); }
GM_HLE_VOID(fn_2_92E74, A(0), IC_SIZE) { ic_noop_624(GM_PASS); }
GM_HLE_VOID(fn_2_92E80, A(0), IC_SIZE) { ic_630(GM_PASS); }
GM_HLE_VOID(fn_2_92EB4, A(0), IC_SIZE) { ic_noop_664(GM_PASS); }
GM_HLE_VOID(fn_2_92EC0, A(0), IC_SIZE) { ic_670(GM_PASS); }
GM_HLE_VOID(fn_2_92EF4, A(0), IC_SIZE) { ic_noop_6a4(GM_PASS); }
GM_HLE_VOID(fn_2_92F00, A(0), IC_SIZE) { ic_6b0(GM_PASS); }
GM_HLE_VOID(fn_2_92F40, A(0), IC_SIZE) { ic_6f0(GM_PASS); }
GM_HLE_VOID(fn_2_92F60, A(0), IC_SIZE) { ic_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_92FB0, A(0), IC_SIZE) { ic_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_92FC0, A(0), IC_SIZE) { ic_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_92FD0, A(0), IC_SIZE) { ic_initializeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_93060, A(0), IC_SIZE) { ic_finalizeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_93070, A(0), IC_SIZE) { ic_executeState_Melt(GM_PASS); }
GM_HLE_INT (fn_2_930C0, A(0), IC_SIZE) { ic_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_93250, A(0), IC_SIZE) { ic_sinit(GM_PASS); }
GM_HLE_INT (fn_2_93590, A(0), ICE_SIZE) { ice_build(GM_PASS); }
GM_HLE_INT (fn_2_93660, A(0), ICE_SIZE) { ice_create(GM_PASS); }
GM_HLE_VOID(fn_2_93790, A(0), ICE_SIZE) { ice_createModel_f40(GM_PASS); }
GM_HLE_INT (fn_2_938D0, A(0), ICE_SIZE) { ice_execute(GM_PASS); }
GM_HLE_VOID(fn_2_93930, A(0), ICE_SIZE) { ice_calcModel_10e0(GM_PASS); }
GM_HLE_INT (fn_2_93A30, A(0), ICE_SIZE) { ice_draw(GM_PASS); }
GM_HLE_VOID(fn_2_93A70, A(0), ICE_SIZE) { ice_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_93A80, A(0), ICE_SIZE) { ice_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_93AC0, A(0), ICE_SIZE) { ice_effect_1270(GM_PASS); }
GM_HLE_VOID(fn_2_93C30, A(0), ICE_SIZE) { ice_13e0(GM_PASS); }
GM_HLE_INT (fn_2_93CB0, A(0), ICE_SIZE) { ice_1460(GM_PASS); }
GM_HLE_VOID(fn_2_93DC0, A(0), ICE_SIZE) { ice_1570(GM_PASS); }
GM_HLE_INT (fn_2_93DE0, A(0), ICE_SIZE) { ice_1590(GM_PASS); }
GM_HLE_VOID(fn_2_93F80, A(0), ICE_SIZE) { ice_1730(GM_PASS); }
GM_HLE_VOID(fn_2_93FF0, A(0), ICE_SIZE) { ice_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_94070, A(0), ICE_SIZE) { ice_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_94080, A(0), ICE_SIZE) { ice_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_940D0, A(0), ICE_SIZE) { ice_initializeState_Crack(GM_PASS); }
GM_HLE_VOID(fn_2_940F0, A(0), ICE_SIZE) { ice_finalizeState_Crack(GM_PASS); }
GM_HLE_VOID(fn_2_94100, A(0), ICE_SIZE) { ice_executeState_Crack(GM_PASS); }
GM_HLE_VOID(fn_2_94114, A(0), ICE_SIZE) { ice_noop_18c4(GM_PASS); }
GM_HLE_VOID(fn_2_94120, A(0), ICE_SIZE) { ice_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_94130, A(0), ICE_SIZE) { ice_ActorDrawCullCheck(GM_PASS); }
GM_HLE_INT (fn_2_94140, A(0), ICE_SIZE) { ice_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_941E0, A(0), ICE_SIZE) { ice_sinit(GM_PASS); }
GM_HLE_INT (fn_2_94520, A(0), IN_SIZE) { in_build(GM_PASS); }
GM_HLE_INT (fn_2_946A0, A(0), IN_SIZE) { in_1e50(GM_PASS); }
GM_HLE_INT (fn_2_94740, A(0), IN_SIZE) { in_1ef0(GM_PASS); }
GM_HLE_INT (fn_2_947D0, A(0), IN_SIZE) { in_1f80(GM_PASS); }
GM_HLE_INT (fn_2_94830, A(0), IN_SIZE) { in_create(GM_PASS); }
GM_HLE_VOID(fn_2_94950, A(0), IN_SIZE) { in_createModel_2100(GM_PASS); }
GM_HLE_INT (fn_2_94AA0, A(0), IN_SIZE) { o6_selftest(GM_PASS); in_execute(GM_PASS); }
GM_HLE_INT (fn_2_94B40, A(0), IN_SIZE) { in_draw(GM_PASS); }
GM_HLE_VOID(fn_2_94B70, A(0), IN_SIZE) { in_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_94B80, A(0), IN_SIZE) { in_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_94C60, A(0), IN_SIZE) { in_removeCc(GM_PASS); }
GM_HLE_VOID(fn_2_94CA0, A(0), IN_SIZE) { in_calcModel_2450(GM_PASS); }
GM_HLE_VOID(fn_2_94D90, A(0), IN_SIZE) { in_2540(GM_PASS); }
GM_HLE_VOID(fn_2_94E10, A(0), IN_SIZE) { in_effect_25c0(GM_PASS); }
GM_HLE_VOID(fn_2_94FC0, A(0), IN_SIZE) { in_noop_2770(GM_PASS); }
GM_HLE_INT (fn_2_94FD0, A(0), IN_SIZE) { in_2780(GM_PASS); }
GM_HLE_INT (fn_2_95050, A(0), IN_SIZE) { in_2800(GM_PASS); }
GM_HLE_VOID(fn_2_95140, A(0), IN_SIZE) { in_28f0(GM_PASS); }
GM_HLE_VOID(fn_2_951B0, A(0), IN_SIZE) { in_2960(GM_PASS); }
GM_HLE_VOID(fn_2_953A0, A(0), IN_SIZE) { in_2b50(GM_PASS); }
GM_HLE_VOID(fn_2_95460, A(0), IN_SIZE) { in_2c10(GM_PASS); }
GM_HLE_VOID(fn_2_954A0, A(0), IN_SIZE) { in_noop_2c50(GM_PASS); }
GM_HLE_VOID(fn_2_954B0, A(0), IN_SIZE) { in_effect_2c60(GM_PASS); }
GM_HLE_VOID(fn_2_95590, A(0), IN_SIZE) { in_2d40(GM_PASS); }
GM_HLE_VOID(fn_2_955D0, A(0), IN_SIZE) { in_noop_2d80(GM_PASS); }
GM_HLE_VOID(fn_2_955E0, A(0), IN_SIZE) { in_2d90(GM_PASS); }
GM_HLE_VOID(fn_2_95640, A(0), IN_SIZE) { in_2df0(GM_PASS); }
GM_HLE_VOID(fn_2_95690, A(0), IN_SIZE) { in_2e40(GM_PASS); }
GM_HLE_VOID(fn_2_95710, A(0), IN_SIZE) { in_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_95830, A(0), IN_SIZE) { in_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_95840, A(0), IN_SIZE) { in_executeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_95850, A(0), IN_SIZE) { in_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_95870, A(0), IN_SIZE) { in_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_958C0, A(0), IN_SIZE) { in_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_2_95900, A(0), IN_SIZE) { in_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_95A00, A(0), IN_SIZE) { in_initializeState_SplushBegin(GM_PASS); }
GM_HLE_VOID(fn_2_95AF0, A(0), IN_SIZE) { in_finalizeState_SplushBegin(GM_PASS); }
GM_HLE_VOID(fn_2_95B00, A(0), IN_SIZE) { in_executeState_SplushBegin(GM_PASS); }
GM_HLE_VOID(fn_2_95CA0, A(0), IN_SIZE) { in_initializeState_Splush(GM_PASS); }
GM_HLE_VOID(fn_2_95CD0, A(0), IN_SIZE) { in_finalizeState_Splush(GM_PASS); }
GM_HLE_VOID(fn_2_95CE0, A(0), IN_SIZE) { in_executeState_Splush(GM_PASS); }
GM_HLE_VOID(fn_2_95F30, A(0), IN_SIZE) { in_initializeState_SplushEnd(GM_PASS); }
GM_HLE_VOID(fn_2_95FC0, A(0), IN_SIZE) { in_finalizeState_SplushEnd(GM_PASS); }
GM_HLE_VOID(fn_2_95FD0, A(0), IN_SIZE) { in_executeState_SplushEnd(GM_PASS); }
GM_HLE_INT (fn_2_961B0, A(0), IN_SIZE) { in_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_96310, A(0), IN_SIZE) { in_sinit(GM_PASS); }
GM_HLE_INT (fn_2_96890, A(0), IK_SIZE) { ik_build(GM_PASS); }
GM_HLE_VOID(fn_2_96900, A(0), IK_SIZE) { ik_40b0(GM_PASS); }
GM_HLE_INT (fn_2_96960, A(0), IK_SIZE) { ik_create(GM_PASS); }
GM_HLE_INT (fn_2_96AB0, A(0), IK_SIZE) { ik_execute(GM_PASS); }
GM_HLE_INT (fn_2_96B10, A(0), IK_SIZE) { ik_draw(GM_PASS); }
GM_HLE_INT (fn_2_96C20, A(0), IK_SIZE) { ik_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_96C30, A(0), IK_SIZE) { ik_createModel_43e0(GM_PASS); }
GM_HLE_VOID(fn_2_96CE0, A(0), IK_SIZE) { ik_4490(GM_PASS); }
GM_HLE_VOID(fn_2_96D60, A(0), IK_SIZE) { ik_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_96D70, A(0), IK_SIZE) { ik_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_96D80, A(0), IK_SIZE) { ik_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_96E30, A(0), IK_SIZE) { ik_initializeState_GetUpDemo(GM_PASS); }
GM_HLE_VOID(fn_2_96E40, A(0), IK_SIZE) { ik_finalizeState_GetUpDemo(GM_PASS); }
GM_HLE_VOID(fn_2_96E50, A(0), IK_SIZE) { ik_executeState_GetUpDemo(GM_PASS); }
GM_HLE_VOID(KeyLoopSet, A(0), IK_SIZE) { ik_initializeState_UpDemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_96EF0, A(0), IK_SIZE) { ik_finalizeState_UpDemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_96F00, A(0), IK_SIZE) { ik_executeState_UpDemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_96F44, A(0), IK_SIZE) { ik_noop_46f4(GM_PASS); }
GM_HLE_VOID(fn_2_96F50, A(0), IK_SIZE) { ik_initializeState_UIJumpDemo(GM_PASS); }
GM_HLE_VOID(fn_2_96F60, A(0), IK_SIZE) { ik_finalizeState_UIJumpDemo(GM_PASS); }
GM_HLE_VOID(fn_2_96F70, A(0), IK_SIZE) { ik_executeState_UIJumpDemo(GM_PASS); }
GM_HLE_INT (fn_2_97070, A(0), IK_SIZE) { ik_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_970F0, A(0), IK_SIZE) { ik_sinit(GM_PASS); }
GM_HLE_INT (fn_2_975B0, A(0), IR_SIZE) { ir_build(GM_PASS); }
GM_HLE_INT (fn_2_97600, A(0), IR_SIZE) { ir_create(GM_PASS); }
GM_HLE_INT (fn_2_97630, A(0), IR_SIZE) { ir_execute(GM_PASS); }
GM_HLE_INT (fn_2_97640, A(0), IR_SIZE) { ir_draw(GM_PASS); }
GM_HLE_VOID(fn_2_97650, A(0), IR_SIZE) { ir_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_97660, A(0), IR_SIZE) { ir_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_97670, A(0), IR_SIZE) { ir_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_976D0, A(0), JCA_SIZE) { jca_build(GM_PASS); }
GM_HLE_VOID(fn_2_97700, A(0), JCA_SIZE) { jca_stateIfE484_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_97710, A(0), JCA_SIZE) { jca_noop_4ec0(GM_PASS); }
GM_HLE_VOID(fn_2_97720, A(0), JCA_SIZE) { jca_ctor(GM_PASS); }
GM_HLE_INT (fn_2_97760, A(0), JCA_SIZE) { jca_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_977C0, A(0), JCA_SIZE) { jca_4f70(GM_PASS); }
GM_HLE_VOID(fn_2_97A60, A(0), JCA_SIZE) { jca_5210(GM_PASS); }
GM_HLE_VOID(fn_2_97A70, A(0), JCA_SIZE) { jca_5220(GM_PASS); }
GM_HLE_VOID(fn_2_97A80, A(0), JCA_SIZE) { jca_5230(GM_PASS); }
GM_HLE_INT (fn_2_97AA0, A(0), JCA_SIZE) { jca_draw(GM_PASS); }
GM_HLE_INT (fn_2_97AD0, A(0), JCA_SIZE) { jca_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_97B10, A(0), JCA_SIZE) { jca_52c0(GM_PASS); }
GM_HLE_INT (fn_2_97BE0, A(0), JCA_SIZE) { jca_5390(GM_PASS); }
GM_HLE_INT (fn_2_97CA0, A(0), JCA_SIZE) { jca_5450(GM_PASS); }
GM_HLE_VOID(fn_2_97DF0, A(0), JCA_SIZE) { jca_55a0(GM_PASS); }
GM_HLE_VOID(fn_2_97F40, A(0), JCA_SIZE) { jca_56f0(GM_PASS); }
GM_HLE_VOID(fn_2_97F60, A(0), JCA_SIZE) { jca_5710(GM_PASS); }
GM_HLE_VOID(fn_2_97F70, A(0), JCA_SIZE) { jca_5720(GM_PASS); }
GM_HLE_VOID(fn_2_98070, A(0), JCA_SIZE) { jca_5820(GM_PASS); }
GM_HLE_VOID(fn_2_980B0, A(0), JCA_SIZE) { jca_thunk_5860(GM_PASS); }
GM_HLE_VOID(fn_2_980C0, A(0), JCA_SIZE) { jca_thunk_5870(GM_PASS); }
GM_HLE_VOID(fn_2_980D0, A(0), JCA_SIZE) { jca_setAnim_5880(GM_PASS); }
GM_HLE_VOID(fn_2_98210, A(0), JCA_SIZE) { jca_noop_59c0(GM_PASS); }
GM_HLE_VOID(fn_2_98220, A(0), JCA_SIZE) { jca_59d0(GM_PASS); }
GM_HLE_INT (fn_2_98430, A(0), JCA_SIZE) { jca_5be0(GM_PASS); }
GM_HLE_VOID(fn_2_98460, A(0), JCA_SIZE) { jca_5c10(GM_PASS); }
GM_HLE_VOID(fn_2_98480, A(0), JCA_SIZE) { jca_5c30(GM_PASS); }
GM_HLE_INT (fn_2_98490, A(0), JCA_SIZE) { jca_5c40(GM_PASS); }
GM_HLE_VOID(fn_2_984A0, A(0), JCA_SIZE) { jca_5c50(GM_PASS); }
GM_HLE_VOID(fn_2_98530, A(0), JCA_SIZE) { jca_noop_5ce0(GM_PASS); }
GM_HLE_VOID(fn_2_98540, A(0), JCA_SIZE) { jca_5cf0(GM_PASS); }
GM_HLE_VOID(fn_2_987F0, A(0), JCA_SIZE) { jca_5fa0(GM_PASS); }
GM_HLE_INT (fn_2_98800, A(0), JCA_SIZE) { jca_5fb0(GM_PASS); }
GM_HLE_VOID(fn_2_98810, A(0), JCA_SIZE) { jca_playSound_5fc0(GM_PASS); }
GM_HLE_VOID(fn_2_98860, A(0), JCA_SIZE) { jca_6010(GM_PASS); }
GM_HLE_VOID(fn_2_98870, A(0), JCA_SIZE) { jca_6020(GM_PASS); }
GM_HLE_VOID(fn_2_988A0, A(0), JCA_SIZE) { jca_noop_6050(GM_PASS); }
GM_HLE_INT (fn_2_988B0, A(0), JCA_SIZE) { jca_6060(GM_PASS); }
GM_HLE_INT (fn_2_988C0, A(0), JCA_SIZE) { jca_6070(GM_PASS); }
GM_HLE_INT (fn_2_988D0, A(0), JCA_SIZE) { jca_6080(GM_PASS); }
GM_HLE_INT (fn_2_988E0, A(0), JCA_SIZE) { jca_6090(GM_PASS); }
GM_HLE_VOID(fn_2_988F0, A(0), JCA_SIZE) { jca_60a0(GM_PASS); }
GM_HLE_INT (fn_2_98900, A(0), JCA_SIZE) { jca_60b0(GM_PASS); }
GM_HLE_INT (fn_2_98960, A(0), JCA_SIZE) { jca_6110(GM_PASS); }
GM_HLE_VOID(fn_2_98970, A(0), JCA_SIZE) { jca_6120(GM_PASS); }
GM_HLE_VOID(fn_2_98980, A(0), JCA_SIZE) { jca_6130(GM_PASS); }
GM_HLE_INT (fn_2_98990, A(0), JCA_SIZE) { jca_6140(GM_PASS); }
GM_HLE_VOID(fn_2_989B0, A(0), JCA_SIZE) { jca_6160(GM_PASS); }
GM_HLE_VOID(fn_2_989C0, A(0), JCA_SIZE) { jca_6170(GM_PASS); }
GM_HLE_VOID(fn_2_989D0, A(0), JCA_SIZE) { jca_6180(GM_PASS); }
GM_HLE_VOID(fn_2_989E0, A(0), JCA_SIZE) { jca_6190(GM_PASS); }
GM_HLE_VOID(fn_2_989F0, A(0), JCA_SIZE) { jca_61a0(GM_PASS); }
GM_HLE_VOID(fn_2_98A00, A(0), JCA_SIZE) { jca_61b0(GM_PASS); }
GM_HLE_VOID(fn_2_98A10, A(0), JCA_SIZE) { jca_61c0(GM_PASS); }
GM_HLE_VOID(fn_2_98A20, A(0), JCA_SIZE) { jca_61d0(GM_PASS); }
GM_HLE_INT (fn_2_98A30, A(0), JCA_SIZE) { jca_61e0(GM_PASS); }
GM_HLE_INT (fn_2_98A40, A(0), JCA_SIZE) { jca_61f0(GM_PASS); }
GM_HLE_INT (fn_2_98AF0, A(0), JCA_SIZE) { jca_62a0(GM_PASS); }
GM_HLE_VOID(fn_2_98B00, A(0), JCA_SIZE) { jca_sinit(GM_PASS); }
GM_HLE_INT (fn_2_98E80, A(0), JCA_SIZE) { jca_6630(GM_PASS); }
GM_HLE_INT (fn_2_98E90, A(0), JCA_SIZE) { jca_6640(GM_PASS); }
GM_HLE_INT (fn_2_98EA0, A(0), JCA_SIZE) { jca_6650(GM_PASS); }
GM_HLE_VOID(fn_2_99190, A(0), JCB_SIZE) { jcb_build(GM_PASS); }
GM_HLE_VOID(fn_2_991C0, A(0), JCB_SIZE) { jcb_ctor(GM_PASS); }
GM_HLE_INT (fn_2_99200, A(0), JCB_SIZE) { jcb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_99260, A(0), JCB_SIZE) { jcb_6a10(GM_PASS); }
GM_HLE_VOID(fn_2_995D0, A(0), JCB_SIZE) { jcb_6d80(GM_PASS); }
GM_HLE_INT (fn_2_997B0, A(0), JCB_SIZE) { jcb_draw(GM_PASS); }
GM_HLE_INT (fn_2_997E0, A(0), JCB_SIZE) { jcb_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_99820, A(0), JCB_SIZE) { jcb_6fd0(GM_PASS); }
GM_HLE_INT (fn_2_99910, A(0), JCB_SIZE) { jcb_70c0(GM_PASS); }
GM_HLE_INT (fn_2_99A40, A(0), JCB_SIZE) { jcb_71f0(GM_PASS); }
GM_HLE_INT (fn_2_99AE0, A(0), JCB_SIZE) { jcb_7290(GM_PASS); }
GM_HLE_INT (fn_2_99BA0, A(0), JCB_SIZE) { jcb_7350(GM_PASS); }
GM_HLE_VOID(fn_2_99D10, A(0), JCB_SIZE) { jcb_74c0(GM_PASS); }
GM_HLE_INT (fn_2_99E60, A(0), JCB_SIZE) { jcb_7610(GM_PASS); }
GM_HLE_INT (fn_2_99E90, A(0), JCB_SIZE) { jcb_7640(GM_PASS); }
GM_HLE_INT (fn_2_99EC0, A(0), JCB_SIZE) { jcb_7670(GM_PASS); }
GM_HLE_INT (fn_2_9A020, A(0), JCB_SIZE) { jcb_77d0(GM_PASS); }
GM_HLE_INT (fn_2_9A050, A(0), JCB_SIZE) { jcb_7800(GM_PASS); }
GM_HLE_INT (fn_2_9A110, A(0), JCB_SIZE) { jcb_78c0(GM_PASS); }
GM_HLE_INT (fn_2_9A170, A(0), JCB_SIZE) { jcb_7920(GM_PASS); }
GM_HLE_VOID(fn_2_9A1E0, A(0), JCB_SIZE) { jcb_7990(GM_PASS); }
GM_HLE_INT (fn_2_9A250, A(0), JCB_SIZE) { jcb_7a00(GM_PASS); }
GM_HLE_VOID(fn_2_9A310, A(0), JCB_SIZE) { jcb_7ac0(GM_PASS); }
GM_HLE_VOID(fn_2_9A400, A(0), JCB_SIZE) { jcb_7bb0(GM_PASS); }
GM_HLE_VOID(fn_2_9A4D0, A(0), JCB_SIZE) { jcb_7c80(GM_PASS); }
GM_HLE_INT (fn_2_9A560, A(0), JCB_SIZE) { jcb_7d10(GM_PASS); }
GM_HLE_INT (fn_2_9A5C0, A(0), JCB_SIZE) { jcb_7d70(GM_PASS); }
GM_HLE_INT (fn_2_9A6B0, A(0), JCB_SIZE) { jcb_7e60(GM_PASS); }
GM_HLE_INT (fn_2_9A7D0, A(0), JCB_SIZE) { jcb_7f80(GM_PASS); }
GM_HLE_VOID(fn_2_9A7F0, A(0), JCB_SIZE) { jcb_7fa0(GM_PASS); }
GM_HLE_VOID(fn_2_9A820, A(0), JCB_SIZE) { jcb_7fd0(GM_PASS); }
GM_HLE_VOID(fn_2_9A8E0, A(0), JCB_SIZE) { jcb_8090(GM_PASS); }
GM_HLE_VOID(fn_2_9A900, A(0), JCB_SIZE) { jcb_80b0(GM_PASS); }
GM_HLE_VOID(fn_2_9A910, A(0), JCB_SIZE) { jcb_80c0(GM_PASS); }
GM_HLE_VOID(fn_2_9A9E0, A(0), JCB_SIZE) { jcb_playSound_8190(GM_PASS); }
GM_HLE_VOID(fn_2_9AB80, A(0), JCB_SIZE) { jcb_8330(GM_PASS); }
GM_HLE_VOID(fn_2_9ABB0, A(0), JCB_SIZE) { jcb_8360(GM_PASS); }
GM_HLE_VOID(fn_2_9ABC0, A(0), JCB_SIZE) { jcb_8370(GM_PASS); }
GM_HLE_VOID(fn_2_9AC00, A(0), JCB_SIZE) { jcb_thunk_83b0(GM_PASS); }
GM_HLE_VOID(fn_2_9AC10, A(0), JCB_SIZE) { jcb_83c0(GM_PASS); }
GM_HLE_VOID(fn_2_9ACC0, A(0), JCB_SIZE) { jcb_setAnim_8470(GM_PASS); }
GM_HLE_VOID(fn_2_9ADF0, A(0), JCB_SIZE) { jcb_noop_85a0(GM_PASS); }
GM_HLE_VOID(fn_2_9AE00, A(0), JCB_SIZE) { jcb_85b0(GM_PASS); }
GM_HLE_VOID(fn_2_9B0B0, A(0), JCB_SIZE) { jcb_8860(GM_PASS); }
GM_HLE_VOID(fn_2_9B0D0, A(0), JCB_SIZE) { jcb_8880(GM_PASS); }
GM_HLE_VOID(fn_2_9B0E0, A(0), JCB_SIZE) { jcb_8890(GM_PASS); }
GM_HLE_VOID(fn_2_9B1F0, A(0), JCB_SIZE) { jcb_noop_89a0(GM_PASS); }
GM_HLE_VOID(fn_2_9B200, A(0), JCB_SIZE) { jcb_89b0(GM_PASS); }
GM_HLE_VOID(fn_2_9B530, A(0), JCB_SIZE) { jcb_initializeState_AlignMove(GM_PASS); }
GM_HLE_VOID(fn_2_9B620, A(0), JCB_SIZE) { jcb_finalizeState_AlignMove(GM_PASS); }
GM_HLE_VOID(fn_2_9B630, A(0), JCB_SIZE) { jcb_executeState_AlignMove(GM_PASS); }
GM_HLE_VOID(fn_2_9BBC0, A(0), JCB_SIZE) { jcb_initializeState_EscapeMove(GM_PASS); }
GM_HLE_VOID(fn_2_9BCF0, A(0), JCB_SIZE) { jcb_finalizeState_EscapeMove(GM_PASS); }
GM_HLE_VOID(fn_2_9BD00, A(0), JCB_SIZE) { jcb_executeState_EscapeMove(GM_PASS); }
GM_HLE_VOID(fn_2_9C050, A(0), JCB_SIZE) { jcb_initializeState_Thrust(GM_PASS); }
GM_HLE_VOID(fn_2_9C190, A(0), JCB_SIZE) { jcb_finalizeState_Thrust(GM_PASS); }
GM_HLE_VOID(fn_2_9C1A0, A(0), JCB_SIZE) { jcb_executeState_Thrust(GM_PASS); }
GM_HLE_VOID(fn_2_9C500, A(0), JCB_SIZE) { jcb_initializeState_ThrustOnNoDmg(GM_PASS); }
GM_HLE_VOID(fn_2_9C650, A(0), JCB_SIZE) { jcb_finalizeState_ThrustOnNoDmg(GM_PASS); }
GM_HLE_VOID(fn_2_9C660, A(0), JCB_SIZE) { jcb_executeState_ThrustOnNoDmg(GM_PASS); }
GM_HLE_VOID(fn_2_9C950, A(0), JCB_SIZE) { jcb_a100(GM_PASS); }
GM_HLE_VOID(fn_2_9CA30, A(0), JCB_SIZE) { jcb_thunk_a1e0(GM_PASS); }
GM_HLE_VOID(fn_2_9CA40, A(0), JCB_SIZE) { jcb_a1f0(GM_PASS); }
GM_HLE_INT (fn_2_9CF30, A(0), JCB_SIZE) { jcb_a6e0(GM_PASS); }
GM_HLE_VOID(fn_2_9CF40, A(0), JCB_SIZE) { jcb_a6f0(GM_PASS); }
GM_HLE_INT (fn_2_9CF50, A(0), JCB_SIZE) { jcb_a700(GM_PASS); }
GM_HLE_VOID(fn_2_9CF60, A(0), JCB_SIZE) { jcb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_9D670, A(0), JCB_SIZE) { jcb_ae20(GM_PASS); }
GM_HLE_INT (fn_2_9D750, A(0), JCB_SIZE) { jcb_af00(GM_PASS); }
GM_HLE_INT (fn_2_9D760, A(0), JCB_SIZE) { jcb_af10(GM_PASS); }
GM_HLE_INT (fn_2_9D770, A(0), JCB_SIZE) { jcb_af20(GM_PASS); }
GM_HLE_INT (fn_2_9D780, A(0), JCB_SIZE) { jcb_af30(GM_PASS); }
GM_HLE_VOID(fn_2_9DA70, A(0), JCC_SIZE) { jcc_build(GM_PASS); }
GM_HLE_VOID(fn_2_9DAA0, A(0), JCC_SIZE) { jcc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_9DB10, A(0), JCC_SIZE) { jcc_mvtF580_dtor(GM_PASS); }
GM_HLE_INT (fn_2_9DB50, A(0), JCC_SIZE) { jcc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_9DBC0, A(0), JCC_SIZE) { jcc_createModel_b370(GM_PASS); }
GM_HLE_INT (fn_2_9DE10, A(0), JCC_SIZE) { jcc_b5c0(GM_PASS); }
GM_HLE_VOID(fn_2_9E050, A(0), JCC_SIZE) { jcc_b800(GM_PASS); }
GM_HLE_VOID(fn_2_9E070, A(0), JCC_SIZE) { jcc_calcModel_b820(GM_PASS); }
GM_HLE_INT (fn_2_9E170, A(0), JCC_SIZE) { jcc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_9E1A0, A(0), JCC_SIZE) { jcc_b950(GM_PASS); }
GM_HLE_INT (fn_2_9E250, A(0), JCC_SIZE) { jcc_ba00(GM_PASS); }
GM_HLE_INT (fn_2_9E2B0, A(0), JCC_SIZE) { jcc_ba60(GM_PASS); }
GM_HLE_INT (fn_2_9E350, A(0), JCC_SIZE) { jcc_bb00(GM_PASS); }
GM_HLE_VOID(fn_2_9E470, A(0), JCC_SIZE) { jcc_bc20(GM_PASS); }
GM_HLE_VOID(fn_2_9E4D0, A(0), JCC_SIZE) { jcc_bc80(GM_PASS); }
GM_HLE_INT (fn_2_9E5A0, A(0), JCC_SIZE) { jcc_bd50(GM_PASS); }
GM_HLE_VOID(fn_2_9E620, A(0), JCC_SIZE) { jcc_bdd0(GM_PASS); }
GM_HLE_VOID(fn_2_9E640, A(0), JCC_SIZE) { jcc_bdf0(GM_PASS); }
GM_HLE_VOID(fn_2_9E650, A(0), JCC_SIZE) { jcc_be00(GM_PASS); }
GM_HLE_VOID(fn_2_9E750, A(0), JCC_SIZE) { jcc_bf00(GM_PASS); }
GM_HLE_VOID(fn_2_9E760, A(0), JCC_SIZE) { jcc_bf10(GM_PASS); }
GM_HLE_VOID(fn_2_9E890, A(0), JCC_SIZE) { jcc_c040(GM_PASS); }
GM_HLE_INT (fn_2_9E910, A(0), JCC_SIZE) { jcc_c0c0(GM_PASS); }
GM_HLE_VOID(fn_2_9E9C0, A(0), JCC_SIZE) { jcc_c170(GM_PASS); }
GM_HLE_VOID(fn_2_9EA30, A(0), JCC_SIZE) { jcc_c1e0(GM_PASS); }
GM_HLE_VOID(fn_2_9EA70, A(0), JCC_SIZE) { jcc_thunk_c220(GM_PASS); }
GM_HLE_VOID(fn_2_9EA80, A(0), JCC_SIZE) { jcc_c230(GM_PASS); }
GM_HLE_VOID(fn_2_9EB10, A(0), JCC_SIZE) { jcc_setAnim_c2c0(GM_PASS); }
GM_HLE_VOID(fn_2_9EC70, A(0), JCC_SIZE) { jcc_noop_c420(GM_PASS); }
GM_HLE_VOID(fn_2_9EC80, A(0), JCC_SIZE) { jcc_c430(GM_PASS); }
GM_HLE_VOID(fn_2_9EF30, A(0), JCC_SIZE) { jcc_c6e0(GM_PASS); }
GM_HLE_VOID(fn_2_9EF50, A(0), JCC_SIZE) { jcc_c700(GM_PASS); }
GM_HLE_VOID(fn_2_9EF60, A(0), JCC_SIZE) { jcc_c710(GM_PASS); }
GM_HLE_VOID(fn_2_9F050, A(0), JCC_SIZE) { jcc_noop_c800(GM_PASS); }
GM_HLE_VOID(fn_2_9F060, A(0), JCC_SIZE) { jcc_c810(GM_PASS); }
GM_HLE_VOID(fn_2_9F420, A(0), JCC_SIZE) { jcc_cbd0(GM_PASS); }
GM_HLE_INT (fn_2_9F430, A(0), JCC_SIZE) { jcc_cbe0(GM_PASS); }
GM_HLE_VOID(fn_2_9F440, A(0), JCC_SIZE) { jcc_initializeState_BombardReady(GM_PASS); }
GM_HLE_VOID(fn_2_9F510, A(0), JCC_SIZE) { jcc_finalizeState_BombardReady(GM_PASS); }
GM_HLE_VOID(fn_2_9F520, A(0), JCC_SIZE) { jcc_executeState_BombardReady(GM_PASS); }
GM_HLE_INT (fn_2_9F8A0, A(0), JCC_SIZE) { jcc_d050(GM_PASS); }
GM_HLE_VOID(fn_2_9F8B0, A(0), JCC_SIZE) { jcc_initializeState_LargeBombardReady(GM_PASS); }
GM_HLE_VOID(fn_2_9F980, A(0), JCC_SIZE) { jcc_finalizeState_LargeBombardReady(GM_PASS); }
GM_HLE_VOID(fn_2_9F990, A(0), JCC_SIZE) { jcc_executeState_LargeBombardReady(GM_PASS); }
GM_HLE_VOID(fn_2_9FD80, A(0), JCC_SIZE) { jcc_initializeState_Bombard(GM_PASS); }
GM_HLE_VOID(fn_2_9FD90, A(0), JCC_SIZE) { jcc_finalizeState_Bombard(GM_PASS); }
GM_HLE_VOID(fn_2_9FDE0, A(0), JCC_SIZE) { jcc_executeState_Bombard(GM_PASS); }
GM_HLE_VOID(fn_2_9FF70, A(0), JCC_SIZE) { jcc_setAnim_d720(GM_PASS); }
GM_HLE_VOID(fn_2_A0100, A(0), JCC_SIZE) { jcc_d8b0(GM_PASS); }
GM_HLE_VOID(fn_2_A0170, A(0), JCC_SIZE) { jcc_d920(GM_PASS); }
GM_HLE_VOID(fn_2_A0530, A(0), JCC_SIZE) { jcc_dce0(GM_PASS); }
GM_HLE_VOID(fn_2_A0610, A(0), JCC_SIZE) { jcc_noop_ddc0(GM_PASS); }
GM_HLE_VOID(fn_2_A0620, A(0), JCC_SIZE) { jcc_ddd0(GM_PASS); }
GM_HLE_VOID(fn_2_A08D0, A(0), JCC_SIZE) { jcc_mvtF580_C(GM_PASS); }
GM_HLE_VOID(fn_2_A09B0, A(0), JCC_SIZE) { jcc_e160(GM_PASS); }
GM_HLE_VOID(fn_2_A09C0, A(0), JCC_SIZE) { jcc_e170(GM_PASS); }
GM_HLE_VOID(fn_2_A09D0, A(0), JCC_SIZE) { jcc_e180(GM_PASS); }
GM_HLE_INT (fn_2_A09E0, A(0), JCC_SIZE) { jcc_e190(GM_PASS); }
GM_HLE_INT (fn_2_A09F0, A(0), JCC_SIZE) { jcc_e1a0(GM_PASS); }
GM_HLE_VOID(fn_2_A0A00, A(0), JCC_SIZE) { jcc_e1b0(GM_PASS); }
GM_HLE_VOID(fn_2_A0A10, A(0), JCC_SIZE) { jcc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_A1170, A(0), JCC_SIZE) { jcc_e920(GM_PASS); }
GM_HLE_INT (fn_2_A1180, A(0), JCC_SIZE) { jcc_e930(GM_PASS); }
GM_HLE_INT (fn_2_A1190, A(0), JCC_SIZE) { jcc_e940(GM_PASS); }
GM_HLE_INT (fn_2_A11A0, A(0), JCC_SIZE) { jcc_e950(GM_PASS); }
GM_HLE_INT (fn_2_A11B0, A(0), JCC_SIZE) { jcc_e960(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj06)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-06.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O6_SCRATCH          0x80380000u
#define O6_SCRATCH_LEN      0x2000
#define O6_S_PTR            (O6_SCRATCH + 0x1FF0)
#define O6_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O6_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O6_LOWMEM_LEN       0x20000
static const gm_test_t o6_tests[] = {
    GM_TEST(fn_2_900E0, 0, ""), GM_TEST(fn_2_900F0, 0, ""), GM_TEST(fn_2_90100, 0, ""), GM_TEST(fn_2_90110, 0, ""),
    GM_TEST(fn_2_90120, 0, ""), GM_TEST(fn_2_90BC0, 0, ""), GM_TEST(fn_2_90CC0, 0, ""), GM_TEST(fn_2_91040, 0, ""),
    GM_TEST(fn_2_915D0, 0, ""), GM_TEST(fn_2_919F0, 0, ""), GM_TEST(fn_2_91B10, 0, "P"), GM_TEST(fn_2_91B80, 0, "P"),
    GM_TEST(fn_2_91E60, 0, ""), GM_TEST(fn_2_91EE0, 0, "ii"), GM_TEST(fn_2_91F00, 0, "i"), GM_TEST(fn_2_91F70, 0, ""),
    GM_TEST(fn_2_91F80, 0, ""), GM_TEST(fn_2_92030, 0, ""), GM_TEST(fn_2_92040, 0, ""), GM_TEST(fn_2_920F0, 0, ""),
    GM_TEST(fn_2_92100, 0, ""), GM_TEST(fn_2_921B0, 0, ""), GM_TEST(fn_2_921C0, 0, ""), GM_TEST(fn_2_921E0, 0, ""),
    GM_TEST(fn_2_92E74, 0, ""), GM_TEST(fn_2_92EB4, 0, ""), GM_TEST(fn_2_92EF4, 0, ""), GM_TEST(fn_2_92FB0, 0, ""),
    GM_TEST(fn_2_93060, 0, ""), GM_TEST(fn_2_93A70, 0, ""), GM_TEST(fn_2_94070, 0, ""), GM_TEST(fn_2_940D0, 0, "i"),
    GM_TEST(fn_2_940F0, 0, ""), GM_TEST(fn_2_94114, 0, ""), GM_TEST(fn_2_94130, 0, ""), GM_TEST(fn_2_94B70, 0, ""),
    GM_TEST(fn_2_94FC0, 0, ""), GM_TEST(fn_2_95050, 0, "P"), GM_TEST(fn_2_954A0, 0, ""), GM_TEST(fn_2_955D0, 0, ""),
    GM_TEST(fn_2_955E0, 0, "P"), GM_TEST(fn_2_95640, 0, ""), GM_TEST(fn_2_95850, 0, "i"), GM_TEST(fn_2_95AF0, 0, ""),
    GM_TEST(fn_2_95CA0, 0, "Pi"), GM_TEST(fn_2_95CD0, 0, ""), GM_TEST(fn_2_95FC0, 0, ""), GM_TEST(fn_2_96C20, 0, ""),
    GM_TEST(fn_2_96D60, 0, ""), GM_TEST(fn_2_96D70, 0, ""), GM_TEST(fn_2_96E30, 0, "i"), GM_TEST(fn_2_96E40, 0, ""),
    GM_TEST(fn_2_96EF0, 0, ""), GM_TEST(fn_2_96F44, 0, ""), GM_TEST(fn_2_96F60, 0, ""), GM_TEST(fn_2_97630, 0, ""),
    GM_TEST(fn_2_97640, 0, ""), GM_TEST(fn_2_97650, 0, ""), GM_TEST(fn_2_97660, 0, ""), GM_TEST(fn_2_97710, 0, ""),
    GM_TEST(fn_2_97F40, 0, "P"), GM_TEST(fn_2_97F60, 0, ""), GM_TEST(fn_2_98210, 0, ""), GM_TEST(fn_2_98460, 0, ""),
    GM_TEST(fn_2_98480, 0, ""), GM_TEST(fn_2_98490, 0, ""), GM_TEST(fn_2_98530, 0, ""), GM_TEST(fn_2_987F0, 0, ""),
    GM_TEST(fn_2_98800, 0, ""), GM_TEST(fn_2_98860, 0, ""), GM_TEST(fn_2_988A0, 0, ""), GM_TEST(fn_2_988B0, 0, ""),
    GM_TEST(fn_2_988C0, 0, ""), GM_TEST(fn_2_988D0, 0, ""), GM_TEST(fn_2_988E0, 0, ""), GM_TEST(fn_2_988F0, 0, ""),
    GM_TEST(fn_2_98960, 0, ""), GM_TEST(fn_2_98970, 0, ""), GM_TEST(fn_2_98980, 0, ""), GM_TEST(fn_2_98990, 0, ""),
    GM_TEST(fn_2_989B0, 0, ""), GM_TEST(fn_2_989C0, 0, ""), GM_TEST(fn_2_989D0, 0, ""), GM_TEST(fn_2_989E0, 0, ""),
    GM_TEST(fn_2_989F0, 0, ""), GM_TEST(fn_2_98A00, 0, ""), GM_TEST(fn_2_98A10, 0, ""), GM_TEST(fn_2_98A20, 0, ""),
    GM_TEST(fn_2_98A30, 0, ""), GM_TEST(fn_2_98AF0, 0, ""), GM_TEST(fn_2_98E80, 0, ""), GM_TEST(fn_2_98E90, 0, ""),
    GM_TEST(fn_2_98EA0, 0, ""), GM_TEST(fn_2_99E60, 0, ""), GM_TEST(fn_2_99E90, 0, ""), GM_TEST(fn_2_9A020, 0, "i"),
    GM_TEST(fn_2_9A7D0, 0, ""), GM_TEST(fn_2_9A7F0, 0, "iP"), GM_TEST(fn_2_9A8E0, 0, "P"), GM_TEST(fn_2_9ABB0, 0, "i"),
    GM_TEST(fn_2_9ADF0, 0, ""), GM_TEST(fn_2_9B0B0, 0, ""), GM_TEST(fn_2_9B0D0, 0, ""), GM_TEST(fn_2_9B1F0, 0, ""),
    GM_TEST(fn_2_9B620, 0, ""), GM_TEST(fn_2_9BCF0, 0, ""), GM_TEST(fn_2_9C190, 0, ""), GM_TEST(fn_2_9C650, 0, ""),
    GM_TEST(fn_2_9CF30, 0, ""), GM_TEST(fn_2_9CF40, 0, ""), GM_TEST(fn_2_9CF50, 0, ""), GM_TEST(fn_2_9D750, 0, ""),
    GM_TEST(fn_2_9D760, 0, ""), GM_TEST(fn_2_9D770, 0, ""), GM_TEST(fn_2_9D780, 0, ""), GM_TEST(fn_2_9E620, 0, "P"),
    GM_TEST(fn_2_9E750, 0, ""), GM_TEST(fn_2_9EC70, 0, ""), GM_TEST(fn_2_9EF30, 0, ""), GM_TEST(fn_2_9EF50, 0, ""),
    GM_TEST(fn_2_9F050, 0, ""), GM_TEST(fn_2_9F420, 0, ""), GM_TEST(fn_2_9F430, 0, ""), GM_TEST(fn_2_9F510, 0, ""),
    GM_TEST(fn_2_9F8A0, 0, ""), GM_TEST(fn_2_A0610, 0, ""), GM_TEST(fn_2_A09B0, 0, ""), GM_TEST(fn_2_A09C0, 0, ""),
    GM_TEST(fn_2_A09D0, 0, ""), GM_TEST(fn_2_A09E0, 0, ""), GM_TEST(fn_2_A09F0, 0, ""), GM_TEST(fn_2_A0A00, 0, ""),
    GM_TEST(fn_2_A1170, 0, ""), GM_TEST(fn_2_A1180, 0, ""), GM_TEST(fn_2_A1190, 0, ""), GM_TEST(fn_2_A11A0, 0, ""),
    GM_TEST(fn_2_A11B0, 0, ""),
};
static void o6_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O6_SCRATCH_LEN; a += 4)
        gm_set_u32(O6_SCRATCH + a, gm_rand() % 2 ? O6_SCRATCH + (gm_rand() % O6_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o6_arg(char k) {
    if (k == 'P') return O6_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o6_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj06")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O6_SCRATCH, O6_SCRATCH_LEN, O6_LOWMEM, O6_LOWMEM_LEN };
    const gm_selftest_t t = { "obj06", o6_tests, (int)(sizeof o6_tests / sizeof *o6_tests), 300, r, 2, o6_randomize, o6_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
