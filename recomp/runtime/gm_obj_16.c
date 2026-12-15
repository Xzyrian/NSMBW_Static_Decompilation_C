/* gm_obj_16.c - d_basesNP's stage-object units (linked 0x8089C8E0-0x808AC62F), the profiles built
 * at 0x8089C8E0-0x808AC3A0: daRotDokan_c (ROT_DOKAN), daRotDokanCannon_c (AC_ROT_DOKAN_CANNON),
 * daRotarionGhostParent_c (AC_ROTATION_GHOST_PARENT), daShipCannon_c (AC_SHIP_CANNON),
 * daShipGear_c (AC_SHIP_GEAR), daShipWindow_c (SHIP_WINDOW), daSinkdokanDown_c (SINKDOKAN_DOWN),
 * daSinkdokanLeft_c (SINKDOKAN_LEFT), daSinkdokanRight_c (SINKDOKAN_RIGHT), daSinkdokanUp_c
 * (SINKDOKAN_UP), daSlideBlock_c (SLIDE_BLOCK), daSlipPenguin2Glasses_c (SLIP_PENGUIN2_GLASSES),
 * daSlowQuickTag_c (SLOW_QUICK_TAG), daLightWater_c (AC_LIGHT_WATER), daSpana_c (SPANA),
 * daSpinWire_c (SPIN_WIRE), daStand_c (AC_STAND), daStrongBox_c (AC_STRONGBOX), daTagEnvsound_c
 * (TAG_ENVSOUND): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_obj-16.md). Functions that were in gm_bs_bases.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daShipWindow_c, daSinkdokanDown_c, daSinkdokanLeft_c, daSinkdokanRight_c,
 * daSinkdokanUp_c, daSlowQuickTag_c, daSpinWire_c, daTagEnvsound_c); the virtuals by their vtable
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

#define RD_SIZE             1280        /* daRotDokan_c */
#define RDC_SIZE            2568        /* daRotDokanCannon_c */
#define RGP_SIZE            1120        /* daRotarionGhostParent_c */
#define SC_SIZE             1632        /* daShipCannon_c */
#define SG_SIZE             1344        /* daShipGear_c */
#define SH_SIZE             976         /* daShipWindow_c */
#define SD_SIZE             1624        /* daSinkdokanDown_c */
#define SL_SIZE             1624        /* daSinkdokanLeft_c */
#define SR_SIZE             1624        /* daSinkdokanRight_c */
#define SU_SIZE             1624        /* daSinkdokanUp_c */
#define SB_SIZE             3552        /* daSlideBlock_c */
#define SPG_SIZE            1120        /* daSlipPenguin2Glasses_c */
#define SQT_SIZE            920         /* daSlowQuickTag_c */
#define LW_SIZE             1216        /* daLightWater_c */
#define SP_SIZE             1128        /* daSpana_c */
#define SPW_SIZE            1040        /* daSpinWire_c */
#define STA_SIZE            1304        /* daStand_c */
#define STR_SIZE            2312        /* daStrongBox_c */
#define TE_SIZE             1352        /* daTagEnvsound_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
#define AC_LAST_POS_X       184         /* dBaseActor_c: mVec3_c mLastPos (NSMBW-Decomp's member order) */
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
#define AC_MAX_FALL_SPEED   280         /* dBaseActor_c: float mMaxFallSpeed (NSMBW-Decomp's member order) */
#define AC_ACCEL_F          284         /* dBaseActor_c: float mAccelF (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAPYMNG_C_MPAUSEDISABLE 0x80429CD4u /* daPyMng_c::mPauseDisable */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DSTAGEACTORMGR_C_INSTANCE 0x80429D48u /* dStageActorMgr_c::instance */
#define D_8016A2F0          0x8016A2F0u /* (by use) */
#define D_8016A340          0x8016A340u /* (by use) */
#define D_803017D0          0x803017D0u /* (by use) */
#define D_80309CA8          0x80309CA8u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80429D08          0x80429D08u /* (by use) */
#define D_80429D18          0x80429D18u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_808A27D0          0x808A27D0u /* (by use) */
#define D_808A8AD0          0x808A8AD0u /* (by use) */
#define D_808AA150          0x808AA150u /* (by use) */
#define FN_RDC_9ED80        0x8089ED80u /* rdc_9ed80 (a function pointer) */
#define FN_SB_A5FE0         0x808A5FE0u /* sb_a5fe0 (a function pointer) */
#define FN_SB_A60D0         0x808A60D0u /* sb_a60d0 (a function pointer) */
#define FN_SB_A61C0         0x808A61C0u /* sb_a61c0 (a function pointer) */
#define FN_SG_A2390         0x808A2390u /* sg_a2390 (a function pointer) */
#define F_0                 0x8093AE9Cu /* 0f */
#define F_0_00390625        0x8093ACD4u /* 0.00390625f */
#define F_0_00390625_ADD0   0x8093ADD0u /* 0.00390625f */
#define F_0_00390625_AE30   0x8093AE30u /* 0.00390625f */
#define F_0_5               0x8093B270u /* 0.5f */
#define F_0_5_B4B0          0x8093B4B0u /* 0.5f */
#define F_0_6               0x8093B544u /* 0.6f */
#define F_0_AF60            0x8093AF60u /* 0f */
#define F_0_B274            0x8093B274u /* 0f */
#define F_0_B338            0x8093B338u /* 0f */
#define F_0_B378            0x8093B378u /* 0f */
#define F_0_B4A0            0x8093B4A0u /* 0f */
#define F_1                 0x8093ACD0u /* 1f */
#define F_16                0x8093AE80u /* 16f */
#define F_16_AF7C           0x8093AF7Cu /* 16f */
#define F_16_B190           0x8093B190u /* 16f */
#define F_1_5               0x8093B524u /* 1.5f */
#define F_1_ADA0            0x8093ADA0u /* 1f */
#define F_1_AE7C            0x8093AE7Cu /* 1f */
#define F_1_AF4C            0x8093AF4Cu /* 1f */
#define F_1_B238            0x8093B238u /* 1f */
#define F_1_B340            0x8093B340u /* 1f */
#define F_1_B4AC            0x8093B4ACu /* 1f */
#define F_20                0x8093B2E4u /* 20f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_266               0x8093B344u /* 266f */
#define F_28                0x8093ADACu /* 28f */
#define F_3                 0x8042BAC0u /* 3f */
#define F_4                 0x8093B4D0u /* 4f */
#define F_40                0x8093ADB8u /* 40f */
#define F_8                 0x8093AE8Cu /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_8_B33C            0x8093B33Cu /* 8f */
#define F_8_B4D4            0x8093B4D4u /* 8f */
#define F_M0_1875           0x8042B218u /* -0.1875f */
#define F_M0_1875_B4A8      0x8093B4A8u /* -0.1875f */
#define F_M256              0x8093B3D4u /* -256f */
#define F_M4_5              0x8042B21Cu /* -4.5f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define LW_BSS_F0C0         0x8099F0C0u /* (daLightWater_c's bss, by use) */
#define LW_DATA_BDC0        0x8097BDC0u /* (daLightWater_c's data, by use) */
#define LW_DATA_BF20        0x8097BF20u /* (daLightWater_c's data, by use) */
#define LW_PROFILE          0x8097BDB0u /* the profile AC_LIGHT_WATER (its build first) and the unit's data after it */
#define LW_SID_WAIT         0x8099F0D0u /* daLightWater_c StateID_Wait (sFStateID_c, its static init) */
#define LW_VTABLE           0x8097BDE8u /* daLightWater_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define RDC_BSS_EB78        0x8099EB78u /* (daRotDokanCannon_c's bss, by use) */
#define RDC_DATA_A710       0x8097A710u /* (daRotDokanCannon_c's data, by use) */
#define RDC_DATA_A778       0x8097A778u /* (daRotDokanCannon_c's data, by use) */
#define RDC_DATA_A98C       0x8097A98Cu /* (daRotDokanCannon_c's data, by use) */
#define RDC_MEMBER_VT_A868  0x8097A868u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define RDC_PROFILE         0x8097A6C8u /* the profile AC_ROT_DOKAN_CANNON (its build first) and the unit's data after it */
#define RDC_RO_AD58         0x8093AD58u /* (daRotDokanCannon_c's rodata, by use) */
#define RDC_SID_RETURNROTATIONMOVE 0x8099EC08u /* daRotDokanCannon_c StateID_ReturnRotationMove (sFStateID_c, its static init) */
#define RDC_SID_ROTATIONMOVE 0x8099EBC8u /* daRotDokanCannon_c StateID_RotationMove (sFStateID_c, its static init) */
#define RDC_SID_ROTATIONWAIT 0x8099EB88u /* daRotDokanCannon_c StateID_RotationWait (sFStateID_c, its static init) */
#define RDC_VTABLE          0x8097A788u /* daRotDokanCannon_c's vtable */
#define RD_BSS_E9B0         0x8099E9B0u /* (daRotDokan_c's bss, by use) */
#define RD_BSS_EA70         0x8099EA70u /* (daRotDokan_c's bss, by use) */
#define RD_BSS_EA78         0x8099EA78u /* (daRotDokan_c's bss, by use) */
#define RD_DATA_A690        0x8097A690u /* (daRotDokan_c's data, by use) */
#define RD_PROFILE          0x8097A4A8u /* the profile ROT_DOKAN (its build first) and the unit's data after it */
#define RD_RO_ACD0          0x8093ACD0u /* (daRotDokan_c's rodata, by use) */
#define RD_RO_AD00          0x8093AD00u /* (daRotDokan_c's rodata, by use) */
#define RD_RO_AD08          0x8093AD08u /* (daRotDokan_c's rodata, by use) */
#define RD_SID_TURN         0x8099EA40u /* daRotDokan_c StateID_Turn (sFStateID_c, its static init) */
#define RD_SID_WAIT         0x8099EA00u /* daRotDokan_c StateID_Wait (sFStateID_c, its static init) */
#define RD_VTABLE           0x8097A4F0u /* daRotDokan_c's vtable */
#define RGP_BSS_EC38        0x8099EC38u /* (daRotarionGhostParent_c's bss, by use) */
#define RGP_DATA_AC10       0x8097AC10u /* (daRotarionGhostParent_c's data, by use) */
#define RGP_PROFILE         0x8097A9C0u /* the profile AC_ROTATION_GHOST_PARENT (its build first) and the unit's data after it */
#define RGP_RO_AE40         0x8093AE40u /* (daRotarionGhostParent_c's rodata, by use) */
#define RGP_RO_AE48         0x8093AE48u /* (daRotarionGhostParent_c's rodata, by use) */
#define RGP_SID_ROTETIONBIGWAIT 0x8099ECC8u /* daRotarionGhostParent_c StateID_RotetionBigWait (sFStateID_c, its static init) */
#define RGP_SID_ROTETIONBIGZOOM 0x8099EC88u /* daRotarionGhostParent_c StateID_RotetionBigZoom (sFStateID_c, its static init) */
#define RGP_SID_ROTETIONSMALLWAIT 0x8099EC48u /* daRotarionGhostParent_c StateID_RotetionSmallWait (sFStateID_c, its static init) */
#define RGP_SID_ROTETIONSMALLZOOM 0x8099ED08u /* daRotarionGhostParent_c StateID_RotetionSmallZoom (sFStateID_c, its static init) */
#define RGP_VTABLE          0x8097A9D0u /* daRotarionGhostParent_c's vtable */
#define SB_BSS_EE78         0x8099EE78u /* (daSlideBlock_c's bss, by use) */
#define SB_DATA_BA1C        0x8097BA1Cu /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C3E8        0x8095C3E8u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C3F8        0x8095C3F8u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C408        0x8095C408u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C418        0x8095C418u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C428        0x8095C428u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C438        0x8095C438u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C448        0x8095C448u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C458        0x8095C458u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_C468        0x8095C468u /* (daSlideBlock_c's data, by use) */
#define SB_DATA_FDD0        0x8094FDD0u /* (daSlideBlock_c's data, by use) */
#define SB_PROFILE          0x8097B5F0u /* the profile SLIDE_BLOCK (its build first) and the unit's data after it */
#define SB_RO_B238          0x8093B238u /* (daSlideBlock_c's rodata, by use) */
#define SB_SID_BREAK        0x8099EF50u /* daSlideBlock_c StateID_Break (sFStateID_c, its static init) */
#define SB_SID_CARRY        0x8099EED0u /* daSlideBlock_c StateID_Carry (sFStateID_c, its static init) */
#define SB_SID_MELT         0x8099F010u /* daSlideBlock_c StateID_Melt (sFStateID_c, its static init) */
#define SB_SID_THROW        0x8099EF10u /* daSlideBlock_c StateID_Throw (sFStateID_c, its static init) */
#define SB_SID_WAIT         0x8099EE90u /* daSlideBlock_c StateID_Wait (sFStateID_c, its static init) */
#define SB_VTABLE           0x8097B618u /* daSlideBlock_c's vtable */
#define SCENE_HALF          0x80428730u /* u16 beside dScene_c::m_nowScene (by use) */
#define SC_BSS_ED38         0x8099ED38u /* (daShipCannon_c's bss, by use) */
#define SC_DATA_AC54        0x8097AC54u /* (daShipCannon_c's data, by use) */
#define SC_DATA_AC68        0x8097AC68u /* (daShipCannon_c's data, by use) */
#define SC_DATA_AC80        0x8097AC80u /* (daShipCannon_c's data, by use) */
#define SC_DATA_ACA8        0x8097ACA8u /* (daShipCannon_c's data, by use) */
#define SC_DATA_AEF4        0x8097AEF4u /* (daShipCannon_c's data, by use) */
#define SC_MEMBER_VT_AD98   0x8097AD98u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define SC_PROFILE          0x8097AC48u /* the profile AC_SHIP_CANNON (its build first) and the unit's data after it */
#define SC_RO_AE58          0x8093AE58u /* (daShipCannon_c's rodata, by use) */
#define SC_RO_AE70          0x8093AE70u /* (daShipCannon_c's rodata, by use) */
#define SC_RO_AF10          0x8093AF10u /* (daShipCannon_c's rodata, by use) */
#define SC_RO_AF18          0x8093AF18u /* (daShipCannon_c's rodata, by use) */
#define SC_RO_AF20          0x8093AF20u /* (daShipCannon_c's rodata, by use) */
#define SC_SID_RETURNROTATIONMOVE 0x8099EE08u /* daShipCannon_c StateID_ReturnRotationMove (sFStateID_c, its static init) */
#define SC_SID_ROTATIONMOVE 0x8099EDC8u /* daShipCannon_c StateID_RotationMove (sFStateID_c, its static init) */
#define SC_SID_ROTATIONWAIT 0x8099ED88u /* daShipCannon_c StateID_RotationWait (sFStateID_c, its static init) */
#define SC_SID_WAIT         0x8099ED48u /* daShipCannon_c StateID_Wait (sFStateID_c, its static init) */
#define SC_VTABLE           0x8097ACB8u /* daShipCannon_c's vtable */
#define SD_RO_AF78          0x8093AF78u /* (daSinkdokanDown_c's rodata, by use) */
#define SD_VTABLE           0x8097B1E0u /* daSinkdokanDown_c's vtable */
#define SG_BSS_EE38         0x8099EE38u /* (daShipGear_c's bss, by use) */
#define SG_DATA_B0A8        0x8097B0A8u /* (daShipGear_c's data, by use) */
#define SG_PROFILE          0x8097AF28u /* the profile AC_SHIP_GEAR (its build first) and the unit's data after it */
#define SG_RO_AF30          0x8093AF30u /* (daShipGear_c's rodata, by use) */
#define SG_SID_MOVE         0x8099EE48u /* daShipGear_c StateID_Move (sFStateID_c, its static init) */
#define SG_VTABLE           0x8097AF88u /* daShipGear_c's vtable */
#define SH_VTABLE           0x8097B0F0u /* daShipWindow_c's vtable */
#define SL_RO_B028          0x8093B028u /* (daSinkdokanLeft_c's rodata, by use) */
#define SL_VTABLE           0x8097B2E8u /* daSinkdokanLeft_c's vtable */
#define SPG_BSS_F040        0x8099F040u /* (daSlipPenguin2Glasses_c's bss, by use) */
#define SPG_DATA_BC9C       0x8097BC9Cu /* (daSlipPenguin2Glasses_c's data, by use) */
#define SPG_PROFILE         0x8097BAE0u /* the profile SLIP_PENGUIN2_GLASSES (its build first) and the unit's data after it */
#define SPG_RO_B2F8         0x8093B2F8u /* (daSlipPenguin2Glasses_c's rodata, by use) */
#define SPG_RO_B320         0x8093B320u /* (daSlipPenguin2Glasses_c's rodata, by use) */
#define SPG_SID_HOLD        0x8099F050u /* daSlipPenguin2Glasses_c StateID_Hold (sFStateID_c, its static init) */
#define SPG_SID_RELEASE     0x8099F090u /* daSlipPenguin2Glasses_c StateID_Release (sFStateID_c, its static init) */
#define SPG_VTABLE          0x8097BB20u /* daSlipPenguin2Glasses_c's vtable */
#define SPW_DATA_C1C8       0x8097C1C8u /* (daSpinWire_c's data, by use) */
#define SPW_RO_B3C8         0x8093B3C8u /* (daSpinWire_c's rodata, by use) */
#define SPW_VTABLE          0x8097C200u /* daSpinWire_c's vtable */
#define SP_BSS_F100         0x8099F100u /* (daSpana_c's bss, by use) */
#define SP_DATA_C180        0x8097C180u /* (daSpana_c's data, by use) */
#define SP_PROFILE          0x8097BF58u /* the profile SPANA (its build first) and the unit's data after it */
#define SP_RO_B348          0x8093B348u /* (daSpana_c's rodata, by use) */
#define SP_SID_MOVE         0x8099F150u /* daSpana_c StateID_Move (sFStateID_c, its static init) */
#define SP_SID_WAIT         0x8099F110u /* daSpana_c StateID_Wait (sFStateID_c, its static init) */
#define SP_VTABLE           0x8097BF90u /* daSpana_c's vtable */
#define SQT_VTABLE          0x8097BCDCu /* daSlowQuickTag_c's vtable */
#define SR_RO_B0D8          0x8093B0D8u /* (daSinkdokanRight_c's rodata, by use) */
#define SR_VTABLE           0x8097B3F0u /* daSinkdokanRight_c's vtable */
#define STA_BSS_F180        0x8099F180u /* (daStand_c's bss, by use) */
#define STA_BSS_F1C0        0x8099F1C0u /* (daStand_c's bss, by use) */
#define STA_DATA_C450       0x8097C450u /* (daStand_c's data, by use) */
#define STA_PROFILE         0x8097C2F0u /* the profile AC_STAND (its build first) and the unit's data after it */
#define STA_RO_B3E8         0x8093B3E8u /* (daStand_c's rodata, by use) */
#define STA_SID_WAIT        0x8099F190u /* daStand_c StateID_Wait (sFStateID_c, its static init) */
#define STA_VTABLE          0x8097C330u /* daStand_c's vtable */
#define STR_BSS_F1E0        0x8099F1E0u /* (daStrongBox_c's bss, by use) */
#define STR_DATA_1528       0x80951528u /* (daStrongBox_c's data, by use) */
#define STR_DATA_C4C4       0x8097C4C4u /* (daStrongBox_c's data, by use) */
#define STR_DATA_C618       0x8097C618u /* (daStrongBox_c's data, by use) */
#define STR_DATA_C62C       0x8097C62Cu /* (daStrongBox_c's data, by use) */
#define STR_DATA_C63C       0x8097C63Cu /* (daStrongBox_c's data, by use) */
#define STR_DATA_C658       0x8097C658u /* (daStrongBox_c's data, by use) */
#define STR_DATA_C990       0x8097C990u /* (daStrongBox_c's data, by use) */
#define STR_PROFILE         0x8097C488u /* the profile AC_STRONGBOX (its build first) and the unit's data after it */
#define STR_RO_B408         0x8093B408u /* (daStrongBox_c's rodata, by use) */
#define STR_RO_B510         0x8093B510u /* (daStrongBox_c's rodata, by use) */
#define STR_RO_B528         0x8093B528u /* (daStrongBox_c's rodata, by use) */
#define STR_SID_APPEARWAIT  0x8099F270u /* daStrongBox_c StateID_AppearWait (sFStateID_c, its static init) */
#define STR_SID_ITEMAPPEAR  0x8099F330u /* daStrongBox_c StateID_ItemAppear (sFStateID_c, its static init) */
#define STR_SID_ITEMUP      0x8099F370u /* daStrongBox_c StateID_ItemUp (sFStateID_c, its static init) */
#define STR_SID_KINOPIOAPPEAR 0x8099F2F0u /* daStrongBox_c StateID_KinopioAppear (sFStateID_c, its static init) */
#define STR_SID_OPEN        0x8099F2B0u /* daStrongBox_c StateID_Open (sFStateID_c, its static init) */
#define STR_SID_STOPWAIT    0x8099F3B0u /* daStrongBox_c StateID_StopWait (sFStateID_c, its static init) */
#define STR_VTABLE          0x8097C668u /* daStrongBox_c's vtable */
#define SU_RO_B188          0x8093B188u /* (daSinkdokanUp_c's rodata, by use) */
#define SU_VTABLE           0x8097B4F8u /* daSinkdokanUp_c's vtable */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */
#define TE_VTABLE           0x8097C9D8u /* daTagEnvsound_c's vtable */

/* 0x8089C8E0: the profile's build (ROT_DOKAN): new daRotDokan_c, its constructor inlined (the vtable 0x8097A4F0) */
static void rd_build(GM_CTX) {
    I2_FN(0x8089C8E0u);
    R(3) = 1280;
    BL(0x8089C8FCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089C90Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = RD_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8089C920u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x8089C930u, hle_fn_8016A2F0);
        R(3) = R(30) + 1028;
        BL(0x8089C938u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 1256, R(31));
    }
    R(3) = R(30);
}

/* 0x8089C960: daRotDokan_c::create (vtable 0x8097A4F0 + 0x8) */
static void rd_create(GM_CTX) {
    I2_FN(0x8089C960u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = rotl32(R(0), 20) & 0xFu;
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 1024, R(0));
    BL(0x8089C988u, hle_fn_2_12F250);
    R(4) = 0x80940000u;
    R(3) = R(31);
    LFS(0, F_1);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    BL(0x8089C9A4u, hle_fn_2_12F8B0);
    R(3) = R(31);
    BL(0x8089C9ACu, hle_fn_2_12F970);
    R(3) = R(31);
    BL(0x8089C9B4u, hle_fn_2_130320);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x8089C9C4u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8089C9E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x8089CA00: not read further (by use): calls fn_8016A960, rd_9ca60, rd_9cac0, fn_8016A9B0 */
static void rd_9ca00(GM_CTX) {
    I2_FN(0x8089CA00u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8089CA34u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x8089CA3Cu, hle_fn_2_12F2B0);
    R(3) = R(31);
    BL(0x8089CA44u, hle_fn_2_12F310);
    R(3) = R(31) + 976;
    BL(0x8089CA4Cu, hle_fn_8016A9B0);
}

/* 0x8089CA60: not read further (by use): calls __nwa__FUl, __construct_new_array; fields + 1024 */
static void rd_9ca60(GM_CTX) {
    I2_FN(0x8089CA60u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(3) + 1024));
    R(3) = ((int32_t)R(31) * 12);
    R(3) = R(3) + 16;
    BL(0x8089CA88u, __nwa__FUl_802B9250);
    R(7) = R(31);
    R(6) = 12;
    R(4) = D_8016A2F0;
    R(5) = D_8016A340;
    BL(0x8089CAA4u, __construct_new_array_802DC7E0);
    gm_set_u32(R(30) + 1020, R(3));
}

/* 0x8089CAC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv; fields + 1020, + 1024 (by use) */
static void rd_createModel_cac0(GM_CTX) {
    I2_FN(0x8089CAC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, RD_PROFILE);
    R(5) = R(31) + 12;
    NV_R(28, R(3));
    R(6) = gm_u32(D_8042A038);
    R(4) = R(31) + 32;
    R(3) = R(6) + 4;
    BL(0x8089CB00u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1004, R(3));
    R(3) = R(28) + 1004;
    R(4) = R(31) + 44;
    BL(0x8089CB10u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 12;
    R(5) = R(28) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089CB30u, hle_fn_8016A3A0);
    R(3) = R(28) + 1008;
    BL(0x8089CB38u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1004;
    R(4) = R(31) + 56;
    BL(0x8089CB44u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, gm_u32(R(28) + 1020));
    NV_R(31, R(3));
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 1024);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        gm_set_u32(sp + 8, R(31));
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(28) + 976;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x8089CB74u, hle_fn_8016A3A0);
        R(3) = R(30);
        BL(0x8089CB7Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(30, R(30) + 12);
        NV_R(29, R(29) + 1);
    }
}

/* 0x8089CBB0: daRotDokan_c::execute (vtable 0x8097A4F0 + 0x20) */
static void rd_execute(GM_CTX) {
    I2_FN(0x8089CBB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8089CBD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1028;
    BL(0x8089CBE0u, hle_calc__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8089CC00: daRotDokan_c::preDraw (vtable 0x8097A4F0 + 0x30) */
static void rd_preDraw(GM_CTX) {
    I2_FN(0x8089CC00u);
    NV_R(31, R(3));
    BL(0x8089CC18u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8089CC3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = RD_SID_TURN;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8089CC54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
}

/* 0x8089CC80: daRotDokan_c::draw (vtable 0x8097A4F0 + 0x2C) */
static void rd_draw(GM_CTX) {
    I2_FN(0x8089CC80u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(31, R(3));
    NV_R(30, RD_RO_ACD0);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 92, 2);
    STFS(sp + 96, 1);
    STFS(sp + 100, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 36, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 38, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 40, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 4);
    FS(1, F(0) * F(1));
    BL(0x8089CD0Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = sp + 8;
    st16(base, sp + 8, R(0));
    FU(29) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 4);
    FS(1, F(0) * F(1));
    BL(0x8089CD2Cu, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(9, R(30) + 8);
    NV_R(28, 0);
    LFS(8, R(30) + 12);
    FS(5, F(9) * F(29));
    LFS(3, R(30) + 16);
    FS(4, F(8) * F(1));
    LFS(2, sp + 92);
    FS(7, F(9) * F(1));
    LFS(1, sp + 96);
    FS(4, F(5) + F(4));
    LFS(0, sp + 100);
    FS(6, F(8) * F(29));
    STFS(sp + 80, 9);
    F(31) = frsp(F(9));
    F(30) = frsp(F(4));
    FS(5, F(7) - F(6));
    STFS(sp + 84, 8);
    FS(6, F(9) * F(3));
    FS(7, F(4) * F(3));
    STFS(sp + 88, 9);
    FS(3, F(5) * F(3));
    FS(0, F(0) + F(6));
    STFS(sp + 68, 5);
    FS(1, F(1) + F(7));
    FS(2, F(2) + F(3));
    STFS(sp + 100, 0);
    F(29) = frsp(F(5));
    STFS(sp + 96, 1);
    STFS(sp + 92, 2);
    STFS(sp + 72, 4);
    NV_R(29, gm_u32(R(31) + 1020));
    STFS(sp + 76, 9);
    STFS(sp + 56, 3);
    STFS(sp + 60, 7);
    STFS(sp + 64, 6);
    for (;;) {
        R(0) = gm_u32(R(31) + 1024);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = sp + 92;
        R(4) = sp + 36;
        R(5) = 1;
        BL(0x8089CDCCu, hle_fn_80064AF0);
        LFS(3, sp + 100);
        R(3) = R(31) + 124;
        LFS(2, sp + 96);
        LFS(1, sp + 92);
        BL(0x8089CDE0u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, sp + 38);
        R(3) = R(31) + 124;
        st16(base, sp + 32, R(0));
        R(4) = sp + 32;
        BL(0x8089CDF4u, hle_applyRotationY__4mMtxFPs);
        R(0) = ld16(base, sp + 36);
        R(3) = R(31) + 124;
        st16(base, sp + 28, R(0));
        R(4) = sp + 28;
        BL(0x8089CE08u, hle_applyRotationX__4mMtxFPs);
        R(0) = ld16(base, sp + 40);
        R(3) = R(31) + 124;
        st16(base, sp + 24, R(0));
        R(4) = sp + 24;
        BL(0x8089CE1Cu, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(29);
        R(4) = R(31) + 124;
        BL(0x8089CE28u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(29);
        R(4) = R(31) + AC_SCALE_X;
        BL(0x8089CE34u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8089CE40u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(29) + 0);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8089CE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, sp + 92);
        NV_R(29, R(29) + 12);
        LFS(1, sp + 96);
        NV_R(28, R(28) + 1);
        LFS(0, sp + 100);
        FS(2, F(2) + F(29));
        FS(1, F(1) + F(30));
        FS(0, F(0) + F(31));
        STFS(sp + 92, 2);
        STFS(sp + 96, 1);
        STFS(sp + 100, 0);
    }
    LFS(3, sp + 76);
    R(3) = sp + 92;
    LFS(2, R(30) + 16);
    R(4) = sp + 36;
    LFS(1, sp + 72);
    R(5) = 1;
    LFS(0, sp + 68);
    FS(3, F(3) * F(2));
    FS(4, F(1) * F(2));
    LFS(1, sp + 96);
    FS(5, F(0) * F(2));
    LFS(2, sp + 92);
    LFS(0, sp + 100);
    FS(1, F(1) - F(4));
    FS(2, F(2) - F(5));
    STFS(sp + 44, 5);
    FS(0, F(0) - F(3));
    STFS(sp + 48, 4);
    STFS(sp + 52, 3);
    STFS(sp + 92, 2);
    STFS(sp + 96, 1);
    STFS(sp + 100, 0);
    BL(0x8089CEE8u, hle_fn_80064AF0);
    LFS(3, sp + 100);
    R(3) = R(31) + 124;
    LFS(2, sp + 96);
    LFS(1, sp + 92);
    BL(0x8089CEFCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 38);
    R(3) = R(31) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x8089CF10u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 36);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8089CF24u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8089CF38u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8089CF44u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8089CF50u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8089CF5Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089CF70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 168; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x8089CFB0: daRotDokan_c::deleteReady (vtable 0x8097A4F0 + 0x38) */
static void rd_deleteReady(GM_CTX) {
    return;
}

/* 0x8089CFC0: daRotDokan_c::doDelete (vtable 0x8097A4F0 + 0x14) */
static void rd_doDelete(GM_CTX) {
    I2_FN(0x8089CFC0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = R(3) + 1028;
    BL(0x8089CFE4u, hle_release__9dBg_ctr_cFv);
    BL(0x8089CFE8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(29) + 996);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(29) + 1008);
        R(3) = R(29) + 1008;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8089D008u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(29) + 1020));
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 1024);
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8089D028u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, R(31) + 12);
            NV_R(30, R(30) + 1);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8089D060: not read further (by use): no calls; fields + 4, + 172, + 176, + 260 */
static void rd_9d060(GM_CTX) {
    GM_FN(0x8089D060u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x809A0000u;
    R(0) = gm_u8(RD_BSS_EA70);
    R(7) = RD_RO_ACD0;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x809A0000u;
        LFS(2, R(7) + 12);
        R(4) = R(5) - 5512;
        LFS(1, R(7) + 32);
        LFS(0, R(7) + 8);
        R(0) = 1;
        STFS(RD_BSS_EA78, 2);
        STFS(R(4) + 4, 1);
        STFS(R(4) + 8, 0);
        STFS(R(4) + 12, 1);
        STFS(R(4) + 16, 2);
        STFS(R(4) + 20, 0);
        STFS(R(4) + 24, 2);
        STFS(R(4) + 28, 1);
        gm_set_u8(R(6) - 5520, (uint8_t)R(0));
    }
    R(6) = gm_u32(R(3) + 4);
    R(4) = RD_BSS_EA78;
    LFS(1, R(3) + 172);
    R(0) = rotl32(R(6), 27) & 0x18u;
    R(5) = rotl32(R(6), 24) & 0x3u;
    R(4) = R(4) + R(0);
    LFS(0, R(3) + 176);
    LFS(2, R(4) + 4);
    R(0) = rotl32(R(6), 25) & 0x6u;
    LFS(3, R(4) + 0);
    R(4) = R(7) + 24;
    FS(0, F(0) + F(2));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    FS(1, F(1) + F(3));
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
    st16(base, (R(3) + 260), R(0));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(R(3) + 172, 1);
    STFS(R(3) + 176, 0);
}

/* 0x8089D120: not read further (by use): calls set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c, entry__9dBg_ctr_cFv; fields + 1024 */
static void rd_9d120(GM_CTX) {
    I2_FN(0x8089D120u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(7) = RD_RO_ACD0;
    R(0) = 0x43300000u;
    { uint32_t ea_ = (R(7) + 40); FU(1) = ld64(base, ea_); }
    NV_R(31, R(3));
    LFS(3, R(7) + 12);
    R(6) = 0;
    R(4) = gm_u32(R(3) + 1024);
    R(8) = 1;
    gm_set_u32(sp + 8, R(0));
    R(9) = 0;
    R(4) = R(4) + 1;
    LFS(4, R(7) + 8);
    R(0) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(31);
    R(10) = 0;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(3) = R(3) + 1028;
    FS(2, F(0) - F(1));
    LFS(0, R(7) + 36);
    LFS(1, R(7) + 32);
    R(7) = 0;
    FS(2, F(3) * F(2));
    FS(2, F(2) - F(0));
    BL(0x8089D19Cu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(31) + 1028;
    BL(0x8089D1A4u, hle_entry__9dBg_ctr_cFv);
}

/* 0x8089D1C0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, rd_9d1c0; fields + 4 */
static void rd_9d1c0(GM_CTX) {
    I2_FN(0x8089D1C0u);
    NV_R(31, R(3));
    R(3) = 420;
    BL(0x8089D1DCu, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(31) + FB_PARAM);
    R(0) = gm_u8(R(3) + 994);
    R(3) = R(5) & 0xFFu;
    if (CMPS(R(3), R(0)) != 0) {
        R(3) = R(31);
        BL(0x8089D210u, hle_fn_2_12FA10);
        R(4) = R(3);
    }
    R(3) = R(4);
}

/* 0x8089D230: not read further (by use): calls sqrt__Q23EGG7Math_f_Ff, fn_2_1072B0, fn_801611C0; fields + 172, + 176, + 260, + 1264, + 1266, + 1268 */
static void rd_9d230(GM_CTX) {
    I2_FN(0x8089D230u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1256, R(0));
    LFS(2, R(3) + AC_POS_X);
    LFS(0, R(4) + 172);
    LFS(1, R(3) + AC_POS_Y);
    FS(2, F(2) - F(0));
    LFS(0, R(4) + 176);
    FS(0, F(1) - F(0));
    STFS(sp + 8, 2);
    FS(1, F(2) * F(2));
    STFS(sp + 12, 0);
    FS(0, F(0) * F(0));
    FS(1, F(1) + F(0));
    BL(0x8089D288u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    STFS(R(29) + 1260, 1);
    R(3) = R(30);
    BL(0x8089D294u, hle_fn_2_1072B0);
    R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Z));
    LFS(1, sp + 12);
    R(0) = R(0) - R(3);
    st16(base, (R(29) + 1264), R(0));
    LFS(2, sp + 8);
    BL(0x8089D2ACu, hle_fn_801611C0);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x8089D2B8u, hle_fn_2_1072B0);
    R(0) = R(31) - R(3);
    st16(base, (R(29) + 1266), R(0));
    R(0) = gm_u8(R(30) + 993);
    gm_set_u32(R(29) + 1272, R(0));
    R(0) = (int16_t)ld16(base, (R(30) + 260));
    st16(base, (R(29) + 1268), R(0));
}

/* 0x8089D2F0: not read further (by use): calls search__7fBase_cFUi; fields + 1256, + 1268 */
static void rd_9d2f0(GM_CTX) {
    I2_FN(0x8089D2F0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1256);
    BL(0x8089D314u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = (int16_t)ld16(base, (R(30) + 1268));
        if (CMPS(R(0), R(3)) != 0) {
            NV_R(31, 1);
        }
        st16(base, (R(30) + 1268), R(3));
    }
    R(3) = R(31);
}

/* 0x8089D350: not read further (by use): calls search__7fBase_cFUi; fields + 1256, + 1268 */
static void rd_9d350(GM_CTX) {
    I2_FN(0x8089D350u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1256);
    BL(0x8089D374u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = (int16_t)ld16(base, (R(30) + 1268));
        if (CMPS(R(0), R(3)) == 0) {
            NV_R(31, 1);
        }
        st16(base, (R(30) + 1268), R(3));
    }
    R(3) = R(31);
}

/* 0x8089D3B0: not read further (by use): calls search__7fBase_cFUi; fields + 840, + 1256, + 1272 */
static void rd_9d3b0(GM_CTX) {
    I2_FN(0x8089D3B0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1256);
    BL(0x8089D3CCu, hle_search__7fBase_cFUi);
    R(0) = gm_u32(R(31) + 1272);
    R(3) = gm_u32(R(3) + 4);
    R(4) = RD_RO_AD00;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = gm_u8(R(31) + 840);
    R(3) = rotl32(R(3), 20) & 0xF000u;
    R(0) = gm_u32(R(4) + R(0));
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(3) = (v_ >> 14); }
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(0) = R(5) + R(0);
    R(0) = R(0) & 0x3u;
    gm_set_u8(R(31) + 840, (uint8_t)R(0));
}

/* 0x8089D420: not read further (by use): calls search__7fBase_cFUi, fn_2_1072B0; fields + 840, + 1256, + 1272 */
static void rd_9d420(GM_CTX) {
    I2_FN(0x8089D420u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1256);
    BL(0x8089D440u, hle_search__7fBase_cFUi);
    NV_R(31, R(3));
    BL(0x8089D448u, hle_fn_2_1072B0);
    R(0) = gm_u32(R(30) + 1272);
    R(5) = (int16_t)ld16(base, (R(31) + 260));
    R(3) = (int16_t)R(3);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = RD_RO_AD08;
    R(3) = R(5) - R(3);
    R(0) = gm_u32(R(4) + R(0));
    R(3) = (uint32_t)-(int32_t)R(3);
    R(4) = gm_u8(R(30) + 840);
    R(3) = rotl32(R(3), 18) & 0x3u;
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(0) = R(4) + R(0);
    R(0) = R(0) & 0x3u;
    gm_set_u8(R(30) + 840, (uint8_t)R(0));
}

/* 0x8089D4A0: not read further (by use): calls placeTile__8BgGmBaseFUsUsii; fields + 172, + 176, + 840, + 1024 */
static void rd_9d4a0(GM_CTX) {
    I2_FN(0x8089D4A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(7) = RD_BSS_E9B0;
    NV_R(30, R(3));
    R(0) = gm_u8(R(7) + 232);
    NV_R(31, RD_RO_ACD0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 128);
        R(4) = R(7) + 240;
        LFS(0, R(31) + 132);
        R(0) = 1;
        STFS(R(7) + 240, 1);
        STFS(R(4) + 4, 0);
        STFS(R(4) + 8, 0);
        STFS(R(4) + 12, 0);
        STFS(R(4) + 16, 0);
        STFS(R(4) + 20, 0);
        STFS(R(4) + 24, 0);
        STFS(R(4) + 28, 1);
        STFS(R(4) + 32, 1);
        STFS(R(4) + 36, 1);
        STFS(R(4) + 40, 0);
        STFS(R(4) + 44, 1);
        STFS(R(4) + 48, 1);
        STFS(R(4) + 52, 0);
        STFS(R(4) + 56, 1);
        STFS(R(4) + 60, 1);
        gm_set_u8(R(7) + 232, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(7) + 304);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(31) + 8);
        R(4) = R(7) + 312;
        LFS(1, R(31) + 12);
        R(0) = 1;
        LFS(0, R(31) + 32);
        STFS(R(7) + 312, 2);
        STFS(R(4) + 4, 1);
        STFS(R(4) + 8, 1);
        STFS(R(4) + 12, 2);
        STFS(R(4) + 16, 2);
        STFS(R(4) + 20, 0);
        STFS(R(4) + 24, 0);
        STFS(R(4) + 28, 2);
        gm_set_u8(R(7) + 304, (uint8_t)R(0));
    }
    R(9) = gm_u8(R(3) + 840);
    R(4) = R(7) + 240;
    LFS(5, R(3) + 172);
    R(5) = R(31) + 64;
    R(0) = rotl32(R(9), 4) & 0xFFFFFFF0u;
    R(8) = rotl32(R(9), 3) & 0xFFFFFFF8u;
    R(6) = R(4) + R(0);
    LFS(1, R(4) + R(0));
    LFS(0, R(6) + 8);
    R(4) = R(5) + R(8);
    FS(4, F(5) + F(1));
    LFS(3, R(3) + 176);
    FS(1, F(5) + F(0));
    LFS(2, R(6) + 4);
    LFS(0, R(6) + 12);
    NV_R(29, R(7) + 312);
    FS(2, F(3) + F(2));
    STFS(sp + 16, 4);
    FS(0, F(3) + F(0));
    NV_R(27, gm_u32(R(5) + R(8)));
    STFS(sp + 20, 2);
    NV_R(25, 0);
    NV_R(26, gm_u32(R(4) + 4));
    NV_R(28, 0x80430000u);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 1024);
        if (CMPS(R(25), R(0)) >= 0) break;
        GM_LOOP();
        LFS(1, sp + 20);
        R(7) = R(27) & 0xFFFFu;
        LFS(0, sp + 16);
        R(6) = 0;
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(0) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x8089D614u, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, sp + 12);
        R(7) = R(26) & 0xFFFFu;
        LFS(0, sp + 8);
        R(6) = 0;
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 52);
        R(5) = gm_u32(sp + 44);
        R(4) = R(0) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x8089D650u, hle_placeTile__8BgGmBaseFUsUsii);
        R(9) = gm_u8(R(30) + 840);
        NV_R(25, R(25) + 1);
        LFS(4, sp + 16);
        R(0) = rotl32(R(9), 3) & 0xFFFFFFF8u;
        LFS(2, sp + 20);
        R(3) = R(29) + R(0);
        LFS(5, R(29) + R(0));
        LFS(1, sp + 8);
        LFS(3, R(3) + 4);
        FS(4, F(4) + F(5));
        LFS(0, sp + 12);
        FS(1, F(1) + F(5));
        FS(2, F(2) + F(3));
        STFS(sp + 16, 4);
        FS(0, F(0) + F(3));
        STFS(sp + 20, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
    }
    LFS(1, sp + 20);
    NV_R(29, 0x80430000u);
    LFS(0, sp + 16);
    NV_R(28, rotl32(R(9), 3) & 0x7F8u);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    NV_R(30, R(31) + 96);
    FU(0) = fctiw_bits(F(0), 1);
    R(0) = gm_u32(R(30) + R(28));
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(6) = 0;
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    R(7) = R(0) & 0xFFFFu;
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 44);
    R(5) = gm_u32(sp + 52);
    R(4) = R(0) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x8089D6F0u, hle_placeTile__8BgGmBaseFUsUsii);
    LFS(1, sp + 12);
    R(3) = R(30) + R(28);
    R(0) = gm_u32(R(3) + 4);
    R(6) = 0;
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    LFS(0, sp + 8);
    R(7) = R(0) & 0xFFFFu;
    R(3) = gm_u32(R(29) - 25136);
    FU(0) = fctiw_bits(F(0), 1);
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 28);
    R(5) = gm_u32(sp + 36);
    R(4) = R(0) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x8089D734u, hle_placeTile__8BgGmBaseFUsUsii);
    R(11) = sp + 96;
}

/* 0x8089D750: not read further (by use): calls placeTile__8BgGmBaseFUsUsii; fields + 172, + 176, + 840, + 1024 */
static void rd_9d750(GM_CTX) {
    I2_FN(0x8089D750u);
    gptr sp = gm_frame_sp;
    R(6) = RD_BSS_E9B0;
    R(5) = RD_RO_ACD0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(6) + 344);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(5) + 128);
        R(4) = R(6) + 352;
        LFS(0, R(5) + 132);
        R(0) = 1;
        STFS(R(6) + 352, 1);
        STFS(R(4) + 4, 0);
        STFS(R(4) + 8, 0);
        STFS(R(4) + 12, 0);
        STFS(R(4) + 16, 0);
        STFS(R(4) + 20, 0);
        STFS(R(4) + 24, 0);
        STFS(R(4) + 28, 1);
        STFS(R(4) + 32, 1);
        STFS(R(4) + 36, 1);
        STFS(R(4) + 40, 0);
        STFS(R(4) + 44, 1);
        STFS(R(4) + 48, 1);
        STFS(R(4) + 52, 0);
        STFS(R(4) + 56, 1);
        STFS(R(4) + 60, 1);
        gm_set_u8(R(6) + 344, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(6) + 416);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(5) + 8);
        R(4) = R(6) + 424;
        LFS(1, R(5) + 12);
        R(0) = 1;
        LFS(0, R(5) + 32);
        STFS(R(6) + 424, 2);
        STFS(R(4) + 4, 1);
        STFS(R(4) + 8, 1);
        STFS(R(4) + 12, 2);
        STFS(R(4) + 16, 2);
        STFS(R(4) + 20, 0);
        STFS(R(4) + 24, 0);
        STFS(R(4) + 28, 2);
        gm_set_u8(R(6) + 416, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 840);
    R(4) = R(6) + 352;
    LFS(5, R(3) + 172);
    NV_R(30, R(6) + 424);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    LFS(3, R(3) + 176);
    LFS(0, R(4) + R(0));
    R(3) = R(4) + R(0);
    LFS(2, R(3) + 4);
    NV_R(28, 0);
    FS(4, F(5) + F(0));
    LFS(1, R(3) + 8);
    LFS(0, R(3) + 12);
    FS(2, F(3) + F(2));
    FS(1, F(5) + F(1));
    STFS(sp + 16, 4);
    FS(0, F(3) + F(0));
    STFS(sp + 20, 2);
    NV_R(29, 0x80430000u);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 1024);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        LFS(1, sp + 20);
        R(6) = 0;
        LFS(0, sp + 16);
        R(7) = 0;
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(29) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(0) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x8089D8B8u, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, sp + 12);
        R(6) = 0;
        LFS(0, sp + 8);
        R(7) = 0;
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(3) = gm_u32(R(29) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(1)); }
        R(0) = gm_u32(sp + 52);
        R(5) = gm_u32(sp + 44);
        R(4) = R(0) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x8089D8F4u, hle_placeTile__8BgGmBaseFUsUsii);
        R(0) = gm_u8(R(31) + 840);
        NV_R(28, R(28) + 1);
        LFS(4, sp + 16);
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        LFS(2, sp + 20);
        R(3) = R(30) + R(0);
        LFS(5, R(30) + R(0));
        LFS(1, sp + 8);
        LFS(3, R(3) + 4);
        FS(4, F(4) + F(5));
        LFS(0, sp + 12);
        FS(1, F(1) + F(5));
        FS(2, F(2) + F(3));
        STFS(sp + 16, 4);
        FS(0, F(0) + F(3));
        STFS(sp + 20, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
    }
    LFS(1, sp + 20);
    NV_R(31, 0x80430000u);
    LFS(0, sp + 16);
    R(6) = 0;
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    R(3) = gm_u32(DBG_C_M_BG_P);
    FU(0) = fctiw_bits(F(0), 1);
    R(7) = 0;
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 44);
    R(5) = gm_u32(sp + 52);
    R(4) = R(0) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x8089D988u, hle_placeTile__8BgGmBaseFUsUsii);
    LFS(1, sp + 12);
    R(6) = 0;
    LFS(0, sp + 8);
    R(7) = 0;
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    R(3) = gm_u32(R(31) - 25136);
    FU(0) = fctiw_bits(F(0), 1);
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 28);
    R(5) = gm_u32(sp + 36);
    R(4) = R(0) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x8089D9C4u, hle_placeTile__8BgGmBaseFUsUsii);
}

/* 0x8089D9F0: not read further (by use): calls search__7fBase_cFUi, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 260, + 1256, + 1260, + 1264, + 1266 */
static void rd_9d9f0(GM_CTX) {
    I2_FN(0x8089D9F0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(3) = gm_u32(R(3) + 1256);
    BL(0x8089DA18u, hle_search__7fBase_cFUi);
    R(5) = (int16_t)ld16(base, (R(3) + 260));
    R(6) = sp + 10;
    R(0) = (int16_t)ld16(base, (R(28) + 1264));
    NV_R(30, R(3));
    R(4) = (int16_t)ld16(base, (R(28) + 1266));
    R(0) = R(5) + R(0);
    st16(base, (R(28) + AC_ANGLE_Z), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(0) = R(4) + R(0);
    st16(base, sp + 10, R(0));
    NV_R(29, (int16_t)R(0));
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x8089DA58u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(28) + 1260);
    R(3) = sp + 8;
    FS(0, F(0) * F(1));
    STFS(R(28) + AC_POS_X, 0);
    st16(base, sp + 8, R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 21292);
    FS(1, F(0) * F(1));
    BL(0x8089DA7Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(28) + 1260);
    LFS(2, R(28) + AC_POS_X);
    FS(1, F(0) * F(1));
    STFS(R(28) + AC_POS_Y, 1);
    LFS(0, R(30) + 172);
    FS(0, F(2) + F(0));
    STFS(R(28) + AC_POS_X, 0);
    LFS(0, R(30) + 176);
    FS(0, F(1) + F(0));
    STFS(R(28) + AC_POS_Y, 0);
}

/* 0x8089DAD0: not read further (by use): calls rd_9d1c0, rd_9d230, rd_9d9f0, rd_9d420, rd_9d4a0 */
static void rd_9dad0(GM_CTX) {
    I2_FN(0x8089DAD0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8089DAECu, hle_fn_2_12FA10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x8089DB08u, hle_fn_2_12FA80);
        R(3) = R(31);
        BL(0x8089DB10u, hle_fn_2_130240);
        R(3) = R(31);
        BL(0x8089DB18u, hle_fn_2_12FC70);
        R(3) = R(31);
        BL(0x8089DB20u, hle_fn_2_12FCF0);
        R(3) = 1;
    }
}

/* 0x8089DB40: daRotDokan_c::initializeState_Ready (its StateID's, sinit) */
static void rd_initializeState_Ready(GM_CTX) {
    R(3) = R(3) + 1028;
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8089DB50: daRotDokan_c::finalizeState_Ready (its StateID's, sinit) */
static void rd_finalizeState_Ready(GM_CTX) {
    return;
}

/* 0x8089DB60: daRotDokan_c::executeState_Ready (its StateID's, sinit) */
static void rd_executeState_Ready(GM_CTX) {
    I2_FN(0x8089DB60u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8089DB7Cu, hle_fn_2_12FA10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8089DB90u, hle_fn_2_12FA80);
        R(3) = R(31);
        BL(0x8089DB98u, hle_fn_2_130240);
        R(3) = R(31);
        BL(0x8089DBA0u, hle_fn_2_12FC70);
        R(3) = R(31);
        BL(0x8089DBA8u, hle_fn_2_12FCF0);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8089DBC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8089DBE0: daRotDokan_c::initializeState_Wait (its StateID's, sinit) */
static void rd_initializeState_Wait(GM_CTX) {
    R(3) = R(3) + 1028;
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8089DBF0: daRotDokan_c::finalizeState_Wait (its StateID's, sinit) */
static void rd_finalizeState_Wait(GM_CTX) {
    hle_fn_2_12FFA0(ctx, base); return;
}

/* 0x8089DC00: daRotDokan_c::executeState_Wait (its StateID's, sinit) */
static void rd_executeState_Wait(GM_CTX) {
    I2_FN(0x8089DC00u);
    NV_R(31, R(3));
    BL(0x8089DC18u, hle_fn_2_12FB40);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_TURN;
        ctx->ctr = R(12);
        { ctx->lr = 0x8089DC3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8089DC50: daRotDokan_c::initializeState_Turn (its StateID's, sinit) */
static void rd_initializeState_Turn(GM_CTX) {
    R(3) = R(3) + 1028;
    hle_entry__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8089DC60: daRotDokan_c::finalizeState_Turn (its StateID's, sinit) */
static void rd_finalizeState_Turn(GM_CTX) {
    I2_FN(0x8089DC60u);
    NV_R(31, R(3));
    BL(0x8089DC78u, hle_fn_2_12FC00);
    R(3) = R(31);
    BL(0x8089DC80u, hle_fn_2_12FCF0);
}

/* 0x8089DCA0: daRotDokan_c::executeState_Turn (its StateID's, sinit) */
static void rd_executeState_Turn(GM_CTX) {
    I2_FN(0x8089DCA0u);
    NV_R(31, R(3));
    BL(0x8089DCB8u, hle_fn_2_130240);
    R(3) = R(31);
    BL(0x8089DCC0u, hle_fn_2_12FBA0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8089DCE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8089DD00: daRotDokan_c::dtor (vtable 0x8097A4F0 + 0x48) */
static void rd_dtor(GM_CTX) {
    I2_FN(0x8089DD00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1028;
        BL(0x8089DD30u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x8089DD3Cu, hle_fn_8016A340);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8089DD48u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8089DD54u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8089DD64u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8089DD80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rd_sinit(GM_CTX) {
    I2_FN(0x8089DD80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, RD_PROFILE);
    R(3) = R(29) + 296;
    NV_R(27, gm_u32(R(29) + 296));
    R(6) = R(29) + 308;
    R(5) = R(29) + 320;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RD_BSS_E9B0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 404;
    R(10) = gm_u32(R(29) + 308);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 320);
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
    BL(0x8089DE04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, RD_DATA_A690);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808A0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 8192;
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
    BL(0x8089DE6Cu, __register_global_object_8076D820);
    R(3) = R(29) + 332;
    R(6) = R(29) + 344;
    R(5) = R(29) + 356;
    NV_R(27, gm_u32(R(29) + 332));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 432;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 344);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 356);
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
    BL(0x8089DECCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 8192;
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
    BL(0x8089DF28u, __register_global_object_8076D820);
    R(3) = R(29) + 368;
    R(6) = R(29) + 380;
    R(5) = R(29) + 392;
    NV_R(27, gm_u32(R(29) + 368));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 460;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 380);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 392);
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
    BL(0x8089DF88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 8192;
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
    BL(0x8089DFE4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x8089E180: the profile's build (AC_ROT_DOKAN_CANNON): new daRotDokanCannon_c, its constructor inlined (the vtable 0x8097A788) */
static void rdc_build(GM_CTX) {
    I2_FN(0x8089E180u);
    R(3) = 2568;
    BL(0x8089E198u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089E1A8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RDC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(4) = RDC_MEMBER_VT_A868;
        gm_set_u32(R(31) + 976, R(4));
        R(3) = R(31) + 984;
        gm_set_u32(R(31) + 980, R(31));
        BL(0x8089E1CCu, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(31) + 1012;
        BL(0x8089E1D4u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1040, R(0));
        R(3) = R(31) + 1048;
        gm_set_u32(R(31) + 1044, R(0));
        BL(0x8089E1E8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1112;
        BL(0x8089E1F0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1176;
        BL(0x8089E1F8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1240;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 5;
        BL(0x8089E218u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x8089E230: a member (vtable 0x8097A868)'s destructor (this, flags; vtable 0x8097A868) (by use) */
static void rdc_mvtA868_dtor(GM_CTX) {
    I2_FN(0x8089E230u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8089E258u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8089E270: daRotDokanCannon_c::create (vtable 0x8097A788 + 0x8) */
static void rdc_create(GM_CTX) {
    I2_FN(0x8089E270u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(9) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, RDC_RO_AD58);
    LFS(1, R(3) + AC_POS_Y);
    R(0) = rotl32(R(9), 30) & 0x4u;
    LFS(2, R(31) + 72);
    R(4) = R(31) + 64;
    R(7) = rotl32(R(9), 28) & 0x1u;
    LFS(0, R(4) + R(0));
    R(0) = rotl32(R(9), 1) & 0xEu;
    R(4) = R(31) + 40;
    R(6) = rotl32(R(9), 24) & 0x1u;
    R(8) = (int16_t)ld16(base, (R(4) + R(0)));
    FS(0, F(1) + F(0));
    R(5) = rotl32(R(9), 20) & 0xFFu;
    R(0) = rotl32(R(9), 29) & 0x2u;
    R(4) = R(31) + 56;
    st16(base, (R(3) + 2516), R(8));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    gm_set_u32(R(3) + 2508, R(7));
    NV_R(30, R(3));
    gm_set_u8(R(3) + 840, (uint8_t)R(6));
    gm_set_u8(R(3) + 2566, (uint8_t)R(5));
    STFS(R(3) + 2380, 2);
    STFS(R(3) + 2384, 2);
    STFS(R(3) + 2388, 2);
    STFS(R(3) + 2556, 2);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    STFS(R(3) + AC_POS_Y, 0);
    BL(0x8089E2FCu, hle_fn_2_131430);
    R(3) = R(30);
    BL(0x8089E304u, hle_fn_2_1314F0);
    R(0) = gm_u32(R(30) + 2508);
    R(3) = -1;
    gm_set_u8(R(30) + 2564, (uint8_t)R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = 3;
        gm_set_u32(R(30) + 2540, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(30) + 2540, R(0));
    }
    LFS(4, R(31) + 72);
    NV_R(28, 0);
    LFS(3, R(31) + 76);
    R(4) = R(30);
    LFS(2, R(31) + 80);
    R(3) = R(30) + 1240;
    LFS(1, R(31) + 84);
    R(5) = sp + 20;
    LFS(0, R(31) + 88);
    R(8) = sp + 8;
    STFS(sp + 8, 4);
    R(6) = 1;
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(28));
    gm_set_u32(sp + 40, R(28));
    gm_set_u32(sp + 44, R(28));
    R(7) = gm_u8(R(30) + 911);
    BL(0x8089E388u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(30) + 1240;
    BL(0x8089E390u, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(31) + 92);
    LFS(2, R(31) + 96);
    NV_R(27, R(30) + 1468);
    LFS(1, R(31) + 100);
    NV_R(26, R(30) + 2);
    LFS(0, R(31) + 88);
    NV_R(25, R(30) + 2522);
    STFS(sp + 20, 3);
    NV_R(24, R(30) + 228);
    NV_R(29, FN_RDC_9ED80);
    NV_R(23, 0);
    STFS(sp + 24, 2);
    NV_R(22, 1);
    NV_R(31, 10);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 2540);
        if (CMPS(R(22), R(0)) == 0) {
            gm_set_u32(sp + 36, R(29));
        } else {
            gm_set_u32(sp + 36, R(28));
        }
        R(7) = gm_u8(R(30) + 911);
        R(3) = R(27);
        R(4) = R(30);
        R(5) = sp + 20;
        R(8) = sp + 8;
        R(6) = 1;
        BL(0x8089E408u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
        R(0) = (int16_t)ld16(base, (R(30) + 2516));
        R(3) = R(27);
        R(4) = R(25);
        R(0) = R(0) + R(23);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(26) + 2520), R(0));
        BL(0x8089E424u, hle_setPtrToRotation__7PhysicsFPs);
        R(0) = gm_u32(R(30) + 2540);
        if (CMPS(R(22), R(0)) == 0) {
            gm_set_u32(R(24) + 1444, R(31));
        }
        R(3) = R(27);
        BL(0x8089E43Cu, hle_entry__9dBg_ctr_cFv);
        NV_R(22, R(22) + 1);
        NV_R(27, R(27) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(22), 5);
        NV_R(26, R(26) + 2);
        NV_R(25, R(25) + 2);
        NV_R(24, R(24) + 228);
        NV_R(23, R(23) + 16384);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = RDC_SID_ROTATIONWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8089E478u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 96;
    R(3) = 1;
}

/* 0x8089E4A0: daRotDokanCannon_c::execute (vtable 0x8097A788 + 0x20) */
static void rdc_execute(GM_CTX) {
    I2_FN(0x8089E4A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8089E4D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8089E4D8u, hle_fn_2_131BF0);
    NV_R(31, R(29) + 1240);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8089E4E8u, hle_calc__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 5) >= 0) break;
        GM_LOOP();
    }
    R(0) = -1;
    gm_set_u8(R(29) + 2564, (uint8_t)R(0));
    R(3) = R(29);
    R(4) = 0;
    BL(0x8089E50Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8089E530: daRotDokanCannon_c::draw (vtable 0x8097A788 + 0x2C) */
static void rdc_draw(GM_CTX) {
    I2_FN(0x8089E530u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, RDC_RO_AD58);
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
    BL(0x8089E590u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8089E5A4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8089E5B8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8089E5CCu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8089E5E0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1048;
    R(4) = R(30) + 124;
    BL(0x8089E5ECu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1048;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x8089E5F8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1048;
    R(4) = 0;
    BL(0x8089E604u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1048);
    R(3) = R(30) + 1048;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089E618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1048;
    R(5) = sp + 184;
    R(4) = 1;
    BL(0x8089E628u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 228);
    R(3) = R(30) + 1048;
    LFS(1, sp + 212);
    R(5) = sp + 184;
    LFS(0, sp + 196);
    R(4) = 4;
    STFS(R(30) + 2424, 0);
    STFS(R(30) + 2428, 1);
    STFS(R(30) + 2432, 2);
    BL(0x8089E650u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(31) + 104);
    R(3) = sp + 136;
    LFS(2, R(31) + 108);
    FU(3) = FU(1);
    BL(0x8089E664u, PSMTXTrans_801C0BD0);
    R(3) = sp + 184;
    R(4) = sp + 136;
    R(5) = R(3);
    BL(0x8089E674u, PSMTXConcat_801C0540);
    LFS(2, sp + 228);
    R(3) = R(30) + 1048;
    LFS(1, sp + 212);
    R(5) = sp + 184;
    LFS(0, sp + 196);
    R(4) = 2;
    STFS(R(30) + 2436, 0);
    STFS(R(30) + 2440, 1);
    STFS(R(30) + 2444, 2);
    BL(0x8089E69Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, R(31) + 104);
    R(3) = sp + 88;
    LFS(1, R(31) + 112);
    FU(3) = FU(2);
    BL(0x8089E6B0u, PSMTXTrans_801C0BD0);
    R(3) = sp + 184;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x8089E6C0u, PSMTXConcat_801C0540);
    LFS(2, sp + 228);
    R(3) = R(30) + 1048;
    LFS(1, sp + 212);
    R(5) = sp + 184;
    LFS(0, sp + 196);
    R(4) = 3;
    STFS(R(30) + 2448, 0);
    STFS(R(30) + 2452, 1);
    STFS(R(30) + 2456, 2);
    BL(0x8089E6E8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, R(31) + 104);
    R(3) = sp + 40;
    LFS(1, R(31) + 108);
    FU(3) = FU(2);
    BL(0x8089E6FCu, PSMTXTrans_801C0BD0);
    R(3) = sp + 184;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x8089E70Cu, PSMTXConcat_801C0540);
    LFS(2, sp + 228);
    R(3) = R(30);
    LFS(1, sp + 212);
    LFS(0, sp + 196);
    STFS(R(30) + 2460, 0);
    STFS(R(30) + 2464, 1);
    STFS(R(30) + 2468, 2);
    BL(0x8089E72Cu, hle_fn_2_130FA0);
    NV_R(31, gm_u32(sp + 236));
    R(3) = 1;
}

/* 0x8089E750: probably the model's matrix (setDrawMatrix / calcWorld); calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 1112, + 1176, + 2424, + 2428, + 2432, + 2516 (by use) */
static void rdc_calcModel_e750(GM_CTX) {
    I2_FN(0x8089E750u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = sp + 14;
    NV_R(31, R(3));
    NV_R(28, RDC_RO_AD58);
    R(4) = (int16_t)ld16(base, (R(3) + 2516));
    LFS(2, R(3) + 2432);
    LFS(3, R(3) + 2428);
    { uint32_t a_ = R(4); R(0) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
    LFS(4, R(3) + 2424);
    R(4) = (uint32_t)-(int32_t)R(4);
    LFS(1, R(28) + 72);
    STFS(sp + 48, 1);
    LFS(30, R(28) + 116);
    LFS(0, R(28) + 88);
    STFS(sp + 52, 1);
    FS(31, F(30) - F(0));
    STFS(sp + 56, 1);
    st16(base, sp + 14, R(0));
    STFS(sp + 60, 4);
    STFS(sp + 64, 3);
    STFS(sp + 68, 2);
    st16(base, sp + 40, R(5));
    st16(base, sp + 42, R(5));
    st16(base, sp + 44, R(4));
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 120);
    FS(1, F(0) * F(1));
    BL(0x8089E7F0u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(1, F(30) * F(1));
    LFS(0, R(31) + 2424);
    R(0) = (int16_t)ld16(base, (R(31) + 2516));
    R(3) = sp + 12;
    FS(0, F(0) + F(1));
    { uint32_t a_ = R(0); R(0) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
    st16(base, sp + 12, R(0));
    STFS(sp + 60, 0);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 120);
    FS(1, F(0) * F(1));
    BL(0x8089E820u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(30) * F(1));
    LFS(0, R(31) + 2428);
    LFS(3, sp + 68);
    R(3) = R(31) + 124;
    LFS(1, sp + 60);
    FS(2, F(0) + F(2));
    STFS(sp + 64, 2);
    BL(0x8089E840u, PSMTXTrans_801C0BD0);
    NV_R(29, ld16(base, sp + 42));
    R(3) = R(31) + 124;
    st16(base, sp + 36, R(29));
    R(4) = sp + 36;
    BL(0x8089E854u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = R(31) + 124;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    BL(0x8089E868u, hle_applyRotationX__4mMtxFPs);
    NV_R(30, ld16(base, sp + 44));
    R(3) = R(31) + 124;
    st16(base, sp + 28, R(30));
    R(4) = sp + 28;
    BL(0x8089E87Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1112;
    R(4) = R(31) + 124;
    BL(0x8089E888u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1112;
    R(4) = sp + 48;
    BL(0x8089E894u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1112;
    R(4) = 0;
    BL(0x8089E8A0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1112);
    R(3) = R(31) + 1112;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089E8B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (int16_t)ld16(base, (R(31) + 2516));
    R(3) = sp + 10;
    { uint32_t a_ = R(0); R(0) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 120);
    FS(1, F(0) * F(1));
    BL(0x8089E8D4u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(1, F(31) * F(1));
    LFS(0, R(31) + 2424);
    R(0) = (int16_t)ld16(base, (R(31) + 2516));
    R(3) = sp + 8;
    FS(0, F(0) + F(1));
    { uint32_t a_ = R(0); R(0) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
    st16(base, sp + 8, R(0));
    STFS(sp + 60, 0);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 120);
    FS(1, F(0) * F(1));
    BL(0x8089E904u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(2, F(31) * F(1));
    LFS(0, R(31) + 2428);
    LFS(3, sp + 68);
    R(3) = R(31) + 124;
    LFS(1, sp + 60);
    FS(2, F(0) + F(2));
    STFS(sp + 64, 2);
    BL(0x8089E924u, PSMTXTrans_801C0BD0);
    st16(base, sp + 24, R(29));
    R(3) = R(31) + 124;
    R(4) = sp + 24;
    BL(0x8089E934u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = R(31) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x8089E948u, hle_applyRotationX__4mMtxFPs);
    st16(base, sp + 16, R(30));
    R(3) = R(31) + 124;
    R(4) = sp + 16;
    BL(0x8089E958u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1176;
    R(4) = R(31) + 124;
    BL(0x8089E964u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1176;
    R(4) = sp + 48;
    BL(0x8089E970u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1176;
    R(4) = 0;
    BL(0x8089E97Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1176);
    R(3) = R(31) + 1176;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089E990u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8089E9C0: daRotDokanCannon_c::doDelete (vtable 0x8097A788 + 0x14) */
static void rdc_doDelete(GM_CTX) {
    I2_FN(0x8089E9C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1240);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8089E9E4u, hle_release__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 5) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8089EA10: a member's virtual (its vtable 0x8097A868 + 0xC) (by use) */
static void rdc_mvtA868_C(GM_CTX) {
    I2_FN(0x8089EA10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(27, R(3));
    NV_R(31, R(5));
    R(3) = R(6);
    NV_R(29, RDC_PROFILE);
    BL(0x8089EA44u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(28, gm_u32(R(3) + 8));
    NV_R(30, R(3));
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(3) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 12;
    BL(0x8089EA68u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(27) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 56, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 2516));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 21032); FU(1) = ld64(base, ea_); }
        R(4) = sp + 44;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 60, R(0));
        { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x8089EAB4u, hle_fn_80241710);
        STFS(sp + 52, 31);
        R(3) = R(31);
        R(4) = sp + 44;
        BL(0x8089EAC4u, hle_fn_80241AA0);
        R(11) = sp + 96;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 36;
    BL(0x8089EAE4u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(27) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_ADA0);
        R(3) = R(31);
        LFS(1, R(5) + 2396);
        R(4) = sp + 32;
        LFS(2, R(5) + 2392);
        STFS(sp + 32, 2);
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        BL(0x8089EB18u, fn_80241A00);
        R(11) = sp + 96;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 48;
    BL(0x8089EB38u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(27) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_ADA0);
        R(3) = R(31);
        LFS(1, R(5) + 2412);
        R(4) = sp + 20;
        LFS(2, R(5) + 2408);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        BL(0x8089EB6Cu, fn_80241A00);
        R(11) = sp + 96;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 60;
    BL(0x8089EB8Cu, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(27) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_ADA0);
        R(3) = R(31);
        LFS(1, R(5) + 2420);
        R(4) = sp + 8;
        LFS(2, R(5) + 2416);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x8089EBC0u, fn_80241A00);
    }
    R(11) = sp + 96;
}

/* 0x8089EBE0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 .. (by use) */
static void rdc_createModel_ebe0(GM_CTX) {
    I2_FN(0x8089EBE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 984;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8089EC14u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = RDC_DATA_A710;
    R(4) = R(31) - 22740;
    R(3) = R(3) + 4;
    BL(0x8089EC34u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1040, R(3));
    R(3) = R(30) + 1040;
    R(4) = R(31) - 22740;
    BL(0x8089EC44u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1048;
    R(4) = sp + 8;
    R(5) = R(30) + 984;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089EC64u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1048;
    BL(0x8089EC6Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1048;
    R(4) = R(30) + 976;
    BL(0x8089EC78u, hle_fn_8016A000);
    R(3) = R(30) + 984;
    BL(0x8089EC80u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8089ECA0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void rdc_createModel_eca0(GM_CTX) {
    I2_FN(0x8089ECA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, RDC_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1012;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8089ECDCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 120;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 140;
    R(3) = R(3) + 4;
    BL(0x8089ECF4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1044, R(3));
    R(3) = R(30) + 1044;
    R(4) = R(31) + 152;
    BL(0x8089ED04u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1112;
    R(4) = sp + 12;
    R(5) = R(30) + 1012;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089ED24u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1112;
    BL(0x8089ED2Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1044;
    R(4) = R(31) + 164;
    BL(0x8089ED38u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1176;
    R(4) = sp + 8;
    R(5) = R(30) + 1012;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089ED58u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1176;
    BL(0x8089ED60u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1012;
    BL(0x8089ED68u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8089ED80: not read further (by use): calls testFlag__10daPlBase_cFi; fields + 2540 */
static void rdc_9ed80(GM_CTX) {
    I2_FN(0x8089ED80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = gm_u32(R(3) + 2540);
    R(0) = ((int32_t)R(0) * 228);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 1456);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 164;
        BL(0x8089EDD4u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8089EDF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            gm_set_u8(R(30) + 2564, (uint8_t)R(0));
        }
    }
}

/* 0x8089EE10: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, getPlayer__9daPyMng_cFi, fn_80050D40; fields + 2424, + 2428, + 2432, + 2508, + 2540, + 2564, + 2566 */
static void rdc_9ee10(GM_CTX) {
    I2_FN(0x8089EE10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2564);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), -1) == 0) {
        return;
    }
    R(0) = gm_u32(R(3) + 2508);
    R(5) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2540);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = R(3) + R(0);
        R(4) = (int16_t)ld16(base, (R(4) + 2520));
        R(0) = R(4) + 0x0u;
        if (CMPU(R(0), 0x8000u) != 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(5) = 1;
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        R(0) = gm_u32(R(3) + 2540);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = R(3) + R(0);
        R(0) = (int16_t)ld16(base, (R(4) + 2520));
        if (CMPS(R(0), 0) == 0) {
            R(5) = 1;
        }
    }
    if (CMPS(R(5), 0) != 0) {
        LFS(0, R(3) + 2432);
        R(4) = sp + 10;
        LFS(1, R(3) + 2428);
        LFS(2, R(3) + 2424);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
        R(0) = gm_u32(R(3) + 2540);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(3) + R(0);
        R(3) = (int16_t)ld16(base, (R(3) + 2520));
        R(0) = R(3) + 16384;
        st16(base, sp + 10, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(29, 0x80940000u);
        LFS(0, F_0_00390625_ADD0);
        FS(1, F(0) * F(1));
        BL(0x8089EEDCu, hle_CosFIdx__Q24nw4r4mathFf);
        NV_R(30, 0x80940000u);
        LFS(0, R(31) + 2424);
        LFS(2, F_40);
        R(4) = sp + 8;
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 12, 0);
        R(0) = gm_u32(R(31) + 2540);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(31) + R(0);
        R(3) = (int16_t)ld16(base, (R(3) + 2520));
        R(0) = R(3) + 16384;
        st16(base, sp + 8, R(0));
        { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(29) - 21040);
        FS(1, F(0) * F(1));
        BL(0x8089EF20u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(30) - 21064);
        LFS(0, R(31) + 2428);
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 16, 0);
        R(3) = gm_u8(R(31) + 2564);
        R(3) = (int8_t)R(3);
        BL(0x8089EF40u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 2540);
            R(5) = sp + 12;
            R(6) = gm_u8(R(31) + 2566);
            R(0) = ((int32_t)R(0) * 228);
            R(4) = R(31) + R(0);
            R(4) = R(4) + 1240;
            BL(0x8089EF64u, hle_fn_80050D40);
        }
    }
}

/* 0x8089EF80: probably an effect created; calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4, + 172, + 176, + 180, + 2424, + 2428, + 2436, + 2440 (by use) */
static void rdc_effect_ef80(GM_CTX) {
    I2_FN(0x8089EF80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = (int16_t)ld16(base, (R(3) + 2516));
    NV_R(22, R(3));
    NV_R(26, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 8192);
    NV_R(31, RDC_RO_AD58);
    NV_R(25, 0);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 24576) != 0) {
            if (CMPS(R(4), -24576) != 0) {
                if (CMPS(R(4), -8192) != 0) skip_2 = 1;
            }
        }
    }
    if (!skip_2) {
        NV_R(26, 8192);
        NV_R(25, 1);
    }
    R(0) = gm_u32(R(3) + 2508);
    NV_R(24, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_7 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_7 = 1;
    }
    int skip_8 = 0;
    if (!skip_7) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), -32768);
        int skip_3 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 24576) != 0) skip_3 = 1;
        }
        if (!skip_3) {
            NV_R(24, 1);
            skip_8 = 1;
        }
        if (!skip_8) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 8192);
            int skip_4 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(4), 16384) != 0) skip_4 = 1;
            }
            if (!skip_4) {
                NV_R(24, 2);
                skip_8 = 1;
            }
            if (!skip_8) {
                if (CMPS(R(4), 0) != 0) {
                    if (CMPS(R(4), -8192) != 0) {
                        skip_8 = 1;
                    }
                }
                if (!skip_8) {
                    NV_R(24, 3);
                    skip_8 = 1;
                }
            }
        }
    }
    if (!skip_8) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), -32768);
        int skip_5 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 24576) != 0) skip_5 = 1;
        }
        if (!skip_5) {
            NV_R(24, 3);
            skip_8 = 1;
        }
        if (!skip_8) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), -16384);
            int skip_6 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(4), -24576) != 0) skip_6 = 1;
            }
            if (!skip_6) {
                NV_R(24, 2);
                skip_8 = 1;
            }
            if (!skip_8) {
                if (CMPS(R(4), 0) != 0) {
                    if (CMPS(R(4), -8192) != 0) {
                        skip_8 = 1;
                    }
                }
                if (!skip_8) {
                    NV_R(24, 1);
                }
            }
        }
    }
    LFS(29, R(31) + 120);
    NV_R(28, R(31) + 136);
    LFS(30, R(31) + 116);
    NV_R(27, R(31) + 152);
    LFS(31, R(31) + 176);
    NV_R(30, sp + 10);
    NV_R(29, sp + 8);
    NV_R(23, 0);
    NV_R(21, 0x80430000u);
    for (;;) {
        if (CMPS(R(24), R(23)) != 0) {
            LFS(0, R(22) + AC_POS_Z);
            LFS(1, R(22) + AC_POS_Y);
            LFS(2, R(22) + AC_POS_X);
            STFS(sp + 36, 2);
            STFS(sp + 40, 1);
            STFS(sp + 44, 0);
            st16(base, sp + 10, R(26));
            { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(29) * F(0));
            BL(0x8089F0DCu, hle_CosFIdx__Q24nw4r4mathFf);
            FS(1, F(30) * F(1));
            LFS(0, R(22) + 2424);
            st16(base, sp + 8, R(26));
            FS(0, F(0) + F(1));
            STFS(sp + 36, 0);
            { uint32_t ea_ = (R(29) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(29) * F(0));
            BL(0x8089F0FCu, hle_SinFIdx__Q24nw4r4mathFf);
            FS(1, F(30) * F(1));
            LFS(0, R(22) + 2428);
            cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
            R(3) = 0;
            STFS(sp + 44, 31);
            FS(0, F(0) + F(1));
            STFS(sp + 40, 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(22) + 2508);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int skip_9 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(23) - 2;
                    if (CMPU(R(0), 0x1u) > 0) {
                        skip_9 = 1;
                    }
                    if (!skip_9) {
                        R(3) = 1;
                        skip_9 = 1;
                    }
                }
                if (!skip_9) {
                    if (CMPU(R(23), 0x1u) <= 0) {
                        R(3) = 1;
                    }
                }
                R(0) = gm_u32(R(28) + 0);
                R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            } else {
                R(0) = gm_u32(R(22) + 2508);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int skip_10 = 0;
                if (CR_BIT(ctx, 2)) {
                    if (CMPS(R(23), 3) != 0) {
                        skip_10 = 1;
                    }
                    if (!skip_10) {
                        R(3) = 1;
                        skip_10 = 1;
                    }
                }
                if (!skip_10) {
                    if (CMPS(R(23), 1) == 0) {
                        R(3) = 1;
                    }
                }
                R(0) = gm_u32(R(27) + 0);
                R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            }
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(22) + FB_PARAM);
                R(4) = R(4) | 0x301u;
                R(5) = sp + 36;
                R(3) = 347;
                R(0) = R(0) & 0x300000u;
                R(6) = 0;
                R(4) = R(4) | R(0);
                R(7) = 0;
                BL(0x8089F1B0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                NV_R(20, gm_u32(R(21) - 25248));
                R(3) = sp + 16;
                R(4) = sp + 36;
                BL(0x8089F1C0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(20);
                R(5) = sp + 16;
                R(4) = 677;
                R(6) = 0;
                BL(0x8089F1D4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
        NV_R(23, R(23) + 1);
        NV_R(28, R(28) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
        NV_R(27, R(27) + 4);
        NV_R(26, R(26) + 16384);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = ld16(base, (R(22) + 2516));
    R(3) = R(31) + 168;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFu) != 0; R(0) = (v_ >> 13); }
    R(0) = gm_u8(R(3) + R(0));
    gm_set_u8(R(22) + 2565, (uint8_t)R(0));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(22) + 2436);
        STFS(sp + 24, 0);
        R(3) = RDC_DATA_A778;
        LFS(0, R(31) + 180);
        R(5) = sp + 24;
        LFS(1, R(22) + 2440);
        R(4) = 0;
        STFS(sp + 28, 1);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 32, 0);
        BL(0x8089F23Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(0) = gm_u8(R(22) + 2565);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(22) + 2448);
        STFS(sp + 24, 0);
        R(3) = RDC_DATA_A778;
        LFS(0, R(31) + 180);
        R(5) = sp + 24;
        LFS(1, R(22) + 2452);
        R(4) = 0;
        STFS(sp + 28, 1);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 32, 0);
        BL(0x8089F27Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(0) = gm_u8(R(22) + 2565);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(22) + 2460);
        STFS(sp + 24, 0);
        R(3) = RDC_DATA_A778;
        LFS(0, R(31) + 180);
        R(5) = sp + 24;
        LFS(1, R(22) + 2464);
        R(4) = 0;
        STFS(sp + 28, 1);
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 32, 0);
        BL(0x8089F2BCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(11) = sp + 96;
}

/* 0x8089F2F0: not read further (by use): no calls */
static void rdc_9f2f0(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_1_ADA0);
    R(4) = 1;
    gm_set_u32(R(3) + 2532, R(4));
    gm_set_u8(R(3) + 2567, (uint8_t)R(0));
    gm_set_u32(R(3) + 2536, R(0));
    gm_set_u8(R(3) + 2552, (uint8_t)R(0));
    STFS(R(3) + 2472, 0);
    STFS(R(3) + 2476, 0);
    gm_set_u32(R(3) + 2544, R(0));
    gm_set_u32(R(3) + 2548, R(0));
    STFS(R(3) + 2488, 0);
    STFS(R(3) + 2492, 0);
    STFS(R(3) + 2496, 0);
    STFS(R(3) + 2500, 0);
}

/* 0x8089F340: not read further (by use): no calls; fields + 2552 */
static void rdc_9f340(GM_CTX) {
    R(0) = gm_u8(R(3) + 2552);
    R(3) = 0;
    LFS(3, R(4) + 0);
    if (CMPS(R(0), 0) == 0) {
        FS(3, F(3) + F(2));
        if (!wm_fge(GM_PASS, 3, 1)) {
            STFS(R(4) + 0, 3);
            return;
        }
        FU(3) = FU(1);
        R(3) = 1;
        STFS(R(4) + 0, 3);
        return;
    }
    R(5) = 0x80940000u;
    FS(3, F(3) - F(2));
    LFS(0, F_1_ADA0);
    if (wm_fle(GM_PASS, 3, 0)) {
        FU(3) = FU(0);
        R(3) = 1;
    }
    STFS(R(4) + 0, 3);
}

/* 0x8089F3A0: not read further (by use): calls rdc_9f340; fields + 2380, + 2384, + 2472, + 2476, + 2532, + 2544, + 2548, + 2552 */
static void rdc_9f3a0(GM_CTX) {
    I2_FN(0x8089F3A0u);
    NV_R(31, R(3));
    NV_R(30, RDC_RO_AD58);
    R(0) = gm_u32(R(3) + 2532);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2548);
        NV_R(29, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_11 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 184);
            R(4) = R(3) + 2476;
            LFS(2, R(30) + 188);
            BL(0x8089F3F8u, hle_fn_2_131B90);
            if (CMPS(R(3), 0) == 0) {
                skip_11 = 1;
            }
            if (!skip_11) {
                R(0) = 1;
                gm_set_u32(R(31) + 2548, R(0));
                NV_R(29, 1);
                skip_11 = 1;
            }
        }
        if (!skip_11) {
            NV_R(29, 1);
        }
        R(0) = gm_u32(R(31) + 2544);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_12 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 192);
            R(3) = R(31);
            LFS(2, R(30) + 196);
            R(4) = R(31) + 2472;
            BL(0x8089F434u, hle_fn_2_131B90);
            if (CMPS(R(3), 0) == 0) {
                skip_12 = 1;
            }
            if (!skip_12) {
                R(0) = 1;
                gm_set_u32(R(31) + 2544, R(0));
                NV_R(29, R(29) + 1);
                skip_12 = 1;
            }
        }
        if (!skip_12) {
            NV_R(29, R(29) + 1);
        }
        if (CMPS(R(29), 2) != 0) {
            skip_13 = 1;
        }
        if (!skip_13) {
            R(0) = gm_u8(R(31) + 2552);
            R(3) = 0;
            gm_set_u32(R(31) + 2544, R(3));
            R(0) = R(0) ^ 0x1u;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(R(31) + 2548, R(3));
            gm_set_u8(R(31) + 2552, (uint8_t)R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_13 = 1;
            }
            if (!skip_13) {
                R(0) = 2;
                gm_set_u32(R(31) + 2532, R(0));
                skip_13 = 1;
            }
        }
    }
    if (!skip_13) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(3) + 2552);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 200);
                R(0) = R(0) ^ 0x1u;
                LFS(0, R(30) + 204);
                STFS(R(3) + 2476, 1);
                STFS(R(3) + 2472, 0);
                gm_set_u8(R(3) + 2552, (uint8_t)R(0));
            } else {
                R(4) = gm_u32(R(3) + 2536);
                R(5) = R(0) ^ 0x1u;
                LFS(0, R(30) + 72);
                R(0) = R(4) + 1;
                STFS(R(3) + 2476, 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                STFS(R(3) + 2472, 0);
                gm_set_u8(R(3) + 2552, (uint8_t)R(5));
                gm_set_u32(R(3) + 2536, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 2532, R(0));
                    gm_set_u8(R(3) + 2565, (uint8_t)R(0));
                    STFS(R(3) + 2380, 0);
                    STFS(R(3) + 2384, 0);
                    STFS(R(3) + 2388, 0);
                    STFS(R(3) + 2392, 0);
                    STFS(R(3) + 2396, 0);
                    STFS(R(3) + 2408, 0);
                    STFS(R(3) + 2412, 0);
                    STFS(R(3) + 2416, 0);
                    STFS(R(3) + 2420, 0);
                    return;
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + 2567);
    LFS(0, R(31) + 2472);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(31) + 2380, 0);
    R(3) = R(31) + R(0);
    LFS(0, R(31) + 2476);
    STFS(R(3) + 2488, 0);
    R(3) = gm_u8(R(31) + 2567);
    R(0) = gm_u8(R(31) + 2565);
    R(4) = R(3) - 2;
    R(3) = R(3) + 1;
    R(4) = rotl32(R(4), 2) & 0xCu;
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    R(4) = R(31) + R(4);
    LFS(1, R(4) + 2488);
    R(0) = R(3) & 0x3u;
    STFS(R(31) + 2384, 1);
    gm_set_u8(R(31) + 2567, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 2380);
        STFS(R(31) + 2392, 0);
        STFS(R(31) + 2396, 1);
    }
    R(0) = gm_u8(R(31) + 2565);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2380);
        LFS(0, R(31) + 2384);
        STFS(R(31) + 2408, 1);
        STFS(R(31) + 2412, 0);
    }
    R(0) = gm_u8(R(31) + 2565);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2380);
        LFS(0, R(31) + 2384);
        STFS(R(31) + 2416, 1);
        STFS(R(31) + 2420, 0);
    }
}

/* 0x8089F5C0: not read further (by use): no calls; fields + 172, + 176 */
static void rdc_9f5c0(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80940000u;
    R(5) = gm_u32(R(5) - 25088);
    R(6) = 0;
    LFS(1, F_28);
    LFS(2, R(5) + 56);
    LFS(3, R(5) + 64);
    FS(4, F(2) - F(1));
    LFS(0, R(3) + AC_POS_X);
    FS(5, F(2) + F(3));
    LFS(2, R(5) + 60);
    LFS(3, R(5) + 68);
    cr_fcmp(ctx, 0, F(4), F(0));
    FS(3, F(2) - F(3));
    FS(5, F(5) + F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        if (wm_fge(GM_PASS, 5, 0)) {
            LFS(0, R(3) + 176);
            if (wm_fge(GM_PASS, 2, 0)) {
                if (wm_fle(GM_PASS, 3, 0)) {
                    R(6) = 1;
                }
            }
        }
    }
    R(0) = (uint32_t)-(int32_t)R(6);
    R(0) = R(0) | R(6);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8089F640: not read further (by use): calls rdc_9ee10 */
static void rdc_9f640(GM_CTX) {
    I2_FN(0x8089F640u);
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24640);
    R(0) = gm_u8(R(4) + 24);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8089F664u, hle_fn_2_131660);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8089F680: daRotDokanCannon_c::initializeState_RotationWait (its StateID's, sinit) */
static void rdc_initializeState_RotationWait(GM_CTX) {
    R(0) = 24;
    gm_set_u32(R(3) + 2512, R(0));
}

/* 0x8089F690: daRotDokanCannon_c::finalizeState_RotationWait (its StateID's, sinit) */
static void rdc_finalizeState_RotationWait(GM_CTX) {
    return;
}

/* 0x8089F6A0: daRotDokanCannon_c::executeState_RotationWait (its StateID's, sinit) */
static void rdc_executeState_RotationWait(GM_CTX) {
    I2_FN(0x8089F6A0u);
    NV_R(31, R(3));
    BL(0x8089F6B8u, hle_fn_2_131E90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 2512);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 2512, R(0));
        }
        R(0) = gm_u32(R(31) + 2512);
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = R(31);
            BL(0x8089F6E8u, hle_fn_2_131B40);
        }
        R(0) = gm_u32(R(31) + 2512);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x8089F6FCu, hle_fn_2_131E10);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                BL(0x8089F70Cu, hle_fn_2_1317D0);
            }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RDC_SID_ROTATIONMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x8089F728u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31);
        BL(0x8089F730u, hle_fn_2_131660);
    }
}

/* 0x8089F750: daRotDokanCannon_c::initializeState_RotationMove (its StateID's, sinit) */
static void rdc_initializeState_RotationMove(GM_CTX) {
    R(0) = (int16_t)ld16(base, (R(3) + 2516));
    R(5) = 60;
    R(4) = 0;
    gm_set_u32(R(3) + 2512, R(5));
    st16(base, (R(3) + 2530), R(4));
    st16(base, (R(3) + 2518), R(0));
}

/* 0x8089F770: daRotDokanCannon_c::finalizeState_RotationMove (its StateID's, sinit) */
static void rdc_finalizeState_RotationMove(GM_CTX) {
    return;
}

/* 0x8089F780: daRotDokanCannon_c::executeState_RotationMove (its StateID's, sinit) */
static void rdc_executeState_RotationMove(GM_CTX) {
    I2_FN(0x8089F780u);
    NV_R(31, R(3));
    BL(0x8089F798u, hle_fn_2_131E90);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = gm_u32(R(31) + 2512);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 2512, R(0));
    }
    R(0) = gm_u32(R(31) + 2512);
    if (CMPS(R(0), 0) == 0) {
        R(3) = ld16(base, (R(31) + 2530));
        R(4) = 0;
        R(0) = R(3) + 512;
        st16(base, (R(31) + 2530), R(0));
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x2600u) >= 0) {
            R(0) = 9728;
            st16(base, (R(31) + 2530), R(0));
            R(4) = 1;
        }
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), 0) != 0) {
            R(3) = ld16(base, (R(31) + 2530));
            R(0) = (int16_t)ld16(base, (R(31) + 2518));
            R(0) = R(0) - R(3);
            st16(base, (R(31) + 2516), R(0));
        } else {
            R(3) = (int16_t)ld16(base, (R(31) + 2518));
            R(0) = ld16(base, (R(31) + 2530));
            R(0) = R(3) + R(0);
            st16(base, (R(31) + 2516), R(0));
        }
        R(3) = 16384;
        R(5) = (int16_t)ld16(base, (R(31) + 2516));
        R(3) = R(3) + 16384;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = R(3) + 16384;
        R(4) = R(5) + 16384;
        R(0) = (int16_t)R(0);
        R(3) = R(5) + R(3);
        R(0) = R(5) + R(0);
        R(5) = (uint32_t)-(int32_t)R(5);
        R(4) = (uint32_t)-(int32_t)R(4);
        R(3) = (uint32_t)-(int32_t)R(3);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(31) + 2522), R(5));
        st16(base, (R(31) + 2524), R(4));
        st16(base, (R(31) + 2526), R(3));
        st16(base, (R(31) + 2528), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RDC_SID_RETURNROTATIONMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x8089F87Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31);
    BL(0x8089F884u, hle_fn_2_131660);
}

/* 0x8089F8A0: daRotDokanCannon_c::initializeState_ReturnRotationMove (its StateID's, sinit) */
static void rdc_initializeState_ReturnRotationMove(GM_CTX) {
    return;
}

/* 0x8089F8B0: daRotDokanCannon_c::finalizeState_ReturnRotationMove (its StateID's, sinit) */
static void rdc_finalizeState_ReturnRotationMove(GM_CTX) {
    return;
}

/* 0x8089F8C0: daRotDokanCannon_c::executeState_ReturnRotationMove (its StateID's, sinit) */
static void rdc_executeState_ReturnRotationMove(GM_CTX) {
    I2_FN(0x8089F8C0u);
    NV_R(31, R(3));
    BL(0x8089F8D8u, hle_fn_2_131E90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = ld16(base, (R(31) + 2530));
        R(0) = R(3) - 512;
        st16(base, (R(31) + 2530), R(0));
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x2000u) <= 0) {
            R(0) = 8192;
            st16(base, (R(31) + 2530), R(0));
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(31) + 916);
            R(4) = RDC_SID_ROTATIONWAIT;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8089F91Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u8(R(31) + 840);
        if (CMPS(R(0), 0) != 0) {
            R(3) = ld16(base, (R(31) + 2530));
            R(0) = (int16_t)ld16(base, (R(31) + 2518));
            R(0) = R(0) - R(3);
            st16(base, (R(31) + 2516), R(0));
        } else {
            R(3) = (int16_t)ld16(base, (R(31) + 2518));
            R(0) = ld16(base, (R(31) + 2530));
            R(0) = R(3) + R(0);
            st16(base, (R(31) + 2516), R(0));
        }
        R(4) = 16384;
        R(6) = (int16_t)ld16(base, (R(31) + 2516));
        R(4) = R(4) + 16384;
        R(3) = R(31);
        R(0) = R(4) + 16384;
        R(5) = R(6) + 16384;
        R(0) = (int16_t)R(0);
        R(4) = R(6) + R(4);
        R(0) = R(6) + R(0);
        R(6) = (uint32_t)-(int32_t)R(6);
        R(5) = (uint32_t)-(int32_t)R(5);
        R(4) = (uint32_t)-(int32_t)R(4);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(31) + 2522), R(6));
        st16(base, (R(31) + 2524), R(5));
        st16(base, (R(31) + 2526), R(4));
        st16(base, (R(31) + 2528), R(0));
        BL(0x8089F994u, hle_fn_2_131660);
    }
}

/* 0x8089F9B0: daRotDokanCannon_c::dtor (vtable 0x8097A788 + 0x48) */
static void rdc_dtor(GM_CTX) {
    I2_FN(0x8089F9B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 5;
        R(3) = R(3) + 1240;
        BL(0x8089F9ECu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1176;
        R(4) = -1;
        BL(0x8089F9F8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1112;
        R(4) = -1;
        BL(0x8089FA04u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1048;
        R(4) = -1;
        BL(0x8089FA10u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x8089FA1Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30) + 984;
        R(4) = -1;
        BL(0x8089FA28u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8089FA34u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8089FA44u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8089FA60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rdc_sinit(GM_CTX) {
    I2_FN(0x8089FA60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, RDC_PROFILE);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(R(29) + 464));
    R(6) = R(29) + 476;
    R(5) = R(29) + 488;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RDC_BSS_EB78);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 572;
    R(10) = gm_u32(R(29) + 476);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 488);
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
    BL(0x8089FAE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, RDC_DATA_A98C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808A0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 800;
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
    BL(0x8089FB4Cu, __register_global_object_8076D820);
    R(3) = R(29) + 500;
    R(6) = R(29) + 512;
    R(5) = R(29) + 524;
    NV_R(27, gm_u32(R(29) + 500));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 616;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 512);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 524);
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
    BL(0x8089FBACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 800;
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
    BL(0x8089FC08u, __register_global_object_8076D820);
    R(3) = R(29) + 536;
    R(6) = R(29) + 548;
    R(5) = R(29) + 560;
    NV_R(27, gm_u32(R(29) + 536));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 660;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 548);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 560);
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
    BL(0x8089FC68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 800;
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
    BL(0x8089FCC4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x8089FE60: the profile's build (AC_ROTATION_GHOST_PARENT): new daRotarionGhostParent_c, its constructor inlined (the vtable 0x8097A9D0) */
static void rgp_build(GM_CTX) {
    I2_FN(0x8089FE60u);
    R(3) = 1120;
    BL(0x8089FE78u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089FE88u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RGP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8089FEB0: daRotarionGhostParent_c::create (vtable 0x8097A9D0 + 0x8) */
static void rgp_create(GM_CTX) {
    I2_FN(0x8089FEB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(11) = gm_u32(R(3) + FB_PARAM);
    R(6) = 0x43300000u;
    R(7) = 0x80940000u;
    gm_set_u32(sp + 24, R(6));
    R(8) = rotl32(R(11), 12) & 0xFu;
    R(5) = rotl32(R(11), 8) & 0xFu;
    R(8) = R(8) + 1;
    gm_set_u32(sp + 32, R(6));
    R(0) = R(5) + 1;
    R(10) = R(11) & 0xFu;
    R(5) = rotl32(R(8), 4) & 0xFFFFFFF0u;
    gm_set_u32(sp + 28, R(5));
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    { uint32_t ea_ = (R(7) - 20936); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(9) = rotl32(R(11), 20) & 0xFu;
    gm_set_u32(sp + 36, R(0));
    R(7) = ((int32_t)R(9) * 60);
    FS(1, F(0) - F(2));
    R(8) = rotl32(R(11), 16) & 0xFu;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(9) = rotl32(R(11), 28) & 0xFu;
    R(5) = R(8) + 1;
    FS(0, F(0) - F(2));
    R(6) = rotl32(R(11), 24) & 0xFu;
    gm_set_u32(R(3) + 1072, R(10));
    R(8) = 0;
    R(4) = 0x10000u;
    gm_set_u32(R(3) + 1076, R(9));
    R(0) = R(4) - 8206;
    R(4) = R(5) & 0xFFFFu;
    CR0(ctx, R(4));
    gm_set_u32(R(3) + 1080, R(6));
    NV_R(27, R(3));
    NV_R(29, 0);
    NV_R(28, 0);
    gm_set_u32(R(3) + 1084, R(7));
    R(0) = divw((int32_t)R(0), (int32_t)R(4));
    st16(base, (R(3) + 1092), R(5));
    STFS(R(3) + 1100, 1);
    STFS(R(3) + 1104, 0);
    STFS(R(3) + 1108, 1);
    gm_set_u32(R(3) + 976, R(8));
    st16(base, (R(3) + 1040), R(8));
    gm_set_u32(R(3) + 980, R(8));
    st16(base, (R(3) + 1042), R(8));
    gm_set_u32(R(3) + 984, R(8));
    st16(base, (R(3) + 1044), R(8));
    gm_set_u32(R(3) + 988, R(8));
    st16(base, (R(3) + 1046), R(8));
    gm_set_u32(R(3) + 992, R(8));
    st16(base, (R(3) + 1048), R(8));
    gm_set_u32(R(3) + 996, R(8));
    st16(base, (R(3) + 1050), R(8));
    gm_set_u32(R(3) + 1000, R(8));
    st16(base, (R(3) + 1052), R(8));
    gm_set_u32(R(3) + 1004, R(8));
    st16(base, (R(3) + 1054), R(8));
    gm_set_u32(R(3) + 1008, R(8));
    st16(base, (R(3) + 1056), R(8));
    gm_set_u32(R(3) + 1012, R(8));
    st16(base, (R(3) + 1058), R(8));
    gm_set_u32(R(3) + 1016, R(8));
    st16(base, (R(3) + 1060), R(8));
    gm_set_u32(R(3) + 1020, R(8));
    st16(base, (R(3) + 1062), R(8));
    gm_set_u32(R(3) + 1024, R(8));
    st16(base, (R(3) + 1064), R(8));
    gm_set_u32(R(3) + 1028, R(8));
    st16(base, (R(3) + 1066), R(8));
    gm_set_u32(R(3) + 1032, R(8));
    st16(base, (R(3) + 1068), R(8));
    gm_set_u32(R(3) + 1036, R(8));
    st16(base, (R(3) + 1070), R(8));
    st16(base, (R(3) + 1094), R(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80940000u;
        NV_R(31, sp + 10);
        LFS(31, F_0_00390625_AE30);
        NV_R(30, sp + 8);
        for (;;) {
            R(0) = ld16(base, (R(27) + 1092));
            if (CMPS(R(28), R(0)) >= 0) break;
            GM_LOOP();
            LFS(0, R(27) + 180);
            LFS(1, R(27) + 176);
            LFS(2, R(27) + 172);
            STFS(sp + 12, 2);
            STFS(sp + 16, 1);
            STFS(sp + 20, 0);
            st16(base, sp + 10, R(29));
            { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(31) * F(0));
            BL(0x808A0034u, hle_CosFIdx__Q24nw4r4mathFf);
            LFS(2, R(27) + 1108);
            LFS(0, sp + 12);
            FS(1, F(2) * F(1));
            st16(base, sp + 8, R(29));
            FS(0, F(0) + F(1));
            STFS(sp + 12, 0);
            { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
            FS(1, F(31) * F(0));
            BL(0x808A0058u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(2, R(27) + 1108);
            R(3) = R(27);
            LFS(0, sp + 16);
            R(5) = R(28);
            FS(1, F(2) * F(1));
            R(4) = sp + 12;
            FS(0, F(0) + F(1));
            STFS(sp + 16, 0);
            BL(0x808A007Cu, hle_fn_2_132A70);
            R(0) = (int16_t)ld16(base, (R(27) + 1094));
            NV_R(28, R(28) + 1);
            NV_R(29, R(29) + R(0));
        }
    }
    R(12) = gm_u32(R(27) + 916);
    R(3) = R(27) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = RGP_SID_ROTETIONSMALLWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808A00B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x808A00E0: daRotarionGhostParent_c::execute (vtable 0x8097A9D0 + 0x20) */
static void rgp_execute(GM_CTX) {
    I2_FN(0x808A00E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1088);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1088, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A0118u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808A0124u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A0140: daRotarionGhostParent_c::draw (vtable 0x8097A9D0 + 0x2C) */
static void rgp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808A0150: daRotarionGhostParent_c::doDelete (vtable 0x8097A9D0 + 0x14) */
static void rgp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808A0160: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 1094, + 1096, + 1108 */
static void rgp_a0160(GM_CTX) {
    I2_FN(0x808A0160u);
    gptr sp = gm_frame_sp;
    R(4) = R(4) & 0xFFFFu;
    R(7) = sp + 10;
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(6) = (int16_t)ld16(base, (R(3) + 1094));
    R(0) = (int16_t)ld16(base, (R(3) + 1096));
    R(4) = ((int32_t)R(6) * (int32_t)R(4));
    NV_R(30, (int16_t)R(4));
    NV_R(30, R(30) + R(0));
    st16(base, sp + 10, R(30));
    { uint32_t ea_ = (R(7) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625_AE30);
    FS(1, F(0) * F(1));
    BL(0x808A01B8u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(28) + 1108);
    R(3) = sp + 8;
    LFS(0, R(28) + AC_POS_X);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + 0, 0);
    st16(base, sp + 8, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 20944);
    FS(1, F(0) * F(1));
    BL(0x808A01E4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(28) + 1108);
    LFS(0, R(28) + AC_POS_Y);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(29) + 4, 0);
}

/* 0x808A0220: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc; fields + 911 */
static void rgp_a0220(GM_CTX) {
    I2_FN(0x808A0220u);
    R(6) = R(4);
    R(7) = 0;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(4) = R(30);
    R(8) = gm_u8(R(3) + 911);
    R(3) = 369;
    BL(0x808A0254u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(3) + 0);
        R(3) = R(30) + R(0);
        gm_set_u32(R(3) + 976, R(4));
    }
}

/* 0x808A0290: not read further (by use): no calls; fields + 1072, + 1076, + 1096 */
static void rgp_a0290(GM_CTX) {
    R(0) = gm_u32(R(3) + 1072);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 1076);
        R(4) = RGP_RO_AE40;
        R(5) = (int16_t)ld16(base, (R(3) + 1096));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (int16_t)ld16(base, (R(4) + R(0)));
        R(0) = R(5) + R(0);
        st16(base, (R(3) + 1096), R(0));
        return;
    }
    R(5) = gm_u32(R(3) + 1076);
    R(4) = RGP_RO_AE40;
    R(0) = (int16_t)ld16(base, (R(3) + 1096));
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(5)));
    R(0) = R(0) - R(4);
    st16(base, (R(3) + 1096), R(0));
}

/* 0x808A02F0: daRotarionGhostParent_c::initializeState_RotetionSmallWait (its StateID's, sinit) */
static void rgp_initializeState_RotetionSmallWait(GM_CTX) {
    return;
}

/* 0x808A0300: daRotarionGhostParent_c::finalizeState_RotetionSmallWait (its StateID's, sinit) */
static void rgp_finalizeState_RotetionSmallWait(GM_CTX) {
    return;
}

/* 0x808A0310: daRotarionGhostParent_c::executeState_RotetionSmallWait (its StateID's, sinit) */
static void rgp_executeState_RotetionSmallWait(GM_CTX) {
    I2_FN(0x808A0310u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1088);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = RGP_SID_ROTETIONBIGZOOM;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A0348u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808A0350u, hle_fn_2_132AE0);
}

/* 0x808A0370: daRotarionGhostParent_c::initializeState_RotetionBigZoom (its StateID's, sinit) */
static void rgp_initializeState_RotetionBigZoom(GM_CTX) {
    return;
}

/* 0x808A0380: daRotarionGhostParent_c::finalizeState_RotetionBigZoom (its StateID's, sinit) */
static void rgp_finalizeState_RotetionBigZoom(GM_CTX) {
    R(0) = gm_u32(R(3) + 1084);
    gm_set_u32(R(3) + 1088, R(0));
}

/* 0x808A0390: daRotarionGhostParent_c::executeState_RotetionBigZoom (its StateID's, sinit) */
static void rgp_executeState_RotetionBigZoom(GM_CTX) {
    I2_FN(0x808A0390u);
    R(4) = RGP_RO_AE48;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1080);
    LFS(2, R(3) + 1108);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + 1104);
    LFS(1, R(4) + R(0));
    FS(1, F(2) + F(1));
    STFS(R(3) + 1108, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(3) + 1108, 0);
        R(4) = RGP_SID_ROTETIONBIGWAIT;
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A03F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808A03F8u, hle_fn_2_132AE0);
}

/* 0x808A0410: daRotarionGhostParent_c::initializeState_RotetionBigWait (its StateID's, sinit) */
static void rgp_initializeState_RotetionBigWait(GM_CTX) {
    return;
}

/* 0x808A0420: daRotarionGhostParent_c::finalizeState_RotetionBigWait (its StateID's, sinit) */
static void rgp_finalizeState_RotetionBigWait(GM_CTX) {
    return;
}

/* 0x808A0430: daRotarionGhostParent_c::executeState_RotetionBigWait (its StateID's, sinit) */
static void rgp_executeState_RotetionBigWait(GM_CTX) {
    I2_FN(0x808A0430u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1088);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = RGP_SID_ROTETIONSMALLZOOM;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A0468u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808A0470u, hle_fn_2_132AE0);
}

/* 0x808A0490: daRotarionGhostParent_c::initializeState_RotetionSmallZoom (its StateID's, sinit) */
static void rgp_initializeState_RotetionSmallZoom(GM_CTX) {
    return;
}

/* 0x808A04A0: daRotarionGhostParent_c::finalizeState_RotetionSmallZoom (its StateID's, sinit) */
static void rgp_finalizeState_RotetionSmallZoom(GM_CTX) {
    R(0) = gm_u32(R(3) + 1084);
    gm_set_u32(R(3) + 1088, R(0));
}

/* 0x808A04B0: daRotarionGhostParent_c::executeState_RotetionSmallZoom (its StateID's, sinit) */
static void rgp_executeState_RotetionSmallZoom(GM_CTX) {
    I2_FN(0x808A04B0u);
    R(4) = RGP_RO_AE48;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1080);
    LFS(2, R(3) + 1108);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + 1100);
    LFS(1, R(4) + R(0));
    FS(1, F(2) - F(1));
    STFS(R(3) + 1108, 1);
    if (wm_fle(GM_PASS, 1, 0)) {
        STFS(R(3) + 1108, 0);
        R(4) = RGP_SID_ROTETIONSMALLWAIT;
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A0510u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808A0518u, hle_fn_2_132AE0);
}

/* 0x808A0530: daRotarionGhostParent_c::dtor (vtable 0x8097A9D0 + 0x48) */
static void rgp_dtor(GM_CTX) {
    I2_FN(0x808A0530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808A055Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A056Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A0590: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rgp_sinit(GM_CTX) {
    I2_FN(0x808A0590u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, RGP_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RGP_BSS_EC38);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 384;
    R(10) = gm_u32(R(29) + 252);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 264);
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
    BL(0x808A0614u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, RGP_DATA_AC10);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x808A0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 2256;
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
    BL(0x808A067Cu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 436;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 300);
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
    BL(0x808A06DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 2256;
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
    BL(0x808A0738u, __register_global_object_8076D820);
    R(3) = R(29) + 312;
    R(6) = R(29) + 324;
    R(5) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 488;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 336);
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
    BL(0x808A0798u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 2256;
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
    BL(0x808A07F4u, __register_global_object_8076D820);
    R(3) = R(29) + 348;
    R(6) = R(29) + 360;
    R(5) = R(29) + 372;
    NV_R(27, gm_u32(R(29) + 348));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 540;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 360);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 372);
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
    BL(0x808A0854u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 2256;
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
    BL(0x808A08B0u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x808A0A50: the profile's build (AC_SHIP_CANNON): new daShipCannon_c, its constructor inlined (the vtable 0x8097ACB8) */
static void sc_build(GM_CTX) {
    I2_FN(0x808A0A50u);
    R(3) = 1632;
    BL(0x808A0A68u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A0A78u, __ct__13dActorState_cFv_80066FC0);
        R(3) = SC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(4) = SC_MEMBER_VT_AD98;
        gm_set_u32(R(31) + 976, R(4));
        R(3) = R(31) + 984;
        gm_set_u32(R(31) + 980, R(31));
        BL(0x808A0A9Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1012, R(0));
        R(3) = R(31) + 1016;
        BL(0x808A0AACu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1080;
        BL(0x808A0AB4u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1308;
        BL(0x808A0ABCu, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808A0AE0: a member (vtable 0x8097AD98)'s destructor (this, flags; vtable 0x8097AD98) (by use) */
static void sc_mvtAD98_dtor(GM_CTX) {
    I2_FN(0x808A0AE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808A0B08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808A0B20: daShipCannon_c::create (vtable 0x8097ACB8 + 0x8) */
static void sc_create(GM_CTX) {
    I2_FN(0x808A0B20u);
    gptr sp = gm_frame_sp;
    NV_R(31, SC_RO_AE58);
    NV_R(30, R(3));
    LFS(0, R(31) + 36);
    R(9) = gm_u32(R(3) + FB_PARAM);
    STFS(R(3) + 1536, 0);
    R(4) = rotl32(R(9), 16) & 0xFu;
    R(7) = rotl32(R(9), 28) & 0xFu;
    R(0) = R(4) + 1;
    R(8) = R(9) & 0xFu;
    R(5) = ((int32_t)R(0) * 30);
    R(4) = R(31) + 32;
    R(0) = rotl32(R(9), 29) & 0x1Eu;
    gm_set_u32(R(3) + 1588, R(7));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(6) = rotl32(R(9), 24) & 0xFu;
    R(4) = rotl32(R(9), 20) & 0xFu;
    cr_cmp_u(ctx, 0, R(7), 0x1u);
    gm_set_u32(R(3) + 1584, R(8));
    gm_set_u32(R(3) + 1592, R(6));
    gm_set_u32(R(3) + 1600, R(4));
    gm_set_u32(R(3) + 1608, R(5));
    gm_set_u8(R(3) + 840, (uint8_t)R(8));
    STFS(R(3) + 1540, 0);
    STFS(R(3) + 1544, 0);
    STFS(R(3) + 1568, 0);
    STFS(R(3) + 1572, 0);
    STFS(R(3) + 1576, 0);
    STFS(R(3) + 1580, 0);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 176);
        LFS(0, R(31) + 40);
        FS(0, F(1) + F(0));
        STFS(R(3) + 176, 0);
    }
    R(5) = gm_u32(R(3) + 1588);
    R(4) = R(31) + 24;
    R(0) = gm_u32(R(3) + 1584);
    NV_R(29, 0);
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    LFS(4, R(31) + 36);
    R(0) = R(5) + R(0);
    LFS(3, R(31) + 44);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(2, R(31) + 48);
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(4) = R(30);
    st16(base, (R(3) + 1604), R(0));
    R(5) = sp + 48;
    LFS(1, R(31) + 52);
    R(8) = sp + 8;
    LFS(0, R(31) + 56);
    R(6) = 3;
    STFS(sp + 8, 4);
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    gm_set_u32(sp + 64, R(29));
    gm_set_u32(sp + 68, R(29));
    gm_set_u32(sp + 72, R(29));
    R(7) = gm_u8(R(3) + 911);
    R(3) = R(3) + 1080;
    BL(0x808A0C40u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(30) + 1080;
    BL(0x808A0C48u, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(31) + 44);
    R(4) = R(30);
    LFS(2, R(31) + 60);
    R(3) = R(30) + 1308;
    LFS(1, R(31) + 52);
    R(5) = sp + 20;
    LFS(0, R(31) + 64);
    R(8) = sp + 8;
    STFS(sp + 20, 3);
    R(6) = 1;
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(29));
    gm_set_u32(sp + 40, R(29));
    gm_set_u32(sp + 44, R(29));
    R(7) = gm_u8(R(30) + 911);
    BL(0x808A0C90u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 1588);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = (int16_t)ld16(base, (R(30) + 1604));
        LFS(1, R(31) + 68);
        R(3) = R(3) + 0x10000u;
        LFS(0, R(31) + 56);
        R(0) = R(3) - 32768;
        STFS(R(30) + 208, 1);
        R(0) = (uint32_t)-(int32_t)R(0);
        STFS(R(30) + 212, 0);
        STFS(R(30) + 216, 1);
        st16(base, (R(30) + 1606), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(30) + 1604));
        LFS(1, R(31) + 68);
        LFS(0, R(31) + 72);
        R(0) = (uint32_t)-(int32_t)R(0);
        STFS(R(30) + 208, 1);
        STFS(R(30) + 212, 0);
        STFS(R(30) + 216, 1);
        st16(base, (R(30) + 1606), R(0));
    }
    R(3) = R(30) + 1308;
    R(4) = R(30) + 1606;
    BL(0x808A0CF4u, hle_setPtrToRotation__7PhysicsFPs);
    R(3) = R(30) + 1308;
    BL(0x808A0CFCu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(30);
    BL(0x808A0D04u, hle_fn_2_133920);
    R(0) = gm_u32(R(30) + 1592);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SC_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808A0D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SC_SID_ROTATIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808A0D4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(30) + 1596, R(0));
    }
    NV_R(31, gm_u32(sp + 92));
    R(3) = 1;
}

/* 0x808A0D80: daShipCannon_c::execute (vtable 0x8097ACB8 + 0x20) */
static void sc_execute(GM_CTX) {
    I2_FN(0x808A0D80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A0DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808A0DB0u, hle_fn_2_1336B0);
    R(3) = R(31);
    BL(0x808A0DB8u, hle_fn_2_133E50);
    R(3) = R(31) + 1080;
    BL(0x808A0DC0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31) + 1308;
    BL(0x808A0DC8u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808A0DD4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A0DF0: daShipCannon_c::draw (vtable 0x8097ACB8 + 0x2C) */
static void sc_draw(GM_CTX) {
    I2_FN(0x808A0DF0u);
    { uint32_t ea_ = R(3) + 1016; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A0E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808A0E20: daShipCannon_c::doDelete (vtable 0x8097ACB8 + 0x14) */
static void sc_doDelete(GM_CTX) {
    I2_FN(0x808A0E20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1080;
    BL(0x808A0E3Cu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31) + 1308;
    BL(0x808A0E44u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A0E60: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void sc_calcModel_e60(GM_CTX) {
    I2_FN(0x808A0E60u);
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
    BL(0x808A0EB4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808A0EC8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808A0EDCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808A0EF0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808A0F04u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1016;
    R(4) = R(31) + 124;
    BL(0x808A0F10u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1016;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808A0F1Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1016;
    R(4) = 0;
    BL(0x808A0F28u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1016;
    R(5) = sp + 88;
    R(4) = 3;
    BL(0x808A0F38u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0);
    R(3) = sp + 40;
    LFS(2, F_8);
    FU(3) = FU(1);
    BL(0x808A0F54u, PSMTXTrans_801C0BD0);
    R(3) = sp + 88;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x808A0F64u, PSMTXConcat_801C0540);
    LFS(2, sp + 132);
    LFS(1, sp + 116);
    LFS(0, sp + 100);
    STFS(R(31) + 1548, 0);
    STFS(R(31) + 1552, 1);
    STFS(R(31) + 1556, 2);
}

/* 0x808A0F90: a member's virtual (its vtable 0x8097AD98 + 0xC) (by use) */
static void sc_mvtAD98_C(GM_CTX) {
    I2_FN(0x808A0F90u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(3) = R(6);
    BL(0x808A0FC4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(3) + R(30);
    } else {
        R(3) = 0;
    }
    R(4) = SC_DATA_AC54;
    BL(0x808A0FECu, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(28) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 32, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1604));
        R(3) = R(29);
        { uint32_t ea_ = (R(4) - 20824); FU(1) = ld64(base, ea_); }
        R(4) = sp + 20;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x808A1038u, hle_fn_80241710);
        STFS(sp + 28, 31);
        R(3) = R(29);
        R(4) = sp + 20;
        BL(0x808A1048u, hle_fn_80241AA0);
        return;
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(31) + R(30);
    } else {
        R(3) = 0;
    }
    R(4) = SC_DATA_AC68;
    BL(0x808A106Cu, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(28) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_AE7C);
        R(3) = R(29);
        LFS(1, R(5) + 1540);
        R(4) = sp + 8;
        LFS(2, R(5) + 1536);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x808A10A0u, fn_80241A00);
    }
}

/* 0x808A10D0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 .. (by use) */
static void sc_createModel_10d0(GM_CTX) {
    I2_FN(0x808A10D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 984;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A1104u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = SC_DATA_AC80;
    R(4) = R(31) - 21352;
    R(3) = R(3) + 4;
    BL(0x808A1124u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1012, R(3));
    R(3) = R(30) + 1012;
    R(4) = R(31) - 21352;
    BL(0x808A1134u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1016;
    R(4) = sp + 8;
    R(5) = R(30) + 984;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A1154u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1016;
    BL(0x808A115Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1016;
    R(4) = R(30) + 976;
    BL(0x808A1168u, hle_fn_8016A000);
    R(3) = R(30) + 984;
    BL(0x808A1170u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808A1190: probably an effect created; calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, sc_a1550; fields + 4, + 172, + 176, + 180, + 840, + 1548, + 1552, + 1588 (by use) */
static void sc_effect_1190(GM_CTX) {
    I2_FN(0x808A1190u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(7) = 0;
    R(5) = sp + 28;
    NV_R(31, SC_RO_AE58);
    R(9) = R(31) + 88;
    R(8) = R(31) + 104;
    LFS(0, R(31) + 68);
    R(4) = R(31) + 120;
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    STFS(sp + 28, 3);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    R(10) = gm_u32(R(3) + 1588);
    R(0) = gm_u8(R(3) + 840);
    R(10) = rotl32(R(10), 1) & 0xFFFFFFFEu;
    R(0) = R(10) + R(0);
    STFS(sp + 36, 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(9) + R(0));
    LFS(0, R(8) + R(0));
    FS(1, F(3) + F(1));
    R(0) = gm_u32(R(4) + R(0));
    FS(0, F(2) + F(0));
    STFS(sp + 28, 1);
    R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    STFS(sp + 32, 0);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = 347;
    R(0) = R(0) & 0x300000u;
    R(4) = R(4) | R(0);
    BL(0x808A1234u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 28;
    BL(0x808A1248u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 674;
    R(6) = 0;
    BL(0x808A125Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(1, R(29) + 1552);
    LFS(2, R(29) + 1548);
    R(3) = SC_DATA_ACA8;
    LFS(0, R(31) + 136);
    R(5) = sp + 16;
    STFS(sp + 16, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x808A1290u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(29);
    BL(0x808A1298u, hle_fn_2_133DA0);
}

/* 0x808A12C0: probably an effect created; calls create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, sc_a1550; fields + 172, + 176, + 180, + 840, + 1548, + 1552, + 1588, + 1600 (by use) */
static void sc_effect_12c0(GM_CTX) {
    I2_FN(0x808A12C0u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    NV_R(31, SC_RO_AE58);
    R(4) = R(31) + 104;
    LFS(0, R(31) + 68);
    R(5) = R(31) + 88;
    NV_R(30, R(3));
    LFS(1, R(31) + 52);
    LFS(2, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_Y);
    LFS(4, R(3) + AC_POS_X);
    STFS(sp + 28, 4);
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    R(6) = gm_u32(R(3) + 1588);
    R(0) = gm_u8(R(3) + 840);
    R(6) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(0) = R(6) + R(0);
    STFS(sp + 36, 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    LFS(2, R(5) + R(0));
    FS(0, F(0) - F(1));
    FS(1, F(4) + F(2));
    FS(0, F(3) + F(0));
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    R(0) = gm_u32(R(3) + 1600);
    if (CMPU(R(0), 0x2u) == 0) {
        R(7) = 1;
    }
    R(3) = gm_u32(R(30) + 1588);
    R(5) = rotl32(R(7), 6) & 0xFFFFFFC0u;
    R(0) = gm_u8(R(30) + 840);
    R(8) = R(5) | 0x30000000u;
    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(4) = R(31) + 144;
    R(0) = R(3) + R(0);
    R(5) = sp + 28;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = 133;
    R(0) = gm_u32(R(4) + R(0));
    R(6) = 0;
    R(7) = 0;
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(4) = R(8) | R(0);
    BL(0x808A1394u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 28;
    BL(0x808A13A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 674;
    R(6) = 0;
    BL(0x808A13BCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    LFS(1, R(30) + 1552);
    LFS(2, R(30) + 1548);
    R(3) = SC_DATA_ACA8;
    LFS(0, R(31) + 136);
    R(5) = sp + 16;
    STFS(sp + 16, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x808A13F0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30);
    BL(0x808A13F8u, hle_fn_2_133DA0);
}

/* 0x808A1420: not read further (by use): no calls; fields + 172, + 176 */
static void sc_a1420(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80940000u;
    R(5) = gm_u32(R(5) - 25088);
    R(6) = 0;
    LFS(2, F_16);
    LFS(3, R(5) + 56);
    LFS(1, R(3) + AC_POS_X);
    LFS(4, R(5) + 64);
    FS(6, F(3) + F(2));
    FS(0, F(2) + F(1));
    LFS(5, R(5) + 60);
    FS(4, F(3) + F(4));
    LFS(3, R(5) + 68);
    cr_fcmp(ctx, 0, F(6), F(0));
    FS(3, F(5) - F(3));
    FS(4, F(4) - F(2));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FS(0, F(1) - F(2));
        if (wm_fge(GM_PASS, 4, 0)) {
            LFS(0, R(3) + 176);
            if (wm_fge(GM_PASS, 5, 0)) {
                if (wm_fle(GM_PASS, 3, 0)) {
                    R(6) = 1;
                }
            }
        }
    }
    R(0) = (uint32_t)-(int32_t)R(6);
    R(0) = R(0) | R(6);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808A14B0: not read further (by use): calls sc_a1420, sc_effect_1190, sc_effect_12c0; fields + 1596, + 1600, + 1608 */
static void sc_a14b0(GM_CTX) {
    I2_FN(0x808A14B0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1596);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1596, R(0));
    }
    R(0) = gm_u32(R(3) + 1596);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x808A14ECu, hle_fn_2_133C70);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1600);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 180;
                gm_set_u32(R(31) + 1596, R(0));
                R(3) = R(31);
                BL(0x808A1510u, hle_fn_2_1339E0);
            } else {
                R(0) = gm_u32(R(31) + 1608);
                R(3) = 0x80430000u;
                gm_set_u32(R(31) + 1596, R(0));
                R(3) = gm_u32(R(3) - 24816);
                R(0) = gm_u32(R(3) + 332);
                if (CMPS(R(0), 8) < 0) {
                    R(3) = R(31);
                    BL(0x808A1538u, hle_fn_2_133B10);
                }
            }
        }
    }
}

/* 0x808A1550: not read further (by use): no calls */
static void sc_a1550(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_1_AE7C);
    R(4) = 1;
    gm_set_u32(R(3) + 1612, R(4));
    gm_set_u8(R(3) + 1629, (uint8_t)R(0));
    gm_set_u32(R(3) + 1616, R(0));
    gm_set_u8(R(3) + 1628, (uint8_t)R(0));
    STFS(R(3) + 1560, 0);
    STFS(R(3) + 1564, 0);
    gm_set_u32(R(3) + 1620, R(0));
    gm_set_u32(R(3) + 1624, R(0));
    STFS(R(3) + 1568, 0);
    STFS(R(3) + 1572, 0);
    STFS(R(3) + 1576, 0);
    STFS(R(3) + 1580, 0);
}

/* 0x808A15A0: not read further (by use): no calls; fields + 1628 */
static void sc_a15a0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1628);
    R(3) = 0;
    LFS(3, R(4) + 0);
    if (CMPS(R(0), 0) == 0) {
        FS(3, F(3) + F(2));
        if (!wm_fge(GM_PASS, 3, 1)) {
            STFS(R(4) + 0, 3);
            return;
        }
        FU(3) = FU(1);
        R(3) = 1;
        STFS(R(4) + 0, 3);
        return;
    }
    R(5) = 0x80940000u;
    FS(3, F(3) - F(2));
    LFS(0, F_1_AE7C);
    if (wm_fle(GM_PASS, 3, 0)) {
        FU(3) = FU(0);
        R(3) = 1;
    }
    STFS(R(4) + 0, 3);
}

/* 0x808A1600: not read further (by use): calls sc_a15a0; fields + 1560, + 1564, + 1612, + 1620, + 1624, + 1628, + 1629 */
static void sc_a1600(GM_CTX) {
    I2_FN(0x808A1600u);
    NV_R(31, R(3));
    NV_R(30, SC_RO_AE58);
    R(0) = gm_u32(R(3) + 1612);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_16 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1624);
        NV_R(29, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_14 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 160);
            R(4) = R(3) + 1564;
            LFS(2, R(30) + 164);
            BL(0x808A1658u, hle_fn_2_133DF0);
            if (CMPS(R(3), 0) == 0) {
                skip_14 = 1;
            }
            if (!skip_14) {
                R(0) = 1;
                gm_set_u32(R(31) + 1624, R(0));
                NV_R(29, 1);
                skip_14 = 1;
            }
        }
        if (!skip_14) {
            NV_R(29, 1);
        }
        R(0) = gm_u32(R(31) + 1620);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_15 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 168);
            R(3) = R(31);
            LFS(2, R(30) + 172);
            R(4) = R(31) + 1560;
            BL(0x808A1694u, hle_fn_2_133DF0);
            if (CMPS(R(3), 0) == 0) {
                skip_15 = 1;
            }
            if (!skip_15) {
                R(0) = 1;
                gm_set_u32(R(31) + 1620, R(0));
                NV_R(29, R(29) + 1);
                skip_15 = 1;
            }
        }
        if (!skip_15) {
            NV_R(29, R(29) + 1);
        }
        if (CMPS(R(29), 2) != 0) {
            skip_16 = 1;
        }
        if (!skip_16) {
            R(0) = gm_u8(R(31) + 1628);
            R(3) = 0;
            gm_set_u32(R(31) + 1620, R(3));
            R(0) = R(0) ^ 0x1u;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(R(31) + 1624, R(3));
            gm_set_u8(R(31) + 1628, (uint8_t)R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_16 = 1;
            }
            if (!skip_16) {
                R(0) = 2;
                gm_set_u32(R(31) + 1612, R(0));
                skip_16 = 1;
            }
        }
    }
    if (!skip_16) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(3) + 1628);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 176);
                R(0) = R(0) ^ 0x1u;
                LFS(0, R(30) + 180);
                STFS(R(3) + 1564, 1);
                STFS(R(3) + 1560, 0);
                gm_set_u8(R(3) + 1628, (uint8_t)R(0));
            } else {
                R(4) = gm_u32(R(3) + 1616);
                R(5) = R(0) ^ 0x1u;
                LFS(0, R(30) + 36);
                R(0) = R(4) + 1;
                STFS(R(3) + 1564, 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                STFS(R(3) + 1560, 0);
                gm_set_u8(R(3) + 1628, (uint8_t)R(5));
                gm_set_u32(R(3) + 1616, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 1612, R(0));
                    STFS(R(3) + 1536, 0);
                    STFS(R(3) + 1540, 0);
                    return;
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + 1629);
    LFS(0, R(31) + 1560);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(31) + 1536, 0);
    R(3) = R(31) + R(0);
    LFS(0, R(31) + 1564);
    STFS(R(3) + 1568, 0);
    R(4) = gm_u8(R(31) + 1629);
    R(3) = R(4) - 2;
    R(0) = R(4) + 1;
    R(3) = rotl32(R(3), 2) & 0xCu;
    R(3) = R(31) + R(3);
    R(0) = R(0) & 0x3u;
    LFS(0, R(3) + 1568);
    STFS(R(31) + 1540, 0);
    gm_set_u8(R(31) + 1629, (uint8_t)R(0));
}

/* 0x808A17B0: daShipCannon_c::initializeState_Wait (its StateID's, sinit) */
static void sc_initializeState_Wait(GM_CTX) {
    R(0) = 4;
    gm_set_u32(R(3) + 1596, R(0));
}

/* 0x808A17C0: daShipCannon_c::finalizeState_Wait (its StateID's, sinit) */
static void sc_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808A17D0: daShipCannon_c::executeState_Wait (its StateID's, sinit) */
static void sc_executeState_Wait(GM_CTX) {
    hle_fn_2_133D00(ctx, base); return;
}

/* 0x808A17E0: daShipCannon_c::initializeState_RotationWait (its StateID's, sinit) */
static void sc_initializeState_RotationWait(GM_CTX) {
    R(0) = 24;
    gm_set_u32(R(3) + 1596, R(0));
}

/* 0x808A17F0: daShipCannon_c::finalizeState_RotationWait (its StateID's, sinit) */
static void sc_finalizeState_RotationWait(GM_CTX) {
    return;
}

/* 0x808A1800: daShipCannon_c::executeState_RotationWait (its StateID's, sinit) */
static void sc_executeState_RotationWait(GM_CTX) {
    I2_FN(0x808A1800u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1596);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1596, R(0));
    }
    R(0) = gm_u32(R(3) + 1596);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(3) = R(31);
    BL(0x808A183Cu, hle_fn_2_133C70);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1600);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x808A1858u, hle_fn_2_1339E0);
        } else {
            R(3) = R(31);
            BL(0x808A1864u, hle_fn_2_133B10);
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = SC_SID_ROTATIONMOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x808A1880u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808A18A0: daShipCannon_c::initializeState_RotationMove (its StateID's, sinit) */
static void sc_initializeState_RotationMove(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 60;
    gm_set_u32(R(3) + 1596, R(4));
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
}

/* 0x808A18C0: daShipCannon_c::finalizeState_RotationMove (its StateID's, sinit) */
static void sc_finalizeState_RotationMove(GM_CTX) {
    return;
}

/* 0x808A18D0: daShipCannon_c::executeState_RotationMove (its StateID's, sinit) */
static void sc_executeState_RotationMove(GM_CTX) {
    I2_FN(0x808A18D0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1596);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1596, R(0));
    }
    R(0) = gm_u32(R(3) + 1596);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(5) = gm_u32(R(3) + 1588);
    R(0) = gm_u8(R(3) + 840);
    R(4) = SC_RO_AF10;
    R(6) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(5) = (int16_t)ld16(base, (R(3) + 1604));
    R(0) = R(6) + R(0);
    R(6) = rotl32(R(0), 1) & 0x1FEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(6)));
    R(0) = R(5) + R(0);
    st16(base, (R(3) + 1604), R(0));
    R(0) = (int16_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 9728);
    int skip_17 = 0;
    if (CR_BIT(ctx, 0)) {
        if (CMPS(R(0), -9728) > 0) skip_17 = 1;
    }
    if (!skip_17) {
        R(5) = SC_RO_AF18;
        R(0) = (int16_t)ld16(base, (R(5) + R(6)));
        R(4) = SC_SID_RETURNROTATIONMOVE;
        st16(base, (R(3) + 1604), R(0));
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A196Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 1588);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + 1604));
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(31) + 1606), R(0));
        return;
    }
    R(0) = (int16_t)ld16(base, (R(31) + 1604));
    R(0) = (uint32_t)-(int32_t)R(0);
    st16(base, (R(31) + 1606), R(0));
}

/* 0x808A19B0: daShipCannon_c::initializeState_ReturnRotationMove (its StateID's, sinit) */
static void sc_initializeState_ReturnRotationMove(GM_CTX) {
    return;
}

/* 0x808A19C0: daShipCannon_c::finalizeState_ReturnRotationMove (its StateID's, sinit) */
static void sc_finalizeState_ReturnRotationMove(GM_CTX) {
    return;
}

/* 0x808A19D0: daShipCannon_c::executeState_ReturnRotationMove (its StateID's, sinit) */
static void sc_executeState_ReturnRotationMove(GM_CTX) {
    I2_FN(0x808A19D0u);
    R(4) = SC_RO_AF20;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1588);
    R(0) = gm_u8(R(3) + 840);
    R(6) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(5) = (int16_t)ld16(base, (R(3) + 1604));
    R(0) = R(6) + R(0);
    R(6) = rotl32(R(0), 1) & 0x1FEu;
    R(0) = (int16_t)ld16(base, (R(4) + R(6)));
    R(0) = R(5) + R(0);
    st16(base, (R(3) + 1604), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), 8192) <= 0) {
        if (CMPS(R(0), -8192) >= 0) {
            R(5) = SC_RO_AE70;
            R(0) = (int16_t)ld16(base, (R(5) + R(6)));
            R(4) = SC_SID_ROTATIONWAIT;
            st16(base, (R(3) + 1604), R(0));
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808A1A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = gm_u32(R(31) + 1588);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = (int16_t)ld16(base, (R(31) + 1604));
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(31) + 1606), R(0));
    } else {
        R(0) = (int16_t)ld16(base, (R(31) + 1604));
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(31) + 1606), R(0));
    }
}

/* 0x808A1A90: daShipCannon_c::dtor (vtable 0x8097ACB8 + 0x48) */
static void sc_dtor(GM_CTX) {
    I2_FN(0x808A1A90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1308;
        BL(0x808A1AC0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1080;
        R(4) = -1;
        BL(0x808A1ACCu, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1016;
        R(4) = -1;
        BL(0x808A1AD8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 984;
        R(4) = -1;
        BL(0x808A1AE4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808A1AF0u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A1B00u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A1B20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sc_sinit(GM_CTX) {
    I2_FN(0x808A1B20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, SC_PROFILE);
    R(3) = R(29) + 384;
    NV_R(27, gm_u32(R(29) + 384));
    R(6) = R(29) + 396;
    R(5) = R(29) + 408;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, SC_BSS_ED38);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 528;
    R(10) = gm_u32(R(29) + 396);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 408);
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
    BL(0x808A1BA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, SC_DATA_AEF4);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x808A0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 7776;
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
    BL(0x808A1C0Cu, __register_global_object_8076D820);
    R(3) = R(29) + 420;
    R(6) = R(29) + 432;
    R(5) = R(29) + 444;
    NV_R(27, gm_u32(R(29) + 420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 444);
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
    BL(0x808A1C6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 7776;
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
    BL(0x808A1CC8u, __register_global_object_8076D820);
    R(3) = R(29) + 456;
    R(6) = R(29) + 468;
    R(5) = R(29) + 480;
    NV_R(27, gm_u32(R(29) + 456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 480);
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
    BL(0x808A1D28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 7776;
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
    BL(0x808A1D84u, __register_global_object_8076D820);
    R(3) = R(29) + 492;
    R(6) = R(29) + 504;
    R(5) = R(29) + 516;
    NV_R(27, gm_u32(R(29) + 492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 516);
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
    BL(0x808A1DE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 7776;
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
    BL(0x808A1E40u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x808A1FE0: the profile's build (AC_SHIP_GEAR): new daShipGear_c, its constructor inlined (the vtable 0x8097AF88) */
static void sg_build(GM_CTX) {
    I2_FN(0x808A1FE0u);
    R(3) = 1344;
    BL(0x808A1FF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A2008u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = SG_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A201Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808A202Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x808A2034u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808A2050: daShipGear_c::create (vtable 0x8097AF88 + 0x8) */
static void sg_create(GM_CTX) {
    I2_FN(0x808A2050u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    NV_R(31, SG_RO_AF30);
    R(6) = R(31) + 12;
    LFS(0, R(31) + 36);
    NV_R(30, R(3));
    R(8) = gm_u32(R(3) + FB_PARAM);
    LFS(6, R(31) + 24);
    R(0) = rotl32(R(8), 2) & 0x3Cu;
    R(5) = rotl32(R(8), 24) & 0xFu;
    LFS(7, R(6) + R(0));
    R(7) = rotl32(R(8), 28) & 0xFu;
    R(0) = gm_u8(R(3) + 911);
    R(6) = R(8) & 0xFu;
    FS(1, F(6) * F(7));
    LFS(5, R(31) + 28);
    gm_set_u32(sp + 12, R(5));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    { uint32_t ea_ = (R(31) + 56); FU(3) = ld64(base, ea_); }
    FS(4, F(5) / F(1));
    gm_set_u32(sp + 8, R(4));
    LFS(1, R(31) + 32);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    STFS(R(3) + 180, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(7));
    FS(2, F(2) - F(3));
    gm_set_u32(R(3) + 1300, R(6));
    FS(3, F(6) * F(4));
    STFS(R(3) + 1312, 7);
    FS(2, F(5) + F(2));
    FS(0, F(1) * F(2));
    FS(0, F(3) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    st16(base, (R(3) + 1308), R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 40);
        STFS(R(3) + 180, 0);
    }
    R(3) = R(30);
    BL(0x808A2108u, hle_fn_2_134C50);
    LFS(2, R(31) + 44);
    LFS(0, R(30) + 1312);
    R(4) = R(30);
    LFS(1, R(31) + 48);
    R(3) = R(30) + 1072;
    FS(3, F(2) * F(0));
    R(9) = gm_u8(R(30) + 911);
    FU(2) = FU(1);
    R(5) = FN_SG_A2390;
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    BL(0x808A2140u, hle_fn_8007FB80);
    R(3) = R(30) + 1072;
    BL(0x808A2148u, hle_entry__9dBg_ctr_cFv);
    LFS(0, R(31) + 48);
    STFS(R(30) + 208, 0);
    R(3) = R(30) + 916;
    R(4) = SG_SID_MOVE;
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A2174u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808A2190: daShipGear_c::execute (vtable 0x8097AF88 + 0x20) */
static void sg_execute(GM_CTX) {
    I2_FN(0x808A2190u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A21C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808A21CCu, hle_fn_2_134D10);
    R(0) = gm_u8(R(30) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(3) = (int16_t)ld16(base, (R(30) + 1308));
        R(0) = (int16_t)ld16(base, (R(30) + 260));
        R(0) = R(0) - R(3);
        st16(base, (R(30) + 260), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(30) + 260));
        R(0) = (int16_t)ld16(base, (R(30) + 1308));
        R(0) = R(3) + R(0);
        st16(base, (R(30) + 260), R(0));
    }
    R(3) = R(30) + 1072;
    BL(0x808A2204u, hle_calc__9dBg_ctr_cFv);
    R(0) = gm_u32(R(30) + 1304);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80940000u;
        NV_R(31, 0);
        LFS(31, F_0_AF60);
        for (;;) {
            LFS(0, R(30) + 1316);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x808A2230u, hle_getPlayer__9daPyMng_cFi);
                LFS(1, R(30) + 1316);
                BL(0x808A2238u, hle_modifyPlayerPropertiesWithRollingObject);
            }
            NV_R(31, R(31) + 1);
            NV_R(30, R(30) + 4);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
    }
    { uint32_t ea_ = (uint32_t)sp + 24; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x808A2270: daShipGear_c::draw (vtable 0x8097AF88 + 0x2C) */
static void sg_draw(GM_CTX) {
    I2_FN(0x808A2270u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_1_AF4C);
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = R(3) + 124;
    STFS(sp + 40, 1);
    STFS(sp + 44, 2);
    STFS(sp + 48, 3);
    st16(base, sp + 20, R(6));
    st16(base, sp + 22, R(5));
    st16(base, sp + 24, R(0));
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    BL(0x808A22D0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808A22E4u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808A22F8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808A230Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808A2318u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = sp + 28;
    BL(0x808A2324u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808A2330u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A2344u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x808A2360: daShipGear_c::doDelete (vtable 0x8097AF88 + 0x14) */
static void sg_doDelete(GM_CTX) {
    I2_FN(0x808A2360u);
    R(3) = R(3) + 1072;
    BL(0x808A2374u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808A2390: not read further (by use): no calls */
static void sg_a2390(GM_CTX) {
    I2_FN(0x808A2390u);
    NV_R(31, R(3));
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
    { ctx->lr = 0x808A23CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 1;
    R(0) = (int8_t)R(0);
    R(3) = R(31) + R(0);
    gm_set_u8(R(3) + 1332, (uint8_t)R(4));
}

/* 0x808A2400: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv; fields + 1300 (by use) */
static void sg_createModel_2400(GM_CTX) {
    I2_FN(0x808A2400u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, SG_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A243Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 60;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 80;
    R(3) = R(3) + 4;
    BL(0x808A2454u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1300);
    R(4) = R(31) + 48;
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808A2470u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A2490u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x808A2498u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x808A24A0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808A24C0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 840, + 1308, + 1312, + 1332, + 1333, + 1334, + 1335 */
static void sg_a24c0(GM_CTX) {
    I2_FN(0x808A24C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    R(4) = SG_RO_AF30;
    R(0) = 0;
    LFS(0, R(4) + 48);
    NV_R(29, R(27));
    gm_set_u32(R(3) + 1304, R(0));
    NV_R(30, sp + 8);
    LFS(29, R(4) + 44);
    NV_R(28, 0);
    STFS(R(3) + 1316, 0);
    NV_R(31, 1);
    LFS(30, R(4) + 64);
    STFS(R(3) + 1320, 0);
    LFS(31, R(4) + 68);
    STFS(R(3) + 1324, 0);
    STFS(R(3) + 1328, 0);
    for (;;) {
        R(3) = R(27) + R(28);
        R(0) = gm_u8(R(3) + 1336);
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 1332);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, R(27) + 1312);
                R(0) = (int16_t)ld16(base, (R(27) + 1308));
                st16(base, sp + 8, R(0));
                FS(28, F(29) * F(0));
                { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(30) * F(0));
                BL(0x808A2570u, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = gm_u8(R(27) + 840);
                FS(0, F(28) * F(1));
                if (CMPS(R(0), 0) == 0) {
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                }
                FS(0, F(31) * F(0));
                STFS(R(29) + 1316, 0);
                gm_set_u32(R(27) + 1304, R(31));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(6) = gm_u8(R(27) + 1332);
    R(5) = 0;
    R(4) = gm_u8(R(27) + 1333);
    R(3) = gm_u8(R(27) + 1334);
    R(0) = gm_u8(R(27) + 1335);
    gm_set_u8(R(27) + 1336, (uint8_t)R(6));
    gm_set_u8(R(27) + 1332, (uint8_t)R(5));
    gm_set_u8(R(27) + 1337, (uint8_t)R(4));
    gm_set_u8(R(27) + 1333, (uint8_t)R(5));
    gm_set_u8(R(27) + 1338, (uint8_t)R(3));
    gm_set_u8(R(27) + 1334, (uint8_t)R(5));
    gm_set_u8(R(27) + 1339, (uint8_t)R(0));
    gm_set_u8(R(27) + 1335, (uint8_t)R(5));
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x808A2610: daShipGear_c::initializeState_Move (its StateID's, sinit) */
static void sg_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808A2620: daShipGear_c::finalizeState_Move (its StateID's, sinit) */
static void sg_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808A2630: daShipGear_c::executeState_Move (its StateID's, sinit) */
static void sg_executeState_Move(GM_CTX) {
    return;
}

/* 0x808A2640: daShipGear_c::dtor (vtable 0x8097AF88 + 0x48) */
static void sg_dtor(GM_CTX) {
    I2_FN(0x808A2640u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x808A2670u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808A267Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808A2688u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808A2694u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A26A4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A26C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sg_sinit(GM_CTX) {
    I2_FN(0x808A26C0u);
    gptr sp = gm_frame_sp;
    R(7) = SG_PROFILE;
    R(3) = R(7) + 320;
    R(6) = R(7) + 332;
    R(5) = R(7) + 344;
    R(4) = R(7) + 356;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 320));
    R(10) = gm_u32(R(7) + 332);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 4536;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 344);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x808A2744u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 4536;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, SG_DATA_B0A8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808A27D0;
    R(9) = gm_u32(sp + 24);
    R(5) = SG_BSS_EE38;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 4536, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A27B0u, __register_global_object_8076D820);
}

/* 0x808A2950: the profile's build (SHIP_WINDOW): new daShipWindow_c, its constructor inlined (the vtable 0x8097B0F0) */
static void sh_build(GM_CTX) {
    I2_FN(0x808A2950u);
    R(3) = 976;
    BL(0x808A2968u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A2978u, __ct__13dActorState_cFv_80066FC0);
        R(3) = SH_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808A29A0: daShipWindow_c::create (vtable 0x8097B0F0 + 0x8) */
static void sh_create(GM_CTX) {
    I2_FN(0x808A29A0u);
    BL(0x808A29B0u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x808A29D0: daShipWindow_c::execute (vtable 0x8097B0F0 + 0x20) */
static void sh_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x808A29E0: daShipWindow_c::draw (vtable 0x8097B0F0 + 0x2C) */
static void sh_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808A29F0: daShipWindow_c::deleteReady (vtable 0x8097B0F0 + 0x38) */
static void sh_deleteReady(GM_CTX) {
    return;
}

/* 0x808A2A00: daShipWindow_c::doDelete (vtable 0x8097B0F0 + 0x14) */
static void sh_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808A2A10: daShipWindow_c::dtor (vtable 0x8097B0F0 + 0x48) */
static void sh_dtor(GM_CTX) {
    I2_FN(0x808A2A10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808A2A3Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A2A4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A2A70: the profile's build (SINKDOKAN_DOWN): new daSinkdokanDown_c, its constructor inlined (the vtable 0x8097B1E0) */
static void sd_build(GM_CTX) {
    I2_FN(0x808A2A70u);
    R(3) = 1624;
    BL(0x808A2A88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A2A98u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80309CA8;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A2AACu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x808A2ABCu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x808A2ADCu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x808A2AE4u, hle_fn_8016A2F0);
        R(3) = R(31) + 1368;
        BL(0x808A2AECu, hle___ct__9dBg_ctr_cFv);
        R(3) = SD_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808A2B10: not read further (by use): calls set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c; fields + 1604 */
static void sd_a2b10(GM_CTX) {
    LFS(2, R(3) + 1604);
    R(5) = SD_RO_AF78;
    R(4) = R(3);
    LFS(1, R(5) + 0);
    R(6) = 0;
    LFS(3, R(5) + 4);
    R(7) = 0;
    LFS(4, R(5) + 8);
    R(5) = 0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 1368;
    hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c(ctx, base); return;
}

/* 0x808A2B50: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 4, + 172, + 176 */
static void sd_a2b50(GM_CTX) {
    I2_FN(0x808A2B50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, SD_RO_AF78);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(30) + 12);
    NV_R(26, R(3));
    LFS(1, R(30) + 16);
    NV_R(28, rotl32(R(0), 16) & 0xFFu);
    LFS(0, R(3) + AC_POS_Y);
    FS(30, F(3) - F(2));
    FS(29, F(2) + F(3));
    LFS(31, R(30) + 4);
    FS(28, F(1) + F(0));
    NV_R(29, 0);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(28)) >= 0) break;
        GM_LOOP();
        FU(1) = FU(30);
        R(3) = 0;
        FU(2) = FU(28);
        BL(0x808A2BD4u, hle_getUnitType__5dBc_cFffUc);
        FU(1) = FU(29);
        NV_R(31, R(3));
        FU(2) = FU(28);
        R(3) = 0;
        BL(0x808A2BE8u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
        }
        FS(28, F(28) + F(31));
        NV_R(29, R(29) + 1);
        NV_R(27, R(27) + 1);
    }
    R(3) = R(29) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(30) + 24); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(30) + 4);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(26) + 1612, 0);
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x808A2C70: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1360, + 1596, + 1604, + 1608 */
static void sd_a2c70(GM_CTX) {
    I2_FN(0x808A2C70u);
    gptr sp = gm_frame_sp;
    NV_R(31, SD_RO_AF78);
    NV_R(30, R(3));
    LFS(3, R(31) + 16);
    LFS(0, R(31) + 8);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) - F(3));
    FS(30, F(3) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 32;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A2D24u, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 4);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 44;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 36);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A2D70u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A2D90u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0x4u) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 32;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A2DE4u, hle_placeTile__8BgGmBaseFUsUsii);
            LFS(1, R(31) + 4);
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            R(4) = R(31) + 44;
            FS(1, F(1) + F(31));
            R(3) = gm_u32(R(28) - 25136);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(R(4) + R(0));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
            R(5) = gm_u32(sp + 12);
            R(7) = R(0) & 0xFFFFu;
            R(4) = gm_u32(sp + 20);
            R(5) = R(5) & 0xFFFFu;
            R(4) = R(4) & 0xFFFFu;
            BL(0x808A2E30u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 56;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A2E7Cu, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 4);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 68;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 12);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 20);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A2EC8u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    LFS(28, R(31) + 4);
    NV_R(29, R(31) + 80);
    FU(29) = fctiw_bits(F(31), 1);
    NV_R(31, R(31) + 92);
    FS(0, F(28) + F(31));
    NV_R(28, 0x80430000u);
    FU(31) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1360);
        LFS(0, R(30) + 1604);
        FS(0, F(1) + F(0));
        FS(0, F(0) - F(28));
        cr_fcmp(ctx, 0, F(30), F(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        FS(30, F(30) + F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 32; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(4) = gm_u32(sp + 36);
        R(0) = gm_u32(R(29) + R(0));
        R(4) = R(4) & 0xFFFFu;
        FU(0) = fctiw_bits(F(0), 1);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A2F28u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 16; st64(base, ea_, ctx->f[31].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A2F64u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A2FC0: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1360, + 1596, + 1604, + 1608 */
static void sd_a2fc0(GM_CTX) {
    I2_FN(0x808A2FC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, SD_RO_AF78);
    NV_R(30, R(3));
    LFS(3, R(31) + 16);
    LFS(0, R(31) + 8);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) - F(3));
    FS(30, F(3) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 104;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3074u, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 4);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 116;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 36);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A30C0u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A30E0u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0x4u) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 104;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A3134u, hle_placeTile__8BgGmBaseFUsUsii);
            LFS(1, R(31) + 4);
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            R(4) = R(31) + 116;
            FS(1, F(1) + F(31));
            R(3) = gm_u32(R(28) - 25136);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(R(4) + R(0));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
            R(5) = gm_u32(sp + 12);
            R(7) = R(0) & 0xFFFFu;
            R(4) = gm_u32(sp + 20);
            R(5) = R(5) & 0xFFFFu;
            R(4) = R(4) & 0xFFFFu;
            BL(0x808A3180u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 128;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A31CCu, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 4);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 140;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 12);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 20);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A3218u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    LFS(28, R(31) + 4);
    NV_R(29, R(31) + 152);
    FU(29) = fctiw_bits(F(31), 1);
    NV_R(31, R(31) + 164);
    FS(0, F(28) + F(31));
    NV_R(28, 0x80430000u);
    FU(31) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1360);
        LFS(0, R(30) + 1604);
        FS(0, F(1) + F(0));
        FS(0, F(0) - F(28));
        cr_fcmp(ctx, 0, F(30), F(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        FS(30, F(30) + F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 32; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(4) = gm_u32(sp + 36);
        R(0) = gm_u32(R(29) + R(0));
        R(4) = R(4) & 0xFFFFu;
        FU(0) = fctiw_bits(F(0), 1);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3278u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 16; st64(base, ea_, ctx->f[31].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A32B4u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A3310: (empty; no StateID or vtable here refers to it) (by use) */
static void sd_noop_a3310(GM_CTX) {
    return;
}

/* 0x808A3320: not read further (by use): no calls; fields + 176, + 1360, + 1608 */
static void sd_a3320(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, F_3);
    LFS(1, R(3) + 1360);
    LFS(0, R(3) + 1608);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 176, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808A3360: not read further (by use): no calls; fields + 1612 */
static void sd_a3360(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, R(3) + 1612);
    LFS(1, F_16_AF7C);
    STFS(R(3) + 1608, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 1608, 0);
}

/* 0x808A3380: not read further (by use): no calls; fields + 256, + 258, + 260 */
static void sd_a3380(GM_CTX) {
    R(4) = 0;
    R(0) = -32768;
    st16(base, (R(3) + AC_ANGLE_X), R(4));
    st16(base, (R(3) + AC_ANGLE_Y), R(4));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x808A33A0: not read further (by use): no calls; fields + 176, + 1604 */
static void sd_a33a0(GM_CTX) {
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + 1604);
    FS(0, F(1) - F(0));
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x808A33C0: daSinkdokanDown_c::dtor (vtable 0x8097B1E0 + 0x48) */
static void sd_dtor(GM_CTX) {
    I2_FN(0x808A33C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1368;
            BL(0x808A33F4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1344;
            R(4) = -1;
            BL(0x808A3400u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x808A3418u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x808A3424u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x808A3430u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808A343Cu, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A344Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A3470: the profile's build (SINKDOKAN_LEFT): new daSinkdokanLeft_c, its constructor inlined (the vtable 0x8097B2E8) */
static void sl_build(GM_CTX) {
    I2_FN(0x808A3470u);
    R(3) = 1624;
    BL(0x808A3488u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A3498u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80309CA8;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A34ACu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x808A34BCu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x808A34DCu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x808A34E4u, hle_fn_8016A2F0);
        R(3) = R(31) + 1368;
        BL(0x808A34ECu, hle___ct__9dBg_ctr_cFv);
        R(3) = SL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808A3510: not read further (by use): calls set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c; fields + 1604 */
static void sl_a3510(GM_CTX) {
    LFS(3, R(3) + 1604);
    R(5) = SL_RO_B028;
    R(4) = R(3);
    LFS(1, R(5) + 0);
    R(6) = 0;
    LFS(2, R(5) + 4);
    R(7) = 0;
    LFS(4, R(5) + 8);
    R(5) = 0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 1368;
    hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c(ctx, base); return;
}

/* 0x808A3550: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 4, + 172, + 176 */
static void sl_a3550(GM_CTX) {
    I2_FN(0x808A3550u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, SL_RO_B028);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(30) + 12);
    NV_R(26, R(3));
    LFS(1, R(30) + 16);
    NV_R(28, rotl32(R(0), 16) & 0xFFu);
    LFS(0, R(3) + AC_POS_X);
    FS(30, F(3) + F(2));
    FS(29, F(2) - F(3));
    LFS(31, R(30) + 4);
    FS(28, F(1) + F(0));
    NV_R(29, 0);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(28)) >= 0) break;
        GM_LOOP();
        FU(1) = FU(28);
        R(3) = 0;
        FU(2) = FU(30);
        BL(0x808A35D4u, hle_getUnitType__5dBc_cFffUc);
        FU(1) = FU(28);
        NV_R(31, R(3));
        FU(2) = FU(29);
        R(3) = 0;
        BL(0x808A35E8u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
        }
        FS(28, F(28) + F(31));
        NV_R(29, R(29) + 1);
        NV_R(27, R(27) + 1);
    }
    R(3) = R(29) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(30) + 24); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(30) + 4);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(26) + 1612, 0);
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x808A3670: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1356, + 1596, + 1604, + 1608 */
static void sl_a3670(GM_CTX) {
    I2_FN(0x808A3670u);
    gptr sp = gm_frame_sp;
    NV_R(31, SL_RO_B028);
    NV_R(30, R(3));
    LFS(4, R(31) + 16);
    LFS(0, R(31) + 0);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) + F(3));
    FS(30, F(4) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 32;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3724u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 4);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 44;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 28);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 36);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3770u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A3790u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0xCu) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 32;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A37E4u, hle_placeTile__8BgGmBaseFUsUsii);
            FU(1) = FU(30) ^ 0x8000000000000000ull;
            LFS(0, R(31) + 4);
            FU(2) = fctiw_bits(F(31), 1);
            R(0) = gm_u32(R(30) + 1596);
            R(5) = R(31) + 44;
            R(3) = gm_u32(R(28) - 25136);
            FS(0, F(0) + F(1));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            R(4) = gm_u32(sp + 20);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(5) + R(0));
            R(4) = R(4) & 0xFFFFu;
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(7) = R(0) & 0xFFFFu;
            R(5) = gm_u32(sp + 12);
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A3830u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 56;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A387Cu, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 4);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 68;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 20);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A38C8u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    FU(1) = FU(30) ^ 0x8000000000000000ull;
    LFS(28, R(31) + 4);
    NV_R(29, R(31) + 80);
    NV_R(31, R(31) + 92);
    NV_R(28, 0x80430000u);
    FS(0, F(28) + F(1));
    FU(29) = fctiw_bits(F(1), 1);
    FU(30) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1356);
        LFS(0, R(30) + 1604);
        FS(0, F(1) + F(0));
        FS(0, F(0) - F(28));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        FS(31, F(31) + F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 24; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(31), 1);
        R(5) = gm_u32(sp + 28);
        R(0) = gm_u32(R(29) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(5) = R(5) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 36);
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A3928u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 8; st64(base, ea_, ctx->f[30].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 12);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        BL(0x808A3960u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A39C0: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1356, + 1596, + 1604, + 1608 */
static void sl_a39c0(GM_CTX) {
    I2_FN(0x808A39C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, SL_RO_B028);
    NV_R(30, R(3));
    LFS(4, R(31) + 16);
    LFS(0, R(31) + 0);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) + F(3));
    FS(30, F(4) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 104;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3A74u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 4);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 116;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 28);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 36);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3AC0u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A3AE0u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0xCu) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 104;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A3B34u, hle_placeTile__8BgGmBaseFUsUsii);
            FU(1) = FU(30) ^ 0x8000000000000000ull;
            LFS(0, R(31) + 4);
            FU(2) = fctiw_bits(F(31), 1);
            R(0) = gm_u32(R(30) + 1596);
            R(5) = R(31) + 116;
            R(3) = gm_u32(R(28) - 25136);
            FS(0, F(0) + F(1));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            R(4) = gm_u32(sp + 20);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(5) + R(0));
            R(4) = R(4) & 0xFFFFu;
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(7) = R(0) & 0xFFFFu;
            R(5) = gm_u32(sp + 12);
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A3B80u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 128;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3BCCu, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 4);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 140;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 20);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A3C18u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    FU(1) = FU(30) ^ 0x8000000000000000ull;
    LFS(28, R(31) + 4);
    NV_R(29, R(31) + 152);
    NV_R(31, R(31) + 164);
    NV_R(28, 0x80430000u);
    FS(0, F(28) + F(1));
    FU(29) = fctiw_bits(F(1), 1);
    FU(30) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1356);
        LFS(0, R(30) + 1604);
        FS(0, F(1) + F(0));
        FS(0, F(0) - F(28));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        FS(31, F(31) + F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 24; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(31), 1);
        R(5) = gm_u32(sp + 28);
        R(0) = gm_u32(R(29) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(5) = R(5) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 36);
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A3C78u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 8; st64(base, ea_, ctx->f[30].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 12);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        BL(0x808A3CB0u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A3D10: (empty; no StateID or vtable here refers to it) (by use) */
static void sl_noop_a3d10(GM_CTX) {
    return;
}

/* 0x808A3D20: not read further (by use): no calls; fields + 172, + 1356, + 1608 */
static void sl_a3d20(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(3, R(3) + AC_POS_X);
    LFS(2, F_3);
    LFS(1, R(3) + 1356);
    LFS(0, R(3) + 1608);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_X, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 172, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808A3D60: (empty; no StateID or vtable here refers to it) (by use) */
static void sl_noop_a3d60(GM_CTX) {
    return;
}

/* 0x808A3D70: not read further (by use): no calls; fields + 256, + 258, + 260 */
static void sl_a3d70(GM_CTX) {
    R(4) = 0;
    R(0) = 16384;
    st16(base, (R(3) + AC_ANGLE_X), R(4));
    st16(base, (R(3) + AC_ANGLE_Y), R(4));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x808A3D90: daSinkdokanLeft_c::dtor (vtable 0x8097B2E8 + 0x48) */
static void sl_dtor(GM_CTX) {
    I2_FN(0x808A3D90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1368;
            BL(0x808A3DC4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1344;
            R(4) = -1;
            BL(0x808A3DD0u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x808A3DE8u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x808A3DF4u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x808A3E00u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808A3E0Cu, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A3E1Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A3E40: the profile's build (SINKDOKAN_RIGHT): new daSinkdokanRight_c, its constructor inlined (the vtable 0x8097B3F0) */
static void sr_build(GM_CTX) {
    I2_FN(0x808A3E40u);
    R(3) = 1624;
    BL(0x808A3E58u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A3E68u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80309CA8;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A3E7Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x808A3E8Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x808A3EACu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x808A3EB4u, hle_fn_8016A2F0);
        R(3) = R(31) + 1368;
        BL(0x808A3EBCu, hle___ct__9dBg_ctr_cFv);
        R(3) = SR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808A3EE0: not read further (by use): calls set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c; fields + 1604 */
static void sr_a3ee0(GM_CTX) {
    LFS(0, R(3) + 1604);
    R(6) = SR_RO_B0D8;
    R(4) = R(3);
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    LFS(2, R(6) + 0);
    LFS(3, R(6) + 4);
    R(5) = 0;
    LFS(4, R(6) + 8);
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 1368;
    hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c(ctx, base); return;
}

/* 0x808A3F20: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 4, + 172, + 176 */
static void sr_a3f20(GM_CTX) {
    I2_FN(0x808A3F20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, SR_RO_B0D8);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(30) + 12);
    NV_R(26, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(28, rotl32(R(0), 16) & 0xFFu);
    LFS(0, R(30) + 16);
    FS(30, F(3) + F(2));
    FS(29, F(2) - F(3));
    LFS(31, R(30) + 0);
    FS(28, F(1) - F(0));
    NV_R(29, 0);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(28)) >= 0) break;
        GM_LOOP();
        FU(1) = FU(28);
        R(3) = 0;
        FU(2) = FU(30);
        BL(0x808A3FA4u, hle_getUnitType__5dBc_cFffUc);
        FU(1) = FU(28);
        NV_R(31, R(3));
        FU(2) = FU(29);
        R(3) = 0;
        BL(0x808A3FB8u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
        }
        FS(28, F(28) - F(31));
        NV_R(29, R(29) + 1);
        NV_R(27, R(27) + 1);
    }
    R(3) = R(29) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(30) + 24); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(30) + 0);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(26) + 1612, 0);
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x808A4040: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1356, + 1596, + 1604, + 1608 */
static void sr_a4040(GM_CTX) {
    I2_FN(0x808A4040u);
    gptr sp = gm_frame_sp;
    NV_R(31, SR_RO_B0D8);
    NV_R(30, R(3));
    LFS(3, R(31) + 16);
    LFS(0, R(31) + 4);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) - F(3));
    FS(30, F(3) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 32;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A40F4u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 0);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 44;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 28);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 36);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4140u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A4160u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0xCu) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 32;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A41B4u, hle_placeTile__8BgGmBaseFUsUsii);
            FU(1) = FU(30) ^ 0x8000000000000000ull;
            LFS(0, R(31) + 0);
            FU(2) = fctiw_bits(F(31), 1);
            R(0) = gm_u32(R(30) + 1596);
            R(5) = R(31) + 44;
            R(3) = gm_u32(R(28) - 25136);
            FS(0, F(0) + F(1));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            R(4) = gm_u32(sp + 20);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(5) + R(0));
            R(4) = R(4) & 0xFFFFu;
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(7) = R(0) & 0xFFFFu;
            R(5) = gm_u32(sp + 12);
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A4200u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 56;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A424Cu, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 0);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 68;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 20);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4298u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    FU(1) = FU(30) ^ 0x8000000000000000ull;
    LFS(28, R(31) + 0);
    NV_R(29, R(31) + 80);
    NV_R(31, R(31) + 92);
    NV_R(28, 0x80430000u);
    FS(0, F(28) + F(1));
    FU(29) = fctiw_bits(F(1), 1);
    FU(30) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1356);
        LFS(0, R(30) + 1604);
        FS(0, F(1) - F(0));
        FS(0, F(28) + F(0));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
        FS(31, F(31) - F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 24; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(31), 1);
        R(5) = gm_u32(sp + 28);
        R(0) = gm_u32(R(29) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(5) = R(5) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 36);
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A42F8u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 8; st64(base, ea_, ctx->f[30].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 12);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        BL(0x808A4330u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A4390: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1356, + 1596, + 1604, + 1608 */
static void sr_a4390(GM_CTX) {
    I2_FN(0x808A4390u);
    gptr sp = gm_frame_sp;
    NV_R(31, SR_RO_B0D8);
    NV_R(30, R(3));
    LFS(3, R(31) + 16);
    LFS(0, R(31) + 4);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) - F(3));
    FS(30, F(3) + F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 104;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4444u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 0);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 116;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 28);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 36);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4490u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A44B0u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0xCu) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 104;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A4504u, hle_placeTile__8BgGmBaseFUsUsii);
            FU(1) = FU(30) ^ 0x8000000000000000ull;
            LFS(0, R(31) + 0);
            FU(2) = fctiw_bits(F(31), 1);
            R(0) = gm_u32(R(30) + 1596);
            R(5) = R(31) + 116;
            R(3) = gm_u32(R(28) - 25136);
            FS(0, F(0) + F(1));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            R(4) = gm_u32(sp + 20);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(5) + R(0));
            R(4) = R(4) & 0xFFFFu;
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(7) = R(0) & 0xFFFFu;
            R(5) = gm_u32(sp + 12);
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A4550u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 128;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A459Cu, hle_placeTile__8BgGmBaseFUsUsii);
        FU(1) = FU(30) ^ 0x8000000000000000ull;
        LFS(0, R(31) + 0);
        FU(2) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        R(5) = R(31) + 140;
        R(3) = gm_u32(R(28) - 25136);
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(2)); }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        R(4) = gm_u32(sp + 20);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(5) + R(0));
        R(4) = R(4) & 0xFFFFu;
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A45E8u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    FU(1) = FU(30) ^ 0x8000000000000000ull;
    LFS(28, R(31) + 0);
    NV_R(29, R(31) + 152);
    NV_R(31, R(31) + 164);
    NV_R(28, 0x80430000u);
    FS(0, F(28) + F(1));
    FU(29) = fctiw_bits(F(1), 1);
    FU(30) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1356);
        LFS(0, R(30) + 1604);
        FS(0, F(1) - F(0));
        FS(0, F(28) + F(0));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
        FS(31, F(31) - F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 24; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(31), 1);
        R(5) = gm_u32(sp + 28);
        R(0) = gm_u32(R(29) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(5) = R(5) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 36);
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A4648u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = fctiw_bits(F(31), 1);
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 8; st64(base, ea_, ctx->f[30].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 12);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        BL(0x808A4680u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A46E0: (empty; no StateID or vtable here refers to it) (by use) */
static void sr_noop_a46e0(GM_CTX) {
    return;
}

/* 0x808A46F0: not read further (by use): no calls; fields + 172, + 1356, + 1608 */
static void sr_a46f0(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(3, R(3) + AC_POS_X);
    LFS(2, F_3);
    LFS(1, R(3) + 1356);
    LFS(0, R(3) + 1608);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(3) + AC_POS_X, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 172, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808A4730: not read further (by use): no calls; fields + 256, + 258, + 260 */
static void sr_a4730(GM_CTX) {
    R(4) = 0;
    R(0) = -16384;
    st16(base, (R(3) + AC_ANGLE_X), R(4));
    st16(base, (R(3) + AC_ANGLE_Y), R(4));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x808A4750: not read further (by use): no calls; fields + 172, + 1604 */
static void sr_a4750(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 1604);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_X, 0);
}

/* 0x808A4770: daSinkdokanRight_c::dtor (vtable 0x8097B3F0 + 0x48) */
static void sr_dtor(GM_CTX) {
    I2_FN(0x808A4770u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1368;
            BL(0x808A47A4u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1344;
            R(4) = -1;
            BL(0x808A47B0u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x808A47C8u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x808A47D4u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x808A47E0u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808A47ECu, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A47FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A4820: the profile's build (SINKDOKAN_UP): new daSinkdokanUp_c, its constructor inlined (the vtable 0x8097B4F8) */
static void su_build(GM_CTX) {
    I2_FN(0x808A4820u);
    R(3) = 1624;
    BL(0x808A4838u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A4848u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80309CA8;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A485Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x808A486Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        R(6) = 12;
        R(4) = D_8016A2F0;
        R(5) = D_8016A340;
        R(7) = 32;
        BL(0x808A488Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 1344;
        BL(0x808A4894u, hle_fn_8016A2F0);
        R(3) = R(31) + 1368;
        BL(0x808A489Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = SU_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808A48C0: not read further (by use): calls set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c; fields + 1604 */
static void su_a48c0(GM_CTX) {
    LFS(0, R(3) + 1604);
    R(6) = SU_RO_B188;
    R(4) = R(3);
    FU(4) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(6) + 0);
    LFS(2, R(6) + 4);
    R(5) = 0;
    LFS(3, R(6) + 8);
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 1368;
    hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c(ctx, base); return;
}

/* 0x808A4900: not read further (by use): calls getUnitType__5dBc_cFffUc; fields + 4, + 172, + 176 */
static void su_a4900(GM_CTX) {
    I2_FN(0x808A4900u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(30, SU_RO_B188);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(30) + 12);
    NV_R(26, R(3));
    LFS(1, R(3) + AC_POS_Y);
    NV_R(28, rotl32(R(0), 16) & 0xFFu);
    LFS(0, R(30) + 16);
    FS(30, F(3) - F(2));
    FS(29, F(2) + F(3));
    LFS(31, R(30) + 8);
    FS(28, F(1) - F(0));
    NV_R(29, 0);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(28)) >= 0) break;
        GM_LOOP();
        FU(1) = FU(30);
        R(3) = 0;
        FU(2) = FU(28);
        BL(0x808A4984u, hle_getUnitType__5dBc_cFffUc);
        FU(1) = FU(29);
        NV_R(31, R(3));
        FU(2) = FU(28);
        R(3) = 0;
        BL(0x808A4998u, hle_getUnitType__5dBc_cFffUc);
        R(0) = R(31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) break;
        }
        FS(28, F(28) - F(31));
        NV_R(29, R(29) + 1);
        NV_R(27, R(27) + 1);
    }
    R(3) = R(29) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(30) + 24); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(0, R(30) + 8);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(26) + 1612, 0);
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[28].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x808A4A20: not read further (by use): no calls; fields + 1612 */
static void su_a4a20(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, R(3) + 1612);
    LFS(1, F_16_B190);
    STFS(R(3) + 1608, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 1608, 0);
}

/* 0x808A4A40: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1360, + 1596, + 1604, + 1608 */
static void su_a4a40(GM_CTX) {
    I2_FN(0x808A4A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, SU_RO_B188);
    NV_R(30, R(3));
    LFS(3, R(31) + 16);
    LFS(0, R(31) + 4);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) - F(3));
    FS(30, F(2) - F(3));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 32;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4AF4u, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 8);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 44;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 36);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A4B40u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A4B60u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0x4u) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 32;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A4BB4u, hle_placeTile__8BgGmBaseFUsUsii);
            LFS(1, R(31) + 8);
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            R(4) = R(31) + 44;
            FS(1, F(1) + F(31));
            R(3) = gm_u32(R(28) - 25136);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(R(4) + R(0));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
            R(5) = gm_u32(sp + 12);
            R(7) = R(0) & 0xFFFFu;
            R(4) = gm_u32(sp + 20);
            R(5) = R(5) & 0xFFFFu;
            R(4) = R(4) & 0xFFFFu;
            BL(0x808A4C00u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 56;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4C4Cu, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 8);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 68;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 12);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 20);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A4C98u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    LFS(28, R(31) + 8);
    NV_R(29, R(31) + 80);
    FU(29) = fctiw_bits(F(31), 1);
    NV_R(31, R(31) + 92);
    FS(0, F(28) + F(31));
    NV_R(28, 0x80430000u);
    FU(31) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1360);
        LFS(0, R(30) + 1604);
        FS(0, F(1) - F(0));
        FS(0, F(28) + F(0));
        cr_fcmp(ctx, 0, F(30), F(0));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
        FS(30, F(30) - F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 32; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(4) = gm_u32(sp + 36);
        R(0) = gm_u32(R(29) + R(0));
        R(4) = R(4) & 0xFFFFu;
        FU(0) = fctiw_bits(F(0), 1);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4CF8u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 16; st64(base, ea_, ctx->f[31].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4D34u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A4D90: not read further (by use): calls placeTile__8BgGmBaseFUsUsii, getUnitKind__5dBc_cFffUc; fields + 172, + 176, + 1360, + 1596, + 1604, + 1608 */
static void su_a4d90(GM_CTX) {
    I2_FN(0x808A4D90u);
    gptr sp = gm_frame_sp;
    NV_R(31, SU_RO_B188);
    NV_R(30, R(3));
    LFS(3, R(31) + 16);
    LFS(0, R(31) + 4);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + 1608);
    FS(31, F(4) - F(3));
    FS(30, F(2) - F(3));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 104;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        R(5) = gm_u32(sp + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4E44u, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 8);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 116;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 36);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A4E90u, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        LFS(0, R(3) + 1604);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            FU(1) = FU(31);
            R(3) = 0;
            FU(2) = FU(30);
            BL(0x808A4EB0u, hle_getUnitKind__5dBc_cFffUc);
            R(0) = R(3) & 0xFFu;
            if (CMPU(R(0), 0x4u) != 0) {
                return;
            }
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            FU(1) = fctiw_bits(F(31), 1);
            R(3) = R(31) + 104;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(28, 0x80430000u);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = gm_u32(R(3) + R(0));
            { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
            R(6) = 0;
            R(3) = gm_u32(R(28) - 25136);
            R(7) = R(0) & 0xFFFFu;
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 36);
            R(5) = gm_u32(sp + 28);
            R(4) = R(4) & 0xFFFFu;
            R(5) = R(5) & 0xFFFFu;
            BL(0x808A4F04u, hle_placeTile__8BgGmBaseFUsUsii);
            LFS(1, R(31) + 8);
            FU(0) = FU(30) ^ 0x8000000000000000ull;
            R(0) = gm_u32(R(30) + 1596);
            R(4) = R(31) + 116;
            FS(1, F(1) + F(31));
            R(3) = gm_u32(R(28) - 25136);
            FU(0) = fctiw_bits(F(0), 1);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = 0;
            FU(1) = fctiw_bits(F(1), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(R(4) + R(0));
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
            R(5) = gm_u32(sp + 12);
            R(7) = R(0) & 0xFFFFu;
            R(4) = gm_u32(sp + 20);
            R(5) = R(5) & 0xFFFFu;
            R(4) = R(4) & 0xFFFFu;
            BL(0x808A4F50u, hle_placeTile__8BgGmBaseFUsUsii);
            return;
        }
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        FU(1) = fctiw_bits(F(31), 1);
        R(3) = R(31) + 128;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(28, 0x80430000u);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = gm_u32(R(3) + R(0));
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
        R(6) = 0;
        R(3) = gm_u32(R(28) - 25136);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 36);
        R(5) = gm_u32(sp + 28);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A4F9Cu, hle_placeTile__8BgGmBaseFUsUsii);
        LFS(1, R(31) + 8);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        R(4) = R(31) + 140;
        FS(1, F(1) + F(31));
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = 0;
        FU(1) = fctiw_bits(F(1), 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + R(0));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
        R(5) = gm_u32(sp + 12);
        R(7) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 20);
        R(5) = R(5) & 0xFFFFu;
        R(4) = R(4) & 0xFFFFu;
        BL(0x808A4FE8u, hle_placeTile__8BgGmBaseFUsUsii);
    }
    LFS(28, R(31) + 8);
    NV_R(29, R(31) + 152);
    FU(29) = fctiw_bits(F(31), 1);
    NV_R(31, R(31) + 164);
    FS(0, F(28) + F(31));
    NV_R(28, 0x80430000u);
    FU(31) = fctiw_bits(F(0), 1);
    for (;;) {
        LFS(1, R(30) + 1360);
        LFS(0, R(30) + 1604);
        FS(0, F(1) - F(0));
        FS(0, F(28) + F(0));
        cr_fcmp(ctx, 0, F(30), F(0));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
        FS(30, F(30) - F(28));
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 32; st64(base, ea_, ctx->f[29].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(4) = gm_u32(sp + 36);
        R(0) = gm_u32(R(29) + R(0));
        R(4) = R(4) & 0xFFFFu;
        FU(0) = fctiw_bits(F(0), 1);
        R(7) = R(0) & 0xFFFFu;
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 28);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A5048u, hle_placeTile__8BgGmBaseFUsUsii);
        FU(0) = FU(30) ^ 0x8000000000000000ull;
        R(0) = gm_u32(R(30) + 1596);
        { uint32_t ea_ = (uint32_t)sp + 16; st64(base, ea_, ctx->f[31].u); }
        R(6) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(28) - 25136);
        FU(0) = fctiw_bits(F(0), 1);
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(31) + R(0));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(4) = R(4) & 0xFFFFu;
        R(7) = R(0) & 0xFFFFu;
        R(5) = gm_u32(sp + 12);
        R(5) = R(5) & 0xFFFFu;
        BL(0x808A5084u, hle_placeTile__8BgGmBaseFUsUsii);
    }
}

/* 0x808A50E0: (empty; no StateID or vtable here refers to it) (by use) */
static void su_noop_a50e0(GM_CTX) {
    return;
}

/* 0x808A50F0: not read further (by use): no calls; fields + 176, + 1360, + 1608 */
static void su_a50f0(GM_CTX) {
    R(4) = 0x80430000u;
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, F_3);
    LFS(1, R(3) + 1360);
    LFS(0, R(3) + 1608);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(3) + AC_POS_Y, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 176, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808A5130: not read further (by use): no calls; fields + 256, + 258, + 260 */
static void su_a5130(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x808A5150: daSinkdokanUp_c::dtor (vtable 0x8097B4F8 + 0x48) */
static void su_dtor(GM_CTX) {
    I2_FN(0x808A5150u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1368;
            BL(0x808A5184u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1344;
            R(4) = -1;
            BL(0x808A5190u, hle_fn_8016A340);
            R(3) = R(30) + 960;
            R(4) = D_8016A340;
            R(5) = 12;
            R(6) = 32;
            BL(0x808A51A8u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = -1;
            BL(0x808A51B4u, hle_fn_8016A340);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x808A51C0u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808A51CCu, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A51DCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A5200: the profile's build (SLIDE_BLOCK): new daSlideBlock_c, its constructor inlined (the vtable 0x8097B618) */
static void sb_build(GM_CTX) {
    I2_FN(0x808A5200u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 3552;
    BL(0x808A521Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A522Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = SB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A5240u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(31) + 1004, R(28));
        R(3) = R(31) + 1008;
        BL(0x808A5250u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(31) + 1072, R(28));
        R(3) = D_803295D8;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1088;
        gm_set_u32(R(31) + 1080, R(28));
        gm_set_u32(R(31) + 1084, R(28));
        BL(0x808A5270u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1196;
        gm_set_u32(R(31) + 1116, R(28));
        BL(0x808A5288u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(31) + 1424, R(28));
        R(3) = SB_DATA_C468;
        NV_R(29, 0x80940000u);
        gm_set_u32(R(31) + 1432, R(3));
        LFS(0, F_1_B238);
        NV_R(27, R(31) + 1448);
        STFS(R(31) + 1436, 0);
        R(4) = SB_DATA_C458;
        R(3) = R(27);
        STFS(R(31) + 1440, 0);
        STFS(R(31) + 1444, 0);
        gm_set_u32(R(31) + 1432, R(4));
        BL(0x808A52C4u, hle___ct__Q23EGG6EffectFv);
        NV_R(30, SB_DATA_FDD0);
        gm_set_u32(R(27) + 0, R(30));
        LFS(0, R(29) - 19912);
        NV_R(27, R(31) + 1740);
        STFS(R(31) + 1728, 0);
        R(4) = SB_DATA_C448;
        R(3) = R(27);
        STFS(R(31) + 1732, 0);
        STFS(R(31) + 1736, 0);
        gm_set_u32(R(31) + 1724, R(4));
        BL(0x808A52F8u, hle___ct__Q23EGG6EffectFv);
        R(3) = LEVEL_EFFECT_VT;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(26, R(31) + 2052);
        LFS(0, R(29) - 19912);
        gm_set_u32(R(27) + 276, R(28));
        R(4) = SB_DATA_C438;
        R(3) = R(26);
        gm_set_u32(R(27) + 280, R(28));
        gm_set_u8(R(27) + 284, (uint8_t)R(28));
        gm_set_u8(R(27) + 285, (uint8_t)R(28));
        gm_set_u32(R(27) + 288, R(28));
        gm_set_u32(R(27) + 292, R(28));
        STFS(R(31) + 2040, 0);
        STFS(R(31) + 2044, 0);
        STFS(R(31) + 2048, 0);
        gm_set_u32(R(31) + 2036, R(4));
        BL(0x808A5344u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) - 19912);
        NV_R(26, R(31) + 2344);
        STFS(R(31) + 2332, 0);
        R(4) = SB_DATA_C428;
        R(3) = R(26);
        STFS(R(31) + 2336, 0);
        STFS(R(31) + 2340, 0);
        gm_set_u32(R(31) + 2328, R(4));
        BL(0x808A5370u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) - 19912);
        NV_R(26, R(31) + 2636);
        STFS(R(31) + 2624, 0);
        R(4) = SB_DATA_C418;
        R(3) = R(26);
        STFS(R(31) + 2628, 0);
        STFS(R(31) + 2632, 0);
        gm_set_u32(R(31) + 2620, R(4));
        BL(0x808A539Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) - 19912);
        NV_R(26, R(31) + 2928);
        STFS(R(31) + 2916, 0);
        R(4) = SB_DATA_C408;
        R(3) = R(26);
        STFS(R(31) + 2920, 0);
        STFS(R(31) + 2924, 0);
        gm_set_u32(R(31) + 2912, R(4));
        BL(0x808A53C8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) - 19912);
        NV_R(26, R(31) + 3220);
        STFS(R(31) + 3208, 0);
        R(4) = SB_DATA_C3F8;
        R(3) = R(26);
        STFS(R(31) + 3212, 0);
        STFS(R(31) + 3216, 0);
        gm_set_u32(R(31) + 3204, R(4));
        BL(0x808A53F4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(26) + 0, R(30));
        LFS(0, R(29) - 19912);
        R(9) = SB_DATA_C3E8;
        STFS(R(31) + 3500, 0);
        R(8) = R(31) + 1432;
        R(7) = R(31) + 1724;
        R(6) = R(31) + 2036;
        STFS(R(31) + 3504, 0);
        R(5) = R(31) + 2328;
        R(4) = R(31) + 2620;
        R(3) = R(31) + 2912;
        STFS(R(31) + 3508, 0);
        R(0) = R(31) + 3204;
        R(10) = R(31) + 3496;
        gm_set_u32(R(31) + 3496, R(9));
        gm_set_u32(R(31) + 3544, R(31));
        gm_set_u32(R(31) + 3512, R(8));
        gm_set_u32(R(31) + 3516, R(7));
        gm_set_u32(R(31) + 3520, R(6));
        gm_set_u32(R(31) + 3524, R(5));
        gm_set_u32(R(31) + 3528, R(4));
        gm_set_u32(R(31) + 3532, R(3));
        gm_set_u32(R(31) + 3536, R(0));
        gm_set_u32(R(31) + 3540, R(10));
    }
    R(11) = sp + 32;
    R(3) = R(31);
}

/* 0x808A5480: daSlideBlock_c::create (vtable 0x8097B618 + 0x8) */
static void sb_create(GM_CTX) {
    I2_FN(0x808A5480u);
    gptr sp = gm_frame_sp;
    NV_R(31, SB_RO_B238);
    NV_R(30, R(3));
    BL(0x808A54A4u, hle_fn_2_137E10);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(6) = 0x43300000u;
    R(5) = 0x809A0000u;
    gm_set_u32(sp + 8, R(6));
    R(3) = R(0) & 0x3u;
    R(0) = rotl32(R(0), 28) & 0x3u;
    gm_set_u32(sp + 12, R(3));
    R(4) = R(5) - 4488;
    { uint32_t ea_ = (R(31) + 64); FU(2) = ld64(base, ea_); }
    R(3) = R(30);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    FS(1, F(0) - F(2));
    LFS(6, R(31) + 52);
    gm_set_u32(sp + 16, R(6));
    LFS(5, R(31) + 48);
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(4, F(6) * F(1));
    LFS(1, R(31) + 56);
    FS(3, F(0) - F(2));
    LFS(2, R(31) + 0);
    FS(4, F(5) + F(4));
    LFS(0, R(31) + 60);
    FS(3, F(6) * F(3));
    STFS(R(30) + 1124, 4);
    FS(3, F(5) + F(3));
    STFS(R(30) + 1128, 3);
    FS(5, F(1) * F(3));
    LFS(1, R(5) - 4488);
    FS(1, F(4) / F(1));
    STFS(R(30) + AC_SCALE_X, 1);
    LFS(1, R(4) + 4);
    FS(1, F(3) / F(1));
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + 208, 0);
    STFS(R(30) + 212, 5);
    STFS(R(30) + 216, 0);
    STFS(R(30) + AC_SCALE_Y, 1);
    BL(0x808A5540u, hle_fn_2_1381D0);
    R(3) = R(30) + 1424;
    R(4) = 0;
    R(5) = 0;
    BL(0x808A5550u, hle_fn_800B80E0);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(3, R(31) + 60);
    LFS(2, R(31) + 48);
    R(3) = R(30) + 916;
    LFS(1, F_80);
    R(4) = SB_SID_WAIT;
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
    { ctx->lr = 0x808A559Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808A55C0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1072 (by use) */
static void sb_createModel_55c0(GM_CTX) {
    I2_FN(0x808A55C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, SB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A5600u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 28;
    R(3) = R(3) + 4;
    BL(0x808A5618u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 32;
    BL(0x808A5628u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 36;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A564Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x808A5654u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 32;
    BL(0x808A5660u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x808A5688u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1072);
    R(3) = R(29) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x808A56A8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1008;
    LFS(1, F_0_B274);
    R(4) = R(29) + 1076;
    BL(0x808A56BCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 976;
    BL(0x808A56C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808A56E0: daSlideBlock_c::execute (vtable 0x8097B618 + 0x20) */
static void sb_execute(GM_CTX) {
    I2_FN(0x808A56E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A5708u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A571Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1196;
    BL(0x808A5724u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31) + 1424;
    BL(0x808A572Cu, hle_fn_800B8110);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808A5738u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A5750: daSlideBlock_c::draw (vtable 0x8097B618 + 0x2C) */
static void sb_draw(GM_CTX) {
    I2_FN(0x808A5750u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A576Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808A5780: daSlideBlock_c::deleteReady (vtable 0x8097B618 + 0x38) */
static void sb_deleteReady(GM_CTX) {
    return;
}

/* 0x808A5790: daSlideBlock_c::doDelete (vtable 0x8097B618 + 0x14) */
static void sb_doDelete(GM_CTX) {
    I2_FN(0x808A5790u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = R(3) + 328;
    BL(0x808A57B4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29) + 1196;
    BL(0x808A57BCu, hle_release__9dBg_ctr_cFv);
    R(3) = R(29) + 1424;
    BL(0x808A57C4u, hle_fn_800B81B0);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x808A57D0u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x808A57E4u, hle_search__7fBase_cFUi);
            if (CMPU(R(3), R(29)) == 0) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x808A57F8u, hle_fn_8012E510);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808A5830: probably the model's matrix (setDrawMatrix / calcWorld); calls sb_a5af0, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 0, + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void sb_calcModel_5830(GM_CTX) {
    I2_FN(0x808A5830u);
    gptr sp = gm_frame_sp;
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
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A5884u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A589Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = sp + 28;
        BL(0x808A58B8u, hle_fn_2_138340);
        LFS(1, sp + 32);
        LFS(0, sp + 36);
        LFS(2, sp + 28);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        STFS(sp + 40, 2);
        STFS(R(31) + AC_POS_X, 2);
        LFS(0, sp + 44);
        STFS(R(31) + AC_POS_Y, 0);
    }
    R(3) = sp + 40;
    R(4) = sp + 20;
    R(5) = 1;
    BL(0x808A58ECu, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x808A5900u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808A5914u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808A5928u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808A593Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808A5948u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808A5954u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808A5960u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808A5980: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList, sb_a5c10, set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c, entry__9dBg_ctr_cFv; fields + 911, + 1124, + 1128 */
static void sb_a5980(GM_CTX) {
    I2_FN(0x808A5980u);
    NV_R(31, SB_RO_B238);
    NV_R(30, R(3));
    LFS(2, R(31) + 56);
    R(4) = R(30);
    LFS(1, R(3) + 1124);
    R(5) = R(31) + 4;
    LFS(0, R(3) + 1128);
    R(3) = R(3) + 328;
    FS(31, F(2) * F(1));
    FS(30, F(2) * F(0));
    BL(0x808A59D4u, hle_ActivePhysics_InitWithStruct);
    LFS(0, R(31) + 0);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 60);
    FS(0, F(0) + F(30));
    STFS(R(30) + 356, 1);
    STFS(R(30) + 360, 30);
    STFS(R(30) + 364, 31);
    STFS(R(30) + 368, 0);
    BL(0x808A59F8u, hle_ActivePhysics_AddToList);
    R(3) = R(30);
    BL(0x808A5A00u, hle_fn_2_138460);
    FU(3) = FU(31);
    FU(1) = FU(31) ^ 0x8000000000000000ull;
    LFS(2, R(30) + 1128);
    LFS(4, R(31) + 60);
    R(4) = R(30);
    R(3) = R(30) + 1196;
    R(5) = FN_SB_A60D0;
    R(6) = FN_SB_A5FE0;
    R(7) = FN_SB_A61C0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x808A5A40u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = gm_u8(R(30) + 911);
    R(0) = 2404;
    gm_set_u8(R(30) + 1418, (uint8_t)R(3));
    R(3) = R(30) + 1196;
    gm_set_u32(R(30) + 1404, R(0));
    BL(0x808A5A58u, hle_entry__9dBg_ctr_cFv);
}

/* 0x808A5A80: not read further (by use): no calls; fields + 916 */
static void sb_a5a80(GM_CTX) {
    I2_FN(0x808A5A80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A5AB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(30) + 909, (uint8_t)R(0));
    R(3) = R(30) + 916;
    R(4) = SB_SID_CARRY;
    gm_set_u32(R(30) + 1252, R(31));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A5AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808A5AF0: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_8012DE80, PSMTXTrans_801C0BD0, fn_80056E30, PSMTXConcat_801C0540 .. */
static void sb_a5af0(GM_CTX) {
    I2_FN(0x808A5AF0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    LFS(31, F_0_B274);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u8(R(4) + 909);
    R(3) = (int8_t)R(3);
    BL(0x808A5B2Cu, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(4) = 4;
    BL(0x808A5B38u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 180);
        LFS(1, R(30) + 176);
        LFS(2, R(30) + 172);
        STFS(R(29) + 0, 2);
        STFS(R(29) + FB_PARAM, 1);
        STFS(R(29) + FB_PROF_NAME, 0);
    } else {
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x808A5B68u, hle_fn_8012DE80);
        LFS(1, sp + 8);
        R(3) = sp + 80;
        LFS(2, sp + 12);
        LFS(3, sp + 16);
        BL(0x808A5B7Cu, PSMTXTrans_801C0BD0);
        R(3) = R(31);
        BL(0x808A5B84u, hle_fn_80056E30);
        R(4) = R(3);
        R(3) = sp + 80;
        R(5) = R(3);
        R(4) = R(4) + 264;
        BL(0x808A5B98u, PSMTXConcat_801C0540);
        FU(1) = FU(31);
        R(3) = sp + 32;
        FU(2) = FU(31);
        FU(3) = FU(31);
        BL(0x808A5BACu, PSMTXTrans_801C0BD0);
        R(3) = sp + 80;
        R(4) = sp + 32;
        R(5) = R(3);
        BL(0x808A5BBCu, PSMTXConcat_801C0540);
        R(3) = sp + 80;
        R(4) = sp + 20;
        BL(0x808A5BC8u, hle_fn_8016F130);
        LFS(0, sp + 28);
        LFS(1, sp + 24);
        LFS(2, sp + 20);
        STFS(R(29) + 0, 2);
        STFS(R(29) + FB_PARAM, 1);
        STFS(R(29) + FB_PROF_NAME, 0);
    }
}

/* 0x808A5C10: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 1124, + 1128 */
static void sb_a5c10(GM_CTX) {
    I2_FN(0x808A5C10u);
    gptr sp = gm_frame_sp;
    R(8) = 0;
    R(6) = SB_RO_B238;
    LFS(2, R(6) + 56);
    R(0) = 16384;
    R(9) = 129;
    LFS(1, R(6) + 76);
    R(4) = R(3);
    LFS(0, R(3) + 1124);
    R(5) = R(3) + 1132;
    LFS(3, R(6) + 0);
    R(7) = R(3) + 1164;
    FS(6, F(2) * F(0));
    LFS(0, R(3) + 1128);
    LFS(4, R(6) + 72);
    R(6) = R(3) + 1148;
    FS(2, F(3) + F(0));
    gm_set_u32(R(3) + 1144, R(8));
    FS(5, F(6) - F(1));
    gm_set_u32(R(3) + 1168, R(0));
    FS(1, F(0) - F(1));
    FS(0, F(3) + F(6));
    gm_set_u32(R(3) + 1132, R(9));
    FS(3, F(4) * F(5));
    FS(2, F(4) * F(2));
    gm_set_u32(R(3) + 1148, R(9));
    FS(1, F(4) * F(1));
    FU(3) = fctiw_bits(F(3), 1);
    gm_set_u32(R(3) + 1164, R(9));
    FS(0, F(4) * F(0));
    FU(2) = fctiw_bits(F(2), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(3)); }
    FU(1) = fctiw_bits(F(1), 1);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(3)); }
    R(8) = gm_u32(sp + 12);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(3)); }
    R(0) = gm_u32(sp + 28);
    NV_R(31, (uint32_t)-(int32_t)R(8));
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(3)); }
    R(12) = gm_u32(sp + 20);
    R(11) = (uint32_t)-(int32_t)R(0);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(2)); }
    R(10) = gm_u32(sp + 36);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(1)); }
    R(9) = gm_u32(sp + 44);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(8) = gm_u32(sp + 52);
    R(0) = gm_u32(sp + 60);
    gm_set_u32(R(3) + 1136, R(31));
    gm_set_u32(R(3) + 1140, R(12));
    gm_set_u32(R(3) + 1152, R(11));
    gm_set_u32(R(3) + 1156, R(10));
    gm_set_u32(R(3) + 1160, R(9));
    gm_set_u32(R(3) + 1172, R(8));
    gm_set_u32(R(3) + 1176, R(0));
    R(3) = R(3) + 492;
    BL(0x808A5D08u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x808A5D20: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 1124, + 1128 */
static void sb_a5d20(GM_CTX) {
    I2_FN(0x808A5D20u);
    gptr sp = gm_frame_sp;
    R(12) = 0;
    R(6) = SB_RO_B238;
    LFS(1, R(6) + 56);
    R(0) = 1;
    R(4) = R(3);
    LFS(2, R(6) + 76);
    R(5) = R(3) + 1132;
    R(7) = R(3) + 1164;
    LFS(0, R(3) + 1124);
    gm_set_u32(R(3) + 1132, R(0));
    FS(3, F(1) * F(0));
    LFS(1, R(6) + 72);
    LFS(0, R(3) + 1128);
    R(6) = R(3) + 1148;
    gm_set_u32(R(3) + 1148, R(0));
    FS(2, F(3) - F(2));
    FS(0, F(1) * F(0));
    gm_set_u32(R(3) + 1164, R(0));
    FS(1, F(1) * F(2));
    gm_set_u32(R(3) + 1144, R(12));
    FU(0) = fctiw_bits(F(0), 1);
    gm_set_u32(R(3) + 1168, R(12));
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    R(9) = gm_u32(sp + 44);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
    R(8) = gm_u32(sp + 12);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 28);
    NV_R(30, (uint32_t)-(int32_t)R(8));
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(1)); }
    NV_R(31, gm_u32(sp + 20));
    R(11) = (uint32_t)-(int32_t)R(0);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(10) = gm_u32(sp + 36);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(1)); }
    R(8) = gm_u32(sp + 52);
    R(0) = gm_u32(sp + 60);
    gm_set_u32(R(3) + 1136, R(30));
    gm_set_u32(R(3) + 1140, R(31));
    gm_set_u32(R(3) + 1152, R(11));
    gm_set_u32(R(3) + 1156, R(10));
    gm_set_u32(R(3) + 1160, R(9));
    gm_set_u32(R(3) + 1172, R(8));
    gm_set_u32(R(3) + 1176, R(0));
    R(3) = R(3) + 492;
    BL(0x808A5DF8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x808A5E10: not read further (by use): no calls */
static void sb_a5e10(GM_CTX) {
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = SB_SID_BREAK;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808A5E30: not read further (by use): calls fn_800D8B00; fields + 236 */
static void sb_a5e30(GM_CTX) {
    I2_FN(0x808A5E30u);
    R(5) = 0x80940000u;
    LFS(0, F_0_B274);
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(1, R(3) + AC_SPEED_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(4) + 908);
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                R(3) = 0;
                return;
            }
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A5E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (int8_t)R(0);
        if (CMPU(R(0), 0x3u) <= 0) {
            R(12) = gm_u32(R(30) + 96);
            R(4) = 0x80430000u;
            R(3) = R(30);
            NV_R(31, gm_u32(QUAKE_P));
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x808A5EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = R(31);
            R(0) = gm_u8(R(4) + 0);
            R(5) = 6;
            R(6) = 2;
            R(7) = 0;
            R(4) = (int8_t)R(0);
            R(8) = 0;
            BL(0x808A5EDCu, fn_800D8B00);
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(29);
        R(5) = 17;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A5EF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808A5F20: not read further (by use): no calls */
static void sb_a5f20(GM_CTX) {
    R(3) = 0;
}

/* 0x808A5F30: not read further (by use): no calls; fields + 916 */
static void sb_a5f30(GM_CTX) {
    I2_FN(0x808A5F30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A5F60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_SID_THROW;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A5F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 908);
        if (CMPU(R(0), 0x1u) != 0) {
            if (CMPU(R(0), 0x2u) != 0) {
                R(3) = 0;
                return;
            }
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 3;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A5FB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808A5FE0: not read further (by use): calls sb_a5e30, sb_a5e10; fields + 916, + 1412 */
static void sb_a5fe0(GM_CTX) {
    I2_FN(0x808A5FE0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A6018u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_SID_BREAK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A6030u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A6054u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SB_SID_MELT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A606Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = gm_u32(R(30) + 1412);
        R(0) = R(0) & 0xEu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(29);
            BL(0x808A60A0u, hle_fn_2_138680);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
        R(3) = R(30);
        BL(0x808A60B0u, hle_fn_2_138660);
    }
}

/* 0x808A60D0: not read further (by use): calls sb_a5f20, sb_a5e10; fields + 916, + 1412 */
static void sb_a60d0(GM_CTX) {
    I2_FN(0x808A60D0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A6108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_SID_BREAK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A6120u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A6144u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SB_SID_MELT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A615Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = gm_u32(R(30) + 1412);
        R(0) = R(0) & 0xEu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(29);
            BL(0x808A6190u, hle_fn_2_138770);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
        R(3) = R(30);
        BL(0x808A61A0u, hle_fn_2_138660);
    }
}

/* 0x808A61C0: not read further (by use): calls sb_a5f30, sb_a5e10; fields + 916, + 1412 */
static void sb_a61c0(GM_CTX) {
    I2_FN(0x808A61C0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A6200u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_SID_BREAK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A6218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A623Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = SB_SID_MELT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A6254u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = gm_u32(R(30) + 1412);
        R(0) = R(0) & 0xEu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(28);
            R(5) = R(29);
            BL(0x808A628Cu, hle_fn_2_138780);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
        R(3) = R(30);
        BL(0x808A629Cu, hle_fn_2_138660);
    }
}

/* 0x808A62C0: not read further (by use): calls sb_a5e10, fn_80065FC0; fields + 4, + 161 */
static void sb_a62c0(GM_CTX) {
    I2_FN(0x808A62C0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 45);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    cr_cmp_u(ctx, 0, R(0), 0x14u);
    R(3) = gm_u32(R(4) + 4);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808A62FCu, hle_fn_2_138660);
        R(0) = gm_u8(R(29) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(29) + 161, (uint8_t)R(0));
        return;
    }
    if (CMPU(R(0), 0x9u) == 0) {
        R(4) = 0;
        BL(0x808A631Cu, hle_fn_80065FC0);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(3) = R(31);
        BL(0x808A632Cu, hle_fn_2_138660);
        R(0) = gm_u8(R(29) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(29) + 161, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u8(R(3) + 908);
    if (CMPU(R(0), 0x3u) != 0) {
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A6364u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A637Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 52);
        R(0) = R(0) & 0x200u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x808A63A0u, hle_fn_2_138660);
            R(0) = gm_u8(R(29) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(29) + 161, (uint8_t)R(0));
        }
    }
}

/* 0x808A63D0: not read further (by use): no calls; fields + 1208 */
static void sb_a63d0(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
    }
    R(7) = gm_u32(R(3) + 1208);
    R(3) = 0;
    R(0) = 1;
    for (;;) {
        if (CMPS(R(7), 0) == 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(7) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        int skip_18 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(6) = gm_u8(R(5) + 908);
            if (CMPU(R(6), 0x1u) != 0) {
                if (CMPU(R(6), 0x2u) != 0) {
                    skip_18 = 1;
                }
            }
            if (!skip_18) {
                if (CMPS(R(4), 0) != 0) {
                    R(3) = gm_u32(R(5) + 4308);
                    R(3) = R(3) & 0x2u;
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        gm_set_u32(R(4) + 0, R(0));
                    }
                }
                R(3) = 1;
            }
        }
        R(7) = gm_u32(R(7) + 108);
    }
}

/* 0x808A6440: not read further (by use): calls fn_80075230; fields + 172, + 1216 */
static void sb_a6440(GM_CTX) {
    I2_FN(0x808A6440u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(5) + 0, R(0));
    }
    R(3) = gm_u32(R(3) + 1216);
    NV_R(30, 0);
    NV_R(31, 1);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(3) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        int skip_19 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(4) + 908);
            if (CMPU(R(0), 0x1u) != 0) {
                if (CMPU(R(0), 0x2u) != 0) {
                    skip_19 = 1;
                }
            }
            if (!skip_19) {
                if (CMPS(R(28), 0) == 0) {
                    LFS(1, R(4) + 172);
                    LFS(0, R(27) + AC_POS_X);
                    if (wm_fge(GM_PASS, 1, 0)) {
                        if (CMPS(R(29), 0) != 0) {
                            R(0) = gm_u32(R(4) + 4308);
                            R(0) = R(0) & 0x40u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                gm_set_u32(R(29) + 0, R(31));
                            }
                        }
                        NV_R(30, 1);
                    }
                } else {
                    LFS(1, R(4) + 172);
                    LFS(0, R(27) + AC_POS_X);
                    if (wm_fle(GM_PASS, 1, 0)) {
                        if (CMPS(R(29), 0) != 0) {
                            R(0) = gm_u32(R(4) + 4308);
                            R(0) = R(0) & 0x20u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                gm_set_u32(R(29) + 0, R(31));
                            }
                        }
                        NV_R(30, 1);
                    }
                }
            }
        }
        R(4) = R(27) + 1196;
        BL(0x808A6514u, fn_80075230);
    }
    R(11) = sp + 32;
    R(3) = R(30);
}

/* 0x808A6540: daSlideBlock_c::initializeState_Wait (its StateID's, sinit) */
static void sb_initializeState_Wait(GM_CTX) {
    R(0) = 1;
    R(4) = SB_RO_B238;
    gm_set_u32(R(3) + 1120, R(0));
    LFS(2, R(4) + 60);
    LFS(1, R(4) + 80);
    LFS(0, R(4) + 84);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
}

/* 0x808A6580: daSlideBlock_c::finalizeState_Wait (its StateID's, sinit) */
static void sb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808A6590: daSlideBlock_c::executeState_Wait (its StateID's, sinit) */
static void sb_executeState_Wait(GM_CTX) {
    I2_FN(0x808A6590u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x808A65ACu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x808A65B4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30) + 492;
    BL(0x808A65BCu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1120);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x808A65E4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 623;
            R(6) = 0;
            BL(0x808A65F8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = 0x80940000u;
        R(0) = 1;
        LFS(0, F_0_B274);
        gm_set_u32(R(30) + 1120, R(0));
        STFS(R(30) + AC_SPEED_Y, 0);
    } else {
        R(0) = 0;
        gm_set_u32(R(30) + 1120, R(0));
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x808A6624u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + AC_LAST_POS_X);
        STFS(R(30) + AC_POS_X, 0);
    }
    R(5) = 0x80430000u;
    R(3) = R(30);
    R(4) = R(5) - 25336;
    LFS(1, D_80429D08);
    LFS(0, R(4) + 4);
    R(5) = sp + 16;
    STFS(sp + 16, 1);
    R(4) = 7;
    STFS(sp + 20, 0);
    BL(0x808A665Cu, fn_800651C0);
}

/* 0x808A6680: daSlideBlock_c::initializeState_Carry (its StateID's, sinit) */
static void sb_initializeState_Carry(GM_CTX) {
    I2_FN(0x808A6680u);
    NV_R(31, R(3));
    BL(0x808A6698u, hle_fn_2_138570);
    R(3) = 0x80940000u;
    R(0) = gm_u32(R(31) + 1148);
    LFS(3, F_0_5);
    R(6) = 2;
    LFS(1, R(31) + 1128);
    R(0) = R(0) | 0x900000u;
    LFS(0, R(31) + 1124);
    R(5) = 0x80940000u;
    FS(2, F(3) * F(1));
    LFS(1, F_1_B238);
    FS(0, F(3) * F(0));
    R(5) = gm_u8(R(31) + 909);
    gm_set_u32(R(31) + 1400, R(6));
    R(3) = R(31);
    FS(2, F(1) + F(2));
    gm_set_u32(R(31) + 1148, R(0));
    FS(0, F(1) + F(0));
    R(4) = 7;
    STFS(R(31) + 368, 2);
    R(5) = (int8_t)R(5);
    STFS(R(31) + 364, 0);
    BL(0x808A66F0u, fn_80065480);
}

/* 0x808A6710: daSlideBlock_c::finalizeState_Carry (its StateID's, sinit) */
static void sb_finalizeState_Carry(GM_CTX) {
    I2_FN(0x808A6710u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x808A6730u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(31);
    BL(0x808A6738u, hle_fn_8012E510);
    R(0) = gm_u32(R(31) + 300);
    R(3) = R(31);
    R(0) = R(0) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 300, R(0));
    BL(0x808A674Cu, hle_fn_2_138460);
}

/* 0x808A6760: daSlideBlock_c::executeState_Carry (its StateID's, sinit) */
static void sb_executeState_Carry(GM_CTX) {
    I2_FN(0x808A6760u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(28, R(3));
    R(3) = gm_u8(R(3) + 909);
    NV_R(30, SB_BSS_EE78);
    R(3) = (int8_t)R(3);
    NV_R(31, SB_RO_B238);
    BL(0x808A6794u, hle_getPlayer__9daPyMng_cFi);
    NV_R(27, gm_u8(R(3) + 840));
    NV_R(29, R(3));
    BL(0x808A67A0u, hle_fn_80129910);
    R(0) = rotl32(R(27), 2) & 0x3FCu;
    R(4) = R(31) + 88;
    R(0) = gm_u32(R(4) + R(0));
    R(6) = (int16_t)R(3);
    R(3) = gm_u32(R(28) + 300);
    R(4) = ((int32_t)R(0) * 12288);
    R(5) = (int16_t)ld16(base, (R(29) + 258));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    R(0) = R(6) + R(5);
    R(0) = R(4) + R(0);
    st16(base, (R(28) + AC_ANGLE_Y), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x2u;
        CR0(ctx, R(0));
        R(0) = gm_u8(R(28) + 304);
        LFS(0, R(31) + 80);
        gm_set_u8(R(28) + 840, (uint8_t)R(0));
        STFS(R(28) + AC_ACCEL_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(4) = R(30) + 152;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808A6800u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(28) + 916;
        R(4) = R(30) + 344;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(28) + 840, (uint8_t)R(0));
        R(12) = gm_u32(R(28) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A6828u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    LFS(3, R(29) + 196);
    LFS(0, R(31) + 60);
    LFS(1, R(29) + 204);
    LFS(2, R(29) + 200);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 20, 2);
    STFS(sp + 16, 3);
    STFS(sp + 24, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    cr_fcmp(ctx, 0, F(2), F(0));
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    NV_R(27, rotl32(R(0), 27) & 0xFFu);
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(31) + 96);
        R(3) = R(28) + 492;
        STFS(R(28) + AC_SPEED_Y, 0);
        R(4) = 0;
        BL(0x808A687Cu, checkHead__5dBc_cFUl_8006EF40);
        LFS(0, R(31) + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        STFS(R(28) + AC_SPEED_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x808A6894u, hle_fn_2_138660);
            R(11) = sp + 64;
            return;
        }
        R(0) = 0;
        gm_set_u32(sp + 12, R(0));
        R(3) = R(28);
        R(4) = sp + 12;
        BL(0x808A68ACu, hle_fn_2_138C20);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(sp + 12);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(28);
                BL(0x808A68C8u, hle_fn_2_138660);
                R(11) = sp + 64;
                return;
            }
        }
    }
    R(3) = R(29);
    R(4) = 70;
    BL(0x808A68D8u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 9;
        gm_set_u8(R(28) + 373, (uint8_t)R(0));
        R(3) = R(28) + 492;
        R(4) = sp + 16;
        BL(0x808A68F4u, checkWall__5dBc_cFPf_8006FA40);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(27) ^ 0x1u;
            gm_set_u8(R(28) + 840, (uint8_t)R(0));
            R(3) = R(28) + 916;
            R(4) = R(30) + 280;
            R(12) = gm_u32(R(28) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808A691Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = 0;
            gm_set_u32(sp + 8, R(0));
            R(3) = R(28);
            R(4) = R(27);
            R(5) = sp + 8;
            BL(0x808A6938u, hle_fn_2_138C90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(sp + 8);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = R(27) ^ 0x1u;
                    gm_set_u8(R(28) + 840, (uint8_t)R(0));
                    R(3) = R(28) + 916;
                    R(4) = R(30) + 280;
                    R(12) = gm_u32(R(28) + 916);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808A696Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(11) = sp + 64;
}

/* 0x808A6990: daSlideBlock_c::initializeState_Throw (its StateID's, sinit) */
static void sb_initializeState_Throw(GM_CTX) {
    I2_FN(0x808A6990u);
    NV_R(31, R(3));
    NV_R(30, SB_RO_B238);
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x808A69BCu, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(31) + 840);
    R(5) = R(30) + 104;
    LFS(2, R(30) + 120);
    R(4) = R(30) + 112;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + 232);
    LFS(1, R(5) + R(0));
    FS(2, F(2) * F(0));
    LFS(3, R(4) + R(0));
    LFS(0, R(30) + 124);
    STFS(R(31) + AC_ACCEL_F, 0);
    FS(4, F(1) + F(2));
    STFS(R(31) + AC_SPEED_MAX_X, 3);
    cr_fcmp(ctx, 0, F(4), F(3));
    if (CR_BIT(ctx, 0)) {
        if (!CR_BIT(ctx, 1)) {
            FU(3) = FU(4);
        }
        FU(4) = FU(3);
    } else {
        if (CR_BIT(ctx, 1)) {
            if (!CR_BIT(ctx, 0)) {
                FU(3) = FU(4);
            }
            FU(4) = FU(3);
        }
    }
    R(0) = gm_u8(R(31) + 840);
    R(6) = 0;
    LFS(3, R(30) + 56);
    R(5) = 9;
    LFS(0, R(31) + 1128);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(31) + 1124);
    R(3) = R(30) + 40;
    FS(6, F(3) * F(0));
    LFS(0, R(3) + R(0));
    FS(5, F(3) * F(2));
    LFS(1, R(30) + 132);
    R(4) = gm_u32(R(31) + 376);
    R(3) = R(31);
    FS(3, F(1) * F(0));
    R(0) = gm_u32(R(31) + 380);
    FS(0, F(1) + F(6));
    LFS(2, R(30) + 128);
    LFS(1, R(30) + 60);
    R(4) = R(4) | 0xB0u;
    R(0) = R(0) | 0x200u;
    STFS(R(31) + AC_SPEED_X, 4);
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 1);
    gm_set_u32(R(31) + 1120, R(6));
    STFS(R(31) + 356, 3);
    STFS(R(31) + 360, 0);
    STFS(R(31) + 364, 5);
    STFS(R(31) + 368, 6);
    gm_set_u8(R(31) + 373, (uint8_t)R(5));
    gm_set_u32(R(31) + 376, R(4));
    gm_set_u32(R(31) + 380, R(0));
    BL(0x808A6AA4u, hle_fn_80065CB0);
    R(0) = gm_u32(R(31) + 1404);
    R(4) = gm_u32(R(31) + 1148);
    R(5) = R(0) | 0x1000u;
    R(3) = gm_u32(R(31) + 1132);
    R(0) = gm_u32(R(31) + 1164);
    R(4) = R(4) | 0x9C0000u;
    R(3) = R(3) | 0xC0000u;
    gm_set_u32(R(31) + 1404, R(5));
    R(0) = R(0) | 0x9C0000u;
    gm_set_u32(R(31) + 1148, R(4));
    gm_set_u32(R(31) + 1132, R(3));
    gm_set_u32(R(31) + 1164, R(0));
}

/* 0x808A6AF0: daSlideBlock_c::finalizeState_Throw (its StateID's, sinit) */
static void sb_finalizeState_Throw(GM_CTX) {
    R(6) = gm_u32(R(3) + 1132);
    R(4) = 0xFF640000u;
    R(8) = R(4) - 1;
    R(7) = gm_u32(R(3) + 1148);
    R(4) = -1;
    R(0) = 0;
    R(5) = gm_u32(R(3) + 1164);
    R(7) = R(7) & R(8);
    R(6) = R(6) & 0xFFF3FFFFu;
    gm_set_u32(R(3) + 1148, R(7));
    R(5) = R(5) & R(8);
    gm_set_u32(R(3) + 1132, R(6));
    gm_set_u32(R(3) + 1164, R(5));
    gm_set_u8(R(3) + 644, (uint8_t)R(4));
    gm_set_u32(R(3) + 1252, R(0));
    gm_set_u8(R(3) + 373, (uint8_t)R(0));
    gm_set_u8(R(3) + 909, (uint8_t)R(4));
}

/* 0x808A6B40: daSlideBlock_c::executeState_Throw (its StateID's, sinit) */
static void sb_executeState_Throw(GM_CTX) {
    I2_FN(0x808A6B40u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x808A6B60u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x808A6B68u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x808A6B70u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(29) + 492;
    BL(0x808A6B78u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + 1120);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(29) + AC_POS_X;
            BL(0x808A6BA0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 623;
            R(6) = 0;
            BL(0x808A6BB4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = 0x80940000u;
        R(0) = 1;
        LFS(0, F_0_B274);
        R(5) = 0x80430000u;
        gm_set_u32(R(29) + 1120, R(0));
        R(3) = sp + 8;
        NV_R(31, gm_u32(R(29) + 0));
        R(4) = R(29) + AC_POS_X;
        STFS(R(29) + AC_SPEED_Y, 0);
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        BL(0x808A6BE0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 621;
        R(7) = 0;
        BL(0x808A6BF8u, fn_80199390);
    } else {
        R(0) = 0;
        gm_set_u32(R(29) + 1120, R(0));
    }
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x808A6C10u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        BL(0x808A6C20u, hle_fn_2_138660);
    }
}

/* 0x808A6C40: daSlideBlock_c::initializeState_Break (its StateID's, sinit) */
static void sb_initializeState_Break(GM_CTX) {
    I2_FN(0x808A6C40u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1424);
    R(0) = R(0) & 0xFFFFFFFDu;
    { uint32_t ea_ = R(3) + 1424; st32(base, ea_, R(0)); R(3) = ea_; }
    BL(0x808A6C6Cu, hle_fn_800B8250);
    R(3) = R(30) + 1424;
    BL(0x808A6C74u, hle_fn_800B82D0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x808A6C88u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 620;
    R(6) = 0;
    BL(0x808A6C9Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    R(4) = 7;
    R(5) = -1;
    BL(0x808A6CACu, fn_80065480);
}

/* 0x808A6CD0: daSlideBlock_c::finalizeState_Break (its StateID's, sinit) */
static void sb_finalizeState_Break(GM_CTX) {
    return;
}

/* 0x808A6CE0: daSlideBlock_c::executeState_Break (its StateID's, sinit) */
static void sb_executeState_Break(GM_CTX) {
    I2_FN(0x808A6CE0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x808A6CFCu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1196;
    BL(0x808A6D04u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 1;
    BL(0x808A6D10u, hle_Delete__13dStageActor_cFUc);
}

/* 0x808A6D30: daSlideBlock_c::initializeState_Drop (its StateID's, sinit) */
static void sb_initializeState_Drop(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = SB_RO_B238;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(5) + 144);
    R(4) = R(5) + 136;
    LFS(1, R(5) + 148);
    LFS(3, R(4) + R(0));
    LFS(0, R(5) + 60);
    STFS(R(3) + AC_ACCEL_Y, 2);
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x808A6D70: daSlideBlock_c::finalizeState_Drop (its StateID's, sinit) */
static void sb_finalizeState_Drop(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x808A6D80: daSlideBlock_c::executeState_Drop (its StateID's, sinit) */
static void sb_executeState_Drop(GM_CTX) {
    I2_FN(0x808A6D80u);
    NV_R(31, R(3));
    BL(0x808A6D98u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x808A6DA0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x808A6DA8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_B274);
        R(3) = R(31) + 916;
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = SB_SID_BREAK;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A6DD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x808A6DE8u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x808A6E20: daSlideBlock_c::initializeState_Drop2 (its StateID's, sinit) */
static void sb_initializeState_Drop2(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = SB_RO_B238;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(5) + 60);
    R(4) = R(5) + 152;
    LFS(1, R(5) + 160);
    LFS(2, R(4) + R(0));
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x808A6E60: daSlideBlock_c::finalizeState_Drop2 (its StateID's, sinit) */
static void sb_finalizeState_Drop2(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x808A6E70: daSlideBlock_c::executeState_Drop2 (its StateID's, sinit) */
static void sb_executeState_Drop2(GM_CTX) {
    I2_FN(0x808A6E70u);
    NV_R(31, R(3));
    BL(0x808A6E88u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x808A6E90u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x808A6E98u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_B274);
        R(3) = R(31) + 916;
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = SB_SID_BREAK;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808A6EC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x808A6ED8u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x808A6F10: daSlideBlock_c::initializeState_Melt (its StateID's, sinit) */
static void sb_initializeState_Melt(GM_CTX) {
    I2_FN(0x808A6F10u);
    gptr sp = gm_frame_sp;
    R(5) = 60;
    R(4) = 4;
    NV_R(31, SB_RO_B238);
    NV_R(30, R(3));
    LFS(3, R(31) + 164);
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    FS(2, F(0) * F(3));
    LFS(0, R(3) + AC_SCALE_X);
    FS(1, F(1) * F(3));
    R(0) = gm_u32(R(3) + 1424);
    FS(0, F(0) * F(3));
    gm_set_u32(R(3) + 1180, R(5));
    R(0) = R(0) & 0xFFFFFFFDu;
    STFS(sp + 12, 1);
    STFS(sp + 8, 0);
    STFS(sp + 16, 2);
    STFS(R(3) + 1184, 0);
    STFS(R(3) + 1188, 1);
    STFS(R(3) + 1192, 2);
    { uint32_t ea_ = R(3) + 1424; st32(base, ea_, R(0)); R(3) = ea_; }
    BL(0x808A6F80u, hle_fn_800B8250);
    LFS(2, R(31) + 56);
    R(3) = R(30);
    LFS(1, R(30) + 1128);
    R(4) = 7;
    LFS(0, R(31) + 60);
    R(5) = -1;
    FS(2, F(2) * F(1));
    LFS(1, R(31) + 168);
    STFS(R(30) + AC_SPEED_X, 0);
    FS(1, F(2) / F(1));
    STFS(R(30) + AC_SPEED_Z, 0);
    STFS(R(30) + AC_SPEED_Y, 1);
    BL(0x808A6FB4u, fn_80065480);
}

/* 0x808A6FD0: daSlideBlock_c::finalizeState_Melt (its StateID's, sinit) */
static void sb_finalizeState_Melt(GM_CTX) {
    return;
}

/* 0x808A6FE0: daSlideBlock_c::executeState_Melt (its StateID's, sinit) */
static void sb_executeState_Melt(GM_CTX) {
    I2_FN(0x808A6FE0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x808A6FFCu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1196;
    BL(0x808A7004u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x808A700Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_SCALE_X);
    LFS(0, R(31) + 1184);
    R(3) = gm_u32(R(31) + 1180);
    FS(4, F(1) - F(0));
    LFS(3, R(31) + AC_SCALE_Y);
    LFS(2, R(31) + 1188);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    LFS(1, R(31) + AC_SCALE_Z);
    LFS(0, R(31) + 1192);
    FS(2, F(3) - F(2));
    STFS(R(31) + AC_SCALE_X, 4);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_SCALE_Y, 2);
    STFS(R(31) + AC_SCALE_Z, 0);
    gm_set_u32(R(31) + 1180, R(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x808A7058u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x808A7070: daSlideBlock_c::finalUpdate (vtable 0x8097B618 + 0x5C) */
static void sb_finalUpdate(GM_CTX) {
    hle_fn_2_138080(ctx, base); return;
}

/* 0x808A7080: daSlideBlock_c::setSpinLiftUpActor (vtable 0x8097B618 + 0x78) */
static void sb_setSpinLiftUpActor(GM_CTX) {
    hle_fn_2_1382D0(ctx, base); return;
}

/* 0x808A7090: daSlideBlock_c::isSpinLiftUpEnable (vtable 0x8097B618 + 0x74) */
static void sb_isSpinLiftUpEnable(GM_CTX) {
    I2_FN(0x808A7090u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A70ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A70C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808A70F0: daSlideBlock_c::dtor (vtable 0x8097B618 + 0x48) */
static void sb_dtor(GM_CTX) {
    I2_FN(0x808A70F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x590u; ctx->xer_ca = R(31) < a_; }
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
                    BL(0x808A7140u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x808A715Cu, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x808A7178u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x808A7194u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x808A71B0u, hle___dt__Q23EGG6EffectFv);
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
                BL(0x808A71D4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x808A71E8u, hle___dt__Q23EGG6EffectFv);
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
                    BL(0x808A7204u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
    }
    R(3) = R(28) + 1196;
    R(4) = -1;
    BL(0x808A7210u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(28) + 1076;
    R(4) = -1;
    BL(0x808A721Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(28) + 1008;
    R(4) = -1;
    BL(0x808A7228u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 976;
    R(4) = -1;
    BL(0x808A7234u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x808A7240u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x808A7250u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x808A7280: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sb_sinit(GM_CTX) {
    I2_FN(0x808A7280u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, SB_PROFILE);
    R(3) = 0x80940000u;
    R(7) = R(29) + 592;
    NV_R(28, SB_BSS_EE78);
    R(6) = R(29) + 604;
    LFS(0, F_20);
    R(5) = R(29) + 616;
    NV_R(30, R(28) + 0);
    NV_R(27, gm_u32(R(29) + 592));
    R(4) = R(29) + 844;
    R(12) = gm_u32(R(7) + 4);
    R(3) = R(28) + 24;
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 604);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 616);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 0);
    STFS(R(30) + 4, 0);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x808A7318u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, SB_DATA_BA1C);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x808A0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) + 30720;
    R(10) = gm_u32(sp + 236);
    R(5) = R(28) + 8;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 24, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A7380u, __register_global_object_8076D820);
    R(3) = R(29) + 628;
    R(6) = R(29) + 640;
    R(5) = R(29) + 652;
    NV_R(27, gm_u32(R(29) + 628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 876;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 652);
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
    BL(0x808A73E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 30720;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 72;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 88, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A743Cu, __register_global_object_8076D820);
    R(3) = R(29) + 664;
    R(6) = R(29) + 676;
    R(5) = R(29) + 688;
    NV_R(27, gm_u32(R(29) + 664));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 908;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 152;
    R(10) = gm_u32(R(29) + 676);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 688);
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
    BL(0x808A749Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 30720;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 136;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 152, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A74F8u, __register_global_object_8076D820);
    R(3) = R(29) + 700;
    R(6) = R(29) + 712;
    R(5) = R(29) + 724;
    NV_R(27, gm_u32(R(29) + 700));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 940;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 216;
    R(10) = gm_u32(R(29) + 712);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 724);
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
    BL(0x808A7558u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 216;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 30720;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 200;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 216, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A75B4u, __register_global_object_8076D820);
    R(3) = R(29) + 736;
    R(6) = R(29) + 748;
    R(5) = R(29) + 760;
    NV_R(27, gm_u32(R(29) + 736));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 972;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 280;
    R(10) = gm_u32(R(29) + 748);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 760);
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
    BL(0x808A7614u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 280;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 30720;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 264;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 280, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A7670u, __register_global_object_8076D820);
    R(3) = R(29) + 772;
    R(6) = R(29) + 784;
    R(5) = R(29) + 796;
    NV_R(27, gm_u32(R(29) + 772));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1004;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 344;
    R(10) = gm_u32(R(29) + 784);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 796);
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
    BL(0x808A76D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 344;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 30720;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 328;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 344, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A772Cu, __register_global_object_8076D820);
    R(3) = R(29) + 808;
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    NV_R(27, gm_u32(R(29) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1036;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 408;
    R(10) = gm_u32(R(29) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 832);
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
    BL(0x808A778Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 408;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 30720;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 392;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 408, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A77E8u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x808A7980: the profile's build (SLIP_PENGUIN2_GLASSES): new daSlipPenguin2Glasses_c, its constructor inlined (the vtable 0x8097BB20) */
static void spg_build(GM_CTX) {
    I2_FN(0x808A7980u);
    R(3) = 1120;
    BL(0x808A7998u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A79A8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = SPG_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A79BCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808A79CCu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x808A79F0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void spg_createModel_79f0(GM_CTX) {
    I2_FN(0x808A79F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, SPG_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A7A2Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x808A7A44u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 48;
    BL(0x808A7A54u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A7A74u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x808A7A7Cu, hle_sub_80064BD0);
    R(3) = R(30) + 976;
    BL(0x808A7A84u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808A7AA0: daSlipPenguin2Glasses_c::create (vtable 0x8097BB20 + 0x8) */
static void spg_create(GM_CTX) {
    I2_FN(0x808A7AA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, SPG_RO_B2F8);
    NV_R(30, R(3));
    BL(0x808A7AC4u, hle_fn_2_13A240);
    LFS(5, R(31) + 24);
    R(3) = R(30) + 124;
    LFS(4, R(31) + 28);
    LFS(0, R(31) + 32);
    STFS(R(30) + AC_SPEED_X, 5);
    LFS(1, R(30) + AC_POS_X);
    STFS(R(30) + AC_SPEED_Y, 5);
    LFS(2, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SPEED_Z, 5);
    LFS(3, R(30) + AC_POS_Z);
    STFS(R(30) + AC_SCALE_X, 4);
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    STFS(R(30) + 800, 5);
    STFS(R(30) + 804, 5);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x808A7B0Cu, PSMTXTrans_801C0BD0);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = SPG_SID_HOLD;
    ctx->ctr = R(12);
    { ctx->lr = 0x808A7B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A7B50: daSlipPenguin2Glasses_c::execute (vtable 0x8097BB20 + 0x20) */
static void spg_execute(GM_CTX) {
    I2_FN(0x808A7B50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A7B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = SPG_SID_HOLD;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A7B90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x808A7BACu, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A7BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808A7BF0: daSlipPenguin2Glasses_c::draw (vtable 0x8097BB20 + 0x2C) */
static void spg_draw(GM_CTX) {
    I2_FN(0x808A7BF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    R(4) = R(31) + 124;
    BL(0x808A7C10u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808A7C1Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A7C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A7C50: not read further (by use): no calls */
static void spg_a7c50(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = SPG_RO_B320;
    LFS(0, R(5) + R(0));
    R(4) = SPG_SID_RELEASE;
    STFS(R(3) + AC_SPEED_X, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808A7C80: daSlipPenguin2Glasses_c::initializeState_Hold (its StateID's, sinit) */
static void spg_initializeState_Hold(GM_CTX) {
    return;
}

/* 0x808A7C90: daSlipPenguin2Glasses_c::finalizeState_Hold (its StateID's, sinit) */
static void spg_finalizeState_Hold(GM_CTX) {
    return;
}

/* 0x808A7CA0: daSlipPenguin2Glasses_c::executeState_Hold (its StateID's, sinit) */
static void spg_executeState_Hold(GM_CTX) {
    R(4) = R(3);
    R(3) = R(3) + 124;
    R(4) = R(4) + 172;
    hle_fn_8016F130(ctx, base); return;
}

/* 0x808A7CB0: daSlipPenguin2Glasses_c::initializeState_Release (its StateID's, sinit) */
static void spg_initializeState_Release(GM_CTX) {
    LFS(5, R(3) + 124);
    STFS(R(3) + 1072, 5);
    R(4) = SPG_RO_B2F8;
    LFS(4, R(4) + 48);
    R(0) = 0;
    LFS(5, R(3) + 128);
    STFS(R(3) + 1076, 5);
    LFS(3, R(4) + 52);
    LFS(5, R(3) + 132);
    STFS(R(3) + 1080, 5);
    LFS(2, R(4) + 24);
    LFS(5, R(3) + 136);
    STFS(R(3) + 1084, 5);
    LFS(1, R(4) + 56);
    LFS(5, R(3) + 140);
    STFS(R(3) + 1088, 5);
    LFS(0, R(4) + 60);
    LFS(5, R(3) + 144);
    STFS(R(3) + 1092, 5);
    LFS(5, R(3) + 148);
    STFS(R(3) + 1096, 5);
    LFS(5, R(3) + 152);
    STFS(R(3) + 1100, 5);
    LFS(5, R(3) + 156);
    STFS(R(3) + 1104, 5);
    LFS(5, R(3) + 160);
    STFS(R(3) + 1108, 5);
    LFS(5, R(3) + 164);
    STFS(R(3) + 1112, 5);
    LFS(5, R(3) + 168);
    STFS(R(3) + 1116, 5);
    STFS(R(3) + AC_POS_Z, 4);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + 252, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
    st16(base, (R(3) + AC_ANGLE_X), R(0));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
}

/* 0x808A7D60: daSlipPenguin2Glasses_c::finalizeState_Release (its StateID's, sinit) */
static void spg_finalizeState_Release(GM_CTX) {
    return;
}

/* 0x808A7D70: daSlipPenguin2Glasses_c::executeState_Release (its StateID's, sinit) */
static void spg_executeState_Release(GM_CTX) {
    I2_FN(0x808A7D70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808A7D88u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x808A7D90u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(5) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = R(5) + 512;
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(0) = R(4) + 4096;
    R(4) = sp + 12;
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
    LFS(0, R(31) + 1072);
    STFS(R(31) + 124, 0);
    LFS(0, R(31) + 1076);
    STFS(R(31) + 128, 0);
    LFS(0, R(31) + 1080);
    STFS(R(31) + 132, 0);
    LFS(0, R(31) + 1084);
    STFS(R(31) + 136, 0);
    LFS(0, R(31) + 1088);
    STFS(R(31) + 140, 0);
    LFS(0, R(31) + 1092);
    STFS(R(31) + 144, 0);
    LFS(0, R(31) + 1096);
    STFS(R(31) + 148, 0);
    LFS(0, R(31) + 1100);
    STFS(R(31) + 152, 0);
    LFS(0, R(31) + 1104);
    STFS(R(31) + 156, 0);
    LFS(0, R(31) + 1108);
    STFS(R(31) + 160, 0);
    LFS(0, R(31) + 1112);
    STFS(R(31) + 164, 0);
    LFS(0, R(31) + 1116);
    STFS(R(31) + 168, 0);
    LFS(2, R(31) + AC_POS_X);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + AC_POS_Z);
    STFS(R(31) + 136, 2);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    STFS(R(31) + 152, 1);
    STFS(R(31) + 168, 0);
    st16(base, sp + 12, R(0));
    BL(0x808A7E34u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808A7E48u, hle_applyRotationZ__4mMtxFPs);
}

/* 0x808A7E60: daSlipPenguin2Glasses_c::dtor (vtable 0x8097BB20 + 0x48) */
static void spg_dtor(GM_CTX) {
    I2_FN(0x808A7E60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x808A7E90u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808A7E9Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808A7EA8u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A7EB8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A7EE0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void spg_sinit(GM_CTX) {
    I2_FN(0x808A7EE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, SPG_PROFILE);
    R(3) = R(29) + 288;
    NV_R(27, gm_u32(R(29) + 288));
    R(6) = R(29) + 300;
    R(5) = R(29) + 312;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, SPG_BSS_F040);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 360;
    R(10) = gm_u32(R(29) + 300);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 312);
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
    BL(0x808A7F64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, SPG_DATA_BC9C);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x808B0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 32608;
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
    BL(0x808A7FCCu, __register_global_object_8076D820);
    R(3) = R(29) + 324;
    R(6) = R(29) + 336;
    R(5) = R(29) + 348;
    NV_R(27, gm_u32(R(29) + 324));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 400;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 336);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 348);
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
    BL(0x808A802Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 32608;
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
    BL(0x808A8088u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808A8220: the profile's build (SLOW_QUICK_TAG): new daSlowQuickTag_c, its constructor inlined (the vtable 0x8097BCDC) */
static void sqt_build(GM_CTX) {
    I2_FN(0x808A8220u);
    R(3) = 920;
    BL(0x808A8238u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A8248u, hle___ct__13dStageActor_cFv);
        R(3) = SQT_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808A8270: daSlowQuickTag_c::create (vtable 0x8097BCDC + 0x8) */
static void sqt_create(GM_CTX) {
    I2_FN(0x808A8270u);
    BL(0x808A8280u, hle_Delete__7fBase_cFv);
    R(3) = 1;
}

/* 0x808A82A0: daSlowQuickTag_c::execute (vtable 0x8097BCDC + 0x20) */
static void sqt_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x808A82B0: daSlowQuickTag_c::doDelete (vtable 0x8097BCDC + 0x14) */
static void sqt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808A82C0: daSlowQuickTag_c::deleteReady (vtable 0x8097BCDC + 0x38) */
static void sqt_deleteReady(GM_CTX) {
    return;
}

/* 0x808A82D0: daSlowQuickTag_c::draw (vtable 0x8097BCDC + 0x2C) */
static void sqt_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808A82E0: daSlowQuickTag_c::dtor (vtable 0x8097BCDC + 0x48) */
static void sqt_dtor(GM_CTX) {
    I2_FN(0x808A82E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808A830Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A831Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A8340: the profile's build (AC_LIGHT_WATER): new daLightWater_c, its constructor inlined (the vtable 0x8097BDE8) */
static void lw_build(GM_CTX) {
    I2_FN(0x808A8340u);
    gptr sp = gm_frame_sp;
    R(3) = 1216;
    BL(0x808A8360u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A8370u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = LW_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x808A8384u, hle_fn_8016A740);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x808A8394u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1084;
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1072, R(31));
        gm_set_u32(R(29) + 1076, R(30));
        gm_set_u32(R(29) + 1080, R(30));
        BL(0x808A83B0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1072, R(3));
        R(3) = R(29) + 1128;
        gm_set_u32(R(29) + 1112, R(30));
        gm_set_u32(R(29) + 1116, R(31));
        gm_set_u32(R(29) + 1120, R(30));
        gm_set_u32(R(29) + 1124, R(30));
        BL(0x808A83D4u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1116, R(3));
        R(3) = R(29) + 1160;
        gm_set_u32(R(29) + 1156, R(30));
        BL(0x808A83ECu, hle_fn_8016A740);
        R(3) = 0x80940000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(29) + 1188, R(4));
        LFS(0, F_0_B338);
        STFS(R(29) + 1204, 0);
        gm_set_u32(R(29) + 1208, R(30));
        gm_set_u32(R(29) + 1212, R(30));
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808A8430: daLightWater_c::create (vtable 0x8097BDE8 + 0x8) */
static void lw_create(GM_CTX) {
    I2_FN(0x808A8430u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808A8448u, hle_fn_2_13AF00);
    R(12) = gm_u32(R(31) + 1188);
    R(3) = R(31) + 1188;
    R(4) = R(31) + 1160;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A8464u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(1, F_0_B338);
    LFS(0, F_8_B33C);
    R(3) = R(31) + 916;
    STFS(R(31) + 208, 1);
    R(4) = LW_SID_WAIT;
    STFS(R(31) + 212, 0);
    STFS(R(31) + 216, 1);
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A849Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A84C0: daLightWater_c::execute (vtable 0x8097BDE8 + 0x20) */
static void lw_execute(GM_CTX) {
    I2_FN(0x808A84C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A84E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808A84F0u, hle_fn_2_13B090);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808A84FCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A8520: daLightWater_c::preDraw (vtable 0x8097BDE8 + 0x30) */
static void lw_preDraw(GM_CTX) {
    I2_FN(0x808A8520u);
    NV_R(31, R(3));
    BL(0x808A8538u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x808A8550u, hle_fn_2_13AE00);
        R(3) = 1;
    }
}

/* 0x808A8570: daLightWater_c::draw (vtable 0x8097BDE8 + 0x2C) */
static void lw_draw(GM_CTX) {
    I2_FN(0x808A8570u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A858Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808A85A0: daLightWater_c::doDelete (vtable 0x8097BDE8 + 0x14) */
static void lw_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808A85B0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1188 (by use) */
static void lw_calcModel_85b0(GM_CTX) {
    I2_FN(0x808A85B0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 28, 0);
    LFS(0, F_8_B33C);
    STFS(sp + 32, 2);
    FS(0, F(2) + F(0));
    STFS(sp + 36, 1);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    STFS(sp + 32, 0);
    BL(0x808A8614u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808A8628u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808A863Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808A8650u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808A8664u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808A8670u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808A867Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808A8688u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1188);
    R(3) = R(31) + 1188;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A869Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808A86B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls fn_8016A7F0, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1008 (by use) */
static void lw_createModel_86b0(GM_CTX) {
    I2_FN(0x808A86B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(28, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A86F0u, hle_fn_8016A7F0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = LW_DATA_BDC0;
    R(4) = R(31) - 16936;
    R(3) = R(3) + 4;
    BL(0x808A8710u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1004, R(3));
    R(3) = R(28) + 1004;
    R(4) = R(31) - 16936;
    BL(0x808A8720u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 24;
    R(5) = R(28) + 976;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A8744u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1008;
    BL(0x808A874Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1004;
    R(4) = R(31) - 16936;
    BL(0x808A8758u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1116;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(29));
    R(6) = R(28) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x808A877Cu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 1008);
    R(3) = R(28) + 1008;
    R(4) = R(28) + 1116;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A8794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1116;
    R(4) = 0;
    R(5) = 0;
    BL(0x808A87A4u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    NV_R(30, 0x80940000u);
    R(3) = R(28) + 1116;
    LFS(1, F_1_B340);
    R(4) = 0;
    BL(0x808A87B8u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + 1004;
    R(4) = R(31) - 16936;
    BL(0x808A87C4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1072;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x808A87ECu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1072;
    R(4) = R(28) + 1008;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x808A8808u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(30) - 19648);
    R(3) = R(28) + 1008;
    R(4) = R(28) + 1072;
    BL(0x808A8818u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 976;
    BL(0x808A8820u, hle_fn_8016A8E0);
}

/* 0x808A8840: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void lw_a8840(GM_CTX) {
    I2_FN(0x808A8840u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(0, F_8_B33C);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_Z);
    FS(1, F(1) + F(0));
    LFS(3, R(3) + AC_POS_X);
    LFS(0, F_266);
    STFS(R(3) + 1192, 3);
    STFS(R(3) + 1196, 1);
    STFS(R(3) + 1200, 2);
    STFS(R(3) + 1204, 0);
    { uint32_t ea_ = R(3) + 1188; R(12) = ld32(base, ea_); R(3) = ea_; }
    STFS(sp + 8, 3);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 16, 2);
    STFS(sp + 12, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A8898u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808A88B0: daLightWater_c::initializeState_Wait (its StateID's, sinit) */
static void lw_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808A88C0: daLightWater_c::finalizeState_Wait (its StateID's, sinit) */
static void lw_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808A88D0: daLightWater_c::executeState_Wait (its StateID's, sinit) */
static void lw_executeState_Wait(GM_CTX) {
    I2_FN(0x808A88D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1072);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1072;
    { ctx->lr = 0x808A88F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1116);
    R(3) = R(31) + 1116;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A890Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808A8920: daLightWater_c::dtor (vtable 0x8097BDE8 + 0x48) */
static void lw_dtor(GM_CTX) {
    I2_FN(0x808A8920u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1160;
        BL(0x808A8950u, hle_fn_8016A780);
        R(3) = R(30) + 1116;
        R(4) = -1;
        BL(0x808A895Cu, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1072;
        R(4) = -1;
        BL(0x808A8968u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808A8974u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808A8980u, hle_fn_8016A780);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808A898Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A899Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A89C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lw_sinit(GM_CTX) {
    I2_FN(0x808A89C0u);
    gptr sp = gm_frame_sp;
    R(7) = LW_PROFILE;
    R(3) = R(7) + 300;
    R(6) = R(7) + 312;
    R(5) = R(7) + 324;
    R(4) = R(7) + 336;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 300));
    R(10) = gm_u32(R(7) + 312);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 3888;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 324);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x808A8A44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 3888;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, LW_DATA_BF20);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808A8AD0;
    R(9) = gm_u32(sp + 24);
    R(5) = LW_BSS_F0C0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 3888, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808A8AB0u, __register_global_object_8076D820);
}

/* 0x808A8C50: the profile's build (SPANA): new daSpana_c, its constructor inlined (the vtable 0x8097BF90) */
static void sp_build(GM_CTX) {
    I2_FN(0x808A8C50u);
    R(3) = 1128;
    BL(0x808A8C6Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A8C7Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = D_803017D0;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808A8C90u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1028;
        gm_set_u32(R(30) + 1012, R(31));
        R(4) = SP_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        gm_set_u32(R(30) + 1024, R(31));
        BL(0x808A8CB4u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1076, R(31));
        gm_set_u32(R(30) + 1092, R(31));
    }
    R(3) = R(30);
}

/* 0x808A8CE0: daSpana_c::create (vtable 0x8097BF90 + 0x8) */
static void sp_create(GM_CTX) {
    I2_FN(0x808A8CE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 320);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A8D04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 328);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A8D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A8D30: not read further (by use): calls ActivePhysics_InitWithStruct; fields + 4, + 260, + 840, + 916, + 1068 */
static void sp_a8d30(GM_CTX) {
    I2_FN(0x808A8D30u);
    NV_R(31, R(3));
    NV_R(30, SP_RO_B348);
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(30) + 44);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    gm_set_u32(R(3) + 1108, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = -8192;
        st16(base, (R(3) + 260), R(0));
    } else {
        R(0) = 8192;
        st16(base, (R(3) + 260), R(0));
    }
    R(5) = R(30) + 0;
    R(8) = 0;
    LFS(3, R(30) + 0);
    R(4) = 0x90000u;
    R(6) = R(4) - 32256;
    LFS(2, R(5) + 4);
    LFS(1, R(5) + 8);
    R(9) = 3;
    LFS(0, R(5) + 12);
    R(7) = 79;
    R(0) = gm_u32(R(5) + 32);
    R(4) = R(31);
    STFS(R(3) + 1040, 3);
    R(5) = R(3) + 1040;
    STFS(R(3) + 1044, 2);
    STFS(R(3) + 1048, 1);
    STFS(R(3) + 1052, 0);
    gm_set_u8(R(3) + 1056, (uint8_t)R(9));
    gm_set_u8(R(3) + 1057, (uint8_t)R(8));
    gm_set_u32(R(3) + 1060, R(7));
    gm_set_u32(R(3) + 1064, R(6));
    st16(base, (R(3) + 1068), R(8));
    gm_set_u32(R(3) + 1072, R(0));
    R(3) = R(3) + 328;
    BL(0x808A8DECu, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(4) = 1;
    LFS(0, R(30) + 48);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 877, (uint8_t)R(4));
    STFS(R(31) + 800, 0);
    STFS(R(31) + 804, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(31) + 840);
        gm_set_u32(R(31) + 1076, R(4));
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u32(R(31) + 1108, R(0));
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = SP_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808A8E40u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808A8E60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BD0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void sp_createModel_8e60(GM_CTX) {
    I2_FN(0x808A8E60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, SP_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A8E9Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x808A8EB4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1024, R(3));
    R(3) = R(30) + 1024;
    R(4) = R(31) + 48;
    BL(0x808A8EC4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1028;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A8EE4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1028;
    BL(0x808A8EECu, hle_sub_80064BD0);
    R(3) = R(30) + 976;
    BL(0x808A8EF4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808A8F10: daSpana_c::draw (vtable 0x8097BF90 + 0x2C) */
static void sp_draw(GM_CTX) {
    I2_FN(0x808A8F10u);
    { uint32_t ea_ = R(3) + 1028; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A8F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808A8F40: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void sp_calcModel_8f40(GM_CTX) {
    I2_FN(0x808A8F40u);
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
    BL(0x808A8F94u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808A8FA8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808A8FBCu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808A8FD0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808A8FE4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1028;
    R(4) = R(31) + 124;
    BL(0x808A8FF0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1028;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808A8FFCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1028;
    R(4) = 0;
    BL(0x808A9008u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808A9020: daSpana_c::execute (vtable 0x8097BF90 + 0x20) */
static void sp_execute(GM_CTX) {
    I2_FN(0x808A9020u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A9048u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808A9054u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A9070: daSpana_c::finalUpdate (vtable 0x8097BF90 + 0x5C) */
static void sp_finalUpdate(GM_CTX) {
    hle_fn_2_13B790(ctx, base); return;
}

/* 0x808A9080: not read further (by use): calls fn_80068BC0; fields + 840 */
static void sp_a9080(GM_CTX) {
    I2_FN(0x808A9080u);
    R(7) = SP_RO_B348;
    LFS(0, R(7) + 80);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(1, R(7) + 92);
    LFS(2, R(4) + 232);
    R(4) = R(7) + 56;
    R(5) = gm_u8(R(3) + 840);
    FS(2, F(0) * F(2));
    LFS(5, R(7) + 84);
    R(6) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    LFS(4, R(7) + 48);
    LFS(0, R(4) + R(6));
    R(5) = R(7) + 64;
    FS(6, F(2) + F(0));
    LFS(3, R(7) + 88);
    LFS(2, R(5) + R(6));
    R(4) = 0x80430000u;
    LFS(0, R(7) + 96);
    STFS(R(3) + AC_SPEED_X, 6);
    STFS(R(3) + AC_SPEED_Y, 5);
    STFS(R(3) + AC_SPEED_Z, 4);
    gm_set_u32(R(3) + 1004, R(0));
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_SPEED_MAX_X, 2);
    STFS(R(3) + AC_MAX_FALL_SPEED, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 1);
    STFS(R(3) + AC_ACCEL_F, 0);
    R(3) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    BL(0x808A910Cu, hle_fn_80068BC0);
    STFS(R(31) + AC_POS_Z, 1);
}

/* 0x808A9130: not read further (by use): no calls; fields + 1016, + 1018, + 1020 */
static void sp_a9130(GM_CTX) {
    R(6) = 0x80940000u;
    LFS(5, R(4) + 0);
    LFS(1, F_0_B378);
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    LFS(4, R(4) + 4);
    cr_fcmp(ctx, 0, F(5), F(1));
    LFS(3, R(4) + 8);
    LFS(2, F_M4_5);
    LFS(0, F_M0_1875);
    STFS(R(3) + AC_SPEED_X, 5);
    STFS(R(3) + AC_SPEED_Y, 4);
    STFS(R(3) + AC_SPEED_Z, 3);
    STFS(R(3) + AC_SPEED_MAX_X, 5);
    STFS(R(3) + AC_SPEED_MAX_Y, 2);
    STFS(R(3) + 252, 1);
    STFS(R(3) + AC_ACCEL_Y, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(0) = (uint32_t)-(int32_t)R(5);
        st16(base, (R(3) + 1016), R(4));
        st16(base, (R(3) + 1018), R(4));
        st16(base, (R(3) + 1020), R(0));
        return;
    }
    R(0) = 0;
    st16(base, (R(3) + 1016), R(0));
    st16(base, (R(3) + 1018), R(0));
    st16(base, (R(3) + 1020), R(5));
}

/* 0x808A91B0: daSpana_c::initializeState_Wait (its StateID's, sinit) */
static void sp_initializeState_Wait(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_0_B378);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808A91D0: daSpana_c::finalizeState_Wait (its StateID's, sinit) */
static void sp_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808A91E0: daSpana_c::executeState_Wait (its StateID's, sinit) */
static void sp_executeState_Wait(GM_CTX) {
    I2_FN(0x808A91E0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 28) & 0x1u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = gm_u32(R(3) + 1092);
        BL(0x808A920Cu, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 912);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(31) + 1076);
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = SP_SID_MOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x808A9254u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
        R(3) = R(31);
        BL(0x808A9228u, hle_Delete__7fBase_cFv);
        return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = SP_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A9270u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808A9290: daSpana_c::initializeState_Move (its StateID's, sinit) */
static void sp_initializeState_Move(GM_CTX) {
    I2_FN(0x808A9290u);
    R(4) = 0x80430000u;
    NV_R(31, SP_RO_B348);
    NV_R(30, R(3));
    R(3) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    BL(0x808A92BCu, hle_fn_80068BC0);
    R(0) = gm_u32(R(30) + 1108);
    F(0) = frsp(F(1));
    LFS(3, R(30) + AC_POS_X);
    LFS(2, R(30) + AC_POS_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + 1096, 3);
    STFS(R(30) + 1100, 2);
    STFS(R(30) + 1104, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 100);
        STFS(R(30) + AC_SPEED_X, 0);
    } else {
        LFS(0, R(31) + 104);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    LFS(1, R(31) + 80);
    R(0) = 0;
    LFS(0, R(31) + 108);
    R(3) = 0x80430000u;
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u8(R(30) + 1112, (uint8_t)R(0));
    R(3) = gm_u32(R(3) - 25088);
    LFS(0, R(3) + 60);
    STFS(R(30) + 1116, 0);
}

/* 0x808A9340: daSpana_c::finalizeState_Move (its StateID's, sinit) */
static void sp_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808A9350: daSpana_c::executeState_Move (its StateID's, sinit) */
static void sp_executeState_Move(GM_CTX) {
    I2_FN(0x808A9350u);
    gptr sp = gm_frame_sp;
    NV_R(31, SP_RO_B348);
    NV_R(28, R(3));
    BL(0x808A937Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(28) + 0));
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(3) = sp + 8;
    R(4) = R(28) + AC_POS_X;
    BL(0x808A9394u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 546;
    R(7) = 0;
    BL(0x808A93ACu, fn_80198660);
    R(0) = gm_u8(R(28) + 1112);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_20 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 1108);
        if (CMPS(R(0), 0) == 0) {
            LFS(2, R(28) + AC_POS_X);
            LFS(1, R(28) + 1096);
            LFS(0, R(31) + 112);
            FS(1, F(2) - F(1));
            if (wm_fge(GM_PASS, 1, 0)) {
                R(0) = 1;
                gm_set_u8(R(28) + 1112, (uint8_t)R(0));
                R(3) = R(28) + 328;
                BL(0x808A93F0u, hle_ActivePhysics_AddToList);
                skip_20 = 1;
            }
        }
        if (!skip_20) {
            if (CMPS(R(0), 0) != 0) {
                LFS(2, R(28) + 1096);
                LFS(1, R(28) + AC_POS_X);
                LFS(0, R(31) + 112);
                FS(1, F(2) - F(1));
                if (wm_fge(GM_PASS, 1, 0)) {
                    R(0) = 1;
                    gm_set_u8(R(28) + 1112, (uint8_t)R(0));
                    R(3) = R(28) + 328;
                    BL(0x808A9428u, hle_ActivePhysics_AddToList);
                }
            }
        }
    }
    LFS(3, R(28) + 1116);
    R(3) = 0x80430000u;
    STFS(R(28) + 1120, 3);
    LFS(2, R(28) + AC_POS_Y);
    R(3) = gm_u32(R(3) - 25088);
    LFS(1, R(31) + 116);
    LFS(4, R(3) + 60);
    LFS(0, R(28) + 1100);
    FS(3, F(4) - F(3));
    STFS(R(28) + 1116, 4);
    FS(0, F(1) + F(0));
    FS(1, F(2) + F(3));
    STFS(R(28) + AC_POS_Y, 1);
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(0, R(31) + 48);
        STFS(R(28) + AC_SPEED_Y, 0);
    }
    LFS(1, R(28) + AC_POS_Z);
    LFS(0, R(31) + 120);
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(28) + AC_POS_Z, 0);
    }
    R(0) = gm_u32(R(28) + 1108);
    if (CMPS(R(0), 0) == 0) {
        R(3) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
        R(0) = R(3) - 2048;
        st16(base, (R(28) + AC_ANGLE_Z), R(0));
    } else {
        R(3) = (int16_t)ld16(base, (R(28) + AC_ANGLE_Z));
        R(0) = R(3) + 2048;
        st16(base, (R(28) + AC_ANGLE_Z), R(0));
    }
}

/* 0x808A94D0: not read further (by use): calls cvtSndObjctPos__6dAudioFRC7mVec3_c, fn_80198660; fields + 0 */
static void sp_a94d0(GM_CTX) {
    I2_FN(0x808A94D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = R(3);
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(5) + 172;
    BL(0x808A9500u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 546;
    R(7) = 0;
    BL(0x808A9518u, fn_80198660);
}

/* 0x808A9530: not read further (by use): no calls; fields + 232, + 260 */
static void sp_a9530(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + AC_SPEED_X);
    LFS(0, F_0_B378);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(4) = (int16_t)ld16(base, (R(3) + 260));
        R(0) = R(4) - 3072;
        st16(base, (R(3) + 260), R(0));
        return;
    }
    R(4) = (int16_t)ld16(base, (R(3) + 260));
    R(0) = R(4) + 3072;
    st16(base, (R(3) + 260), R(0));
}

/* 0x808A9570: daSpana_c::dtor (vtable 0x8097BF90 + 0x48) */
static void sp_dtor(GM_CTX) {
    I2_FN(0x808A9570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1028;
        BL(0x808A95A0u, hle_fn_8016A340);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 976;
            R(4) = -1;
            BL(0x808A95B4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808A95C0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A95D0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A95F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sp_sinit(GM_CTX) {
    I2_FN(0x808A95F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, SP_PROFILE);
    R(3) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 432));
    R(6) = R(29) + 444;
    R(5) = R(29) + 456;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, SP_BSS_F100);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 504;
    R(10) = gm_u32(R(29) + 444);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 456);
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
    BL(0x808A9674u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, SP_DATA_C180);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x808B0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 26704;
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
    BL(0x808A96DCu, __register_global_object_8076D820);
    R(3) = R(29) + 468;
    R(6) = R(29) + 480;
    R(5) = R(29) + 492;
    NV_R(27, gm_u32(R(29) + 468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 528;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 480);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 492);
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
    BL(0x808A973Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 26704;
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
    BL(0x808A9798u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x808A9930: the profile's build (SPIN_WIRE): new daSpinWire_c, its constructor inlined (the vtable 0x8097C200) */
static void spw_build(GM_CTX) {
    I2_FN(0x808A9930u);
    R(3) = 1040;
    BL(0x808A9948u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A9958u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 992;
        R(4) = SPW_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A996Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1020, R(0));
        R(3) = R(31) + 1024;
        BL(0x808A997Cu, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x808A99A0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void spw_createModel_99a0(GM_CTX) {
    I2_FN(0x808A99A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 992;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A99D4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = SPW_DATA_C1C8;
    R(4) = R(31) - 15896;
    R(3) = R(3) + 4;
    BL(0x808A99F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1020, R(3));
    R(3) = R(30) + 1020;
    R(4) = R(31) - 15896;
    BL(0x808A9A04u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1024;
    R(4) = sp + 8;
    R(5) = R(30) + 992;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A9A24u, hle_fn_8016A3A0);
    R(3) = R(30) + 1024;
    BL(0x808A9A2Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 992;
    BL(0x808A9A34u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808A9A50: not read further (by use): no calls */
static void spw_a9a50(GM_CTX) {
    R(4) = SPW_RO_B3C8;
    LFS(0, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 8);
    STFS(R(3) + 800, 0);
    STFS(R(3) + 804, 0);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 2);
}

/* 0x808A9A80: daSpinWire_c::draw (vtable 0x8097C200 + 0x2C) */
static void spw_draw(GM_CTX) {
    I2_FN(0x808A9A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x808A9AA8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1024;
    R(4) = R(31) + 124;
    BL(0x808A9AB4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1024;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808A9AC0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1024);
    R(3) = R(31) + 1024;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A9AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A9AF0: not read further (by use): calls spw_createModel_99a0, spw_a9a50 */
static void spw_a9af0(GM_CTX) {
    I2_FN(0x808A9AF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_M256);
    NV_R(31, R(3));
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x808A9B14u, hle_fn_2_13C1F0);
    R(3) = R(31);
    BL(0x808A9B1Cu, hle_fn_2_13C2A0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A9B40: daSpinWire_c::dtor (vtable 0x8097C200 + 0x48) */
static void spw_dtor(GM_CTX) {
    I2_FN(0x808A9B40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1024;
        BL(0x808A9B70u, hle_fn_8016A340);
        R(3) = R(30) + 992;
        R(4) = -1;
        BL(0x808A9B7Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x808A9B90u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A9BA0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808A9BC0: the profile's build (AC_STAND): new daStand_c, its constructor inlined (the vtable 0x8097C330) */
static void sta_build(GM_CTX) {
    I2_FN(0x808A9BC0u);
    R(3) = 1304;
    BL(0x808A9BD8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808A9BE8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = STA_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808A9BFCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808A9C0Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        BL(0x808A9C14u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808A9C30: daStand_c::create (vtable 0x8097C330 + 0x8) */
static void sta_create(GM_CTX) {
    I2_FN(0x808A9C30u);
    gptr sp = gm_frame_sp;
    NV_R(31, STA_RO_B3E8);
    NV_R(30, R(3));
    LFS(0, R(31) + 8);
    LFS(1, R(31) + 4);
    STFS(R(3) + AC_POS_Z, 1);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    BL(0x808A9C6Cu, hle_fn_2_13C6F0);
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(31) + 12);
    R(4) = R(30);
    LFS(0, R(31) + 8);
    R(3) = R(30) + 1072;
    FS(1, F(2) + F(1));
    R(5) = STA_BSS_F1C0;
    R(8) = sp + 8;
    R(6) = 3;
    STFS(R(30) + AC_POS_X, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(7) = gm_u8(R(30) + 911);
    BL(0x808A9CACu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 3;
    gm_set_u8(R(30) + 1293, (uint8_t)R(0));
    R(3) = R(30) + 1072;
    BL(0x808A9CBCu, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = STA_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x808A9CD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808A9D00: daStand_c::execute (vtable 0x8097C330 + 0x20) */
static void sta_execute(GM_CTX) {
    I2_FN(0x808A9D00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808A9D28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1072;
    BL(0x808A9D30u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x808A9D38u, hle_fn_2_13C610);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808A9D44u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808A9D60: daStand_c::draw (vtable 0x8097C330 + 0x2C) */
static void sta_draw(GM_CTX) {
    I2_FN(0x808A9D60u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808A9D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808A9D90: daStand_c::doDelete (vtable 0x8097C330 + 0x14) */
static void sta_doDelete(GM_CTX) {
    I2_FN(0x808A9D90u);
    R(3) = R(3) + 1072;
    BL(0x808A9DA4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808A9DC0: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void sta_calcModel_9dc0(GM_CTX) {
    I2_FN(0x808A9DC0u);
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
    BL(0x808A9E14u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x808A9E28u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808A9E3Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808A9E50u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808A9E64u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808A9E70u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808A9E7Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808A9E88u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808A9EA0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void sta_createModel_9ea0(GM_CTX) {
    I2_FN(0x808A9EA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, STA_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808A9EDCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x808A9EF4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 48;
    BL(0x808A9F04u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808A9F24u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x808A9F2Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x808A9F34u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808A9F50: daStand_c::initializeState_Wait (its StateID's, sinit) */
static void sta_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x808A9F60: daStand_c::finalizeState_Wait (its StateID's, sinit) */
static void sta_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808A9F70: daStand_c::executeState_Wait (its StateID's, sinit) */
static void sta_executeState_Wait(GM_CTX) {
    return;
}

/* 0x808A9F80: daStand_c::dtor (vtable 0x8097C330 + 0x48) */
static void sta_dtor(GM_CTX) {
    I2_FN(0x808A9F80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x808A9FB0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x808A9FBCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x808A9FC8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808A9FD4u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808A9FE4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808AA000: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sta_sinit(GM_CTX) {
    I2_FN(0x808AA000u);
    gptr sp = gm_frame_sp;
    R(7) = STA_PROFILE;
    R(3) = R(7) + 288;
    R(6) = R(7) + 300;
    R(5) = R(7) + 312;
    R(4) = R(7) + 328;
    NV_R(31, STA_RO_B3E8);
    NV_R(30, STA_BSS_F180);
    NV_R(28, gm_u32(R(7) + 288));
    R(10) = gm_u32(R(7) + 300);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(30) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 312);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 24, R(28));
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(0));
    BL(0x808AA094u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(30) + 16;
    NV_R(29, gm_u32(sp + 48));
    NV_R(28, STA_DATA_C450);
    R(12) = gm_u32(sp + 52);
    R(11) = gm_u32(sp + 56);
    R(4) = D_808AA150;
    R(10) = gm_u32(sp + 36);
    R(5) = R(30) + 0;
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(7) = gm_u32(sp + 24);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(30) + 16, R(28));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808AA0FCu, __register_global_object_8076D820);
    LFS(3, R(31) + 16);
    R(3) = R(30) + 64;
    LFS(2, R(31) + 20);
    LFS(1, R(31) + 12);
    LFS(0, R(31) + 24);
    STFS(R(30) + 64, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    NV_R(31, gm_u32(sp + 76));
    NV_R(30, gm_u32(sp + 72));
    NV_R(29, gm_u32(sp + 68));
    NV_R(28, gm_u32(sp + 64));
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x808AA2D0: the profile's build (AC_STRONGBOX): new daStrongBox_c, its constructor inlined (the vtable 0x8097C668) */
static void str_build(GM_CTX) {
    I2_FN(0x808AA2D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 2312;
    BL(0x808AA2ECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808AA2FCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = STR_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x808AA310u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(29) + 1004;
        BL(0x808AA318u, hle_fn_8016A740);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1032, R(30));
        R(3) = R(29) + 1040;
        gm_set_u32(R(29) + 1036, R(30));
        BL(0x808AA32Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1104;
        BL(0x808AA334u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1168);
        R(3) = R(28);
        BL(0x808AA340u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(27, R(29) + 1224);
        NV_R(31, STR_DATA_1528);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        BL(0x808AA358u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(27) + 0, R(31));
        R(4) = D_803295D8;
        R(3) = R(29) + 1296;
        gm_set_u32(R(29) + 1280, R(30));
        gm_set_u32(R(29) + 1284, R(4));
        gm_set_u32(R(29) + 1288, R(30));
        gm_set_u32(R(29) + 1292, R(30));
        BL(0x808AA37Cu, hle___ct__12mAllocator_cFv);
        NV_R(28, R(29) + 1328);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1284, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1324, R(30));
        BL(0x808AA398u, hle___ct__Q23EGG6EffectFv);
        NV_R(27, R(29) + 1624);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x808AA3C8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(28, R(29) + 1920);
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x808AA3F0u, hle___ct__Q23EGG6EffectFv);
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

/* 0x808AA430: daStrongBox_c::create (vtable 0x8097C668 + 0x8) */
static void str_create(GM_CTX) {
    I2_FN(0x808AA430u);
    NV_R(31, STR_BSS_F1E0);
    NV_R(30, R(3));
    NV_R(29, STR_RO_B408);
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(7), 4) & 0xFu;
    CR0(ctx, R(0));
    R(4) = rotl32(R(7), 16) & 0xFu;
    R(0) = R(4) + 3;
    R(6) = rotl32(R(7), 24) & 0xFu;
    R(5) = rotl32(R(7), 20) & 0x1u;
    gm_set_u32(R(3) + 2272, R(6));
    R(4) = R(7) & 0xFu;
    gm_set_u32(R(3) + 2276, R(5));
    gm_set_u32(R(3) + 2280, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 144);
        STFS(R(3) + 2264, 0);
    }
    R(0) = gm_u32(R(3) + 2272);
    if (CMPS(R(0), 1) == 0) {
        LFS(0, R(29) + 148);
        STFS(R(3) + 180, 0);
    }
    if (CMPS(R(4), 15) == 0) {
        R(3) = 7;
        BL(0x808AA4B4u, rndInt__8dGameComFUl_800B2EE0);
        gm_set_u32(R(30) + 2268, R(3));
    } else {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(29) + 80;
        R(0) = gm_u32(R(4) + R(0));
        gm_set_u32(R(3) + 2268, R(0));
    }
    R(0) = gm_u32(R(30) + 2272);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(30) + 2268);
        R(3) = R(30);
        R(4) = R(0) & 0xFFFFu;
        BL(0x808AA4E8u, hle_fn_2_13D3B0);
    }
    R(3) = R(30);
    BL(0x808AA4F0u, hle_fn_2_13D220);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(29) + 44;
    BL(0x808AA500u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(29) + 32;
    R(6) = 0;
    R(7) = 0;
    BL(0x808AA518u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(3, R(29) + 152);
    R(6) = 0;
    LFS(0, R(29) + 164);
    R(5) = -8192;
    LFS(2, R(29) + 156);
    R(4) = -1;
    LFS(1, R(29) + 160);
    R(0) = gm_u32(R(30) + 2272);
    R(3) = D_80429D18;
    STFS(R(30) + AC_SPEED_MAX_X, 3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(30) + AC_SPEED_MAX_Y, 2);
    STFS(R(30) + 252, 3);
    STFS(R(30) + AC_ACCEL_Y, 1);
    st16(base, (R(30) + AC_ANGLE_X), R(6));
    st16(base, (R(30) + AC_ANGLE_Y), R(5));
    st16(base, (R(30) + AC_ANGLE_Z), R(6));
    st16(base, (R(30) + 2252), R(6));
    st16(base, (R(30) + 2254), R(6));
    st16(base, (R(30) + 2256), R(6));
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    gm_set_u8(R(30) + 2306, (uint8_t)R(6));
    gm_set_u8(R(30) + 2309, (uint8_t)R(6));
    gm_set_u8(R(30) + 2303, (uint8_t)R(4));
    R(0) = gm_u8(R(3) + 1);
    gm_set_u8(R(30) + 2307, (uint8_t)R(0));
    gm_set_u8(R(30) + 2305, (uint8_t)R(6));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 80;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808AA5B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(5) = gm_u32(SWITCHFLAGMNG_P);
        R(3) = R(4) - 25312;
        R(0) = gm_u32(D_80429D20);
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(3) = gm_u32(R(3) + 4);
        R(0) = R(4) & R(0);
        R(3) = R(5) & R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 16;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808AA610u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    R(0) = 1;
    gm_set_u8(R(30) + 2306, (uint8_t)R(0));
    R(3) = R(30) + 916;
    R(4) = R(31) + 144;
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AA638u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808AA660: daStrongBox_c::execute (vtable 0x8097C668 + 0x20) */
static void str_execute(GM_CTX) {
    I2_FN(0x808AA660u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808AA688u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x808AA694u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808AA6B0: daStrongBox_c::draw (vtable 0x8097C668 + 0x2C) */
static void str_draw(GM_CTX) {
    I2_FN(0x808AA6B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2308);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    LFS(4, R(3) + 176);
    LFS(0, R(3) + 2264);
    LFS(3, R(3) + 180);
    LFS(1, R(3) + 172);
    FS(2, F(4) - F(0));
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 52, 1);
    STFS(sp + 56, 4);
    STFS(sp + 60, 3);
    st16(base, sp + 32, R(5));
    st16(base, sp + 34, R(4));
    st16(base, sp + 36, R(0));
    BL(0x808AA718u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 32);
    R(3) = R(31) + 124;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x808AA72Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 34);
    R(3) = R(31) + 124;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x808AA740u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 36);
    R(3) = R(31) + 124;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x808AA754u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1040;
    R(4) = R(31) + 124;
    BL(0x808AA760u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1040;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808AA76Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1040;
    R(4) = 0;
    BL(0x808AA778u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1040;
    R(5) = sp + 112;
    R(4) = 0;
    BL(0x808AA788u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 156);
    R(3) = R(31) + 1040;
    LFS(1, sp + 140);
    LFS(0, sp + 124);
    STFS(R(31) + 2240, 0);
    STFS(R(31) + 2244, 1);
    STFS(R(31) + 2248, 2);
    R(12) = gm_u32(R(31) + 1040);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AA7B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 2305);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(31) + 2268);
    LFS(2, R(31) + 2216);
    LFS(1, R(31) + 2220);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    LFS(0, R(31) + 2224);
    R(4) = (int16_t)ld16(base, (R(31) + 2252));
    R(3) = (int16_t)ld16(base, (R(31) + 2254));
    R(0) = (int16_t)ld16(base, (R(31) + 2256));
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    st16(base, sp + 32, R(4));
    st16(base, sp + 34, R(3));
    st16(base, sp + 36, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(0, F_0_5_B4B0);
        STFS(sp + 40, 0);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
    } else {
        R(3) = 0x80940000u;
        LFS(0, F_1_B4AC);
        STFS(sp + 40, 0);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
    }
    LFS(3, sp + 60);
    R(3) = sp + 64;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x808AA844u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 32);
    R(3) = sp + 64;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808AA858u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 34);
    R(3) = sp + 64;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808AA86Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 36);
    R(3) = sp + 64;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808AA880u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1104;
    R(4) = sp + 64;
    BL(0x808AA88Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1104;
    R(4) = sp + 40;
    BL(0x808AA898u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1104;
    R(4) = 0;
    BL(0x808AA8A4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1104);
    R(3) = R(31) + 1104;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AA8B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808AA8D0: daStrongBox_c::doDelete (vtable 0x8097C668 + 0x14) */
static void str_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808AA8E0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, isFoot__5dBc_cFv (by use) */
static void str_playSound_a8e0(GM_CTX) {
    I2_FN(0x808AA8E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, gm_u32(R(4) + 4));
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            R(0) = gm_u8(R(4) + 45);
            if (CMPU(R(0), 0x1u) == 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(30) + 172;
                BL(0x808AA970u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 16;
                R(4) = 614;
                R(6) = 0;
                BL(0x808AA984u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                return;
            }
            if (CMPU(R(0), 0x2u) == 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(30) + 172;
                BL(0x808AA9A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 617;
                R(6) = 0;
                BL(0x808AA9B8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
            return;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    NV_R(31, gm_u32(R(3) + 4));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(30) + 492;
    BL(0x808AA920u, isFoot__5dBc_cFv_80070CB0);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 2309, (uint8_t)R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AA944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(31) + 2303, (uint8_t)R(0));
}

/* 0x808AA9D0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1208, + 2272 (by use) */
static void str_createModel_a9d0(GM_CTX) {
    I2_FN(0x808AA9D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, STR_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808AAA10u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x808AAA28u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1032, R(3));
    R(3) = R(29) + 1032;
    R(4) = R(31) + 36;
    BL(0x808AAA38u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1040;
    R(4) = sp + 24;
    R(5) = R(29) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808AAA5Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1040;
    BL(0x808AAA64u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(R(29) + 2272);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(29) + 1032;
        R(4) = R(31) + 52;
        BL(0x808AAA7Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(31, R(3));
        R(3) = R(29) + 1168;
        R(4) = sp + 20;
        gm_set_u32(sp + 20, R(30));
        R(5) = sp + 16;
        R(6) = R(29) + 976;
        R(7) = 0;
        BL(0x808AAAA0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 32, R(31));
        R(3) = R(29) + 1168;
        R(4) = R(29) + 1040;
        R(5) = sp + 32;
        R(6) = 1;
        BL(0x808AAAB8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80940000u;
        R(3) = R(29) + 1040;
        LFS(1, F_1_B4AC);
        R(4) = R(29) + 1168;
        BL(0x808AAACCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(29) + 1208);
        R(3) = R(29) + 1168;
        BL(0x808AAAD8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    } else {
        R(3) = R(29) + 1032;
        R(4) = R(31) + 60;
        BL(0x808AAAE8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(3) = R(29) + 1168;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(30));
        R(5) = sp + 8;
        R(6) = R(29) + 976;
        R(7) = 0;
        BL(0x808AAB0Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 28, R(31));
        R(3) = R(29) + 1168;
        R(4) = R(29) + 1040;
        R(5) = sp + 28;
        R(6) = 1;
        BL(0x808AAB24u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80940000u;
        R(3) = R(29) + 1040;
        LFS(1, F_1_B4AC);
        R(4) = R(29) + 1168;
        BL(0x808AAB38u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    }
    R(3) = R(29) + 976;
    BL(0x808AAB40u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808AAB60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls fn_8016A7F0, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, oneSetupType__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1104, + 1280 (by use) */
static void str_createModel_ab60(GM_CTX) {
    I2_FN(0x808AAB60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    cr_cmp_u(ctx, 0, R(4), 0x7u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, STR_PROFILE);
    NV_R(29, STR_RO_B408);
    if (!CR_BIT(ctx, 0)) {
        R(11) = sp + 64;
        return;
    }
    R(4) = 0x80370000u;
    R(6) = 0;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    R(7) = 32;
    R(8) = 0;
    R(3) = R(3) + 1004;
    BL(0x808AABB4u, hle_fn_8016A7F0);
    R(5) = 0x80430000u;
    NV_R(30, rotl32(R(27), 2) & 0x3FFFCu);
    R(4) = R(28) + 140;
    R(3) = R(28) + 300;
    R(6) = gm_u32(D_8042A038);
    R(5) = gm_u32(R(3) + R(30));
    R(4) = gm_u32(R(4) + R(30));
    R(3) = R(6) + 4;
    BL(0x808AABD8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(26) + 1036, R(3));
    R(4) = R(28) + 348;
    R(3) = R(26) + 1036;
    R(4) = gm_u32(R(4) + R(30));
    BL(0x808AABECu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = R(29) + 172;
    gm_set_u32(sp + 24, R(3));
    R(6) = gm_u32(R(4) + R(30));
    NV_R(30, R(3));
    R(3) = R(26) + 1104;
    R(4) = sp + 24;
    R(5) = R(26) + 1004;
    R(7) = 1;
    R(8) = 0;
    BL(0x808AAC14u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(26) + 1104;
    BL(0x808AAC1Cu, hle_oneSetupType__Q23m3d5mdl_cFv);
    R(3) = R(26) + 1036;
    R(4) = R(28) + 376;
    BL(0x808AAC28u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(26) + 1224;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(26) + 1004;
    R(7) = 0;
    BL(0x808AAC4Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(26) + 1224;
    R(4) = R(26) + 1104;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x808AAC64u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 164);
    R(3) = R(26) + 1104;
    R(4) = R(26) + 1224;
    BL(0x808AAC74u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    if (CMPS(R(27), 0) != 0) {
        if (CMPU(R(27), 0x4u) != 0) {
            R(3) = R(26) + 1004;
            BL(0x808AAD24u, hle_fn_8016A8E0);
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = R(26) + 1036;
    R(4) = R(28) + 384;
    BL(0x808AAC90u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(26) + 1280, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(26) + 1004;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(26) + 1284;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x808AACB8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(26) + 1280);
    R(3) = R(26) + 1284;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(26) + 1104;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x808AACD8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(26) + 1104);
    R(3) = R(26) + 1104;
    R(4) = R(26) + 1284;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AACF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_u(ctx, 0, R(27), 0x4u);
    LFS(1, R(29) + 152);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(29) + 144);
    }
    R(3) = R(26) + 1284;
    R(4) = 0;
    BL(0x808AAD0Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(29) + 152);
    R(3) = R(26) + 1284;
    R(4) = 0;
    BL(0x808AAD1Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(26) + 1004;
    BL(0x808AAD24u, hle_fn_8016A8E0);
    R(11) = sp + 64;
}

/* 0x808AAD40: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void str_setAnim_ad40(GM_CTX) {
    I2_FN(0x808AAD40u);
    gptr sp = gm_frame_sp;
    R(4) = STR_DATA_C4C4;
    NV_R(30, R(3));
    R(3) = R(3) + 1032;
    BL(0x808AAD68u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1168;
    R(4) = R(30) + 1040;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x808AAD80u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 1040;
    LFS(1, F_1_B4AC);
    R(4) = R(30) + 1168;
    BL(0x808AAD94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 19284);
    R(3) = R(30) + 1168;
    BL(0x808AADA0u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x808AADC0: not read further (by use): no calls; fields + 1328 */
static void str_aadc0(GM_CTX) {
    R(12) = gm_u32(R(3) + 1328);
    R(4) = STR_DATA_C618;
    R(6) = R(3) + 2240;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1328;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808AADF0: not read further (by use): no calls; fields + 2216, + 2220, + 2224, + 2268 */
static void str_aadf0(GM_CTX) {
    I2_FN(0x808AADF0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + 2224);
    LFS(1, R(3) + 2220);
    LFS(2, R(3) + 2216);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(3) + 2268);
    if (CMPS(R(0), 4) == 0) {
        R(4) = 0x80940000u;
        LFS(0, F_4);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    } else {
        R(4) = 0x80940000u;
        LFS(0, F_8_B4D4);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    { uint32_t ea_ = R(3) + 1624; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = STR_DATA_C62C;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808AAE6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808AAE80: not read further (by use): no calls; fields + 2216, + 2220, + 2224, + 2268 */
static void str_aae80(GM_CTX) {
    I2_FN(0x808AAE80u);
    gptr sp = gm_frame_sp;
    LFS(0, R(3) + 2224);
    LFS(1, R(3) + 2220);
    LFS(2, R(3) + 2216);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(3) + 2268);
    if (CMPS(R(0), 4) == 0) {
        R(4) = 0x80940000u;
        LFS(0, F_4);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    } else {
        R(4) = 0x80940000u;
        LFS(0, F_8_B4D4);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    { uint32_t ea_ = R(3) + 1920; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = STR_DATA_C63C;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808AAEFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808AAF10: not read further (by use): no calls; fields + 2232 */
static void str_aaf10(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(2, F_M0_1875_B4A8);
    LFS(1, R(3) + 2232);
    LFS(0, F_0_B4A0);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    STFS(R(3) + 2232, 1);
}

/* 0x808AAF40: daStrongBox_c::getLookatPos (vtable 0x8097C668 + 0x70) */
static void str_getLookatPos(GM_CTX) {
    R(5) = 0x80940000u;
    LFS(0, R(4) + 2220);
    LFS(1, F_8_B4D4);
    LFS(2, R(4) + 2216);
    FS(0, F(1) + F(0));
    STFS(R(3) + 0, 2);
    STFS(R(3) + FB_PARAM, 0);
}

/* 0x808AAF60: not read further (by use): calls rndInt__8dGameComFUl, AddStockPowerup, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, YetAnotherSoundPlayer_80198FC0; fields + 172, + 176, + 180, + 2264, + 2280, + 2298 */
static void str_aaf60(GM_CTX) {
    I2_FN(0x808AAF60u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = 101;
    BL(0x808AAF80u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u32(R(30) + 2280);
    NV_R(31, ld16(base, (R(30) + 2298)));
    if (CMPS(R(0), 4) == 0) {
        NV_R(31, R(31) + 1);
    }
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 24708);
    BL(0x808AAFA4u, hle_AddStockPowerup);
    LFS(0, R(30) + AC_POS_Z);
    R(4) = rotl32(R(31), 4) & 0xFFFFFFF0u;
    LFS(1, R(30) + AC_POS_Y);
    R(5) = sp + 16;
    LFS(2, R(30) + AC_POS_X);
    R(3) = 37;
    STFS(sp + 16, 2);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    LFS(0, R(30) + 2264);
    FS(0, F(1) - F(0));
    STFS(sp + 20, 0);
    BL(0x808AAFE0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 16;
    BL(0x808AAFF4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 598;
    R(6) = 0;
    R(7) = 0;
    BL(0x808AB00Cu, YetAnotherSoundPlayer_80198FC0);
}

/* 0x808AB030: probably a sound at a position (startSound / holdSound); calls setCurrentFrame__Q23m3d6fanm_cFf, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void str_playSound_b030(GM_CTX) {
    I2_FN(0x808AB030u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(1, F_0_B4A0);
    NV_R(30, R(3));
    R(3) = R(3) + 1168;
    BL(0x808AB058u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x808AB06Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 596;
    R(6) = 0;
    BL(0x808AB080u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x808AB0A0: not read further (by use): calls fn_8019C150; fields + 2272, + 2292 */
static void str_ab0a0(GM_CTX) {
    R(0) = gm_u32(R(3) + 2272);
    if (CMPS(R(0), 1) != 0) return;
    R(4) = gm_u32(R(3) + 2292);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2292, R(0));
    }
    R(0) = gm_u32(R(3) + 2292);
    if (CMPS(R(0), 1) != 0) return;
    R(3) = 0x80430000u;
    R(4) = 2;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019C150(ctx, base); return;
}

/* 0x808AB0DC: (empty; no StateID or vtable here refers to it) (by use) */
static void str_noop_ab0dc(GM_CTX) {
    return;
}

/* 0x808AB0E0: not read further (by use): calls str_playSound_b030; fields + 2284, + 2288, + 2304 */
static void str_ab0e0(GM_CTX) {
    R(4) = gm_u32(R(3) + 2284);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2284, R(0));
    }
    R(0) = gm_u32(R(3) + 2284);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 2288);
    if (CMPS(R(0), 0) != 0) {
        R(6) = gm_u8(R(3) + 2304);
        R(5) = STR_RO_B510;
        R(4) = R(6) + 1;
        R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(0) = R(4) & 0xFFu;
        R(5) = gm_u32(R(5) + R(6));
        cr_cmp_u(ctx, 0, R(0), 0x5u);
        gm_set_u32(R(3) + 2284, R(5));
        gm_set_u8(R(3) + 2304, (uint8_t)R(4));
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u8(R(3) + 2304, (uint8_t)R(0));
        }
        hle_fn_2_13D880(ctx, base); return;
    }
    R(4) = 0;
    R(0) = 1;
    gm_set_u8(R(3) + 2304, (uint8_t)R(4));
    gm_set_u32(R(3) + 2288, R(0));
    hle_fn_2_13D880(ctx, base); return;
}

/* 0x808AB158: (empty; no StateID or vtable here refers to it) (by use) */
static void str_noop_ab158(GM_CTX) {
    return;
}

/* 0x808AB160: daStrongBox_c::initializeState_Wait (its StateID's, sinit) */
static void str_initializeState_Wait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2308, (uint8_t)R(0));
}

/* 0x808AB170: daStrongBox_c::finalizeState_Wait (its StateID's, sinit) */
static void str_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808AB180: daStrongBox_c::executeState_Wait (its StateID's, sinit) */
static void str_executeState_Wait(GM_CTX) {
    R(0) = gm_u8(R(3) + 2307);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + 856);
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    R(4) = gm_u32(R(3) + 860);
    R(5) = gm_u32(R(6) + 0);
    R(6) = gm_u32(R(6) + 4);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_1_5);
    STFS(R(3) + AC_SPEED_Y, 0);
    R(4) = STR_SID_APPEARWAIT;
    gm_set_u8(R(3) + 2306, (uint8_t)R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808AB1E0: (empty; no StateID or vtable here refers to it) (by use) */
static void str_noop_ab1e0(GM_CTX) {
    return;
}

/* 0x808AB1F0: daStrongBox_c::initializeState_CoinWait (its StateID's, sinit) */
static void str_initializeState_CoinWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2308, (uint8_t)R(0));
}

/* 0x808AB200: daStrongBox_c::finalizeState_CoinWait (its StateID's, sinit) */
static void str_finalizeState_CoinWait(GM_CTX) {
    return;
}

/* 0x808AB210: daStrongBox_c::executeState_CoinWait (its StateID's, sinit) */
static void str_executeState_CoinWait(GM_CTX) {
    I2_FN(0x808AB210u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 24816);
    R(0) = gm_u32(R(4) + 308);
    if (CMPS(R(0), 8) == 0) {
        R(4) = 0x80940000u;
        R(0) = 0;
        LFS(0, F_1_5);
        R(5) = 0x80430000u;
        STFS(R(3) + 236, 0);
        R(4) = R(30) + AC_POS_X;
        gm_set_u8(R(3) + 2306, (uint8_t)R(0));
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        BL(0x808AB264u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 595;
        R(6) = 0;
        BL(0x808AB278u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = STR_SID_APPEARWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808AB294u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808AB2B0: daStrongBox_c::initializeState_AppearWait (its StateID's, sinit) */
static void str_initializeState_AppearWait(GM_CTX) {
    R(5) = 60;
    R(4) = 1;
    R(0) = 0;
    gm_set_u32(R(3) + 2284, R(5));
    gm_set_u8(R(3) + 2308, (uint8_t)R(4));
    gm_set_u32(R(3) + 2288, R(0));
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x808AB2D0: daStrongBox_c::finalizeState_AppearWait (its StateID's, sinit) */
static void str_finalizeState_AppearWait(GM_CTX) {
    return;
}

/* 0x808AB2E0: daStrongBox_c::executeState_AppearWait (its StateID's, sinit) */
static void str_executeState_AppearWait(GM_CTX) {
    I2_FN(0x808AB2E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808AB2FCu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x808AB304u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x808AB30Cu, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 2306);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80940000u;
            LFS(0, F_0_6);
            R(3) = STR_DATA_C658;
            STFS(sp + 24, 0);
            R(5) = R(31) + 2240;
            R(7) = sp + 24;
            R(4) = 0;
            STFS(sp + 28, 0);
            R(6) = 0;
            STFS(sp + 32, 0);
            BL(0x808AB350u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        R(0) = 1;
        gm_set_u8(R(31) + 2306, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(31) + 2272);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_21 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = ld16(base, (SCENE_HALF));
        if (CMPU(R(0), 0x2EEu) == 0) {
            skip_21 = 1;
        }
        if (!skip_21) {
            R(0) = 0;
            gm_set_u8(R(31) + 2309, (uint8_t)R(0));
            skip_21 = 1;
        }
    }
    if (!skip_21) {
        R(0) = gm_u8(R(31) + 2306);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 1040);
            R(3) = R(31) + 1040;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x808AB3A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x808AB3A8u, hle_fn_2_13D930);
        }
    }
    R(0) = gm_u8(R(31) + 2309);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 2306);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 2272);
            if (CMPS(R(0), 1) != 0) {
                R(0) = gm_u32(R(31) + 2268);
                if (CMPS(R(0), 7) < 0) {
                    R(3) = 0x80430000u;
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = gm_u32(R(3) - 24708);
                    R(4) = STR_RO_B528;
                    R(4) = gm_u32(R(4) + R(0));
                    BL(0x808AB3F4u, hle_AddStockPowerup);
                }
                R(5) = 0x80430000u;
                R(0) = 1;
                R(4) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
                R(3) = 0x80430000u;
                gm_set_u32(R(4) + 148, R(0));
                R(4) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
                gm_set_u32(R(4) + 88, R(0));
                gm_set_u32(DAPYMNG_C_MPAUSEDISABLE, R(0));
            } else {
                R(3) = 0x80430000u;
                R(4) = gm_u8(R(31) + 2303);
                NV_R(30, 1);
                R(3) = gm_u8(R(3) - 25432);
                { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                }
                R(3) = 0x80430000u;
                R(4) = (int8_t)R(4);
                R(3) = gm_u32(R(3) - 25452);
                BL(0x808AB444u, hle_fn_8005D6B0);
                R(3) = 0x80430000u;
                R(7) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24816);
                R(6) = 0x80430000u;
                R(0) = 0;
                R(5) = 0x80430000u;
                gm_set_u32(R(3) + 348, R(30));
                R(3) = sp + 16;
                R(4) = R(31) + AC_POS_X;
                R(7) = gm_u32(R(7) - 24464);
                gm_set_u8(R(7) + 12, (uint8_t)R(30));
                R(6) = gm_u32(R(6) - 25280);
                gm_set_u32(R(6) + 56, R(0));
                NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                BL(0x808AB480u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 16;
                R(4) = 184;
                R(6) = 0;
                BL(0x808AB494u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(31) + AC_POS_X;
            BL(0x808AB4A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 8;
            R(4) = 597;
            R(6) = 0;
            BL(0x808AB4BCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = STR_SID_OPEN;
            ctx->ctr = R(12);
            { ctx->lr = 0x808AB4D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808AB4F0: daStrongBox_c::initializeState_Open (its StateID's, sinit) */
static void str_initializeState_Open(GM_CTX) {
    I2_FN(0x808AB4F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2272);
    if (CMPS(R(0), 1) == 0) {
        R(0) = 27;
        gm_set_u32(R(3) + 2292, R(0));
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x808AB528u, fn_8019C150);
        R(3) = R(31);
        BL(0x808AB530u, hle_fn_2_13D590);
    }
}

/* 0x808AB550: daStrongBox_c::finalizeState_Open (its StateID's, sinit) */
static void str_finalizeState_Open(GM_CTX) {
    return;
}

/* 0x808AB560: daStrongBox_c::executeState_Open (its StateID's, sinit) */
static void str_executeState_Open(GM_CTX) {
    I2_FN(0x808AB560u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + 1168;
    BL(0x808AB580u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80940000u;
    LFS(0, F_4);
    if (wm_fge(GM_PASS, 1, 0)) {
        R(0) = gm_u32(R(30) + 2272);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x808AB5B4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 598;
            R(6) = 0;
            BL(0x808AB5C8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = STR_SID_ITEMUP;
            ctx->ctr = R(12);
            { ctx->lr = 0x808AB5E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(30) + AC_POS_X;
            BL(0x808AB5FCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 1085;
            R(6) = 0;
            BL(0x808AB610u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = STR_SID_KINOPIOAPPEAR;
            ctx->ctr = R(12);
            { ctx->lr = 0x808AB62Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    BL(0x808AB634u, hle_fn_2_13D8F0);
    R(3) = R(30);
    BL(0x808AB63Cu, hle_fn_2_13D610);
    R(12) = gm_u32(R(30) + 1040);
    R(3) = R(30) + 1040;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AB650u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808AB670: daStrongBox_c::initializeState_KinopioAppear (its StateID's, sinit) */
static void str_initializeState_KinopioAppear(GM_CTX) {
    I2_FN(0x808AB670u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(6) = 0;
    R(5) = sp + 8;
    R(7) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + AC_PROPERTIES);
    gm_set_u32(R(3) + 896, R(4));
    R(4) = 0;
    R(0) = R(0) | 0x8u;
    LFS(0, R(3) + AC_POS_Z);
    gm_set_u32(R(3) + AC_PROPERTIES, R(0));
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    LFS(0, R(3) + 2264);
    R(3) = 36;
    FS(0, F(1) - F(0));
    STFS(sp + 12, 0);
    BL(0x808AB6D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 2260, R(0));
    }
}

/* 0x808AB700: daStrongBox_c::finalizeState_KinopioAppear (its StateID's, sinit) */
static void str_finalizeState_KinopioAppear(GM_CTX) {
    return;
}

/* 0x808AB710: daStrongBox_c::executeState_KinopioAppear (its StateID's, sinit) */
static void str_executeState_KinopioAppear(GM_CTX) {
    I2_FN(0x808AB710u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2260);
    BL(0x808AB72Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 1176);
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = STR_SID_ITEMAPPEAR;
            ctx->ctr = R(12);
            { ctx->lr = 0x808AB75Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(31) + 1040);
    R(3) = R(31) + 1040;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AB770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808AB778u, hle_fn_2_13D8F0);
    R(3) = R(31);
    BL(0x808AB780u, hle_fn_2_13D610);
}

/* 0x808AB7A0: daStrongBox_c::initializeState_ItemAppear (its StateID's, sinit) */
static void str_initializeState_ItemAppear(GM_CTX) {
    return;
}

/* 0x808AB7B0: daStrongBox_c::finalizeState_ItemAppear (its StateID's, sinit) */
static void str_finalizeState_ItemAppear(GM_CTX) {
    return;
}

/* 0x808AB7C0: daStrongBox_c::executeState_ItemAppear (its StateID's, sinit) */
static void str_executeState_ItemAppear(GM_CTX) {
    I2_FN(0x808AB7C0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2260);
    BL(0x808AB7DCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 1076;
        BL(0x808AB7ECu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80940000u;
        LFS(0, F_1_B4AC);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x808AB804u, hle_fn_2_13D7B0);
            R(3) = ld16(base, (R(31) + 2298));
            R(0) = gm_u32(R(31) + 2280);
            R(3) = R(3) + 1;
            st16(base, (R(31) + 2298), R(3));
            R(3) = R(3) & 0xFFFFu;
            if (CMPS(R(3), R(0)) >= 0) {
                R(3) = 0x80430000u;
                R(4) = 3;
                R(3) = gm_u32(R(3) - 23384);
                BL(0x808AB830u, fn_8019C150);
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = STR_SID_STOPWAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x808AB84Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(12) = gm_u32(R(31) + 1040);
    R(3) = R(31) + 1040;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AB860u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808AB868u, hle_fn_2_13D8F0);
    R(3) = R(31);
    BL(0x808AB870u, hle_fn_2_13D610);
}

/* 0x808AB890: daStrongBox_c::initializeState_ItemUp (its StateID's, sinit) */
static void str_initializeState_ItemUp(GM_CTX) {
    R(0) = gm_u32(R(3) + 2268);
    R(5) = STR_RO_B408;
    if (CMPS(R(0), 7) < 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 2305, (uint8_t)R(0));
    }
    LFS(2, R(3) + 176);
    R(4) = 0;
    LFS(0, R(5) + 320);
    LFS(4, R(3) + 180);
    FS(3, F(2) + F(0));
    LFS(2, R(5) + 324);
    R(0) = gm_u32(R(3) + 288);
    LFS(1, R(5) + 152);
    FS(2, F(4) + F(2));
    LFS(5, R(3) + 172);
    LFS(0, R(5) + 200);
    R(0) = R(0) | 0x8u;
    STFS(R(3) + 2216, 5);
    STFS(R(3) + 2220, 3);
    STFS(R(3) + 2224, 2);
    STFS(R(3) + 2228, 1);
    STFS(R(3) + 2232, 0);
    STFS(R(3) + 2236, 1);
    gm_set_u32(R(3) + 896, R(4));
    gm_set_u32(R(3) + 288, R(0));
}

/* 0x808AB900: daStrongBox_c::finalizeState_ItemUp (its StateID's, sinit) */
static void str_finalizeState_ItemUp(GM_CTX) {
    return;
}

/* 0x808AB910: daStrongBox_c::executeState_ItemUp (its StateID's, sinit) */
static void str_executeState_ItemUp(GM_CTX) {
    I2_FN(0x808AB910u);
    NV_R(31, R(3));
    BL(0x808AB928u, hle_fn_2_13D760);
    R(3) = 0x80940000u;
    LFS(1, R(31) + 2220);
    LFS(2, R(31) + 2232);
    LFS(0, F_0_B4A0);
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(31) + 2220, 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = STR_SID_STOPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808AB964u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1040);
    R(3) = R(31) + 1040;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AB978u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2268);
    if (CMPS(R(0), 7) < 0) {
        R(12) = gm_u32(R(31) + 1104);
        R(3) = R(31) + 1104;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x808AB998u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x808AB9A0u, hle_fn_2_13D640);
        R(3) = R(31);
        BL(0x808AB9A8u, hle_fn_2_13D6D0);
    }
    R(3) = R(31);
    BL(0x808AB9B0u, hle_fn_2_13D610);
}

/* 0x808AB9D0: daStrongBox_c::initializeState_StopWait (its StateID's, sinit) */
static void str_initializeState_StopWait(GM_CTX) {
    R(0) = 180;
    st16(base, (R(3) + 2296), R(0));
}

/* 0x808AB9E0: daStrongBox_c::finalizeState_StopWait (its StateID's, sinit) */
static void str_finalizeState_StopWait(GM_CTX) {
    return;
}

/* 0x808AB9F0: daStrongBox_c::executeState_StopWait (its StateID's, sinit) */
static void str_executeState_StopWait(GM_CTX) {
    I2_FN(0x808AB9F0u);
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 2296));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 2296), R(0));
    }
    R(0) = ld16(base, (R(3) + 2296));
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 3;
        R(4) = 0;
        R(5) = 0;
        R(6) = 4;
        BL(0x808ABA38u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
    }
    R(3) = R(31);
    BL(0x808ABA40u, hle_fn_2_13D610);
    R(12) = gm_u32(R(31) + 1040);
    R(3) = R(31) + 1040;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808ABA54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2272);
    if (CMPS(R(0), 1) != 0) {
        R(0) = gm_u32(R(31) + 2268);
        if (CMPS(R(0), 7) < 0) {
            R(12) = gm_u32(R(31) + 1104);
            R(3) = R(31) + 1104;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x808ABA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x808ABA88u, hle_fn_2_13D6D0);
        }
    }
}

/* 0x808ABAA0: daStrongBox_c::dtor (vtable 0x8097C668 + 0x48) */
static void str_dtor(GM_CTX) {
    I2_FN(0x808ABAA0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x780u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x808ABAE4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808ABAF8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x658u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x808ABB14u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808ABB28u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x530u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x808ABB44u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808ABB58u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 1284;
    R(4) = -1;
    BL(0x808ABB64u, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x4C8u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808ABB74u, hle___dt__Q23m3d6fanm_cFv);
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x490u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808ABB84u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1104;
    R(4) = -1;
    BL(0x808ABB90u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1040;
    R(4) = -1;
    BL(0x808ABB9Cu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = -1;
    BL(0x808ABBA8u, hle_fn_8016A780);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x808ABBB4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x808ABBC0u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808ABBD0u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808ABBF0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void str_sinit(GM_CTX) {
    I2_FN(0x808ABBF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(28, STR_PROFILE);
    R(3) = R(28) + 728;
    NV_R(27, gm_u32(R(28) + 728));
    R(6) = R(28) + 740;
    R(5) = R(28) + 752;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, STR_BSS_F1E0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1016;
    R(10) = gm_u32(R(28) + 740);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 752);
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
    BL(0x808ABC74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, STR_DATA_C990);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x808B0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 15840;
    R(10) = gm_u32(sp + 272);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x808ABCDCu, __register_global_object_8076D820);
    R(3) = R(28) + 764;
    R(6) = R(28) + 776;
    R(5) = R(28) + 788;
    NV_R(27, gm_u32(R(28) + 764));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1048;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 776);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 788);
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
    BL(0x808ABD3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 15840;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x808ABD98u, __register_global_object_8076D820);
    R(3) = R(28) + 800;
    R(6) = R(28) + 812;
    R(5) = R(28) + 824;
    NV_R(27, gm_u32(R(28) + 800));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1080;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 812);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 824);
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
    BL(0x808ABDF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 15840;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x808ABE54u, __register_global_object_8076D820);
    R(3) = R(28) + 836;
    R(6) = R(28) + 848;
    R(5) = R(28) + 860;
    NV_R(27, gm_u32(R(28) + 836));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1116;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 848);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 860);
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
    BL(0x808ABEB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 15840;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x808ABF10u, __register_global_object_8076D820);
    R(3) = R(28) + 872;
    R(6) = R(28) + 884;
    R(5) = R(28) + 896;
    NV_R(27, gm_u32(R(28) + 872));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1144;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 884);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 896);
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
    BL(0x808ABF70u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 15840;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x808ABFCCu, __register_global_object_8076D820);
    R(3) = R(28) + 908;
    R(6) = R(28) + 920;
    R(5) = R(28) + 932;
    NV_R(27, gm_u32(R(28) + 908));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1184;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 920);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 932);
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
    BL(0x808AC02Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 15840;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x808AC088u, __register_global_object_8076D820);
    R(3) = R(28) + 944;
    R(6) = R(28) + 956;
    R(5) = R(28) + 968;
    NV_R(27, gm_u32(R(28) + 944));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1220;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 956);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 968);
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
    BL(0x808AC0E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 15840;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x808AC144u, __register_global_object_8076D820);
    R(3) = R(28) + 980;
    R(6) = R(28) + 992;
    R(5) = R(28) + 1004;
    NV_R(27, gm_u32(R(28) + 980));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 992);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1004);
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
    BL(0x808AC1A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 15840;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 448;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 464, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808AC200u, __register_global_object_8076D820);
    R(11) = sp + 320;
}

/* 0x808AC3A0: the profile's build (TAG_ENVSOUND): new daTagEnvsound_c, its constructor inlined (the vtable 0x8097C9D8) */
static void te_build(GM_CTX) {
    I2_FN(0x808AC3A0u);
    R(3) = 1352;
    BL(0x808AC3B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808AC3C8u, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = TE_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808AC3DCu, __ct__16dHeapAllocator_cFv_80069020);
    }
    R(3) = R(31);
}

/* 0x808AC400: daTagEnvsound_c::create (vtable 0x8097C9D8 + 0x8) */
static void te_create(GM_CTX) {
    I2_FN(0x808AC400u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1344, R(0));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x808AC43Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = R(31) + 1316;
    BL(0x808AC444u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808AC460: daTagEnvsound_c::execute (vtable 0x8097C9D8 + 0x20) */
static void te_execute(GM_CTX) {
    I2_FN(0x808AC460u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 25136);
    R(5) = gm_u32(R(5) - 25088);
    R(4) = R(4) + 0x90000u;
    R(0) = gm_u8(R(4) + 280);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 1344);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = 0x80430000u;
            R(4) = 786;
            R(3) = gm_u32(R(3) - 25244);
            R(5) = 0;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x808AC51Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = 0x80430000u;
            R(4) = 781;
            R(3) = gm_u32(R(3) - 25244);
            R(5) = 0;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x808AC540u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = 0x80430000u;
            R(4) = 783;
            R(3) = gm_u32(R(3) - 25244);
            R(5) = 0;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x808AC564u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    } else {
        LFS(0, R(4) - 400);
        R(3) = 0x80430000u;
        LFS(1, R(5) + 76);
        R(4) = 780;
        R(3) = gm_u32(R(3) - 25244);
        R(6) = 0;
        FS(0, F(0) - F(1));
        R(12) = gm_u32(R(3) + 0);
        FU(0) = fctiw_bits(F(0), 1);
        R(12) = gm_u32(R(12) + 44);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        R(5) = (int16_t)R(0);
        ctx->ctr = R(12);
        { ctx->lr = 0x808AC4F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 782;
    R(3) = gm_u32(R(3) - 25244);
    R(5) = 0;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x808AC588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808AC5A0: daTagEnvsound_c::draw (vtable 0x8097C9D8 + 0x2C) */
static void te_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808AC5B0: daTagEnvsound_c::doDelete (vtable 0x8097C9D8 + 0x14) */
static void te_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808AC5C0: daTagEnvsound_c::dtor (vtable 0x8097C9D8 + 0x48) */
static void te_dtor(GM_CTX) {
    I2_FN(0x808AC5C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1316;
        BL(0x808AC5F0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808AC5FCu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808AC60Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o16_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj16) */
GM_HLE_INT (fn_2_12F130, A(0), RD_SIZE) { rd_build(GM_PASS); }
GM_HLE_INT (fn_2_12F1B0, A(0), RD_SIZE) { rd_create(GM_PASS); }
GM_HLE_VOID(fn_2_12F250, A(0), RD_SIZE) { rd_9ca00(GM_PASS); }
GM_HLE_VOID(fn_2_12F2B0, A(0), RD_SIZE) { rd_9ca60(GM_PASS); }
GM_HLE_VOID(fn_2_12F310, A(0), RD_SIZE) { rd_createModel_cac0(GM_PASS); }
GM_HLE_INT (fn_2_12F400, A(0), RD_SIZE) { rd_execute(GM_PASS); }
GM_HLE_INT (fn_2_12F450, A(0), RD_SIZE) { rd_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_12F4D0, A(0), RD_SIZE) { rd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_12F800, A(0), RD_SIZE) { rd_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_12F810, A(0), RD_SIZE) { rd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_12F8B0, A(0), RD_SIZE) { rd_9d060(GM_PASS); }
GM_HLE_VOID(fn_2_12F970, A(0), RD_SIZE) { rd_9d120(GM_PASS); }
GM_HLE_INT (fn_2_12FA10, A(0), RD_SIZE) { rd_9d1c0(GM_PASS); }
GM_HLE_VOID(fn_2_12FA80, A(0), RD_SIZE) { rd_9d230(GM_PASS); }
GM_HLE_INT (fn_2_12FB40, A(0), RD_SIZE) { rd_9d2f0(GM_PASS); }
GM_HLE_INT (fn_2_12FBA0, A(0), RD_SIZE) { rd_9d350(GM_PASS); }
GM_HLE_VOID(fn_2_12FC00, A(0), RD_SIZE) { rd_9d3b0(GM_PASS); }
GM_HLE_VOID(fn_2_12FC70, A(0), RD_SIZE) { rd_9d420(GM_PASS); }
GM_HLE_VOID(fn_2_12FCF0, A(0), RD_SIZE) { rd_9d4a0(GM_PASS); }
GM_HLE_VOID(fn_2_12FFA0, A(0), RD_SIZE) { rd_9d750(GM_PASS); }
GM_HLE_VOID(fn_2_130240, A(0), RD_SIZE) { rd_9d9f0(GM_PASS); }
GM_HLE_INT (fn_2_130320, A(0), RD_SIZE) { rd_9dad0(GM_PASS); }
GM_HLE_VOID(fn_2_130390, A(0), RD_SIZE) { rd_initializeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_1303A0, A(0), RD_SIZE) { rd_finalizeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_1303B0, A(0), RD_SIZE) { rd_executeState_Ready(GM_PASS); }
GM_HLE_VOID(fn_2_130430, A(0), RD_SIZE) { rd_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_130440, A(0), RD_SIZE) { rd_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_130450, A(0), RD_SIZE) { rd_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1304A0, A(0), RD_SIZE) { rd_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_2_1304B0, A(0), RD_SIZE) { rd_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_2_1304F0, A(0), RD_SIZE) { rd_executeState_Turn(GM_PASS); }
GM_HLE_INT (fn_2_130550, A(0), RD_SIZE) { rd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1305D0, A(0), RD_SIZE) { rd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1309D0, A(0), RDC_SIZE) { rdc_build(GM_PASS); }
GM_HLE_INT (fn_2_130A80, A(0), RDC_SIZE) { rdc_mvtA868_dtor(GM_PASS); }
GM_HLE_INT (fn_2_130AC0, A(0), RDC_SIZE) { rdc_create(GM_PASS); }
GM_HLE_INT (fn_2_130CF0, A(0), RDC_SIZE) { rdc_execute(GM_PASS); }
GM_HLE_INT (fn_2_130D80, A(0), RDC_SIZE) { rdc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_130FA0, A(0), RDC_SIZE) { rdc_calcModel_e750(GM_PASS); }
GM_HLE_INT (fn_2_131210, A(0), RDC_SIZE) { rdc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_131260, A(0), RDC_SIZE) { rdc_mvtA868_C(GM_PASS); }
GM_HLE_VOID(fn_2_131430, A(0), RDC_SIZE) { rdc_createModel_ebe0(GM_PASS); }
GM_HLE_VOID(fn_2_1314F0, A(0), RDC_SIZE) { rdc_createModel_eca0(GM_PASS); }
GM_HLE_VOID(fn_2_1315D0, A(0), RDC_SIZE) { rdc_9ed80(GM_PASS); }
GM_HLE_VOID(fn_2_131660, A(0), RDC_SIZE) { rdc_9ee10(GM_PASS); }
GM_HLE_VOID(fn_2_1317D0, A(0), RDC_SIZE) { rdc_effect_ef80(GM_PASS); }
GM_HLE_VOID(fn_2_131B40, A(0), RDC_SIZE) { rdc_9f2f0(GM_PASS); }
GM_HLE_VOID(fn_2_131B90, A(0), RDC_SIZE) { rdc_9f340(GM_PASS); }
GM_HLE_VOID(fn_2_131BF0, A(0), RDC_SIZE) { rdc_9f3a0(GM_PASS); }
GM_HLE_INT (fn_2_131E10, A(0), RDC_SIZE) { rdc_9f5c0(GM_PASS); }
GM_HLE_INT (fn_2_131E90, A(0), RDC_SIZE) { rdc_9f640(GM_PASS); }
GM_HLE_VOID(fn_2_131ED0, A(0), RDC_SIZE) { rdc_initializeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_131EE0, A(0), RDC_SIZE) { rdc_finalizeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_131EF0, A(0), RDC_SIZE) { rdc_executeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_131FA0, A(0), RDC_SIZE) { rdc_initializeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_131FC0, A(0), RDC_SIZE) { rdc_finalizeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_131FD0, A(0), RDC_SIZE) { rdc_executeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_1320F0, A(0), RDC_SIZE) { rdc_initializeState_ReturnRotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_132100, A(0), RDC_SIZE) { rdc_finalizeState_ReturnRotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_132110, A(0), RDC_SIZE) { rdc_executeState_ReturnRotationMove(GM_PASS); }
GM_HLE_INT (fn_2_132200, A(0), RDC_SIZE) { rdc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1322B0, A(0), RDC_SIZE) { rdc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1326B0, A(0), RGP_SIZE) { rgp_build(GM_PASS); }
GM_HLE_VOID(fn_2_132700, A(0), RGP_SIZE) { rgp_create(GM_PASS); }
GM_HLE_INT (fn_2_132930, A(0), RGP_SIZE) { rgp_execute(GM_PASS); }
GM_HLE_INT (fn_2_132990, A(0), RGP_SIZE) { rgp_draw(GM_PASS); }
GM_HLE_INT (fn_2_1329A0, A(0), RGP_SIZE) { rgp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1329B0, A(0), RGP_SIZE) { rgp_a0160(GM_PASS); }
GM_HLE_VOID(fn_2_132A70, A(0), RGP_SIZE) { rgp_a0220(GM_PASS); }
GM_HLE_VOID(fn_2_132AE0, A(0), RGP_SIZE) { rgp_a0290(GM_PASS); }
GM_HLE_VOID(fn_2_132B40, A(0), RGP_SIZE) { rgp_initializeState_RotetionSmallWait(GM_PASS); }
GM_HLE_VOID(fn_2_132B50, A(0), RGP_SIZE) { rgp_finalizeState_RotetionSmallWait(GM_PASS); }
GM_HLE_VOID(fn_2_132B60, A(0), RGP_SIZE) { rgp_executeState_RotetionSmallWait(GM_PASS); }
GM_HLE_VOID(fn_2_132BC0, A(0), RGP_SIZE) { rgp_initializeState_RotetionBigZoom(GM_PASS); }
GM_HLE_VOID(fn_2_132BD0, A(0), RGP_SIZE) { rgp_finalizeState_RotetionBigZoom(GM_PASS); }
GM_HLE_VOID(fn_2_132BE0, A(0), RGP_SIZE) { rgp_executeState_RotetionBigZoom(GM_PASS); }
GM_HLE_VOID(fn_2_132C60, A(0), RGP_SIZE) { rgp_initializeState_RotetionBigWait(GM_PASS); }
GM_HLE_VOID(fn_2_132C70, A(0), RGP_SIZE) { rgp_finalizeState_RotetionBigWait(GM_PASS); }
GM_HLE_VOID(fn_2_132C80, A(0), RGP_SIZE) { rgp_executeState_RotetionBigWait(GM_PASS); }
GM_HLE_VOID(fn_2_132CE0, A(0), RGP_SIZE) { rgp_initializeState_RotetionSmallZoom(GM_PASS); }
GM_HLE_VOID(fn_2_132CF0, A(0), RGP_SIZE) { rgp_finalizeState_RotetionSmallZoom(GM_PASS); }
GM_HLE_VOID(fn_2_132D00, A(0), RGP_SIZE) { rgp_executeState_RotetionSmallZoom(GM_PASS); }
GM_HLE_INT (fn_2_132D80, A(0), RGP_SIZE) { rgp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_132DE0, A(0), RGP_SIZE) { rgp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1332A0, A(0), SC_SIZE) { sc_build(GM_PASS); }
GM_HLE_INT (fn_2_133330, A(0), SC_SIZE) { sc_mvtAD98_dtor(GM_PASS); }
GM_HLE_INT (fn_2_133370, A(0), SC_SIZE) { sc_create(GM_PASS); }
GM_HLE_INT (fn_2_1335D0, A(0), SC_SIZE) { sc_execute(GM_PASS); }
GM_HLE_INT (fn_2_133640, A(0), SC_SIZE) { sc_draw(GM_PASS); }
GM_HLE_INT (fn_2_133670, A(0), SC_SIZE) { sc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1336B0, A(0), SC_SIZE) { sc_calcModel_e60(GM_PASS); }
GM_HLE_VOID(fn_2_1337E0, A(0), SC_SIZE) { sc_mvtAD98_C(GM_PASS); }
GM_HLE_VOID(fn_2_133920, A(0), SC_SIZE) { sc_createModel_10d0(GM_PASS); }
GM_HLE_VOID(fn_2_1339E0, A(0), SC_SIZE) { sc_effect_1190(GM_PASS); }
GM_HLE_VOID(fn_2_133B10, A(0), SC_SIZE) { sc_effect_12c0(GM_PASS); }
GM_HLE_INT (fn_2_133C70, A(0), SC_SIZE) { sc_a1420(GM_PASS); }
GM_HLE_VOID(fn_2_133D00, A(0), SC_SIZE) { sc_a14b0(GM_PASS); }
GM_HLE_VOID(fn_2_133DA0, A(0), SC_SIZE) { sc_a1550(GM_PASS); }
GM_HLE_VOID(fn_2_133DF0, A(0), SC_SIZE) { sc_a15a0(GM_PASS); }
GM_HLE_VOID(fn_2_133E50, A(0), SC_SIZE) { sc_a1600(GM_PASS); }
GM_HLE_VOID(fn_2_134000, A(0), SC_SIZE) { sc_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_134010, A(0), SC_SIZE) { sc_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_134020, A(0), SC_SIZE) { sc_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_134030, A(0), SC_SIZE) { sc_initializeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_134040, A(0), SC_SIZE) { sc_finalizeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_134050, A(0), SC_SIZE) { sc_executeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_1340F0, A(0), SC_SIZE) { sc_initializeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_134110, A(0), SC_SIZE) { sc_finalizeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_134120, A(0), SC_SIZE) { sc_executeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_134200, A(0), SC_SIZE) { sc_initializeState_ReturnRotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_134210, A(0), SC_SIZE) { sc_finalizeState_ReturnRotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_134220, A(0), SC_SIZE) { sc_executeState_ReturnRotationMove(GM_PASS); }
GM_HLE_INT (fn_2_1342E0, A(0), SC_SIZE) { sc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_134370, A(0), SC_SIZE) { sc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_134830, A(0), SG_SIZE) { sg_build(GM_PASS); }
GM_HLE_INT (fn_2_1348A0, A(0), SG_SIZE) { sg_create(GM_PASS); }
GM_HLE_INT (fn_2_1349E0, A(0), SG_SIZE) { sg_execute(GM_PASS); }
GM_HLE_INT (fn_2_134AC0, A(0), SG_SIZE) { sg_draw(GM_PASS); }
GM_HLE_INT (fn_2_134BB0, A(0), SG_SIZE) { sg_doDelete(GM_PASS); }
GM_HLE_VOID(spinningPhysicsCallback, A(0), SG_SIZE) { sg_a2390(GM_PASS); }
GM_HLE_VOID(fn_2_134C50, A(0), SG_SIZE) { sg_createModel_2400(GM_PASS); }
GM_HLE_VOID(fn_2_134D10, A(0), SG_SIZE) { sg_a24c0(GM_PASS); }
GM_HLE_VOID(fn_2_134E60, A(0), SG_SIZE) { sg_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_134E70, A(0), SG_SIZE) { sg_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_134E80, A(0), SG_SIZE) { sg_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_134E90, A(0), SG_SIZE) { sg_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_134F10, A(0), SG_SIZE) { sg_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1351A0, A(0), SH_SIZE) { sh_build(GM_PASS); }
GM_HLE_INT (fn_2_1351F0, A(0), SH_SIZE) { sh_create(GM_PASS); }
GM_HLE_INT (fn_2_135220, A(0), SH_SIZE) { sh_execute(GM_PASS); }
GM_HLE_INT (fn_2_135230, A(0), SH_SIZE) { sh_draw(GM_PASS); }
GM_HLE_VOID(fn_2_135240, A(0), SH_SIZE) { sh_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_135250, A(0), SH_SIZE) { sh_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_135260, A(0), SH_SIZE) { sh_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1352C0, A(0), SD_SIZE) { sd_build(GM_PASS); }
GM_HLE_VOID(fn_2_135360, A(0), SD_SIZE) { sd_a2b10(GM_PASS); }
GM_HLE_VOID(fn_2_1353A0, A(0), SD_SIZE) { sd_a2b50(GM_PASS); }
GM_HLE_VOID(fn_2_1354C0, A(0), SD_SIZE) { sd_a2c70(GM_PASS); }
GM_HLE_VOID(fn_2_135810, A(0), SD_SIZE) { sd_a2fc0(GM_PASS); }
GM_HLE_VOID(fn_2_135B60, A(0), SD_SIZE) { sd_noop_a3310(GM_PASS); }
GM_HLE_INT (fn_2_135B70, A(0), SD_SIZE) { sd_a3320(GM_PASS); }
GM_HLE_VOID(fn_2_135BB0, A(0), SD_SIZE) { sd_a3360(GM_PASS); }
GM_HLE_VOID(fn_2_135BD0, A(0), SD_SIZE) { sd_a3380(GM_PASS); }
GM_HLE_VOID(fn_2_135BF0, A(0), SD_SIZE) { sd_a33a0(GM_PASS); }
GM_HLE_INT (fn_2_135C10, A(0), SD_SIZE) { sd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_135CC0, A(0), SL_SIZE) { sl_build(GM_PASS); }
GM_HLE_VOID(fn_2_135D60, A(0), SL_SIZE) { sl_a3510(GM_PASS); }
GM_HLE_VOID(fn_2_135DA0, A(0), SL_SIZE) { sl_a3550(GM_PASS); }
GM_HLE_VOID(fn_2_135EC0, A(0), SL_SIZE) { sl_a3670(GM_PASS); }
GM_HLE_VOID(fn_2_136210, A(0), SL_SIZE) { sl_a39c0(GM_PASS); }
GM_HLE_VOID(fn_2_136560, A(0), SL_SIZE) { sl_noop_a3d10(GM_PASS); }
GM_HLE_INT (fn_2_136570, A(0), SL_SIZE) { sl_a3d20(GM_PASS); }
GM_HLE_VOID(fn_2_1365B0, A(0), SL_SIZE) { sl_noop_a3d60(GM_PASS); }
GM_HLE_VOID(fn_2_1365C0, A(0), SL_SIZE) { sl_a3d70(GM_PASS); }
GM_HLE_INT (fn_2_1365E0, A(0), SL_SIZE) { sl_dtor(GM_PASS); }
GM_HLE_INT (fn_2_136690, A(0), SR_SIZE) { sr_build(GM_PASS); }
GM_HLE_VOID(fn_2_136730, A(0), SR_SIZE) { sr_a3ee0(GM_PASS); }
GM_HLE_VOID(fn_2_136770, A(0), SR_SIZE) { sr_a3f20(GM_PASS); }
GM_HLE_VOID(fn_2_136890, A(0), SR_SIZE) { sr_a4040(GM_PASS); }
GM_HLE_VOID(fn_2_136BE0, A(0), SR_SIZE) { sr_a4390(GM_PASS); }
GM_HLE_VOID(fn_2_136F30, A(0), SR_SIZE) { sr_noop_a46e0(GM_PASS); }
GM_HLE_INT (fn_2_136F40, A(0), SR_SIZE) { sr_a46f0(GM_PASS); }
GM_HLE_VOID(fn_2_136F80, A(0), SR_SIZE) { sr_a4730(GM_PASS); }
GM_HLE_VOID(fn_2_136FA0, A(0), SR_SIZE) { sr_a4750(GM_PASS); }
GM_HLE_INT (fn_2_136FC0, A(0), SR_SIZE) { sr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_137070, A(0), SU_SIZE) { su_build(GM_PASS); }
GM_HLE_VOID(fn_2_137110, A(0), SU_SIZE) { su_a48c0(GM_PASS); }
GM_HLE_VOID(fn_2_137150, A(0), SU_SIZE) { su_a4900(GM_PASS); }
GM_HLE_VOID(fn_2_137270, A(0), SU_SIZE) { su_a4a20(GM_PASS); }
GM_HLE_VOID(fn_2_137290, A(0), SU_SIZE) { su_a4a40(GM_PASS); }
GM_HLE_VOID(fn_2_1375E0, A(0), SU_SIZE) { su_a4d90(GM_PASS); }
GM_HLE_VOID(fn_2_137930, A(0), SU_SIZE) { su_noop_a50e0(GM_PASS); }
GM_HLE_INT (fn_2_137940, A(0), SU_SIZE) { su_a50f0(GM_PASS); }
GM_HLE_VOID(fn_2_137980, A(0), SU_SIZE) { su_a5130(GM_PASS); }
GM_HLE_INT (fn_2_1379A0, A(0), SU_SIZE) { su_dtor(GM_PASS); }
GM_HLE_INT (fn_2_137A50, A(0), SB_SIZE) { sb_build(GM_PASS); }
GM_HLE_INT (fn_2_137CD0, A(0), SB_SIZE) { sb_create(GM_PASS); }
GM_HLE_VOID(fn_2_137E10, A(0), SB_SIZE) { sb_createModel_55c0(GM_PASS); }
GM_HLE_INT (fn_2_137F30, A(0), SB_SIZE) { sb_execute(GM_PASS); }
GM_HLE_INT (fn_2_137FA0, A(0), SB_SIZE) { sb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_137FD0, A(0), SB_SIZE) { sb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_137FE0, A(0), SB_SIZE) { sb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_138080, A(0), SB_SIZE) { sb_calcModel_5830(GM_PASS); }
GM_HLE_VOID(fn_2_1381D0, A(0), SB_SIZE) { sb_a5980(GM_PASS); }
GM_HLE_VOID(fn_2_1382D0, A(0), SB_SIZE) { sb_a5a80(GM_PASS); }
GM_HLE_VOID(fn_2_138340, A(0), SB_SIZE) { sb_a5af0(GM_PASS); }
GM_HLE_VOID(fn_2_138460, A(0), SB_SIZE) { sb_a5c10(GM_PASS); }
GM_HLE_VOID(fn_2_138570, A(0), SB_SIZE) { sb_a5d20(GM_PASS); }
GM_HLE_VOID(fn_2_138660, A(0), SB_SIZE) { sb_a5e10(GM_PASS); }
GM_HLE_INT (fn_2_138680, A(0), SB_SIZE) { sb_a5e30(GM_PASS); }
GM_HLE_INT (fn_2_138770, A(0), SB_SIZE) { sb_a5f20(GM_PASS); }
GM_HLE_INT (fn_2_138780, A(0), SB_SIZE) { sb_a5f30(GM_PASS); }
GM_HLE_VOID(fn_2_138830, A(0), SB_SIZE) { sb_a5fe0(GM_PASS); }
GM_HLE_VOID(fn_2_138920, A(0), SB_SIZE) { sb_a60d0(GM_PASS); }
GM_HLE_VOID(fn_2_138A10, A(0), SB_SIZE) { sb_a61c0(GM_PASS); }
GM_HLE_VOID(fn_2_138B10, A(0), SB_SIZE) { sb_a62c0(GM_PASS); }
GM_HLE_VOID(fn_2_138C20, A(0), SB_SIZE) { sb_a63d0(GM_PASS); }
GM_HLE_INT (fn_2_138C90, A(0), SB_SIZE) { sb_a6440(GM_PASS); }
GM_HLE_VOID(fn_2_138D90, A(0), SB_SIZE) { sb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_138DD0, A(0), SB_SIZE) { sb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_138DE0, A(0), SB_SIZE) { sb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_138ED0, A(0), SB_SIZE) { sb_initializeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_138F60, A(0), SB_SIZE) { sb_finalizeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_138FB0, A(0), SB_SIZE) { sb_executeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_1391E0, A(0), SB_SIZE) { sb_initializeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_139340, A(0), SB_SIZE) { sb_finalizeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_139390, A(0), SB_SIZE) { sb_executeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_139490, A(0), SB_SIZE) { sb_initializeState_Break(GM_PASS); }
GM_HLE_VOID(fn_2_139520, A(0), SB_SIZE) { sb_finalizeState_Break(GM_PASS); }
GM_HLE_VOID(fn_2_139530, A(0), SB_SIZE) { sb_executeState_Break(GM_PASS); }
GM_HLE_VOID(fn_2_139580, A(0), SB_SIZE) { sb_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_1395C0, A(0), SB_SIZE) { sb_finalizeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_1395D0, A(0), SB_SIZE) { sb_executeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_139670, A(0), SB_SIZE) { sb_initializeState_Drop2(GM_PASS); }
GM_HLE_VOID(fn_2_1396B0, A(0), SB_SIZE) { sb_finalizeState_Drop2(GM_PASS); }
GM_HLE_VOID(fn_2_1396C0, A(0), SB_SIZE) { sb_executeState_Drop2(GM_PASS); }
GM_HLE_VOID(fn_2_139760, A(0), SB_SIZE) { sb_initializeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_139820, A(0), SB_SIZE) { sb_finalizeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_139830, A(0), SB_SIZE) { sb_executeState_Melt(GM_PASS); }
GM_HLE_VOID(fn_2_1398C0, A(0), SB_SIZE) { sb_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_2_1398D0, A(0), SB_SIZE) { sb_setSpinLiftUpActor(GM_PASS); }
GM_HLE_INT (fn_2_1398E0, A(0), SB_SIZE) { sb_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT (fn_2_139940, A(0), SB_SIZE) { sb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_139AD0, A(0), SB_SIZE) { sb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_13A1D0, A(0), SPG_SIZE) { spg_build(GM_PASS); }
GM_HLE_VOID(fn_2_13A240, A(0), SPG_SIZE) { spg_createModel_79f0(GM_PASS); }
GM_HLE_INT (fn_2_13A2F0, A(0), SPG_SIZE) { spg_create(GM_PASS); }
GM_HLE_INT (fn_2_13A3A0, A(0), SPG_SIZE) { o16_selftest(GM_PASS); spg_execute(GM_PASS); }
GM_HLE_INT (fn_2_13A440, A(0), SPG_SIZE) { spg_draw(GM_PASS); }
GM_HLE_VOID(fn_2_13A4A0, A(0), SPG_SIZE) { spg_a7c50(GM_PASS); }
GM_HLE_VOID(fn_2_13A4D0, A(0), SPG_SIZE) { spg_initializeState_Hold(GM_PASS); }
GM_HLE_VOID(fn_2_13A4E0, A(0), SPG_SIZE) { spg_finalizeState_Hold(GM_PASS); }
GM_HLE_VOID(fn_2_13A4F0, A(0), SPG_SIZE) { spg_executeState_Hold(GM_PASS); }
GM_HLE_VOID(fn_2_13A500, A(0), SPG_SIZE) { spg_initializeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_13A5B0, A(0), SPG_SIZE) { spg_finalizeState_Release(GM_PASS); }
GM_HLE_VOID(fn_2_13A5C0, A(0), SPG_SIZE) { spg_executeState_Release(GM_PASS); }
GM_HLE_INT (fn_2_13A6B0, A(0), SPG_SIZE) { spg_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_13A730, A(0), SPG_SIZE) { spg_sinit(GM_PASS); }
GM_HLE_INT (fn_2_13AA70, A(0), SQT_SIZE) { sqt_build(GM_PASS); }
GM_HLE_INT (fn_2_13AAC0, A(0), SQT_SIZE) { sqt_create(GM_PASS); }
GM_HLE_INT (fn_2_13AAF0, A(0), SQT_SIZE) { sqt_execute(GM_PASS); }
GM_HLE_INT (fn_2_13AB00, A(0), SQT_SIZE) { sqt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_13AB10, A(0), SQT_SIZE) { sqt_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_13AB20, A(0), SQT_SIZE) { sqt_draw(GM_PASS); }
GM_HLE_INT (fn_2_13AB30, A(0), SQT_SIZE) { sqt_dtor(GM_PASS); }
GM_HLE_INT (fn_2_13AB90, A(0), LW_SIZE) { lw_build(GM_PASS); }
GM_HLE_INT (fn_2_13AC80, A(0), LW_SIZE) { lw_create(GM_PASS); }
GM_HLE_INT (fn_2_13AD10, A(0), LW_SIZE) { lw_execute(GM_PASS); }
GM_HLE_INT (fn_2_13AD70, A(0), LW_SIZE) { lw_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_13ADC0, A(0), LW_SIZE) { lw_draw(GM_PASS); }
GM_HLE_INT (fn_2_13ADF0, A(0), LW_SIZE) { lw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_13AE00, A(0), LW_SIZE) { lw_calcModel_85b0(GM_PASS); }
GM_HLE_VOID(fn_2_13AF00, A(0), LW_SIZE) { lw_createModel_86b0(GM_PASS); }
GM_HLE_VOID(fn_2_13B090, A(0), LW_SIZE) { lw_a8840(GM_PASS); }
GM_HLE_VOID(fn_2_13B100, A(0), LW_SIZE) { lw_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13B110, A(0), LW_SIZE) { lw_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13B120, A(0), LW_SIZE) { lw_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_13B170, A(0), LW_SIZE) { lw_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_13B210, A(0), LW_SIZE) { lw_sinit(GM_PASS); }
GM_HLE_INT (fn_2_13B4A0, A(0), SP_SIZE) { sp_build(GM_PASS); }
GM_HLE_INT (fn_2_13B530, A(0), SP_SIZE) { sp_create(GM_PASS); }
GM_HLE_VOID(fn_2_13B580, A(0), SP_SIZE) { sp_a8d30(GM_PASS); }
GM_HLE_VOID(fn_2_13B6B0, A(0), SP_SIZE) { sp_createModel_8e60(GM_PASS); }
GM_HLE_INT (fn_2_13B760, A(0), SP_SIZE) { sp_draw(GM_PASS); }
GM_HLE_VOID(fn_2_13B790, A(0), SP_SIZE) { sp_calcModel_8f40(GM_PASS); }
GM_HLE_INT (fn_2_13B870, A(0), SP_SIZE) { sp_execute(GM_PASS); }
GM_HLE_VOID(fn_2_13B8C0, A(0), SP_SIZE) { sp_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_2_13B8D0, A(0), SP_SIZE) { sp_a9080(GM_PASS); }
GM_HLE_VOID(fn_2_13B980, A(0), SP_SIZE) { sp_a9130(GM_PASS); }
GM_HLE_VOID(fn_2_13BA00, A(0), SP_SIZE) { sp_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13BA20, A(0), SP_SIZE) { sp_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13BA30, A(0), SP_SIZE) { sp_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13BAE0, A(0), SP_SIZE) { sp_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_13BB90, A(0), SP_SIZE) { sp_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_13BBA0, A(0), SP_SIZE) { sp_executeState_Move(GM_PASS); }
GM_HLE_VOID(PlayWrenchSound, A(0), SP_SIZE) { sp_a94d0(GM_PASS); }
GM_HLE_VOID(fn_2_13BD80, A(0), SP_SIZE) { sp_a9530(GM_PASS); }
GM_HLE_INT (fn_2_13BDC0, A(0), SP_SIZE) { sp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_13BE40, A(0), SP_SIZE) { sp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_13C180, A(0), SPW_SIZE) { spw_build(GM_PASS); }
GM_HLE_VOID(fn_2_13C1F0, A(0), SPW_SIZE) { spw_createModel_99a0(GM_PASS); }
GM_HLE_VOID(fn_2_13C2A0, A(0), SPW_SIZE) { spw_a9a50(GM_PASS); }
GM_HLE_INT (fn_2_13C2D0, A(0), SPW_SIZE) { spw_draw(GM_PASS); }
GM_HLE_INT (fn_2_13C340, A(0), SPW_SIZE) { spw_a9af0(GM_PASS); }
GM_HLE_INT (fn_2_13C390, A(0), SPW_SIZE) { spw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_13C410, A(0), STA_SIZE) { sta_build(GM_PASS); }
GM_HLE_INT (fn_2_13C480, A(0), STA_SIZE) { sta_create(GM_PASS); }
GM_HLE_INT (fn_2_13C550, A(0), STA_SIZE) { sta_execute(GM_PASS); }
GM_HLE_INT (fn_2_13C5B0, A(0), STA_SIZE) { sta_draw(GM_PASS); }
GM_HLE_INT (fn_2_13C5E0, A(0), STA_SIZE) { sta_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_13C610, A(0), STA_SIZE) { sta_calcModel_9dc0(GM_PASS); }
GM_HLE_VOID(fn_2_13C6F0, A(0), STA_SIZE) { sta_createModel_9ea0(GM_PASS); }
GM_HLE_VOID(fn_2_13C7A0, A(0), STA_SIZE) { sta_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13C7B0, A(0), STA_SIZE) { sta_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13C7C0, A(0), STA_SIZE) { sta_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_13C7D0, A(0), STA_SIZE) { sta_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_13C850, A(0), STA_SIZE) { sta_sinit(GM_PASS); }
GM_HLE_INT (fn_2_13CB20, A(0), STR_SIZE) { str_build(GM_PASS); }
GM_HLE_INT (fn_2_13CC80, A(0), STR_SIZE) { str_create(GM_PASS); }
GM_HLE_INT (fn_2_13CEB0, A(0), STR_SIZE) { str_execute(GM_PASS); }
GM_HLE_INT (fn_2_13CF00, A(0), STR_SIZE) { str_draw(GM_PASS); }
GM_HLE_INT (fn_2_13D120, A(0), STR_SIZE) { str_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_13D130, A(0), STR_SIZE) { str_playSound_a8e0(GM_PASS); }
GM_HLE_VOID(fn_2_13D220, A(0), STR_SIZE) { str_createModel_a9d0(GM_PASS); }
GM_HLE_VOID(fn_2_13D3B0, A(0), STR_SIZE) { str_createModel_ab60(GM_PASS); }
GM_HLE_VOID(fn_2_13D590, A(0), STR_SIZE) { str_setAnim_ad40(GM_PASS); }
GM_HLE_VOID(fn_2_13D610, A(0), STR_SIZE) { str_aadc0(GM_PASS); }
GM_HLE_VOID(fn_2_13D640, A(0), STR_SIZE) { str_aadf0(GM_PASS); }
GM_HLE_VOID(fn_2_13D6D0, A(0), STR_SIZE) { str_aae80(GM_PASS); }
GM_HLE_VOID(fn_2_13D760, A(0), STR_SIZE) { str_aaf10(GM_PASS); }
GM_HLE_VOID(fn_2_13D790, A(0), STR_SIZE) { str_getLookatPos(GM_PASS); }
GM_HLE_VOID(fn_2_13D7B0, A(0), STR_SIZE) { str_aaf60(GM_PASS); }
GM_HLE_VOID(fn_2_13D880, A(0), STR_SIZE) { str_playSound_b030(GM_PASS); }
GM_HLE_VOID(fn_2_13D8F0, A(0), STR_SIZE) { str_ab0a0(GM_PASS); }
GM_HLE_VOID(fn_2_13D92C, A(0), STR_SIZE) { str_noop_ab0dc(GM_PASS); }
GM_HLE_VOID(fn_2_13D930, A(0), STR_SIZE) { str_ab0e0(GM_PASS); }
GM_HLE_VOID(fn_2_13D9A8, A(0), STR_SIZE) { str_noop_ab158(GM_PASS); }
GM_HLE_VOID(fn_2_13D9B0, A(0), STR_SIZE) { str_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13D9C0, A(0), STR_SIZE) { str_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13D9D0, A(0), STR_SIZE) { str_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_13DA30, A(0), STR_SIZE) { str_noop_ab1e0(GM_PASS); }
GM_HLE_VOID(fn_2_13DA40, A(0), STR_SIZE) { str_initializeState_CoinWait(GM_PASS); }
GM_HLE_VOID(fn_2_13DA50, A(0), STR_SIZE) { str_finalizeState_CoinWait(GM_PASS); }
GM_HLE_VOID(fn_2_13DA60, A(0), STR_SIZE) { str_executeState_CoinWait(GM_PASS); }
GM_HLE_VOID(fn_2_13DB00, A(0), STR_SIZE) { str_initializeState_AppearWait(GM_PASS); }
GM_HLE_VOID(fn_2_13DB20, A(0), STR_SIZE) { str_finalizeState_AppearWait(GM_PASS); }
GM_HLE_VOID(fn_2_13DB30, A(0), STR_SIZE) { str_executeState_AppearWait(GM_PASS); }
GM_HLE_VOID(fn_2_13DD40, A(0), STR_SIZE) { str_initializeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_13DDA0, A(0), STR_SIZE) { str_finalizeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_13DDB0, A(0), STR_SIZE) { str_executeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_13DEC0, A(0), STR_SIZE) { str_initializeState_KinopioAppear(GM_PASS); }
GM_HLE_VOID(fn_2_13DF50, A(0), STR_SIZE) { str_finalizeState_KinopioAppear(GM_PASS); }
GM_HLE_VOID(fn_2_13DF60, A(0), STR_SIZE) { str_executeState_KinopioAppear(GM_PASS); }
GM_HLE_VOID(fn_2_13DFF0, A(0), STR_SIZE) { str_initializeState_ItemAppear(GM_PASS); }
GM_HLE_VOID(fn_2_13E000, A(0), STR_SIZE) { str_finalizeState_ItemAppear(GM_PASS); }
GM_HLE_VOID(fn_2_13E010, A(0), STR_SIZE) { str_executeState_ItemAppear(GM_PASS); }
GM_HLE_VOID(fn_2_13E0E0, A(0), STR_SIZE) { str_initializeState_ItemUp(GM_PASS); }
GM_HLE_VOID(fn_2_13E150, A(0), STR_SIZE) { str_finalizeState_ItemUp(GM_PASS); }
GM_HLE_VOID(fn_2_13E160, A(0), STR_SIZE) { str_executeState_ItemUp(GM_PASS); }
GM_HLE_VOID(fn_2_13E220, A(0), STR_SIZE) { str_initializeState_StopWait(GM_PASS); }
GM_HLE_VOID(fn_2_13E230, A(0), STR_SIZE) { str_finalizeState_StopWait(GM_PASS); }
GM_HLE_VOID(fn_2_13E240, A(0), STR_SIZE) { str_executeState_StopWait(GM_PASS); }
GM_HLE_INT (fn_2_13E2F0, A(0), STR_SIZE) { str_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_13E440, A(0), STR_SIZE) { str_sinit(GM_PASS); }
GM_HLE_INT (fn_2_13EBF0, A(0), TE_SIZE) { te_build(GM_PASS); }
GM_HLE_INT (fn_2_13EC50, A(0), TE_SIZE) { te_create(GM_PASS); }
GM_HLE_INT (fn_2_13ECB0, A(0), TE_SIZE) { te_execute(GM_PASS); }
GM_HLE_INT (fn_2_13EDF0, A(0), TE_SIZE) { te_draw(GM_PASS); }
GM_HLE_INT (fn_2_13EE00, A(0), TE_SIZE) { te_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_13EE10, A(0), TE_SIZE) { te_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj16)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-16.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O16_SCRATCH          0x80380000u
#define O16_SCRATCH_LEN      0x2000
#define O16_S_PTR            (O16_SCRATCH + 0x1FF0)
#define O16_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O16_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O16_LOWMEM_LEN       0x20000
static const gm_test_t o16_tests[] = {
    GM_TEST(fn_2_12F800, 0, ""), GM_TEST(fn_2_1303A0, 0, ""), GM_TEST(fn_2_131B40, 0, "i"), GM_TEST(fn_2_131B90, 0, "Pi"),
    GM_TEST(fn_2_131E10, 0, "iP"), GM_TEST(fn_2_131ED0, 0, ""), GM_TEST(fn_2_131EE0, 0, ""), GM_TEST(fn_2_131FC0, 0, ""),
    GM_TEST(fn_2_1320F0, 0, ""), GM_TEST(fn_2_132100, 0, ""), GM_TEST(fn_2_132990, 0, ""), GM_TEST(fn_2_1329A0, 0, ""),
    GM_TEST(fn_2_132B40, 0, ""), GM_TEST(fn_2_132B50, 0, ""), GM_TEST(fn_2_132BC0, 0, ""), GM_TEST(fn_2_132BD0, 0, ""),
    GM_TEST(fn_2_132C60, 0, ""), GM_TEST(fn_2_132C70, 0, ""), GM_TEST(fn_2_132CE0, 0, ""), GM_TEST(fn_2_132CF0, 0, ""),
    GM_TEST(fn_2_133C70, 0, "iP"), GM_TEST(fn_2_133DA0, 0, "i"), GM_TEST(fn_2_133DF0, 0, "Pi"), GM_TEST(fn_2_134000, 0, ""),
    GM_TEST(fn_2_134010, 0, ""), GM_TEST(fn_2_134030, 0, ""), GM_TEST(fn_2_134040, 0, ""), GM_TEST(fn_2_1340F0, 0, "i"),
    GM_TEST(fn_2_134110, 0, ""), GM_TEST(fn_2_134200, 0, ""), GM_TEST(fn_2_134210, 0, ""), GM_TEST(fn_2_134E60, 0, ""),
    GM_TEST(fn_2_134E70, 0, ""), GM_TEST(fn_2_134E80, 0, ""), GM_TEST(fn_2_135220, 0, ""), GM_TEST(fn_2_135230, 0, ""),
    GM_TEST(fn_2_135240, 0, ""), GM_TEST(fn_2_135250, 0, ""), GM_TEST(fn_2_135B60, 0, ""), GM_TEST(fn_2_135B70, 0, "i"),
    GM_TEST(fn_2_135BB0, 0, "i"), GM_TEST(fn_2_135BF0, 0, ""), GM_TEST(fn_2_136560, 0, ""), GM_TEST(fn_2_136570, 0, "i"),
    GM_TEST(fn_2_1365B0, 0, ""), GM_TEST(fn_2_136F30, 0, ""), GM_TEST(fn_2_136F40, 0, "i"), GM_TEST(fn_2_136FA0, 0, ""),
    GM_TEST(fn_2_137270, 0, "i"), GM_TEST(fn_2_137930, 0, ""), GM_TEST(fn_2_137940, 0, "i"), GM_TEST(fn_2_137FD0, 0, ""),
    GM_TEST(fn_2_138770, 0, ""), GM_TEST(fn_2_138D90, 0, "P"), GM_TEST(fn_2_138DD0, 0, ""), GM_TEST(fn_2_139340, 0, "ii"),
    GM_TEST(fn_2_139520, 0, ""), GM_TEST(fn_2_139820, 0, ""), GM_TEST(fn_2_13A4D0, 0, ""), GM_TEST(fn_2_13A4E0, 0, ""),
    GM_TEST(fn_2_13A5B0, 0, ""), GM_TEST(fn_2_13AAF0, 0, ""), GM_TEST(fn_2_13AB00, 0, ""), GM_TEST(fn_2_13AB10, 0, ""),
    GM_TEST(fn_2_13AB20, 0, ""), GM_TEST(fn_2_13ADF0, 0, ""), GM_TEST(fn_2_13B100, 0, ""), GM_TEST(fn_2_13B110, 0, ""),
    GM_TEST(fn_2_13BA00, 0, "i"), GM_TEST(fn_2_13BA20, 0, ""), GM_TEST(fn_2_13BB90, 0, ""), GM_TEST(fn_2_13C2A0, 0, "P"),
    GM_TEST(fn_2_13C7A0, 0, ""), GM_TEST(fn_2_13C7B0, 0, ""), GM_TEST(fn_2_13C7C0, 0, ""), GM_TEST(fn_2_13D120, 0, ""),
    GM_TEST(fn_2_13D760, 0, "ii"), GM_TEST(fn_2_13D790, 0, "Pi"), GM_TEST(fn_2_13D92C, 0, ""), GM_TEST(fn_2_13D9A8, 0, ""),
    GM_TEST(fn_2_13D9B0, 0, ""), GM_TEST(fn_2_13D9C0, 0, ""), GM_TEST(fn_2_13DA30, 0, ""), GM_TEST(fn_2_13DA40, 0, ""),
    GM_TEST(fn_2_13DA50, 0, ""), GM_TEST(fn_2_13DB20, 0, ""), GM_TEST(fn_2_13DDA0, 0, ""), GM_TEST(fn_2_13DF50, 0, ""),
    GM_TEST(fn_2_13DFF0, 0, ""), GM_TEST(fn_2_13E000, 0, ""), GM_TEST(fn_2_13E0E0, 0, "iP"), GM_TEST(fn_2_13E150, 0, ""),
    GM_TEST(fn_2_13E230, 0, ""), GM_TEST(fn_2_13EDF0, 0, ""), GM_TEST(fn_2_13EE00, 0, ""),
};
static void o16_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O16_SCRATCH_LEN; a += 4)
        gm_set_u32(O16_SCRATCH + a, gm_rand() % 2 ? O16_SCRATCH + (gm_rand() % O16_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o16_arg(char k) {
    if (k == 'P') return O16_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o16_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj16")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O16_SCRATCH, O16_SCRATCH_LEN, O16_LOWMEM, O16_LOWMEM_LEN };
    const gm_selftest_t t = { "obj16", o16_tests, (int)(sizeof o16_tests / sizeof *o16_tests), 300, r, 2, o16_randomize, o16_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
