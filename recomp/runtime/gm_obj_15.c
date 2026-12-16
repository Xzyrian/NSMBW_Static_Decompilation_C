/* gm_obj_15.c - d_basesNP's stage-object units (linked 0x8088DC90-0x8089C8DF), the profiles built
 * at 0x8088DC90-0x8089B290: daPeachCastleSequenceMgrObj_c (PEACH_CASTLE_SEQUENCE_MGR_OBJ),
 * daPeachForAirshipDemo_c (PEACH_FOR_AIRSHIP_DEMO), daPeachForCastleDemo_c
 * (PEACH_FOR_CASTLE_DEMO), daPowBlock_c (POW_BLOCK), daPropBlock_c (AC_PROP_BLOCK), daRemoDoor_c
 * (REMO_DOOR), daRemoLineLift_c (REMO_LINE_LIFT), daRemoSlideDoor_c (REMO_SLIDE_DOOR),
 * daReverseblock_c (AC_REVERSEBLOCK), daRiverBarrel_c (RIVER_BARREL), daRiverCoin_c (RIVER_COIN),
 * daRiverItem_c (RIVER_ITEM), daRiverLift_c (RIVER_LIFT), daRiverMgr_c (RIVER_MGR), daRiverPaipo_c
 * (RIVER_PAIPO), daRiverPakkun_c (RIVER_PAKKUN), daRiverPuku_c (RIVER_PUKU), daRiverStarcoin_c
 * (RIVER_STARCOIN), daRotBarnar_c (ROT_BARNAR), daLiftRotationFullChika_c
 * (LIFT_ROTATION_FULL_CHIKA), daLiftRotationFullColor_c (LIFT_ROTATION_FULL_COLOR),
 * daLiftRotationFullKinoko_c (LIFT_ROTATION_FULL_KINOKO), daHouseLight_c (AC_HOUSE_LIGHT),
 * daRotCannon_c (AC_ROT_CANNON): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6; HANDOFF_obj-15.md). Functions that were in gm_bs_bases.c (the module's transliteration)
 * or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daReverseblock_c, daRiverBarrel_c, daRiverCoin_c, daRiverItem_c, daRiverLift_c,
 * daRiverMgr_c, daRiverPaipo_c, daRiverPakkun_c, daRiverPuku_c, daRiverStarcoin_c,
 * daLiftRotationFullChika_c, daLiftRotationFullColor_c, daLiftRotationFullKinoko_c); the virtuals
 * by their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's from its
 * d_enemy.hpp); the rest by use (a name whose comment starts "probably" is a reading of its calls
 * and fields, not of every branch; "not read further" lists what a function calls and reads). Not
 * here: the StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define PCSMO_SIZE          184         /* daPeachCastleSequenceMgrObj_c */
#define PFAD_SIZE           1616        /* daPeachForAirshipDemo_c */
#define PFCD_SIZE           1488        /* daPeachForCastleDemo_c */
#define PB_SIZE             1464        /* daPowBlock_c */
#define PR_SIZE             2192        /* daPropBlock_c */
#define RD_SIZE             1072        /* daRemoDoor_c */
#define RLL_SIZE            1528        /* daRemoLineLift_c */
#define RSD_SIZE            1080        /* daRemoSlideDoor_c */
#define RE_SIZE             1448        /* daReverseblock_c */
#define RB_SIZE             976         /* daRiverBarrel_c */
#define RC_SIZE             976         /* daRiverCoin_c */
#define RI_SIZE             976         /* daRiverItem_c */
#define RL_SIZE             976         /* daRiverLift_c */
#define RM_SIZE             976         /* daRiverMgr_c */
#define RP_SIZE             976         /* daRiverPaipo_c */
#define RIP_SIZE            976         /* daRiverPakkun_c */
#define RIVP_SIZE           976         /* daRiverPuku_c */
#define RS_SIZE             976         /* daRiverStarcoin_c */
#define RO_SIZE             5576        /* daRotBarnar_c */
#define LRFC_SIZE           1392        /* daLiftRotationFullChika_c */
#define LI_SIZE             19000       /* daLiftRotationFullColor_c */
#define LRFK_SIZE           1296        /* daLiftRotationFullKinoko_c */
#define HL_SIZE             1120        /* daHouseLight_c */
#define ROC_SIZE            2392        /* daRotCannon_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define PCSMO_STATE         112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define PCSMO_STATE_MGR     136         /* its dStateMgr_c */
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
#define AC_SPEED_MAX_Y      248         /* dBaseActor_c: mSpeedMax.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) (NSMBW-Decomp's member order) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_PROPERTIES       288         /* dBaseActor_c: u32 mActorProperties (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define ACTIVEPHYSICS___CT  0x8008C200u /* ActivePhysics::__ct */
#define ACTIVEPHYSICS___DT  0x8008C260u /* ActivePhysics::__dt */
#define ACTORMNG_P          0x80429D40u /* dActorMng_c::m_instance */
#define DAPYDEMOMNG_C_MSPINSTANCE 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAPYMNG_C_MCTRLPLRNO 0x80429CA4u /* daPyMng_c::mCtrlPlrNo */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80309938          0x80309938u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80358E50          0x80358E50u /* (by use) */
#define D_80429D08          0x80429D08u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_8076F520          0x8076F520u /* (by use) */
#define D_807D6330          0x807D6330u /* (by use) */
#define D_80885210          0x80885210u /* (by use) */
#define D_80885380          0x80885380u /* (by use) */
#define D_8088E590          0x8088E590u /* (by use) */
#define D_8088FC50          0x8088FC50u /* (by use) */
#define D_8089B110          0x8089B110u /* (by use) */
#define FN_LRFC_NOOP_9A130  0x8089A130u /* lrfc_noop_9a130 (a function pointer) */
#define FN_PB_91C80         0x80891C80u /* pb_91c80 (a function pointer) */
#define FN_PB_91D60         0x80891D60u /* pb_91d60 (a function pointer) */
#define FN_PB_91E60         0x80891E60u /* pb_91e60 (a function pointer) */
#define FN_RO_995C0         0x808995C0u /* ro_995c0 (a function pointer) */
#define FN_RO_995D0         0x808995D0u /* ro_995d0 (a function pointer) */
#define FN_RO_995E0         0x808995E0u /* ro_995e0 (a function pointer) */
#define F_0                 0x8093A7C0u /* 0f */
#define F_0_00390625        0x8093ABC0u /* 0.00390625f */
#define F_0_5               0x8093A848u /* 0.5f */
#define F_0_5_A92C          0x8093A92Cu /* 0.5f */
#define F_0_A804            0x8093A804u /* 0f */
#define F_0_A84C            0x8093A84Cu /* 0f */
#define F_0_A900            0x8093A900u /* 0f */
#define F_0_A970            0x8093A970u /* 0f */
#define F_0_A9C8            0x8093A9C8u /* 0f */
#define F_0_ABC4            0x8093ABC4u /* 0f */
#define F_1                 0x8093A7BCu /* 1f */
#define F_12                0x8093ACC4u /* 12f */
#define F_1_5               0x8042C1BCu /* 1.5f */
#define F_1_A7FC            0x8093A7FCu /* 1f */
#define F_1_A844            0x8093A844u /* 1f */
#define F_1_A908            0x8093A908u /* 1f */
#define F_1_AB9C            0x8093AB9Cu /* 1f */
#define F_1_ABFC            0x8093ABFCu /* 1f */
#define F_1_AC40            0x8093AC40u /* 1f */
#define F_2                 0x8093A918u /* 2f */
#define F_20                0x8093A8BCu /* 20f */
#define F_256               0x8042BB0Cu /* 256f */
#define F_32                0x8093A9D0u /* 32f */
#define F_5                 0x8093A808u /* 5f */
#define F_5500              0x8093A9ECu /* 5500f */
#define F_7100              0x8093ABF8u /* 7100f */
#define F_80                0x8042BB08u /* 80f */
#define F_M0_0625           0x8042C1B8u /* -0.0625f */
#define F_M0_1875           0x8093A938u /* -0.1875f */
#define F_M1                0x8093A934u /* -1f */
#define F_M1_5              0x8042C1C0u /* -1.5f */
#define F_M24               0x8093A980u /* -24f */
#define F_M256              0x8093ABB8u /* -256f */
#define HL_BSS_E8B0         0x8099E8B0u /* (daHouseLight_c's bss, by use) */
#define HL_DATA_A08C        0x8097A08Cu /* (daHouseLight_c's data, by use) */
#define HL_DATA_A1CC        0x8097A1CCu /* (daHouseLight_c's data, by use) */
#define HL_PROFILE          0x8097A080u /* the profile AC_HOUSE_LIGHT (its build first) and the unit's data after it */
#define HL_SID_WAIT         0x8099E8C0u /* daHouseLight_c StateID_Wait (sFStateID_c, its static init) */
#define HL_VTABLE           0x8097A0A8u /* daHouseLight_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define LI_RO_ABC0          0x8093ABC0u /* (daLiftRotationFullColor_c's rodata, by use) */
#define LI_VTABLE           0x80979E24u /* daLiftRotationFullColor_c's vtable */
#define LRFC_DATA_9CDC      0x80979CDCu /* (daLiftRotationFullChika_c's data, by use) */
#define LRFC_RO_AB90        0x8093AB90u /* (daLiftRotationFullChika_c's rodata, by use) */
#define LRFC_RO_ABA0        0x8093ABA0u /* (daLiftRotationFullChika_c's rodata, by use) */
#define LRFC_VTABLE         0x80979D10u /* daLiftRotationFullChika_c's vtable */
#define LRFK_DATA_9F54      0x80979F54u /* (daLiftRotationFullKinoko_c's data, by use) */
#define LRFK_DATA_9F6C      0x80979F6Cu /* (daLiftRotationFullKinoko_c's data, by use) */
#define LRFK_RO_ABE0        0x8093ABE0u /* (daLiftRotationFullKinoko_c's rodata, by use) */
#define LRFK_RO_ABE8        0x8093ABE8u /* (daLiftRotationFullKinoko_c's rodata, by use) */
#define LRFK_VTABLE         0x80979F78u /* daLiftRotationFullKinoko_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define PB_BSS_E2E8         0x8099E2E8u /* (daPowBlock_c's bss, by use) */
#define PB_DATA_1528        0x80951528u /* (daPowBlock_c's data, by use) */
#define PB_DATA_854C        0x8097854Cu /* (daPowBlock_c's data, by use) */
#define PB_PROFILE          0x80978238u /* the profile POW_BLOCK (its build first) and the unit's data after it */
#define PB_RO_A818          0x8093A818u /* (daPowBlock_c's rodata, by use) */
#define PB_RO_A850          0x8093A850u /* (daPowBlock_c's rodata, by use) */
#define PB_RO_A880          0x8093A880u /* (daPowBlock_c's rodata, by use) */
#define PB_RO_A894          0x8093A894u /* (daPowBlock_c's rodata, by use) */
#define PB_SID_CARRY        0x8099E340u /* daPowBlock_c StateID_Carry (sFStateID_c, its static init) */
#define PB_SID_DROP2        0x8099E3C0u /* daPowBlock_c StateID_Drop2 (sFStateID_c, its static init) */
#define PB_SID_SHOCK        0x8099E440u /* daPowBlock_c StateID_Shock (sFStateID_c, its static init) */
#define PB_SID_SHOCK2       0x8099E480u /* daPowBlock_c StateID_Shock2 (sFStateID_c, its static init) */
#define PB_SID_WAIT         0x8099E300u /* daPowBlock_c StateID_Wait (sFStateID_c, its static init) */
#define PB_VTABLE           0x80978290u /* daPowBlock_c's vtable */
#define PCSMO_BSS_E0E0      0x8099E0E0u /* (daPeachCastleSequenceMgrObj_c's bss, by use) */
#define PCSMO_BSS_E120      0x8099E120u /* (daPeachCastleSequenceMgrObj_c's bss, by use) */
#define PCSMO_DATA_75B0     0x809775B0u /* (daPeachCastleSequenceMgrObj_c's data, by use) */
#define PCSMO_DATA_75C8     0x809775C8u /* (daPeachCastleSequenceMgrObj_c's data, by use) */
#define PCSMO_DATA_76F0     0x809776F0u /* (daPeachCastleSequenceMgrObj_c's data, by use) */
#define PCSMO_DATA_7720     0x80977720u /* (daPeachCastleSequenceMgrObj_c's data, by use) */
#define PCSMO_DATA_7750     0x80977750u /* (daPeachCastleSequenceMgrObj_c's data, by use) */
#define PCSMO_DATA_7768     0x80977768u /* (daPeachCastleSequenceMgrObj_c's data, by use) */
#define PCSMO_DATA_7850     0x80977850u /* (daPeachCastleSequenceMgrObj_c's data, by use) */
#define PCSMO_SID_WAIT      0x8099E0F0u /* daPeachCastleSequenceMgrObj_c StateID_Wait (sFStateID_c, its static init) */
#define PCSMO_VTABLE        0x809776A0u /* daPeachCastleSequenceMgrObj_c's vtable */
#define PFAD_BSS_E128       0x8099E128u /* (daPeachForAirshipDemo_c's bss, by use) */
#define PFAD_DATA_1528      0x80951528u /* (daPeachForAirshipDemo_c's data, by use) */
#define PFAD_DATA_78C8      0x809778C8u /* (daPeachForAirshipDemo_c's data, by use) */
#define PFAD_DATA_78EC      0x809778ECu /* (daPeachForAirshipDemo_c's data, by use) */
#define PFAD_DATA_78F8      0x809778F8u /* (daPeachForAirshipDemo_c's data, by use) */
#define PFAD_DATA_7CE0      0x80977CE0u /* (daPeachForAirshipDemo_c's data, by use) */
#define PFAD_DATA_7D14      0x80977D14u /* (daPeachForAirshipDemo_c's data, by use) */
#define PFAD_MEMBER_VT_7BA8 0x80977BA8u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define PFAD_PROFILE        0x80977888u /* the profile PEACH_FOR_AIRSHIP_DEMO (its build first) and the unit's data after it */
#define PFAD_RO_A768        0x8093A768u /* (daPeachForAirshipDemo_c's rodata, by use) */
#define PFAD_SID_CARRYAWAY  0x8099E1B8u /* daPeachForAirshipDemo_c StateID_CarryAway (sFStateID_c, its static init) */
#define PFAD_SID_DEMOFIND   0x8099E178u /* daPeachForAirshipDemo_c StateID_DemoFind (sFStateID_c, its static init) */
#define PFAD_SID_DEMOWAIT   0x8099E134u /* daPeachForAirshipDemo_c StateID_DemoWait (sFStateID_c, its static init) */
#define PFAD_VTABLE         0x80977900u /* daPeachForAirshipDemo_c's vtable */
#define PFCD_BSS_A9EC       0x8099A9ECu /* (daPeachForCastleDemo_c's bss, by use) */
#define PFCD_BSS_E1E8       0x8099E1E8u /* (daPeachForCastleDemo_c's bss, by use) */
#define PFCD_DATA_1528      0x80951528u /* (daPeachForCastleDemo_c's data, by use) */
#define PFCD_DATA_7D70      0x80977D70u /* (daPeachForCastleDemo_c's data, by use) */
#define PFCD_DATA_7D7C      0x80977D7Cu /* (daPeachForCastleDemo_c's data, by use) */
#define PFCD_DATA_7D88      0x80977D88u /* (daPeachForCastleDemo_c's data, by use) */
#define PFCD_DATA_7D9C      0x80977D9Cu /* (daPeachForCastleDemo_c's data, by use) */
#define PFCD_DATA_81CC      0x809781CCu /* (daPeachForCastleDemo_c's data, by use) */
#define PFCD_PROFILE        0x80977D48u /* the profile PEACH_FOR_CASTLE_DEMO (its build first) and the unit's data after it */
#define PFCD_RO_A7F8        0x8093A7F8u /* (daPeachForCastleDemo_c's rodata, by use) */
#define PFCD_SID_DEMOHELPME 0x8099E2B4u /* daPeachForCastleDemo_c StateID_DemoHelpMe (sFStateID_c, its static init) */
#define PFCD_SID_DEMOWAIT   0x8099E1F4u /* daPeachForCastleDemo_c StateID_DemoWait (sFStateID_c, its static init) */
#define PFCD_VTABLE         0x80977DB0u /* daPeachForCastleDemo_c's vtable */
#define PR_BSS_E4B0         0x8099E4B0u /* (daPropBlock_c's bss, by use) */
#define PR_DATA_1528        0x80951528u /* (daPropBlock_c's data, by use) */
#define PR_DATA_858C        0x8097858Cu /* (daPropBlock_c's data, by use) */
#define PR_DATA_85A8        0x809785A8u /* (daPropBlock_c's data, by use) */
#define PR_DATA_85AC        0x809785ACu /* (daPropBlock_c's data, by use) */
#define PR_DATA_89A0        0x809789A0u /* (daPropBlock_c's data, by use) */
#define PR_MEMBER_VT_8850   0x80978850u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define PR_PROFILE          0x80978580u /* the profile AC_PROP_BLOCK (its build first) and the unit's data after it */
#define PR_RO_A8D0          0x8093A8D0u /* (daPropBlock_c's rodata, by use) */
#define PR_SID_CARRY        0x8099E500u /* daPropBlock_c StateID_Carry (sFStateID_c, its static init) */
#define PR_SID_DOWN         0x8099E580u /* daPropBlock_c StateID_Down (sFStateID_c, its static init) */
#define PR_SID_THROW        0x8099E540u /* daPropBlock_c StateID_Throw (sFStateID_c, its static init) */
#define PR_SID_WAIT         0x8099E4C0u /* daPropBlock_c StateID_Wait (sFStateID_c, its static init) */
#define PR_VTABLE           0x809785D0u /* daPropBlock_c's vtable */
#define RB_VTABLE           0x809791B8u /* daRiverBarrel_c's vtable */
#define RC_VTABLE           0x809792A8u /* daRiverCoin_c's vtable */
#define RD_BSS_E5B0         0x8099E5B0u /* (daRemoDoor_c's bss, by use) */
#define RD_DATA_8BB8        0x80978BB8u /* (daRemoDoor_c's data, by use) */
#define RD_PROFILE          0x809789D8u /* the profile REMO_DOOR (its build first) and the unit's data after it */
#define RD_RO_A960          0x8093A960u /* (daRemoDoor_c's rodata, by use) */
#define RD_SID_CLOSE        0x8099E640u /* daRemoDoor_c StateID_Close (sFStateID_c, its static init) */
#define RD_SID_OPEN         0x8099E600u /* daRemoDoor_c StateID_Open (sFStateID_c, its static init) */
#define RD_SID_OPENREADY    0x8099E5C0u /* daRemoDoor_c StateID_OpenReady (sFStateID_c, its static init) */
#define RD_VTABLE           0x80978A10u /* daRemoDoor_c's vtable */
#define RE_RO_AA60          0x8093AA60u /* (daReverseblock_c's rodata, by use) */
#define RE_VTABLE           0x809790D4u /* daReverseblock_c's vtable */
#define RIP_VTABLE          0x80979758u /* daRiverPakkun_c's vtable */
#define RIVP_VTABLE         0x80979848u /* daRiverPuku_c's vtable */
#define RI_VTABLE           0x80979398u /* daRiverItem_c's vtable */
#define RLL_BSS_E670        0x8099E670u /* (daRemoLineLift_c's bss, by use) */
#define RLL_DATA_1528       0x80951528u /* (daRemoLineLift_c's data, by use) */
#define RLL_DATA_8C48       0x80978C48u /* (daRemoLineLift_c's data, by use) */
#define RLL_DATA_8E68       0x80978E68u /* (daRemoLineLift_c's data, by use) */
#define RLL_PROFILE         0x80978BF0u /* the profile REMO_LINE_LIFT (its build first) and the unit's data after it */
#define RLL_RO_A990         0x8093A990u /* (daRemoLineLift_c's rodata, by use) */
#define RLL_RO_A9F8         0x8093A9F8u /* (daRemoLineLift_c's rodata, by use) */
#define RLL_SID_CHANGEPLAYER 0x8099E6C0u /* daRemoLineLift_c StateID_ChangePlayer (sFStateID_c, its static init) */
#define RLL_SID_FALL        0x8099E680u /* daRemoLineLift_c StateID_Fall (sFStateID_c, its static init) */
#define RLL_SID_MOVE        0x8099E740u /* daRemoLineLift_c StateID_Move (sFStateID_c, its static init) */
#define RLL_SID_WAIT        0x8099E700u /* daRemoLineLift_c StateID_Wait (sFStateID_c, its static init) */
#define RLL_VTABLE          0x80978C58u /* daRemoLineLift_c's vtable */
#define RL_VTABLE           0x80979488u /* daRiverLift_c's vtable */
#define RM_VTABLE           0x80979578u /* daRiverMgr_c's vtable */
#define ROC_BSS_E8F0        0x8099E8F0u /* (daRotCannon_c's bss, by use) */
#define ROC_DATA_A24C       0x8097A24Cu /* (daRotCannon_c's data, by use) */
#define ROC_DATA_A470       0x8097A470u /* (daRotCannon_c's data, by use) */
#define ROC_MEMBER_VT_A360  0x8097A360u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define ROC_PROFILE         0x8097A200u /* the profile AC_ROT_CANNON (its build first) and the unit's data after it */
#define ROC_RO_AC00         0x8093AC00u /* (daRotCannon_c's rodata, by use) */
#define ROC_SID_ROTATIONMOVE 0x8099E940u /* daRotCannon_c StateID_RotationMove (sFStateID_c, its static init) */
#define ROC_SID_ROTATIONWAIT 0x8099E900u /* daRotCannon_c StateID_RotationWait (sFStateID_c, its static init) */
#define ROC_VTABLE          0x8097A280u /* daRotCannon_c's vtable */
#define RO_BSS_E830         0x8099E830u /* (daRotBarnar_c's bss, by use) */
#define RO_DATA_9A68        0x80979A68u /* (daRotBarnar_c's data, by use) */
#define RO_DATA_9C50        0x80979C50u /* (daRotBarnar_c's data, by use) */
#define RO_MEMBER_VT_9BA0   0x80979BA0u /* a member's vtable (its destructor, then 1 of this unit's functions) (by use) */
#define RO_PROFILE          0x80979A18u /* the profile ROT_BARNAR (its build first) and the unit's data after it */
#define RO_RO_AAD8          0x8093AAD8u /* (daRotBarnar_c's rodata, by use) */
#define RO_RO_AB30          0x8093AB30u /* (daRotBarnar_c's rodata, by use) */
#define RO_RO_AB80          0x8093AB80u /* (daRotBarnar_c's rodata, by use) */
#define RO_RO_AB84          0x8093AB84u /* (daRotBarnar_c's rodata, by use) */
#define RO_SID_MOVE         0x8099E840u /* daRotBarnar_c StateID_Move (sFStateID_c, its static init) */
#define RO_SID_WAIT         0x8099E880u /* daRotBarnar_c StateID_Wait (sFStateID_c, its static init) */
#define RO_VTABLE           0x80979AC0u /* daRotBarnar_c's vtable */
#define RP_VTABLE           0x80979668u /* daRiverPaipo_c's vtable */
#define RSD_BSS_E770        0x8099E770u /* (daRemoSlideDoor_c's bss, by use) */
#define RSD_DATA_9094       0x80979094u /* (daRemoSlideDoor_c's data, by use) */
#define RSD_PROFILE         0x80978EA0u /* the profile REMO_SLIDE_DOOR (its build first) and the unit's data after it */
#define RSD_RO_AA18         0x8093AA18u /* (daRemoSlideDoor_c's rodata, by use) */
#define RSD_SID_CLOSE       0x8099E800u /* daRemoSlideDoor_c StateID_Close (sFStateID_c, its static init) */
#define RSD_SID_OPEN        0x8099E7C0u /* daRemoSlideDoor_c StateID_Open (sFStateID_c, its static init) */
#define RSD_SID_OPENREADY   0x8099E780u /* daRemoSlideDoor_c StateID_OpenReady (sFStateID_c, its static init) */
#define RSD_VTABLE          0x80978ED8u /* daRemoSlideDoor_c's vtable */
#define RS_VTABLE           0x80979938u /* daRiverStarcoin_c's vtable */
#define SCENE_HALF          0x80428730u /* u16 beside dScene_c::m_nowScene (by use) */
#define STAGE_FLAG_21E      0x8042A21Eu /* u8, dScStage_c's, between m_isCourseOut and m_isStaffCredit (by use) */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x8088DC90: the profile's build (PEACH_CASTLE_SEQUENCE_MGR_OBJ): new daPeachCastleSequenceMgrObj_c, its constructor inlined (the vtable 0x809776A0) */
static void pcsmo_build(GM_CTX) {
    I2_FN(0x8088DC90u);
    R(3) = 184;
    BL(0x8088DCA4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8088DCB0u, hle_fn_2_120600);
    }
}

/* 0x8088DCC0: not read further (by use): calls __ct__13dStageActor_cFv, _Z20CreateParentedObjectsPvic */
static void pcsmo_8dcc0(GM_CTX) {
    I2_FN(0x8088DCC0u);
    NV_R(31, R(3));
    BL(0x8088DCD8u, hle___ct__13dStageActor_cFv);
    R(4) = R(31);
    R(3) = PCSMO_DATA_75C8;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(3) = 360;
    R(5) = 0;
    R(6) = 0;
    BL(0x8088DCF8u, hle__Z20CreateParentedObjectsPvic);
    R(4) = 0x809A0000u;
    gm_set_u32(PCSMO_BSS_E120, R(3));
    R(3) = R(31);
}

/* 0x8088DD20: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x809775C8) (by use) */
static void pcsmo_stateIf75C8_dtor(GM_CTX) {
    R(3) = 1;
}

/* 0x8088DD30: not read further (by use): calls Delete__7fBase_cFv */
static void pcsmo_8dd30(GM_CTX) {
    I2_FN(0x8088DD30u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x809A0000u);
    R(3) = gm_u32(PCSMO_BSS_E120);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8088DD54u, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) - 7904, R(0));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8088DD80: not read further (by use): calls checkZoneBoundaries__13dStageActor_cFUi */
static void pcsmo_8dd80(GM_CTX) {
    I2_FN(0x8088DD80u);
    R(4) = 2;
    BL(0x8088DD94u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x8088DDB0: daPeachCastleSequenceMgrObj_c::daPeachCastleSequenceMgrObj_c (by use: the build's constructor, the vtable 0x809776A0) */
static void pcsmo_ctor(GM_CTX) {
    I2_FN(0x8088DDB0u);
    NV_R(31, R(3));
    BL(0x8088DDC8u, __ct__7dBase_cFv_8006C420);
    R(3) = PCSMO_VTABLE;
    R(10) = PCSMO_DATA_7720;
    R(9) = STATE_ID_CHK_VT;
    R(8) = PCSMO_DATA_7750;
    R(7) = PCSMO_DATA_7768;
    R(0) = 0;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(5) = R(31) + 120;
    R(4) = R(31) + 116;
    R(3) = R(31) + PCSMO_STATE_MGR;
    gm_set_u32(R(31) + PCSMO_STATE, R(10));
    R(6) = PCSMO_SID_WAIT;
    gm_set_u32(R(31) + 116, R(9));
    gm_set_u32(R(31) + 120, R(8));
    gm_set_u32(R(31) + 124, R(7));
    gm_set_u32(R(31) + 128, R(31));
    gm_set_u32(R(31) + 132, R(0));
    BL(0x8088DE28u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(31);
    R(4) = PCSMO_DATA_76F0;
    gm_set_u32(R(31) + PCSMO_STATE, R(4));
}

/* 0x8088DE50: daPeachCastleSequenceMgrObj_c::GetActorType (vtable 0x809776A0 + 0x58) */
static void pcsmo_GetActorType(GM_CTX) {
    I2_FN(0x8088DE50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8088DE88u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8088DE98u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8088DEC0: daPeachCastleSequenceMgrObj_c::setEatMouth (vtable 0x809776A0 + 0x88) */
static void pcsmo_setEatMouth(GM_CTX) {
    I2_FN(0x8088DEC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8088DEF4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8088DF04u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8088DF20: daPeachCastleSequenceMgrObj_c::funsuiMoveX (vtable 0x809776A0 + 0xB8) */
static void pcsmo_funsuiMoveX(GM_CTX) {
    I2_FN(0x8088DF20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8088DF48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8088DF60: daPeachCastleSequenceMgrObj_c::poisonSplashEffect (vtable 0x809776A0 + 0xD0) */
static void pcsmo_poisonSplashEffect(GM_CTX) {
    I2_FN(0x8088DF60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8088DF88u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8088DFA0: daPeachCastleSequenceMgrObj_c::create (vtable 0x809776A0 + 0x8) */
static void pcsmo_create(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + AC_POS_Z, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x8088DFB0: daPeachCastleSequenceMgrObj_c::execute (vtable 0x809776A0 + 0x20) */
static void pcsmo_execute(GM_CTX) {
    I2_FN(0x8088DFB0u);
    { uint32_t ea_ = R(3) + PCSMO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088DFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8088DFE0: daPeachCastleSequenceMgrObj_c::setEatGlupDown (vtable 0x809776A0 + 0x90) */
static void pcsmo_setEatGlupDown(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088DFF0: daPeachCastleSequenceMgrObj_c::draw (vtable 0x809776A0 + 0x2C) */
static void pcsmo_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8088E000: daPeachCastleSequenceMgrObj_c::doDelete (vtable 0x809776A0 + 0x14) */
static void pcsmo_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8088E010: not read further (by use): calls disableDemoControl__7WLClassFb, demoControlAllPlayers__7WLClassFv */
static void pcsmo_8e010(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 25452);
        hle_disableDemoControl__7WLClassFb(ctx, base); return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25452);
    hle_demoControlAllPlayers__7WLClassFv(ctx, base); return;
}

/* 0x8088E040: not read further (by use): calls pcsmo_8e010 */
static void pcsmo_8e040(GM_CTX) {
    I2_FN(0x8088E040u);
    R(4) = 0x80430000u;
    R(0) = ld16(base, (SCENE_HALF));
    if (CMPU(R(0), 0x2EEu) == 0) {
        NV_R(31, 1);
        gm_set_u8(R(3) + 180, (uint8_t)R(31));
        R(4) = 0;
        BL(0x8088E070u, hle_fn_2_120860);
        R(4) = 0x80430000u;
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        gm_set_u32(R(3) + 88, R(31));
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        gm_set_u32(R(3) + 148, R(31));
    }
}

/* 0x8088E0A0: not read further (by use): calls pcsmo_8e010 */
static void pcsmo_8e0a0(GM_CTX) {
    I2_FN(0x8088E0A0u);
    R(4) = 1;
    NV_R(31, 0);
    gm_set_u8(R(3) + AC_POS_Z, (uint8_t)R(31));
    BL(0x8088E0C0u, hle_fn_2_120860);
    R(4) = 0x80430000u;
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    gm_set_u32(R(3) + 88, R(31));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    gm_set_u32(R(3) + 148, R(31));
}

/* 0x8088E0F0: daPeachCastleSequenceMgrObj_c::initializeState_Wait (its StateID's, sinit) */
static void pcsmo_initializeState_Wait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + AC_POS_Y, R(0));
    R(4) = 0x80430000u;
    gm_set_u32(R(3) + AC_POS_X, R(0));
    R(0) = gm_u8(STAGE_FLAG_21E);
    if (CMPS(R(0), 0) == 0) return;
    hle_fn_2_120890(ctx, base); return;
}

/* 0x8088E110: (empty; no StateID or vtable here refers to it) (by use) */
static void pcsmo_noop_8e110(GM_CTX) {
    return;
}

/* 0x8088E120: daPeachCastleSequenceMgrObj_c::executeState_Wait (its StateID's, sinit) */
static void pcsmo_executeState_Wait(GM_CTX) {
    I2_FN(0x8088E120u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + AC_POS_X);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = gm_u32(R(3) + 176);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 176, R(0));
            if (!CR_BIT(ctx, 1)) {
                BL(0x8088E180u, fn_800B4F80);
                R(0) = 0;
                gm_set_u8(R(31) + AC_POS_Z, (uint8_t)R(0));
                gm_set_u32(R(31) + AC_POS_Y, R(0));
                gm_set_u32(R(31) + AC_POS_X, R(0));
            }
            return;
        }
        return;
    }
    R(0) = gm_u8(R(3) + 180);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(4) = 20;
    R(0) = 1;
    gm_set_u32(R(3) + 176, R(4));
    gm_set_u32(R(3) + 172, R(0));
}

/* 0x8088E1B0: daPeachCastleSequenceMgrObj_c::finalizeState_Wait (its StateID's, sinit) */
static void pcsmo_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8088E1C0: not read further (by use): calls __dt__13dStageActor_cFv, _Z17FreeFromGameHeap1Pv */
static void pcsmo_8e1c0(GM_CTX) {
    I2_FN(0x8088E1C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8088E1ECu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8088E1FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8088E220: daPeachCastleSequenceMgrObj_c::dtor (vtable 0x809776A0 + 0x48) */
static void pcsmo_dtor(GM_CTX) {
    I2_FN(0x8088E220u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8088E260u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8088E26Cu, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8088E27Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8088E2A0: daPeachCastleSequenceMgrObj_c::removeCc (vtable 0x809776A0 + 0x98) */
static void pcsmo_removeCc(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E2B0: daPeachCastleSequenceMgrObj_c::cancelFunsuiActUpper (vtable 0x809776A0 + 0xBC) */
static void pcsmo_cancelFunsuiActUpper(GM_CTX) {
    I2_FN(0x8088E2B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088E2E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + FB_PARAM;
    } else {
        R(3) = 0;
    }
}

/* 0x8088E310: daPeachCastleSequenceMgrObj_c::cancelFunsuiActSide (vtable 0x809776A0 + 0xC0) */
static void pcsmo_cancelFunsuiActSide(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8088E320: not read further (by use): no calls; fields + 4, + 8 */
static void pcsmo_8e320(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E340: not read further (by use): no calls; fields + 4, + 8 */
static void pcsmo_8e340(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E360: not read further (by use): no calls; fields + 4, + 8 */
static void pcsmo_8e360(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + FB_PROF_NAME);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E380: daPeachCastleSequenceMgrObj_c::setEatSpitOut (vtable 0x809776A0 + 0x8C) */
static void pcsmo_setEatSpitOut(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E390: daPeachCastleSequenceMgrObj_c::eatMove (vtable 0x809776A0 + 0x94) */
static void pcsmo_eatMove(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E3A0: daPeachCastleSequenceMgrObj_c::reviveCc (vtable 0x809776A0 + 0x9C) */
static void pcsmo_reviveCc(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E3B0: daPeachCastleSequenceMgrObj_c::setAfterEatScale (vtable 0x809776A0 + 0xA0) */
static void pcsmo_setAfterEatScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E3C0: daPeachCastleSequenceMgrObj_c::calcSpitOutPos (vtable 0x809776A0 + 0xA4) */
static void pcsmo_calcSpitOutPos(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E3D0: daPeachCastleSequenceMgrObj_c::calcEatScaleRate (vtable 0x809776A0 + 0xA8) */
static void pcsmo_calcEatScaleRate(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E3E0: daPeachCastleSequenceMgrObj_c::calcEatInScale (vtable 0x809776A0 + 0xAC) */
static void pcsmo_calcEatInScale(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E480: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pcsmo_sinit(GM_CTX) {
    I2_FN(0x8088E480u);
    gptr sp = gm_frame_sp;
    R(7) = PCSMO_DATA_75B0;
    R(3) = R(7) + 592;
    R(6) = R(7) + 604;
    R(5) = R(7) + 616;
    R(4) = R(7) + 628;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 592));
    R(10) = gm_u32(R(7) + 604);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 7952;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 616);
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
    BL(0x8088E504u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 7952;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, PCSMO_DATA_7850);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8088E590;
    R(9) = gm_u32(sp + 24);
    R(5) = PCSMO_BSS_E0E0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 7952, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8088E570u, __register_global_object_8076D820);
}

/* 0x8088E680: the profile's build (PEACH_FOR_AIRSHIP_DEMO): new daPeachForAirshipDemo_c, its constructor inlined (the vtable 0x80977900) */
static void pfad_build(GM_CTX) {
    I2_FN(0x8088E680u);
    R(3) = 1616;
    BL(0x8088E694u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8088E6A0u, hle_fn_2_120F10);
    }
}

/* 0x8088E6B0: not read further (by use): no calls */
static void pfad_8e6b0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8088E6C0: daPeachForAirshipDemo_c::daPeachForAirshipDemo_c (by use: the build's constructor, the vtable 0x80977900) */
static void pfad_ctor(GM_CTX) {
    I2_FN(0x8088E6C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x8088E6E0u, hle___ct__5dEn_cFv);
    R(3) = R(29) + 1316;
    R(4) = PFAD_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x8088E6F4u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1344, R(31));
    R(3) = R(29) + 1348;
    BL(0x8088E704u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, R(29) + 1412);
    R(3) = R(30);
    BL(0x8088E710u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = PFAD_DATA_1528;
    gm_set_u32(R(30) + 0, R(3));
    R(4) = D_803295D8;
    gm_set_u32(R(29) + 1468, R(31));
    R(3) = R(29) + 1484;
    gm_set_u32(R(29) + 1472, R(4));
    gm_set_u32(R(29) + 1476, R(31));
    gm_set_u32(R(29) + 1480, R(31));
    BL(0x8088E73Cu, hle___ct__12mAllocator_cFv);
    R(3) = D_80329548;
    gm_set_u32(R(29) + 1472, R(3));
    R(4) = PFAD_MEMBER_VT_7BA8;
    gm_set_u32(R(29) + 1512, R(31));
    R(3) = R(29);
    gm_set_u32(R(29) + 1592, R(31));
    gm_set_u32(R(29) + 1596, R(31));
    gm_set_u32(R(29) + 1604, R(4));
    gm_set_u32(R(29) + 1608, R(29));
    BL(0x8088E76Cu, hle_fn_2_121670);
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8088E790: a member (vtable 0x80977BA8)'s destructor (this, flags; vtable 0x80977BA8) (by use) */
static void pfad_mvt7BA8_dtor(GM_CTX) {
    I2_FN(0x8088E790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8088E7B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8088E7D0: daPeachForAirshipDemo_c::dtor (vtable 0x80977900 + 0x48) */
static void pfad_dtor(GM_CTX) {
    I2_FN(0x8088E7D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1472;
        BL(0x8088E800u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8088E810u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x8088E81Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x8088E828u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8088E834u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8088E844u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8088E860: not read further (by use): calls setEntryByte34__Q23m3d11anmTexPat_cFUci */
static void pfad_8e860(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1464, (uint8_t)R(0));
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + 1472;
    hle_setEntryByte34__Q23m3d11anmTexPat_cFUci(ctx, base); return;
}

/* 0x8088E880: daPeachForAirshipDemo_c::create (vtable 0x80977900 + 0x8) */
static void pfad_create(GM_CTX) {
    I2_FN(0x8088E880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088E8A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088E8B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = PFAD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8088E8D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088E8E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8088E900: not read further (by use): no calls; fields + 96 */
static void pfad_8e900(GM_CTX) {
    gm_set_u32(R(3) + 1596, R(4));
    R(4) = PFAD_SID_CARRYAWAY;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088E920: not read further (by use): no calls */
static void pfad_8e920(GM_CTX) {
    gm_set_u32(R(3) + 1592, R(4));
}

/* 0x8088E930: daPeachForAirshipDemo_c::getLookatPos (vtable 0x80977900 + 0x70) */
static void pfad_getLookatPos(GM_CTX) {
    LFS(1, R(4) + 1556);
    LFS(0, R(4) + 1552);
    STFS(R(3) + 0, 0);
    STFS(R(3) + FB_PARAM, 1);
}

/* 0x8088E950: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, fn_8016A000 ..; fields + 1348, + 1468 (by use) */
static void pfad_createModel_e950(GM_CTX) {
    I2_FN(0x8088E950u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, PFAD_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8088E990u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x8088E9A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 32;
    BL(0x8088E9B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x8088E9DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x8088E9E4u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1604;
    BL(0x8088E9F0u, hle_fn_8016A000);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 40;
    BL(0x8088E9FCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x8088EA1Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 52;
    BL(0x8088EA28u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = sp + 28;
    R(5) = sp + 24;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 28, R(31));
    BL(0x8088EA50u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1468);
    R(3) = R(29) + 1472;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x8088EA70u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088EA88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1316;
    BL(0x8088EA90u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8088EAB0: not read further (by use): calls PSMTXTrans_801C0BD0, pfad_8ee20, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c; fields + 172, + 176, + 180, + 256, + 258, + 260, + 288, + 1528 */
static void pfad_8eab0(GM_CTX) {
    I2_FN(0x8088EAB0u);
    NV_R(31, 0);
    NV_R(30, PFAD_RO_A768);
    NV_R(29, R(3));
    LFS(0, R(30) + 84);
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    STFS(R(3) + 1516, 1);
    STFS(R(3) + 1520, 2);
    STFS(R(3) + 1524, 3);
    STFS(R(3) + 1528, 1);
    STFS(R(3) + 1532, 2);
    STFS(R(3) + 1536, 3);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    st16(base, (R(3) + AC_ANGLE_X), R(31));
    st16(base, (R(3) + AC_ANGLE_Y), R(31));
    st16(base, (R(3) + AC_ANGLE_Z), R(31));
    R(3) = R(3) + 124;
    BL(0x8088EB20u, PSMTXTrans_801C0BD0);
    R(3) = R(29);
    BL(0x8088EB28u, hle_fn_2_121670);
    LFS(0, R(30) + 88);
    R(4) = R(29);
    STFS(R(29) + 1560, 0);
    R(3) = R(29) + 492;
    R(5) = R(30) + 48;
    R(6) = R(30) + 32;
    STFS(R(29) + 1556, 0);
    R(7) = R(30) + 64;
    STFS(R(29) + 1552, 0);
    STFS(R(29) + 1572, 0);
    STFS(R(29) + 1568, 0);
    STFS(R(29) + 1564, 0);
    BL(0x8088EB5Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = R(30) + 0;
    LFS(0, R(30) + 88);
    LFS(5, R(30) + 92);
    R(4) = 3;
    LFS(2, R(3) + 4);
    LFS(1, R(3) + 8);
    R(3) = 1;
    FS(4, F(5) * F(2));
    LFS(3, R(29) + 1528);
    FS(2, F(5) * F(1));
    LFS(1, R(29) + 1532);
    R(0) = gm_u32(R(29) + AC_PROPERTIES);
    FS(3, F(3) + F(4));
    FS(1, F(1) + F(2));
    R(0) = R(0) | 0x8u;
    STFS(R(29) + AC_POS_X, 3);
    STFS(R(29) + AC_POS_Y, 1);
    STFS(R(29) + 1584, 0);
    STFS(R(29) + 1580, 0);
    STFS(R(29) + 1576, 0);
    gm_set_u8(R(29) + 1589, (uint8_t)R(31));
    gm_set_u8(R(29) + 1588, (uint8_t)R(31));
    gm_set_u32(R(29) + 1592, R(31));
    gm_set_u32(R(29) + 1596, R(31));
    gm_set_u8(R(29) + 1600, (uint8_t)R(31));
    gm_set_u32(R(29) + 896, R(4));
    gm_set_u32(R(29) + AC_PROPERTIES, R(0));
}

/* 0x8088EBF0: daPeachForAirshipDemo_c::preExecute (vtable 0x80977900 + 0x24) */
static void pfad_preExecute(GM_CTX) {
    I2_FN(0x8088EBF0u);
    NV_R(31, R(3));
    BL(0x8088EC08u, beforeExecute__5dEn_cFv_80095240);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x8088EC20u, hle_fn_2_121690);
        R(3) = 1;
    }
}

/* 0x8088EC40: daPeachForAirshipDemo_c::execute (vtable 0x80977900 + 0x20) */
static void pfad_execute(GM_CTX) {
    I2_FN(0x8088EC40u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088EC5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8088EC70: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void pfad_calcModel_ec70(GM_CTX) {
    I2_FN(0x8088EC70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8088EC98u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8088ECACu, hle_applyRotationZ__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8088ECC0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8088ECD4u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8088ECE0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8088ECECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8088ECF8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8088ED10: daPeachForAirshipDemo_c::postExecute (vtable 0x80977900 + 0x28) */
static void pfad_postExecute(GM_CTX) {
    I2_FN(0x8088ED10u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 660);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088ED44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x8088ED4Cu, hle_fn_2_1218D0);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8088ED58u, hle_afterExecute__5dEn_cFi);
}

/* 0x8088ED70: not read further (by use): no calls; fields + 96, + 840 */
static void pfad_8ed70(GM_CTX) {
    I2_FN(0x8088ED70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088ED94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, gm_u32(sp + 12));
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (int16_t)R(0);
}

/* 0x8088EDD0: not read further (by use): no calls */
static void pfad_8edd0(GM_CTX) {
    R(3) = 8192;
}

/* 0x8088EDE0: daPeachForAirshipDemo_c::draw (vtable 0x80977900 + 0x2C) */
static void pfad_draw(GM_CTX) {
    I2_FN(0x8088EDE0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088EDFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8088EE10: daPeachForAirshipDemo_c::doDelete (vtable 0x80977900 + 0x14) */
static void pfad_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8088EE20: not read further (by use): no calls; fields + 1540, + 1542, + 1544, + 1546, + 1548, + 1550 */
static void pfad_8ee20(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + 1540), R(0));
    st16(base, (R(3) + 1542), R(0));
    st16(base, (R(3) + 1544), R(0));
    st16(base, (R(3) + 1546), R(0));
    st16(base, (R(3) + 1548), R(0));
    st16(base, (R(3) + 1550), R(0));
}

/* 0x8088EE40: not read further (by use): calls SmoothRotation__FPsss; fields + 1548, + 1550 */
static void pfad_8ee40(GM_CTX) {
    I2_FN(0x8088EE40u);
    R(5) = 1024;
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + 1548));
    R(3) = R(3) + 1542;
    BL(0x8088EE64u, hle_SmoothRotation__FPsss);
    R(4) = (int16_t)ld16(base, (R(31) + 1550));
    R(3) = R(31) + 1544;
    R(5) = 512;
    BL(0x8088EE74u, hle_SmoothRotation__FPsss);
}

/* 0x8088EE90: not read further (by use): calls fn_80170980, CosFIdx__Q24nw4r4mathFf, sqrt__Q23EGG7Math_f_Ff, fn_801611C0; fields + 258, + 260, + 840, + 1548, + 1550, + 1552, + 1556, + 1564 */
static void pfad_8ee90(GM_CTX) {
    I2_FN(0x8088EE90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, PFAD_RO_A768);
    R(4) = gm_u32(R(3) + 1592);
    if (CMPS(R(4), 0) == 0) {
        return;
    }
    R(12) = gm_u32(R(4) + 96);
    R(3) = sp + 24;
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088EED0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 1592);
    R(3) = sp + 16;
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088EEE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, sp + 20);
    R(3) = R(31) + 1576;
    LFS(0, R(31) + 1556);
    LFS(2, sp + 24);
    FS(3, F(3) - F(0));
    LFS(1, R(31) + 1552);
    LFS(0, R(30) + 88);
    FS(1, F(2) - F(1));
    STFS(R(31) + 1580, 3);
    STFS(R(31) + 1576, 1);
    STFS(R(31) + 1584, 0);
    BL(0x8088EF18u, hle_fn_80170980);
    R(3) = R(30) + 0;
    R(0) = gm_u8(R(31) + 1588);
    LFS(1, R(3) + 24);
    LFS(0, R(30) + 96);
    gm_set_u8(R(31) + 1589, (uint8_t)R(0));
    FS(1, F(0) * F(1));
    BL(0x8088EF34u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(4, R(31) + 1576);
    LFS(3, R(31) + 1564);
    LFS(2, R(31) + 1580);
    LFS(0, R(31) + 1568);
    FS(3, F(4) * F(3));
    LFS(5, R(31) + 1584);
    FS(0, F(2) * F(0));
    LFS(2, R(31) + 1572);
    FS(2, F(5) * F(2));
    FS(0, F(3) + F(0));
    FS(0, F(2) + F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 1588, (uint8_t)R(0));
        return;
    }
    FS(1, F(4) * F(4));
    R(0) = 1;
    FS(0, F(5) * F(5));
    gm_set_u8(R(31) + 1588, (uint8_t)R(0));
    FS(1, F(1) + F(0));
    BL(0x8088EF8Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(2) = FU(1);
    LFS(1, R(31) + 1580);
    BL(0x8088EF98u, hle_fn_801611C0);
    R(4) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(0) = (int16_t)R(3);
    R(3) = (int16_t)R(4);
    R(0) = R(0) - R(3);
    st16(base, (R(31) + 1550), R(0));
    R(0) = (int16_t)R(0);
    if (CMPS(R(0), -4096) < 0) {
        R(0) = -4096;
        st16(base, (R(31) + 1550), R(0));
    } else {
        if (CMPS(R(0), 8192) > 0) {
            R(0) = 8192;
            st16(base, (R(31) + 1550), R(0));
        }
    }
    LFS(1, R(31) + 1576);
    LFS(2, R(31) + 1584);
    BL(0x8088EFE0u, hle_fn_801611C0);
    R(4) = 0x80430000u;
    R(6) = -12288;
    R(5) = gm_u8(D_8042C1A0);
    R(4) = R(4) - 15968;
    R(7) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = (int16_t)R(3);
    R(5) = (int8_t)R(5);
    st16(base, sp + 12, R(6));
    R(6) = (int16_t)R(7);
    R(0) = gm_u8(R(31) + 840);
    R(6) = R(3) - R(6);
    st16(base, sp + 14, R(5));
    R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = sp + 12;
    R(7) = (int16_t)ld16(base, (R(3) + R(5)));
    R(8) = (int16_t)R(6);
    R(4) = gm_u8(R(4) + 1);
    R(0) = 12288;
    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(7));
    st16(base, (R(31) + 1548), R(6));
    R(3) = (int8_t)R(4);
    st16(base, sp + 8, R(3));
    st16(base, sp + 10, R(0));
    if (CR_BIT(ctx, 0)) {
        st16(base, (R(31) + 1548), R(7));
        return;
    }
    R(3) = sp + 8;
    R(0) = (int16_t)ld16(base, (R(3) + R(5)));
    if (CMPS(R(8), R(0)) > 0) {
        st16(base, (R(31) + 1548), R(0));
    }
}

/* 0x8088F080: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, fn_80170980 */
static void pfad_8f080(GM_CTX) {
    I2_FN(0x8088F080u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x8088F09Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = PFAD_DATA_78C8;
    BL(0x8088F0B0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 24;
    BL(0x8088F0D0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = R(31) + 1552;
    BL(0x8088F0DCu, hle_fn_8016F130);
    LFS(0, sp + 24);
    R(3) = R(31) + 1564;
    LFS(1, sp + 40);
    LFS(2, sp + 56);
    STFS(sp + 12, 0);
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    STFS(R(31) + 1564, 0);
    STFS(R(31) + 1568, 1);
    STFS(R(31) + 1572, 2);
    BL(0x8088F108u, hle_fn_80170980);
}

/* 0x8088F120: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 1588, + 1589, + 1592 (by use) */
static void pfad_playSound_f120(GM_CTX) {
    I2_FN(0x8088F120u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = gm_u32(R(3) + 1592);
    if (CMPS(R(4), 0) == 0) {
        return;
    }
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0x138u) != 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 1588);
    R(4) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 1589);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(5) + 172;
        BL(0x8088F188u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 1092;
        R(6) = 0;
        BL(0x8088F19Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x8088F1B0: probably an animation bound (bind / bindAnim); calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setCurrentFrame__Q23m3d6fanm_cFf, setUpdateRate__Q23m3d6banm_cFf ..; fields + 258, + 1348 (by use) */
static void pfad_setAnim_f1b0(GM_CTX) {
    I2_FN(0x8088F1B0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(29, PFAD_RO_A768);
    NV_R(28, R(3));
    LFS(0, R(29) + 88);
    LFS(1, R(29) + 100);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    BL(0x8088F1F4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(28) + 840, (uint8_t)R(3));
    NV_R(30, 0x80970000u);
    R(3) = R(28) + 1344;
    R(4) = R(30) + 30908;
    BL(0x8088F208u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x8088F220u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 88);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1412;
    BL(0x8088F230u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, R(29) + 0);
    R(3) = R(28) + 1412;
    LFS(1, R(31) + 28);
    BL(0x8088F240u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(29) + 84);
    R(3) = R(28) + 1412;
    BL(0x8088F24Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 1344;
    R(4) = R(30) + 30908;
    BL(0x8088F258u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1468, R(3));
    R(4) = R(28) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1472;
    R(7) = 0;
    BL(0x8088F278u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088F290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 28);
    R(3) = R(28) + 1472;
    R(4) = 0;
    BL(0x8088F2A0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(29) + 84);
    R(3) = R(28) + 1472;
    R(4) = 0;
    BL(0x8088F2B0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = 0;
    st16(base, (R(28) + AC_ANGLE_Y), R(0));
}

/* 0x8088F2E0: (empty; no StateID or vtable here refers to it) (by use) */
static void pfad_noop_8f2e0(GM_CTX) {
    return;
}

/* 0x8088F2F0: not read further (by use): calls HandleYSpeed, doSpriteMovement, checkFootEnm__5dBc_cFv, isAnimationDone__Q23m3d6fanm_cFv; fields + 96, + 1348, + 1472 */
static void pfad_8f2f0(GM_CTX) {
    I2_FN(0x8088F2F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8088F318u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088F32Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8088F334u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8088F33Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x8088F344u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1412;
    BL(0x8088F360u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PFAD_SID_DEMOFIND;
        ctx->ctr = R(12);
        { ctx->lr = 0x8088F384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8088F3A0: daPeachForAirshipDemo_c::initializeState_DemoFind (its StateID's, sinit) */
static void pfad_initializeState_DemoFind(GM_CTX) {
    I2_FN(0x8088F3A0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(30, PFAD_RO_A768);
    NV_R(29, R(3));
    LFS(0, R(30) + 100);
    STFS(R(3) + AC_ACCEL_Y, 0);
    BL(0x8088F3D4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, (uint8_t)R(3));
    NV_R(31, 0x80970000u);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 30928;
    BL(0x8088F3E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 1;
    BL(0x8088F400u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(30) + 88);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x8088F410u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(30) + 84);
    R(3) = R(29) + 1412;
    BL(0x8088F41Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(29) + 1344;
    R(4) = R(31) + 30928;
    BL(0x8088F428u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    BL(0x8088F448u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088F460u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 84);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x8088F470u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = 0;
    gm_set_u8(R(29) + 1600, (uint8_t)R(0));
}

/* 0x8088F4A0: daPeachForAirshipDemo_c::finalizeState_DemoFind (its StateID's, sinit) */
static void pfad_finalizeState_DemoFind(GM_CTX) {
    return;
}

/* 0x8088F4B0: daPeachForAirshipDemo_c::executeState_DemoFind (its StateID's, sinit) */
static void pfad_executeState_DemoFind(GM_CTX) {
    I2_FN(0x8088F4B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, PFAD_RO_A768);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8088F4E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088F4FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8088F504u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x8088F50Cu, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x8088F514u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 88);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(29) + 1600);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(30) + 104);
        R(3) = R(29) + 1412;
        BL(0x8088F53Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 24;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(29) + AC_POS_X;
            BL(0x8088F558u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 24;
            R(4) = 1090;
            R(6) = 0;
            BL(0x8088F56Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        } else {
            LFS(1, R(30) + 108);
            R(3) = R(29) + 1412;
            BL(0x8088F57Cu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = R(29) + AC_POS_X;
                BL(0x8088F598u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 16;
                R(4) = 1091;
                R(6) = 0;
                BL(0x8088F5ACu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
    }
    R(3) = R(29) + 1412;
    BL(0x8088F5B4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        NV_R(31, 0x80970000u);
        gm_set_u8(R(29) + 1600, (uint8_t)R(0));
        R(3) = R(29) + 1344;
        R(4) = R(31) + 30940;
        BL(0x8088F5D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(29) + 1412;
        R(4) = R(29) + 1348;
        R(5) = sp + 12;
        R(6) = 0;
        BL(0x8088F5ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(30) + 88);
        R(3) = R(29) + 1348;
        R(4) = R(29) + 1412;
        BL(0x8088F5FCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(30) + 84);
        R(3) = R(29) + 1412;
        BL(0x8088F608u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = R(29) + 1344;
        R(4) = R(31) + 30940;
        BL(0x8088F614u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(29) + 1468, R(3));
        R(4) = R(29) + 1348;
        R(5) = sp + 8;
        R(6) = 0;
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1472;
        R(7) = 0;
        BL(0x8088F634u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(4) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088F64Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(30) + 84);
        R(3) = R(29) + 1472;
        R(4) = 0;
        BL(0x8088F65Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(29);
    BL(0x8088F664u, hle_fn_2_121970);
    R(3) = R(29);
    BL(0x8088F66Cu, hle_fn_2_1216E0);
}

/* 0x8088F690: daPeachForAirshipDemo_c::initializeState_CarryAway (its StateID's, sinit) */
static void pfad_initializeState_CarryAway(GM_CTX) {
    I2_FN(0x8088F690u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(31, 0x80940000u);
    LFS(0, F_0);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    BL(0x8088F6C0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30) + 1344;
    R(4) = PFAD_DATA_78EC;
    BL(0x8088F6D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8088F6ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) - 22592);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x8088F6FCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1412;
    LFS(1, F_1);
    BL(0x8088F70Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80430000u;
    R(3) = sp + 24;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + AC_POS_X;
    BL(0x8088F720u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 24;
    R(4) = 1434;
    R(6) = 0;
    BL(0x8088F734u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x8088F748u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 1093;
    R(6) = 0;
    BL(0x8088F75Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    BL(0x8088F764u, hle_fn_2_121670);
    R(0) = 0;
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
}

/* 0x8088F790: daPeachForAirshipDemo_c::finalizeState_CarryAway (its StateID's, sinit) */
static void pfad_finalizeState_CarryAway(GM_CTX) {
    return;
}

/* 0x8088F7A0: daPeachForAirshipDemo_c::executeState_CarryAway (its StateID's, sinit) */
static void pfad_executeState_CarryAway(GM_CTX) {
    I2_FN(0x8088F7A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x8088F7C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 1596);
    LFS(0, R(3) + 172);
    STFS(R(31) + AC_POS_X, 0);
    LFS(0, R(3) + 176);
    STFS(R(31) + AC_POS_Y, 0);
    LFS(0, R(3) + 180);
    STFS(R(31) + AC_POS_Z, 0);
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (R(31) + AC_ANGLE_X), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x8088F810: a member's virtual (its vtable 0x80977BA8 + 0xC) (by use) */
static void pfad_mvt7BA8_C(GM_CTX) {
    I2_FN(0x8088F810u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(27, R(3));
    NV_R(28, R(5));
    R(3) = R(6);
    BL(0x8088F83Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(30, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(3) + R(30);
    } else {
        R(3) = 0;
    }
    R(4) = PFAD_DATA_78C8;
    BL(0x8088F864u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(0) = cntlzw(R(3));
    NV_R(29, rotl32(R(0), 27) & 0x7FFFFFFu);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + R(30);
    } else {
        R(3) = 0;
    }
    R(4) = PFAD_DATA_78F8;
    BL(0x8088F88Cu, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = cntlzw(R(3));
    NV_R(30, rotl32(R(0), 27) & 0x7FFFFFFu);
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(30), 0) == 0) {
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = gm_u32(R(27) + 4);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(4) = 0x80940000u;
    R(0) = (int16_t)ld16(base, (R(3) + 1544));
    R(3) = R(28);
    { uint32_t ea_ = (R(4) - 22568); FU(1) = ld64(base, ea_); }
    R(4) = sp + 8;
    R(0) = ((int32_t)R(0) * 90);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
    { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x8088F8E4u, hle_fn_80241710);
    if (CMPS(R(29), 0) != 0) {
        LFS(0, sp + 16);
        FS(0, F(0) - F(31));
        STFS(sp + 16, 0);
    }
    if (CMPS(R(30), 0) != 0) {
        LFS(0, sp + 16);
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
    }
    R(3) = R(28);
    R(4) = sp + 8;
    BL(0x8088F918u, hle_fn_80241AA0);
    R(11) = sp + 64;
}

/* 0x8088F940: not read further (by use): no calls */
static void pfad_8f940(GM_CTX) {
    R(3) = 2048;
}

/* 0x8088F950: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pfad_sinit(GM_CTX) {
    I2_FN(0x8088F950u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, PFAD_PROFILE);
    R(5) = R(29) + 872;
    R(11) = gm_u32(R(29) + 872);
    R(4) = R(29) + 884;
    R(3) = R(29) + 896;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, PFAD_BSS_E128);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 980);
    R(8) = gm_u32(R(29) + 884);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 896);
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
    BL(0x8088F9D0u, hle_fn_2_120F00);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x8088F9E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(31, gm_u32(sp + 104));
    NV_R(27, gm_u32(sp + 108));
    R(12) = gm_u32(sp + 112);
    R(6) = PFAD_DATA_7CE0;
    R(11) = gm_u32(sp + 92);
    R(10) = gm_u32(sp + 96);
    R(9) = gm_u32(sp + 100);
    NV_R(30, PFAD_DATA_7D14);
    R(8) = gm_u32(sp + 80);
    R(4) = D_8088FC50;
    R(7) = gm_u32(sp + 84);
    R(5) = R(28) + 0;
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(27));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(6));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8088FA54u, __register_global_object_8076D820);
    R(3) = R(29) + 908;
    R(6) = R(29) + 920;
    R(5) = R(29) + 932;
    NV_R(27, gm_u32(R(29) + 908));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1024;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 920);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 932);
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
    BL(0x8088FAB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80890000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 1040;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 64;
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
    BL(0x8088FB14u, __register_global_object_8076D820);
    R(3) = R(29) + 944;
    R(6) = R(29) + 956;
    R(5) = R(29) + 968;
    NV_R(27, gm_u32(R(29) + 944));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1068;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 956);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 968);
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
    BL(0x8088FB74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 1040;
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
    BL(0x8088FBD0u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x8088FF90: the profile's build (PEACH_FOR_CASTLE_DEMO): new daPeachForCastleDemo_c, its constructor inlined (the vtable 0x80977DB0) */
static void pfcd_build(GM_CTX) {
    I2_FN(0x8088FF90u);
    R(3) = 1488;
    BL(0x8088FFA4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8088FFB0u, hle_fn_2_122850);
    }
}

/* 0x8088FFC0: not read further (by use): no calls */
static void pfcd_8ffc0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8088FFD0: not read further (by use): no calls */
static void pfcd_8ffd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8088FFE0: not read further (by use): no calls */
static void pfcd_8ffe0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8088FFF0: not read further (by use): no calls */
static void pfcd_8fff0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x80890000: daPeachForCastleDemo_c::daPeachForCastleDemo_c (by use: the build's constructor, the vtable 0x80977DB0) */
static void pfcd_ctor(GM_CTX) {
    I2_FN(0x80890000u);
    NV_R(30, R(3));
    BL(0x8089001Cu, hle___ct__5dEn_cFv);
    R(3) = R(30) + 1316;
    R(4) = PFCD_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80890030u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(30) + 1344, R(0));
    R(3) = R(30) + 1348;
    BL(0x80890040u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(30) + 1412);
    R(3) = R(31);
    BL(0x8089004Cu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(30);
    R(4) = PFCD_DATA_1528;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x80890080: daPeachForCastleDemo_c::dtor (vtable 0x80977DB0 + 0x48) */
static void pfcd_dtor(GM_CTX) {
    I2_FN(0x80890080u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808900B4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x808900C0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x808900CCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808900D8u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808900E8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80890110: daPeachForCastleDemo_c::create (vtable 0x80977DB0 + 0x8) */
static void pfcd_create(GM_CTX) {
    I2_FN(0x80890110u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    { ctx->lr = 0x80890134u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    { ctx->lr = 0x80890148u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = PFCD_SID_DEMOWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80890164u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80890178u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80890190: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void pfcd_createModel_190(GM_CTX) {
    I2_FN(0x80890190u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, PFCD_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808901D0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x808901E8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 32;
    BL(0x808901F8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089021Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80890224u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 40;
    BL(0x80890230u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80890250u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80890258u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80890280: not read further (by use): calls PSMTXTrans_801C0BD0; fields + 172, + 176, + 180, + 256, + 258, + 260, + 840 */
static void pfcd_90280(GM_CTX) {
    I2_FN(0x80890280u);
    R(5) = 0x80940000u;
    R(6) = 0;
    LFS(0, F_1_A7FC);
    R(4) = D_8042C1A4;
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(3) + AC_POS_X);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    STFS(R(3) + 1468, 1);
    STFS(R(3) + 1472, 2);
    STFS(R(3) + 1476, 3);
    gm_set_u8(R(3) + 1480, (uint8_t)R(6));
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    st16(base, (R(3) + AC_ANGLE_X), R(6));
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
    st16(base, (R(3) + AC_ANGLE_Z), R(6));
    R(3) = R(3) + 124;
    BL(0x808902E8u, PSMTXTrans_801C0BD0);
    R(3) = 1;
}

/* 0x80890300: daPeachForCastleDemo_c::execute (vtable 0x80977DB0 + 0x20) */
static void pfcd_execute(GM_CTX) {
    I2_FN(0x80890300u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80890328u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80890330u, hle_fn_2_122CC0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    { ctx->lr = 0x80890344u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80890360: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80170980, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 124, + 128, + 132, + 140, + 144, + 148, + 156, + 160 (by use) */
static void pfcd_calcModel_360(GM_CTX) {
    I2_FN(0x80890360u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1480);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(3) + 124);
        STFS(sp + 36, 0);
        LFS(0, R(3) + 140);
        STFS(sp + 40, 0);
        LFS(0, R(3) + 156);
        STFS(sp + 44, 0);
        LFS(0, R(3) + 128);
        STFS(sp + 24, 0);
        LFS(0, R(3) + 144);
        STFS(sp + 28, 0);
        LFS(0, R(3) + 160);
        STFS(sp + 32, 0);
        LFS(0, R(3) + 132);
        STFS(sp + 12, 0);
        LFS(0, R(3) + 148);
        STFS(sp + 16, 0);
        LFS(0, R(3) + 164);
        R(3) = sp + 36;
        STFS(sp + 20, 0);
        BL(0x808903D0u, hle_fn_80170980);
        R(3) = sp + 24;
        BL(0x808903D8u, hle_fn_80170980);
        R(3) = sp + 12;
        BL(0x808903E0u, hle_fn_80170980);
        LFS(0, sp + 36);
        R(3) = R(31) + 124;
        STFS(R(31) + 124, 0);
        R(4) = sp + 8;
        R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
        LFS(0, sp + 40);
        STFS(R(31) + 140, 0);
        LFS(0, sp + 44);
        STFS(R(31) + 156, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 128, 0);
        LFS(0, sp + 28);
        STFS(R(31) + 144, 0);
        LFS(0, sp + 32);
        STFS(R(31) + 160, 0);
        LFS(0, sp + 12);
        STFS(R(31) + 132, 0);
        LFS(0, sp + 16);
        STFS(R(31) + 148, 0);
        LFS(0, sp + 20);
        STFS(R(31) + 164, 0);
        st16(base, sp + 8, R(0));
        BL(0x8089043Cu, hle_applyRotationY__4mMtxFPs);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 124;
        BL(0x80890448u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1348;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x80890454u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    }
}

/* 0x80890470: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c, fn_2_BFCD0_8082D480 */
static void pfcd_90470(GM_CTX) {
    I2_FN(0x80890470u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 27;
    BL(0x80890494u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808904A4u, hle_fn_2_BFCD0);
        LFS(0, R(31) + 2272);
        R(0) = 1;
        STFS(R(30) + 124, 0);
        LFS(0, R(31) + 2276);
        STFS(R(30) + 128, 0);
        LFS(0, R(31) + 2280);
        STFS(R(30) + 132, 0);
        LFS(0, R(31) + 2284);
        STFS(R(30) + 136, 0);
        LFS(0, R(31) + 2288);
        STFS(R(30) + 140, 0);
        LFS(0, R(31) + 2292);
        STFS(R(30) + 144, 0);
        LFS(0, R(31) + 2296);
        STFS(R(30) + 148, 0);
        LFS(0, R(31) + 2300);
        STFS(R(30) + 152, 0);
        LFS(0, R(31) + 2304);
        STFS(R(30) + 156, 0);
        LFS(0, R(31) + 2308);
        STFS(R(30) + 160, 0);
        LFS(0, R(31) + 2312);
        STFS(R(30) + 164, 0);
        LFS(0, R(31) + 2316);
        STFS(R(30) + 168, 0);
        gm_set_u8(R(30) + 1480, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(30) + 1480, (uint8_t)R(0));
    }
}

/* 0x80890530: not read further (by use): no calls; fields + 96, + 840 */
static void pfcd_90530(GM_CTX) {
    I2_FN(0x80890530u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    { ctx->lr = 0x80890554u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(31, gm_u32(sp + 12));
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (int16_t)R(0);
}

/* 0x80890590: not read further (by use): no calls */
static void pfcd_90590(GM_CTX) {
    R(3) = 8192;
}

/* 0x808905A0: daPeachForCastleDemo_c::draw (vtable 0x80977DB0 + 0x2C) */
static void pfcd_draw(GM_CTX) {
    I2_FN(0x808905A0u);
    R(0) = gm_u8(R(3) + 1480);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808905C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808905E0: daPeachForCastleDemo_c::doDelete (vtable 0x80977DB0 + 0x14) */
static void pfcd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808905F0: probably an animation bound (bind / bindAnim); calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 258, + 840 (by use) */
static void pfcd_setAnim_5f0(GM_CTX) {
    I2_FN(0x808905F0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(31, PFCD_RO_A7F8);
    NV_R(30, R(3));
    LFS(0, R(31) + 8);
    STFS(R(3) + AC_ACCEL_Y, 0);
    BL(0x80890620u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, (uint8_t)R(3));
    R(3) = R(30) + 1344;
    R(4) = PFCD_DATA_7D70;
    BL(0x80890634u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x8089064Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 12);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x8089065Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 4);
    R(3) = R(30) + 1412;
    BL(0x80890668u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
}

/* 0x808906A0: (empty; no StateID or vtable here refers to it) (by use) */
static void pfcd_noop_906a0(GM_CTX) {
    return;
}

/* 0x808906B0: not read further (by use): no calls */
static void pfcd_906b0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808906C0: probably an animation bound (bind / bindAnim); calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void pfcd_setAnim_6c0(GM_CTX) {
    I2_FN(0x808906C0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x808906DCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31) + 1344;
    R(4) = PFCD_DATA_7D7C;
    BL(0x808906F0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80890708u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_0_A804);
    R(4) = R(31) + 1412;
    BL(0x8089071Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_A7FC);
    BL(0x8089072Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80890750: (empty; no StateID or vtable here refers to it) (by use) */
static void pfcd_noop_90750(GM_CTX) {
    return;
}

/* 0x80890760: probably an animation bound (bind / bindAnim); calls search__7fBase_cF6ActorsP7fBase_c, isAnimationDone__Q23m3d6fanm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 96, + 864, + 1280, + 1348 (by use) */
static void pfcd_setAnim_760(GM_CTX) {
    I2_FN(0x80890760u);
    gptr sp = gm_frame_sp;
    NV_R(31, PFCD_RO_A7F8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80890794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = 27;
            R(4) = 0;
            BL(0x80890824u, hle_search__7fBase_cF6ActorsP7fBase_c);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8089083Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = PFCD_BSS_A9EC;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80890854u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(4) = R(31) + 0;
            R(3) = gm_u32(R(30) + 864);
            R(4) = ld16(base, (R(4) + 2));
            R(0) = R(3) + 1;
            st16(base, (R(30) + 1280), R(4));
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(0) = ld16(base, (R(30) + 1280));
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = PFCD_SID_DEMOHELPME;
                ctx->ctr = R(12);
                { ctx->lr = 0x808908A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
        return;
    }
    R(3) = R(30) + 1412;
    BL(0x808907BCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(30) + 1344;
    R(4) = PFCD_DATA_7D88;
    BL(0x808907D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x808907ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 12);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x808907FCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 4);
    R(3) = R(30) + 1412;
    BL(0x80890808u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(30) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x808908C0: not read further (by use): no calls; fields + 96 */
static void pfcd_908c0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808908D0: (empty; no StateID or vtable here refers to it) (by use) */
static void pfcd_noop_908d0(GM_CTX) {
    return;
}

/* 0x808908E0: probably an animation bound (bind / bindAnim); calls search__7fBase_cF6ActorsP7fBase_c, isAnimationDone__Q23m3d6fanm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf; fields + 864, + 1348 (by use) */
static void pfcd_setAnim_8e0(GM_CTX) {
    I2_FN(0x808908E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80890908u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = 27;
            R(4) = 0;
            BL(0x80890998u, hle_search__7fBase_cF6ActorsP7fBase_c);
            if (CMPS(R(3), 0) != 0) {
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x808909B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = PFCD_BSS_A9EC;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x808909C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(31) + 864);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(31) + 864, R(0));
                }
            }
            return;
        }
        return;
    }
    R(3) = R(31) + 1412;
    BL(0x80890928u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = R(31) + 1344;
    R(4) = PFCD_DATA_7D88;
    BL(0x80890940u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80890958u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_0_A804);
    R(4) = R(31) + 1412;
    BL(0x8089096Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_A7FC);
    BL(0x8089097Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(31) + 864);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x808909F0: probably an animation bound (bind / bindAnim); calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void pfcd_setAnim_9f0(GM_CTX) {
    I2_FN(0x808909F0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + AC_POS_X;
    NV_R(31, R(3));
    BL(0x80890A0Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, (uint8_t)R(3));
    R(3) = R(31) + 1344;
    R(4) = PFCD_DATA_7D9C;
    BL(0x80890A20u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80890A38u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(1, F_5);
    R(4) = R(31) + 1412;
    BL(0x80890A4Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1_A7FC);
    BL(0x80890A5Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80890A80: (empty; no StateID or vtable here refers to it) (by use) */
static void pfcd_noop_90a80(GM_CTX) {
    return;
}

/* 0x80890A90: probably an animation bound (bind / bindAnim); calls querySomething__Q23m3d6fanm_cFv, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, isAnimationDone__Q23m3d6fanm_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb ..; fields + 864, + 1348 (by use) */
static void pfcd_setAnim_a90(GM_CTX) {
    I2_FN(0x80890A90u);
    gptr sp = gm_frame_sp;
    NV_R(31, PFCD_RO_A7F8);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80890AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 864);
    if (CMPS(R(0), 1) == 0) {
        LFS(1, R(31) + 20);
        R(3) = R(29) + 1412;
        BL(0x80890AE0u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(29) + AC_POS_X;
            BL(0x80890AFCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 16;
            R(4) = 1089;
            R(6) = 0;
            BL(0x80890B10u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(3) = R(29) + 1412;
        BL(0x80890B18u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(29) + 1344;
            R(4) = PFCD_DATA_7D88;
            BL(0x80890B30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(29) + 1412;
            R(4) = R(29) + 1348;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80890B48u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 12);
            R(3) = R(29) + 1348;
            R(4) = R(29) + 1412;
            BL(0x80890B58u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 4);
            R(3) = R(29) + 1412;
            BL(0x80890B64u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(29) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 864, R(0));
        }
    }
}

/* 0x80890B90: not read further (by use): no calls */
static void pfcd_90b90(GM_CTX) {
    R(3) = 2048;
}

/* 0x80890BA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pfcd_sinit(GM_CTX) {
    I2_FN(0x80890BA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(29, PFCD_PROFILE);
    R(5) = R(29) + 840;
    R(11) = gm_u32(R(29) + 840);
    R(4) = R(29) + 852;
    R(3) = R(29) + 864;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, PFCD_BSS_E1E8);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 984);
    R(8) = gm_u32(R(29) + 852);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 864);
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
    BL(0x80890C20u, hle_fn_2_122810);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80890C30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    NV_R(30, PFCD_DATA_81CC);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80890000u);
    R(9) = gm_u32(sp + 132);
    R(4) = R(31) + 3968;
    R(8) = gm_u32(sp + 136);
    R(5) = R(28) + 0;
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80890C9Cu, __register_global_object_8076D820);
    R(5) = R(29) + 876;
    R(4) = R(29) + 888;
    R(3) = R(29) + 900;
    R(11) = gm_u32(R(29) + 876);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1028);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 888);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 900);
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
    BL(0x80890CF8u, hle_fn_2_122820);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80890D08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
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
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80890D68u, __register_global_object_8076D820);
    R(5) = R(29) + 912;
    R(4) = R(29) + 924;
    R(3) = R(29) + 936;
    R(11) = gm_u32(R(29) + 912);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1072);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 924);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 936);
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
    BL(0x80890DC4u, hle_fn_2_122830);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80890DD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80890E34u, __register_global_object_8076D820);
    R(5) = R(29) + 948;
    R(4) = R(29) + 960;
    R(3) = R(29) + 972;
    R(11) = gm_u32(R(29) + 948);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1112);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 960);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 972);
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
    BL(0x80890E90u, hle_fn_2_122840);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80890EA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 3968;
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
    BL(0x80890F00u, __register_global_object_8076D820);
    R(11) = sp + 192;
}

/* 0x808912C0: the profile's build (POW_BLOCK): new daPowBlock_c, its constructor inlined (the vtable 0x80978290) */
static void pb_build(GM_CTX) {
    I2_FN(0x808912C0u);
    R(3) = 1464;
    BL(0x808912DCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808912ECu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = PB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80891300u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x80891310u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1072);
        R(3) = R(30);
        BL(0x8089131Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1228;
        R(4) = PB_DATA_1528;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x80891330u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x80891350: daPowBlock_c::create (vtable 0x80978290 + 0x8) */
static void pb_create(GM_CTX) {
    I2_FN(0x80891350u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(31, PB_RO_A818);
    NV_R(30, R(3));
    LFS(3, R(3) + AC_POS_Y);
    LFS(4, R(3) + AC_POS_X);
    FU(0) = FU(3) ^ 0x8000000000000000ull;
    LFS(2, R(3) + AC_POS_Z);
    FU(1) = fctiw_bits(F(4), 1);
    STFS(R(3) + 1128, 4);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    R(5) = gm_u32(sp + 20);
    STFS(R(3) + 1132, 3);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    STFS(R(3) + 1136, 2);
    R(3) = gm_u32(R(7) - 25136);
    R(6) = gm_u8(R(6) - 25304);
    BL(0x808913C0u, hle_CoinGetBitCheck__5dBg_cFUsUsi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x808913D0u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(3) = R(30);
        BL(0x808913E0u, hle_fn_2_123CE0);
        LFS(3, R(31) + 40);
        R(3) = R(30);
        LFS(1, R(31) + 48);
        LFS(2, R(31) + 44);
        LFS(0, R(31) + 52);
        FS(1, F(1) * F(3));
        STFS(R(30) + 1140, 3);
        STFS(R(30) + 1144, 3);
        STFS(R(30) + AC_SCALE_X, 2);
        STFS(R(30) + AC_SCALE_Y, 2);
        STFS(R(30) + AC_SCALE_Z, 2);
        STFS(R(30) + 208, 0);
        STFS(R(30) + 212, 1);
        STFS(R(30) + 216, 0);
        BL(0x8089141Cu, hle_fn_2_1240A0);
        R(6) = 0x80430000u;
        R(5) = 0x80430000u;
        LFS(3, R(31) + 52);
        LFS(2, R(31) + 40);
        R(3) = R(30) + 916;
        LFS(1, F_80);
        R(4) = PB_SID_WAIT;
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
        { ctx->lr = 0x80891468u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80891490: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void pb_createModel_1490(GM_CTX) {
    I2_FN(0x80891490u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, PB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808914D0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 32;
    R(3) = R(3) + 4;
    BL(0x808914E8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 32;
    BL(0x808914F8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089151Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x80891524u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 44;
    BL(0x80891530u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 976;
    R(7) = 0;
    BL(0x80891550u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 976;
    BL(0x80891558u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80891580: daPowBlock_c::execute (vtable 0x80978290 + 0x20) */
static void pb_execute(GM_CTX) {
    I2_FN(0x80891580u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808915A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1228;
    BL(0x808915B0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808915BCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808915E0: daPowBlock_c::draw (vtable 0x80978290 + 0x2C) */
static void pb_draw(GM_CTX) {
    I2_FN(0x808915E0u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808915FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80891610: daPowBlock_c::deleteReady (vtable 0x80978290 + 0x38) */
static void pb_deleteReady(GM_CTX) {
    return;
}

/* 0x80891620: daPowBlock_c::doDelete (vtable 0x80978290 + 0x14) */
static void pb_doDelete(GM_CTX) {
    I2_FN(0x80891620u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = R(3) + 328;
    BL(0x80891644u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29) + 1228;
    BL(0x8089164Cu, hle_release__9dBg_ctr_cFv);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x80891658u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x8089166Cu, hle_search__7fBase_cFUi);
            if (CMPU(R(3), R(29)) == 0) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x80891680u, hle_fn_8012E510);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808916B0: probably the model's matrix (setDrawMatrix / calcWorld); calls pb_91af0, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 0, + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void pb_calcModel_16b0(GM_CTX) {
    I2_FN(0x808916B0u);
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
    { ctx->lr = 0x80891704u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PB_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089171Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = sp + 28;
        BL(0x80891738u, hle_fn_2_124340);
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
    BL(0x8089176Cu, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80891780u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80891794u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808917A8u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808917BCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808917C8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808917D4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x808917E0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80891800: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void pb_91800(GM_CTX) {
    I2_FN(0x80891800u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x80891824u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1216;
    BL(0x80891830u, hle_fn_8016F130);
}

/* 0x80891850: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList, pb_91950, set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c, entry__9dBg_ctr_cFv; fields + 911, + 1140, + 1144 */
static void pb_91850(GM_CTX) {
    I2_FN(0x80891850u);
    NV_R(31, PB_RO_A818);
    NV_R(30, R(3));
    LFS(2, R(31) + 48);
    R(4) = R(30);
    LFS(1, R(3) + 1140);
    R(5) = R(31) + 4;
    LFS(0, R(3) + 1144);
    R(3) = R(3) + 328;
    FS(31, F(2) * F(1));
    FS(30, F(2) * F(0));
    BL(0x808918A4u, hle_ActivePhysics_InitWithStruct);
    LFS(0, R(31) + 44);
    R(3) = R(30) + 328;
    LFS(1, R(31) + 52);
    FS(0, F(0) + F(30));
    STFS(R(30) + 356, 1);
    STFS(R(30) + 360, 30);
    STFS(R(30) + 364, 31);
    STFS(R(30) + 368, 0);
    BL(0x808918C8u, hle_ActivePhysics_AddToList);
    R(3) = R(30);
    BL(0x808918D0u, hle_fn_2_1241A0);
    FU(3) = FU(31);
    FU(1) = FU(31) ^ 0x8000000000000000ull;
    LFS(2, R(30) + 1144);
    LFS(4, R(31) + 52);
    R(4) = R(30);
    R(3) = R(30) + 1228;
    R(5) = FN_PB_91D60;
    R(6) = FN_PB_91C80;
    R(7) = FN_PB_91E60;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x80891910u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = gm_u8(R(30) + 911);
    R(0) = 2368;
    gm_set_u8(R(30) + 1450, (uint8_t)R(3));
    R(3) = R(30) + 1228;
    gm_set_u32(R(30) + 1436, R(0));
    BL(0x80891928u, hle_entry__9dBg_ctr_cFv);
}

/* 0x80891950: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void pb_91950(GM_CTX) {
    R(11) = 0x10000u;
    R(12) = 0;
    R(10) = 1;
    R(9) = 16384;
    R(8) = R(11) - 16384;
    R(0) = R(11) - 32768;
    gm_set_u32(R(3) + 1148, R(12));
    R(4) = R(3);
    R(5) = R(3) + 1148;
    R(6) = R(3) + 1160;
    gm_set_u32(R(3) + 1152, R(12));
    R(7) = R(3) + 1172;
    gm_set_u32(R(3) + 1156, R(12));
    gm_set_u32(R(3) + 1160, R(12));
    gm_set_u32(R(3) + 1164, R(12));
    gm_set_u32(R(3) + 1168, R(11));
    gm_set_u32(R(3) + 1172, R(10));
    gm_set_u32(R(3) + 1176, R(9));
    gm_set_u32(R(3) + 1180, R(8));
    gm_set_u32(R(3) + 1184, R(0));
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x808919B0: not read further (by use): calls set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void pb_919b0(GM_CTX) {
    R(11) = 0x10000u;
    R(12) = 0;
    R(10) = 1;
    R(8) = 16384;
    R(9) = R(11) - 16384;
    R(0) = 12288;
    gm_set_u32(R(3) + 1148, R(12));
    R(4) = R(3);
    R(5) = R(3) + 1148;
    R(6) = R(3) + 1160;
    gm_set_u32(R(3) + 1152, R(12));
    R(7) = R(3) + 1172;
    gm_set_u32(R(3) + 1156, R(12));
    gm_set_u32(R(3) + 1160, R(12));
    gm_set_u32(R(3) + 1164, R(12));
    gm_set_u32(R(3) + 1168, R(11));
    gm_set_u32(R(3) + 1172, R(10));
    gm_set_u32(R(3) + 1176, R(9));
    gm_set_u32(R(3) + 1180, R(8));
    gm_set_u32(R(3) + 1184, R(0));
    R(3) = R(3) + 492;
    set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090(ctx, base); return;
}

/* 0x80891A10: not read further (by use): no calls; fields + 916 */
static void pb_91a10(GM_CTX) {
    I2_FN(0x80891A10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80891A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(30) + 909, (uint8_t)R(0));
    R(3) = R(30) + 916;
    R(4) = PB_SID_CARRY;
    gm_set_u32(R(30) + 1284, R(31));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80891A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80891A80: not read further (by use): no calls; fields + 916 */
static void pb_91a80(GM_CTX) {
    I2_FN(0x80891A80u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80891AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    if (CMPU(R(0), 0x4u) < 0) {
        gm_set_u8(R(31) + 909, (uint8_t)R(0));
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = PB_SID_SHOCK;
    ctx->ctr = R(12);
    { ctx->lr = 0x80891AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80891AF0: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_8012DE80, PSMTXTrans_801C0BD0, fn_80056E30, PSMTXConcat_801C0540 .. */
static void pb_91af0(GM_CTX) {
    I2_FN(0x80891AF0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    LFS(31, F_0_A84C);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u8(R(4) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80891B2Cu, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(4) = 4;
    BL(0x80891B38u, hle_testFlag__10daPlBase_cFi);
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
        BL(0x80891B68u, hle_fn_8012DE80);
        LFS(1, sp + 8);
        R(3) = sp + 80;
        LFS(2, sp + 12);
        LFS(3, sp + 16);
        BL(0x80891B7Cu, PSMTXTrans_801C0BD0);
        R(3) = R(31);
        BL(0x80891B84u, hle_fn_80056E30);
        R(4) = R(3);
        R(3) = sp + 80;
        R(5) = R(3);
        R(4) = R(4) + 264;
        BL(0x80891B98u, PSMTXConcat_801C0540);
        FU(1) = FU(31);
        R(3) = sp + 32;
        FU(2) = FU(31);
        FU(3) = FU(31);
        BL(0x80891BACu, PSMTXTrans_801C0BD0);
        R(3) = sp + 80;
        R(4) = sp + 32;
        R(5) = R(3);
        BL(0x80891BBCu, PSMTXConcat_801C0540);
        R(3) = sp + 80;
        R(4) = sp + 20;
        BL(0x80891BC8u, hle_fn_8016F130);
        LFS(0, sp + 28);
        LFS(1, sp + 24);
        LFS(2, sp + 20);
        STFS(R(29) + 0, 2);
        STFS(R(29) + FB_PARAM, 1);
        STFS(R(29) + FB_PROF_NAME, 0);
    }
}

/* 0x80891C10: not read further (by use): no calls; fields + 1240 */
static void pb_91c10(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
    }
    R(7) = gm_u32(R(3) + 1240);
    R(3) = 0;
    R(0) = 1;
    for (;;) {
        if (CMPS(R(7), 0) == 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(7) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        int skip_1 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(6) = gm_u8(R(5) + 908);
            if (CMPU(R(6), 0x1u) != 0) {
                if (CMPU(R(6), 0x2u) != 0) {
                    skip_1 = 1;
                }
            }
            if (!skip_1) {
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

/* 0x80891C80: not read further (by use): calls pb_91a80; fields + 916, + 1444 */
static void pb_91c80(GM_CTX) {
    I2_FN(0x80891C80u);
    NV_R(31, 1);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80891CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PB_SID_SHOCK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80891CD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = PB_SID_SHOCK2;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891D0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = gm_u32(R(30) + 1444);
        R(0) = R(0) & 0xEu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(29);
            BL(0x80891D40u, hle_fn_2_1242D0);
        }
    }
}

/* 0x80891D60: not read further (by use): calls KazanRock_Explode, pb_91a80; fields + 916, + 1444 */
static void pb_91d60(GM_CTX) {
    I2_FN(0x80891D60u);
    NV_R(31, 1);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80891D98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PB_SID_SHOCK;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80891DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891DD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = PB_SID_SHOCK2;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = ld16(base, (R(29) + 8));
        if (CMPU(R(0), 0x15Au) == 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 1444, R(0));
            R(3) = R(29);
            BL(0x80891E24u, hle_KazanRock_Explode);
        } else {
            R(0) = gm_u32(R(30) + 1444);
            R(0) = R(0) & 0xEu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x80891E40u, hle_fn_2_1242D0);
            }
        }
    }
}

/* 0x80891E60: not read further (by use): calls testFlag__10daPlBase_cFi, pb_91a80; fields + 232, + 840, + 916, + 1444 */
static void pb_91e60(GM_CTX) {
    I2_FN(0x80891E60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(12) = gm_u32(R(3) + 916);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(12) = gm_u32(R(12) + 40);
    NV_R(27, R(5));
    NV_R(31, PB_BSS_E2E8);
    NV_R(28, 1);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80891EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 344;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80891EB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891ED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 408;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(28, 0);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        R(11) = sp + 32;
        return;
    }
    R(3) = 0x80940000u;
    R(0) = rotl32(R(27), 2) & 0x3FCu;
    LFS(2, R(30) + AC_SPEED_X);
    R(4) = PB_RO_A850;
    LFS(0, F_0_A84C);
    LFS(1, R(4) + R(0));
    FS(1, F(2) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        NV_R(28, 1);
        NV_R(27, 1);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 280;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80891F60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80891F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 152;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80891F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(27, 0);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80891FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 216;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80891FDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(28, 0);
            }
        }
        if (CMPS(R(28), 0) != 0) {
            LFS(0, R(30) + AC_SPEED_X);
            R(0) = gm_u8(R(30) + 840);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
            STFS(R(30) + AC_SPEED_X, 0);
            R(0) = gm_u8(R(29) + 908);
            if (CMPU(R(0), 0x1u) != 0) {
                R(11) = sp + 32;
                return;
            }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(30);
            R(5) = 3;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80892038u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 32;
            return;
        }
    }
    R(0) = gm_u32(R(30) + 1444);
    R(0) = R(0) & 0xEu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(29) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(29);
        R(4) = 60;
        BL(0x80892060u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(4) = R(30);
            R(5) = 3;
            R(12) = gm_u32(R(12) + 1012);
            ctx->ctr = R(12);
            { ctx->lr = 0x80892084u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    R(4) = R(29);
    BL(0x80892090u, hle_fn_2_1242D0);
    R(11) = sp + 32;
}

/* 0x808920B0: not read further (by use): no calls; fields + 4, + 161 */
static void pb_920b0(GM_CTX) {
    I2_FN(0x808920B0u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(3) = gm_u32(R(4) + 4);
    LFS(0, R(30) + 172);
    cr_fcmp(ctx, 0, F(0), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = gm_u8(R(3) + 908);
    R(0) = rotl32(R(0), 3) & 0x1u;
    cr_cmp_u(ctx, 0, R(3), 0x3u);
    R(0) = cntlzw(R(0));
    NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80892120u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PB_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80892138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 52);
        R(0) = R(0) & 0x200u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(31) ^ 0x1u;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(30) + 916);
            R(4) = PB_SID_DROP2;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80892178u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(28) + 161);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(28) + 161, (uint8_t)R(0));
        }
    }
}

/* 0x808921B0: daPowBlock_c::initializeState_Wait (its StateID's, sinit) */
static void pb_initializeState_Wait(GM_CTX) {
    R(4) = PB_RO_A818;
    LFS(2, R(4) + 52);
    LFS(1, R(4) + 64);
    LFS(0, R(4) + 68);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
}

/* 0x808921E0: daPowBlock_c::finalizeState_Wait (its StateID's, sinit) */
static void pb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808921F0: daPowBlock_c::executeState_Wait (its StateID's, sinit) */
static void pb_executeState_Wait(GM_CTX) {
    I2_FN(0x808921F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80892208u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80892210u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    BL(0x80892218u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_A84C);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80892238u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_LAST_POS_X);
        STFS(R(31) + AC_POS_X, 0);
    }
    R(5) = 0x80430000u;
    R(3) = R(31);
    R(4) = R(5) - 25336;
    LFS(1, D_80429D08);
    LFS(0, R(4) + 4);
    R(5) = sp + 8;
    STFS(sp + 8, 1);
    R(4) = 5;
    STFS(sp + 12, 0);
    BL(0x80892270u, fn_800651C0);
}

/* 0x80892290: daPowBlock_c::initializeState_Carry (its StateID's, sinit) */
static void pb_initializeState_Carry(GM_CTX) {
    I2_FN(0x80892290u);
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(0) = 9;
    LFS(3, F_0_5);
    NV_R(31, R(3));
    LFS(1, R(3) + 1144);
    LFS(0, R(3) + 1140);
    FS(2, F(3) * F(1));
    LFS(1, F_1_A844);
    FS(0, F(3) * F(0));
    gm_set_u8(R(3) + 373, (uint8_t)R(0));
    FS(2, F(1) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(3) + 368, 2);
    STFS(R(3) + 364, 0);
    BL(0x808922E0u, hle_fn_2_124200);
    R(5) = gm_u8(R(31) + 909);
    R(3) = R(31);
    R(4) = 5;
    R(5) = (int8_t)R(5);
    BL(0x808922F4u, fn_80065480);
    R(0) = gm_u8(R(31) + 909);
    gm_set_u8(R(31) + 644, (uint8_t)R(0));
}

/* 0x80892310: daPowBlock_c::finalizeState_Carry (its StateID's, sinit) */
static void pb_finalizeState_Carry(GM_CTX) {
    I2_FN(0x80892310u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80892330u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(31);
    BL(0x80892338u, hle_fn_8012E510);
    R(0) = gm_u32(R(31) + 300);
    R(3) = R(31);
    R(0) = R(0) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 300, R(0));
    BL(0x8089234Cu, hle_fn_2_1241A0);
}

/* 0x80892360: daPowBlock_c::executeState_Carry (its StateID's, sinit) */
static void pb_executeState_Carry(GM_CTX) {
    I2_FN(0x80892360u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(28, R(3));
    R(3) = gm_u8(R(3) + 909);
    NV_R(30, PB_BSS_E2E8);
    R(3) = (int8_t)R(3);
    NV_R(31, PB_RO_A818);
    BL(0x8089239Cu, hle_getPlayer__9daPyMng_cFi);
    NV_R(27, gm_u8(R(3) + 840));
    NV_R(29, R(3));
    BL(0x808923A8u, hle_fn_80129910);
    R(0) = rotl32(R(27), 2) & 0x3FCu;
    R(4) = R(31) + 72;
    R(0) = gm_u32(R(4) + R(0));
    R(6) = (int16_t)R(3);
    R(3) = gm_u32(R(28) + 300);
    R(4) = ((int32_t)R(0) * 14336);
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
        gm_set_u8(R(28) + 840, (uint8_t)R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 916);
            R(3) = R(28) + 916;
            R(4) = R(30) + 280;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80892400u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u8(R(29) + 840);
            R(3) = R(28) + 916;
            R(4) = R(30) + 216;
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(28) + 840, (uint8_t)R(0));
            R(12) = gm_u32(R(28) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80892428u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8089243Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    LFS(3, R(29) + 196);
    LFS(0, R(31) + 52);
    LFS(1, R(29) + 204);
    LFS(2, R(29) + 200);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 32, 2);
    STFS(sp + 28, 3);
    STFS(sp + 36, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(0) = 0;
    R(3) = rotl32(R(3), 3) & 0x1u;
    cr_fcmp(ctx, 0, F(2), F(0));
    R(3) = cntlzw(R(3));
    gm_set_u32(sp + 12, R(0));
    NV_R(27, rotl32(R(3), 27) & 0xFFu);
    if (CR_BIT(ctx, 1)) {
        R(3) = R(28);
        R(4) = sp + 12;
        BL(0x80892490u, hle_fn_2_124460);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(sp + 12);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(27) ^ 0x1u;
                gm_set_u8(R(28) + 840, (uint8_t)R(0));
                R(3) = R(28) + 916;
                R(4) = R(30) + 152;
                R(12) = gm_u32(R(28) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808924C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(11) = sp + 64;
                return;
            }
        }
    }
    R(3) = R(29);
    R(4) = 70;
    BL(0x808924D4u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(11) = sp + 64;
        return;
    }
    LFS(1, sp + 32);
    LFS(0, R(31) + 52);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(28) + AC_POS_Z);
        R(3) = R(29) + 492;
        LFS(1, R(28) + AC_POS_Y);
        R(4) = sp + 16;
        LFS(2, R(28) + AC_POS_X);
        R(5) = sp + 8;
        STFS(sp + 16, 2);
        LFS(31, R(31) + 80);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x80892518u, checkRoofPlayer__5dBc_cFPC7mVec3_cPf_800728C0);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, sp + 8);
            LFS(0, sp + 20);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                FS(0, F(0) + F(31));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(0) = R(27) ^ 0x1u;
                    gm_set_u8(R(28) + 840, (uint8_t)R(0));
                    R(3) = R(28) + 916;
                    R(4) = R(30) + 152;
                    R(12) = gm_u32(R(28) + 916);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8089255Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 64;
                    return;
                }
            }
        }
    }
    R(3) = R(28) + 492;
    R(4) = sp + 28;
    BL(0x8089256Cu, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(27) ^ 0x1u;
        gm_set_u8(R(28) + 840, (uint8_t)R(0));
        R(3) = R(28) + 916;
        R(4) = R(30) + 152;
        R(12) = gm_u32(R(28) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80892594u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 64;
}

/* 0x808925C0: daPowBlock_c::initializeState_Drop (its StateID's, sinit) */
static void pb_initializeState_Drop(GM_CTX) {
    R(4) = gm_u8(R(3) + 840);
    R(6) = PB_RO_A818;
    R(0) = gm_u32(R(3) + 1436);
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(2, R(6) + 96);
    R(4) = R(6) + 88;
    LFS(1, R(6) + 100);
    LFS(3, R(4) + R(5));
    R(0) = R(0) | 0x1000u;
    LFS(0, R(6) + 52);
    STFS(R(3) + AC_ACCEL_Y, 2);
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u32(R(3) + 1436, R(0));
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80892610: daPowBlock_c::finalizeState_Drop (its StateID's, sinit) */
static void pb_finalizeState_Drop(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x80892620: daPowBlock_c::executeState_Drop (its StateID's, sinit) */
static void pb_executeState_Drop(GM_CTX) {
    I2_FN(0x80892620u);
    NV_R(31, R(3));
    BL(0x80892638u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80892640u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(31) + 840);
    R(4) = PB_RO_A880;
    R(5) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + 492;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(0) = R(5) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x80892668u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_A84C);
        R(3) = R(31) + 916;
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = PB_SID_SHOCK;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80892698u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x808926A8u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x808926E0: daPowBlock_c::initializeState_Drop2 (its StateID's, sinit) */
static void pb_initializeState_Drop2(GM_CTX) {
    R(4) = gm_u8(R(3) + 840);
    R(6) = PB_RO_A818;
    R(0) = gm_u32(R(3) + 1436);
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(0, R(6) + 52);
    R(4) = R(6) + 112;
    LFS(1, R(6) + 120);
    LFS(2, R(4) + R(5));
    R(0) = R(0) | 0x1000u;
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u32(R(3) + 1436, R(0));
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80892730: daPowBlock_c::finalizeState_Drop2 (its StateID's, sinit) */
static void pb_finalizeState_Drop2(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_Y), R(0));
}

/* 0x80892740: daPowBlock_c::executeState_Drop2 (its StateID's, sinit) */
static void pb_executeState_Drop2(GM_CTX) {
    I2_FN(0x80892740u);
    NV_R(31, R(3));
    BL(0x80892758u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80892760u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(31) + 840);
    R(4) = PB_RO_A894;
    R(5) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + 492;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(0) = R(5) + R(0);
    st16(base, (R(31) + AC_ANGLE_Y), R(0));
    BL(0x80892788u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(0, F_0_A84C);
        R(3) = R(31) + 916;
        STFS(R(31) + AC_SPEED_Y, 0);
        R(4) = PB_SID_SHOCK;
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808927B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x808927C8u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x80892800: daPowBlock_c::initializeState_Throw (its StateID's, sinit) */
static void pb_initializeState_Throw(GM_CTX) {
    I2_FN(0x80892800u);
    NV_R(31, PB_RO_A818);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80892834u, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(30) + 840);
    R(4) = R(31) + 128;
    LFS(1, R(3) + 232);
    R(3) = R(30);
    LFS(2, R(31) + 136);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    FS(1, F(2) * F(1));
    FS(31, F(0) + F(1));
    BL(0x8089285Cu, hle_fn_80065CB0);
    R(5) = gm_u32(R(30) + 1436);
    R(0) = 0;
    R(4) = gm_u32(R(30) + 1160);
    R(3) = gm_u32(R(30) + 1172);
    R(5) = R(5) | 0x1000u;
    LFS(2, R(31) + 120);
    R(4) = R(4) | 0x900000u;
    LFS(1, R(31) + 140);
    R(3) = R(3) | 0x900000u;
    LFS(0, R(31) + 52);
    gm_set_u32(R(30) + 1436, R(5));
    STFS(R(30) + AC_ACCEL_Y, 2);
    STFS(R(30) + AC_SPEED_X, 31);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1160, R(4));
    gm_set_u32(R(30) + 1172, R(3));
    gm_set_u32(R(30) + 1212, R(0));
}

/* 0x808928D0: daPowBlock_c::finalizeState_Throw (its StateID's, sinit) */
static void pb_finalizeState_Throw(GM_CTX) {
    R(4) = 0xFF700000u;
    R(6) = gm_u32(R(3) + 1160);
    R(5) = R(4) - 1;
    R(0) = gm_u32(R(3) + 1172);
    R(4) = R(6) & R(5);
    R(6) = 0;
    R(0) = R(0) & R(5);
    st16(base, (R(3) + AC_ANGLE_Y), R(6));
    gm_set_u32(R(3) + 1160, R(4));
    gm_set_u32(R(3) + 1172, R(0));
}

/* 0x80892900: daPowBlock_c::executeState_Throw (its StateID's, sinit) */
static void pb_executeState_Throw(GM_CTX) {
    I2_FN(0x80892900u);
    gptr sp = gm_frame_sp;
    NV_R(31, PB_RO_A818);
    NV_R(30, R(3));
    BL(0x80892928u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80892930u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30) + AC_ANGLE_Y;
    R(4) = 0;
    R(5) = 512;
    BL(0x80892940u, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(30) + 1212);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 52);
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        LFS(2, R(31) + 144);
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, R(30) + AC_POS_X);
        FS(2, F(2) + F(0));
        R(3) = gm_u8(R(30) + 911);
        BL(0x80892970u, checkWater__5dBc_cFffUcPf_80075270);
        R(0) = R(3) - 1;
        if (CMPU(R(0), 0x1u) <= 0) {
            LFS(1, R(30) + AC_POS_X);
            R(5) = 0;
            LFS(2, sp + 8);
            LFS(0, R(31) + 148);
            STFS(sp + 112, 1);
            STFS(sp + 116, 2);
            STFS(sp + 120, 0);
            R(3) = gm_u8(R(30) + 911);
            R(4) = gm_u8(R(30) + 721);
            BL(0x808929A4u, checkWaterDepth__5dBc_cFffUcUcPf_80076530);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            R(5) = 0;
            if (CR_BIT(ctx, 0)) {
                R(5) = 1;
            }
            R(0) = gm_u8(R(30) + 911);
            R(3) = 0x80430000u;
            LFS(0, R(31) + 44);
            R(4) = sp + 112;
            R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
            STFS(sp + 100, 0);
            R(3) = gm_u32(R(3) - 24856);
            R(5) = R(5) | R(0);
            STFS(sp + 104, 0);
            R(7) = sp + 64;
            R(6) = -1;
            STFS(sp + 108, 0);
            STFS(sp + 64, 0);
            STFS(sp + 68, 0);
            STFS(sp + 72, 0);
            BL(0x808929F4u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
            R(4) = 0x80430000u;
            R(3) = sp + 32;
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = sp + 112;
            BL(0x80892A08u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 32;
            R(4) = 642;
            R(6) = 0;
            BL(0x80892A1Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = 0x80430000u;
            LFS(1, sp + 112);
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 4;
            LFS(2, sp + 116);
            BL(0x80892A34u, hle_setWaterInWave__5dBg_cFffUc);
            LFS(2, R(30) + AC_SPEED_X);
            LFS(1, R(31) + 48);
            LFS(3, R(31) + 156);
            FS(1, F(2) * F(1));
            LFS(0, R(30) + AC_SPEED_Y);
            LFS(2, R(31) + 152);
            cr_fcmp(ctx, 0, F(0), F(3));
            STFS(R(30) + AC_ACCEL_Y, 2);
            STFS(R(30) + AC_SPEED_MAX_Y, 3);
            STFS(R(30) + AC_SPEED_X, 1);
            if (CR_BIT(ctx, 0)) {
                STFS(R(30) + AC_SPEED_Y, 3);
            }
            R(0) = 1;
            gm_set_u32(R(30) + 1212, R(0));
        } else {
            if (CMPS(R(3), 4) == 0) {
                LFS(0, R(30) + AC_POS_X);
                R(3) = 0x80430000u;
                LFS(2, sp + 8);
                R(4) = sp + 88;
                LFS(1, R(31) + 148);
                R(7) = sp + 52;
                STFS(sp + 88, 0);
                R(6) = -1;
                LFS(0, R(31) + 44);
                STFS(sp + 92, 2);
                R(3) = gm_u32(R(3) - 24856);
                STFS(sp + 96, 1);
                R(0) = gm_u8(R(30) + 911);
                R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
                STFS(sp + 52, 0);
                R(5) = R(0) | 0x7u;
                STFS(sp + 56, 0);
                STFS(sp + 60, 0);
                BL(0x80892AC4u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
                R(4) = 0x80430000u;
                R(3) = sp + 24;
                NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(4) = sp + 88;
                BL(0x80892AD8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(29);
                R(5) = sp + 24;
                R(4) = 643;
                R(6) = 0;
                BL(0x80892AECu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                R(3) = 0x80430000u;
                LFS(1, sp + 88);
                R(3) = gm_u32(R(3) - 25136);
                R(4) = 6;
                LFS(2, sp + 92);
                BL(0x80892B04u, hle_setWaterInWave__5dBg_cFffUc);
                R(0) = 1;
                gm_set_u32(R(30) + 1212, R(0));
            } else {
                if (CMPS(R(3), 3) == 0) {
                    LFS(0, R(30) + AC_POS_X);
                    R(3) = 0x80430000u;
                    LFS(2, sp + 8);
                    R(4) = sp + 76;
                    LFS(1, R(31) + 148);
                    R(7) = sp + 40;
                    STFS(sp + 76, 0);
                    R(6) = -1;
                    LFS(0, R(31) + 44);
                    STFS(sp + 80, 2);
                    R(3) = gm_u32(R(3) - 24856);
                    STFS(sp + 84, 1);
                    R(0) = gm_u8(R(30) + 911);
                    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
                    STFS(sp + 40, 0);
                    R(5) = R(0) | 0x5u;
                    STFS(sp + 44, 0);
                    STFS(sp + 48, 0);
                    BL(0x80892B64u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
                    R(4) = 0x80430000u;
                    R(3) = sp + 16;
                    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = sp + 76;
                    BL(0x80892B78u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(29);
                    R(5) = sp + 16;
                    R(4) = 644;
                    R(6) = 0;
                    BL(0x80892B8Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    R(3) = 0x80430000u;
                    LFS(1, sp + 76);
                    R(3) = gm_u32(R(3) - 25136);
                    R(4) = 6;
                    LFS(2, sp + 80);
                    BL(0x80892BA4u, hle_setWaterInWave__5dBg_cFffUc);
                    R(0) = 1;
                    gm_set_u32(R(30) + 1212, R(0));
                }
            }
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80892BB8u, checkWall__5dBc_cFPf_8006FA40);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + AC_SPEED_X);
        LFS(0, R(31) + 52);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(0) = 0;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(30) + 840, (uint8_t)R(0));
        }
        LFS(0, R(31) + 52);
        STFS(R(30) + AC_SPEED_Y, 0);
        R(3) = R(30) + 916;
        R(4) = PB_SID_SHOCK2;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80892C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = R(30) + 492;
    BL(0x80892C18u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 52);
        STFS(R(30) + AC_SPEED_Y, 0);
        R(3) = R(30) + 916;
        R(4) = PB_SID_SHOCK;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80892C44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80892C60: daPowBlock_c::initializeState_Shock (its StateID's, sinit) */
static void pb_initializeState_Shock(GM_CTX) {
    I2_FN(0x80892C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, PB_RO_A818);
    NV_R(30, PB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1004;
    R(4) = R(30) + 44;
    BL(0x80892C98u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1072;
    R(4) = R(29) + 1008;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80892CB0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 52);
    R(3) = R(29) + 1008;
    R(4) = R(29) + 1072;
    BL(0x80892CC0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 44);
    R(3) = R(29) + 1072;
    BL(0x80892CCCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(29) + 1436);
    R(3) = R(30) + 52;
    LFS(2, R(29) + 1220);
    R(5) = sp + 24;
    R(0) = R(0) | 0x1000u;
    gm_set_u32(R(29) + 1436, R(0));
    LFS(1, R(29) + 1216);
    R(4) = 0;
    LFS(0, R(31) + 160);
    R(6) = 0;
    STFS(sp + 24, 1);
    R(7) = 0;
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    BL(0x80892D08u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 72;
    R(5) = R(29) + 1216;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80892D20u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29) + AC_POS_X;
    BL(0x80892D34u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 16;
    R(4) = 637;
    R(6) = 0;
    BL(0x80892D48u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(0) = gm_u8(R(29) + 909);
    if (CMPU(R(0), 0x3u) <= 0) {
        R(3) = 0x80430000u;
        R(4) = (int8_t)R(0);
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 11;
        R(6) = 3;
        R(7) = 12;
        R(8) = 0;
        BL(0x80892D74u, fn_800D8B00);
    } else {
        R(3) = 0x80430000u;
        R(4) = -1;
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 11;
        R(6) = 1;
        R(7) = 12;
        R(8) = 0;
        BL(0x80892D98u, fn_800D8B00);
    }
    LFS(0, R(29) + 1132);
    R(3) = 0x80430000u;
    LFS(1, R(29) + 1128);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(3) = gm_u32(R(3) - 25136);
    FU(1) = fctiw_bits(F(1), 1);
    R(6) = gm_u8(R(29) + 911);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 44);
    R(5) = gm_u32(sp + 52);
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    BL(0x80892DD4u, hle_CoinGetBitSet__5dBg_cFUsUsi);
    R(3) = R(29);
    R(4) = 5;
    R(5) = -1;
    BL(0x80892DE4u, fn_80065480);
    R(3) = R(29) + 1228;
    BL(0x80892DECu, hle_release__9dBg_ctr_cFv);
    R(0) = 60;
    gm_set_u32(R(29) + 1188, R(0));
}

/* 0x80892E10: daPowBlock_c::finalizeState_Shock (its StateID's, sinit) */
static void pb_finalizeState_Shock(GM_CTX) {
    return;
}

/* 0x80892E20: daPowBlock_c::executeState_Shock (its StateID's, sinit) */
static void pb_executeState_Shock(GM_CTX) {
    I2_FN(0x80892E20u);
    NV_R(31, PB_RO_A818);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1008);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x80892E54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 100);
    R(3) = R(30) + 1228;
    LFS(3, R(30) + 1140);
    R(4) = 0;
    LFS(2, R(31) + 48);
    FS(1, F(1) * F(3));
    LFS(0, R(30) + 1144);
    FS(3, F(2) * F(3));
    LFS(4, R(31) + 52);
    FS(2, F(2) * F(0));
    BL(0x80892E80u, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    R(3) = R(30) + 1072;
    BL(0x80892E88u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = 1;
        BL(0x80892E9Cu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80892EC0: daPowBlock_c::initializeState_Shock2 (its StateID's, sinit) */
static void pb_initializeState_Shock2(GM_CTX) {
    I2_FN(0x80892EC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, PB_RO_A818);
    NV_R(30, PB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1004;
    R(4) = R(30) + 44;
    BL(0x80892EF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1072;
    R(4) = R(29) + 1008;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80892F10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 52);
    R(3) = R(29) + 1008;
    R(4) = R(29) + 1072;
    BL(0x80892F20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 44);
    R(3) = R(29) + 1072;
    BL(0x80892F2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(29) + 1436);
    R(3) = R(30) + 52;
    LFS(2, R(29) + 1220);
    R(5) = sp + 24;
    R(0) = R(0) | 0x1000u;
    gm_set_u32(R(29) + 1436, R(0));
    LFS(1, R(29) + 1216);
    R(4) = 0;
    LFS(0, R(31) + 160);
    R(6) = 0;
    STFS(sp + 24, 1);
    R(7) = 0;
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    BL(0x80892F68u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 72;
    R(5) = R(29) + 1216;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80892F80u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(29) + AC_POS_X;
    BL(0x80892F94u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 16;
    R(4) = 637;
    R(6) = 0;
    BL(0x80892FA8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(0) = gm_u8(R(29) + 909);
    if (CMPU(R(0), 0x3u) <= 0) {
        R(3) = 0x80430000u;
        R(4) = (int8_t)R(0);
        R(3) = gm_u32(R(3) - 24568);
        R(5) = 11;
        R(6) = 3;
        R(7) = 12;
        R(8) = 0;
        BL(0x80892FD4u, fn_800D8B00);
    }
    LFS(0, R(29) + 1132);
    R(3) = 0x80430000u;
    LFS(2, R(31) + 52);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    LFS(1, R(29) + 1128);
    STFS(R(29) + AC_SPEED_X, 2);
    FU(1) = fctiw_bits(F(1), 1);
    R(6) = gm_u8(R(29) + 911);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, FU(1)); }
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 44);
    STFS(R(29) + AC_SPEED_Y, 2);
    R(5) = gm_u32(sp + 52);
    R(4) = R(4) & 0xFFFFu;
    R(3) = gm_u32(R(3) - 25136);
    R(5) = R(5) & 0xFFFFu;
    BL(0x8089301Cu, hle_CoinGetBitSet__5dBg_cFUsUsi);
    R(3) = R(29);
    R(4) = 5;
    R(5) = -1;
    BL(0x8089302Cu, fn_80065480);
    R(3) = R(29) + 1228;
    BL(0x80893034u, hle_release__9dBg_ctr_cFv);
    R(0) = 30;
    gm_set_u32(R(29) + 1188, R(0));
}

/* 0x80893060: daPowBlock_c::finalizeState_Shock2 (its StateID's, sinit) */
static void pb_finalizeState_Shock2(GM_CTX) {
    return;
}

/* 0x80893070: daPowBlock_c::executeState_Shock2 (its StateID's, sinit) */
static void pb_executeState_Shock2(GM_CTX) {
    I2_FN(0x80893070u);
    NV_R(31, PB_RO_A818);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1008);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x808930A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 100);
    R(3) = R(30) + 1228;
    LFS(3, R(30) + 1140);
    R(4) = 0;
    LFS(2, R(31) + 48);
    FS(1, F(1) * F(3));
    LFS(0, R(30) + 1144);
    FS(3, F(2) * F(3));
    LFS(4, R(31) + 52);
    FS(2, F(2) * F(0));
    BL(0x808930D0u, hle_setOfs__9dBg_ctr_cFffffP7mVec3_c);
    R(3) = R(30) + 1072;
    BL(0x808930D8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = 1;
        BL(0x808930ECu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80893110: daPowBlock_c::finalUpdate (vtable 0x80978290 + 0x5C) */
static void pb_finalUpdate(GM_CTX) {
    I2_FN(0x80893110u);
    NV_R(31, R(3));
    BL(0x80893128u, hle_fn_2_123F00);
    R(3) = R(31);
    BL(0x80893130u, hle_fn_2_124050);
}

/* 0x80893150: daPowBlock_c::setSpinLiftUpActor (vtable 0x80978290 + 0x78) */
static void pb_setSpinLiftUpActor(GM_CTX) {
    hle_fn_2_124260(ctx, base); return;
}

/* 0x80893160: daPowBlock_c::isSpinLiftUpEnable (vtable 0x80978290 + 0x74) */
static void pb_isSpinLiftUpEnable(GM_CTX) {
    I2_FN(0x80893160u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089317Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80893194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808931C0: daPowBlock_c::dtor (vtable 0x80978290 + 0x48) */
static void pb_dtor(GM_CTX) {
    I2_FN(0x808931C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1228;
        BL(0x808931F0u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80893200u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x8089320Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x80893218u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80893224u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80893234u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80893250: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pb_sinit(GM_CTX) {
    I2_FN(0x80893250u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, PB_PROFILE);
    R(3) = 0x80940000u;
    R(7) = R(29) + 336;
    NV_R(28, PB_BSS_E2E8);
    R(6) = R(29) + 348;
    LFS(0, F_20);
    R(5) = R(29) + 360;
    NV_R(30, R(28) + 0);
    NV_R(27, gm_u32(R(29) + 336));
    R(4) = R(29) + 588;
    R(12) = gm_u32(R(7) + 4);
    R(3) = R(28) + 24;
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 360);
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
    BL(0x808932E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, PB_DATA_854C);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80890000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) + 14288;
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
    BL(0x80893350u, __register_global_object_8076D820);
    R(3) = R(29) + 372;
    R(6) = R(29) + 384;
    R(5) = R(29) + 396;
    NV_R(27, gm_u32(R(29) + 372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 616;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 396);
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
    BL(0x808933B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 14288;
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
    BL(0x8089340Cu, __register_global_object_8076D820);
    R(3) = R(29) + 408;
    R(6) = R(29) + 420;
    R(5) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 152;
    R(10) = gm_u32(R(29) + 420);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 432);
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
    BL(0x8089346Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 14288;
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
    BL(0x808934C8u, __register_global_object_8076D820);
    R(3) = R(29) + 444;
    R(6) = R(29) + 456;
    R(5) = R(29) + 468;
    NV_R(27, gm_u32(R(29) + 444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 672;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 216;
    R(10) = gm_u32(R(29) + 456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 468);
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
    BL(0x80893528u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 216;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 14288;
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
    BL(0x80893584u, __register_global_object_8076D820);
    R(3) = R(29) + 480;
    R(6) = R(29) + 492;
    R(5) = R(29) + 504;
    NV_R(27, gm_u32(R(29) + 480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 280;
    R(10) = gm_u32(R(29) + 492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 504);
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
    BL(0x808935E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 280;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 14288;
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
    BL(0x80893640u, __register_global_object_8076D820);
    R(3) = R(29) + 516;
    R(6) = R(29) + 528;
    R(5) = R(29) + 540;
    NV_R(27, gm_u32(R(29) + 516));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 728;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 344;
    R(10) = gm_u32(R(29) + 528);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 540);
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
    BL(0x808936A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 344;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 14288;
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
    BL(0x808936FCu, __register_global_object_8076D820);
    R(3) = R(29) + 552;
    R(6) = R(29) + 564;
    R(5) = R(29) + 576;
    NV_R(27, gm_u32(R(29) + 552));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 756;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 408;
    R(10) = gm_u32(R(29) + 564);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 576);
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
    BL(0x8089375Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 408;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 14288;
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
    BL(0x808937B8u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x80893950: the profile's build (AC_PROP_BLOCK): new daPropBlock_c, its constructor inlined (the vtable 0x809785D0) */
static void pr_build(GM_CTX) {
    I2_FN(0x80893950u);
    R(3) = 2192;
    BL(0x80893964u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80893970u, hle_fn_2_1261D0);
    }
}

/* 0x80893980: daPropBlock_c::daPropBlock_c (by use: the build's constructor, the vtable 0x809785D0) */
static void pr_ctor(GM_CTX) {
    I2_FN(0x80893980u);
    NV_R(30, R(3));
    BL(0x8089399Cu, hle___ct__5dEn_cFv);
    R(3) = PR_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(4) = PR_MEMBER_VT_8850;
    gm_set_u32(R(30) + 1316, R(4));
    R(3) = R(30) + 1324;
    gm_set_u32(R(30) + 1320, R(30));
    BL(0x808939C0u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(30) + 1352, R(0));
    R(3) = R(30) + 1356;
    BL(0x808939D0u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(30) + 1420);
    R(3) = R(31);
    BL(0x808939DCu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(30) + 1476;
    R(4) = PR_DATA_1528;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x808939F0u, hle___ct__14dPropelParts_cFv);
    R(3) = R(30) + 1844;
    BL(0x808939F8u, hle___ct__9dBg_ctr_cFv);
    R(3) = R(30);
}

/* 0x80893A20: a member (vtable 0x80978850)'s destructor (this, flags; vtable 0x80978850) (by use) */
static void pr_mvt8850_dtor(GM_CTX) {
    I2_FN(0x80893A20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80893A48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80893A60: daPropBlock_c::create (vtable 0x809785D0 + 0x8) */
static void pr_create(GM_CTX) {
    I2_FN(0x80893A60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + AC_POS_Z);
    NV_R(27, R(3));
    R(0) = rotl32(R(0), 4) & 0x1u;
    gm_set_u32(R(3) + 2188, R(0));
    NV_R(28, PR_RO_A8D0);
    STFS(R(3) + 2128, 0);
    BL(0x80893A98u, hle_fn_2_1269D0);
    R(4) = R(27);
    R(3) = R(27) + 1476;
    BL(0x80893AA4u, hle_create__14dPropelParts_cFP8dActor_c);
    NV_R(29, 1);
    gm_set_u32(R(27) + 2156, R(29));
    R(4) = R(27);
    R(3) = R(27) + 328;
    R(5) = R(28) + 12;
    BL(0x80893ABCu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(27) + 328;
    BL(0x80893AC4u, hle_ActivePhysics_AddToList);
    R(10) = 0x10000u;
    LFS(1, R(28) + 48);
    NV_R(30, 0);
    LFS(0, R(28) + 52);
    R(3) = 0x80000000u;
    R(8) = R(10) - 12288;
    NV_R(31, R(3) + 1);
    R(0) = R(10) - 32768;
    R(12) = -24576;
    R(11) = 24576;
    R(9) = 12288;
    STFS(R(27) + 208, 1);
    R(4) = R(27);
    R(3) = R(27) + 492;
    STFS(R(27) + 212, 0);
    R(5) = R(27) + 2072;
    R(6) = R(27) + 2084;
    R(7) = R(27) + 2100;
    STFS(R(27) + 216, 1);
    gm_set_u32(R(27) + 2072, R(30));
    gm_set_u32(R(27) + 2076, R(30));
    gm_set_u32(R(27) + 2080, R(30));
    gm_set_u32(R(27) + 2084, R(31));
    gm_set_u32(R(27) + 2088, R(12));
    gm_set_u32(R(27) + 2092, R(11));
    gm_set_u32(R(27) + 2096, R(10));
    gm_set_u32(R(27) + 2100, R(29));
    gm_set_u32(R(27) + 2104, R(9));
    gm_set_u32(R(27) + 2108, R(8));
    gm_set_u32(R(27) + 2112, R(0));
    BL(0x80893B40u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    gm_set_u32(R(27) + 2176, R(30));
    R(3) = R(27);
    R(4) = 0;
    BL(0x80893B50u, hle_fn_2_127070);
    LFS(0, R(28) + 56);
    R(0) = -1;
    gm_set_u32(R(27) + 2140, R(0));
    R(3) = R(27);
    STFS(R(27) + 2124, 0);
    R(4) = PR_SID_WAIT;
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80893B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x80893BA0: daPropBlock_c::execute (vtable 0x809785D0 + 0x20) */
static void pr_execute(GM_CTX) {
    I2_FN(0x80893BA0u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 2144);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2144, R(0));
    }
    R(0) = gm_u32(R(3) + 2156);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 1476;
        R(4) = R(30) + 1796;
        BL(0x80893BE4u, hle_update__14dPropelParts_cFRC6mMtx_c);
        R(3) = (int16_t)ld16(base, (R(30) + 2132));
        R(0) = (int16_t)ld16(base, (R(30) + 1488));
        LFS(0, R(30) + 1492);
        R(0) = R(3) + R(0);
        st16(base, (R(30) + 2132), R(0));
        STFS(R(30) + 2124, 0);
    }
    NV_R(31, 0);
    gm_set_u32(R(30) + 2156, R(31));
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80893C18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80893C24u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    gm_set_u32(R(30) + 2172, R(31));
    R(3) = 1;
}

/* 0x80893C50: daPropBlock_c::preDraw (vtable 0x809785D0 + 0x30) */
static void pr_preDraw(GM_CTX) {
    I2_FN(0x80893C50u);
    NV_R(31, R(3));
    BL(0x80893C68u, hle_AlwaysDrawFlag);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x80893C80u, hle_fn_2_126630);
        R(3) = 1;
    }
}

/* 0x80893CA0: daPropBlock_c::draw (vtable 0x809785D0 + 0x2C) */
static void pr_draw(GM_CTX) {
    I2_FN(0x80893CA0u);
    { uint32_t ea_ = R(3) + 1356; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80893CBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80893CD0: daPropBlock_c::doDelete (vtable 0x809785D0 + 0x14) */
static void pr_doDelete(GM_CTX) {
    I2_FN(0x80893CD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2180);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u8(R(3) + 909);
        R(4) = 19;
        R(5) = 0;
        R(3) = (int8_t)R(3);
        BL(0x80893D04u, hideFukidashiForLevel__8dGameComFiii_800B3720);
    }
    R(3) = gm_u32(R(31) + 296);
    if (CMPS(R(3), -1) != 0) {
        R(4) = 3;
        R(5) = 0;
        BL(0x80893D1Cu, hideFukidashiTemporarily__8dGameComFiii_800B3750);
    }
    R(3) = R(31) + 1844;
    BL(0x80893D24u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80893D40: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_8012DE80, PSMTXTrans_801C0BD0, fn_80056E30, PSMTXConcat_801C0540 ..; fields + 909 */
static void pr_93d40(GM_CTX) {
    I2_FN(0x80893D40u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80893D64u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 4;
        BL(0x80893D78u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x80893D8Cu, hle_fn_8012DE80);
            LFS(1, sp + 8);
            R(3) = sp + 24;
            LFS(2, sp + 12);
            LFS(3, sp + 16);
            BL(0x80893DA0u, PSMTXTrans_801C0BD0);
            R(3) = R(31);
            BL(0x80893DA8u, hle_fn_80056E30);
            R(4) = R(3);
            R(3) = sp + 24;
            R(5) = R(3);
            R(4) = R(4) + 264;
            BL(0x80893DBCu, PSMTXConcat_801C0540);
            R(3) = sp + 24;
            R(4) = R(30) + AC_POS_X;
            BL(0x80893DC8u, hle_fn_8016F130);
        }
    }
}

/* 0x80893DE0: not read further (by use): calls pr_93d40, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916 */
static void pr_93de0(GM_CTX) {
    I2_FN(0x80893DE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, PR_RO_A8D0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80893E14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PR_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80893E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80893E44u, hle_fn_2_126590);
    }
    LFS(1, R(30) + AC_POS_Z);
    R(3) = sp + 28;
    LFS(2, R(30) + AC_POS_Y);
    R(4) = sp + 20;
    LFS(0, R(30) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 28, 0);
    LFS(0, R(31) + 52);
    STFS(sp + 32, 2);
    FS(0, F(2) + F(0));
    STFS(sp + 36, 1);
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    STFS(sp + 32, 0);
    BL(0x80893E90u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80893EA4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80893EB8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80893ECCu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80893EE0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 124;
    BL(0x80893EECu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1356;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80893EF8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1356;
    R(4) = 0;
    BL(0x80893F04u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1356;
    R(5) = R(30) + 1796;
    R(4) = 1;
    BL(0x80893F14u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(31) + 48);
    R(3) = sp + 40;
    LFS(2, R(31) + 60);
    FU(3) = FU(1);
    BL(0x80893F28u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 1796;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80893F38u, PSMTXConcat_801C0540);
}

/* 0x80893F50: a member's virtual (its vtable 0x80978850 + 0xC) (by use) */
static void pr_mvt8850_C(GM_CTX) {
    I2_FN(0x80893F50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80893F7Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = PR_DATA_85A8;
    BL(0x80893FA0u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 32, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 2132));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 22256); FU(1) = ld64(base, ea_); }
        R(4) = sp + 20;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80893FE8u, hle_fn_80241710);
        LFS(0, sp + 24);
        R(3) = R(31);
        R(4) = sp + 20;
        FS(0, F(0) + F(31));
        STFS(sp + 24, 0);
        BL(0x80894000u, hle_fn_80241AA0);
        R(4) = gm_u32(R(30) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_A908);
        R(3) = R(31);
        LFS(1, R(4) + 2124);
        R(4) = sp + 8;
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x80894028u, hle_fn_80241A00);
    }
}

/* 0x80894050: daPropBlock_c::block_hit_init (vtable 0x809785D0 + 0x64) */
static void pr_block_hit_init(GM_CTX) {
    I2_FN(0x80894050u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80894078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PR_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80894090u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_A900);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(3) = 0x80940000u;
            LFS(0, F_2);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x808940E0: not read further (by use): no calls; fields + 236, + 916, + 2144 */
static void pr_940e0(GM_CTX) {
    I2_FN(0x808940E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80894108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PR_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80894120u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_A900);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(31) + 2144);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80940000u;
                R(0) = 70;
                LFS(0, F_2);
                STFS(R(31) + AC_SPEED_Y, 0);
                gm_set_u32(R(31) + 2144, R(0));
            }
        }
    }
}

/* 0x80894180: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 .. (by use) */
static void pr_createModel_4180(GM_CTX) {
    I2_FN(0x80894180u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1324;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808941B4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = PR_DATA_85AC;
    R(4) = R(31) - 31296;
    R(3) = R(3) + 4;
    BL(0x808941D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1352, R(3));
    R(3) = R(30) + 1352;
    R(4) = R(31) - 31296;
    BL(0x808941E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1356;
    R(4) = sp + 8;
    R(5) = R(30) + 1324;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80894204u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1356;
    BL(0x8089420Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 1316;
    BL(0x80894218u, hle_fn_8016A000);
    R(3) = R(30) + 1324;
    BL(0x80894220u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80894240: a member (vtable 0x80978594)'s destructor (this, flags; vtable 0x80978594) (by use) */
static void pr_mvt8594_dtor(GM_CTX) {
    I2_FN(0x80894240u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(5) = ld16(base, (R(4) + 8));
                R(4) = R(5) + 0x10000u;
                R(0) = R(4) - 72;
                R(0) = R(0) & 0xFFFFu;
                if (CMPU(R(0), 0x2u) > 0) {
                    if (CMPU(R(5), 0x1F1u) != 0) {
                        return;
                    }
                }
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x808942C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = PR_SID_CARRY;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x808942E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = PR_SID_DOWN;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8089430Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(4) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(4);
    R(4) = R(31);
    R(5) = 30;
    BL(0x8089428Cu, hle_fn_800542C0);
}

/* 0x80894320: a member's virtual (its vtable 0x80978594 + 0xC) (by use) */
static void pr_mvt8594_C(GM_CTX) {
    I2_FN(0x80894320u);
    NV_R(31, PR_RO_A8D0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = ld16(base, (R(4) + 8));
                R(3) = R(3) + 0x10000u;
                R(0) = R(3) - 412;
                R(0) = R(0) & 0xFFFFu;
                if (CMPU(R(0), 0x1u) <= 0) {
                    R(3) = 2;
                    BL(0x80894404u, rndInt__8dGameComFUl_800B2EE0);
                    R(0) = gm_u32(R(29) + 628);
                    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(31) + 80;
                    R(5) = 0;
                    LFS(0, R(3) + R(4));
                    R(0) = R(0) & 0x3C000000u;
                    CR0(ctx, R(0));
                    gm_set_u32(R(29) + 2152, R(5));
                    LFS(1, R(31) + 88);
                    STFS(R(29) + 232, 0);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(1, R(31) + 96);
                    }
                    STFS(R(29) + 236, 1);
                }
            }
            return;
        }
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 492;
        BL(0x8089436Cu, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(3) = 2;
    BL(0x8089437Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u8(R(29) + 1117);
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + 80;
    R(5) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(29) + 2152, R(5));
    LFS(1, R(3) + R(4));
    LFS(2, R(31) + 88);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 92);
        FS(1, F(1) * F(0));
        FS(2, F(2) * F(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    STFS(R(29) + 232, 1);
    STFS(R(29) + 236, 2);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(4) = R(29);
    R(5) = 17;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x808943D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80894450: a member's virtual (its vtable 0x80978594 + 0x10) (by use) */
static void pr_mvt8594_10(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) return;
    }
    LFS(0, R(3) + 232);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 232, 0);
}

/* 0x80894480: not read further (by use): no calls; fields + 4 */
static void pr_94480(GM_CTX) {
    I2_FN(0x80894480u);
    R(4) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x2u) != 0) skip_2 = 1;
    }
    if (!skip_2) {
        R(0) = 1;
        gm_set_u32(R(31) + 2172, R(0));
        return;
    }
    if (CMPU(R(0), 0x3u) != 0) {
        return;
    }
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0x200u) == 0) {
        return;
    }
    int skip_4 = 0;
    if (!CR_BIT(ctx, 0)) {
        skip_4 = 1;
    }
    int skip_6 = 0;
    if (!skip_4) {
        if (CMPU(R(0), 0x128u) == 0) {
            return;
        }
        if (CR_BIT(ctx, 0)) {
            if (CMPU(R(0), 0xB2u) < 0) {
                if (CMPU(R(0), 0x3Bu) == 0) {
                    return;
                }
                if (CR_BIT(ctx, 0)) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    if (CMPU(R(0), 0xB0u) >= 0) {
                        return;
                    }
                    skip_6 = 1;
                }
            }
            if (!skip_6) {
                if (CMPU(R(0), 0xDDu) == 0) {
                    return;
                }
                skip_6 = 1;
            }
        }
        if (!skip_6) {
            if (CMPU(R(0), 0x19Eu) < 0) {
                if (CMPU(R(0), 0x171u) == 0) {
                    return;
                }
                if (CR_BIT(ctx, 0)) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    if (CMPU(R(0), 0x19Cu) >= 0) {
                        return;
                    }
                    skip_6 = 1;
                }
            }
            if (!skip_6) {
                if (CMPU(R(0), 0x1F1u) == 0) {
                    return;
                }
                skip_6 = 1;
            }
        }
    }
    if (!skip_6) {
        if (CMPU(R(0), 0x214u) < 0) {
            if (CMPU(R(0), 0x207u) == 0) {
                skip_6 = 1;
            }
            if (!skip_6) {
                if (CR_BIT(ctx, 0)) {
                    if (CMPU(R(0), 0x204u) == 0) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        if (!CR_BIT(ctx, 0)) {
                            return;
                        }
                        if (CMPU(R(0), 0x202u) >= 0) {
                            return;
                        }
                        skip_6 = 1;
                    }
                }
                if (!skip_6) {
                    if (CMPU(R(0), 0x209u) >= 0) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        return;
                    }
                }
            }
        }
        if (!skip_6) {
            if (CMPU(R(0), 0x22Fu) == 0) {
                return;
            }
            if (CR_BIT(ctx, 0)) {
                if (CMPU(R(0), 0x216u) >= 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    return;
                }
            }
            if (!skip_6) {
                if (CMPU(R(0), 0x233u) == 0) {
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x808945A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PR_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808945B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = PR_SID_DOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x808945E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80894600: daPropBlock_c::isSpinLiftUpEnable (vtable 0x809785D0 + 0x74) */
static void pr_isSpinLiftUpEnable(GM_CTX) {
    I2_FN(0x80894600u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089461Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PR_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80894634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80894650: daPropBlock_c::setSpinLiftUpActor (vtable 0x809785D0 + 0x78) */
static void pr_setSpinLiftUpActor(GM_CTX) {
    I2_FN(0x80894650u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80894680u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(30) + 909, (uint8_t)R(0));
    R(3) = R(30);
    R(4) = PR_SID_CARRY;
    gm_set_u32(R(30) + 1900, R(31));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x808946A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808946C0: not read further (by use): calls SmoothRotation__FPsss; fields + 258, + 2160 */
static void pr_946c0(GM_CTX) {
    I2_FN(0x808946C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2160);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        R(4) = 0;
        R(5) = 2048;
        BL(0x808946F8u, hle_SmoothRotation__FPsss);
        R(0) = (int16_t)ld16(base, sp + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 2160, R(0));
        }
    }
}

/* 0x80894730: not read further (by use): no calls; fields + 236, + 248, + 280 */
static void pr_94730(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(3, F_0_5_A92C);
    R(5) = 0x80430000u;
    LFS(0, F_M1_5);
    LFS(2, F_M0_0625);
    FS(0, F(3) * F(0));
    LFS(1, R(3) + AC_SPEED_MAX_Y);
    FS(2, F(3) * F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(3) + AC_ACCEL_Y, 2);
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 248, 0);
    } else {
        R(4) = 0x80430000u;
        LFS(0, F_1_5);
        FS(0, F(3) * F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 248, 0);
        }
    }
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, F_0_5_A92C);
    LFS(0, F_M1_5);
    LFS(2, R(3) + 280);
    FS(0, F(1) * F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 280, 0);
    } else {
        R(4) = 0x80430000u;
        LFS(0, F_1_5);
        FS(0, F(1) * F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 280, 0);
        }
    }
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, F_0_5_A92C);
    LFS(0, F_M1_5);
    LFS(2, R(3) + 236);
    FS(0, F(1) * F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 236, 0);
        return;
    }
    R(4) = 0x80430000u;
    LFS(0, F_1_5);
    FS(0, F(1) * F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 236, 0);
}

/* 0x80894810: not read further (by use): calls DoStuffAndMarkDead */
static void pr_94810(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = R(3) + AC_POS_X;
    LFS(1, F_1_A908);
    hle_DoStuffAndMarkDead(ctx, base); return;
}

/* 0x80894820: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 911, + 2176 */
static void pr_94820(GM_CTX) {
    I2_FN(0x80894820u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2176);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80940000u;
        LFS(0, F_1_A908);
        R(4) = R(30);
        STFS(sp + 8, 0);
        R(5) = PR_DATA_858C;
        R(8) = sp + 8;
        R(6) = 3;
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        R(7) = gm_u8(R(3) + 911);
        R(3) = R(3) + 1844;
        BL(0x8089487Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
        R(0) = 2048;
        gm_set_u32(R(30) + 2052, R(0));
        R(3) = R(30) + 1844;
        BL(0x8089488Cu, hle_entry__9dBg_ctr_cFv);
        R(0) = 1;
        gm_set_u32(R(30) + 1900, R(31));
        gm_set_u32(R(30) + 2176, R(0));
    }
}

/* 0x808948B0: not read further (by use): calls showFukidashi__8dGameComFii; fields + 909, + 2184 */
static void pr_948b0(GM_CTX) {
    I2_FN(0x808948B0u);
    R(6) = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 909);
    R(5) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2184);
        if (CMPS(R(0), 0) == 0) {
            skip_7 = 1;
        }
        if (!skip_7) {
            R(4) = 0x80430000u;
            R(0) = ((int32_t)R(5) * 572);
            R(4) = gm_u32(R(4) - 23776);
            R(4) = R(4) + R(0);
            R(0) = gm_u8(R(4) + 897);
            if (CMPS(R(0), 0) != 0) {
                skip_7 = 1;
            }
            if (!skip_7) {
                R(6) = 1;
                skip_7 = 1;
            }
        }
    }
    if (!skip_7) {
        R(0) = 0;
        gm_set_u32(R(3) + 2184, R(0));
    }
    if (CMPS(R(6), 0) != 0) {
        R(3) = gm_u8(R(3) + 909);
        R(4) = 19;
        R(3) = (int8_t)R(3);
        BL(0x80894928u, showFukidashi__8dGameComFii_800B3600);
        R(0) = 1;
        gm_set_u32(R(31) + 2180, R(0));
    }
}

/* 0x80894950: not read further (by use): calls getPlayer__9daPyMng_cFi, checkFootEnm__5dBc_cFv, checkHead__5dBc_cFUl, checkWallEnm__5dBc_cFPf; fields + 172, + 176, + 180, + 628, + 909, + 2072, + 2084, + 2100 */
static void pr_94950(GM_CTX) {
    I2_FN(0x80894950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = gm_u8(R(3) + 909);
    STFS(sp + 12, 2);
    R(3) = (int8_t)R(3);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x80894990u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 172);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 180);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
    }
    R(5) = gm_u32(R(31) + 2072);
    R(3) = R(31) + 492;
    R(4) = gm_u32(R(31) + 2084);
    NV_R(29, 0);
    R(0) = gm_u32(R(31) + 2100);
    R(5) = R(5) | 0x80000000u;
    R(4) = R(4) | 0x80000000u;
    gm_set_u32(R(31) + 2072, R(5));
    R(0) = R(0) | 0x80000000u;
    gm_set_u32(R(31) + 2084, R(4));
    gm_set_u32(R(31) + 2100, R(0));
    BL(0x808949E4u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x1u);
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x808949FCu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(29) | 0x2u;
        NV_R(29, R(0) & 0xFFu);
    }
    R(4) = 0x80940000u;
    R(3) = R(31) + 492;
    LFS(0, F_M1);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x80894A24u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(29) | 0x4u;
        NV_R(29, R(0) & 0xFFu);
    }
    R(4) = 0x80940000u;
    R(3) = R(31) + 492;
    LFS(0, F_1_A908);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x80894A4Cu, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(29) | 0x8u;
        NV_R(29, R(0) & 0xFFu);
    }
    R(0) = R(29) & 0x1u;
    CR0(ctx, R(0));
    R(3) = R(29) & 0xFFu;
    R(4) = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
    }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = R(3) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    if (CMPS(R(4), 2) >= 0) {
        R(3) = 0x80940000u;
        LFS(2, sp + 12);
        LFS(1, F_1_A908);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS_X, 2);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(31) + 1900, R(30));
        }
    }
    R(4) = gm_u32(R(31) + 2072);
    R(3) = gm_u32(R(31) + 2084);
    R(0) = gm_u32(R(31) + 2100);
    R(4) = R(4) & 0x7FFFFFFFu;
    R(3) = R(3) & 0x7FFFFFFFu;
    gm_set_u32(R(31) + 2072, R(4));
    R(0) = R(0) & 0x7FFFFFFFu;
    gm_set_u32(R(31) + 2084, R(3));
    gm_set_u32(R(31) + 2100, R(0));
}

/* 0x80894B10: daPropBlock_c::initializeState_Wait (its StateID's, sinit) */
static void pr_initializeState_Wait(GM_CTX) {
    R(0) = 1;
    R(4) = PR_RO_A8D0;
    gm_set_u32(R(3) + 2152, R(0));
    LFS(2, R(4) + 48);
    LFS(1, R(4) + 104);
    LFS(0, R(4) + 108);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
}

/* 0x80894B50: daPropBlock_c::finalizeState_Wait (its StateID's, sinit) */
static void pr_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80894B60: daPropBlock_c::executeState_Wait (its StateID's, sinit) */
static void pr_executeState_Wait(GM_CTX) {
    I2_FN(0x80894B60u);
    gptr sp = gm_frame_sp;
    NV_R(31, PR_RO_A8D0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2172);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x80894B98u, hle_fn_2_127070);
    }
    R(3) = R(29);
    BL(0x80894BA0u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80894BA8u, hle_doSpriteMovement);
    R(0) = gm_u32(R(29) + 2176);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29) + 1844;
        BL(0x80894BBCu, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = R(29) + 492;
    NV_R(30, 0);
    BL(0x80894BC8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + 2152);
        LFS(0, R(31) + 48);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(29) + AC_SPEED_X);
            LFS(2, R(31) + 92);
            R(0) = gm_u8(R(29) + 1117);
            FS(1, F(0) * F(2));
            LFS(0, R(31) + 72);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(29) + AC_SPEED_Y, 0);
            STFS(R(29) + AC_SPEED_X, 1);
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(0) * F(2));
                STFS(R(29) + AC_SPEED_Y, 0);
            }
            R(3) = gm_u32(R(29) + 2152);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 2152, R(0));
        } else {
            NV_R(30, 1);
            STFS(R(29) + AC_SPEED_X, 0);
        }
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80894C34u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 112);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    LFS(0, R(31) + 56);
    R(3) = R(29) + 492;
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    BL(0x80894C58u, checkWallEnm__5dBc_cFPf_80072CB0);
    LFS(0, R(31) + 100);
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    R(3) = R(29) + 492;
    R(4) = sp + 8;
    BL(0x80894C70u, checkWallEnm__5dBc_cFPf_80072CB0);
    R(4) = gm_u32(R(29) + 628);
    R(0) = R(31) | R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(0) = R(4) | R(0);
    gm_set_u32(R(29) + 628, R(0));
    int skip_8 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 0) == 0) skip_8 = 1;
    }
    if (!skip_8) {
        LFS(0, R(29) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(29) + AC_SPEED_X, 0);
    }
    if (CMPS(R(30), 0) != 0) {
        R(5) = 0x80430000u;
        R(3) = R(29);
        R(4) = R(5) - 25336;
        LFS(1, D_80429D08);
        LFS(0, R(4) + 4);
        R(5) = sp + 16;
        STFS(sp + 16, 1);
        R(4) = 3;
        STFS(sp + 20, 0);
        BL(0x80894CCCu, fn_800651C0);
    }
    R(3) = R(29);
    BL(0x80894CD4u, hle_fn_2_126F10);
    R(3) = R(29);
    BL(0x80894CDCu, hle_fn_2_127060);
}

/* 0x80894D00: daPropBlock_c::initializeState_Carry (its StateID's, sinit) */
static void pr_initializeState_Carry(GM_CTX) {
    I2_FN(0x80894D00u);
    R(4) = 3;
    R(0) = 9;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(5) = gm_u8(R(3) + 909);
    gm_set_u8(R(3) + 373, (uint8_t)R(0));
    R(5) = (int8_t)R(5);
    gm_set_u32(R(3) + 2168, R(31));
    BL(0x80894D38u, fn_80065480);
    gm_set_u32(R(30) + 2180, R(31));
    gm_set_u32(R(30) + 2176, R(31));
}

/* 0x80894D60: daPropBlock_c::finalizeState_Carry (its StateID's, sinit) */
static void pr_finalizeState_Carry(GM_CTX) {
    I2_FN(0x80894D60u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80894D80u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(31);
    BL(0x80894D88u, hle_fn_8012E510);
    R(3) = gm_u32(R(31) + 300);
    R(0) = 0;
    gm_set_u8(R(31) + 373, (uint8_t)R(0));
    R(0) = R(3) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 300, R(0));
}

/* 0x80894DB0: daPropBlock_c::executeState_Carry (its StateID's, sinit) */
static void pr_executeState_Carry(GM_CTX) {
    I2_FN(0x80894DB0u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80894DD4u, hle_getPlayer__9daPyMng_cFi);
    NV_R(30, R(3));
    R(4) = 70;
    BL(0x80894DE0u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 373, (uint8_t)R(0));
    } else {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x80894E00u, hle_fn_2_127070);
    }
    R(3) = gm_u32(R(31) + 300);
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    int skip_9 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 4;
            BL(0x80894E20u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) skip_9 = 1;
        }
    }
    int skip_10 = 0;
    if (!skip_9) {
        R(0) = gm_u32(R(31) + 300);
        NV_R(30, 0);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 1);
        } else {
            R(4) = gm_u32(R(31) + 2084);
            R(3) = gm_u32(R(31) + 2100);
            R(0) = gm_u8(R(31) + 909);
            R(4) = R(4) | 0x900000u;
            R(3) = R(3) | 0x900000u;
            gm_set_u32(R(31) + 2084, R(4));
            gm_set_u32(R(31) + 2100, R(3));
            gm_set_u8(R(31) + 644, (uint8_t)R(0));
        }
        R(3) = 0x80940000u;
        R(0) = gm_u8(R(31) + 304);
        LFS(0, F_M0_1875);
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        R(3) = R(31);
        R(4) = PR_SID_THROW;
        STFS(R(31) + AC_ACCEL_Y, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80894E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(30), 0) != 0) {
            R(3) = 0x80940000u;
            LFS(0, F_0_A900);
            STFS(R(31) + AC_SPEED_X, 0);
        }
        R(0) = gm_u32(R(31) + 300);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            skip_10 = 1;
        }
        if (!skip_10) {
            R(3) = R(31) + 1476;
            R(4) = 0;
            BL(0x80894EBCu, finalizePropelFly__14dPropelParts_cFs_800D8510);
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        R(3) = R(30);
        BL(0x80894EC8u, hle_fn_80129910);
        R(0) = (int16_t)ld16(base, (R(30) + 258));
        R(3) = (int16_t)R(3);
        R(0) = R(0) + R(3);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80894EE4u, checkHead__5dBc_cFUl_8006EF40);
    R(0) = gm_u32(R(31) + 2176);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80894EF8u, hle_fn_2_126590);
        R(3) = R(31) + 1844;
        BL(0x80894F00u, hle_calc__9dBg_ctr_cFv);
    }
    R(0) = gm_u32(R(31) + 2168);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 1484);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u8(R(31) + 909);
            R(4) = 3;
            R(3) = (int8_t)R(3);
            BL(0x80894F28u, hideFukidashiForSession__8dGameComFii_800B3780);
            R(3) = gm_u8(R(31) + 909);
            R(4) = 19;
            R(5) = 0;
            R(3) = (int8_t)R(3);
            BL(0x80894F3Cu, hideFukidashiForLevel__8dGameComFiii_800B3720);
            R(3) = 0;
            R(0) = 1;
            gm_set_u32(R(31) + 2184, R(3));
            gm_set_u32(R(31) + 2168, R(0));
            gm_set_u32(R(31) + 2180, R(3));
        } else {
            R(0) = 1;
            gm_set_u32(R(31) + 2184, R(0));
        }
        R(3) = R(31);
        BL(0x80894F64u, hle_fn_2_127100);
    }
}

/* 0x80894F80: daPropBlock_c::initializeState_Throw (its StateID's, sinit) */
static void pr_initializeState_Throw(GM_CTX) {
    I2_FN(0x80894F80u);
    NV_R(30, PR_RO_A8D0);
    NV_R(29, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80894FB0u, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(29) + 840);
    R(4) = R(30) + 120;
    LFS(0, R(3) + 232);
    R(3) = R(29);
    LFS(1, R(30) + 128);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(4) + R(0));
    FS(3, F(1) * F(0));
    LFS(1, R(30) + 132);
    STFS(R(29) + AC_SPEED_Y, 1);
    LFS(0, R(30) + 48);
    FS(1, F(2) + F(3));
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + AC_SPEED_X, 1);
    BL(0x80894FECu, hle_fn_2_1271A0);
    NV_R(31, 1);
    R(3) = 18;
    NV_R(30, 0);
    R(0) = 9;
    gm_set_u32(R(29) + 2148, R(3));
    R(3) = R(29) + 1844;
    gm_set_u32(R(29) + 2152, R(30));
    gm_set_u32(R(29) + 2160, R(31));
    gm_set_u32(R(29) + 2164, R(31));
    gm_set_u8(R(29) + 373, (uint8_t)R(0));
    BL(0x80895018u, hle_release__9dBg_ctr_cFv);
    R(3) = gm_u8(R(29) + 909);
    R(4) = 19;
    gm_set_u32(R(29) + 2176, R(30));
    R(5) = 0;
    R(3) = (int8_t)R(3);
    BL(0x80895030u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
    R(0) = gm_u8(R(29) + 909);
    LFS(0, R(29) + 2128);
    R(0) = (int8_t)R(0);
    R(3) = gm_u8(R(29) + 293);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
    gm_set_u32(R(29) + 2184, R(30));
    R(0) = ~(R(0) | R(0));
    R(0) = R(0) & 0xFFu;
    gm_set_u32(R(29) + 2180, R(30));
    R(0) = R(3) & R(0);
    gm_set_u8(R(29) + 293, (uint8_t)R(0));
    STFS(R(29) + AC_POS_Z, 0);
}

/* 0x80895080: daPropBlock_c::finalizeState_Throw (its StateID's, sinit) */
static void pr_finalizeState_Throw(GM_CTX) {
    R(4) = 0xFF700000u;
    R(0) = gm_u32(R(3) + 2052);
    R(8) = R(4) - 1;
    R(5) = gm_u32(R(3) + 2084);
    R(4) = R(0) & 0xFFFFEFFFu;
    R(6) = gm_u32(R(3) + 2100);
    R(7) = R(5) & R(8);
    R(5) = -1;
    R(6) = R(6) & R(8);
    R(0) = 0;
    gm_set_u32(R(3) + 2084, R(7));
    gm_set_u32(R(3) + 2100, R(6));
    gm_set_u8(R(3) + 644, (uint8_t)R(5));
    gm_set_u32(R(3) + 2052, R(4));
    gm_set_u8(R(3) + 373, (uint8_t)R(0));
    hle_fn_80065CB0(ctx, base); return;
}

/* 0x808950C0: daPropBlock_c::executeState_Throw (its StateID's, sinit) */
static void pr_executeState_Throw(GM_CTX) {
    I2_FN(0x808950C0u);
    NV_R(31, PR_RO_A8D0);
    NV_R(30, R(3));
    LFS(1, R(31) + 48);
    LFS(0, R(3) + 2116);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        STFS(R(3) + 232, 0);
    } else {
        LFS(0, R(3) + 2120);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 2)) {
            STFS(R(3) + 236, 0);
        }
    }
    R(4) = gm_u32(R(3) + 2148);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2148, R(0));
    }
    R(0) = gm_u32(R(3) + 2148);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 2172);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80895140u, hle_fn_2_127070);
            R(0) = 6144;
            gm_set_u32(R(30) + 2052, R(0));
        }
    }
    R(3) = R(30);
    BL(0x80895150u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80895158u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80895160u, hle_fn_2_126F10);
    R(3) = R(30) + 492;
    BL(0x80895168u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 2152);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(30) + AC_SPEED_X);
            LFS(2, R(31) + 92);
            R(0) = gm_u8(R(30) + 1117);
            FS(1, F(0) * F(2));
            LFS(0, R(31) + 72);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(30) + AC_SPEED_Y, 0);
            STFS(R(30) + AC_SPEED_X, 1);
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(0) * F(2));
                STFS(R(30) + AC_SPEED_Y, 0);
            }
            R(3) = gm_u32(R(30) + 2152);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 2152, R(0));
        } else {
            LFS(0, R(31) + 48);
            R(0) = 0;
            STFS(R(30) + AC_SPEED_Y, 0);
            R(3) = R(30);
            gm_set_u32(R(30) + 2164, R(0));
            R(4) = PR_SID_WAIT;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x808951E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x808951F0u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 112);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30);
    BL(0x80895208u, hle_fn_80097050);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = gm_u32(R(30) + 2176);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 1844;
        BL(0x80895230u, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = R(30);
    BL(0x80895238u, hle_fn_2_127060);
    LFS(0, R(31) + 48);
    STFS(R(30) + 2116, 0);
    STFS(R(30) + 2120, 0);
}

/* 0x80895260: daPropBlock_c::initializeState_Down (its StateID's, sinit) */
static void pr_initializeState_Down(GM_CTX) {
    I2_FN(0x80895260u);
    R(4) = 0x80940000u;
    LFS(0, F_0_A900);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    BL(0x80895290u, hle_fn_2_1271A0);
    R(3) = gm_u8(R(30) + 909);
    R(0) = 1;
    R(4) = 18;
    NV_R(31, 0);
    gm_set_u32(R(30) + 2148, R(4));
    R(3) = (int8_t)R(3);
    R(4) = 19;
    R(5) = 0;
    gm_set_u32(R(30) + 2152, R(31));
    gm_set_u32(R(30) + 2160, R(0));
    gm_set_u32(R(30) + 2164, R(0));
    BL(0x808952C0u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
    gm_set_u32(R(30) + 2184, R(31));
    R(3) = R(30) + 1476;
    R(4) = 0;
    gm_set_u32(R(30) + 2180, R(31));
    BL(0x808952D4u, finalizePropelFly__14dPropelParts_cFs_800D8510);
    R(3) = R(30) + 1844;
    BL(0x808952DCu, hle_release__9dBg_ctr_cFv);
    LFS(0, R(30) + 2128);
    gm_set_u32(R(30) + 2176, R(31));
    STFS(R(30) + AC_POS_Z, 0);
}

/* 0x80895300: daPropBlock_c::finalizeState_Down (its StateID's, sinit) */
static void pr_finalizeState_Down(GM_CTX) {
    hle_fn_2_1278D0(ctx, base); return;
}

/* 0x80895310: daPropBlock_c::executeState_Down (its StateID's, sinit) */
static void pr_executeState_Down(GM_CTX) {
    hle_fn_2_127910(ctx, base); return;
}

/* 0x80895320: daPropBlock_c::dtor (vtable 0x809785D0 + 0x48) */
static void pr_dtor(GM_CTX) {
    I2_FN(0x80895320u);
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
    R(3) = R(3) + 1844;
    BL(0x80895354u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(29); R(0) = a_ + 0x5C4u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(0); R(31) = a_ + 0x14u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80895378u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8089538Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x58Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8089539Cu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 1356;
    R(4) = -1;
    BL(0x808953A8u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1324;
    R(4) = -1;
    BL(0x808953B4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x808953C0u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808953D0u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808953F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pr_sinit(GM_CTX) {
    I2_FN(0x808953F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    NV_R(28, PR_PROFILE);
    R(3) = R(28) + 792;
    NV_R(26, gm_u32(R(28) + 792));
    R(6) = R(28) + 804;
    R(5) = R(28) + 816;
    R(12) = gm_u32(R(3) + 4);
    NV_R(27, PR_BSS_E4B0);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, PR_RO_A8D0);
    R(10) = gm_u32(R(28) + 804);
    R(4) = R(28) + 936;
    R(9) = gm_u32(R(6) + 4);
    R(3) = R(27) + 16;
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 816);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 132, R(26));
    gm_set_u32(sp + 136, R(12));
    gm_set_u32(sp + 140, R(11));
    gm_set_u32(sp + 144, R(10));
    gm_set_u32(sp + 148, R(9));
    gm_set_u32(sp + 152, R(8));
    gm_set_u32(sp + 156, R(7));
    gm_set_u32(sp + 160, R(6));
    gm_set_u32(sp + 164, R(0));
    BL(0x8089547Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 16;
    NV_R(26, gm_u32(sp + 156));
    NV_R(30, PR_DATA_89A0);
    R(12) = gm_u32(sp + 160);
    NV_R(31, 0x80890000u);
    R(11) = gm_u32(sp + 164);
    R(4) = R(31) + 22384;
    R(10) = gm_u32(sp + 144);
    R(5) = R(27) + 0;
    R(9) = gm_u32(sp + 148);
    R(8) = gm_u32(sp + 152);
    R(7) = gm_u32(sp + 132);
    R(6) = gm_u32(sp + 136);
    R(0) = gm_u32(sp + 140);
    gm_set_u32(R(27) + 16, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808954E4u, __register_global_object_8076D820);
    R(3) = R(28) + 828;
    R(6) = R(28) + 840;
    R(5) = R(28) + 852;
    NV_R(26, gm_u32(R(28) + 828));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 964;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 80;
    R(10) = gm_u32(R(28) + 840);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 852);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 96, R(26));
    gm_set_u32(sp + 100, R(12));
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(6));
    gm_set_u32(sp + 128, R(0));
    BL(0x80895544u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 80;
    NV_R(26, gm_u32(sp + 120));
    R(12) = gm_u32(sp + 124);
    R(4) = R(31) + 22384;
    R(11) = gm_u32(sp + 128);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 108);
    R(9) = gm_u32(sp + 112);
    R(8) = gm_u32(sp + 116);
    R(7) = gm_u32(sp + 96);
    R(6) = gm_u32(sp + 100);
    R(0) = gm_u32(sp + 104);
    gm_set_u32(R(27) + 80, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808955A0u, __register_global_object_8076D820);
    R(3) = R(28) + 864;
    R(6) = R(28) + 876;
    R(5) = R(28) + 888;
    NV_R(26, gm_u32(R(28) + 864));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 996;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 144;
    R(10) = gm_u32(R(28) + 876);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 888);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 60, R(26));
    gm_set_u32(sp + 64, R(12));
    gm_set_u32(sp + 68, R(11));
    gm_set_u32(sp + 72, R(10));
    gm_set_u32(sp + 76, R(9));
    gm_set_u32(sp + 80, R(8));
    gm_set_u32(sp + 84, R(7));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(0));
    BL(0x80895600u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 144;
    NV_R(26, gm_u32(sp + 84));
    R(12) = gm_u32(sp + 88);
    R(4) = R(31) + 22384;
    R(11) = gm_u32(sp + 92);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 72);
    R(9) = gm_u32(sp + 76);
    R(8) = gm_u32(sp + 80);
    R(7) = gm_u32(sp + 60);
    R(6) = gm_u32(sp + 64);
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(27) + 144, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8089565Cu, __register_global_object_8076D820);
    R(3) = R(28) + 900;
    R(6) = R(28) + 912;
    R(5) = R(28) + 924;
    NV_R(26, gm_u32(R(28) + 900));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1028;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 208;
    R(10) = gm_u32(R(28) + 912);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 924);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 24, R(26));
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(0));
    BL(0x808956BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 208;
    NV_R(26, gm_u32(sp + 48));
    R(12) = gm_u32(sp + 52);
    R(4) = R(31) + 22384;
    R(11) = gm_u32(sp + 56);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 36);
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(7) = gm_u32(sp + 24);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(27) + 208, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80895718u, __register_global_object_8076D820);
    LFS(3, R(29) + 136);
    R(3) = R(28) + 12;
    LFS(2, R(29) + 140);
    R(11) = sp + 192;
    LFS(1, R(29) + 52);
    LFS(0, R(29) + 48);
    STFS(R(28) + 12, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x808958F0: the profile's build (REMO_DOOR): new daRemoDoor_c, its constructor inlined (the vtable 0x80978A10) */
static void rd_build(GM_CTX) {
    I2_FN(0x808958F0u);
    R(3) = 1072;
    BL(0x80895908u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80895918u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = RD_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8089592Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8089593Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80895960: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void rd_createModel_5960(GM_CTX) {
    I2_FN(0x80895960u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, RD_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8089599Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x808959B4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 44;
    BL(0x808959C4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808959E4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x808959ECu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x808959F4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80895A10: daRemoDoor_c::create (vtable 0x80978A10 + 0x8) */
static void rd_create(GM_CTX) {
    I2_FN(0x80895A10u);
    gptr sp = gm_frame_sp;
    NV_R(31, RD_RO_A960);
    NV_R(30, R(3));
    BL(0x80895A34u, hle_fn_2_1281B0);
    LFS(7, R(31) + 0);
    LFS(6, R(31) + 4);
    R(3) = R(30) + 916;
    LFS(5, R(31) + 8);
    R(4) = RD_SID_OPENREADY;
    LFS(4, R(31) + 12);
    LFS(3, R(31) + 16);
    LFS(2, R(31) + 20);
    LFS(1, R(31) + 24);
    LFS(0, R(31) + 28);
    STFS(R(30) + AC_SCALE_Z, 7);
    STFS(R(30) + AC_SCALE_X, 6);
    STFS(R(30) + AC_SCALE_Y, 5);
    STFS(R(30) + AC_POS_Z, 4);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80895A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80895AB0: daRemoDoor_c::execute (vtable 0x80978A10 + 0x20) */
static void rd_execute(GM_CTX) {
    I2_FN(0x80895AB0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80895ACCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80895AF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80895B10: daRemoDoor_c::draw (vtable 0x80978A10 + 0x2C) */
static void rd_draw(GM_CTX) {
    I2_FN(0x80895B10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    BL(0x80895B38u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80895B4Cu, hle_applyRotationY__4mMtxFPs);
    R(3) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(2, F_0_A970);
    R(3) = sp + 16;
    LFS(1, F_M24);
    FU(3) = FU(2);
    BL(0x80895B68u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 16;
    R(5) = R(3);
    BL(0x80895B78u, PSMTXConcat_801C0540);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80895B84u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80895B90u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80895BA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 76));
    R(3) = 1;
}

/* 0x80895BC0: daRemoDoor_c::initializeState_OpenReady (its StateID's, sinit) */
static void rd_initializeState_OpenReady(GM_CTX) {
    return;
}

/* 0x80895BD0: daRemoDoor_c::finalizeState_OpenReady (its StateID's, sinit) */
static void rd_finalizeState_OpenReady(GM_CTX) {
    return;
}

/* 0x80895BE0: daRemoDoor_c::executeState_OpenReady (its StateID's, sinit) */
static void rd_executeState_OpenReady(GM_CTX) {
    I2_FN(0x80895BE0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(DAPYMNG_C_MCTRLPLRNO);
    if (CMPU(R(0), 0x4u) < 0) {
        R(3) = 0x80430000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) - 24752);
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        BL(0x80895C1Cu, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
        R(0) = rotl32(R(3), 16) & 0xFFFFu;
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 8192) >= 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RD_SID_OPEN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80895C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80895C60: daRemoDoor_c::initializeState_Open (its StateID's, sinit) */
static void rd_initializeState_Open(GM_CTX) {
    I2_FN(0x80895C60u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x80895C88u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 653;
    R(6) = 0;
    BL(0x80895C9Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80895CB0: daRemoDoor_c::finalizeState_Open (its StateID's, sinit) */
static void rd_finalizeState_Open(GM_CTX) {
    return;
}

/* 0x80895CC0: daRemoDoor_c::executeState_Open (its StateID's, sinit) */
static void rd_executeState_Open(GM_CTX) {
    I2_FN(0x80895CC0u);
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(4) = R(4) + 1024;
    R(0) = (int16_t)R(4);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = -32768;
    }
    R(0) = (int16_t)R(4);
    st16(base, (R(3) + 258), R(4));
    if (CMPS(R(0), -32768) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DAPYMNG_C_MCTRLPLRNO);
        if (CMPU(R(0), 0x4u) < 0) {
            R(3) = 0x80430000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(3) - 24752);
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 4);
            BL(0x80895D20u, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
            R(0) = rotl32(R(3), 16) & 0xFFFFu;
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), 4096) <= 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = RD_SID_CLOSE;
                ctx->ctr = R(12);
                { ctx->lr = 0x80895D4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80895D60: daRemoDoor_c::initializeState_Close (its StateID's, sinit) */
static void rd_initializeState_Close(GM_CTX) {
    return;
}

/* 0x80895D70: daRemoDoor_c::finalizeState_Close (its StateID's, sinit) */
static void rd_finalizeState_Close(GM_CTX) {
    I2_FN(0x80895D70u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(5) + 172;
    BL(0x80895D98u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 654;
    R(6) = 0;
    BL(0x80895DACu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80895DC0: daRemoDoor_c::executeState_Close (its StateID's, sinit) */
static void rd_executeState_Close(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    R(4) = R(4) - 1024;
    R(0) = (int16_t)R(4);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0;
    }
    R(0) = (int16_t)R(4);
    CR0(ctx, R(0));
    st16(base, (R(3) + 258), R(4));
    if ((!CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = RD_SID_OPENREADY;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80895DF8: (empty; no StateID or vtable here refers to it) (by use) */
static void rd_noop_95df8(GM_CTX) {
    return;
}

/* 0x80895E00: daRemoDoor_c::dtor (vtable 0x80978A10 + 0x48) */
static void rd_dtor(GM_CTX) {
    I2_FN(0x80895E00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x80895E30u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x80895E3Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80895E48u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80895E58u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80895E80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rd_sinit(GM_CTX) {
    I2_FN(0x80895E80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, RD_PROFILE);
    R(3) = R(29) + 280;
    NV_R(27, gm_u32(R(29) + 280));
    R(6) = R(29) + 292;
    R(5) = R(29) + 304;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RD_BSS_E5B0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 392;
    R(10) = gm_u32(R(29) + 292);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 304);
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
    BL(0x80895F04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, RD_DATA_8BB8);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80890000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 24832;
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
    BL(0x80895F6Cu, __register_global_object_8076D820);
    R(3) = R(29) + 316;
    R(6) = R(29) + 328;
    R(5) = R(29) + 340;
    NV_R(27, gm_u32(R(29) + 316));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 328);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 340);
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
    BL(0x80895FCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 24832;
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
    BL(0x80896028u, __register_global_object_8076D820);
    R(3) = R(29) + 352;
    R(6) = R(29) + 364;
    R(5) = R(29) + 376;
    NV_R(27, gm_u32(R(29) + 352));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 452;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 364);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 376);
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
    BL(0x80896088u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 24832;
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
    BL(0x808960E4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80896280: the profile's build (REMO_LINE_LIFT): new daRemoLineLift_c, its constructor inlined (the vtable 0x80978C58) */
static void rll_build(GM_CTX) {
    I2_FN(0x80896280u);
    R(3) = 1528;
    BL(0x808962A0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808962B0u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = RLL_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808962C4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x808962D4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1072);
        R(3) = R(29);
        BL(0x808962E0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = RLL_DATA_1528;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1128, R(3));
        R(3) = R(30) + 1140;
        gm_set_u32(R(30) + 1132, R(31));
        gm_set_u32(R(30) + 1136, R(31));
        BL(0x80896308u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1128, R(3));
        R(3) = R(30) + 1172;
        gm_set_u32(R(30) + 1168, R(31));
        BL(0x80896320u, __ct__18StandOnTopColliderFv_800DB130);
        R(3) = R(30) + 1268;
        BL(0x80896328u, fn_800C0D70);
    }
    R(3) = R(30);
}

/* 0x80896350: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1008 (by use) */
static void rll_createModel_6350(GM_CTX) {
    I2_FN(0x80896350u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    FU(31) = FU(1);
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(27, R(3));
    NV_R(28, RLL_PROFILE);
    NV_R(29, RLL_RO_A990);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 976;
    BL(0x808963A0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 28;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 56;
    R(3) = R(3) + 4;
    BL(0x808963B8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1004, R(3));
    R(3) = R(27) + 1004;
    R(4) = R(28) + 56;
    BL(0x808963C8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1008;
    R(4) = sp + 24;
    R(5) = R(27) + 976;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x808963ECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1008;
    BL(0x808963F4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = gm_u32(R(29) + 28);
    R(3) = R(27) + 1004;
    BL(0x80896400u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1072;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(27) + 976;
    R(7) = 0;
    BL(0x80896424u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(27) + 1072;
    R(4) = R(27) + 1008;
    R(5) = sp + 32;
    R(6) = 1;
    BL(0x8089643Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 56);
    R(3) = R(27) + 1008;
    R(4) = R(27) + 1072;
    BL(0x8089644Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 60);
    R(3) = R(27) + 1072;
    BL(0x80896458u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1004;
    R(4) = R(28) + 76;
    BL(0x80896464u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1128;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(27) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x8089648Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(27) + 1128;
    R(4) = R(27) + 1008;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x808964A8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1008);
    R(3) = R(27) + 1008;
    R(4) = R(27) + 1128;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808964C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(3) = R(27) + 1128;
    R(4) = 0;
    BL(0x808964D0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 976;
    BL(0x808964D8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x80896500: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180 (by use) */
static void rll_calcModel_6500(GM_CTX) {
    I2_FN(0x80896500u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80896528u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80896534u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80896540u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8089654Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80896560: not read further (by use): no calls; fields + 172 */
static void rll_96560(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80940000u;
    R(5) = gm_u32(R(5) - 25088);
    LFS(2, F_32);
    LFS(1, R(5) + 56);
    LFS(3, R(3) + AC_POS_X);
    FS(0, F(1) - F(2));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(0, R(5) + 64);
    FS(0, F(1) + F(0));
    FS(0, F(2) + F(0));
    cr_fcmp(ctx, 0, F(3), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808965B0: not read further (by use): no calls */
static void rll_965b0(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = gm_u32(ACTORMNG_P);
    R(0) = gm_u8(R(4) + 13);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 1518, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(5) - 25280);
        R(3) = gm_u8(R(3) + 14);
        R(3) = (int8_t)R(3);
        return;
    }
    R(3) = -1;
}

/* 0x808965E0: not read further (by use): calls rll_965b0; fields + 916, + 1519 */
static void rll_965e0(GM_CTX) {
    I2_FN(0x808965E0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80896604u, hle_fn_2_128E00);
    gm_set_u32(R(30) + 0, R(3));
    NV_R(31, R(3));
    R(0) = gm_u8(R(29) + 1519);
    R(0) = (int8_t)R(0);
    R(4) = R(0) - R(3);
    R(0) = R(3) - R(0);
    R(0) = R(4) | R(0);
    NV_R(30, rotl32(R(0), 1) & 0x1u);
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RLL_SID_CHANGEPLAYER;
        ctx->ctr = R(12);
        { ctx->lr = 0x80896644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    gm_set_u8(R(29) + 1519, (uint8_t)R(31));
    R(3) = R(30);
}

/* 0x80896670: not read further (by use): calls rll_96670, search__7fBase_cFUi */
static void rll_96670(GM_CTX) {
    I2_FN(0x80896670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    NV_R(30, R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(0) = ld16(base, (R(3) + 8));
    R(4) = 0;
    if (CMPU(R(0), 0x19Bu) == 0) {
        R(4) = R(3) + 1120;
    } else {
        if (CMPU(R(0), 0x1A1u) == 0) {
            R(4) = R(3) + 1228;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        NV_R(31, gm_u32(R(4) + 12));
        for (;;) {
            if (CMPS(R(31), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(31) + 4);
            R(4) = R(30);
            BL(0x808966D4u, hle_fn_2_128EC0);
            NV_R(30, R(3));
            NV_R(31, gm_u32(R(31) + 108));
        }
        R(3) = R(30);
        return;
    }
    R(0) = gm_u8(R(3) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80896708u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u8(R(3) + 0);
        R(3) = (int8_t)R(3);
        if (CMPU(R(3), 0x4u) < 0) {
            R(0) = 1;
            { uint32_t s_ = R(3) & 63; R(4) = s_ > 31 ? 0 : R(0) << s_; }
            R(0) = R(30) & R(4);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 10872);
                NV_R(30, R(30) | R(4));
                BL(0x80896734u, hle_search__7fBase_cFUi);
                R(4) = R(30);
                BL(0x8089673Cu, hle_fn_2_128EC0);
                NV_R(30, R(3));
            }
        }
    }
    R(3) = R(30);
}

/* 0x80896760: not read further (by use): calls rll_96670; fields + 1188 */
static void rll_96760(GM_CTX) {
    I2_FN(0x80896760u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, gm_u32(R(3) + 1188));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 4);
        BL(0x80896784u, hle_fn_2_128EC0);
        R(4) = R(3);
        NV_R(31, gm_u32(R(31) + 12));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = R(4);
}

/* 0x808967B0: daRemoLineLift_c::create (vtable 0x80978C58 + 0x8) */
static void rll_create(GM_CTX) {
    I2_FN(0x808967B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, RLL_RO_A990);
    NV_R(30, R(3));
    LFS(1, R(31) + 56);
    LFS(2, R(31) + 68);
    LFS(0, R(31) + 72);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 2);
    STFS(R(3) + 796, 0);
    BL(0x808967F0u, hle_fn_2_128BA0);
    LFS(4, R(31) + 76);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 56);
    R(4) = R(30);
    R(0) = gm_u8(D_80429D28);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    FU(2) = FU(1);
    LFS(3, R(31) + 80);
    gm_set_u8(R(30) + 1246, (uint8_t)R(0));
    R(3) = R(30) + 1172;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x80896828u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = 4;
    gm_set_u32(R(30) + 1232, R(0));
    R(3) = R(30) + 1172;
    BL(0x80896838u, addToList__13BasicColliderFv_800DAE80);
    LFS(2, R(30) + AC_POS_Y);
    R(3) = R(30) + 1268;
    LFS(0, R(30) + AC_POS_X);
    R(4) = sp + 24;
    STFS(sp + 24, 0);
    R(5) = 1;
    LFS(1, R(31) + 56);
    R(6) = 0;
    STFS(sp + 28, 2);
    BL(0x80896860u, fn_800C10F0);
    LFS(1, R(31) + 84);
    R(3) = R(30) + 1268;
    LFS(0, R(31) + 56);
    R(4) = sp + 16;
    STFS(sp + 16, 1);
    R(5) = 1;
    STFS(sp + 20, 0);
    BL(0x80896880u, fn_800C1560);
    LFS(1, R(31) + 88);
    R(3) = R(30) + 1268;
    LFS(0, R(31) + 56);
    R(4) = sp + 8;
    STFS(sp + 8, 1);
    R(5) = 2;
    STFS(sp + 12, 0);
    BL(0x808968A0u, fn_800C1560);
    R(5) = 0;
    R(0) = -1;
    gm_set_u8(R(30) + 1516, (uint8_t)R(5));
    R(3) = R(30) + 916;
    gm_set_u8(R(30) + 1518, (uint8_t)R(5));
    R(4) = RLL_SID_FALL;
    gm_set_u8(R(30) + 1519, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808968D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808968D8u, hle_fn_2_128D50);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80896900: daRemoLineLift_c::execute (vtable 0x80978C58 + 0x20) */
static void rll_execute(GM_CTX) {
    I2_FN(0x80896900u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8089691Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(31) + 1516);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 1008);
        R(3) = R(31) + 1008;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8089694Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80896954u, hle_fn_2_128FB0);
    gm_set_u8(R(31) + 1522, (uint8_t)R(3));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089696Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80896974u, hle_fn_2_128D50);
    R(0) = gm_u8(R(31) + 1517);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 1008;
        R(5) = sp + 24;
        R(4) = 1;
        BL(0x80896990u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = sp + 24;
        R(4) = sp + 8;
        BL(0x8089699Cu, hle_fn_8016F130);
        R(4) = 0x80940000u;
        LFS(0, F_5500);
        R(3) = RLL_DATA_8C48;
        STFS(sp + 16, 0);
        R(5) = sp + 8;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x808969C4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(0) = 0;
        gm_set_u8(R(31) + 1517, (uint8_t)R(0));
    }
    R(12) = gm_u32(R(31) + 1172);
    R(3) = R(31) + 1172;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808969E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80896A00: daRemoLineLift_c::draw (vtable 0x80978C58 + 0x2C) */
static void rll_draw(GM_CTX) {
    I2_FN(0x80896A00u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80896A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80896A30: daRemoLineLift_c::doDelete (vtable 0x80978C58 + 0x14) */
static void rll_doDelete(GM_CTX) {
    I2_FN(0x80896A30u);
    R(3) = R(3) + 1172;
    BL(0x80896A44u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80896A60: daRemoLineLift_c::initializeState_Fall (its StateID's, sinit) */
static void rll_initializeState_Fall(GM_CTX) {
    R(3) = R(3) + 1268;
    fn_800C1580(ctx, base); return;
}

/* 0x80896A70: daRemoLineLift_c::finalizeState_Fall (its StateID's, sinit) */
static void rll_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x80896A80: daRemoLineLift_c::executeState_Fall (its StateID's, sinit) */
static void rll_executeState_Fall(GM_CTX) {
    I2_FN(0x80896A80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1268;
    BL(0x80896A9Cu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1268;
    BL(0x80896AA8u, fn_800C12B0);
    LFS(0, sp + 8);
    R(3) = R(31) + 1376;
    STFS(R(31) + AC_POS_X, 0);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS_Y, 0);
    R(12) = gm_u32(R(31) + 1376);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80896ACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358E50;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80896AE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RLL_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80896B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80896B20: daRemoLineLift_c::initializeState_ChangePlayer (its StateID's, sinit) */
static void rll_initializeState_ChangePlayer(GM_CTX) {
    I2_FN(0x80896B20u);
    gptr sp = gm_frame_sp;
    NV_R(31, RLL_RO_A990);
    NV_R(29, R(3));
    NV_R(30, gm_u8(R(3) + 1518));
    NV_R(30, (int8_t)R(30));
    CR0(ctx, R(30));
    int skip_11 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 1519);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            skip_11 = 1;
        }
        if (!skip_11) {
            R(4) = gm_u32(R(31) + 28);
            R(3) = R(3) + 1004;
            BL(0x80896B68u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(29) + 1072;
            R(4) = R(29) + 1008;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x80896B80u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 56);
            R(3) = R(29) + 1008;
            R(4) = R(29) + 1072;
            BL(0x80896B90u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, R(31) + 60);
            R(3) = R(29) + 1072;
            BL(0x80896B9Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(0) = 1;
            gm_set_u8(R(29) + 1516, (uint8_t)R(0));
            gm_set_u8(R(29) + 1517, (uint8_t)R(0));
            skip_11 = 1;
        }
    }
    if (!skip_11) {
        R(4) = gm_u32(R(31) + 28);
        R(3) = R(3) + 1004;
        BL(0x80896BB8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 1072;
        R(4) = R(29) + 1008;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x80896BD0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 56);
        R(3) = R(29) + 1008;
        R(4) = R(29) + 1072;
        BL(0x80896BE0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 60);
        R(3) = R(29) + 1072;
        BL(0x80896BECu, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(0) = 0;
        gm_set_u8(R(29) + 1516, (uint8_t)R(0));
    }
    R(3) = R(30) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1128;
    { uint32_t ea_ = (R(31) + 96); FU(1) = ld64(base, ea_); }
    R(4) = 0;
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80896C1Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = 16;
    gm_set_u8(R(29) + 1521, (uint8_t)R(0));
}

/* 0x80896C40: daRemoLineLift_c::finalizeState_ChangePlayer (its StateID's, sinit) */
static void rll_finalizeState_ChangePlayer(GM_CTX) {
    return;
}

/* 0x80896C50: daRemoLineLift_c::executeState_ChangePlayer (its StateID's, sinit) */
static void rll_executeState_ChangePlayer(GM_CTX) {
    I2_FN(0x80896C50u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80896C6Cu, hle_fn_2_128E30);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u8(R(31) + 1521);
        R(0) = R(3) - 1;
        gm_set_u8(R(31) + 1521, (uint8_t)R(0));
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RLL_SID_WAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80896CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80896CC0: daRemoLineLift_c::initializeState_Wait (its StateID's, sinit) */
static void rll_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80896CD0: daRemoLineLift_c::finalizeState_Wait (its StateID's, sinit) */
static void rll_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80896CE0: daRemoLineLift_c::executeState_Wait (its StateID's, sinit) */
static void rll_executeState_Wait(GM_CTX) {
    I2_FN(0x80896CE0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80896CFCu, hle_fn_2_128E30);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(sp + 8);
        if (CMPU(R(0), 0x4u) < 0) {
            R(3) = 0x80430000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(3) - 24752);
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 4);
            BL(0x80896D28u, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
            R(0) = rotl32(R(3), 16) & 0xFFFFu;
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), 8192) >= 0) {
                R(0) = gm_u8(R(31) + 1520);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(sp + 8);
                    R(5) = 0x80430000u;
                    R(5) = gm_u32(R(5) - 25280);
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(6) = 1;
                    R(3) = R(0) - R(3);
                    R(4) = RLL_SID_MOVE;
                    R(5) = R(5) + R(3);
                    R(0) = 0;
                    gm_set_u8(R(5) + 1, (uint8_t)R(6));
                    R(3) = R(31) + 916;
                    gm_set_u8(R(31) + 840, (uint8_t)R(0));
                    R(12) = gm_u32(R(31) + 916);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80896D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                if (CMPS(R(0), -8192) <= 0) {
                    R(0) = gm_u8(R(31) + 1520);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(sp + 8);
                        R(5) = 0x80430000u;
                        R(5) = gm_u32(R(5) - 25280);
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(6) = 1;
                        R(0) = R(0) - R(3);
                        R(3) = R(31) + 916;
                        R(5) = R(5) + R(0);
                        R(4) = RLL_SID_MOVE;
                        gm_set_u8(R(5) + 1, (uint8_t)R(6));
                        gm_set_u8(R(31) + 840, (uint8_t)R(6));
                        R(12) = gm_u32(R(31) + 916);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80896DE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x80896E00: daRemoLineLift_c::initializeState_Move (its StateID's, sinit) */
static void rll_initializeState_Move(GM_CTX) {
    I2_FN(0x80896E00u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(5) = RLL_RO_A9F8;
    LFS(0, F_0_A9C8);
    R(0) = 0;
    NV_R(30, R(3));
    R(6) = gm_u8(R(3) + 840);
    STFS(R(3) + 1508, 0);
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    LFS(1, R(5) + R(6));
    STFS(R(3) + 1504, 1);
    STFS(R(3) + 1512, 0);
    gm_set_u8(R(3) + 1520, (uint8_t)R(0));
    BL(0x80896E4Cu, hle_fn_2_128DB0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(30) + AC_POS_X;
        BL(0x80896E68u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 684;
        R(6) = 0;
        BL(0x80896E7Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x80896EA0: daRemoLineLift_c::finalizeState_Move (its StateID's, sinit) */
static void rll_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80896EB0: daRemoLineLift_c::executeState_Move (its StateID's, sinit) */
static void rll_executeState_Move(GM_CTX) {
    I2_FN(0x80896EB0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, RLL_RO_A990);
    NV_R(28, R(3));
    BL(0x80896EE0u, hle_fn_2_128E30);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    LFS(2, R(28) + 1508);
    LFS(1, R(28) + 1504);
    LFS(0, R(31) + 64);
    FS(2, F(2) + F(1));
    LFS(1, R(28) + 1512);
    if (wm_fge(GM_PASS, 2, 0)) {
        FU(2) = FU(0);
    } else {
        LFS(0, R(31) + 112);
        if (wm_fle(GM_PASS, 2, 0)) {
            FU(2) = FU(0);
        }
    }
    FS(1, F(1) + F(2));
    LFS(0, R(31) + 116);
    STFS(R(28) + 1508, 2);
    if (wm_fge(GM_PASS, 1, 0)) {
        FU(1) = FU(0);
    } else {
        LFS(0, R(31) + 120);
        if (wm_fle(GM_PASS, 1, 0)) {
            FU(1) = FU(0);
        }
    }
    STFS(R(28) + 1512, 1);
    R(3) = R(28) + 1268;
    BL(0x80896F64u, fn_800C1510);
    R(3) = R(28) + 1268;
    BL(0x80896F6Cu, fn_800C1230);
    R(3) = sp + 24;
    R(4) = R(28) + 1268;
    BL(0x80896F78u, fn_800C12B0);
    LFS(0, sp + 24);
    STFS(R(28) + AC_POS_X, 0);
    R(0) = gm_u8(R(28) + 1374);
    LFS(0, sp + 28);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(28) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 840);
        R(3) = 1;
        R(4) = 0;
        gm_set_u8(R(28) + 1374, (uint8_t)R(4));
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        NV_R(30, gm_u8(R(28) + 1522));
        gm_set_u8(R(28) + 1520, (uint8_t)R(0));
        NV_R(29, 0);
        NV_R(31, 0x80430000u);
        for (;;) {
            R(0) = R(30) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) - 24568);
                R(4) = (int8_t)R(29);
                R(5) = 7;
                R(6) = 0;
                R(7) = 0;
                BL(0x80896FD8u, shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib_800D8BB0);
            }
            NV_R(29, R(29) + 1);
            NV_R(30, rotl32(R(30), 31) & 0x7FFFFFFFu);
            if (CMPS(R(29), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = R(28);
        BL(0x80896FF0u, hle_fn_2_128DB0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = R(28) + AC_POS_X;
            BL(0x8089700Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 685;
            R(6) = 0;
            BL(0x80897020u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RLL_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8089703Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80897060: daRemoLineLift_c::dtor (vtable 0x80978C58 + 0x48) */
static void rll_dtor(GM_CTX) {
    I2_FN(0x80897060u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x4F4u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x808970BCu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x808970D8u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x808970F0u, __destroy_arr_802DCA98);
    }
    { uint32_t a_ = R(28); R(3) = a_ + 0x494u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80897100u, __dt__13BasicColliderFv_800DAE00);
    }
    R(3) = R(28) + 1128;
    R(4) = -1;
    BL(0x8089710Cu, hle___dt__Q23m3d11anmTexPat_cFv);
    { uint32_t a_ = R(28); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8089711Cu, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(28) + 1008;
    R(4) = -1;
    BL(0x80897128u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 976;
    R(4) = -1;
    BL(0x80897134u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x80897140u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80897150u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80897180: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rll_sinit(GM_CTX) {
    I2_FN(0x80897180u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, RLL_PROFILE);
    R(3) = R(29) + 352;
    NV_R(27, gm_u32(R(29) + 352));
    R(6) = R(29) + 364;
    R(5) = R(29) + 376;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RLL_BSS_E670);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 496;
    R(10) = gm_u32(R(29) + 364);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 376);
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
    BL(0x80897204u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, RLL_DATA_8E68);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80890000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 29888;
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
    BL(0x8089726Cu, __register_global_object_8076D820);
    R(3) = R(29) + 388;
    R(6) = R(29) + 400;
    R(5) = R(29) + 412;
    NV_R(27, gm_u32(R(29) + 388));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 528;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 400);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 412);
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
    BL(0x808972CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 29888;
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
    BL(0x80897328u, __register_global_object_8076D820);
    R(3) = R(29) + 424;
    R(6) = R(29) + 436;
    R(5) = R(29) + 448;
    NV_R(27, gm_u32(R(29) + 424));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 568;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 436);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 448);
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
    BL(0x80897388u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 29888;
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
    BL(0x808973E4u, __register_global_object_8076D820);
    R(3) = R(29) + 460;
    R(6) = R(29) + 472;
    R(5) = R(29) + 484;
    NV_R(27, gm_u32(R(29) + 460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 472);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 484);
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
    BL(0x80897444u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 29888;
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
    BL(0x808974A0u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x80897640: the profile's build (REMO_SLIDE_DOOR): new daRemoSlideDoor_c, its constructor inlined (the vtable 0x80978ED8) */
static void rsd_build(GM_CTX) {
    I2_FN(0x80897640u);
    R(3) = 1080;
    BL(0x80897658u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80897668u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = RSD_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8089767Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8089768Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x808976B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void rsd_createModel_76b0(GM_CTX) {
    I2_FN(0x808976B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, RSD_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808976ECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x80897704u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 44;
    BL(0x80897714u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80897734u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x8089773Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x80897744u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80897760: daRemoSlideDoor_c::create (vtable 0x80978ED8 + 0x8) */
static void rsd_create(GM_CTX) {
    I2_FN(0x80897760u);
    gptr sp = gm_frame_sp;
    NV_R(31, RSD_RO_AA18);
    NV_R(30, R(3));
    BL(0x80897784u, hle_fn_2_129F00);
    LFS(9, R(30) + AC_POS_X);
    LFS(0, R(31) + 40);
    R(3) = R(30) + 916;
    LFS(8, R(31) + 24);
    R(4) = RSD_SID_OPENREADY;
    FS(4, F(0) + F(9));
    LFS(7, R(31) + 28);
    LFS(6, R(31) + 32);
    LFS(5, R(31) + 36);
    LFS(3, R(31) + 44);
    LFS(2, R(31) + 48);
    LFS(1, R(31) + 52);
    LFS(0, R(31) + 56);
    STFS(R(30) + AC_SCALE_Z, 8);
    STFS(R(30) + AC_SCALE_X, 7);
    STFS(R(30) + AC_SCALE_Y, 6);
    STFS(R(30) + AC_POS_Z, 5);
    STFS(R(30) + 1072, 9);
    STFS(R(30) + 1076, 4);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808977F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80897810: daRemoSlideDoor_c::execute (vtable 0x80978ED8 + 0x20) */
static void rsd_execute(GM_CTX) {
    I2_FN(0x80897810u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8089782Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80897850u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80897870: daRemoSlideDoor_c::draw (vtable 0x80978ED8 + 0x2C) */
static void rsd_draw(GM_CTX) {
    I2_FN(0x80897870u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    BL(0x80897898u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x808978A4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x808978B0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808978C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808978E0: daRemoSlideDoor_c::initializeState_OpenReady (its StateID's, sinit) */
static void rsd_initializeState_OpenReady(GM_CTX) {
    return;
}

/* 0x808978F0: daRemoSlideDoor_c::finalizeState_OpenReady (its StateID's, sinit) */
static void rsd_finalizeState_OpenReady(GM_CTX) {
    return;
}

/* 0x80897900: daRemoSlideDoor_c::executeState_OpenReady (its StateID's, sinit) */
static void rsd_executeState_OpenReady(GM_CTX) {
    I2_FN(0x80897900u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(DAPYMNG_C_MCTRLPLRNO);
    if (CMPU(R(0), 0x4u) < 0) {
        R(3) = 0x80430000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) - 24752);
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        BL(0x8089793Cu, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
        R(0) = rotl32(R(3), 16) & 0xFFFFu;
        R(0) = (int16_t)R(0);
        if (CMPS(R(0), 8192) >= 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RSD_SID_OPEN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80897968u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80897980: daRemoSlideDoor_c::initializeState_Open (its StateID's, sinit) */
static void rsd_initializeState_Open(GM_CTX) {
    return;
}

/* 0x80897990: daRemoSlideDoor_c::finalizeState_Open (its StateID's, sinit) */
static void rsd_finalizeState_Open(GM_CTX) {
    return;
}

/* 0x808979A0: daRemoSlideDoor_c::executeState_Open (its StateID's, sinit) */
static void rsd_executeState_Open(GM_CTX) {
    I2_FN(0x808979A0u);
    NV_R(31, RSD_RO_AA18);
    LFS(2, R(31) + 64);
    NV_R(30, R(3));
    FU(4) = FU(2);
    LFS(3, R(31) + 68);
    LFS(1, R(3) + 1076);
    R(3) = R(3) + AC_POS_X;
    BL(0x808979D8u, hle_fn_8015F140);
    LFS(0, R(31) + 60);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DAPYMNG_C_MCTRLPLRNO);
        if (CMPU(R(0), 0x4u) < 0) {
            R(3) = 0x80430000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(3) - 24752);
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 4);
            BL(0x80897A0Cu, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
            R(0) = rotl32(R(3), 16) & 0xFFFFu;
            R(0) = (int16_t)R(0);
            if (CMPS(R(0), 4096) <= 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = RSD_SID_CLOSE;
                ctx->ctr = R(12);
                { ctx->lr = 0x80897A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80897A50: daRemoSlideDoor_c::initializeState_Close (its StateID's, sinit) */
static void rsd_initializeState_Close(GM_CTX) {
    return;
}

/* 0x80897A60: daRemoSlideDoor_c::finalizeState_Close (its StateID's, sinit) */
static void rsd_finalizeState_Close(GM_CTX) {
    return;
}

/* 0x80897A70: daRemoSlideDoor_c::executeState_Close (its StateID's, sinit) */
static void rsd_executeState_Close(GM_CTX) {
    I2_FN(0x80897A70u);
    NV_R(31, RSD_RO_AA18);
    LFS(2, R(31) + 64);
    NV_R(30, R(3));
    FU(4) = FU(2);
    LFS(3, R(31) + 68);
    LFS(1, R(3) + 1072);
    R(3) = R(3) + AC_POS_X;
    BL(0x80897AA8u, hle_fn_8015F140);
    LFS(0, R(31) + 60);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RSD_SID_OPENREADY;
        ctx->ctr = R(12);
        { ctx->lr = 0x80897AD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80897AF0: daRemoSlideDoor_c::dtor (vtable 0x80978ED8 + 0x48) */
static void rsd_dtor(GM_CTX) {
    I2_FN(0x80897AF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x80897B20u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x80897B2Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80897B38u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80897B48u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80897B70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rsd_sinit(GM_CTX) {
    I2_FN(0x80897B70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, RSD_PROFILE);
    R(3) = R(29) + 280;
    NV_R(27, gm_u32(R(29) + 280));
    R(6) = R(29) + 292;
    R(5) = R(29) + 304;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RSD_BSS_E770);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 388;
    R(10) = gm_u32(R(29) + 292);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 304);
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
    BL(0x80897BF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, RSD_DATA_9094);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80890000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 32240;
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
    BL(0x80897C5Cu, __register_global_object_8076D820);
    R(3) = R(29) + 316;
    R(6) = R(29) + 328;
    R(5) = R(29) + 340;
    NV_R(27, gm_u32(R(29) + 316));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 432;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 328);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 340);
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
    BL(0x80897CBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 32240;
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
    BL(0x80897D18u, __register_global_object_8076D820);
    R(3) = R(29) + 352;
    R(6) = R(29) + 364;
    R(5) = R(29) + 376;
    NV_R(27, gm_u32(R(29) + 352));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 464;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 364);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 376);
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
    BL(0x80897D78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 32240;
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
    BL(0x80897DD4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80897F70: the profile's build (AC_REVERSEBLOCK): new daReverseblock_c, its constructor inlined (the vtable 0x809790D4) */
static void re_build(GM_CTX) {
    I2_FN(0x80897F70u);
    R(3) = 1448;
    BL(0x80897F88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80897F98u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = RE_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80897FACu, hle___ct__13ActivePhysicsFv);
        R(3) = R(31) + 1080;
        BL(0x80897FB4u, hle___ct__13ActivePhysicsFv);
        R(3) = R(31) + 1244;
        BL(0x80897FBCu, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(31);
}

/* 0x80897FE0: daReverseblock_c::create (vtable 0x809790D4 + 0x8) */
static void re_create(GM_CTX) {
    I2_FN(0x80897FE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, RE_RO_AA60);
    NV_R(30, R(3));
    LFS(31, R(31) + 88);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1408, R(0));
    if (CMPS(R(0), 1) == 0) {
        LFS(31, R(31) + 92);
    }
    R(4) = R(30);
    R(5) = R(31) + 16;
    R(3) = R(3) + 328;
    BL(0x80898034u, hle_ActivePhysics_InitWithStruct);
    F(0) = frsp(F(31));
    LFS(3, R(31) + 96);
    LFS(2, R(31) + 92);
    R(0) = 0;
    LFS(1, R(31) + 100);
    R(3) = R(30) + 328;
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(R(30) + 356, 0);
    STFS(R(30) + 360, 3);
    STFS(R(30) + 364, 2);
    STFS(R(30) + 368, 1);
    gm_set_u8(R(30) + 488, (uint8_t)R(0));
    BL(0x80898070u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 916;
    R(5) = R(31) + 16;
    BL(0x80898080u, hle_ActivePhysics_InitWithStruct);
    F(0) = frsp(F(31));
    LFS(3, R(31) + 96);
    LFS(2, R(31) + 92);
    R(0) = 1;
    LFS(1, R(31) + 100);
    R(3) = R(30) + 916;
    STFS(sp + 8, 31);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(R(30) + 944, 0);
    STFS(R(30) + 948, 3);
    STFS(R(30) + 952, 2);
    STFS(R(30) + 956, 1);
    gm_set_u8(R(30) + 1076, (uint8_t)R(0));
    BL(0x808980C0u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 1408);
    LFS(31, R(31) + 104);
    if (CMPS(R(0), 1) == 0) {
        LFS(31, R(31) + 108);
    }
    R(4) = R(30);
    R(3) = R(30) + 1080;
    R(5) = R(31) + 52;
    BL(0x808980E4u, hle_ActivePhysics_InitWithStruct);
    F(0) = frsp(F(31));
    LFS(3, R(31) + 96);
    LFS(2, R(31) + 108);
    R(0) = 0;
    LFS(1, R(31) + 112);
    R(3) = R(30) + 1080;
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(R(30) + 1108, 0);
    STFS(R(30) + 1112, 3);
    STFS(R(30) + 1116, 2);
    STFS(R(30) + 1120, 1);
    gm_set_u8(R(30) + 1240, (uint8_t)R(0));
    BL(0x80898120u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1244;
    R(5) = R(31) + 52;
    BL(0x80898130u, hle_ActivePhysics_InitWithStruct);
    F(0) = frsp(F(31));
    LFS(3, R(31) + 96);
    LFS(2, R(31) + 108);
    R(0) = 1;
    LFS(1, R(31) + 112);
    R(3) = R(30) + 1244;
    STFS(sp + 8, 31);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(R(30) + 1272, 0);
    STFS(R(30) + 1276, 3);
    STFS(R(30) + 1280, 2);
    STFS(R(30) + 1284, 1);
    gm_set_u8(R(30) + 1404, (uint8_t)R(0));
    BL(0x80898170u, hle_ActivePhysics_AddToList);
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x808981A0: daReverseblock_c::execute (vtable 0x809790D4 + 0x20) */
static void re_execute(GM_CTX) {
    I2_FN(0x808981A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x808981C8u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 50;
            BL(0x808981DCu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x808981F4u, hle_fn_2_12AC40);
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
    BL(0x80898208u, hle_fn_2_12AAE0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80898230: daReverseblock_c::draw (vtable 0x809790D4 + 0x2C) */
static void re_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80898240: daReverseblock_c::doDelete (vtable 0x809790D4 + 0x14) */
static void re_doDelete(GM_CTX) {
    I2_FN(0x80898240u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 916;
    BL(0x8089825Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1080;
    BL(0x80898264u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1244;
    BL(0x8089826Cu, hle_removeFromList__13ActivePhysicsFv);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80898290: not read further (by use): no calls */
static void re_98290(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1412, R(0));
    gm_set_u32(R(3) + 1416, R(0));
    gm_set_u32(R(3) + 1420, R(0));
    gm_set_u32(R(3) + 1424, R(0));
    gm_set_u32(R(3) + 1428, R(0));
    gm_set_u32(R(3) + 1432, R(0));
    gm_set_u32(R(3) + 1436, R(0));
    gm_set_u32(R(3) + 1440, R(0));
}

/* 0x808982C0: not read further (by use): calls fn_80056BD0; fields + 4 */
static void re_982c0(GM_CTX) {
    I2_FN(0x808982C0u);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(31);
        BL(0x808982F0u, hle_fn_80056BD0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            NV_R(31, 1);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80898310u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(3) = R(30) + R(0);
            gm_set_u32(R(3) + 1412, R(31));
        }
    }
}

/* 0x80898340: not read further (by use): calls fn_80056BD0; fields + 4 */
static void re_98340(GM_CTX) {
    I2_FN(0x80898340u);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(31);
        BL(0x80898370u, hle_fn_80056BD0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            NV_R(31, 1);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80898390u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(3) = R(30) + R(0);
            gm_set_u32(R(3) + 1416, R(31));
        } else {
            R(3) = R(31);
            NV_R(31, 1);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x808983C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(3) = R(30) + R(0);
            gm_set_u32(R(3) + 1412, R(31));
        }
    }
}

/* 0x808983F0: not read further (by use): no calls */
static void re_983f0(GM_CTX) {
    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    R(5) = 0;
    R(3) = R(3) + R(0);
    R(6) = 0;
    R(0) = gm_u32(R(3) + 1416);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(4) + 911);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(5), 0) == 0) return;
            gm_set_u8(R(4) + 911, (uint8_t)R(6));
            return;
        }
        R(5) = 1;
        R(6) = 1;
        if (CMPS(R(5), 0) == 0) return;
        gm_set_u8(R(4) + 911, (uint8_t)R(6));
        return;
    }
    R(0) = gm_u32(R(3) + 1412);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(4) + 911);
        if (CMPU(R(0), 0x1u) == 0) {
            R(5) = 1;
            R(6) = 0;
        }
    }
    if (CMPS(R(5), 0) == 0) return;
    gm_set_u8(R(4) + 911, (uint8_t)R(6));
}

/* 0x80898460: daReverseblock_c::dtor (vtable 0x809790D4 + 0x48) */
static void re_dtor(GM_CTX) {
    I2_FN(0x80898460u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1244;
        BL(0x80898490u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 1080;
        R(4) = -1;
        BL(0x8089849Cu, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x808984A8u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808984B4u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808984C4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808984E0: the profile's build (RIVER_BARREL): new daRiverBarrel_c, its constructor inlined (the vtable 0x809791B8) */
static void rb_build(GM_CTX) {
    I2_FN(0x808984E0u);
    R(3) = 976;
    BL(0x808984F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80898508u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RB_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80898530: daRiverBarrel_c::dtor (vtable 0x809791B8 + 0x48) */
static void rb_dtor(GM_CTX) {
    I2_FN(0x80898530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80898560u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80898570u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80898590: the profile's build (RIVER_COIN): new daRiverCoin_c, its constructor inlined (the vtable 0x809792A8) */
static void rc_build(GM_CTX) {
    I2_FN(0x80898590u);
    R(3) = 976;
    BL(0x808985A8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808985B8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808985E0: daRiverCoin_c::dtor (vtable 0x809792A8 + 0x48) */
static void rc_dtor(GM_CTX) {
    I2_FN(0x808985E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80898610u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80898620u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80898640: the profile's build (RIVER_ITEM): new daRiverItem_c, its constructor inlined (the vtable 0x80979398) */
static void ri_build(GM_CTX) {
    I2_FN(0x80898640u);
    R(3) = 976;
    BL(0x80898658u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80898668u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RI_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80898690: daRiverItem_c::dtor (vtable 0x80979398 + 0x48) */
static void ri_dtor(GM_CTX) {
    I2_FN(0x80898690u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808986C0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808986D0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808986F0: the profile's build (RIVER_LIFT): new daRiverLift_c, its constructor inlined (the vtable 0x80979488) */
static void rl_build(GM_CTX) {
    I2_FN(0x808986F0u);
    R(3) = 976;
    BL(0x80898708u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80898718u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80898740: daRiverLift_c::dtor (vtable 0x80979488 + 0x48) */
static void rl_dtor(GM_CTX) {
    I2_FN(0x80898740u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80898770u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80898780u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808987A0: the profile's build (RIVER_MGR): new daRiverMgr_c, its constructor inlined (the vtable 0x80979578) */
static void rm_build(GM_CTX) {
    I2_FN(0x808987A0u);
    R(3) = 976;
    BL(0x808987B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808987C8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RM_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808987F0: daRiverMgr_c::create (vtable 0x80979578 + 0x8) */
static void rm_create(GM_CTX) {
    I2_FN(0x808987F0u);
    BL(0x80898800u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80898820: daRiverMgr_c::execute (vtable 0x80979578 + 0x20) */
static void rm_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80898830: daRiverMgr_c::draw (vtable 0x80979578 + 0x2C) */
static void rm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80898840: daRiverMgr_c::deleteReady (vtable 0x80979578 + 0x38) */
static void rm_deleteReady(GM_CTX) {
    return;
}

/* 0x80898850: daRiverMgr_c::doDelete (vtable 0x80979578 + 0x14) */
static void rm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80898860: daRiverMgr_c::dtor (vtable 0x80979578 + 0x48) */
static void rm_dtor(GM_CTX) {
    I2_FN(0x80898860u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8089888Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8089889Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808988C0: the profile's build (RIVER_PAIPO): new daRiverPaipo_c, its constructor inlined (the vtable 0x80979668) */
static void rp_build(GM_CTX) {
    I2_FN(0x808988C0u);
    R(3) = 976;
    BL(0x808988D8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808988E8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80898910: daRiverPaipo_c::dtor (vtable 0x80979668 + 0x48) */
static void rp_dtor(GM_CTX) {
    I2_FN(0x80898910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80898940u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80898950u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80898970: the profile's build (RIVER_PAKKUN): new daRiverPakkun_c, its constructor inlined (the vtable 0x80979758) */
static void rip_build(GM_CTX) {
    I2_FN(0x80898970u);
    R(3) = 976;
    BL(0x80898988u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80898998u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RIP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808989C0: daRiverPakkun_c::dtor (vtable 0x80979758 + 0x48) */
static void rip_dtor(GM_CTX) {
    I2_FN(0x808989C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808989F0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80898A00u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80898A20: the profile's build (RIVER_PUKU): new daRiverPuku_c, its constructor inlined (the vtable 0x80979848) */
static void rivp_build(GM_CTX) {
    I2_FN(0x80898A20u);
    R(3) = 976;
    BL(0x80898A38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80898A48u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RIVP_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80898A70: daRiverPuku_c::dtor (vtable 0x80979848 + 0x48) */
static void rivp_dtor(GM_CTX) {
    I2_FN(0x80898A70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80898AA0u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80898AB0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80898AD0: the profile's build (RIVER_STARCOIN): new daRiverStarcoin_c, its constructor inlined (the vtable 0x80979938) */
static void rs_build(GM_CTX) {
    I2_FN(0x80898AD0u);
    R(3) = 976;
    BL(0x80898AE8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80898AF8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RS_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80898B20: daRiverStarcoin_c::dtor (vtable 0x80979938 + 0x48) */
static void rs_dtor(GM_CTX) {
    I2_FN(0x80898B20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80898B50u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80898B60u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80898B80: the profile's build (ROT_BARNAR): new daRotBarnar_c, its constructor inlined (the vtable 0x80979AC0) */
static void ro_build(GM_CTX) {
    I2_FN(0x80898B80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 5576;
    BL(0x80898B9Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80898BACu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = RO_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x80898BC0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x80898BD0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1072;
        BL(0x80898BD8u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1136, R(30));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1140, R(3));
        R(3) = R(29) + 1152;
        gm_set_u32(R(29) + 1144, R(30));
        gm_set_u32(R(29) + 1148, R(30));
        BL(0x80898BF8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1140, R(3));
        R(4) = ACTIVEPHYSICS___CT;
        gm_set_u32(R(29) + 1180, R(30));
        R(3) = R(29) + 1236;
        R(5) = ACTIVEPHYSICS___DT;
        R(6) = 164;
        R(7) = 20;
        BL(0x80898C28u, __construct_array_802DC9A0);
        R(3) = R(29) + 4516;
        BL(0x80898C30u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(29) + 4744;
        BL(0x80898C38u, hle___ct__9dBg_ctr_cFv);
        NV_R(27, R(29) + 4980);
        R(3) = RO_MEMBER_VT_9BA0;
        gm_set_u32(R(29) + 4972, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 4976, R(29));
        BL(0x80898C54u, hle___ct__Q23EGG6EffectFv);
        NV_R(28, R(29) + 5276);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80898C84u, hle___ct__Q23EGG6EffectFv);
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

/* 0x80898CC0: a member (vtable 0x80979BA0)'s destructor (this, flags; vtable 0x80979BA0) (by use) */
static void ro_mvt9BA0_dtor(GM_CTX) {
    I2_FN(0x80898CC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80898CE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80898D00: daRotBarnar_c::create (vtable 0x80979AC0 + 0x8) */
static void ro_create(GM_CTX) {
    I2_FN(0x80898D00u);
    gptr sp = gm_frame_sp;
    NV_R(31, RO_RO_AAD8);
    NV_R(30, R(3));
    BL(0x80898D24u, hle_fn_2_12B7B0);
    R(3) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0x43300000u;
    LFS(4, R(31) + 36);
    R(5) = 0;
    R(3) = R(3) & 0x7u;
    R(4) = 1;
    R(3) = R(3) + 4;
    gm_set_u32(sp + 12, R(3));
    { uint32_t ea_ = (R(31) + 72); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(0));
    LFS(1, R(31) + 40);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    LFS(0, R(31) + 44);
    FS(2, F(2) - F(3));
    st16(base, (R(30) + 1184), R(5));
    gm_set_u8(R(30) + 840, (uint8_t)R(4));
    FS(1, F(1) * F(2));
    STFS(R(30) + AC_SCALE_X, 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    if (CR_BIT(ctx, 1)) {
        FU(1) = FU(0);
    }
    LFS(0, R(31) + 48);
    R(0) = gm_u32(R(30) + FB_PARAM);
    FS(1, F(1) * F(0));
    LFS(2, R(31) + 36);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    LFS(0, R(31) + 52);
    STFS(R(30) + 1216, 2);
    STFS(R(30) + 1220, 1);
    STFS(R(30) + 1224, 2);
    STFS(R(30) + AC_POS_Z, 0);
    gm_set_u32(R(30) + 1232, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(4, R(31) + 56);
        R(0) = -32768;
        LFS(3, R(31) + 60);
        R(4) = R(30);
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
        R(3) = R(30) + 4516;
        LFS(1, R(31) + 64);
        R(5) = 0;
        STFS(R(30) + 208, 4);
        R(6) = 0;
        LFS(2, R(31) + 40);
        R(7) = 0;
        STFS(R(30) + 212, 3);
        R(8) = 1;
        R(9) = 0;
        R(10) = 0;
        STFS(R(30) + 216, 4);
        BL(0x80898DF8u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
        LFS(1, R(31) + 64);
        R(4) = R(30);
        LFS(2, R(31) + 60);
        R(3) = R(30) + 4744;
        FU(4) = FU(1);
        R(5) = 0;
        FU(3) = FU(2);
        R(6) = 0;
        R(7) = 0;
        R(8) = 1;
        R(9) = 0;
        R(10) = 0;
        BL(0x80898E2Cu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    } else {
        LFS(4, R(31) + 56);
        R(0) = 0;
        LFS(3, R(31) + 60);
        R(4) = R(30);
        st16(base, (R(30) + AC_ANGLE_Z), R(0));
        R(3) = R(30) + 4516;
        LFS(1, R(31) + 64);
        R(5) = 0;
        STFS(R(30) + 208, 4);
        R(6) = 0;
        LFS(2, R(31) + 40);
        R(7) = 0;
        STFS(R(30) + 212, 3);
        R(8) = 1;
        R(9) = 0;
        R(10) = 0;
        STFS(R(30) + 216, 4);
        BL(0x80898E78u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
        LFS(3, R(31) + 60);
        R(4) = R(30);
        LFS(1, R(31) + 64);
        R(3) = R(30) + 4744;
        FU(4) = FU(3);
        LFS(2, R(31) + 68);
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        R(8) = 1;
        R(9) = 0;
        R(10) = 0;
        BL(0x80898EACu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    }
    R(3) = R(30);
    BL(0x80898EB4u, hle_fn_2_12BE40);
    R(3) = R(30) + 4516;
    BL(0x80898EBCu, hle_entry__9dBg_ctr_cFv);
    R(3) = R(30) + 4744;
    R(4) = R(30) + 1184;
    BL(0x80898EC8u, hle_setPtrToRotation__7PhysicsFPs);
    R(3) = R(30) + 4744;
    BL(0x80898ED0u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(30) + 1008;
    R(4) = FN_RO_995D0;
    R(6) = FN_RO_995C0;
    R(5) = FN_RO_995E0;
    gm_set_u32(R(30) + 4820, R(4));
    R(4) = R(30) + 4972;
    gm_set_u32(R(30) + 4824, R(6));
    gm_set_u32(R(30) + 4828, R(5));
    BL(0x80898F00u, hle_fn_8016A000);
    R(3) = R(30) + 1140;
    R(4) = 0;
    R(5) = 0;
    BL(0x80898F10u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) + 36);
    R(3) = R(30) + 1072;
    R(4) = R(30) + 1140;
    BL(0x80898F20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = RO_SID_MOVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x80898F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80898F60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1136 (by use) */
static void ro_createModel_8f60(GM_CTX) {
    I2_FN(0x80898F60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, RO_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80898FA0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 40;
    R(3) = R(3) + 4;
    BL(0x80898FB8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 40;
    BL(0x80898FC8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 20;
    R(5) = R(29) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80898FE8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x80898FF0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 56;
    BL(0x80898FFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80899020u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1072;
    BL(0x80899028u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 56;
    BL(0x80899034u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1136, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1140;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x8089905Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1136);
    R(3) = R(29) + 1140;
    gm_set_u32(sp + 24, R(0));
    R(4) = R(29) + 1072;
    R(5) = sp + 24;
    R(6) = 0;
    R(7) = 0;
    BL(0x8089907Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(29) + 976;
    BL(0x80899084u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808990A0: daRotBarnar_c::execute (vtable 0x80979AC0 + 0x20) */
static void ro_execute(GM_CTX) {
    I2_FN(0x808990A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808990D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1140);
    R(3) = R(29) + 1140;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808990E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x808990ECu, hle_fn_2_12BEE0);
    R(3) = R(29) + 4516;
    BL(0x808990F4u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(29);
    BL(0x808990FCu, hle_fn_2_12C0D0);
    R(3) = R(29) + 4744;
    BL(0x80899104u, hle_calc__9dBg_ctr_cFv);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = R(29) + AC_POS_X;
    BL(0x8089911Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 761;
    R(7) = 0;
    BL(0x80899134u, fn_80199390);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80899140u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80899160: daRotBarnar_c::postExecute (vtable 0x80979AC0 + 0x28) */
static void ro_postExecute(GM_CTX) {
    I2_FN(0x80899160u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(3) + 1236);
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(28) + 1228);
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(31);
            BL(0x808991A0u, hle_clear__13ActivePhysicsFv);
            NV_R(31, R(31) + 164);
            NV_R(30, R(30) + 1);
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x808991C0u, hle_afterExecute__13dStageActor_cFi);
}

/* 0x808991E0: daRotBarnar_c::draw (vtable 0x80979AC0 + 0x2C) */
static void ro_draw(GM_CTX) {
    I2_FN(0x808991E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1008);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x80899208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1072);
    R(3) = R(31) + 1072;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089921Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80899240: daRotBarnar_c::deleteReady (vtable 0x80979AC0 + 0x38) */
static void ro_deleteReady(GM_CTX) {
    return;
}

/* 0x80899250: daRotBarnar_c::doDelete (vtable 0x80979AC0 + 0x14) */
static void ro_doDelete(GM_CTX) {
    I2_FN(0x80899250u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1236);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + 1228);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80899280u, hle_removeFromList__13ActivePhysicsFv);
        NV_R(31, R(31) + 164);
        NV_R(30, R(30) + 1);
    }
    R(3) = R(29) + 4516;
    BL(0x8089929Cu, hle_release__9dBg_ctr_cFv);
    R(3) = R(29) + 4744;
    BL(0x808992A4u, hle_release__9dBg_ctr_cFv);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808992D0: not read further (by use): calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, PSMTXConcat_801C0540, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1184, + 1192 */
static void ro_992d0(GM_CTX) {
    I2_FN(0x808992D0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 40;
    NV_R(31, RO_RO_AAD8);
    NV_R(29, R(3));
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 48, 0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(sp + 52, 0);
    LFS(0, R(3) + AC_POS_Z);
    STFS(sp + 56, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 40, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 42, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 48;
    st16(base, sp + 44, R(0));
    BL(0x8089933Cu, hle_fn_80064AF0);
    LFS(3, sp + 56);
    R(3) = sp + 160;
    LFS(2, sp + 52);
    LFS(1, sp + 48);
    BL(0x80899350u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 42);
    R(3) = sp + 160;
    st16(base, sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80899364u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 40);
    R(3) = sp + 160;
    st16(base, sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80899378u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(31) + 56);
    R(3) = sp + 112;
    LFS(2, R(31) + 60);
    FU(3) = FU(1);
    BL(0x8089938Cu, PSMTXTrans_801C0BD0);
    R(3) = sp + 160;
    R(4) = sp + 112;
    R(5) = R(3);
    BL(0x8089939Cu, PSMTXConcat_801C0540);
    R(0) = ld16(base, sp + 44);
    R(3) = sp + 160;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808993B0u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(31) + 56);
    R(3) = sp + 64;
    LFS(2, R(31) + 64);
    FU(3) = FU(1);
    BL(0x808993C4u, PSMTXTrans_801C0BD0);
    R(3) = sp + 160;
    R(4) = sp + 64;
    R(5) = R(3);
    BL(0x808993D4u, PSMTXConcat_801C0540);
    R(3) = R(29) + 1008;
    R(4) = sp + 160;
    BL(0x808993E0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1008;
    R(4) = R(29) + AC_SCALE_X;
    BL(0x808993ECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1008;
    R(4) = 0;
    BL(0x808993F8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(29);
    BL(0x80899400u, hle_fn_2_12C060);
    R(0) = gm_u32(R(29) + 1232);
    LFS(1, R(31) + 56);
    LFS(0, R(31) + 80);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (int16_t)ld16(base, (R(29) + 1184));
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        NV_R(30, (int16_t)R(0));
    } else {
        NV_R(30, (int16_t)ld16(base, (R(29) + 1184)));
    }
    st16(base, sp + 10, R(30));
    R(3) = sp + 10;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 84);
    FS(1, F(0) * F(1));
    BL(0x8089944Cu, hle_CosFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 84);
    FS(1, F(0) * F(1));
    BL(0x80899468u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, sp + 32);
    R(3) = sp + 48;
    LFS(4, sp + 36);
    R(4) = 0;
    FS(5, F(2) * F(31));
    LFS(0, R(29) + 1192);
    FS(3, F(4) * F(1));
    R(5) = 1;
    FS(2, F(2) * F(1));
    FS(1, F(4) * F(31));
    FS(3, F(5) - F(3));
    FS(1, F(2) + F(1));
    FS(0, F(0) + F(3));
    STFS(sp + 48, 0);
    LFS(0, R(29) + 1196);
    FS(0, F(0) + F(1));
    STFS(sp + 52, 0);
    LFS(0, R(29) + 1200);
    STFS(sp + 56, 0);
    BL(0x808994B8u, hle_fn_80064AF0);
    LFS(3, sp + 56);
    R(3) = sp + 160;
    LFS(2, sp + 52);
    LFS(1, sp + 48);
    BL(0x808994CCu, PSMTXTrans_801C0BD0);
    st16(base, sp + 12, R(30));
    R(3) = sp + 160;
    R(4) = sp + 12;
    BL(0x808994DCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(29) + 1072;
    R(4) = sp + 160;
    BL(0x808994E8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1072;
    R(4) = R(29) + 1216;
    BL(0x808994F4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1072;
    R(4) = 0;
    BL(0x80899500u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(29);
    BL(0x80899508u, hle_fn_2_12BD80);
}

/* 0x80899530: not read further (by use): calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ro_99530(GM_CTX) {
    I2_FN(0x80899530u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1072;
    BL(0x80899554u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1204;
    BL(0x80899560u, hle_fn_8016F130);
}

/* 0x80899580: not read further (by use): no calls; fields + 4 */
static void ro_99580(GM_CTX) {
    R(4) = gm_u32(R(4) + 4);
    R(5) = R(3);
    R(3) = gm_u8(R(4) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) > 0) return;
    R(3) = R(4);
    R(4) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(3) + 96);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808995B8: (empty; no StateID or vtable here refers to it) (by use) */
static void ro_noop_995b8(GM_CTX) {
    return;
}

/* 0x808995C0: not read further (by use): no calls */
static void ro_995c0(GM_CTX) {
    R(3) = 0;
}

/* 0x808995D0: not read further (by use): no calls */
static void ro_995d0(GM_CTX) {
    R(3) = 0;
}

/* 0x808995E0: not read further (by use): no calls */
static void ro_995e0(GM_CTX) {
    R(3) = 0;
}

/* 0x808995F0: not read further (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList; fields + 4, + 1228 */
static void ro_995f0(GM_CTX) {
    I2_FN(0x808995F0u);
    R(4) = RO_RO_AB30;
    NV_R(31, 0x80940000u);
    NV_R(30, R(3) + 1236);
    NV_R(29, 0);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = rotl32(R(0), 2) & 0x1Cu;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 1228, R(0));
    for (;;) {
        R(0) = gm_u32(R(28) + 1228);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(28);
        R(5) = R(31) - 21800;
        BL(0x80899648u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(30);
        BL(0x80899650u, hle_ActivePhysics_AddToList);
        NV_R(30, R(30) + 164);
        NV_R(29, R(29) + 1);
    }
}

/* 0x80899690: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 4, + 172, + 176, + 1184, + 1192, + 1196, + 1228, + 1232 */
static void ro_99690(GM_CTX) {
    I2_FN(0x80899690u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, RO_RO_AAD8);
    LFS(1, R(30) + 56);
    R(0) = gm_u32(R(3) + 1232);
    LFS(0, R(30) + 148);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = (int16_t)ld16(base, (R(3) + 1184));
        R(4) = R(4) + 0x10000u;
        R(0) = R(4) - 32768;
        NV_R(29, (int16_t)R(0));
    } else {
        NV_R(29, (int16_t)ld16(base, (R(3) + 1184)));
    }
    R(5) = gm_u32(R(3) + 4);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(3) = R(30) + 120;
    R(4) = rotl32(R(5), 2) & 0x1Cu;
    R(0) = rotl32(R(5), 24) & 0x1u;
    CR0(ctx, R(0));
    R(0) = gm_u32(R(3) + R(4));
    { uint32_t ea_ = (R(30) + 160); FU(1) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 152);
        FS(31, F(31) + F(0));
    }
    st16(base, sp + 10, R(29));
    R(3) = sp + 10;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 84);
    FS(1, F(0) * F(1));
    BL(0x8089974Cu, hle_CosFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(29));
    R(3) = sp + 8;
    FU(30) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 84);
    FS(1, F(0) * F(1));
    BL(0x80899768u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = R(31);
    R(4) = 0;
    for (;;) {
        R(0) = gm_u32(R(31) + 1228);
        if (CMPS(R(4), R(0)) >= 0) break;
        GM_LOOP();
        LFS(8, sp + 20);
        R(4) = R(4) + 1;
        LFS(2, sp + 16);
        FS(0, F(8) * F(1));
        LFS(5, R(31) + 1192);
        FS(9, F(2) * F(30));
        LFS(4, R(31) + 1196);
        FS(7, F(2) * F(1));
        LFS(2, R(31) + AC_POS_X);
        FS(9, F(9) - F(0));
        LFS(3, R(31) + AC_POS_Y);
        FS(6, F(8) * F(30));
        FS(0, F(8) + F(31));
        FS(5, F(5) + F(9));
        FS(6, F(7) + F(6));
        STFS(sp + 20, 0);
        FS(0, F(5) - F(2));
        FS(4, F(4) + F(6));
        STFS(R(3) + 1264, 0);
        FS(0, F(4) - F(3));
        STFS(R(3) + 1268, 0);
        R(3) = R(3) + 164;
    }
}

/* 0x80899810: not read further (by use): calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void ro_99810(GM_CTX) {
    I2_FN(0x80899810u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x8089982Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = RO_DATA_9A68;
    BL(0x80899840u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1008;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x80899860u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 1192;
    BL(0x8089986Cu, hle_fn_8016F130);
}

/* 0x80899880: (empty; no StateID or vtable here refers to it) (by use) */
static void ro_noop_99880(GM_CTX) {
    return;
}

/* 0x80899890: not read further (by use): no calls; fields + 4, + 1184, + 1204, + 1208, + 1212, + 1232, + 5276 */
static void ro_99890(GM_CTX) {
    I2_FN(0x80899890u);
    gptr sp = gm_frame_sp;
    NV_R(31, RO_PROFILE);
    NV_R(30, R(3));
    LFS(0, R(3) + 1212);
    LFS(1, R(3) + 1208);
    LFS(2, R(3) + 1204);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(0) = gm_u32(R(3) + 1232);
    if (CMPS(R(0), 0) != 0) {
        R(4) = (int16_t)ld16(base, (R(3) + 1184));
        R(4) = R(4) + 0x10000u;
        R(0) = R(4) - 32768;
        R(4) = (int16_t)R(0);
    } else {
        R(4) = (int16_t)ld16(base, (R(3) + 1184));
    }
    R(0) = 0;
    st16(base, sp + 8, R(0));
    st16(base, sp + 10, R(0));
    st16(base, sp + 12, R(4));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0x7u;
    if (CMPU(R(0), 0x2u) < 0) {
        { uint32_t ea_ = R(3) + 4980; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 100;
        R(6) = sp + 16;
        R(7) = sp + 8;
        R(12) = gm_u32(R(12) + 160);
        R(5) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80899930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        { uint32_t ea_ = R(3) + 4980; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 124;
        R(6) = sp + 16;
        R(7) = sp + 8;
        R(12) = gm_u32(R(12) + 160);
        R(5) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80899958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 5276);
    R(3) = R(30) + 5276;
    R(4) = R(31) + 148;
    R(6) = sp + 16;
    R(12) = gm_u32(R(12) + 160);
    R(7) = sp + 8;
    R(5) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80899980u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808999A0: daRotBarnar_c::initializeState_Move (its StateID's, sinit) */
static void ro_initializeState_Move(GM_CTX) {
    return;
}

/* 0x808999B0: daRotBarnar_c::finalizeState_Move (its StateID's, sinit) */
static void ro_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808999C0: daRotBarnar_c::executeState_Move (its StateID's, sinit) */
static void ro_executeState_Move(GM_CTX) {
    I2_FN(0x808999C0u);
    R(5) = RO_RO_AB80;
    R(4) = RO_RO_AB84;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(7) = (int16_t)ld16(base, (R(3) + 1184));
    R(6) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (int16_t)ld16(base, (R(5) + R(6)));
    NV_R(30, (int16_t)ld16(base, (R(4) + R(6))));
    R(0) = R(7) + R(0);
    st16(base, (R(3) + 1184), R(0));
    R(3) = R(30);
    BL(0x80899A10u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (int16_t)ld16(base, (R(29) + 1184));
    BL(0x80899A1Cu, abs_802DE514);
    if (CMPS(R(3), R(31)) >= 0) {
        st16(base, (R(29) + 1184), R(30));
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(29) + 916);
        R(4) = RO_SID_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80899A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80899A60: daRotBarnar_c::initializeState_Wait (its StateID's, sinit) */
static void ro_initializeState_Wait(GM_CTX) {
    R(0) = 90;
    gm_set_u32(R(3) + 1188, R(0));
}

/* 0x80899A70: daRotBarnar_c::finalizeState_Wait (its StateID's, sinit) */
static void ro_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80899A80: daRotBarnar_c::executeState_Wait (its StateID's, sinit) */
static void ro_executeState_Wait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1188);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1188, R(0));
    if ((CR_BIT(ctx, 1))) return;
    R(0) = gm_u8(R(3) + 840);
    R(4) = RO_SID_MOVE;
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, (uint8_t)R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80899AB4: (empty; no StateID or vtable here refers to it) (by use) */
static void ro_noop_99ab4(GM_CTX) {
    return;
}

/* 0x80899AC0: a member's virtual (its vtable 0x80979BA0 + 0xC) (by use) */
static void ro_mvt9BA0_C(GM_CTX) {
    I2_FN(0x80899AC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80899AECu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = RO_DATA_9A68;
    BL(0x80899B10u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 1184));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 21640); FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80899B58u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80899B70u, hle_fn_80241AA0);
    }
}

/* 0x80899B90: daRotBarnar_c::finalUpdate (vtable 0x80979AC0 + 0x5C) */
static void ro_finalUpdate(GM_CTX) {
    I2_FN(0x80899B90u);
    NV_R(31, R(3));
    BL(0x80899BA8u, hle_fn_2_12BB20);
    R(3) = R(31);
    BL(0x80899BB0u, hle_fn_2_12C0E0);
}

/* 0x80899BD0: daRotBarnar_c::dtor (vtable 0x80979AC0 + 0x48) */
static void ro_dtor(GM_CTX) {
    I2_FN(0x80899BD0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x149Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80899C14u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80899C28u, hle___dt__Q23EGG6EffectFv);
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x1374u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80899C44u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80899C58u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + 4744;
    R(4) = -1;
    BL(0x80899C64u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(29) + 4516;
    R(4) = -1;
    BL(0x80899C70u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(29) + 1236;
    R(4) = ACTIVEPHYSICS___DT;
    R(5) = 164;
    R(6) = 20;
    BL(0x80899C88u, __destroy_arr_802DCA98);
    R(3) = R(29) + 1140;
    R(4) = -1;
    BL(0x80899C94u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1072;
    R(4) = -1;
    BL(0x80899CA0u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1008;
    R(4) = -1;
    BL(0x80899CACu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 976;
    R(4) = -1;
    BL(0x80899CB8u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80899CC4u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80899CD4u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80899D00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ro_sinit(GM_CTX) {
    I2_FN(0x80899D00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, RO_PROFILE);
    R(3) = R(29) + 440;
    NV_R(27, gm_u32(R(29) + 440));
    R(6) = R(29) + 452;
    R(5) = R(29) + 464;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RO_BSS_E830);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 512;
    R(10) = gm_u32(R(29) + 452);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 464);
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
    BL(0x80899D84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, RO_DATA_9C50);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x808A0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 24896;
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
    BL(0x80899DECu, __register_global_object_8076D820);
    R(3) = R(29) + 476;
    R(6) = R(29) + 488;
    R(5) = R(29) + 500;
    NV_R(27, gm_u32(R(29) + 476));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 540;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 488);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 500);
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
    BL(0x80899E4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 24896;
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
    BL(0x80899EA8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8089A040: the profile's build (LIFT_ROTATION_FULL_CHIKA): new daLiftRotationFullChika_c, its constructor inlined (the vtable 0x80979D10) */
static void lrfc_build(GM_CTX) {
    I2_FN(0x8089A040u);
    R(3) = 1392;
    BL(0x8089A05Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089A06Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = D_80309938;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(30) + 1004;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(6) = 228;
        R(7) = 1;
        BL(0x8089A098u, __construct_array_802DC9A0);
        R(3) = R(30) + 1232;
        R(6) = 16;
        R(4) = FN_LRFC_NOOP_9A130;
        R(5) = D_807D6330;
        R(7) = 1;
        BL(0x8089A0B8u, __construct_array_802DC9A0);
        R(3) = R(30) + 1248;
        R(4) = LRFC_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8089A0CCu, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1276, R(31));
        R(3) = R(30) + 1280;
        BL(0x8089A0DCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1344, R(3));
        R(3) = R(30) + 1356;
        gm_set_u32(R(30) + 1348, R(31));
        gm_set_u32(R(30) + 1352, R(31));
        BL(0x8089A0F8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1344, R(3));
        gm_set_u32(R(30) + 1384, R(31));
    }
    R(3) = R(30);
}

/* 0x8089A130: (empty; no StateID or vtable here refers to it) (by use) */
static void lrfc_noop_9a130(GM_CTX) {
    return;
}

/* 0x8089A140: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void lrfc_createModel_a140(GM_CTX) {
    I2_FN(0x8089A140u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(4));
    R(4) = -1;
    NV_R(29, R(3));
    R(3) = R(3) + 1248;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x8089A17Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = LRFC_DATA_9CDC;
    R(4) = R(31) - 25348;
    R(3) = R(3) + 4;
    BL(0x8089A19Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1276, R(3));
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = R(29) + 1276;
    R(4) = LRFC_RO_AB90;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8089A1B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1280;
    R(4) = sp + 16;
    R(5) = R(29) + 1248;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089A1DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1280;
    BL(0x8089A1E4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1276;
    R(4) = R(31) - 25348;
    BL(0x8089A1F0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1344;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1248;
    R(7) = 0;
    R(8) = 1;
    BL(0x8089A218u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1344;
    R(4) = R(29) + 1280;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x8089A234u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1280;
    LFS(1, F_1_AB9C);
    R(4) = R(29) + 1344;
    BL(0x8089A248u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1248;
    BL(0x8089A250u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8089A270: daLiftRotationFullChika_c::draw (vtable 0x80979D10 + 0x2C) */
static void lrfc_draw(GM_CTX) {
    I2_FN(0x8089A270u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8089A298u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8089A2ACu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1280;
    R(4) = R(31) + 124;
    BL(0x8089A2B8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1280;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8089A2C4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1280);
    R(3) = R(31) + 1280;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089A2D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8089A2F0: not read further (by use): calls lrfc_createModel_a140, fn_800620F0; fields + 4 */
static void lrfc_9a2f0(GM_CTX) {
    I2_FN(0x8089A2F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_M256);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    STFS(R(3) + AC_POS_Z, 0);
    NV_R(31, rotl32(R(0), 24) & 0x3u);
    if (CMPU(R(31), 0x3u) >= 0) {
        NV_R(31, 2);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8089A334u, hle_fn_2_12C990);
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(4) = LRFC_RO_ABA0;
    { uint32_t ea_ = R(4) + R(0); F(1) = ctx->ps1[1] = ldfs(base, ea_); R(4) = ea_; }
    R(3) = R(30);
    LFS(2, R(4) + 4);
    BL(0x8089A350u, fn_800620F0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8089A370: not read further (by use): no calls */
static void lrfc_9a370(GM_CTX) {
    { uint32_t ea_ = R(3) + 1344; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8089A380: daLiftRotationFullChika_c::dtor (vtable 0x80979D10 + 0x48) */
static void lrfc_dtor(GM_CTX) {
    I2_FN(0x8089A380u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1344;
    BL(0x8089A3B0u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(30) + 1280;
    R(4) = -1;
    BL(0x8089A3BCu, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1248;
    R(4) = -1;
    BL(0x8089A3C8u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1232;
        R(4) = D_807D6330;
        R(5) = 16;
        R(6) = 1;
        BL(0x8089A3E8u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1004;
        R(4) = DBG_CTR_C___DT;
        R(5) = 228;
        R(6) = 1;
        BL(0x8089A400u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8089A414u, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8089A424u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8089A440: the profile's build (LIFT_ROTATION_FULL_COLOR): new daLiftRotationFullColor_c, its constructor inlined (the vtable 0x80979E24) */
static void li_build(GM_CTX) {
    I2_FN(0x8089A440u);
    R(3) = 19000;
    BL(0x8089A45Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089A46Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = D_80309938;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(31) + 1004;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(6) = 228;
        R(7) = 1;
        BL(0x8089A498u, __construct_array_802DC9A0);
        R(3) = R(31) + 1232;
        R(6) = 16;
        R(4) = FN_LRFC_NOOP_9A130;
        R(5) = D_807D6330;
        R(7) = 1;
        BL(0x8089A4B8u, __construct_array_802DC9A0);
        NV_R(30, R(31) + 1248);
        R(3) = LI_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(30);
        BL(0x8089A4D0u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(30) + 28;
        R(6) = 8848;
        R(4) = D_80885210;
        R(5) = D_80885380;
        R(7) = 2;
        BL(0x8089A4F0u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x8089A510: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 180, + 260, + 18984, + 18992, + 18996 */
static void li_9a510(GM_CTX) {
    I2_FN(0x8089A510u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(29, R(3));
    LFS(30, R(3) + 18992);
    LFS(29, R(3) + 18996);
    NV_R(30, (int16_t)ld16(base, (R(3) + AC_ANGLE_Z)));
    st16(base, sp + 10, R(30));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x8089A56Cu, hle_CosFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 21568);
    FS(1, F(0) * F(1));
    BL(0x8089A588u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(6, F(30) * F(31));
    R(3) = 0x80940000u;
    FS(5, F(29) * F(1));
    LFS(7, F_0_ABC4);
    FS(4, F(30) * F(1));
    LFS(0, R(29) + AC_POS_Z);
    FS(3, F(29) * F(31));
    LFS(2, R(29) + AC_POS_X);
    FS(5, F(6) - F(5));
    LFS(1, R(29) + AC_POS_Y);
    FS(0, F(7) + F(0));
    st16(base, (R(29) + 18984), R(30));
    FS(2, F(5) + F(2));
    STFS(R(29) + 18980, 0);
    FS(3, F(4) + F(3));
    STFS(R(29) + 18972, 2);
    FS(1, F(3) + F(1));
    STFS(sp + 20, 0);
    STFS(R(29) + 18976, 1);
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[29].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 44));
    NV_R(30, gm_u32(sp + 40));
    NV_R(29, gm_u32(sp + 36));
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
}

/* 0x8089A610: daLiftRotationFullColor_c::draw (vtable 0x80979E24 + 0x2C) */
static void li_draw(GM_CTX) {
    I2_FN(0x8089A610u);
    R(3) = R(3) + 1248;
    BL(0x8089A624u, fn_800BFD80);
    R(3) = 1;
}

/* 0x8089A640: not read further (by use): calls fn_80068D70, fn_80068CE0, fn_800BFC60, fn_800620F0, li_9a510; fields + 4, + 911 */
static void li_9a640(GM_CTX) {
    I2_FN(0x8089A640u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    NV_R(31, LI_RO_ABC0);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 911);
    gm_set_u32(sp + 8, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(sp + 16, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x8089A68Cu, hle_fn_80068D70);
        STFS(R(28) + AC_POS_Z, 1);
    } else {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x8089A6A0u, hle_fn_80068CE0);
        STFS(R(28) + AC_POS_Z, 1);
    }
    R(4) = gm_u32(R(28) + FB_PARAM);
    R(3) = R(28) + 1248;
    { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
    R(6) = 0;
    R(0) = rotl32(R(4), 12) & 0x3u;
    gm_set_u32(sp + 12, R(0));
    NV_R(30, rotl32(R(4), 24) & 0xFu);
    NV_R(29, rotl32(R(4), 20) & 0xFu);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    R(4) = R(29) + 3;
    R(5) = R(30) + 3;
    R(7) = 2;
    FS(1, F(0) - F(1));
    BL(0x8089A6DCu, fn_800BFC60);
    R(4) = R(29) + 3;
    gm_set_u32(sp + 20, R(4));
    R(0) = R(30) + 3;
    { uint32_t ea_ = (R(31) + 24); FU(5) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(3) = R(28);
    gm_set_u32(sp + 12, R(0));
    FS(4, F(0) - F(5));
    LFS(1, R(31) + 8);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(4));
    FS(4, F(1) * F(4));
    LFS(2, R(31) + 12);
    FS(3, F(0) - F(5));
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(3, F(2) * F(3));
    LFS(2, R(31) + 16);
    FS(1, F(1) - F(5));
    STFS(R(28) + 18992, 4);
    FS(0, F(0) - F(5));
    STFS(R(28) + 18996, 3);
    FS(1, F(2) * F(1));
    FS(2, F(2) * F(0));
    BL(0x8089A744u, fn_800620F0);
    R(3) = R(28);
    BL(0x8089A74Cu, hle_fn_2_12CD60);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x8089A770: a tail call to fn_2_12CD60_8089A510 (no StateID or vtable here refers to it) (by use) */
static void li_thunk_9a770(GM_CTX) {
    hle_fn_2_12CD60(ctx, base); return;
}

/* 0x8089A780: daLiftRotationFullColor_c::dtor (vtable 0x80979E24 + 0x48) */
static void li_dtor(GM_CTX) {
    I2_FN(0x8089A780u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x4E0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 28;
        R(4) = D_80885380;
        R(5) = 8848;
        R(6) = 2;
        BL(0x8089A7C8u, __destroy_arr_802DCA98);
        R(3) = R(31);
        R(4) = -1;
        BL(0x8089A7D4u, __dt__16dHeapAllocator_cFv_80069060);
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29) + 1232;
        R(4) = D_807D6330;
        R(5) = 16;
        R(6) = 1;
        BL(0x8089A7F4u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1004;
        R(4) = DBG_CTR_C___DT;
        R(5) = 228;
        R(6) = 1;
        BL(0x8089A80Cu, __destroy_arr_802DCA98);
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x8089A820u, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8089A830u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8089A850: the profile's build (LIFT_ROTATION_FULL_KINOKO): new daLiftRotationFullKinoko_c, its constructor inlined (the vtable 0x80979F78) */
static void lrfk_build(GM_CTX) {
    I2_FN(0x8089A850u);
    R(3) = 1296;
    BL(0x8089A868u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089A878u, __ct__13dActorState_cFv_80066FC0);
        R(3) = D_80309938;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(31) + 1004;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(6) = 228;
        R(7) = 1;
        BL(0x8089A8A4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1232;
        R(6) = 16;
        R(4) = FN_LRFC_NOOP_9A130;
        R(5) = D_807D6330;
        R(7) = 1;
        BL(0x8089A8C4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1248;
        R(4) = LRFK_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8089A8D8u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1276, R(0));
        R(3) = R(31) + 1280;
        BL(0x8089A8E8u, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x8089A900: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lrfk_createModel_a900(GM_CTX) {
    I2_FN(0x8089A900u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 1248;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x8089A938u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = LRFK_DATA_9F54;
    R(4) = LRFK_DATA_9F6C;
    R(3) = R(3) + 4;
    BL(0x8089A958u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1276, R(3));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + 1276;
    R(4) = LRFK_RO_ABE0;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8089A974u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1280;
    R(4) = sp + 8;
    R(5) = R(30) + 1248;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089A994u, hle_fn_8016A3A0);
    R(3) = R(30) + 1280;
    BL(0x8089A99Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1248;
    BL(0x8089A9A4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8089A9C0: daLiftRotationFullKinoko_c::draw (vtable 0x80979F78 + 0x2C) */
static void lrfk_draw(GM_CTX) {
    I2_FN(0x8089A9C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8089A9E8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8089A9FCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1280;
    R(4) = R(31) + 124;
    BL(0x8089AA08u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1280;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8089AA14u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1280);
    R(3) = R(31) + 1280;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089AA28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8089AA40: not read further (by use): calls fn_80068D70, fn_80068CE0, lrfk_createModel_a900, fn_800620F0; fields + 4, + 911 */
static void lrfk_9aa40(GM_CTX) {
    I2_FN(0x8089AA40u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 911);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x8089AA70u, hle_fn_80068D70);
        STFS(R(30) + AC_POS_Z, 1);
    } else {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x8089AA84u, hle_fn_80068CE0);
        STFS(R(30) + AC_POS_Z, 1);
    }
    R(0) = gm_u32(R(30) + FB_PARAM);
    NV_R(31, rotl32(R(0), 24) & 0x1u);
    if (CMPU(R(31), 0x2u) >= 0) {
        NV_R(31, 1);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8089AAA8u, hle_fn_2_12D150);
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(4) = LRFK_RO_ABE8;
    { uint32_t ea_ = R(4) + R(0); F(1) = ctx->ps1[1] = ldfs(base, ea_); R(4) = ea_; }
    R(3) = R(30);
    LFS(2, R(4) + 4);
    BL(0x8089AAC4u, fn_800620F0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8089AAE0: daLiftRotationFullKinoko_c::dtor (vtable 0x80979F78 + 0x48) */
static void lrfk_dtor(GM_CTX) {
    I2_FN(0x8089AAE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1280;
    BL(0x8089AB10u, hle_fn_8016A340);
    R(3) = R(30) + 1248;
    R(4) = -1;
    BL(0x8089AB1Cu, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 1232;
        R(4) = D_807D6330;
        R(5) = 16;
        R(6) = 1;
        BL(0x8089AB3Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1004;
        R(4) = DBG_CTR_C___DT;
        R(5) = 228;
        R(6) = 1;
        BL(0x8089AB54u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8089AB68u, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8089AB78u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8089ABA0: the profile's build (AC_HOUSE_LIGHT): new daHouseLight_c, its constructor inlined (the vtable 0x8097A0A8) */
static void hl_build(GM_CTX) {
    I2_FN(0x8089ABA0u);
    R(3) = 1120;
    BL(0x8089ABBCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089ABCCu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = HL_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8089ABE0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x8089ABF0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1072, R(3));
        R(3) = R(30) + 1084;
        gm_set_u32(R(30) + 1076, R(31));
        gm_set_u32(R(30) + 1080, R(31));
        BL(0x8089AC0Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1072, R(3));
        gm_set_u32(R(30) + 1112, R(31));
    }
    R(3) = R(30);
}

/* 0x8089AC40: daHouseLight_c::create (vtable 0x8097A0A8 + 0x8) */
static void hl_create(GM_CTX) {
    I2_FN(0x8089AC40u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(0, F_1_ABFC);
    NV_R(31, R(3));
    LFS(1, F_7100);
    STFS(R(3) + AC_POS_Z, 1);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    BL(0x8089AC78u, hle_fn_2_12D680);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = HL_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8089AC94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8089ACB0: daHouseLight_c::execute (vtable 0x8097A0A8 + 0x20) */
static void hl_execute(GM_CTX) {
    I2_FN(0x8089ACB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8089ACD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8089ACE0u, hle_fn_2_12D5A0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8089ACECu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8089AD10: daHouseLight_c::draw (vtable 0x8097A0A8 + 0x2C) */
static void hl_draw(GM_CTX) {
    I2_FN(0x8089AD10u);
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089AD2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8089AD40: daHouseLight_c::doDelete (vtable 0x8097A0A8 + 0x14) */
static void hl_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8089AD50: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void hl_calcModel_ad50(GM_CTX) {
    I2_FN(0x8089AD50u);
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
    BL(0x8089ADA4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8089ADB8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8089ADCCu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8089ADE0u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8089ADF4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8089AE00u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8089AE0Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8089AE18u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8089AE30: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void hl_createModel_ae30(GM_CTX) {
    I2_FN(0x8089AE30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8089AE68u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = HL_DATA_A08C;
    R(4) = R(31) - 24416;
    R(3) = R(3) + 4;
    BL(0x8089AE88u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(31) - 24416;
    BL(0x8089AE98u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 20;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089AEBCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x8089AEC4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(31) - 24416;
    BL(0x8089AED0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1072;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x8089AEF8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 16, R(31));
    R(3) = R(29) + 1072;
    R(4) = R(29) + 1008;
    R(5) = sp + 16;
    R(6) = 0;
    R(7) = 0;
    BL(0x8089AF14u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1008;
    LFS(1, F_1_ABFC);
    R(4) = R(29) + 1072;
    BL(0x8089AF28u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 976;
    BL(0x8089AF30u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8089AF50: daHouseLight_c::initializeState_Wait (its StateID's, sinit) */
static void hl_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x8089AF60: daHouseLight_c::finalizeState_Wait (its StateID's, sinit) */
static void hl_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8089AF70: daHouseLight_c::executeState_Wait (its StateID's, sinit) */
static void hl_executeState_Wait(GM_CTX) {
    { uint32_t ea_ = R(3) + 1072; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8089AF80: daHouseLight_c::dtor (vtable 0x8097A0A8 + 0x48) */
static void hl_dtor(GM_CTX) {
    I2_FN(0x8089AF80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1072;
        BL(0x8089AFB0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x8089AFBCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8089AFC8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8089AFD4u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8089AFE4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8089B000: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void hl_sinit(GM_CTX) {
    I2_FN(0x8089B000u);
    gptr sp = gm_frame_sp;
    R(7) = HL_PROFILE;
    R(3) = R(7) + 264;
    R(6) = R(7) + 276;
    R(5) = R(7) + 288;
    R(4) = R(7) + 300;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 264));
    R(10) = gm_u32(R(7) + 276);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 5952;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 288);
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
    BL(0x8089B084u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 5952;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, HL_DATA_A1CC);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8089B110;
    R(9) = gm_u32(sp + 24);
    R(5) = HL_BSS_E8B0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 5952, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8089B0F0u, __register_global_object_8076D820);
}

/* 0x8089B290: the profile's build (AC_ROT_CANNON): new daRotCannon_c, its constructor inlined (the vtable 0x8097A280) */
static void roc_build(GM_CTX) {
    I2_FN(0x8089B290u);
    R(3) = 2392;
    BL(0x8089B2A8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8089B2B8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = ROC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(4) = ROC_MEMBER_VT_A360;
        gm_set_u32(R(31) + 976, R(4));
        R(3) = R(31) + 984;
        gm_set_u32(R(31) + 980, R(31));
        BL(0x8089B2DCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1012, R(0));
        R(3) = R(31) + 1016;
        BL(0x8089B2ECu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1080;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 5;
        BL(0x8089B30Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 2272;
        R(6) = 12;
        R(4) = D_8076F520;
        R(5) = D_8076F390;
        R(7) = 4;
        BL(0x8089B32Cu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x8089B350: a member (vtable 0x8097A360)'s destructor (this, flags; vtable 0x8097A360) (by use) */
static void roc_mvtA360_dtor(GM_CTX) {
    I2_FN(0x8089B350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8089B378u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8089B390: daRotCannon_c::create (vtable 0x8097A280 + 0x8) */
static void roc_create(GM_CTX) {
    I2_FN(0x8089B390u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(8) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, ROC_RO_AC00);
    LFS(1, R(3) + AC_POS_Y);
    R(0) = rotl32(R(8), 30) & 0x4u;
    LFS(2, R(31) + 64);
    R(4) = R(31) + 56;
    R(6) = rotl32(R(8), 28) & 0x1u;
    LFS(0, R(4) + R(0));
    R(0) = rotl32(R(8), 1) & 0xEu;
    R(4) = R(31) + 32;
    R(5) = rotl32(R(8), 24) & 0x1u;
    R(7) = (int16_t)ld16(base, (R(4) + R(0)));
    FS(0, F(1) + F(0));
    R(0) = rotl32(R(8), 29) & 0x2u;
    R(4) = R(31) + 48;
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    NV_R(26, R(3));
    st16(base, (R(3) + 2356), R(7));
    gm_set_u32(R(3) + 2348, R(6));
    gm_set_u8(R(3) + 840, (uint8_t)R(5));
    STFS(R(3) + 2220, 2);
    STFS(R(3) + 2224, 2);
    STFS(R(3) + 2228, 2);
    STFS(R(3) + 2232, 2);
    STFS(R(3) + 2236, 2);
    STFS(R(3) + 2240, 2);
    STFS(R(3) + 2244, 2);
    STFS(R(3) + 2248, 2);
    STFS(R(3) + 2252, 2);
    STFS(R(3) + 2256, 2);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    STFS(R(3) + AC_POS_Y, 0);
    BL(0x8089B42Cu, hle_fn_2_12E340);
    LFS(4, R(31) + 64);
    R(0) = 0;
    LFS(3, R(31) + 68);
    R(4) = R(26);
    LFS(2, R(31) + 72);
    R(3) = R(26) + 1080;
    LFS(1, R(31) + 76);
    R(5) = sp + 20;
    LFS(0, R(31) + 80);
    R(8) = sp + 8;
    STFS(sp + 8, 4);
    R(6) = 1;
    STFS(sp + 12, 4);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
    R(7) = gm_u8(R(26) + 911);
    BL(0x8089B488u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(26) + 1080;
    BL(0x8089B490u, hle_entry__9dBg_ctr_cFv);
    LFS(3, R(31) + 84);
    NV_R(30, R(26) + 1308);
    LFS(2, R(31) + 88);
    NV_R(29, R(26) + 2);
    LFS(1, R(31) + 92);
    NV_R(28, R(26) + 2362);
    LFS(0, R(31) + 80);
    NV_R(31, 0);
    STFS(sp + 20, 3);
    NV_R(27, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    for (;;) {
        R(7) = gm_u8(R(26) + 911);
        R(3) = R(30);
        R(4) = R(26);
        R(5) = sp + 20;
        R(8) = sp + 8;
        R(6) = 1;
        BL(0x8089B4E0u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
        R(0) = (int16_t)ld16(base, (R(26) + 2356));
        R(3) = R(30);
        R(4) = R(28);
        R(0) = R(0) + R(31);
        R(0) = (uint32_t)-(int32_t)R(0);
        st16(base, (R(29) + 2360), R(0));
        BL(0x8089B4FCu, hle_setPtrToRotation__7PhysicsFPs);
        R(3) = R(30);
        BL(0x8089B504u, hle_entry__9dBg_ctr_cFv);
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 228);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 5);
        NV_R(29, R(29) + 2);
        NV_R(28, R(28) + 2);
        NV_R(31, R(31) + 16384);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(26) + 916);
    R(3) = R(26) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = ROC_SID_ROTATIONWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8089B53Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 80;
    R(3) = 1;
}

/* 0x8089B560: daRotCannon_c::execute (vtable 0x8097A280 + 0x20) */
static void roc_execute(GM_CTX) {
    I2_FN(0x8089B560u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8089B590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8089B598u, hle_fn_2_12E740);
    NV_R(31, R(29) + 1080);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8089B5A8u, hle_calc__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 5) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
    BL(0x8089B5C0u, hle_fn_2_12DEC0);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8089B5CCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8089B5F0: daRotCannon_c::draw (vtable 0x8097A280 + 0x2C) */
static void roc_draw(GM_CTX) {
    I2_FN(0x8089B5F0u);
    { uint32_t ea_ = R(3) + 1016; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8089B60Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8089B620: daRotCannon_c::doDelete (vtable 0x8097A280 + 0x14) */
static void roc_doDelete(GM_CTX) {
    I2_FN(0x8089B620u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1080);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8089B644u, hle_release__9dBg_ctr_cFv);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 228);
        if (CMPS(R(30), 5) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8089B670: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 260 (by use) */
static void roc_calcModel_b670(GM_CTX) {
    I2_FN(0x8089B670u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, ROC_RO_AC00);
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
    BL(0x8089B6D0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8089B6E4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8089B6F8u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8089B70Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8089B720u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1016;
    R(4) = R(30) + 124;
    BL(0x8089B72Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1016;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x8089B738u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1016;
    R(4) = 0;
    BL(0x8089B744u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1016;
    R(5) = sp + 232;
    R(4) = 1;
    BL(0x8089B754u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 276);
    R(3) = R(30) + 1016;
    LFS(1, sp + 260);
    R(5) = sp + 232;
    LFS(0, sp + 244);
    R(4) = 5;
    STFS(R(30) + 2260, 0);
    STFS(R(30) + 2264, 1);
    STFS(R(30) + 2268, 2);
    BL(0x8089B77Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(31) + 96);
    R(3) = sp + 184;
    LFS(2, R(31) + 100);
    FU(3) = FU(1);
    BL(0x8089B790u, PSMTXTrans_801C0BD0);
    R(3) = sp + 232;
    R(4) = sp + 184;
    R(5) = R(3);
    BL(0x8089B7A0u, PSMTXConcat_801C0540);
    LFS(2, sp + 276);
    R(3) = R(30) + 1016;
    LFS(1, sp + 260);
    R(5) = sp + 232;
    LFS(0, sp + 244);
    R(4) = 4;
    STFS(R(30) + 2272, 0);
    STFS(R(30) + 2276, 1);
    STFS(R(30) + 2280, 2);
    BL(0x8089B7C8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(31) + 96);
    R(3) = sp + 136;
    LFS(2, R(31) + 104);
    FU(3) = FU(1);
    BL(0x8089B7DCu, PSMTXTrans_801C0BD0);
    R(3) = sp + 232;
    R(4) = sp + 136;
    R(5) = R(3);
    BL(0x8089B7ECu, PSMTXConcat_801C0540);
    LFS(2, sp + 276);
    R(3) = R(30) + 1016;
    LFS(1, sp + 260);
    R(5) = sp + 232;
    LFS(0, sp + 244);
    R(4) = 2;
    STFS(R(30) + 2284, 0);
    STFS(R(30) + 2288, 1);
    STFS(R(30) + 2292, 2);
    BL(0x8089B814u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, R(31) + 96);
    R(3) = sp + 88;
    LFS(1, R(31) + 104);
    FU(3) = FU(2);
    BL(0x8089B828u, PSMTXTrans_801C0BD0);
    R(3) = sp + 232;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x8089B838u, PSMTXConcat_801C0540);
    LFS(2, sp + 276);
    R(3) = R(30) + 1016;
    LFS(1, sp + 260);
    R(5) = sp + 232;
    LFS(0, sp + 244);
    R(4) = 3;
    STFS(R(30) + 2296, 0);
    STFS(R(30) + 2300, 1);
    STFS(R(30) + 2304, 2);
    BL(0x8089B860u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, R(31) + 96);
    R(3) = sp + 40;
    LFS(1, R(31) + 100);
    FU(3) = FU(2);
    BL(0x8089B874u, PSMTXTrans_801C0BD0);
    R(3) = sp + 232;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x8089B884u, PSMTXConcat_801C0540);
    LFS(2, sp + 276);
    LFS(1, sp + 260);
    LFS(0, sp + 244);
    STFS(R(30) + 2308, 0);
    STFS(R(30) + 2312, 1);
    STFS(R(30) + 2316, 2);
}

/* 0x8089B8C0: a member's virtual (its vtable 0x8097A360 + 0xC) (by use) */
static void roc_mvtA360_C(GM_CTX) {
    I2_FN(0x8089B8C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(27, R(3));
    NV_R(31, R(5));
    R(3) = R(6);
    NV_R(29, ROC_PROFILE);
    BL(0x8089B8F4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(28, gm_u32(R(3) + 8));
    NV_R(30, R(3));
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(3) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 12;
    BL(0x8089B918u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(27) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 72, R(0));
        R(4) = 0x80940000u;
        R(0) = (int16_t)ld16(base, (R(3) + 2356));
        R(3) = R(31);
        { uint32_t ea_ = (R(4) - 21392); FU(1) = ld64(base, ea_); }
        R(4) = sp + 56;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = ((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 76, R(0));
        { uint32_t ea_ = sp + 72; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x8089B964u, hle_fn_80241710);
        STFS(sp + 64, 31);
        R(3) = R(31);
        R(4) = sp + 56;
        BL(0x8089B974u, hle_fn_80241AA0);
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 28;
    BL(0x8089B994u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(27) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_AC40);
        R(3) = R(31);
        LFS(1, R(5) + 2232);
        R(4) = sp + 44;
        LFS(2, R(5) + 2228);
        STFS(sp + 44, 2);
        STFS(sp + 48, 1);
        STFS(sp + 52, 0);
        BL(0x8089B9C8u, hle_fn_80241A00);
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 40;
    BL(0x8089B9E8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(27) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_AC40);
        R(3) = R(31);
        LFS(1, R(5) + 2240);
        R(4) = sp + 32;
        LFS(2, R(5) + 2236);
        STFS(sp + 32, 2);
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        BL(0x8089BA1Cu, hle_fn_80241A00);
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 52;
    BL(0x8089BA3Cu, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(27) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_AC40);
        R(3) = R(31);
        LFS(1, R(5) + 2248);
        R(4) = sp + 20;
        LFS(2, R(5) + 2244);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        BL(0x8089BA70u, hle_fn_80241A00);
        R(11) = sp + 112;
        return;
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(30) + R(28);
    } else {
        R(3) = 0;
    }
    R(4) = R(29) + 64;
    BL(0x8089BA90u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(27) + 4);
        R(3) = 0x80940000u;
        LFS(0, F_1_AC40);
        R(3) = R(31);
        LFS(1, R(5) + 2256);
        R(4) = sp + 8;
        LFS(2, R(5) + 2252);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x8089BAC4u, hle_fn_80241A00);
    }
    R(11) = sp + 112;
}

/* 0x8089BAF0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 .. (by use) */
static void roc_createModel_baf0(GM_CTX) {
    I2_FN(0x8089BAF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 984;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8089BB24u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = ROC_DATA_A24C;
    R(4) = R(31) - 23964;
    R(3) = R(3) + 4;
    BL(0x8089BB44u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1012, R(3));
    R(3) = R(30) + 1012;
    R(4) = R(31) - 23964;
    BL(0x8089BB54u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1016;
    R(4) = sp + 8;
    R(5) = R(30) + 984;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8089BB74u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1016;
    BL(0x8089BB7Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1016;
    R(4) = R(30) + 976;
    BL(0x8089BB88u, hle_fn_8016A000);
    R(3) = R(30) + 984;
    BL(0x8089BB90u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8089BBB0: probably an effect created; calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 4, + 172, + 176, + 180, + 2260, + 2264, + 2348, + 2356 (by use) */
static void roc_effect_bbb0(GM_CTX) {
    I2_FN(0x8089BBB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(0) = (int16_t)ld16(base, (R(3) + 2356));
    NV_R(25, R(3));
    NV_R(28, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8192);
    NV_R(31, ROC_RO_AC00);
    NV_R(27, 0);
    int skip_12 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 24576) != 0) {
            if (CMPS(R(0), -24576) != 0) {
                if (CMPS(R(0), -8192) != 0) skip_12 = 1;
            }
        }
    }
    if (!skip_12) {
        NV_R(28, 8192);
        NV_R(27, 1);
    }
    LFS(29, R(31) + 160);
    NV_R(23, sp + 10);
    LFS(30, R(31) + 164);
    NV_R(22, sp + 8);
    LFS(31, R(31) + 96);
    NV_R(30, R(31) + 136);
    NV_R(29, R(31) + 120);
    NV_R(26, 0);
    NV_R(24, 0x80430000u);
    for (;;) {
        LFS(0, R(25) + AC_POS_Z);
        LFS(1, R(25) + AC_POS_Y);
        LFS(2, R(25) + AC_POS_X);
        STFS(sp + 36, 2);
        STFS(sp + 40, 1);
        STFS(sp + 44, 0);
        st16(base, sp + 10, R(28));
        { uint32_t ea_ = (R(23) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(29) * F(0));
        BL(0x8089BC68u, hle_CosFIdx__Q24nw4r4mathFf);
        FS(1, F(30) * F(1));
        LFS(0, R(25) + 2260);
        st16(base, sp + 8, R(28));
        FS(0, F(0) + F(1));
        STFS(sp + 36, 0);
        { uint32_t ea_ = (R(22) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(29) * F(0));
        BL(0x8089BC88u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(1, F(30) * F(1));
        LFS(0, R(25) + 2264);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        R(3) = 0;
        STFS(sp + 44, 31);
        FS(0, F(0) + F(1));
        STFS(sp + 40, 0);
        int skip_13 = 0;
        if (!CR_BIT(ctx, 2)) {
            skip_13 = 1;
        }
        int skip_14 = 0;
        if (!skip_13) {
            R(0) = gm_u32(R(25) + 2348);
            if (CMPS(R(0), 0) == 0) {
                if (CMPS(R(26), 3) != 0) {
                    skip_14 = 1;
                }
                if (!skip_14) {
                    R(3) = 1;
                    skip_14 = 1;
                }
            }
            if (!skip_14) {
                if (CMPS(R(26), 1) != 0) {
                    skip_14 = 1;
                }
                if (!skip_14) {
                    R(3) = 1;
                    skip_14 = 1;
                }
            }
        }
        if (!skip_14) {
            R(0) = gm_u32(R(25) + 2348);
            if (CMPS(R(0), 0) == 0) {
                R(0) = R(26) - 2;
                if (CMPU(R(0), 0x1u) > 0) {
                    skip_14 = 1;
                }
                if (!skip_14) {
                    R(3) = 1;
                    skip_14 = 1;
                }
            }
            if (!skip_14) {
                if (CMPU(R(26), 0x1u) <= 0) {
                    R(3) = 1;
                }
            }
        }
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(27), 0) != 0) {
                R(0) = gm_u32(R(30) + 0);
                R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            } else {
                R(0) = gm_u32(R(29) + 0);
                R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            }
            R(0) = gm_u32(R(25) + FB_PARAM);
            R(4) = R(4) | 0x200u;
            R(5) = sp + 36;
            R(3) = 347;
            R(0) = R(0) & 0x300000u;
            R(6) = 0;
            R(4) = R(4) | R(0);
            R(7) = 0;
            BL(0x8089BD48u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
            NV_R(21, gm_u32(R(24) - 25248));
            R(3) = sp + 16;
            R(4) = sp + 36;
            BL(0x8089BD58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(21);
            R(5) = sp + 16;
            R(4) = 676;
            R(6) = 0;
            BL(0x8089BD6Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        NV_R(26, R(26) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 16384);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = ld16(base, (R(25) + 2356));
    R(3) = R(31) + 152;
    LFS(31, R(31) + 168);
    NV_R(21, R(25));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1FFFu) != 0; R(23) = (v_ >> 13); }
    NV_R(24, 8);
    NV_R(22, gm_u8(R(3) + R(23)));
    NV_R(27, 0);
    NV_R(26, 0x80980000u);
    for (;;) {
        R(0) = R(24) & 0xFFu;
        R(0) = R(22) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(21) + 2272);
            R(3) = R(26) - 23952;
            STFS(sp + 24, 0);
            R(5) = sp + 24;
            R(4) = 0;
            R(6) = 0;
            LFS(0, R(21) + 2276);
            R(7) = 0;
            STFS(sp + 28, 0);
            STFS(sp + 32, 31);
            BL(0x8089BDE0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        NV_R(27, R(27) + 1);
        NV_R(24, rotl32(R(24), 31) & 0x7Fu);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(21, R(21) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = R(23) & 0xFFFFu;
    R(3) = R(31) + 152;
    R(0) = gm_u8(R(3) + R(0));
    gm_set_u8(R(25) + 2388, (uint8_t)R(0));
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x8089BE40: not read further (by use): no calls */
static void roc_9be40(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_1_AC40);
    R(4) = 1;
    gm_set_u32(R(3) + 2372, R(4));
    gm_set_u8(R(3) + 2390, (uint8_t)R(0));
    gm_set_u32(R(3) + 2376, R(0));
    gm_set_u8(R(3) + 2389, (uint8_t)R(0));
    STFS(R(3) + 2320, 0);
    STFS(R(3) + 2324, 0);
    gm_set_u32(R(3) + 2380, R(0));
    gm_set_u32(R(3) + 2384, R(0));
    STFS(R(3) + 2328, 0);
    STFS(R(3) + 2332, 0);
    STFS(R(3) + 2336, 0);
    STFS(R(3) + 2340, 0);
}

/* 0x8089BE90: not read further (by use): no calls; fields + 2389 */
static void roc_9be90(GM_CTX) {
    R(0) = gm_u8(R(3) + 2389);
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
    LFS(0, F_1_AC40);
    if (wm_fle(GM_PASS, 3, 0)) {
        FU(3) = FU(0);
        R(3) = 1;
    }
    STFS(R(4) + 0, 3);
}

/* 0x8089BEF0: not read further (by use): calls roc_9be90; fields + 2220, + 2224, + 2320, + 2324, + 2372, + 2380, + 2384, + 2388 */
static void roc_9bef0(GM_CTX) {
    I2_FN(0x8089BEF0u);
    NV_R(31, R(3));
    NV_R(30, ROC_RO_AC00);
    R(0) = gm_u32(R(3) + 2372);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_17 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2384);
        NV_R(29, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_15 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 172);
            R(4) = R(3) + 2324;
            LFS(2, R(30) + 176);
            BL(0x8089BF48u, hle_fn_2_12E6E0);
            if (CMPS(R(3), 0) == 0) {
                skip_15 = 1;
            }
            if (!skip_15) {
                R(0) = 1;
                gm_set_u32(R(31) + 2384, R(0));
                NV_R(29, 1);
                skip_15 = 1;
            }
        }
        if (!skip_15) {
            NV_R(29, 1);
        }
        R(0) = gm_u32(R(31) + 2380);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_16 = 0;
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 180);
            R(3) = R(31);
            LFS(2, R(30) + 184);
            R(4) = R(31) + 2320;
            BL(0x8089BF84u, hle_fn_2_12E6E0);
            if (CMPS(R(3), 0) == 0) {
                skip_16 = 1;
            }
            if (!skip_16) {
                R(0) = 1;
                gm_set_u32(R(31) + 2380, R(0));
                NV_R(29, R(29) + 1);
                skip_16 = 1;
            }
        }
        if (!skip_16) {
            NV_R(29, R(29) + 1);
        }
        if (CMPS(R(29), 2) != 0) {
            skip_17 = 1;
        }
        if (!skip_17) {
            R(0) = gm_u8(R(31) + 2389);
            R(3) = 0;
            gm_set_u32(R(31) + 2380, R(3));
            R(0) = R(0) ^ 0x1u;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(R(31) + 2384, R(3));
            gm_set_u8(R(31) + 2389, (uint8_t)R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_17 = 1;
            }
            if (!skip_17) {
                R(0) = 2;
                gm_set_u32(R(31) + 2372, R(0));
                skip_17 = 1;
            }
        }
    }
    if (!skip_17) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u8(R(3) + 2389);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 188);
                R(0) = R(0) ^ 0x1u;
                LFS(0, R(30) + 192);
                STFS(R(3) + 2324, 1);
                STFS(R(3) + 2320, 0);
                gm_set_u8(R(3) + 2389, (uint8_t)R(0));
            } else {
                R(4) = gm_u32(R(3) + 2376);
                R(5) = R(0) ^ 0x1u;
                LFS(0, R(30) + 64);
                R(0) = R(4) + 1;
                STFS(R(3) + 2324, 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                STFS(R(3) + 2320, 0);
                gm_set_u8(R(3) + 2389, (uint8_t)R(5));
                gm_set_u32(R(3) + 2376, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 2372, R(0));
                    gm_set_u8(R(3) + 2388, (uint8_t)R(0));
                    STFS(R(3) + 2220, 0);
                    STFS(R(3) + 2224, 0);
                    STFS(R(3) + 2228, 0);
                    STFS(R(3) + 2232, 0);
                    STFS(R(3) + 2236, 0);
                    STFS(R(3) + 2240, 0);
                    STFS(R(3) + 2244, 0);
                    STFS(R(3) + 2248, 0);
                    STFS(R(3) + 2252, 0);
                    STFS(R(3) + 2256, 0);
                    return;
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + 2390);
    LFS(0, R(31) + 2320);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(31) + 2220, 0);
    R(3) = R(31) + R(0);
    LFS(0, R(31) + 2324);
    STFS(R(3) + 2328, 0);
    R(3) = gm_u8(R(31) + 2390);
    R(0) = gm_u8(R(31) + 2388);
    R(4) = R(3) - 2;
    R(3) = R(3) + 1;
    R(4) = rotl32(R(4), 2) & 0xCu;
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    R(4) = R(31) + R(4);
    LFS(1, R(4) + 2328);
    R(0) = R(3) & 0x3u;
    STFS(R(31) + 2224, 1);
    gm_set_u8(R(31) + 2390, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 2220);
        STFS(R(31) + 2228, 0);
        STFS(R(31) + 2232, 1);
    }
    R(0) = gm_u8(R(31) + 2388);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2220);
        LFS(0, R(31) + 2224);
        STFS(R(31) + 2236, 1);
        STFS(R(31) + 2240, 0);
    }
    R(0) = gm_u8(R(31) + 2388);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2220);
        LFS(0, R(31) + 2224);
        STFS(R(31) + 2244, 1);
        STFS(R(31) + 2248, 0);
    }
    R(0) = gm_u8(R(31) + 2388);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2220);
        LFS(0, R(31) + 2224);
        STFS(R(31) + 2252, 1);
        STFS(R(31) + 2256, 0);
    }
}

/* 0x8089C130: not read further (by use): no calls; fields + 172, + 176 */
static void roc_9c130(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 0x80430000u;
    LFS(2, F_12);
    R(6) = 0;
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(3) + AC_POS_X);
    LFS(3, R(4) + 56);
    FS(0, F(2) + F(1));
    LFS(4, R(4) + 64);
    LFS(5, R(4) + 60);
    LFS(6, R(4) + 68);
    FS(4, F(3) + F(4));
    cr_fcmp(ctx, 0, F(3), F(0));
    FS(3, F(5) - F(6));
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

/* 0x8089C1B0: not read further (by use): no calls; fields + 840, + 2356, + 2358, + 2362, + 2364, + 2366, + 2368, + 2370 */
static void roc_9c1b0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    if (CMPS(R(0), 0) != 0) {
        R(4) = ld16(base, (R(3) + 2370));
        R(0) = (int16_t)ld16(base, (R(3) + 2358));
        R(0) = R(0) - R(4);
        st16(base, (R(3) + 2356), R(0));
    } else {
        R(4) = (int16_t)ld16(base, (R(3) + 2358));
        R(0) = ld16(base, (R(3) + 2370));
        R(0) = R(4) + R(0);
        st16(base, (R(3) + 2356), R(0));
    }
    R(4) = 16384;
    R(6) = (int16_t)ld16(base, (R(3) + 2356));
    R(4) = R(4) + 16384;
    R(0) = R(4) + 16384;
    R(5) = R(6) + 16384;
    R(0) = (int16_t)R(0);
    R(4) = R(6) + R(4);
    R(0) = R(6) + R(0);
    R(6) = (uint32_t)-(int32_t)R(6);
    R(5) = (uint32_t)-(int32_t)R(5);
    R(4) = (uint32_t)-(int32_t)R(4);
    R(0) = (uint32_t)-(int32_t)R(0);
    st16(base, (R(3) + 2362), R(6));
    st16(base, (R(3) + 2364), R(5));
    st16(base, (R(3) + 2366), R(4));
    st16(base, (R(3) + 2368), R(0));
}

/* 0x8089C230: daRotCannon_c::initializeState_RotationWait (its StateID's, sinit) */
static void roc_initializeState_RotationWait(GM_CTX) {
    R(0) = 24;
    gm_set_u32(R(3) + 2352, R(0));
}

/* 0x8089C240: daRotCannon_c::finalizeState_RotationWait (its StateID's, sinit) */
static void roc_finalizeState_RotationWait(GM_CTX) {
    return;
}

/* 0x8089C250: daRotCannon_c::executeState_RotationWait (its StateID's, sinit) */
static void roc_executeState_RotationWait(GM_CTX) {
    I2_FN(0x8089C250u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2352);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2352, R(0));
    }
    R(0) = gm_u32(R(3) + 2352);
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = R(31);
        BL(0x8089C28Cu, hle_fn_2_12E690);
    }
    R(0) = gm_u32(R(31) + 2352);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x8089C2A0u, hle_fn_2_12E980);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x8089C2B0u, hle_fn_2_12E400);
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = ROC_SID_ROTATIONMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8089C2CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8089C2E0: daRotCannon_c::initializeState_RotationMove (its StateID's, sinit) */
static void roc_initializeState_RotationMove(GM_CTX) {
    R(0) = (int16_t)ld16(base, (R(3) + 2356));
    R(5) = 60;
    R(4) = 0;
    gm_set_u32(R(3) + 2352, R(5));
    st16(base, (R(3) + 2370), R(4));
    st16(base, (R(3) + 2358), R(0));
}

/* 0x8089C300: daRotCannon_c::finalizeState_RotationMove (its StateID's, sinit) */
static void roc_finalizeState_RotationMove(GM_CTX) {
    return;
}

/* 0x8089C310: daRotCannon_c::executeState_RotationMove (its StateID's, sinit) */
static void roc_executeState_RotationMove(GM_CTX) {
    I2_FN(0x8089C310u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2352);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2352, R(0));
    }
    R(0) = gm_u32(R(3) + 2352);
    if (CMPS(R(0), 0) == 0) {
        R(4) = ld16(base, (R(3) + 2370));
        R(0) = R(4) + 512;
        st16(base, (R(3) + 2370), R(0));
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x2600u) >= 0) {
            R(0) = 9728;
            st16(base, (R(3) + 2370), R(0));
            R(4) = 0x809A0000u;
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) - 5760;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8089C37Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31);
        BL(0x8089C384u, hle_fn_2_12EA00);
    }
}

/* 0x8089C3A0: daRotCannon_c::initializeState_ReturnRotationMove (its StateID's, sinit) */
static void roc_initializeState_ReturnRotationMove(GM_CTX) {
    return;
}

/* 0x8089C3B0: daRotCannon_c::finalizeState_ReturnRotationMove (its StateID's, sinit) */
static void roc_finalizeState_ReturnRotationMove(GM_CTX) {
    return;
}

/* 0x8089C3C0: daRotCannon_c::executeState_ReturnRotationMove (its StateID's, sinit) */
static void roc_executeState_ReturnRotationMove(GM_CTX) {
    I2_FN(0x8089C3C0u);
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 2370));
    R(0) = R(4) - 512;
    st16(base, (R(3) + 2370), R(0));
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x2000u) <= 0) {
        R(0) = 8192;
        st16(base, (R(3) + 2370), R(0));
        R(4) = 0x809A0000u;
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(4) - 5888;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8089C40Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x8089C414u, hle_fn_2_12EA00);
}

/* 0x8089C430: daRotCannon_c::dtor (vtable 0x8097A280 + 0x48) */
static void roc_dtor(GM_CTX) {
    I2_FN(0x8089C430u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 12;
        R(4) = D_8076F390;
        R(6) = 4;
        R(3) = R(3) + 2272;
        BL(0x8089C46Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1080;
        R(4) = DBG_CTR_C___DT;
        R(5) = 228;
        R(6) = 5;
        BL(0x8089C484u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1016;
        R(4) = -1;
        BL(0x8089C490u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 984;
        R(4) = -1;
        BL(0x8089C49Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8089C4A8u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8089C4B8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8089C4E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void roc_sinit(GM_CTX) {
    I2_FN(0x8089C4E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, ROC_PROFILE);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(R(29) + 400));
    R(6) = R(29) + 412;
    R(5) = R(29) + 424;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, ROC_BSS_E8F0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 508;
    R(10) = gm_u32(R(29) + 412);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 424);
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
    BL(0x8089C564u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, ROC_DATA_A470);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x808A0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 14496;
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
    BL(0x8089C5CCu, __register_global_object_8076D820);
    R(3) = R(29) + 436;
    R(6) = R(29) + 448;
    R(5) = R(29) + 460;
    NV_R(27, gm_u32(R(29) + 436));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 448);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 460);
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
    BL(0x8089C62Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 14496;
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
    BL(0x8089C688u, __register_global_object_8076D820);
    R(3) = R(29) + 472;
    R(6) = R(29) + 484;
    R(5) = R(29) + 496;
    NV_R(27, gm_u32(R(29) + 472));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 580;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 484);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 496);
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
    BL(0x8089C6E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 14496;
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
    BL(0x8089C744u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o15_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj15) */
GM_HLE_VOID(fn_2_1204E0, A(0), PCSMO_SIZE) { pcsmo_build(GM_PASS); }
GM_HLE_INT (fn_2_120510, A(0), PCSMO_SIZE) { pcsmo_8dcc0(GM_PASS); }
GM_HLE_INT (fn_2_120570, A(0), PCSMO_SIZE) { pcsmo_stateIf75C8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_120580, A(0), PCSMO_SIZE) { pcsmo_8dd30(GM_PASS); }
GM_HLE_INT (fn_2_1205D0, A(0), PCSMO_SIZE) { pcsmo_8dd80(GM_PASS); }
GM_HLE_VOID(fn_2_120600, A(0), PCSMO_SIZE) { pcsmo_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1206A0, A(0), PCSMO_SIZE) { pcsmo_GetActorType(GM_PASS); }
GM_HLE_INT (fn_2_120710, A(0), PCSMO_SIZE) { pcsmo_setEatMouth(GM_PASS); }
GM_HLE_INT (fn_2_120770, A(0), PCSMO_SIZE) { pcsmo_funsuiMoveX(GM_PASS); }
GM_HLE_INT (fn_2_1207B0, A(0), PCSMO_SIZE) { pcsmo_poisonSplashEffect(GM_PASS); }
GM_HLE_INT (fn_2_1207F0, A(0), PCSMO_SIZE) { pcsmo_create(GM_PASS); }
GM_HLE_INT (fn_2_120800, A(0), PCSMO_SIZE) { pcsmo_execute(GM_PASS); }
GM_HLE_VOID(fn_2_120830, A(0), PCSMO_SIZE) { pcsmo_setEatGlupDown(GM_PASS); }
GM_HLE_INT (fn_2_120840, A(0), PCSMO_SIZE) { pcsmo_draw(GM_PASS); }
GM_HLE_INT (fn_2_120850, A(0), PCSMO_SIZE) { pcsmo_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_120860, A(0), PCSMO_SIZE) { pcsmo_8e010(GM_PASS); }
GM_HLE_VOID(fn_2_120890, A(0), PCSMO_SIZE) { pcsmo_8e040(GM_PASS); }
GM_HLE_VOID(fn_2_1208F0, A(0), PCSMO_SIZE) { pcsmo_8e0a0(GM_PASS); }
GM_HLE_VOID(fn_2_120940, A(0), PCSMO_SIZE) { pcsmo_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_120960, A(0), PCSMO_SIZE) { pcsmo_noop_8e110(GM_PASS); }
GM_HLE_VOID(fn_2_120970, A(0), PCSMO_SIZE) { pcsmo_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_120A00, A(0), PCSMO_SIZE) { pcsmo_finalizeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_120A10, A(0), PCSMO_SIZE) { pcsmo_8e1c0(GM_PASS); }
GM_HLE_INT (fn_2_120A70, A(0), PCSMO_SIZE) { pcsmo_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_120AF0, A(0), PCSMO_SIZE) { pcsmo_removeCc(GM_PASS); }
GM_HLE_INT (fn_2_120B00, A(0), PCSMO_SIZE) { pcsmo_cancelFunsuiActUpper(GM_PASS); }
GM_HLE_VOID(fn_2_120B60, A(0), PCSMO_SIZE) { pcsmo_cancelFunsuiActSide(GM_PASS); }
GM_HLE_VOID(fn_2_120B70, A(0), PCSMO_SIZE) { pcsmo_8e320(GM_PASS); }
GM_HLE_VOID(fn_2_120B90, A(0), PCSMO_SIZE) { pcsmo_8e340(GM_PASS); }
GM_HLE_VOID(fn_2_120BB0, A(0), PCSMO_SIZE) { pcsmo_8e360(GM_PASS); }
GM_HLE_VOID(fn_2_120BD0, A(0), PCSMO_SIZE) { pcsmo_setEatSpitOut(GM_PASS); }
GM_HLE_VOID(fn_2_120BE0, A(0), PCSMO_SIZE) { pcsmo_eatMove(GM_PASS); }
GM_HLE_VOID(fn_2_120BF0, A(0), PCSMO_SIZE) { pcsmo_reviveCc(GM_PASS); }
GM_HLE_VOID(fn_2_120C00, A(0), PCSMO_SIZE) { pcsmo_setAfterEatScale(GM_PASS); }
GM_HLE_VOID(fn_2_120C10, A(0), PCSMO_SIZE) { pcsmo_calcSpitOutPos(GM_PASS); }
GM_HLE_VOID(fn_2_120C20, A(0), PCSMO_SIZE) { pcsmo_calcEatScaleRate(GM_PASS); }
GM_HLE_VOID(fn_2_120C30, A(0), PCSMO_SIZE) { pcsmo_calcEatInScale(GM_PASS); }
GM_HLE_VOID(fn_2_120CD0, A(0), PCSMO_SIZE) { pcsmo_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_120ED0, A(0), PFAD_SIZE) { pfad_build(GM_PASS); }
GM_HLE_INT (fn_2_120F00, A(0), PFAD_SIZE) { pfad_8e6b0(GM_PASS); }
GM_HLE_INT (fn_2_120F10, A(0), PFAD_SIZE) { pfad_ctor(GM_PASS); }
GM_HLE_INT (fn_2_120FE0, A(0), PFAD_SIZE) { pfad_mvt7BA8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_121020, A(0), PFAD_SIZE) { pfad_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1210B0, A(0), PFAD_SIZE) { pfad_8e860(GM_PASS); }
GM_HLE_INT (fn_2_1210D0, A(0), PFAD_SIZE) { pfad_create(GM_PASS); }
GM_HLE_VOID(fn_2_121150, A(0), PFAD_SIZE) { pfad_8e900(GM_PASS); }
GM_HLE_VOID(fn_2_121170, A(0), PFAD_SIZE) { pfad_8e920(GM_PASS); }
GM_HLE_VOID(fn_2_121180, A(0), PFAD_SIZE) { pfad_getLookatPos(GM_PASS); }
GM_HLE_VOID(fn_2_1211A0, A(0), PFAD_SIZE) { pfad_createModel_e950(GM_PASS); }
GM_HLE_VOID(fn_2_121300, A(0), PFAD_SIZE) { pfad_8eab0(GM_PASS); }
GM_HLE_INT (fn_2_121440, A(0), PFAD_SIZE) { pfad_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_121490, A(0), PFAD_SIZE) { pfad_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1214C0, A(0), PFAD_SIZE) { pfad_calcModel_ec70(GM_PASS); }
GM_HLE_VOID(fn_2_121560, A(0), PFAD_SIZE) { pfad_postExecute(GM_PASS); }
GM_HLE_INT (fn_2_1215C0, A(0), PFAD_SIZE) { pfad_8ed70(GM_PASS); }
GM_HLE_INT (fn_2_121620, A(0), PFAD_SIZE) { pfad_8edd0(GM_PASS); }
GM_HLE_INT (fn_2_121630, A(0), PFAD_SIZE) { pfad_draw(GM_PASS); }
GM_HLE_INT (fn_2_121660, A(0), PFAD_SIZE) { pfad_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_121670, A(0), PFAD_SIZE) { pfad_8ee20(GM_PASS); }
GM_HLE_VOID(fn_2_121690, A(0), PFAD_SIZE) { pfad_8ee40(GM_PASS); }
GM_HLE_VOID(fn_2_1216E0, A(0), PFAD_SIZE) { pfad_8ee90(GM_PASS); }
GM_HLE_VOID(fn_2_1218D0, A(0), PFAD_SIZE) { pfad_8f080(GM_PASS); }
GM_HLE_VOID(fn_2_121970, A(0), PFAD_SIZE) { pfad_playSound_f120(GM_PASS); }
GM_HLE_VOID(fn_2_121A00, A(0), PFAD_SIZE) { pfad_setAnim_f1b0(GM_PASS); }
GM_HLE_VOID(fn_2_121B30, A(0), PFAD_SIZE) { pfad_noop_8f2e0(GM_PASS); }
GM_HLE_VOID(fn_2_121B40, A(0), PFAD_SIZE) { pfad_8f2f0(GM_PASS); }
GM_HLE_VOID(fn_2_121BF0, A(0), PFAD_SIZE) { pfad_initializeState_DemoFind(GM_PASS); }
GM_HLE_VOID(fn_2_121CF0, A(0), PFAD_SIZE) { pfad_finalizeState_DemoFind(GM_PASS); }
GM_HLE_VOID(fn_2_121D00, A(0), PFAD_SIZE) { pfad_executeState_DemoFind(GM_PASS); }
GM_HLE_VOID(fn_2_121EE0, A(0), PFAD_SIZE) { pfad_initializeState_CarryAway(GM_PASS); }
GM_HLE_VOID(fn_2_121FE0, A(0), PFAD_SIZE) { pfad_finalizeState_CarryAway(GM_PASS); }
GM_HLE_VOID(fn_2_121FF0, A(0), PFAD_SIZE) { pfad_executeState_CarryAway(GM_PASS); }
GM_HLE_VOID(fn_2_122060, A(0), PFAD_SIZE) { pfad_mvt7BA8_C(GM_PASS); }
GM_HLE_INT (fn_2_122190, A(0), PFAD_SIZE) { pfad_8f940(GM_PASS); }
GM_HLE_VOID(fn_2_1221A0, A(0), PFAD_SIZE) { pfad_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1227E0, A(0), PFCD_SIZE) { pfcd_build(GM_PASS); }
GM_HLE_INT (fn_2_122810, A(0), PFCD_SIZE) { pfcd_8ffc0(GM_PASS); }
GM_HLE_INT (fn_2_122820, A(0), PFCD_SIZE) { pfcd_8ffd0(GM_PASS); }
GM_HLE_INT (fn_2_122830, A(0), PFCD_SIZE) { pfcd_8ffe0(GM_PASS); }
GM_HLE_INT (fn_2_122840, A(0), PFCD_SIZE) { pfcd_8fff0(GM_PASS); }
GM_HLE_VOID(fn_2_122850, A(0), PFCD_SIZE) { pfcd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1228D0, A(0), PFCD_SIZE) { pfcd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_122960, A(0), PFCD_SIZE) { pfcd_create(GM_PASS); }
GM_HLE_VOID(fn_2_1229E0, A(0), PFCD_SIZE) { pfcd_createModel_190(GM_PASS); }
GM_HLE_INT (fn_2_122AD0, A(0), PFCD_SIZE) { pfcd_90280(GM_PASS); }
GM_HLE_INT (fn_2_122B50, A(0), PFCD_SIZE) { pfcd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_122BB0, A(0), PFCD_SIZE) { pfcd_calcModel_360(GM_PASS); }
GM_HLE_VOID(fn_2_122CC0, A(0), PFCD_SIZE) { pfcd_90470(GM_PASS); }
GM_HLE_INT (fn_2_122D80, A(0), PFCD_SIZE) { pfcd_90530(GM_PASS); }
GM_HLE_INT (fn_2_122DE0, A(0), PFCD_SIZE) { pfcd_90590(GM_PASS); }
GM_HLE_INT (fn_2_122DF0, A(0), PFCD_SIZE) { pfcd_draw(GM_PASS); }
GM_HLE_INT (fn_2_122E30, A(0), PFCD_SIZE) { pfcd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_122E40, A(0), PFCD_SIZE) { pfcd_setAnim_5f0(GM_PASS); }
GM_HLE_VOID(fn_2_122EF0, A(0), PFCD_SIZE) { pfcd_noop_906a0(GM_PASS); }
GM_HLE_VOID(fn_2_122F00, A(0), PFCD_SIZE) { pfcd_906b0(GM_PASS); }
GM_HLE_VOID(fn_2_122F10, A(0), PFCD_SIZE) { pfcd_setAnim_6c0(GM_PASS); }
GM_HLE_VOID(fn_2_122FA0, A(0), PFCD_SIZE) { pfcd_noop_90750(GM_PASS); }
GM_HLE_VOID(fn_2_122FB0, A(0), PFCD_SIZE) { pfcd_setAnim_760(GM_PASS); }
GM_HLE_VOID(fn_2_123110, A(0), PFCD_SIZE) { pfcd_908c0(GM_PASS); }
GM_HLE_VOID(fn_2_123120, A(0), PFCD_SIZE) { pfcd_noop_908d0(GM_PASS); }
GM_HLE_VOID(fn_2_123130, A(0), PFCD_SIZE) { pfcd_setAnim_8e0(GM_PASS); }
GM_HLE_VOID(fn_2_123240, A(0), PFCD_SIZE) { pfcd_setAnim_9f0(GM_PASS); }
GM_HLE_VOID(fn_2_1232D0, A(0), PFCD_SIZE) { pfcd_noop_90a80(GM_PASS); }
GM_HLE_VOID(fn_2_1232E0, A(0), PFCD_SIZE) { pfcd_setAnim_a90(GM_PASS); }
GM_HLE_INT (fn_2_1233E0, A(0), PFCD_SIZE) { pfcd_90b90(GM_PASS); }
GM_HLE_VOID(fn_2_1233F0, A(0), PFCD_SIZE) { pfcd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_123B10, A(0), PB_SIZE) { pb_build(GM_PASS); }
GM_HLE_INT (fn_2_123BA0, A(0), PB_SIZE) { pb_create(GM_PASS); }
GM_HLE_VOID(fn_2_123CE0, A(0), PB_SIZE) { pb_createModel_1490(GM_PASS); }
GM_HLE_INT (fn_2_123DD0, A(0), PB_SIZE) { pb_execute(GM_PASS); }
GM_HLE_INT (fn_2_123E30, A(0), PB_SIZE) { pb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_123E60, A(0), PB_SIZE) { pb_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_123E70, A(0), PB_SIZE) { pb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_123F00, A(0), PB_SIZE) { pb_calcModel_16b0(GM_PASS); }
GM_HLE_VOID(fn_2_124050, A(0), PB_SIZE) { pb_91800(GM_PASS); }
GM_HLE_VOID(fn_2_1240A0, A(0), PB_SIZE) { pb_91850(GM_PASS); }
GM_HLE_VOID(fn_2_1241A0, A(0), PB_SIZE) { pb_91950(GM_PASS); }
GM_HLE_VOID(fn_2_124200, A(0), PB_SIZE) { pb_919b0(GM_PASS); }
GM_HLE_VOID(fn_2_124260, A(0), PB_SIZE) { pb_91a10(GM_PASS); }
GM_HLE_VOID(fn_2_1242D0, A(0), PB_SIZE) { pb_91a80(GM_PASS); }
GM_HLE_VOID(fn_2_124340, A(0), PB_SIZE) { pb_91af0(GM_PASS); }
GM_HLE_VOID(fn_2_124460, A(0), PB_SIZE) { pb_91c10(GM_PASS); }
GM_HLE_VOID(fn_2_1244D0, A(0), PB_SIZE) { pb_91c80(GM_PASS); }
GM_HLE_VOID(fn_2_1245B0, A(0), PB_SIZE) { pb_91d60(GM_PASS); }
GM_HLE_VOID(fn_2_1246B0, A(0), PB_SIZE) { pb_91e60(GM_PASS); }
GM_HLE_VOID(fn_2_124900, A(0), PB_SIZE) { pb_920b0(GM_PASS); }
GM_HLE_VOID(fn_2_124A00, A(0), PB_SIZE) { pb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_124A30, A(0), PB_SIZE) { pb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_124A40, A(0), PB_SIZE) { pb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_124AE0, A(0), PB_SIZE) { pb_initializeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_124B60, A(0), PB_SIZE) { pb_finalizeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_124BB0, A(0), PB_SIZE) { pb_executeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_124E10, A(0), PB_SIZE) { pb_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_124E60, A(0), PB_SIZE) { pb_finalizeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_124E70, A(0), PB_SIZE) { pb_executeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_124F30, A(0), PB_SIZE) { pb_initializeState_Drop2(GM_PASS); }
GM_HLE_VOID(fn_2_124F80, A(0), PB_SIZE) { pb_finalizeState_Drop2(GM_PASS); }
GM_HLE_VOID(fn_2_124F90, A(0), PB_SIZE) { pb_executeState_Drop2(GM_PASS); }
GM_HLE_VOID(fn_2_125050, A(0), PB_SIZE) { pb_initializeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_125120, A(0), PB_SIZE) { pb_finalizeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_125150, A(0), PB_SIZE) { pb_executeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_1254B0, A(0), PB_SIZE) { pb_initializeState_Shock(GM_PASS); }
GM_HLE_VOID(fn_2_125660, A(0), PB_SIZE) { pb_finalizeState_Shock(GM_PASS); }
GM_HLE_VOID(fn_2_125670, A(0), PB_SIZE) { pb_executeState_Shock(GM_PASS); }
GM_HLE_VOID(fn_2_125710, A(0), PB_SIZE) { pb_initializeState_Shock2(GM_PASS); }
GM_HLE_VOID(fn_2_1258B0, A(0), PB_SIZE) { pb_finalizeState_Shock2(GM_PASS); }
GM_HLE_VOID(fn_2_1258C0, A(0), PB_SIZE) { pb_executeState_Shock2(GM_PASS); }
GM_HLE_VOID(fn_2_125960, A(0), PB_SIZE) { pb_finalUpdate(GM_PASS); }
GM_HLE_VOID(fn_2_1259A0, A(0), PB_SIZE) { pb_setSpinLiftUpActor(GM_PASS); }
GM_HLE_INT (fn_2_1259B0, A(0), PB_SIZE) { pb_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT (fn_2_125A10, A(0), PB_SIZE) { pb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_125AA0, A(0), PB_SIZE) { pb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1261A0, A(0), PR_SIZE) { pr_build(GM_PASS); }
GM_HLE_INT (fn_2_1261D0, A(0), PR_SIZE) { pr_ctor(GM_PASS); }
GM_HLE_INT (fn_2_126270, A(0), PR_SIZE) { pr_mvt8850_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1262B0, A(0), PR_SIZE) { pr_create(GM_PASS); }
GM_HLE_INT (fn_2_1263F0, A(0), PR_SIZE) { o15_selftest(GM_PASS); pr_execute(GM_PASS); }
GM_HLE_INT (fn_2_1264A0, A(0), PR_SIZE) { pr_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_1264F0, A(0), PR_SIZE) { pr_draw(GM_PASS); }
GM_HLE_INT (fn_2_126520, A(0), PR_SIZE) { pr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_126590, A(0), PR_SIZE) { pr_93d40(GM_PASS); }
GM_HLE_VOID(fn_2_126630, A(0), PR_SIZE) { pr_93de0(GM_PASS); }
GM_HLE_VOID(fn_2_1267A0, A(0), PR_SIZE) { pr_mvt8850_C(GM_PASS); }
GM_HLE_VOID(fn_2_1268A0, A(0), PR_SIZE) { pr_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_2_126930, A(0), PR_SIZE) { pr_940e0(GM_PASS); }
GM_HLE_VOID(fn_2_1269D0, A(0), PR_SIZE) { pr_createModel_4180(GM_PASS); }
GM_HLE_VOID(fn_2_126A90, A(0), PR_SIZE) { pr_mvt8594_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_126B70, A(0), PR_SIZE) { pr_mvt8594_C(GM_PASS); }
GM_HLE_VOID(fn_2_126CA0, A(0), PR_SIZE) { pr_mvt8594_10(GM_PASS); }
GM_HLE_VOID(fn_2_126CD0, A(0), PR_SIZE) { pr_94480(GM_PASS); }
GM_HLE_INT (fn_2_126E50, A(0), PR_SIZE) { pr_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_VOID(fn_2_126EA0, A(0), PR_SIZE) { pr_setSpinLiftUpActor(GM_PASS); }
GM_HLE_VOID(fn_2_126F10, A(0), PR_SIZE) { pr_946c0(GM_PASS); }
GM_HLE_VOID(fn_2_126F80, A(0), PR_SIZE) { pr_94730(GM_PASS); }
GM_HLE_VOID(fn_2_127060, A(0), PR_SIZE) { pr_94810(GM_PASS); }
GM_HLE_VOID(fn_2_127070, A(0), PR_SIZE) { pr_94820(GM_PASS); }
GM_HLE_VOID(fn_2_127100, A(0), PR_SIZE) { pr_948b0(GM_PASS); }
GM_HLE_VOID(fn_2_1271A0, A(0), PR_SIZE) { pr_94950(GM_PASS); }
GM_HLE_VOID(fn_2_127360, A(0), PR_SIZE) { pr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1273A0, A(0), PR_SIZE) { pr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1273B0, A(0), PR_SIZE) { pr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_127550, A(0), PR_SIZE) { pr_initializeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_1275B0, A(0), PR_SIZE) { pr_finalizeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_127600, A(0), PR_SIZE) { pr_executeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_1277D0, A(0), PR_SIZE) { pr_initializeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_1278D0, A(0), PR_SIZE) { pr_finalizeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_127910, A(0), PR_SIZE) { pr_executeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_127AB0, A(0), PR_SIZE) { pr_initializeState_Down(GM_PASS); }
GM_HLE_VOID(fn_2_127B50, A(0), PR_SIZE) { pr_finalizeState_Down(GM_PASS); }
GM_HLE_VOID(fn_2_127B60, A(0), PR_SIZE) { pr_executeState_Down(GM_PASS); }
GM_HLE_INT (fn_2_127B70, A(0), PR_SIZE) { pr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_127C40, A(0), PR_SIZE) { pr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_128140, A(0), RD_SIZE) { rd_build(GM_PASS); }
GM_HLE_VOID(fn_2_1281B0, A(0), RD_SIZE) { rd_createModel_5960(GM_PASS); }
GM_HLE_INT (fn_2_128260, A(0), RD_SIZE) { rd_create(GM_PASS); }
GM_HLE_INT (fn_2_128300, A(0), RD_SIZE) { rd_execute(GM_PASS); }
GM_HLE_INT (fn_2_128360, A(0), RD_SIZE) { rd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_128410, A(0), RD_SIZE) { rd_initializeState_OpenReady(GM_PASS); }
GM_HLE_VOID(fn_2_128420, A(0), RD_SIZE) { rd_finalizeState_OpenReady(GM_PASS); }
GM_HLE_VOID(fn_2_128430, A(0), RD_SIZE) { rd_executeState_OpenReady(GM_PASS); }
GM_HLE_VOID(fn_2_1284B0, A(0), RD_SIZE) { rd_initializeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_128500, A(0), RD_SIZE) { rd_finalizeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_128510, A(0), RD_SIZE) { rd_executeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_1285B0, A(0), RD_SIZE) { rd_initializeState_Close(GM_PASS); }
GM_HLE_VOID(fn_2_1285C0, A(0), RD_SIZE) { rd_finalizeState_Close(GM_PASS); }
GM_HLE_VOID(fn_2_128610, A(0), RD_SIZE) { rd_executeState_Close(GM_PASS); }
GM_HLE_VOID(fn_2_128648, A(0), RD_SIZE) { rd_noop_95df8(GM_PASS); }
GM_HLE_INT (fn_2_128650, A(0), RD_SIZE) { rd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1286D0, A(0), RD_SIZE) { rd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_128AD0, A(0), RLL_SIZE) { rll_build(GM_PASS); }
GM_HLE_VOID(fn_2_128BA0, A(0), RLL_SIZE) { rll_createModel_6350(GM_PASS); }
GM_HLE_VOID(fn_2_128D50, A(0), RLL_SIZE) { rll_calcModel_6500(GM_PASS); }
GM_HLE_INT (fn_2_128DB0, A(0), RLL_SIZE) { rll_96560(GM_PASS); }
GM_HLE_INT (fn_2_128E00, A(0), RLL_SIZE) { rll_965b0(GM_PASS); }
GM_HLE_INT (fn_2_128E30, A(0), RLL_SIZE) { rll_965e0(GM_PASS); }
GM_HLE_INT (fn_2_128EC0, A(0), RLL_SIZE) { rll_96670(GM_PASS); }
GM_HLE_INT (fn_2_128FB0, A(0), RLL_SIZE) { rll_96760(GM_PASS); }
GM_HLE_INT (fn_2_129000, A(0), RLL_SIZE) { rll_create(GM_PASS); }
GM_HLE_INT (fn_2_129150, A(0), RLL_SIZE) { rll_execute(GM_PASS); }
GM_HLE_INT (fn_2_129250, A(0), RLL_SIZE) { rll_draw(GM_PASS); }
GM_HLE_INT (fn_2_129280, A(0), RLL_SIZE) { rll_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1292B0, A(0), RLL_SIZE) { rll_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_1292C0, A(0), RLL_SIZE) { rll_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_1292D0, A(0), RLL_SIZE) { rll_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_129370, A(0), RLL_SIZE) { rll_initializeState_ChangePlayer(GM_PASS); }
GM_HLE_VOID(fn_2_129490, A(0), RLL_SIZE) { rll_finalizeState_ChangePlayer(GM_PASS); }
GM_HLE_VOID(fn_2_1294A0, A(0), RLL_SIZE) { rll_executeState_ChangePlayer(GM_PASS); }
GM_HLE_VOID(fn_2_129510, A(0), RLL_SIZE) { rll_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_129520, A(0), RLL_SIZE) { rll_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_129530, A(0), RLL_SIZE) { rll_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_129650, A(0), RLL_SIZE) { rll_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_1296F0, A(0), RLL_SIZE) { rll_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_129700, A(0), RLL_SIZE) { rll_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_1298B0, A(0), RLL_SIZE) { rll_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1299D0, A(0), RLL_SIZE) { rll_sinit(GM_PASS); }
GM_HLE_INT (fn_2_129E90, A(0), RSD_SIZE) { rsd_build(GM_PASS); }
GM_HLE_VOID(fn_2_129F00, A(0), RSD_SIZE) { rsd_createModel_76b0(GM_PASS); }
GM_HLE_INT (fn_2_129FB0, A(0), RSD_SIZE) { rsd_create(GM_PASS); }
GM_HLE_INT (fn_2_12A060, A(0), RSD_SIZE) { rsd_execute(GM_PASS); }
GM_HLE_INT (fn_2_12A0C0, A(0), RSD_SIZE) { rsd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_12A130, A(0), RSD_SIZE) { rsd_initializeState_OpenReady(GM_PASS); }
GM_HLE_VOID(fn_2_12A140, A(0), RSD_SIZE) { rsd_finalizeState_OpenReady(GM_PASS); }
GM_HLE_VOID(fn_2_12A150, A(0), RSD_SIZE) { rsd_executeState_OpenReady(GM_PASS); }
GM_HLE_VOID(fn_2_12A1D0, A(0), RSD_SIZE) { rsd_initializeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_12A1E0, A(0), RSD_SIZE) { rsd_finalizeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_12A1F0, A(0), RSD_SIZE) { rsd_executeState_Open(GM_PASS); }
GM_HLE_VOID(fn_2_12A2A0, A(0), RSD_SIZE) { rsd_initializeState_Close(GM_PASS); }
GM_HLE_VOID(fn_2_12A2B0, A(0), RSD_SIZE) { rsd_finalizeState_Close(GM_PASS); }
GM_HLE_VOID(fn_2_12A2C0, A(0), RSD_SIZE) { rsd_executeState_Close(GM_PASS); }
GM_HLE_INT (fn_2_12A340, A(0), RSD_SIZE) { rsd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_12A3C0, A(0), RSD_SIZE) { rsd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_12A7C0, A(0), RE_SIZE) { re_build(GM_PASS); }
GM_HLE_INT (fn_2_12A830, A(0), RE_SIZE) { re_create(GM_PASS); }
GM_HLE_INT (fn_2_12A9F0, A(0), RE_SIZE) { re_execute(GM_PASS); }
GM_HLE_INT (fn_2_12AA80, A(0), RE_SIZE) { re_draw(GM_PASS); }
GM_HLE_INT (fn_2_12AA90, A(0), RE_SIZE) { re_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_12AAE0, A(0), RE_SIZE) { re_98290(GM_PASS); }
GM_HLE_VOID(fn_2_12AB10, A(0), RE_SIZE) { re_982c0(GM_PASS); }
GM_HLE_VOID(fn_2_12AB90, A(0), RE_SIZE) { re_98340(GM_PASS); }
GM_HLE_VOID(fn_2_12AC40, A(0), RE_SIZE) { re_983f0(GM_PASS); }
GM_HLE_INT (fn_2_12ACB0, A(0), RE_SIZE) { re_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12AD30, A(0), RB_SIZE) { rb_build(GM_PASS); }
GM_HLE_INT (fn_2_12AD80, A(0), RB_SIZE) { rb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12ADE0, A(0), RC_SIZE) { rc_build(GM_PASS); }
GM_HLE_INT (fn_2_12AE30, A(0), RC_SIZE) { rc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12AE90, A(0), RI_SIZE) { ri_build(GM_PASS); }
GM_HLE_INT (fn_2_12AEE0, A(0), RI_SIZE) { ri_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12AF40, A(0), RL_SIZE) { rl_build(GM_PASS); }
GM_HLE_INT (fn_2_12AF90, A(0), RL_SIZE) { rl_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12AFF0, A(0), RM_SIZE) { rm_build(GM_PASS); }
GM_HLE_INT (fn_2_12B040, A(0), RM_SIZE) { rm_create(GM_PASS); }
GM_HLE_INT (fn_2_12B070, A(0), RM_SIZE) { rm_execute(GM_PASS); }
GM_HLE_INT (fn_2_12B080, A(0), RM_SIZE) { rm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_12B090, A(0), RM_SIZE) { rm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_12B0A0, A(0), RM_SIZE) { rm_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_12B0B0, A(0), RM_SIZE) { rm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12B110, A(0), RP_SIZE) { rp_build(GM_PASS); }
GM_HLE_INT (fn_2_12B160, A(0), RP_SIZE) { rp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12B1C0, A(0), RIP_SIZE) { rip_build(GM_PASS); }
GM_HLE_INT (fn_2_12B210, A(0), RIP_SIZE) { rip_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12B270, A(0), RIVP_SIZE) { rivp_build(GM_PASS); }
GM_HLE_INT (fn_2_12B2C0, A(0), RIVP_SIZE) { rivp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12B320, A(0), RS_SIZE) { rs_build(GM_PASS); }
GM_HLE_INT (fn_2_12B370, A(0), RS_SIZE) { rs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12B3D0, A(0), RO_SIZE) { ro_build(GM_PASS); }
GM_HLE_INT (fn_2_12B510, A(0), RO_SIZE) { ro_mvt9BA0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12B550, A(0), RO_SIZE) { ro_create(GM_PASS); }
GM_HLE_VOID(fn_2_12B7B0, A(0), RO_SIZE) { ro_createModel_8f60(GM_PASS); }
GM_HLE_INT (fn_2_12B8F0, A(0), RO_SIZE) { ro_execute(GM_PASS); }
GM_HLE_VOID(fn_2_12B9B0, A(0), RO_SIZE) { ro_postExecute(GM_PASS); }
GM_HLE_INT (fn_2_12BA30, A(0), RO_SIZE) { ro_draw(GM_PASS); }
GM_HLE_VOID(fn_2_12BA90, A(0), RO_SIZE) { ro_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_12BAA0, A(0), RO_SIZE) { ro_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_12BB20, A(0), RO_SIZE) { ro_992d0(GM_PASS); }
GM_HLE_VOID(fn_2_12BD80, A(0), RO_SIZE) { ro_99530(GM_PASS); }
GM_HLE_VOID(fn_2_12BDD0, A(0), RO_SIZE) { ro_99580(GM_PASS); }
GM_HLE_VOID(fn_2_12BE08, A(0), RO_SIZE) { ro_noop_995b8(GM_PASS); }
GM_HLE_INT (fn_2_12BE10, A(0), RO_SIZE) { ro_995c0(GM_PASS); }
GM_HLE_INT (fn_2_12BE20, A(0), RO_SIZE) { ro_995d0(GM_PASS); }
GM_HLE_INT (fn_2_12BE30, A(0), RO_SIZE) { ro_995e0(GM_PASS); }
GM_HLE_VOID(fn_2_12BE40, A(0), RO_SIZE) { ro_995f0(GM_PASS); }
GM_HLE_INT (fn_2_12BEE0, A(0), RO_SIZE) { ro_99690(GM_PASS); }
GM_HLE_VOID(fn_2_12C060, A(0), RO_SIZE) { ro_99810(GM_PASS); }
GM_HLE_VOID(fn_2_12C0D0, A(0), RO_SIZE) { ro_noop_99880(GM_PASS); }
GM_HLE_VOID(fn_2_12C0E0, A(0), RO_SIZE) { ro_99890(GM_PASS); }
GM_HLE_VOID(fn_2_12C1F0, A(0), RO_SIZE) { ro_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_12C200, A(0), RO_SIZE) { ro_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_12C210, A(0), RO_SIZE) { ro_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_12C2B0, A(0), RO_SIZE) { ro_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_12C2C0, A(0), RO_SIZE) { ro_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_12C2D0, A(0), RO_SIZE) { ro_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_12C304, A(0), RO_SIZE) { ro_noop_99ab4(GM_PASS); }
GM_HLE_VOID(fn_2_12C310, A(0), RO_SIZE) { ro_mvt9BA0_C(GM_PASS); }
GM_HLE_VOID(fn_2_12C3E0, A(0), RO_SIZE) { ro_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_12C420, A(0), RO_SIZE) { ro_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_12C550, A(0), RO_SIZE) { ro_sinit(GM_PASS); }
GM_HLE_INT (fn_2_12C890, A(0), LRFC_SIZE) { lrfc_build(GM_PASS); }
GM_HLE_VOID(fn_2_12C980, A(0), LRFC_SIZE) { lrfc_noop_9a130(GM_PASS); }
GM_HLE_VOID(fn_2_12C990, A(0), LRFC_SIZE) { lrfc_createModel_a140(GM_PASS); }
GM_HLE_INT (fn_2_12CAC0, A(0), LRFC_SIZE) { lrfc_draw(GM_PASS); }
GM_HLE_INT (fn_2_12CB40, A(0), LRFC_SIZE) { lrfc_9a2f0(GM_PASS); }
GM_HLE_VOID(fn_2_12CBC0, A(0), LRFC_SIZE) { lrfc_9a370(GM_PASS); }
GM_HLE_INT (fn_2_12CBD0, A(0), LRFC_SIZE) { lrfc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12CC90, A(0), LI_SIZE) { li_build(GM_PASS); }
GM_HLE_VOID(fn_2_12CD60, A(0), LI_SIZE) { li_9a510(GM_PASS); }
GM_HLE_INT (fn_2_12CE60, A(0), LI_SIZE) { li_draw(GM_PASS); }
GM_HLE_INT (fn_2_12CE90, A(0), LI_SIZE) { li_9a640(GM_PASS); }
GM_HLE_VOID(fn_2_12CFC0, A(0), LI_SIZE) { li_thunk_9a770(GM_PASS); }
GM_HLE_INT (fn_2_12CFD0, A(0), LI_SIZE) { li_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12D0A0, A(0), LRFK_SIZE) { lrfk_build(GM_PASS); }
GM_HLE_VOID(fn_2_12D150, A(0), LRFK_SIZE) { lrfk_createModel_a900(GM_PASS); }
GM_HLE_INT (fn_2_12D210, A(0), LRFK_SIZE) { lrfk_draw(GM_PASS); }
GM_HLE_INT (fn_2_12D290, A(0), LRFK_SIZE) { lrfk_9aa40(GM_PASS); }
GM_HLE_INT (fn_2_12D330, A(0), LRFK_SIZE) { lrfk_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12D3F0, A(0), HL_SIZE) { hl_build(GM_PASS); }
GM_HLE_INT (fn_2_12D490, A(0), HL_SIZE) { hl_create(GM_PASS); }
GM_HLE_INT (fn_2_12D500, A(0), HL_SIZE) { hl_execute(GM_PASS); }
GM_HLE_INT (fn_2_12D560, A(0), HL_SIZE) { hl_draw(GM_PASS); }
GM_HLE_INT (fn_2_12D590, A(0), HL_SIZE) { hl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_12D5A0, A(0), HL_SIZE) { hl_calcModel_ad50(GM_PASS); }
GM_HLE_VOID(fn_2_12D680, A(0), HL_SIZE) { hl_createModel_ae30(GM_PASS); }
GM_HLE_VOID(fn_2_12D7A0, A(0), HL_SIZE) { hl_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_12D7B0, A(0), HL_SIZE) { hl_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_12D7C0, A(0), HL_SIZE) { hl_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_2_12D7D0, A(0), HL_SIZE) { hl_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_12D850, A(0), HL_SIZE) { hl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_12DAE0, A(0), ROC_SIZE) { roc_build(GM_PASS); }
GM_HLE_INT (fn_2_12DBA0, A(0), ROC_SIZE) { roc_mvtA360_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12DBE0, A(0), ROC_SIZE) { roc_create(GM_PASS); }
GM_HLE_INT (fn_2_12DDB0, A(0), ROC_SIZE) { roc_execute(GM_PASS); }
GM_HLE_INT (fn_2_12DE40, A(0), ROC_SIZE) { roc_draw(GM_PASS); }
GM_HLE_INT (fn_2_12DE70, A(0), ROC_SIZE) { roc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_12DEC0, A(0), ROC_SIZE) { roc_calcModel_b670(GM_PASS); }
GM_HLE_VOID(fn_2_12E110, A(0), ROC_SIZE) { roc_mvtA360_C(GM_PASS); }
GM_HLE_VOID(fn_2_12E340, A(0), ROC_SIZE) { roc_createModel_baf0(GM_PASS); }
GM_HLE_VOID(fn_2_12E400, A(0), ROC_SIZE) { roc_effect_bbb0(GM_PASS); }
GM_HLE_VOID(fn_2_12E690, A(0), ROC_SIZE) { roc_9be40(GM_PASS); }
GM_HLE_VOID(fn_2_12E6E0, A(0), ROC_SIZE) { roc_9be90(GM_PASS); }
GM_HLE_VOID(fn_2_12E740, A(0), ROC_SIZE) { roc_9bef0(GM_PASS); }
GM_HLE_INT (fn_2_12E980, A(0), ROC_SIZE) { roc_9c130(GM_PASS); }
GM_HLE_VOID(fn_2_12EA00, A(0), ROC_SIZE) { roc_9c1b0(GM_PASS); }
GM_HLE_VOID(fn_2_12EA80, A(0), ROC_SIZE) { roc_initializeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_12EA90, A(0), ROC_SIZE) { roc_finalizeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_12EAA0, A(0), ROC_SIZE) { roc_executeState_RotationWait(GM_PASS); }
GM_HLE_VOID(fn_2_12EB30, A(0), ROC_SIZE) { roc_initializeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_12EB50, A(0), ROC_SIZE) { roc_finalizeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_12EB60, A(0), ROC_SIZE) { roc_executeState_RotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_12EBF0, A(0), ROC_SIZE) { roc_initializeState_ReturnRotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_12EC00, A(0), ROC_SIZE) { roc_finalizeState_ReturnRotationMove(GM_PASS); }
GM_HLE_VOID(fn_2_12EC10, A(0), ROC_SIZE) { roc_executeState_ReturnRotationMove(GM_PASS); }
GM_HLE_INT (fn_2_12EC80, A(0), ROC_SIZE) { roc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_12ED30, A(0), ROC_SIZE) { roc_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj15)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-15.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O15_SCRATCH          0x80380000u
#define O15_SCRATCH_LEN      0x2000
#define O15_S_PTR            (O15_SCRATCH + 0x1FF0)
#define O15_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O15_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O15_LOWMEM_LEN       0x20000
static const gm_test_t o15_tests[] = {
    GM_TEST(fn_2_120570, 0, ""), GM_TEST(fn_2_1207F0, 0, ""), GM_TEST(fn_2_120840, 0, ""), GM_TEST(fn_2_120850, 0, ""),
    GM_TEST(fn_2_120960, 0, ""), GM_TEST(fn_2_120A00, 0, ""), GM_TEST(fn_2_120B60, 0, "i"), GM_TEST(fn_2_120F00, 0, ""),
    GM_TEST(fn_2_121170, 0, "i"), GM_TEST(fn_2_121180, 0, "P"), GM_TEST(fn_2_121620, 0, ""), GM_TEST(fn_2_121660, 0, ""),
    GM_TEST(fn_2_121B30, 0, ""), GM_TEST(fn_2_121CF0, 0, ""), GM_TEST(fn_2_121FE0, 0, ""), GM_TEST(fn_2_122190, 0, ""),
    GM_TEST(fn_2_122810, 0, ""), GM_TEST(fn_2_122820, 0, ""), GM_TEST(fn_2_122830, 0, ""), GM_TEST(fn_2_122840, 0, ""),
    GM_TEST(fn_2_122DE0, 0, ""), GM_TEST(fn_2_122E30, 0, ""), GM_TEST(fn_2_122EF0, 0, ""), GM_TEST(fn_2_122FA0, 0, ""),
    GM_TEST(fn_2_123120, 0, ""), GM_TEST(fn_2_1232D0, 0, ""), GM_TEST(fn_2_1233E0, 0, ""), GM_TEST(fn_2_123E60, 0, ""),
    GM_TEST(fn_2_124A00, 0, "P"), GM_TEST(fn_2_124A30, 0, ""), GM_TEST(fn_2_125660, 0, ""), GM_TEST(fn_2_1258B0, 0, ""),
    GM_TEST(fn_2_126CA0, 0, "P"), GM_TEST(fn_2_126F80, 0, "ii"), GM_TEST(fn_2_127360, 0, "P"), GM_TEST(fn_2_1273A0, 0, ""),
    GM_TEST(fn_2_128410, 0, ""), GM_TEST(fn_2_128420, 0, ""), GM_TEST(fn_2_128500, 0, ""), GM_TEST(fn_2_1285B0, 0, ""),
    GM_TEST(fn_2_128648, 0, ""), GM_TEST(fn_2_128DB0, 0, "iP"), GM_TEST(fn_2_128E00, 0, "Pi"), GM_TEST(fn_2_1292C0, 0, ""),
    GM_TEST(fn_2_129490, 0, ""), GM_TEST(fn_2_129510, 0, ""), GM_TEST(fn_2_129520, 0, ""), GM_TEST(fn_2_1296F0, 0, ""),
    GM_TEST(fn_2_12A130, 0, ""), GM_TEST(fn_2_12A140, 0, ""), GM_TEST(fn_2_12A1D0, 0, ""), GM_TEST(fn_2_12A1E0, 0, ""),
    GM_TEST(fn_2_12A2A0, 0, ""), GM_TEST(fn_2_12A2B0, 0, ""), GM_TEST(fn_2_12AA80, 0, ""), GM_TEST(fn_2_12AAE0, 0, ""),
    GM_TEST(fn_2_12AC40, 0, "Pi"), GM_TEST(fn_2_12B070, 0, ""), GM_TEST(fn_2_12B080, 0, ""), GM_TEST(fn_2_12B090, 0, ""),
    GM_TEST(fn_2_12B0A0, 0, ""), GM_TEST(fn_2_12BA90, 0, ""), GM_TEST(fn_2_12BE08, 0, ""), GM_TEST(fn_2_12BE10, 0, ""),
    GM_TEST(fn_2_12BE20, 0, ""), GM_TEST(fn_2_12BE30, 0, ""), GM_TEST(fn_2_12C0D0, 0, ""), GM_TEST(fn_2_12C1F0, 0, ""),
    GM_TEST(fn_2_12C200, 0, ""), GM_TEST(fn_2_12C2B0, 0, ""), GM_TEST(fn_2_12C2C0, 0, ""), GM_TEST(fn_2_12C304, 0, ""),
    GM_TEST(fn_2_12C980, 0, ""), GM_TEST(fn_2_12D590, 0, ""), GM_TEST(fn_2_12D7A0, 0, ""), GM_TEST(fn_2_12D7B0, 0, ""),
    GM_TEST(fn_2_12E690, 0, "i"), GM_TEST(fn_2_12E6E0, 0, "Pi"), GM_TEST(fn_2_12E980, 0, "Pi"), GM_TEST(fn_2_12EA80, 0, ""),
    GM_TEST(fn_2_12EA90, 0, ""), GM_TEST(fn_2_12EB50, 0, ""), GM_TEST(fn_2_12EBF0, 0, ""), GM_TEST(fn_2_12EC00, 0, ""),
};
static void o15_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O15_SCRATCH_LEN; a += 4)
        gm_set_u32(O15_SCRATCH + a, gm_rand() % 2 ? O15_SCRATCH + (gm_rand() % O15_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o15_arg(char k) {
    if (k == 'P') return O15_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o15_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj15")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O15_SCRATCH, O15_SCRATCH_LEN, O15_LOWMEM, O15_LOWMEM_LEN };
    const gm_selftest_t t = { "obj15", o15_tests, (int)(sizeof o15_tests / sizeof *o15_tests), 300, r, 2, o15_randomize, o15_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
